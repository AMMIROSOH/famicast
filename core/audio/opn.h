/* The FM block of Yamaha's OPN chips with six channels: the YM2612 (the
 * Genesis) and the YM2610 (the Neo Geo, which has channels 2, 3, 5 and 6 of
 * them). One sample every 144 of the chip's clocks; the timers count in those
 * samples. The system mixes the channels: the pan bits are its to read. */
#ifndef CORE_OPN_H
#define CORE_OPN_H

#include <stdint.h>

#include "fm.h"

typedef struct {
    FmOp op[4];               /* S1, S2, S3, S4 (registers order them S1, S3, S2, S4) */
    uint16_t fnum;
    uint8_t block, fb, alg, ams, fms, pan;  /* pan: bit 1 left, bit 0 right */
    int16_t fb_out[2];        /* S1's last two outputs */
} OpnCh;

typedef struct {
    OpnCh ch[6];
    uint8_t addr[2];          /* the register each port's next data write goes to */
    uint8_t fhi, fhi3;        /* the $A4-$A6 and $AC-$AE latches */
    uint16_t fnum3[3];        /* channel 3's own F-numbers in its special mode ($A9 S1, $AA S2, $A8 S3) */
    uint8_t block3[3];
    uint8_t lfo_on, lfo_freq, lfo_step;
    uint16_t lfo_cnt;
    uint8_t mode;             /* $27: timers' load and flag enables, channel 3 mode */
    uint16_t ta, ta_cnt;      /* timer A: 10 bits, counts samples up to 1024 */
    uint8_t tb, tb_sub;       /* timer B: counts every 16 samples up to 256 */
    uint16_t tb_cnt;
    uint8_t status;           /* bit 0 timer A, bit 1 timer B overflowed */
    uint8_t dac, dac_on;
    uint8_t eg_sub;
    uint32_t eg_cnt;
} Opn;

void opn_reset(Opn *y);
/* A data write: port 0 or 1 (the second address/data pair), the register
 * its address write chose. */
void opn_write(Opn *y, int port, int reg, uint8_t v);
/* One sample: the timers, LFO and envelopes advance, out gets each
 * channel's output, its operators' sum clamped to -clip-1..clip: 8191 on the
 * YM2612 (a 14-bit channel), 32767 on the YM2610 (which halves it). */
void opn_sample(Opn *y, int out[6], int clip);

#endif
