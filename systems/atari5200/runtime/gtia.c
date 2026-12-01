#include "gtia.h"
#include <string.h>

uint8_t a52_gtia_read(const A52Gtia *g, unsigned reg, uint8_t triggers) {
    reg &= 31;
    if (reg < 16) return g->collision[reg];
    if (reg < 20) {
        if (g->reg[0x1d] & 4) triggers &= g->trigger_latch;
        return (triggers >> (reg - 16)) & 1;
    }
    if (reg == 0x14) return 0x0f; /* NTSC. */
    if (reg == 0x1f) return (uint8_t)(7 & ~g->reg[0x1f]);
    return 0xff;
}

void a52_gtia_write(A52Gtia *g, unsigned reg, uint8_t value) {
    reg &= 31;
    if (reg == 0x1e) memset(g->collision, 0, sizeof g->collision);
    else {
        g->reg[reg] = value;
        if (reg >= 0x0d && reg <= 0x11) g->graphics[reg - 0x0d] = value;
        if (reg == 0x1d && !(value & 4)) g->trigger_latch = 15;
    }
}

void a52_gtia_latch(A52Gtia *g, const uint8_t *dma, unsigned mask, int even, uint8_t triggers) {
    g->trigger_latch &= triggers;
    for (unsigned i = 0; i < 5; ++i) {
        if (!(mask & (1u << i))) continue;
        unsigned delayed = i == 4 ? g->reg[0x1c] & 15 : (g->reg[0x1c] >> (i + 4)) & 1;
        unsigned preserve = 0;
        if (even) {
            if (i < 4) preserve = delayed ? 255 : 0;
            else for (unsigned j = 0; j < 4; ++j)
                if (delayed & (1u << j)) preserve |= 3u << (2 * j);
        }
        g->graphics[i] = (uint8_t)((g->graphics[i] & preserve) | (dma[i] & ~preserve));
    }
}

static int object_bit(unsigned x, unsigned position, unsigned size, unsigned bits) {
    static const unsigned scale[] = {1, 2, 1, 4};
    return x >= position ? (int)((x - position) / scale[size & 3]) : (int)bits;
}

/* Field 0 is background and fields 1 through 4 are PF0 through PF3. */
uint8_t a52_gtia_pixel(A52Gtia *g, unsigned x, unsigned field, uint8_t color, int hires_on) {
    unsigned players = 0, missiles = 0;
    for (unsigned n = 0; n < 4; ++n) {
        int p = object_bit(x, g->reg[n], g->reg[8 + n], 8);
        int m = object_bit(x, g->reg[4 + n], g->reg[12] >> (2 * n), 2);
        if (p < 8 && (g->graphics[n] & (0x80u >> p))) players |= 1u << n;
        if (m < 2 && (g->graphics[4] & ((2u << (2 * n)) >> m))) missiles |= 1u << n;
    }

    unsigned pf = field && field != A52_UNLIT_PF2 ? 1u << (field - 1) : 0;
    if (field == A52_UNLIT_PF2) field = 3; /* Keep PF2 color and priority. */
    for (unsigned n = 0; n < 4; ++n) {
        unsigned bit = 1u << n;
        if (missiles & bit) {
            g->collision[n] |= (uint8_t)pf;
            g->collision[8 + n] |= (uint8_t)players;
        }
        if (players & bit) {
            g->collision[4 + n] |= (uint8_t)pf;
            g->collision[12 + n] |= (uint8_t)(players & ~bit);
        }
    }

    if (!(players | missiles)) return color;
    unsigned prior = g->reg[0x1b];
    unsigned fifth = (prior & 16) ? missiles : 0;
    unsigned objects = players | ((prior & 16) ? 0 : missiles);
    unsigned p01 = objects & 3, p23 = objects & 12;
    int f01 = field == 1 || field == 2;
    int f23 = field >= 3 || fifth;
    int show01 = p01 && !(f01 && (prior & 12)) && !(f23 && (prior & 4));
    int show23 = p23 && !p01 && !(f23 && (prior & 6)) && !(f01 && !(prior & 1));
    int pf23_visible = !(p23 && (prior & 9)) && !(p01 && !(prior & 4));
    int show_f3 = (field == 4 || fifth) && pf23_visible;
    int show_f2 = field == 3 && pf23_visible && !show_f3;
    int show_f01 = f01 && !(p23 && (prior & 1)) && !(p01 && (prior & 3)) && !show_f3;

    unsigned ink = 0;
    if (show01) {
        ink = g->reg[p01 & 1 ? 0x12 : 0x13];
        if ((prior & 32) && p01 == 3) ink |= g->reg[0x13];
    }
    if (show23) {
        ink = g->reg[p23 & 4 ? 0x14 : 0x15];
        if ((prior & 32) && p23 == 12) ink |= g->reg[0x15];
    }
    if (show_f3) ink |= g->reg[0x19];
    if (show_f2 || show_f01) ink |= color;
    if (hires_on) ink = (ink & 0xf0) | (g->reg[0x17] & 14);
    return (uint8_t)(ink & 0xfe);
}
