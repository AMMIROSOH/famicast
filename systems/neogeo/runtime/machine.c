/* The Neo Geo MVS board: the 68000 and Z80 buses, the interrupts, the
 * watchdog, the calendar and the YM2610's timers (MAME 0.289 snk/neogeo.cpp,
 * devices/machine/upd1990a.cpp). */
#include "machine.h"
#include "recomp_rt.h"

#include <stdlib.h>
#include <string.h>

enum {
    VBLANK_LINE = 240,
    VBLANK_IRQ_CLOCKS = 29,        /* 58 master clocks into the line */
    VBLANK_RELOAD_CLOCKS = 573,    /* 1146 master clocks */
    ANIMATION_LINE = 256,
    WATCHDOG_CLOCKS = 1622015,     /* 3244030 master clocks */
    CPU_HZ = 12000000,
};
enum { IRQ3 = 1, IRQ_DISPLAY = 2, IRQ_VBLANK = 4 };
enum { IRQ2_ENABLE = 0x10, IRQ2_LOAD_RELATIVE = 0x20, IRQ2_AUTOLOAD_VBLANK = 0x40, IRQ2_AUTOLOAD_REPEAT = 0x80 };

static uint16_t be16(const uint8_t *p) { return (uint16_t)(p[0] << 8 | p[1]); }

static const uint8_t *region(const RomSet *rom, const char *tag, size_t *size)
{
    char cart[32] = "cslot1:";
    strncat(cart, tag, sizeof(cart) - 8);
    const uint8_t *data = rom_region(rom, cart, size);
    return data ? data : rom_region(rom, tag, size);
}

static void update_ipl(NeoMachine *s)
{
    s->cpu.ipl = s->irq_pending & IRQ3 ? 3 : s->irq_pending & IRQ_DISPLAY ? 2 :
                 s->irq_pending & IRQ_VBLANK ? 1 : 0;
}

static void arm_display_timer(NeoMachine *s, uint64_t now)
{
    s->irq2_due = now + ((uint64_t)s->display_counter + 1) * 2;  /* the counter runs at 6 MHz */
}

/* ---- uPD4990A ---- */

static unsigned bcd_inc(uint8_t *v, unsigned limit, unsigned first)
{
    unsigned n = (*v >> 4) * 10 + (*v & 15) + 1;
    int carry = n >= limit + first;
    if (carry)
        n = first;
    *v = (uint8_t)(n / 10 << 4 | n % 10);
    return carry;
}

static void rtc_second(NeoRtc *r)
{
    static const uint8_t days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (!bcd_inc(&r->time[0], 60, 0) || !bcd_inc(&r->time[1], 60, 0) || !bcd_inc(&r->time[2], 24, 0))
        return;
    r->time[4] = (uint8_t)((r->time[4] & 0xf0) | ((r->time[4] & 15) + 1) % 7);
    unsigned month = r->time[4] >> 4, year = (r->time[5] >> 4) * 10 + (r->time[5] & 15);
    unsigned length = month >= 1 && month <= 12 ? days[month - 1] + (month == 2 && year % 4 == 0) : 31;
    if (!bcd_inc(&r->time[3], length, 1))
        return;
    month = month % 12 + 1;
    r->time[4] = (uint8_t)(month << 4 | (r->time[4] & 15));
    if (month == 1)
        bcd_inc(&r->time[5], 100, 0);
}

static void rtc_catch_up(NeoMachine *s)
{
    while (s->cpu.cycles >= s->rtc.second_clock) {
        if (s->rtc.mode != 2)  /* time set stops the clock */
            rtc_second(&s->rtc);
        s->rtc.second_clock += CPU_HZ;
    }
}

/* TP and the data output: square waves MAME starts by toggling at once, so
 * their phase carries over from the level before the command. */
static unsigned wave_toggles(const NeoWave *w, uint64_t t)
{
    /* exact: a rounded period drifts by whole toggles over a few seconds at 4096 Hz */
    return w->rate && t >= w->start ? (unsigned)(1 + (t - w->start) * w->rate / (CPU_HZ * 60ull)) : 0;
}

static unsigned wave_level(const NeoWave *w, uint64_t t) { return (w->base ^ wave_toggles(w, t)) & 1; }

