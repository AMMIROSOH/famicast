#include "maria.h"
#include <string.h>

static uint8_t load(A78DmaRead read, void *ctx, uint16_t base, unsigned offset) {
    return read(ctx, (uint16_t)(base + offset));
}

static void next_zone(A78Maria *m, A78DmaRead read, void *ctx, int *nmi) {
    m->flags = load(read, ctx, m->zone, 0);
    m->offset = m->flags & 15;
    m->list = (uint16_t)((load(read, ctx, m->zone, 1) << 8) | load(read, ctx, m->zone, 2));
    *nmi = !!(m->flags & 0x80);
    m->zone += 3;
}

unsigned a78_maria_line(A78Maria *m, A78DmaRead read, void *ctx, unsigned y, int *nmi) {
    unsigned ctrl = m->regs[28];
    int enabled = (ctrl & 0x60) == 0x40;
    if (!y) {
        memset(m->buffer, 0, sizeof m->buffer);
        m->zone = (uint16_t)((m->regs[12] << 8) | m->regs[16]);
        m->offset = -1;
    }
    uint8_t *line = y < A78_HEIGHT ? m->pixels + y * A78_WIDTH : NULL;
    for (unsigned x = 0; line && x < 160; ++x) {
        unsigned cell = enabled ? m->buffer[x] : 0;
        unsigned left = cell, right = cell;
        if (ctrl & 2) {
            unsigned palette = cell & 0x10;
            if ((ctrl & 3) == 2) {
                left = palette | (cell & 2) | ((cell >> 3) & 1);
                right = palette | ((cell << 1) & 2) | ((cell >> 2) & 1);
            } else {
                palette = cell & 0x1c;
                left = palette | (cell & 2);
                right = palette | ((cell << 1) & 2);
            }
        }
        line[2 * x] = m->regs[(left & 3) ? left : 0];
        line[2 * x + 1] = m->regs[(right & 3) ? right : 0];
        if (ctrl & 0x80) {
            line[2 * x] &= 0x0f;
            line[2 * x + 1] &= 0x0f;
        }
    }
    memset(m->buffer, 0, sizeof m->buffer);
    if (!enabled) return 0;
    unsigned clocks = 16;
    if (m->offset < 0) next_zone(m, read, ctx, nmi);
    for (unsigned pos = 0; pos < 512 && clocks < 426;) {
        uint8_t mode = load(read, ctx, m->list, pos + 1);
        if (!(mode & 0x5f)) break;
        uint16_t base = (uint16_t)((load(read, ctx, m->list, pos + 2) << 8) |
                                  load(read, ctx, m->list, pos));
        int extended = !(mode & 31);
        unsigned attr = extended ? load(read, ctx, m->list, pos + 3) : mode;
        unsigned x = load(read, ctx, m->list, pos + (extended ? 4 : 3));
        int indirect = extended && (mode & 0x20);
        if (extended) m->write_mode = !!(mode & 0x80);
        pos += extended ? 5 : 4;
        clocks += extended ? 10 : 8;
        for (unsigned i = 0; i < 32 - (attr & 31) && clocks < 426; ++i) {
            uint16_t addr = (uint16_t)(base + i + (m->offset << 8));
            if (indirect) {
                addr = (uint16_t)(((m->regs[20] + m->offset) << 8) |
                                  load(read, ctx, base, i));
            }
            if (addr >= 0x8000 && (((m->flags & 0x40) && (addr & 0x1000)) ||
                                   ((m->flags & 0x20) && (addr & 0x0800)))) continue;
            if (indirect) clocks += 3;
            unsigned count = indirect && (ctrl & 0x10) ? 2 : 1;
            for (unsigned j = 0; j < count; ++j, ++addr) {
                uint8_t bits = read(ctx, addr);
                clocks += 3;
                unsigned cells = m->write_mode ? 2 : 4;
                for (unsigned k = 0; k < cells; ++k, x = (x + 1) & 255) {
                    unsigned value, palette = (attr >> 3) & 0x1c;
                    if (m->write_mode) {
                        unsigned shift = 2 * (1 - k);
                        value = ((bits >> (shift + 4)) & 3) | (((bits >> shift) & 3) << 2);
                        palette &= 0x10;
                    } else value = (bits >> (6 - 2 * k)) & 3;
                    if (x < 160 && ((value & 3) || (ctrl & 4)))
                        m->buffer[x] = (uint8_t)(palette | value);
                }
            }
        }
    }
    if (!m->offset) {
        clocks += 6;
        if (load(read, ctx, m->zone, 0) & 0x80) clocks += 17;
    }
    /* The first scanline primes the line buffer. Subsequent scanlines
       latch the next zone and signal its interrupt before its first fetch. */
    if (y) {
        if (m->offset) --m->offset;
        else next_zone(m, read, ctx, nmi);
    }
    return clocks;
}
