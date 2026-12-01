/* The PC Engine machine (pce.h). Memory map, timer, interrupt controller
 * and I/O port as in Charles MacDonald's pcetech.txt and Mesen2's PCE
 * core (from memory); the HuCard mappings as MAME's pce_cart. */
#include "pce.h"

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

static unsigned cycle(const Pce *m) { return m->cpu.fast ? 3 : 12; }

static void map_rom(Pce *m) {
    for (unsigned b = 0; b < 128; b++) {
        size_t off;
        if (m->sf2)
            off = b < 0x40 ? b * 0x2000u : (size_t)m->sf2 * 0x80000u + (b - 0x40) * 0x2000u;  /* sf2: 1-4 */
        else if (m->rom_size == 0x60000)  /* 384 KB: 256 KB at $00-$3F, 128 KB at $40-$7F */
            off = b < 0x40 ? (b & 0x1F) * 0x2000u : 0x40000u + (b & 0x0F) * 0x2000u;
        else
            off = (b * 0x2000u) % m->rom_size;
        m->bank[b] = m->rom + off % m->rom_size;
    }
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
    uint32_t crc = zip_crc32(m->rom, size);
    m->populous = crc == 0x083C956A || crc == 0x0A9ADE99;  /* MAME's software list */
    static const uint8_t formatted[8] = {'H', 'U', 'B', 'M', 0x00, 0x88, 0x10, 0x80};  /* as the CD System Card formats it (MAME) */
    memcpy(m->bram, formatted, sizeof formatted);
    map_rom(m);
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
    huc6280_reset(&m->cpu);
}

static int io_page(uint32_t a) { return a >> 13 == 0xFF; }

uint8_t huc6280_read(Huc6280 *c, uint32_t a) {
    Pce *m = c->bus;
    unsigned bank = a >> 13, off = a & 0x1FFF;
    uint8_t v = 0xFF;
    if (bank >= 0x40 && bank < 0x44 && m->populous) {
        v = m->cart_ram[(bank & 3) << 13 | off];
    } else if (bank < 0x80) {
        v = m->bank[bank][off];
    } else if (bank < 0x88) {
        v = m->cd_ram[(bank & 7) << 13 | off];
    } else if (bank == 0xF7) {
        if (off < 0x800 && !m->bram_locked) v = m->bram[off];
    } else if (bank >= 0xF8 && bank <= 0xFB) {
        v = m->ram[off];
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
    return v;
}

void huc6280_write(Huc6280 *c, uint32_t a, uint8_t v) {
    Pce *m = c->bus;
    unsigned bank = a >> 13, off = a & 0x1FFF;
    if (bank >= 0x40 && bank < 0x44 && m->populous) {
        m->cart_ram[(bank & 3) << 13 | off] = v;
    } else if (bank < 0x80) {
        if (m->sf2 && off >= 0x1FF0 && off <= 0x1FF3) {
            m->sf2 = (int)(off & 3) + 1;
            map_rom(m);
        }
    } else if (bank >= 0x80 && bank < 0x88) {
        m->cd_ram[(bank & 7) << 13 | off] = v;
    } else if (bank == 0xF7) {
        if (off < 0x800 && !m->bram_locked) m->bram[off] = v;
    } else if (bank >= 0xF8 && bank <= 0xFB) {
        m->ram[off] = v;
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
                    return;
                }
                if ((off & 3) == 3) m->timer_irq = 0;
            }
        }
    }
    tick(m, cycle(m));
}

void huc6280_idle(Huc6280 *c) {
    Pce *m = c->bus;
    tick(m, cycle(m));
}

void pce_frame(Pce *m, uint8_t pad) {
    m->pad = pad;
    m->frame_done = 0;
    while (!m->frame_done) huc6280_step(&m->cpu);
}

unsigned pce_take_audio(Pce *m, int16_t *out, unsigned max) {
    unsigned n = m->audio_count < max ? m->audio_count : max;
    memcpy(out, m->audio, n * 4u);
    memmove(m->audio, m->audio + n * 2, (m->audio_count - n) * 4u);
    m->audio_count -= n;
    return n;
}