static void wave_start(NeoWave *w, uint64_t t, uint32_t rate)
{
    w->base = (uint8_t)wave_level(w, t);
    w->start = t;
    w->rate = rate;
}

static void wave_stop(NeoWave *w, unsigned level)
{
    w->rate = 0;
    w->base = (uint8_t)level;
}

/* Sets the level, keeping a running wave's schedule (MAME sets m_data_out). */
static void wave_set(NeoWave *w, uint64_t t, unsigned level) { w->base = (uint8_t)((level ^ wave_toggles(w, t)) & 1); }

static unsigned rtc_tp(const NeoMachine *s) { return wave_level(&s->rtc.tp, s->cpu.cycles); }

static unsigned rtc_data(NeoMachine *s)
{
    rtc_catch_up(s);
    return wave_level(&s->rtc.data, s->cpu.cycles);
}

static void rtc_write(NeoMachine *s, uint8_t v)
{
    NeoRtc *r = &s->rtc;
    uint64_t now = s->cpu.cycles;
    rtc_catch_up(s);
    r->data_in = v & 1;
    unsigned clk = v >> 1 & 1, stb = v >> 2 & 1;
    if (clk && !r->clk) {
        unsigned in = r->shift[6] & 1;
        r->shift[6] = (uint8_t)(r->shift[6] >> 1 | r->data_in << 3);
        if (r->mode == 1) {
            for (int i = 0; i < 6; ++i)
                r->shift[i] = (uint8_t)(r->shift[i] >> 1 | (i == 5 ? in : r->shift[i + 1] & 1) << 7);
            wave_set(&r->data, now, r->shift[0] & 1);
        }
    }
    if (stb && !r->stb) {
        r->mode = r->shift[6];
        switch (r->mode) {
        case 0:  /* register hold: 1 Hz data out, 64 Hz TP */
            wave_start(&r->data, now, 2 * 60);
            wave_start(&r->tp, now, 2 * 64 * 60);
            break;
        case 1:
            wave_stop(&r->data, r->shift[0] & 1);
            break;
        case 2:
            memcpy(r->time, r->shift, sizeof(r->time));
            wave_stop(&r->data, r->shift[0] & 1);
            break;
        case 3:  /* the uPD4990A pulses data out at 1 Hz */
            memcpy(r->shift, r->time, sizeof(r->time));
            wave_start(&r->data, now, 2 * 60);
            break;
        case 4: case 5: case 6: case 7: {
            static const uint32_t hz[4] = {64, 256, 2048, 4096};
            wave_start(&r->tp, now, 2 * 60 * hz[r->mode - 4]);
            break;
        }
        case 8: case 9: case 10: case 11: {
            static const uint32_t seconds[4] = {1, 10, 30, 60};
            wave_start(&r->tp, now, 2 * 60 / seconds[r->mode - 8]);
            break;
        }
        }
    }
    r->clk = (uint8_t)clk;
    r->stb = (uint8_t)stb;
}

/* ---- the Z80 and the YM2610's timers ---- */

/* YM2610 samples up to the Z80's time. */
static void ym_catch_up(NeoMachine *s)
{
    while (s->sample_due <= s->audio.tstates) {
        int16_t out[2];
        ym2610_sample(&s->ym, out);
        if (s->sample_count < NEOGEO_AUDIO_MAX) {
            s->samples[2 * s->sample_count] = out[0];
            s->samples[2 * s->sample_count + 1] = out[1];
            ++s->sample_count;
        }
        s->sample_due += YM2610_SAMPLE_TSTATES;
        ++s->samples_made;
    }
}

unsigned neogeo_take_audio(NeoMachine *s, int16_t *out, unsigned max)
{
    unsigned n = s->sample_count < max ? s->sample_count : max;
    memcpy(out, s->samples, n * 2 * sizeof(*out));
    memmove(s->samples, s->samples + 2 * n, (s->sample_count - n) * 2 * sizeof(*out));
    s->sample_count -= n;
    return n;
}

static void update_nmi(NeoMachine *s)
{
    uint8_t line = s->command_pending && s->nmi_enabled;
    if (line && !s->nmi_line)
        z80_nmi(&s->audio);
    s->nmi_line = line;
}

