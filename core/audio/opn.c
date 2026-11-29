/* The OPN family's FM block (opn.h): the YM2612's, also the YM2610's. Moved
 * from systems/genesis/runtime/sound.c; sources as listed there (MAME's fm.c
 * tables, the SpritesMind and Nemesis notes, Nuked-OPN2's operator). */
#include <string.h>

#include "opn.h"

/* LFO vibrato: two shifts of the F-number's bits 4-10 for each PM sensitivity
 * and LFO step, summed: the chip's cheap multiply (ymfm's table, after Nuked-OPN2). */
static const uint8_t PM_SHIFTS[8][8] = {
    {0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77, 0x77},
    {0x77, 0x77, 0x77, 0x77, 0x72, 0x72, 0x72, 0x72},
    {0x77, 0x77, 0x77, 0x72, 0x72, 0x72, 0x17, 0x17},
    {0x77, 0x77, 0x72, 0x72, 0x17, 0x17, 0x12, 0x12},
    {0x77, 0x77, 0x72, 0x17, 0x17, 0x17, 0x12, 0x07},
    {0x77, 0x77, 0x17, 0x12, 0x07, 0x07, 0x02, 0x01},
    {0x77, 0x77, 0x17, 0x12, 0x07, 0x07, 0x02, 0x01},
    {0x77, 0x77, 0x17, 0x12, 0x07, 0x07, 0x02, 0x01},
};
static const uint8_t LFO_PERIOD[8] = {108, 77, 71, 67, 62, 44, 8, 5};  /* samples per LFO step (128 a cycle) */
static const uint8_t AM_SHIFT[4] = {8, 3, 1, 0};  /* AMS: 0, 1.4, 5.9, 11.8 dB (8: always 0) */
static const uint8_t SLOT_OP[4] = {0, 2, 1, 3};   /* register slot (+0, +4, +8, +12) to S1..S4 */

static int key_code(int fnum, int block) {
    int f11 = fnum >> 10 & 1, f10 = fnum >> 9 & 1, f9 = fnum >> 8 & 1, f8 = fnum >> 7 & 1;
    return block << 2 | f11 << 1 | (f11 ? (f10 | f9 | f8) : (f10 & f9 & f8));
}

void opn_reset(Opn *y) {
    memset(y, 0, sizeof *y);
    for (int c = 0; c < 6; c++) {
        y->ch[c].pan = 3;
        for (int o = 0; o < 4; o++) y->ch[c].op[o].state = FM_RELEASE, y->ch[c].op[o].att = 0x3FF;
    }
}

static int channel(Opn *y, int c, int clip) {
    OpnCh *ch = &y->ch[c];
    /* with the LFO off the AM input stays at its deepest (ymfm: MegaDrive Venom relies on it) */
    int lfo_am = !y->lfo_on ? 126 : y->lfo_step < 64 ? (y->lfo_step ^ 63) << 1 : (y->lfo_step & 63) << 1;
    int am = lfo_am >> AM_SHIFT[ch->ams];
    for (int i = 0; i < 4; i++) {  /* phases */
        FmOp *o = &ch->op[i];
        int fn = ch->fnum, bl = ch->block;
        if (c == 2 && (y->mode & 0xC0) && i < 3) {  /* channel 3's special mode: S1-S3 have their own */
            static const int IX[3] = {1, 2, 0};
            fn = y->fnum3[IX[i]], bl = y->block3[IX[i]];
        }
        int kc = key_code(fn, bl);
        int fn2 = fn << 1;  /* the F-number with one more bit, for the vibrato */
        if (y->lfo_on && ch->fms) {
            int st = y->lfo_step >> 2 & 31, pm = st & 8 ? 7 - (st & 7) : st & 7;
            int shifts = PM_SHIFTS[ch->fms][pm], bits = fn >> 4 & 0x7F;
            int adj = (bits >> (shifts & 15)) + (bits >> (shifts >> 4));
            if (ch->fms > 5) adj <<= ch->fms - 5;
            adj >>= 2;
            fn2 = (fn2 + (st & 16 ? -adj : adj)) & 0xFFF;
        }
        uint32_t inc = ((uint32_t)((fn2 << bl) >> 2) + (uint32_t)fm_detune(o->dt, kc)) & 0x1FFFF;
        inc = o->mul ? inc * o->mul : inc >> 1;
        o->phase = (o->phase + inc) & 0xFFFFF;
        if (y->eg_sub == 0) fm_eg_step(o, kc, y->eg_cnt);
    }
    int am4[4] = {ch->op[0].am ? am : 0, ch->op[1].am ? am : 0, ch->op[2].am ? am : 0, ch->op[3].am ? am : 0};
    return fm_algorithm(ch->op, ch->alg, ch->fb, ch->fb_out, am4, clip);
}

