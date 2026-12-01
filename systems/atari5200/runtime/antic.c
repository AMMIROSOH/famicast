#include "antic.h"

static const uint8_t height[] = {1, 1, 8, 10, 8, 16, 8, 16, 8, 4, 4, 2, 1, 2, 1, 1};
static const uint8_t pixels[] = {0, 0, 8, 8, 8, 8, 16, 16, 32, 32, 16, 16, 16, 8, 8, 8};
static const uint8_t bits[] = {0, 0, 1, 1, 2, 2, 1, 1, 2, 1, 2, 1, 1, 2, 2, 1};

static uint16_t wrapped(uint16_t address, unsigned increment, unsigned mask) {
    return (uint16_t)((address & ~mask) | ((address + increment) & mask));
}

static uint8_t fetch(A52Antic *a, A52DmaRead read, void *bus, unsigned *clocks) {
    uint8_t value = read(bus, a->list);
    a->list = wrapped(a->list, 1, 0x3ff);
    ++*clocks;
    return value;
}

static uint16_t address(A52Antic *a, A52DmaRead read, void *bus, unsigned *clocks) {
    unsigned lo = fetch(a, read, bus, clocks);
    return (uint16_t)(lo | ((unsigned)fetch(a, read, bus, clocks) << 8));
}

static void instruction(A52Antic *a, A52DmaRead read, void *bus, unsigned *clocks) {
    a->instruction = fetch(a, read, bus, clocks);
    unsigned mode = a->instruction & 15;
    a->row = 0;
    a->remaining = height[mode];
    if (mode == 0) a->remaining = (uint8_t)(((a->instruction >> 4) & 7) + 1);
    if (mode == 1) {
        a->list = address(a, read, bus, clocks);
        a->waiting = a->instruction & 0x40;
    }
    if (mode >= 2 && (a->instruction & 0x40)) a->screen = address(a, read, bus, clocks);

    int scroll = mode >= 2 && (a->instruction & 0x20);
    unsigned vertical = a->reg[5] & 15;
    if (scroll && !a->scrolling) {
        /* ANTIC's four-bit row counter wraps if the starting row is past the end. */
        a->row = (uint8_t)vertical;
        a->remaining = (uint8_t)(((a->remaining + 15 - vertical) & 15) + 1);
    } else if (!scroll && a->scrolling) {
        a->remaining = (uint8_t)(vertical + 1);
    }
    a->scrolling = (uint8_t)scroll;
}

static uint8_t glyph(const A52Antic *a, A52DmaRead read, void *bus, unsigned mode, uint8_t ch) {
    unsigned row = a->row;
    if (mode == 5 || mode == 7) row >>= 1;
    if (mode <= 3) {
        int descender = (ch & 0x60) == 0x60;
        if (mode == 3 && descender && row < 2) return 0;
        if (!descender && (row == 8 || row == 9)) return 0;
    }
    row &= 7;
    if (a->reg[1] & 4) row ^= 7;
    unsigned base = (unsigned)a->reg[9] << 8;
    unsigned index_mask = mode < 6 ? 127 : 63;
    base &= ~(index_mask * 8 + 7);
    uint8_t value = read(bus, (uint16_t)(base + (ch & index_mask) * 8 + row));
    if (mode < 4 && (ch & 128)) {
        if (a->reg[1] & 1) value = 0;
        if (a->reg[1] & 2) value ^= 255;
    }
    return value;
}

static unsigned player_dma(const A52Antic *a, A52Gtia *g, unsigned line, A52DmaRead read,
                           void *bus, uint8_t triggers) {
    unsigned single = (a->reg[0] & 16) != 0;
    unsigned block = single ? 256 : 128;
    unsigned base = ((unsigned)a->reg[7] << 8) & ~(block * 8 - 1);
    unsigned offset = (line >> !single) & (block - 1);
    unsigned mask = 0, clocks = 0;
    uint8_t data[5] = {0};
    if (a->reg[0] & 8) {
        for (unsigned i = 0; i < 4; ++i) {
            data[i] = read(bus, (uint16_t)(base + (4 + i) * block + offset));
            if (g->reg[0x1d] & 2) mask |= 1u << i;
        }
        clocks += 4;
    }
    if (a->reg[0] & 12) {
        data[4] = read(bus, (uint16_t)(base + 3 * block + offset));
        if (g->reg[0x1d] & 1) mask |= 16;
        ++clocks;
    }
    a52_gtia_latch(g, data, mask, !(line & 1), triggers);
    return clocks;
}

static void signal(A52Antic *a, uint8_t event, uint8_t *nmi) {
    a->status = event;
    if (a->reg[14] & event) *nmi = 1;
}

