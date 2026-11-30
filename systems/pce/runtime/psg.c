/* HuC6280 PSG (psg.h). The model follows MAME's c6280 (Charles MacDonald;
 * BSD-3-Clause, read): the register layout, 1.5 dB volume steps with the
 * three attenuations summed, the 18-bit noise LFSR, the LFO's step. */
#include "psg.h"

#include <math.h>
#include <string.h>

static int16_t volume_table[32];
static const uint8_t SCALE[16] = {0x00, 0x03, 0x05, 0x07, 0x09, 0x0B, 0x0D, 0x0F,
                                  0x10, 0x13, 0x15, 0x17, 0x19, 0x1B, 0x1D, 0x1F};

void psg_reset(Psg *p) {
    if (!volume_table[0]) {  /* 48 dB over 32 steps, the loudest a sixth of the range over 32 levels */
        double level = 65535.0 / 6.0 / 32.0;
        for (int i = 0; i < 31; i++, level /= pow(10.0, 1.5 / 20.0)) volume_table[i] = (int16_t)level;
    }
    memset(p, 0, sizeof *p);
    p->ch[4].noise_seed = p->ch[5].noise_seed = 1;
}

void psg_write(Psg *p, unsigned reg, uint8_t v) {
    PsgChannel *c = &p->ch[p->select < 6 ? p->select : 0];
    int real = p->select < 6;  /* channels 6 and 7 do not exist */
    switch (reg & 15) {
    case 0: p->select = v & 7; break;
    case 1: p->balance = v; break;
    case 2: if (real) c->frequency = (uint16_t)((c->frequency & 0xF00) | v); break;
    case 3: if (real) c->frequency = (uint16_t)((c->frequency & 0xFF) | (v & 15) << 8); break;
    case 4:
        if (!real) break;
        if ((c->control & 0x40) && !(v & 0x40)) c->index = 0;  /* leaving direct D/A resets the wave pointer */
        if (!(c->control & 0x80) && (v & 0x80)) c->tick = c->frequency;
        c->control = v;
        break;
    case 5: if (real) c->balance = v; break;
    case 6:
        if (!real) break;
        if (c->control & 0x40) {
            c->dda = v & 0x1F;
        } else {
            c->waveform[c->index & 31] = v & 0x1F;
            if (!(c->control & 0x80)) c->index = (c->index + 1) & 31;
        }
        break;
    case 7: if (real) c->noise_control = v; break;
    case 8: p->lfo_frequency = v; break;
    case 9: p->lfo_control = v; break;
    }
}

/* One PSG clock: every channel steps; adds the mix to *l, *r. */
static void clock(Psg *p, int32_t *l, int32_t *r) {
    uint8_t lmal = SCALE[p->balance >> 4], rmal = SCALE[p->balance & 15];
    for (int n = 0; n < 6; n++) {
        PsgChannel *c = &p->ch[n];
        if (!(c->control & 0x80)) continue;
        int al = c->control & 0x1F;
        int vll = (0x1F - lmal) + (0x1F - al) + (0x1F - SCALE[c->balance >> 4]);
        int vlr = (0x1F - rmal) + (0x1F - al) + (0x1F - SCALE[c->balance & 15]);
        int32_t vl = volume_table[vll > 0x1F ? 0x1F : vll], vr = volume_table[vlr > 0x1F ? 0x1F : vlr];
        int data;
        if (n >= 4 && (c->noise_control & 0x80)) {
            data = (c->noise_seed & 1) ? 0x1F : 0;
            if (--c->noise_counter <= 0) {
                uint32_t s = c->noise_seed;
                c->noise_counter = (int32_t)(((c->noise_control & 0x1F) ^ 0x1F) << 6);
                c->noise_seed = s >> 1 | ((s ^ s >> 1 ^ s >> 11 ^ s >> 12 ^ s >> 17) & 1) << 17;
            }
        } else if (c->control & 0x40) {
            data = c->dda;
        } else if ((p->lfo_control & 3) && n < 2) {
            if (n == 0) {  /* channel 1's wave added to channel 0's period */
                PsgChannel *src = &p->ch[1];
                int32_t lfo_step = src->frequency ? src->frequency : 0x1000;
                int32_t step = c->frequency ? c->frequency : 0x1000;
                if (p->lfo_control & 0x80) {
                    src->tick = lfo_step * p->lfo_frequency;
                    src->index = 0;
                } else {
                    int lfo = src->waveform[src->index];
                    if (--src->tick <= 0) {
                        src->tick = lfo_step * p->lfo_frequency;
                        src->index = (src->index + 1) & 31;
                    }
                    step += (lfo - 16) * (1 << (((p->lfo_control & 3) - 1) * 2));
                }
                data = c->waveform[c->index];
                if (--c->tick <= 0) c->tick = step, c->index = (c->index + 1) & 31;
            } else {
                data = c->waveform[c->index];  /* still heard, its wave held */
            }
        } else {
            data = c->waveform[c->index];
            if (--c->tick <= 0) c->tick = c->frequency ? c->frequency : 0x1000, c->index = (c->index + 1) & 31;
        }
        *l += vl * (data - 16);
        *r += vr * (data - 16);
    }
}

unsigned psg_run(Psg *p, unsigned n, int16_t *out, unsigned max) {
    unsigned made = 0;
    int any = 0;
    for (int i = 0; i < 6; i++) any |= p->ch[i].control & 0x80;
    while (n--) {
        if (any) clock(p, &p->sum_l, &p->sum_r);
        if (++p->clocks == PSG_CLOCKS_PER_SAMPLE) {
            if (made < max) {
                out[made * 2] = (int16_t)(p->sum_l / PSG_CLOCKS_PER_SAMPLE);
                out[made * 2 + 1] = (int16_t)(p->sum_r / PSG_CLOCKS_PER_SAMPLE);
                made++;
            }
            p->sum_l = p->sum_r = 0;
            p->clocks = 0;
        }
    }
    return made;
}
