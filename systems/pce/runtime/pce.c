/* The PC Engine machine (pce.h). Memory map, timer, interrupt controller
 * and I/O port as in Charles MacDonald's pcetech.txt and Mesen2's PCE
 * core (from memory); the HuCard mappings as MAME's pce_cart. */
#include "pce.h"

#include "recomp_rt.h"
#include "zip.h"  /* zip_crc32 */

#include <stdlib.h>
#include <string.h>

enum { TIMER_CLOCKS = 3072 };  /* the timer counts at the fast CPU clock / 1024 */

static void update_irq(Pce *m) {
    uint8_t lines = (uint8_t)((vdc_irq(&m->video) ? HUC_IRQ1 : 0) | (m->timer_irq ? HUC_TIMER : 0));
    m->cpu.irq = lines & ~m->irq_mask & 7;
}

static void tick(Pce *m, unsigned clocks) {
    m->clock += clocks;
    m->psg_rest += clocks;
    m->audio_count += psg_run(&m->psg, m->psg_rest / 6, m->audio + m->audio_count * 2, PCE_AUDIO_MAX - m->audio_count);
    m->psg_rest %= 6;
    if (m->timer_on) {
        m->timer_clock += clocks;
        while (m->timer_clock >= TIMER_CLOCKS) {
            m->timer_clock -= TIMER_CLOCKS;
            if (m->timer_count) {
                m->timer_count--;
            } else {
                m->timer_count = m->timer_reload;
                m->timer_irq = 1;
            }
        }
    }
    for (;;) {
        uint64_t start = m->line_end - PCE_LINE_CLOCKS;
        if (m->point == 0 && m->clock >= start + DISPLAY_AT) {
            video_display_point(&m->video, m->line);
            m->point = 1;
        } else if (m->point == 1 && m->clock >= start + RASTER_AT) {
            video_raster_point(&m->video);
            m->point = 2;
        } else if (m->point == 2 && m->clock >= m->line_end) {
            video_line(&m->video, m->line);
            m->line_end += PCE_LINE_CLOCKS;
            m->point = 0;
            if (++m->line == PCE_LINES) m->line = 0, m->frame_done = 1;
        } else {
            break;
        }
    }
    update_irq(m);
}

/* The machine lags behind the CPU: only huc6280_clock and the I/O page run
 * it, before anything that can change what the CPU sees. `budget` is what
 * cpu.wait started from, so the clocks not run yet are budget - wait. */
static void sync(Pce *m) {
    int32_t behind = m->budget - m->cpu.wait;
    m->budget = m->cpu.wait = 0;
    if (behind) tick(m, (unsigned)behind);
}

/* Sets cpu.wait to the next point of the line or the timer's end. */
static void schedule(Pce *m) {
    uint64_t start = m->line_end - PCE_LINE_CLOCKS;
    uint64_t at = m->point == 0 ? start + DISPLAY_AT : m->point == 1 ? start + RASTER_AT : m->line_end;
    int32_t n = (int32_t)(at - m->clock);
    if (m->timer_on) {
        int32_t timer = TIMER_CLOCKS * (m->timer_count + 1) - (int32_t)m->timer_clock;
        if (timer < n) n = timer;
    }
    m->budget = m->cpu.wait = n;
}

void huc6280_clock(Huc6280 *c) {
    Pce *m = c->bus;
    sync(m);
    schedule(m);
}

static unsigned cycle(const Pce *m) { return (unsigned)m->cpu.step[m->cpu.fast]; }

static void map_rom(Pce *m) {
    for (unsigned b = 0; b < 128; b++) {
        size_t off;
        if (m->sf2)
            off = b < 0x40 ? b * 0x2000u : (size_t)m->sf2 * 0x80000u + (b - 0x40) * 0x2000u;  /* sf2: 1-4 */
        else if (m->rom_size == 0x60000)  /* 384 KB: 256 KB at $00-$3F, 128 KB at $40-$7F */
            off = b < 0x40 ? (b & 0x1F) * 0x2000u : 0x40000u + (b & 0x0F) * 0x2000u;
        else
            off = (b * 0x2000u) % m->rom_size;
        m->cpu.read_map[b] = m->rom + off % m->rom_size;
    }
    if (m->populous)
        for (unsigned b = 0; b < 4; b++) m->cpu.read_map[0x40 + b] = m->cpu.write_map[0x40 + b] = m->cart_ram + b * 0x2000;
}

