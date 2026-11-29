/* Sound (systems/genesis/docs/roadmap.md D4): the SN76489 PSG (inside the VDP)
 * and the YM2612 (6 FM channels, channel 6 as DAC, stereo), run on the
 * master clock: one YM2612 sample every 144 of its clocks (master / 7),
 * 53,267 a second on NTSC, the PSG's counters every 16 of its clocks
 * (master / 15) averaged over each sample. Samples leave at that rate. */
#ifndef GENESIS_SOUND_H
#define GENESIS_SOUND_H

#include <stdint.h>

#include "opn.h"

enum { SND_SAMPLE_CLOCKS = 144 * 7, SND_BUF = 4096 };  /* master clocks a sample; sample frames kept */



typedef struct {
    uint16_t period[3];       /* tone, 10 bits */
    uint8_t noise;            /* bit 2 white, bits 1-0 rate (3: tone 3's) */
    uint8_t vol[4];           /* attenuation, 2 dB a step, 15 off */
    uint16_t count[4];
    uint8_t out[4];           /* the tone flip-flops; [3]: the noise's */
    uint16_t lfsr;
    uint8_t latch;            /* the register the last latch byte chose */
    uint16_t frac;            /* master clocks towards the next step */
} Psg;

typedef struct {
    Opn ym;
    Psg psg;
    uint64_t next;            /* master clock of the next sample */
    float dc_in[2], dc_out[2];  /* the output's DC block (the console's coupling capacitors) */
    int n;                    /* sample frames waiting in buf */
    float buf[2 * SND_BUF];
} Sound;

struct Md;
void snd_reset(Sound *s);     /* power on */
void snd_run(struct Md *m, uint64_t now);  /* samples up to this master clock */
uint8_t ym_read(struct Md *m, uint64_t now);  /* status */
void ym_write(struct Md *m, uint64_t now, int a, uint8_t v);  /* a: 0-3 ($4000-$4003) */
void psg_write(struct Md *m, uint64_t now, uint8_t v);
int snd_take(Sound *s, float *out, int max);  /* interleaved stereo sample frames */

#endif
