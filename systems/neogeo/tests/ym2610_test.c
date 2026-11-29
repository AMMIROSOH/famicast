/* ym2610_test [LOG]: a fixed register program on the YM2610 (FM with the LFO,
 * the SSG's tone, noise and envelope, ADPCM-A and repeating ADPCM-B over
 * synthetic sample data), its samples hashed and pinned. The hash was pinned
 * after the same program, written to LOG in neogeo_headless's NEOGEO_YMLOG
 * format, was replayed through MAME 0.289's ymfm: ADPCM-A, ADPCM-B and the SSG
 * matched it sample for sample, FM to a correlation of 0.9999
 * (systems/neogeo/docs/verification-log.md, P3). Exit 1 on a failure. */
#include "ym2610.h"

#include <stdio.h>

#define YM2610_GOLDEN 0x2191b595u

typedef struct { uint32_t sample; uint8_t port, reg, value; } Write;

static const Write program[] = {
    /* FM channel 2 (the chip's first): algorithm 4, feedback 5, the LFO on, both sides */
    {0, 0, 0x22, 0x0b},
    {0, 0, 0x31, 0x71}, {0, 0, 0x35, 0x02}, {0, 0, 0x39, 0x34}, {0, 0, 0x3d, 0x01},
    {0, 0, 0x41, 0x23}, {0, 0, 0x45, 0x10}, {0, 0, 0x49, 0x2c}, {0, 0, 0x4d, 0x00},
    {0, 0, 0x51, 0x5f}, {0, 0, 0x55, 0x1f}, {0, 0, 0x59, 0x9a}, {0, 0, 0x5d, 0x1f},
    {0, 0, 0x61, 0x8c}, {0, 0, 0x65, 0x05}, {0, 0, 0x69, 0x0a}, {0, 0, 0x6d, 0x86},
    {0, 0, 0x71, 0x05}, {0, 0, 0x75, 0x02}, {0, 0, 0x79, 0x03}, {0, 0, 0x7d, 0x04},
    {0, 0, 0x81, 0x27}, {0, 0, 0x85, 0x1a}, {0, 0, 0x89, 0x45}, {0, 0, 0x8d, 0x1f},
    {0, 0, 0xb1, 0x2c}, {0, 0, 0xb5, 0xf5}, {0, 0, 0xa5, 0x22}, {0, 0, 0xa1, 0x69},
    {0, 0, 0x28, 0xf1},
    /* SSG: tone A, noise on B, the envelope on C */
    {0, 0, 0x00, 0x00}, {0, 0, 0x01, 0x01}, {0, 0, 0x06, 0x0c}, {0, 0, 0x07, 0x2a},
    {0, 0, 0x08, 0x0c}, {0, 0, 0x09, 0x08}, {0, 0, 0x0a, 0x10},
    {0, 0, 0x04, 0x40}, {0, 0, 0x0b, 0x00}, {0, 0, 0x0c, 0x02}, {0, 0, 0x0d, 0x0e},
    /* ADPCM-A channel 1: bytes 0x0000-0x03ff, full level, both sides */
    {0, 2, 0x01, 0x3f}, {0, 2, 0x08, 0xdf}, {0, 2, 0x10, 0x00}, {0, 2, 0x18, 0x00},
    {0, 2, 0x20, 0x03}, {0, 2, 0x28, 0x00}, {0, 2, 0x00, 0x01},
    /* ADPCM-B: bytes 0x1000-0x13ff, repeating */
    {0, 0, 0x11, 0xc0}, {0, 0, 0x12, 0x10}, {0, 0, 0x13, 0x00}, {0, 0, 0x14, 0x13},
    {0, 0, 0x15, 0x00}, {0, 0, 0x19, 0x00}, {0, 0, 0x1a, 0x40}, {0, 0, 0x1b, 0xff},
    {0, 0, 0x10, 0x90},
    /* key off, then the ADPCM-A end flag cleared */
    {12000, 0, 0x28, 0x01}, {12000, 0, 0x08, 0x00}, {16000, 0, 0x1c, 0x01}, {16000, 0, 0x1c, 0x00},
};

int main(int argc, char **argv)
{
    static uint8_t rom[0x2000];
    uint32_t seed = 1;
    for (size_t i = 0; i < sizeof rom; ++i) {
        seed = seed * 1103515245u + 12345u;
        rom[i] = (uint8_t)(seed >> 16);
    }
    FILE *log = argc > 1 ? fopen(argv[1], "wb") : NULL;
    static Ym2610 ym;
    ym2610_reset(&ym, rom, sizeof rom, rom, sizeof rom);
    uint32_t hash = 2166136261u;
    long energy[3] = {0, 0, 0};
    size_t next = 0;
    int failures = 0, flagged = 0;
    for (uint32_t sample = 0; sample < 20000; ++sample) {
        for (; next < sizeof program / sizeof *program && program[next].sample == sample; ++next) {
            const Write *w = &program[next];
            uint8_t bytes[2][3] = {{w->port, w->reg}, {(uint8_t)(w->port + 1), w->value}};
            for (int k = 0; k < 2; ++k) {
                if (log) {
                    uint8_t record[10] = {0};
                    for (int i = 0; i < 8; ++i)
                        record[i] = (uint8_t)((uint64_t)sample >> (8 * i));
                    record[8] = bytes[k][0];
                    record[9] = bytes[k][1];
                    fwrite(record, sizeof record, 1, log);
                }
                ym2610_write(&ym, bytes[k][0], bytes[k][1]);
            }
        }
        int32_t mix[2];
        int ssg;
        ym2610_sample_parts(&ym, mix, &ssg);
        int32_t values[3] = {mix[0], mix[1], ssg};
        for (int k = 0; k < 3; ++k) {
            uint32_t v = (uint32_t)values[k];
            for (int b = 0; b < 4; ++b)
                hash = (hash ^ (v >> (8 * b) & 0xff)) * 16777619u;
            energy[k] += values[k] < 0 ? -values[k] : values[k];
        }
        if (sample == 15000)
            flagged = ym2610_read(&ym, 2);
    }
    if (log)
        fclose(log);
    if (!energy[0] || !energy[1] || !energy[2]) {
        printf("FAIL silent output: %ld %ld %ld\n", energy[0], energy[1], energy[2]);
        ++failures;
    }
    if (!(flagged & 1)) {
        printf("FAIL ADPCM-A end flag not set: %02x\n", flagged);
        ++failures;
    }
    if (ym2610_read(&ym, 2) & 1) {
        puts("FAIL ADPCM-A end flag not cleared");
        ++failures;
    }
    if (hash != YM2610_GOLDEN) {
        printf("FAIL YM2610 samples changed: hash %08x\n", (unsigned)hash);
        ++failures;
    }
    if (!failures)
        puts("ym2610: all checks passed");
    return failures != 0;
}