static uint8_t reverse(uint8_t b) {
    b = (uint8_t)((b & 0xF0) >> 4 | (b & 0x0F) << 4);
    b = (uint8_t)((b & 0xCC) >> 2 | (b & 0x33) << 2);
    return (uint8_t)((b & 0xAA) >> 1 | (b & 0x55) << 1);
}

int pce_load(Pce *m, const uint8_t *data, size_t size) {
    memset(m, 0, sizeof *m);
    if (size % 0x2000 == 512) data += 512, size -= 512;  /* a copier's header */
    if (!size || size % 0x2000) return -1;
    m->rom = malloc(size);
    if (!m->rom) return -1;
    memcpy(m->rom, data, size);
    m->rom_size = size;
    /* The reset vector's high byte must point into $E000-$FFFF (bank 0 at MPR7). */
    if (m->rom[0x1FFF] < 0xE0 && reverse(m->rom[0x1FFF]) >= 0xE0)
        for (size_t i = 0; i < size; i++) m->rom[i] = reverse(m->rom[i]);
    m->sf2 = size > 0x100000 ? 1 : 0;
    m->crc = zip_crc32(m->rom, size);
    m->recomp_on = pce_recomp_program && pce_recomp_program->crc == m->crc;
    m->populous = m->crc == 0x083C956A || m->crc == 0x0A9ADE99;  /* MAME's software list */
    static const uint8_t formatted[8] = {'H', 'U', 'B', 'M', 0x00, 0x88, 0x10, 0x80};  /* as the CD System Card formats it (MAME) */
    memcpy(m->bram, formatted, sizeof formatted);
    map_rom(m);
    for (unsigned b = 0; b < 8; b++) m->cpu.read_map[0x80 + b] = m->cpu.write_map[0x80 + b] = m->cd_ram + b * 0x2000;
    for (unsigned b = 0xF8; b <= 0xFB; b++) m->cpu.read_map[b] = m->cpu.write_map[b] = m->ram;
    m->cpu.step[0] = 12, m->cpu.step[1] = 3;
    pce_reset(m);
    return 0;
}

void pce_free(Pce *m) {
    free(m->rom);
    m->rom = NULL;
}

void pce_reset(Pce *m) {
    video_reset(&m->video);
    psg_reset(&m->psg);
    m->timer_on = m->timer_irq = 0;
    m->irq_mask = 0;
    m->bram_locked = 1;
    m->line = 0;
    m->point = 0;
    m->line_end = m->clock + PCE_LINE_CLOCKS;
    m->cpu.bus = m;
    m->cpu.irq = m->cpu.pending = 0;
    schedule(m);
    huc6280_reset(&m->cpu);
}

static int io_page(uint32_t a) { return a >> 13 == 0xFF; }

uint8_t huc6280_read(Huc6280 *c, uint32_t a) {
    Pce *m = c->bus;
    unsigned bank = a >> 13, off = a & 0x1FFF;
    uint8_t v = 0xFF;
    sync(m);
    if (bank == 0xF7) {
        if (off < 0x800 && !m->bram_locked) v = m->bram[off];
    } else if (io_page(a)) {
        if (off < 0x800 && c->fast) tick(m, 3);  /* VDC and VCE: one wait cycle at high speed */
        if (off < 0x400) v = vdc_read(&m->video, off);
        else if (off < 0x800) v = vce_read(&m->video, off);
        else if (off < 0xC00) v = m->io_buffer;  /* the PSG (P3) */
        else if (off < 0x1000) {
            /* In the last 5 cycles before 0 expires the counter has rolled
             * under to $7F, before the reload lands (Mesen2; Battle Royale
             * waits for it with a reload of 0). */
            unsigned count = m->timer_on && !m->timer_count && m->timer_clock >= TIMER_CLOCKS - 5 * 3 ? 0x7F : m->timer_count;
            v = m->io_buffer = (uint8_t)((m->io_buffer & 0x80) | count);
        }
        else if (off < 0x1400) {
            unsigned nibble = 0;
            if (!m->pad_clr) nibble = m->pad_sel ? (m->pad >> 4) : (m->pad & 15);
            /* bit 7 reads 0, as in MAME (its CD-ROM signal); Kore ga Pro Yakyuu stops on 1 */
            v = m->io_buffer = (uint8_t)((m->japan ? 0x40 : 0) | 0x30 | (~nibble & 15));
        } else if (off < 0x1800) {
            if ((off & 3) == 2) v = m->io_buffer = (uint8_t)((m->io_buffer & 0xF8) | m->irq_mask);
            else if ((off & 3) == 3)
                v = m->io_buffer = (uint8_t)((m->io_buffer & 0xF8) | (vdc_irq(&m->video) ? HUC_IRQ1 : 0) | (m->timer_irq ? HUC_TIMER : 0));
            else v = m->io_buffer;
        } else if (off < 0x1C00) {  /* the CD-ROM interface: only the backup RAM's lock */
            v = 0;
            if ((off & 15) == 3) m->bram_locked = 1;
            else if ((off & 15) == 7) v = m->bram_locked ? m->bram_status & 0x7F : m->bram_status | 0x80;
        }
    }
    tick(m, cycle(m));
    schedule(m);
    return v;
}