static uint8_t pixel_color(const A52Gtia *g, unsigned mode, unsigned pixel, unsigned ch,
                           int hires, unsigned special, unsigned *field) {
    unsigned bg = g->reg[0x1a] & 0xfe;
    if (special) {
        if (special == 1) return (uint8_t)((bg & 0xf0) | pixel);
        if (special == 3) return (uint8_t)((pixel << 4) | (pixel ? bg & 15 : 0));
        if (pixel < 4) return g->reg[0x12 + pixel] & 0xfe;
        if ((pixel & 7) < 4) return (uint8_t)bg;
        *field = (pixel & 3) + 1;
        return g->reg[0x15 + *field] & 0xfe;
    }
    if (hires) {
        *field = pixel ? 3 : A52_UNLIT_PF2;
        unsigned high = g->reg[0x18];
        return (uint8_t)(pixel ? ((high & 0xf0) | (g->reg[0x17] & 14)) : high & 0xfe);
    }
    if (!pixel) return (uint8_t)bg;
    if (mode == 6 || mode == 7) *field = (ch >> 6) + 1;
    else if ((mode == 4 || mode == 5) && pixel == 3 && (ch & 128)) *field = 4;
    else *field = pixel;
    return g->reg[0x15 + *field] & 0xfe;
}

unsigned a52_antic_line(A52Antic *a, A52Gtia *g, unsigned line, A52DmaRead read,
                        void *bus, uint8_t triggers, uint8_t *nmi) {
    unsigned clocks = 9; /* DRAM refresh. */
    if (line == 248) signal(a, 0x40, nmi);
    if (line < A52_FIRST_LINE || line >= A52_FIRST_LINE + A52_HEIGHT) return clocks;
    if (line == A52_FIRST_LINE) {
        a->remaining = a->waiting = a->scrolling = 0;
    }
    clocks += player_dma(a, g, line, read, bus, triggers);
    int dma = (a->reg[0] & 32) != 0;
    int new_mode = dma && !a->remaining && !a->waiting;
    if (new_mode) instruction(a, read, bus, &clocks);
    if (a->waiting && (a->instruction & 128)) signal(a, 0x80, nmi);
    unsigned mode = dma && !a->waiting ? a->instruction & 15 : 0;
    if (mode == 1 && !new_mode && a->remaining)
        a->list = address(a, read, bus, &clocks);
    int hires = mode == 2 || mode == 3 || mode == 15;
    unsigned special = hires ? g->reg[0x1b] >> 6 : 0;
    unsigned bit_count = special ? 4 : bits[mode];
    unsigned width = a->reg[0] & 3;
    unsigned visible = width ? 256 + (width - 1) * 64 : 0;
    unsigned shift = (a->instruction & 16) ? 2 * (a->reg[4] & 15) : 0;
    unsigned span = visible && (a->instruction & 16) && width < 3 ? visible + 64 : visible;
    unsigned count = mode >= 2 ? span / pixels[mode] : 0;
    uint8_t letters[48] = {0};
    if (count) {
        if (new_mode) {
            for (unsigned i = 0; i < count; ++i)
                a->data[i] = read(bus, wrapped(a->screen, i, 0xfff));
            clocks += count;
        }
        if (mode < 8) {
            for (unsigned i = 0; i < count; ++i)
                letters[i] = glyph(a, read, bus, mode, a->data[i]);
            clocks += count;
        }
    }
    unsigned left = (A52_WIDTH - visible) / 2;
    for (unsigned x = 0; x < A52_WIDTH; ++x) {
        unsigned field = 0;
        int hires_on = 0;
        uint8_t color = g->reg[0x1a] & 0xfe;
        if (count && x >= left && x < left + visible) {
            unsigned offset = x - left + (span - visible) / 2;
            if (offset >= shift) {
                offset -= shift;
                unsigned i = offset / pixels[mode];
                unsigned group = (offset % pixels[mode]) * (8 / bit_count) / pixels[mode];
                unsigned data = mode < 8 ? letters[i] : a->data[i];
                unsigned pixel = (data >> (8 - bit_count * (group + 1))) & ((1u << bit_count) - 1);
                color = pixel_color(g, mode, pixel, a->data[i], hires, special, &field);
                hires_on = pixel && hires && !special;
            }
        }
        /* The left edge of a 384-pixel playfield is color clock $20. */
        a->frame[line - A52_FIRST_LINE][x] = a52_gtia_pixel(g, 32 + x / 2, field, color, hires_on);
    }
    if (dma && a->remaining && !a->waiting) {
        a->row = (uint8_t)((a->row + 1) & 15);
        if (--a->remaining == 0) {
            if (mode >= 2) a->screen = wrapped(a->screen, count, 0xfff);
            if (a->instruction & 128) signal(a, 0x80, nmi);
        }
    }
    return clocks;
}