void opn_sample(Opn *y, int out[6], int clip) {
    if ((y->mode & 1) && ++y->ta_cnt >= 1024) {  /* shortcut: CSM key-on at timer A is not modelled */
        y->ta_cnt = y->ta;
        if (y->mode & 4) y->status |= 1;
    }
    if ((y->mode & 2) && ++y->tb_sub >= 16) {
        y->tb_sub = 0;
        if (++y->tb_cnt >= 256) {
            y->tb_cnt = y->tb;
            if (y->mode & 8) y->status |= 2;
        }
    }
    if (y->lfo_on && ++y->lfo_cnt >= LFO_PERIOD[y->lfo_freq]) y->lfo_cnt = 0, y->lfo_step = (y->lfo_step + 1) & 127;
    if (++y->eg_sub >= 3) y->eg_sub = 0, y->eg_cnt++;  /* the envelopes step every third sample */
    for (int c = 0; c < 6; c++) out[c] = channel(y, c, clip);
}

void opn_write(Opn *y, int port, int reg, uint8_t v) {
    if (reg < 0x30) {
        if (port) return;  /* the global registers are on port 0 only */
        switch (reg) {
        case 0x22: y->lfo_on = v >> 3 & 1, y->lfo_freq = v & 7; if (!y->lfo_on) y->lfo_step = 0, y->lfo_cnt = 0; break;
        case 0x24: y->ta = (uint16_t)((y->ta & 3) | v << 2); break;
        case 0x25: y->ta = (uint16_t)((y->ta & 0x3FC) | (v & 3)); break;
        case 0x26: y->tb = v; break;
        case 0x27:
            if ((v & 1) && !(y->mode & 1)) y->ta_cnt = y->ta;
            if ((v & 2) && !(y->mode & 2)) y->tb_cnt = y->tb, y->tb_sub = 0;
            y->status &= (uint8_t)~(v >> 4 & 3);
            y->mode = v;
            break;
        case 0x28: {
            int c = v & 7;
            if ((c & 3) == 3) break;
            OpnCh *ch = &y->ch[(c & 3) + (c & 4 ? 3 : 0)];
            for (int i = 0; i < 4; i++) fm_key(&ch->op[i], v >> (4 + i) & 1);
            break;
        }
        case 0x2A: y->dac = v; break;
        case 0x2B: y->dac_on = v >> 7; break;
        }
        return;
    }
    int c = reg & 3;
    if (reg < 0xA0) {
        if (c == 3) return;
        FmOp *o = &y->ch[port * 3 + c].op[SLOT_OP[reg >> 2 & 3]];
        switch (reg & 0xF0) {
        case 0x30: o->dt = v >> 4 & 7, o->mul = v & 15; break;
        case 0x40: o->tl = v & 0x7F; break;
        case 0x50: o->ks = v >> 6, o->ar = v & 31; break;
        case 0x60: o->am = v >> 7, o->dr = v & 31; break;
        case 0x70: o->sr = v & 31; break;
        case 0x80: o->sl = v >> 4, o->rr = v & 15; break;
        }  /* $90: SSG-EG. shortcut: not modelled (few games use it) */
        return;
    }
    if (reg >= 0xA8 && reg < 0xB0) {
        if (port || c == 3) return;
        if (reg < 0xAC) y->fnum3[c] = (uint16_t)((y->fhi3 & 7) << 8 | v), y->block3[c] = y->fhi3 >> 3 & 7;
        else y->fhi3 = v & 0x3F;
        return;
    }
    if (c == 3) return;
    OpnCh *ch = &y->ch[port * 3 + c];
    switch (reg & 0xFC) {
    case 0xA0: ch->fnum = (uint16_t)((y->fhi & 7) << 8 | v), ch->block = y->fhi >> 3 & 7; break;
    case 0xA4: y->fhi = v & 0x3F; break;
    case 0xB0: ch->fb = v >> 3 & 7, ch->alg = v & 7; break;
    case 0xB4: ch->pan = v >> 6, ch->ams = v >> 4 & 3, ch->fms = v & 7; break;
    }
}

/* ---- the PSG ---- */