void huc6280_write(Huc6280 *c, uint32_t a, uint8_t v) {
    Pce *m = c->bus;
    unsigned bank = a >> 13, off = a & 0x1FFF;
    sync(m);
    if (bank < 0x80) {
        if (m->sf2 && off >= 0x1FF0 && off <= 0x1FF3) {
            m->sf2 = (int)(off & 3) + 1;
            map_rom(m);
        }
    } else if (bank == 0xF7) {
        if (off < 0x800 && !m->bram_locked) m->bram[off] = v;
    } else if (io_page(a)) {
        if (off < 0x800 && c->fast) tick(m, 3);
        if (off >= 0x1800 && off < 0x1C00 && (off & 15) == 7) {
            if (v & 0x80) m->bram_locked = 0;
            m->bram_status = v;
        }
        if (off < 0x400) vdc_write(&m->video, off, v);
        else if (off < 0x800) vce_write(&m->video, off, v);
        else {
            if (off < 0xC00) psg_write(&m->psg, off, v);
            m->io_buffer = v;
            if (off >= 0xC00 && off < 0x1000) {
                if (!(off & 1)) {
                    m->timer_reload = v & 0x7F;
                } else if ((v & 1) != m->timer_on) {
                    m->timer_on = v & 1;
                    if (m->timer_on) m->timer_count = m->timer_reload, m->timer_clock = 0;
                }
            } else if (off >= 0x1000 && off < 0x1400) {
                m->pad_sel = v & 1, m->pad_clr = v >> 1 & 1;
            } else if (off >= 0x1400 && off < 0x1800) {
                if ((off & 3) == 2) {
                    /* The CPU samples IRQs before the mask write takes effect. */
                    tick(m, cycle(m));
                    m->irq_mask = v & 7;
                    m->budget = m->cpu.wait = 1;  /* the next cycle runs the machine: the mask counts from then */
                    return;
                }
                if ((off & 3) == 3) m->timer_irq = 0;
            }
        }
    }
    tick(m, cycle(m));
    schedule(m);
}

/* One recompiled block, instruction or interrupt entry. */
static void step(Pce *m) {
    if (huc6280_interrupt(&m->cpu)) return;
    uint64_t before = m->cpu.cycles;
    uint16_t pc = m->cpu.pc;
    unsigned page = pce_page_at(m, pc);
    PceRecompFn f = m->recomp_on && page != ~0u ? pce_recomp_program->lookup(pc, page) : NULL;
    if (f) {
        f(&m->cpu);
        m->cycles_native += m->cpu.cycles - before;
    } else {
        if (m->misses && page != ~0u) m->misses[pce_code_index(page, pc)] = 1;
        huc6280_step(&m->cpu);
        m->cycles_interp += m->cpu.cycles - before;
    }
}

void pce_frame(Pce *m, uint8_t pad) {
    m->pad = pad;
    m->frame_done = 0;
    while (!m->frame_done) step(m);
    if (m->budget != m->cpu.wait) huc6280_clock(&m->cpu);  /* up to date between frames */
}

unsigned pce_take_audio(Pce *m, int16_t *out, unsigned max) {
    unsigned n = m->audio_count < max ? m->audio_count : max;
    memcpy(out, m->audio, n * 4u);
    memmove(m->audio, m->audio + n * 2, (m->audio_count - n) * 4u);
    m->audio_count -= n;
    return n;
}