static void audio_run(NeoMachine *s)
{
    Z80 *z = &s->audio;
    uint64_t until = s->cpu.cycles / 3;
    while (z->tstates < until) {
        ym_catch_up(s);
        if (ym2610_irq(&s->ym) && z80_interrupt(z))
            continue;
        z80_step(z);
    }
}

static uint8_t audio_byte(const uint8_t *rom, size_t size, size_t at)
{
    return rom && at < size ? rom[at] : 0xff;
}

uint8_t z80_read(Z80 *z, uint16_t a)
{
    NeoMachine *s = z->bus;
    if (a < 0x8000)
        return s->latch & 0x20 || !s->audio_bios ? audio_byte(s->audio_rom, s->audio_size, a)
                                                 : audio_byte(s->audio_bios, s->audio_bios_size, a);
    if (a >= 0xf800)
        return s->audio_ram[a & 0x7ff];
    unsigned window = a >= 0xf000 ? 0 : a >= 0xe000 ? 1 : a >= 0xc000 ? 2 : 3;
    static const uint16_t masks[4] = {0x7ff, 0xfff, 0x1fff, 0x3fff};
    return audio_byte(s->audio_rom, s->audio_size, s->audio_bank[window] + (a & masks[window]));
}

uint8_t z80_fetch(Z80 *z, uint16_t pc) { return z80_read(z, pc); }

void z80_write(Z80 *z, uint16_t a, uint8_t v)
{
    NeoMachine *s = z->bus;
    if (a >= 0xf800)
        s->audio_ram[a & 0x7ff] = v;
}

static void audio_bank(NeoMachine *s, unsigned window, unsigned bank)
{
    uint32_t mask = s->audio_size > 0x10000 ? (uint32_t)(s->audio_size - 0x10000 - 1) & 0x3ffff : 0;
    s->audio_bank[window] = 0x10000 + ((bank << (11 + window)) & mask);
}

uint8_t z80_in(Z80 *z, uint16_t port)
{
    NeoMachine *s = z->bus;
    switch (port & 0xff) {
    case 0x00:
        s->command_pending = 0;
        update_nmi(s);
        return s->sound_command;
    case 0x04: case 0x05: case 0x06: case 0x07:
        ym_catch_up(s);
        return ym2610_read(&s->ym, port & 3);
    }
    if ((port & 0x0f) >= 0x08 && (port & 0x0f) <= 0x0b) {
        audio_bank(s, port & 3, port >> 8);
        return 0;
    }
    return 0xff;
}

void z80_out(Z80 *z, uint16_t port, uint8_t v)
{
    NeoMachine *s = z->bus;
    switch (port & 0xff) {
    case 0x00:
        s->sound_command = 0;
        return;
    case 0x04: case 0x05: case 0x06: case 0x07:
        ym_catch_up(s);
        if (s->ym_trace)
            s->ym_trace(s->ym_trace_context, s->samples_made, port & 3, v);
        ym2610_write(&s->ym, port & 3, v);
        return;
    case 0x08: case 0x18:
        s->nmi_enabled = !(port & 0x10);
        update_nmi(s);
        return;
    case 0x0c:
        s->sound_reply = v;
        return;
    }
}

void z80_idle(Z80 *z, uint16_t a, unsigned n) { (void)z; (void)a; (void)n; }
uint8_t z80_irq_ack(Z80 *z) { (void)z; return 0xff; }

/* ---- the 68000 bus ---- */

static uint16_t rom_word(const uint8_t *rom, size_t size, size_t at)
{
    return rom && at + 1 < size ? be16(rom + at) : 0xffff;
}

static uint16_t unmapped(NeoMachine *s)
{
    /* the last word on the bus, nearly always the prefetched opcode */
    return s->cpu.ir;
}

/* shortcut: only the AES has the card; MAME also gives the MVS a slot, left out to keep its frames as they are */
static int memory_card(const NeoMachine *s) { return s->aes && s->card_inserted; }

