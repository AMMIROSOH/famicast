/* HuC6270 VDC and HuC6260 VCE (video.h). Registers, VRAM layout and the
 * sprite and background formats from the PC Engine developer documents
 * (HuC6270 manual as summarized by Charles MacDonald's pcetech.txt) and
 * Mesen2's PceVdc, from memory; checked by games reaching their titles. */
#include "video.h"

#include <string.h>

enum { MAWR, MARR, VWR, CR = 5, RCR, BXR, BYR, MWR, HSR, HDR, VPR, VDW, VCR, DCR, SOUR, DESR, LENR, DVSSR };
enum { ST_CR = 1, ST_OR = 2, ST_RR = 4, ST_DS = 8, ST_DV = 16, ST_VD = 32 };

static void set_rgb(PceVideo *v, unsigned i) {
    unsigned c = v->pal[i], g = c >> 6 & 7, r = c >> 3 & 7, b = c & 7;
    v->rgb[i] = (r * 255 / 7) << 16 | (g * 255 / 7) << 8 | (b * 255 / 7);
}

void video_reset(PceVideo *v) {
    memset(v, 0, sizeof *v);
    for (unsigned i = 0; i < 512; i++) set_rgb(v, i);
    v->width = 256;
}

static unsigned increment(const PceVideo *v) {
    static const unsigned step[4] = {1, 32, 64, 128};
    return step[v->reg[CR] >> 11 & 3];
}

static void vram_dma(PceVideo *v) {
    uint16_t src = v->reg[SOUR], dst = v->reg[DESR], len = v->reg[LENR];
    int ds = v->reg[DCR] & 4 ? -1 : 1, dd = v->reg[DCR] & 8 ? -1 : 1;
    for (;;) {
        if (dst < 0x8000) v->vram[dst] = v->vram[src & 0x7FFF];
        src = (uint16_t)(src + ds), dst = (uint16_t)(dst + dd);
        if (!len--) break;
    }
    v->reg[SOUR] = src, v->reg[DESR] = dst, v->reg[LENR] = 0xFFFF;
    if (v->reg[DCR] & 2) v->status |= ST_DV;
}

uint8_t vdc_read(PceVideo *v, unsigned port) {
    switch (port & 3) {
    case 0: {
        uint8_t s = v->status;
        v->status = 0;
        return s;
    }
    case 2: return (uint8_t)v->read_latch;
    case 3: {
        uint8_t hi = (uint8_t)(v->read_latch >> 8);
        if (v->ar == VWR) {
            v->reg[MARR] = (uint16_t)(v->reg[MARR] + increment(v));
            v->read_latch = v->vram[v->reg[MARR] & 0x7FFF];
        }
        return hi;
    }
    }
    return 0;
}

void vdc_write(PceVideo *v, unsigned port, uint8_t value) {
    port &= 3;
    if (port == 0) { v->ar = value & 0x1F; return; }
    if (port == 1) return;
    uint16_t *r = &v->reg[v->ar];
    *r = port == 2 ? (uint16_t)((*r & 0xFF00) | value) : (uint16_t)((*r & 0x00FF) | value << 8);
    if (v->ar == BYR) v->bg_y = (uint16_t)(*r + 1);  /* the next line shows BYR + 1 */
    if (port != 3) return;
    switch (v->ar) {
    case VWR:
        if (v->reg[MAWR] < 0x8000) v->vram[v->reg[MAWR]] = *r;
        v->reg[MAWR] = (uint16_t)(v->reg[MAWR] + increment(v));
        break;
    case MARR: v->read_latch = v->vram[*r & 0x7FFF]; break;
    case LENR: vram_dma(v); break;
    case DVSSR: v->satb_pending = 1; break;
    }
}

uint8_t vce_read(PceVideo *v, unsigned port) {
    switch (port & 7) {
    case 4: return (uint8_t)v->pal[v->vce_addr];
    case 5: {
        uint8_t hi = (uint8_t)(v->pal[v->vce_addr] >> 8 | 0xFE);
        v->vce_addr = (v->vce_addr + 1) & 0x1FF;
        return hi;
    }
    }
    return 0xFF;
}

void vce_write(PceVideo *v, unsigned port, uint8_t value) {
    switch (port & 7) {
    case 0: v->vce_ctrl = value; break;
    case 2: v->vce_addr = (uint16_t)((v->vce_addr & 0x100) | value); break;
    case 3: v->vce_addr = (uint16_t)((v->vce_addr & 0xFF) | (value & 1) << 8); break;
    case 4:
        v->pal[v->vce_addr] = (uint16_t)((v->pal[v->vce_addr] & 0x100) | value);
        set_rgb(v, v->vce_addr);
        break;
    case 5:
        v->pal[v->vce_addr] = (uint16_t)((v->pal[v->vce_addr] & 0xFF) | (value & 1) << 8);
        set_rgb(v, v->vce_addr);
        v->vce_addr = (v->vce_addr + 1) & 0x1FF;
        break;
    }
}

/* One displayed line (d: its number from the top of the display) as VCE
 * colour indexes. */
