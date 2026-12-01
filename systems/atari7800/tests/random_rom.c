/* Deterministic random instructions in a banked ROM with real POKEY IRQs. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static unsigned randomized(uint8_t *out) {
    static const uint8_t op[] = {
        0xa9, 0xa2, 0xa0, 0x69, 0xe9, 0x29, 0x09, 0x49, 0xc9, 0xe0, 0xc0,
        0x85, 0xa5, 0x65, 0xe6, 0xc6, 0x06, 0x66
    };
    uint32_t rng = 0x6502e1u;
    for (unsigned i = 0; i < 96; ++i) {
        rng = rng * 1664525u + 1013904223u;
        unsigned ix = (rng >> 16) % (sizeof op / sizeof op[0]);
        out[2 * i] = op[ix];
        out[2 * i + 1] = (uint8_t)(ix < 11 ? rng >> 24 : 0xa0 + (rng >> 24 & 31));
    }
    return 192;
}

static int write_file(const char *path, const uint8_t *data, size_t size) {
    FILE *f = fopen(path, "wb");
    if (!f) return 1;
    int failed = fwrite(data, 1, size, f) != size;
    if (fclose(f)) failed = 1;
    return failed;
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    uint8_t image[128 + 65536] = {0};
    uint8_t *rom = image + 128;
    const uint8_t enter[] = {0xa9, 1, 0x8d, 0, 0x80, 0x02};
    memcpy(rom, enter, sizeof enter);
    uint8_t *bank1 = rom + 0x4000;
    unsigned n = sizeof enter - 1;
    n += randomized(bank1 + n);
    const uint8_t back[] = {0xa9, 0x5a, 0x85, 0x80, 0xa9, 0, 0x8d, 0, 0x80, 0x02};
    memcpy(bank1 + n, back, sizeof back);
    rom[n + sizeof back - 1] = 0x60;

    enum { POKEY = 0x0450 };
    uint8_t *fixed = rom + 0xc000;
    const uint8_t main[] = {
        0x78, 0xd8, 0xa2, 0xff, 0x9a, /* SEI, CLD, LDX #$FF, TXS */
        0xa9, 0, 0x85, 0x80, 0x85, 0x82,
        0x20, 0, 0x80, /* Call bank 0, which hands off to bank 1. */
        0xa5, 0x80, 0xc9, 0x5a, 0xf0, 1, 0x02, /* Verify the bank 1 marker. */
        0xa9, 3, 0x8d, (POKEY + 15) & 255, POKEY >> 8,
        0xa9, 0x40, 0x8d, (POKEY + 8) & 255, POKEY >> 8,
        0xa9, 0, 0x8d, POKEY & 255, POKEY >> 8,
        0x8d, (POKEY + 9) & 255, POKEY >> 8,
        0xa9, 1, 0x8d, (POKEY + 14) & 255, POKEY >> 8,
        0x58, 0xa2, 0x80,                         /* CLI, LDX #$80 */
        0xa5, 0x82, 0xd0, 4, 0xca, 0xd0, 0xf9, 0x02, /* Jam unless IRQ arrives. */
        0x4c, 5, 0xc0
    };
    const uint8_t irq[] = {
        0x48, 0xa9, 0, 0x8d, (POKEY + 14) & 255, POKEY >> 8,
        0xe6, 0x82, 0x68, 0x40
    };
    memcpy(fixed, main, sizeof main);
    memcpy(fixed + 0x180, irq, sizeof irq);
    fixed[0x3ffa] = 0x80; fixed[0x3ffb] = 0xc1;
    fixed[0x3ffd] = 0xc0;
    fixed[0x3ffe] = 0x80; fixed[0x3fff] = 0xc1;
    image[0] = 4;
    memcpy(image + 1, "ATARI7800", 9);
    image[50] = 1;   /* 64 KiB of SuperGame ROM. */
    image[64] = 1;
    image[67] = 2;  /* POKEY at $0450, with its IRQ connected. */
    image[69] = 1;
    return write_file(argv[1], image, sizeof image);
}