static uint16_t video_control(const NeoMachine *s)
{
    uint64_t k = (s->cpu.cycles - s->frame_start) / NEOGEO_LINE_CLOCKS;
    unsigned line = (unsigned)((VBLANK_LINE + (k < NEOGEO_LINES ? k : NEOGEO_LINES - 1)) % NEOGEO_LINES);
    unsigned v = line + 0x100;
    if (v >= 0x200)
        v -= NEOGEO_LINES;
    return (uint16_t)(v << 7 | (s->anim_counter & 7));
}

uint16_t m68k_read(M68k *c, uint32_t a, unsigned fc, unsigned strobe)
{
    (void)fc;
    NeoMachine *s = c->bus;
    a &= 0xfffffe;
    uint16_t value;
    if (s->cart.type && a >= 0x80 && neogeo_cart_read(s, a, &value))
        return value;
    if (a < 0x80)
        return s->latch & 2 ? rom_word(s->program, s->program_size, a) : rom_word(s->bios, s->bios_size, a);
    if (a < 0x100000)
        return rom_word(s->program, s->program_size, a);
    if (a < 0x200000)
        return be16(s->work + (a & 0xffff));
    if (a < 0x300000)
        return rom_word(s->program, s->program_size, s->bank_base + (a & 0xfffff));
    if (a < 0x400000) {
        switch (a >> 17 & 7) {
        case 0: /* 0x300000: P1 and the DIP switches, 0x300080 the test button (the AES has neither) */
            if (s->aes)  /* a joystick holds bit 7 low while its select output 2 is high; the BIOS looks for it */
                return (uint16_t)((s->p1 & (s->ctrl_sel & 4 ? 0x7f : 0xff)) << 8);
            return a & 0x80 ? s->test : (uint16_t)(s->p1 << 8 | 0xff);
        case 1: /* 0x320000; the AES has no coin slots or calendar */
            audio_run(s);
            if (s->aes)
                return (uint16_t)(s->sound_reply << 8);
            return (uint16_t)(s->sound_reply << 8 | rtc_data(s) << 7 | rtc_tp(s) << 6 | s->coins);
        case 2: /* 0x340000 */
            if (s->aes)
                return (uint16_t)((s->p2 & (s->ctrl_sel & 0x20 ? 0x7f : 0xff)) << 8);
            return (uint16_t)(s->p2 << 8 | 0xff);
        case 4: /* 0x380000: start, select; bits 12-14 0 with a memory card in (writable);
                 * bit 15 the board, 1 MVS, 0 AES */
            return (uint16_t)((s->aes ? 0 : 0x8000) | (memory_card(s) ? 0 : 0x7000) | (s->system & 15) << 8 | 0xff);
        case 6: /* 0x3c0000 */
            if (strobe == 1)
                return unmapped(s) & 0xff;
            switch (a >> 1 & 3) {
            case 2: return s->vram_modulo;
            case 3: return video_control(s);
            default: return s->vram_buffer;
            }
        default:
            return unmapped(s);
        }
    }
    if (a < 0x800000)
        return s->palette[(s->latch >> 7 & 1) * 0x1000 + (a >> 1 & 0xfff)];
    if (a >= 0x800000 && a < 0xc00000 && s->aes) {  /* the memory card, on the upper byte strobe */
        c->cycles += 2;  /* a wait state */
        return strobe & 2 && memory_card(s) && s->latch & 0x10 ? (uint16_t)(0xff00 | s->card[a >> 1 & 0x7ff]) : 0xffff;
    }
    if (a >= 0xc00000 && a < 0xd00000)
        return rom_word(s->bios, s->bios_size, a & 0x1ffff);
    if (a >= 0xd00000 && a < 0xe00000 && !s->aes)  /* the MVS's backup RAM */
        return be16(s->sram + (a & 0xffff));
    return unmapped(s);
}

static void store(uint8_t *p, uint16_t v, unsigned strobe)
{
    if (strobe & 2) p[0] = (uint8_t)(v >> 8);
    if (strobe & 1) p[1] = (uint8_t)v;
}

static void latch_write(NeoMachine *s, unsigned offset)
{
    unsigned bit = offset & 7, value = offset >> 3 & 1;
    s->latch = (uint8_t)((s->latch & ~(1u << bit)) | value << bit);
}

