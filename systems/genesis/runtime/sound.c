/* The PSG and the YM2612 (sound.h). Sources, from memory: the SN76489
 * pages of SMS Power (Sega's 16-bit LFSR with taps 0 and 3, 2 dB volume
 * steps), the YM2612 notes of the SpritesMind forum and Nemesis, MAME's
 * fm.c tables (detune, envelope increments, LFO periods, AM depths) and
 * the log-sin / exp operator of the OPN family as Nuked-OPN2 models it
 * (docs/sources.md). Checked by systems/genesis/tests/md_tests.c, not against a console. */
#include <string.h>

#include "md.h"

/* PSG_VOL: 2 dB a step, 10^(-step / 10), the last one silent. */
static const float PSG_VOL[16] = {1.0f, 0.794328213f, 0.630957365f, 0.501187205f, 0.398107171f, 0.316227764f, 0.251188636f, 0.199526235f, 0.158489317f, 0.125892535f, 0.100000001f, 0.0794328228f, 0.0630957335f, 0.050118722f, 0.0398107171f, 0};

/* The YM2612's channels mixed: channel 6 can be the DAC instead. */
static void ym_sample(Opn *y, float *l, float *r) {
    int out[6];
    opn_sample(y, out, 8191);
    for (int c = 0; c < 6; c++) {
        int o = out[c];
        if (c == 5 && y->dac_on) o = (y->dac - 128) << 6;
        float v = (float)o / (8192.0f * 3);  /* one channel at full: a third of full scale */
        if (y->ch[c].pan & 2) *l += v;
        if (y->ch[c].pan & 1) *r += v;
    }
}

static void psg_step(Psg *p) {
    for (int i = 0; i < 3; i++)
        if (--p->count[i] == 0 || p->count[i] > 0x3FF) {  /* period 0 counts as 1 */
            p->count[i] = p->period[i] ? p->period[i] : 1;
            p->out[i] ^= 1;
        }
    if (--p->count[3] == 0 || p->count[3] > 0x3FF) {
        p->count[3] = (p->noise & 3) == 3 ? (p->period[2] ? p->period[2] : 1) : (uint16_t)(0x10 << (p->noise & 3));
        if ((p->out[3] ^= 1)) {  /* the LFSR shifts on the flip-flop's rise */
            int fb = p->noise & 4 ? (p->lfsr ^ p->lfsr >> 3) & 1 : p->lfsr & 1;
            p->lfsr = (uint16_t)(p->lfsr >> 1 | fb << 15);
        }
    }
}
static float psg_level(const Psg *p) {
    float v = 0;
    for (int i = 0; i < 3; i++) v += p->out[i] ? PSG_VOL[p->vol[i]] : -PSG_VOL[p->vol[i]];
    v += p->lfsr & 1 ? PSG_VOL[p->vol[3]] : -PSG_VOL[p->vol[3]];
    return v * 0.15f;  /* shortcut: the PSG's level against the FM channels is an estimate */
}

void psg_write(Md *m, uint64_t now, uint8_t v) {
    snd_run(m, now);
    Psg *p = &m->snd.psg;
    if (v & 0x80) p->latch = v >> 4 & 7;
    int r = p->latch, ch = r >> 1;
    if (r & 1) p->vol[ch] = v & 15;
    else if (ch == 3) p->noise = v & 7, p->lfsr = 0x8000;
    else if (v & 0x80) p->period[ch] = (uint16_t)((p->period[ch] & 0x3F0) | (v & 15));
    else p->period[ch] = (uint16_t)((p->period[ch] & 15) | (v & 0x3F) << 4);
}

/* ---- the timeline ---- */
void snd_reset(Sound *s) {
    memset(s, 0, sizeof *s);
    opn_reset(&s->ym);
    for (int i = 0; i < 4; i++) s->psg.vol[i] = 15, s->psg.count[i] = 1;
    s->psg.lfsr = 0x8000;
    s->next = SND_SAMPLE_CLOCKS;
}

void snd_run(Md *m, uint64_t now) {
    Sound *s = &m->snd;
    while (s->next <= now) {
        float l = 0, r = 0, psg = 0;
        int steps = 0;
        for (s->psg.frac += SND_SAMPLE_CLOCKS; s->psg.frac >= 240; s->psg.frac -= 240, steps++) {  /* 16 PSG clocks */
            psg_step(&s->psg);
            psg += psg_level(&s->psg);
        }
        if (steps) psg /= (float)steps;
        ym_sample(&s->ym, &l, &r);
        float in[2] = {l + psg, r + psg};
        for (int k = 0; k < 2; k++) {  /* a one-pole high-pass at about 8 Hz */
            float y = in[k] - s->dc_in[k] + 0.999f * s->dc_out[k];
            s->dc_in[k] = in[k], s->dc_out[k] = y;
            if (s->n < SND_BUF) s->buf[2 * s->n + k] = y > 1 ? 1 : y < -1 ? -1 : y;
        }
        if (s->n < SND_BUF) s->n++;
        s->next += SND_SAMPLE_CLOCKS;
    }
}

uint8_t ym_read(Md *m, uint64_t now) {
    snd_run(m, now);
    return m->snd.ym.status;  /* shortcut: never busy */
}

void ym_write(Md *m, uint64_t now, int a, uint8_t v) {
    snd_run(m, now);
    Opn *y = &m->snd.ym;
    if (!(a & 1)) y->addr[a >> 1] = v;
    else opn_write(y, a >> 1, y->addr[a >> 1], v);
}

int snd_take(Sound *s, float *out, int max) {
    int n = s->n < max ? s->n : max;
    memcpy(out, s->buf, (size_t)n * 2 * sizeof *out);
    memmove(s->buf, s->buf + 2 * n, (size_t)(s->n - n) * 2 * sizeof *out);
    s->n -= n;
    return n;
}
