/* The HuC6280's PSG: six wavetable channels (32 five-bit samples each),
 * direct D/A, noise on channels 4 and 5, channel 1 as an LFO for channel 0.
 * Runs at 3.58 MHz (master / 6); each output sample is the mean of 75 of
 * those clocks: 47,727 Hz stereo. */
#ifndef PCE_PSG_H
#define PCE_PSG_H

#include <stdint.h>

enum { PSG_CLOCKS_PER_SAMPLE = 75, PSG_RATE = 21477272 / 6 / PSG_CLOCKS_PER_SAMPLE };

typedef struct {
    uint16_t frequency;  /* 12 bits; 0 = 4096 */
    uint8_t control;     /* bit 7 on, bit 6 direct D/A, bits 0-4 volume */
    uint8_t balance;     /* left << 4 | right */
    uint8_t waveform[32];
    uint8_t index;
    uint8_t dda;
    uint8_t noise_control;
    int32_t noise_counter;
    uint32_t noise_seed;
    int32_t tick;
} PsgChannel;

typedef struct {
    PsgChannel ch[6];
    uint8_t select, balance, lfo_frequency, lfo_control;
    int32_t sum_l, sum_r;     /* over the sample being made */
    unsigned clocks;          /* PSG clocks into it */
} Psg;

void psg_reset(Psg *p);
void psg_write(Psg *p, unsigned reg, uint8_t value);  /* reg 0-15 */
/* Runs n PSG clocks; each finished sample goes to out (left, right), up
 * to max stereo frames. Returns the frames written. */
unsigned psg_run(Psg *p, unsigned n, int16_t *out, unsigned max);

#endif