static void bank_select(NeoMachine *s, uint16_t v)
{
    unsigned bank = v & 7;
    if (s->program_size <= 0x100000 && bank)
        return;
    if ((bank + 1) * 0x100000u >= s->program_size)
        bank = 0;
    s->bank_base = (bank + 1) * 0x100000u;
}

void m68k_write(M68k *c, uint32_t a, uint16_t v, unsigned fc, unsigned strobe)
{
    (void)fc;
    NeoMachine *s = c->bus;
    a &= 0xfffffe;
    if (s->cart.type && neogeo_cart_write(s, a, v, strobe))
        return;
    if (a >= 0x100000 && a < 0x200000) {
        store(s->work + (a & 0xffff), v, strobe);
    } else if (a >= 0x2ffff0 && a < 0x300000) {
        bank_select(s, v);
    } else if (a >= 0x300000 && a < 0x400000) {
        switch (a >> 17 & 7) {
        case 0:
            if (strobe & 1 && !s->aes)
                s->watchdog_due = c->cycles + WATCHDOG_CLOCKS;
            break;
        case 1:
            if (strobe & 2) {
                audio_run(s);
                s->sound_command = (uint8_t)(v >> 8);
                s->command_pending = 1;
                update_nmi(s);
            }
            break;
        case 4:
            if ((strobe & 1) && ((a & 0xff) >> 1 & 0x78) == 0x28)
                rtc_write(s, (uint8_t)v);
            if ((strobe & 1) && ((a & 0xff) >> 1 & 0x38) == 0 && s->aes)  /* the controller select outputs */
                s->ctrl_sel = (uint8_t)(v & 0x3f);
            break;
        case 5:
            if (strobe & 1)
                latch_write(s, (a & 0x1f) >> 1);
            break;
        case 6:
            if (strobe == 1)
                break;
            switch (a >> 1 & 7) {
            case 0: case 1: case 2:
                neogeo_vram_write(s, a >> 1 & 3, v);
                break;
            case 3:
                s->anim_speed = (uint8_t)(v >> 8);
                s->anim_disabled = v >> 3 & 1;
                s->irq2_control = v & 0xf0;
                break;
            case 4:
                s->display_counter = (s->display_counter & 0xffff) | (uint32_t)v << 16;
                break;
            case 5:
                s->display_counter = (s->display_counter & 0xffff0000u) | v;
                if (s->irq2_control & IRQ2_LOAD_RELATIVE)
                    arm_display_timer(s, c->cycles);
                break;
            case 6:
                s->irq_pending &= (uint8_t)~(v & 7);
                update_ipl(s);
                break;
            }
            break;
        }
    } else if (a >= 0x400000 && a < 0x800000) {
        neogeo_palette_write(s, (s->latch >> 7 & 1) * 0x1000 + (a >> 1 & 0xfff), v);
    } else if (a >= 0x800000 && a < 0xc00000 && s->aes) {
        c->cycles += 2;
        if (strobe & 2 && memory_card(s) && (s->latch & 0x0c) == 0x08)  /* lock 1 off, unlock 2 on */
            s->card[a >> 1 & 0x7ff] = (uint8_t)v;
    } else if (a >= 0xd00000 && a < 0xe00000 && (s->latch & 0x40) && !s->aes) {
        store(s->sram + (a & 0xffff), v, strobe);
    }
}

void m68k_idle(M68k *c, unsigned clocks) { (void)c; (void)clocks; }
void m68k_aborted(M68k *c, uint32_t a, unsigned fc, unsigned strobe, int write)
{ (void)c; (void)a; (void)fc; (void)strobe; (void)write; }
int m68k_iack(M68k *c, int level) { (void)c; (void)level; return -1; }  /* held until acknowledged */
void m68k_reset_out(M68k *c) { (void)c; }

/* ---- the machine ---- */