static void draw(PceVideo *v, int d, uint16_t *out, int w) {
    uint16_t bg[PCE_MAX_WIDTH] = {0}, spr[PCE_MAX_WIDTH] = {0};
    uint8_t front[PCE_MAX_WIDTH] = {0};
    if (v->reg[CR] & 0x80) {
        static const int widths[4] = {32, 64, 128, 128};
        int mw = widths[v->reg[MWR] >> 4 & 3], mh = v->reg[MWR] & 0x40 ? 64 : 32;
        int y = v->bg_y & (mh * 8 - 1);
        for (int x = 0; x < w; x++) {
            int sx = (v->reg[BXR] + x) & (mw * 8 - 1);
            uint16_t e = v->vram[((y >> 3) * mw + (sx >> 3)) & 0x7FFF];
            unsigned a = ((e & 0xFFF) * 16 + (y & 7)) & 0x7FFF, bit = 7 - (sx & 7);
            uint16_t p01 = v->vram[a], p23 = v->vram[(a + 8) & 0x7FFF];
            unsigned c = (p01 >> bit & 1) | (p01 >> (bit + 8) & 1) << 1 | (p23 >> bit & 1) << 2 | (p23 >> (bit + 8) & 1) << 3;
            if (c) bg[x] = (uint16_t)((e >> 12) * 16 + c);
        }
    }
    if (v->reg[CR] & 0x40) {
        static const int heights[4] = {16, 32, 64, 64};
        int count = 0;
        for (int i = 0; i < 64; i++) {
            const uint16_t *s = &v->sat[i * 4];
            uint16_t attr = s[3];
            int h = heights[attr >> 12 & 3], sw = attr & 0x100 ? 32 : 16;
            int row = d - ((s[0] & 0x3FF) - 64);
            if (row < 0 || row >= h) continue;
            if (++count > 16) {
                if (v->reg[CR] & 2) v->status |= ST_OR;
                break;
            }
            unsigned pattern = s[2] >> 1 & 0x3FF;
            if (sw == 32) pattern &= ~1u;
            if (h == 32) pattern &= ~2u;
            if (h == 64) pattern &= ~6u;
            if (attr & 0x8000) row = h - 1 - row;
            int sx = (s[1] & 0x3FF) - 32, cells = sw / 16;
            uint16_t colour = (uint16_t)(256 + (attr & 15) * 16);
            for (int cx = 0; cx < cells; cx++) {
                unsigned cell = attr & 0x800 ? (unsigned)(cells - 1 - cx) : (unsigned)cx;
                unsigned base = ((pattern + cell + (unsigned)(row >> 4) * 2) * 64 + (row & 15)) & 0x7FFF;
                uint16_t p0 = v->vram[base], p1 = v->vram[(base + 16) & 0x7FFF];
                uint16_t p2 = v->vram[(base + 32) & 0x7FFF], p3 = v->vram[(base + 48) & 0x7FFF];
                for (int px = 0; px < 16; px++) {
                    int x = sx + cx * 16 + px;
                    if (x < 0 || x >= w || spr[x]) continue;
                    unsigned bit = attr & 0x800 ? (unsigned)px : 15u - (unsigned)px;
                    unsigned c = (p0 >> bit & 1) | (p1 >> bit & 1) << 1 | (p2 >> bit & 1) << 2 | (p3 >> bit & 1) << 3;
                    if (c) spr[x] = (uint16_t)(colour + c), front[x] = attr & 0x80 ? 1 : 0;
                }
            }
        }
    }
    for (int x = 0; x < w; x++) out[x] = spr[x] && (front[x] || !bg[x]) ? spr[x] : bg[x];
}

void video_line(PceVideo *v, int line) {
    if (line == 0) {  /* the frame's vertical layout */
        int vsw = v->reg[VPR] & 0x1F, vds = v->reg[VPR] >> 8, vdw = (v->reg[VDW] & 0x1FF) + 1;
        v->start = vsw + 1 + vds + 2;
        v->end = v->start + vdw;
        int w = ((v->reg[HDR] & 0x7F) + 1) * 8;
        v->width = w > PCE_MAX_WIDTH ? PCE_MAX_WIDTH : w;
    }
    int row = (line - PCE_FIRST_LINE + PCE_LINES) % PCE_LINES;
    if (row >= 0 && row < PCE_HEIGHT) {
        uint32_t *out = &v->frame[row * PCE_MAX_WIDTH];
        if (line >= v->start && line < v->end) {
            uint16_t idx[PCE_MAX_WIDTH];
            draw(v, line - v->start, idx, v->width);
            for (int x = 0; x < v->width; x++) out[x] = v->rgb[idx[x]];
        } else {
            for (int x = 0; x < v->width; x++) out[x] = v->rgb[256];  /* the border: sprite colour 0 */
        }
    }
    /* The raster counter counts every line, from 64 at the display's first
     * (MAME's huc6270): a compare value past the display still fires. */
    v->raster++;
    if (v->satb_countdown && !--v->satb_countdown) v->status |= ST_DS;
    if (line >= v->start && line < v->end) v->bg_y++;
    if (line + 1 == v->start) v->raster = 64, v->bg_y = v->reg[BYR];
}

void video_vblank_point(PceVideo *v, int line) {
    if (line != v->end && !(v->end >= PCE_LINES && line == PCE_LINES - 1)) return;
    if (v->reg[CR] & 8) v->status |= ST_VD;
    if (v->satb_pending || (v->reg[DCR] & 0x10)) {
        for (int i = 0; i < 256; i++) v->sat[i] = v->vram[(v->reg[DVSSR] + i) & 0x7FFF];
        v->satb_pending = 0;
        if (v->reg[DCR] & 1) v->satb_countdown = 4;
    }
}

void video_raster_point(PceVideo *v) {
    if ((v->raster & 0x3FF) == (v->reg[RCR] & 0x3FF) && (v->reg[CR] & 4)) v->status |= ST_RR;
}
