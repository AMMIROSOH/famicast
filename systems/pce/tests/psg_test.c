/* pce_psg_test: the PSG (runtime/psg.c) on register programs: a square
 * wave's pitch and level, balance and volume muting, direct D/A, noise. */
#include <stdio.h>
#include <stdlib.h>

#include "psg.h"

static Psg p;
static int16_t out[2 * (PSG_RATE + 1)];

static unsigned second(void) { return psg_run(&p, PSG_RATE * PSG_CLOCKS_PER_SAMPLE, out, PSG_RATE + 1); }

static void channel(unsigned n, unsigned control, unsigned balance) {
    psg_write(&p, 0, (uint8_t)n);
    psg_write(&p, 5, (uint8_t)balance);
    psg_write(&p, 4, (uint8_t)control);
}

int main(void) {
    int failures = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)
    psg_reset(&p);
    psg_write(&p, 1, 0xFF);  /* global balance: full */
    psg_write(&p, 0, 0);
    for (int i = 0; i < 32; i++) psg_write(&p, 6, i < 16 ? 0x1F : 0x00);  /* a square, written while off */
    psg_write(&p, 2, 0x00);
    psg_write(&p, 3, 0x01);  /* period 256: 32 steps of 256 clocks, 3,579,545 / 8,192 = 437 Hz */
    channel(0, 0x9F, 0xFF);  /* on, volume 31 */
    CHECK(second() == PSG_RATE);
    int rises = 0, peak = 0;
    for (unsigned i = 1; i < PSG_RATE; i++) {
        rises += out[2 * i - 2] < 0 && out[2 * i] >= 0;
        if (abs(out[2 * i]) > peak) peak = abs(out[2 * i]);
        if (out[2 * i] != out[2 * i + 1]) { failures++; printf("FAIL: left and right differ at %u\n", i); break; }
    }
    CHECK(rises >= 436 && rises <= 438);
    CHECK(peak == 341 * 15 || peak == 341 * 16);  /* the loudest step: 65535 / 6 / 32 a level, levels -16..15 */

    channel(0, 0x9F, 0xF0);  /* right off */
    second();
    CHECK(out[2 * 100] != 0 && out[2 * 100 + 1] == 0);
    channel(0, 0x80, 0xFF);  /* volume 0: 46.5 dB down */
    second();
    for (unsigned i = 0; i < 1000; i++) CHECK(abs(out[2 * i]) <= 2 * 15);

    channel(0, 0xDF, 0xFF);  /* direct D/A */
    psg_write(&p, 6, 0x1F);
    second();
    CHECK(out[2 * 500] == 341 * 15 && out[2 * 40000] == 341 * 15);

    channel(0, 0x00, 0xFF);  /* off: silence */
    psg_write(&p, 0, 5);
    psg_write(&p, 7, 0x9F);  /* channel 5 noise, the fastest */
    channel(5, 0x9F, 0xFF);
    second();
    int pos = 0, neg = 0;
    for (unsigned i = 0; i < PSG_RATE; i++) pos += out[2 * i] > 0, neg += out[2 * i] < 0;
    CHECK(pos > PSG_RATE / 4 && neg > PSG_RATE / 4);

    if (!failures) puts("pce psg: all checks passed");
    return failures != 0;
}