void neogeo_machine_reset(NeoMachine *s)
{
    s->latch = 0;
    s->nmi_enabled = s->nmi_line = s->command_pending = 0;
    s->bank_base = s->program_size > 0x100000 ? 0x100000 : 0;
    static const uint8_t banks[4] = {0x1e, 0x0e, 0x06, 0x02};
    for (unsigned w = 0; w < 4; ++w)
        audio_bank(s, w, banks[w]);
    s->watchdog_due = s->aes ? UINT64_MAX : s->cpu.cycles + WATCHDOG_CLOCKS;  /* the AES has none */
    update_ipl(s);
    neogeo_cart_reset(&s->cart);
    ym2610_reset(&s->ym, s->ym.rom_a, s->ym.rom_a_size, s->ym.rom_b, s->ym.rom_b_size);
    uint64_t tstates = s->audio.tstates;
    z80_reset(&s->audio);
    s->audio.tstates = tstates;
    uint64_t cycles = s->cpu.cycles;
    m68k_reset(&s->cpu);
    s->cpu.cycles = cycles;
}

int neogeo_machine_init(NeoMachine *s, RomSet *rom)
{
    memset(s, 0, sizeof(*s));
    if (neogeo_cart_init(&s->cart, rom))
        return -1;
    size_t zoom_size;
    s->game = rom->game;
    s->program = region(rom, "maincpu", &s->program_size);
    s->bios = rom_region(rom, "mainbios", &s->bios_size);
    s->audio_bios = rom_region(rom, "audiobios", &s->audio_bios_size);
    s->audio_rom = region(rom, "audiocpu", &s->audio_size);
    s->fix = region(rom, "fixed", &s->fix_size);
    s->fix_bios = rom_region(rom, "fixedbios", &s->fix_bios_size);
    s->aes = !s->fix_bios;
    s->sprites = region(rom, "sprites", &s->sprite_size);
    for (s->sprite_mask = 1; s->sprite_mask < s->sprite_size * 2; s->sprite_mask <<= 1)
        ;
    --s->sprite_mask;
    s->code_size = neogeo_code_size(s);
    s->zoom = rom_region(rom, "spritegen:zoomy", &zoom_size);
    if (!s->bios || s->bios_size < 0x20000 || !s->zoom || zoom_size < 0x10000)
        return -1;
    size_t a_size, b_size;
    const uint8_t *a = region(rom, "ymsnd:adpcma", &a_size), *b = region(rom, "ymsnd:adpcmb", &b_size);
    if (!b)  /* without its own ADPCM-B ROM a set reads the ADPCM-A one */
        b = a, b_size = a_size;
    ym2610_reset(&s->ym, a, a_size, b, b_size);
    for (unsigned i = 0; i < 0x2000; ++i)
        neogeo_palette_write(s, i, 0);
    s->p1 = s->p2 = 0xff;
    s->system = 0x0f;
    s->coins = 0x1f;  /* coins, service and coins 3 and 4 released; no 4-slot sense */
    s->test = 0xff80; /* the test button released */
    s->rtc.time[3] = 0x01;
    s->rtc.time[4] = 0x13;  /* 1 January, a Thursday */
    s->rtc.time[5] = 0x26;
    s->rtc.second_clock = CPU_HZ;
    s->irq_pending = IRQ3;  /* at power-on, not on a reset */
    s->cpu.bus = s->audio.bus = s;
    neogeo_machine_reset(s);
    return 0;
}

uint32_t neogeo_code_size(const NeoMachine *s)
{
    switch (s->cart.type) {
    case CART_KOF98: case CART_KF2K3BL: case CART_KF2K3UPL: case CART_SBP: case CART_KOF10TH:
        return 0;  /* overlays, nibble swaps and banks over the fixed ROM */
    default:
        return (uint32_t)(s->program_size < 0x100000 ? s->program_size & ~1u : 0x100000);
    }
}

int neogeo_machine_set_recomp(NeoMachine *s, const NeoRecomp *program)
{
    uint32_t hash = 2166136261u;
    s->code_size = neogeo_code_size(s);
    for (uint32_t i = 0; i < s->code_size; ++i)
        hash = (hash ^ s->program[i]) * 16777619u;
    s->recomp = program && s->code_size && hash == program->opcode_hash ? program : NULL;
    return s->recomp != NULL;
}

static void run_until(NeoMachine *s, uint64_t until)
{
    M68k *c = &s->cpu;
    s->deadline = until;
    while (c->cycles < until && !c->halted) {
        if (s->irq2_due && c->cycles >= s->irq2_due) {
            uint64_t due = s->irq2_due;
            s->irq2_due = 0;
            if (s->irq2_control & IRQ2_ENABLE) {
                s->irq_pending |= IRQ_DISPLAY;
                update_ipl(s);
            }
            if (s->irq2_control & IRQ2_AUTOLOAD_REPEAT)
                arm_display_timer(s, due);
        }
        if (c->cycles >= s->watchdog_due) {  /* to the instruction: games reset this way, and the calendar sees it */
            audio_run(s);
            neogeo_machine_reset(s);
        }
        uint32_t pc = (c->pc - 4) & 0xffffff;
        NeoRecompFn block = NULL;
        if (pc < s->code_size && pc >= 0x80 && !(pc & 1)) {
            if (s->recomp && !NEOGEO_STOP(s, c) && c->ir == be16(s->program + pc))
                block = s->recomp->lookup(pc);
            if (!block && s->executed && !c->stopped && !c->trace && !c->ipl && !c->ipl_seen)
                s->executed[pc] = 1;
        }
        const volatile uint64_t before = c->cycles;  /* volatile: kept across the longjmp */
        if (block) {
            if (!setjmp(c->abort))
                block(c);
            s->native_clocks += c->cycles - before;
        } else {
            m68k_step(c);
        }
        if (s->overclock > 100) {  /* a faster 68000: its work costs less of the machine's time */
            uint64_t scaled = (c->cycles - before) * 100 + s->overclock_rest;
            c->cycles = before + scaled / s->overclock;
            s->overclock_rest = (uint32_t)(scaled % s->overclock);
        }
    }
}

void neogeo_machine_frame(NeoMachine *s)
{
    /* Frames run from vblank to vblank, as MAME's screen does from power-on:
     * games time things against the first vblank. */
    for (unsigned k = 0; k < NEOGEO_LINES; ++k) {
        unsigned line = (VBLANK_LINE + k) % NEOGEO_LINES;
        uint64_t start = s->frame_start + (uint64_t)k * NEOGEO_LINE_CLOCKS;
        run_until(s, start);
        if (line && k)
            neogeo_draw_line(s, line - 1);
        neogeo_parse_sprites(s, line);
        if (line == ANIMATION_LINE) {
            if (!s->anim_frame) {
                s->anim_frame = s->anim_speed;
                ++s->anim_counter;
            } else {
                --s->anim_frame;
            }
        }
        if (line == VBLANK_LINE) {
            run_until(s, start + VBLANK_IRQ_CLOCKS);
            s->irq_pending |= IRQ_VBLANK;
            update_ipl(s);
            run_until(s, start + VBLANK_RELOAD_CLOCKS);
            if (s->irq2_control & IRQ2_AUTOLOAD_VBLANK)
                arm_display_timer(s, start + VBLANK_RELOAD_CLOCKS);
        }
        run_until(s, start + NEOGEO_LINE_CLOCKS);
        audio_run(s);
        if (s->cpu.cycles >= s->watchdog_due)
            neogeo_machine_reset(s);
    }
    s->frame_start += NEOGEO_FRAME_CLOCKS;
    neogeo_draw_line(s, VBLANK_LINE - 1);
    ++s->frames;
}

int neogeo_open_embedded(const NeoEmbedded *embedded, RomSet *rom)
{
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, embedded->id);
    *rom = (RomSet){0};
    if (!game || !(rom->regions = calloc(game->count, sizeof(*rom->regions))))
        return -1;
    rom->game = game;
    for (size_t i = 0; i < game->count; ++i) {
        size_t size = game->regions[i].size;
        if (!size || !embedded->regions[i])
            continue;
        if (!(rom->regions[i] = malloc(size))) {
            rom_unload(rom);
            return -1;
        }
        for (size_t at = 0; at < size; at += NEOGEO_EMBED_CHUNK) {
            size_t chunk = size - at < NEOGEO_EMBED_CHUNK ? size - at : NEOGEO_EMBED_CHUNK;
            memcpy(rom->regions[i] + at, embedded->regions[i] + at + at / NEOGEO_EMBED_CHUNK, chunk);
        }
    }
    return 0;
}
