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
    if (argc != 3) return 2;
    uint8_t rom[40960] = {0};
    /* The read changes the page while an instruction from bank 0 runs. */
    const uint8_t enter[] = {0xad, 0xf7, 0x4f, 0x02};
    memcpy(rom, enter, sizeof enter);
    uint8_t *bank1 = rom + 0x1000;
    unsigned n = sizeof enter - 1;
    n += randomized(bank1 + n);
    const uint8_t back[] = {0xa9, 0x5a, 0x85, 0x80, 0x8d, 0xf6, 0x4f, 0x02};
    memcpy(bank1 + n, back, sizeof back);
    rom[n + sizeof back - 1] = 0x60; /* RTS after the write selects bank 0. */

    enum { POKEY = 0xe800 };
    uint8_t *fixed = rom + 0x8000;
    const uint8_t main[] = {
        0x78, 0xd8, 0xa2, 0xff, 0x9a, /* SEI, CLD, LDX #$FF, TXS */
        0xa9, 0, 0x85, 0x80, 0x85, 0x82,
        0x20, 0, 0x40, /* Call bank 0, which hands off to bank 1. */
        0xa5, 0x80, 0xc9, 0x5a, 0xf0, 1, 0x02, /* Verify the bank 1 marker. */
        0xa9, 3, 0x8d, (POKEY + 15) & 255, POKEY >> 8,
        0xa9, 0x40, 0x8d, (POKEY + 8) & 255, POKEY >> 8,
        0xa9, 0, 0x8d, POKEY & 255, POKEY >> 8,
        0x8d, (POKEY + 9) & 255, POKEY >> 8,
        0xa9, 1, 0x8d, (POKEY + 14) & 255, POKEY >> 8,
        0x58, 0xa2, 0x80,                         /* CLI, LDX #$80 */
        0xa5, 0x82, 0xd0, 4, 0xca, 0xd0, 0xf9, 0x02, /* Jam unless IRQ arrives. */
        0x4c, 5, 0x80
    };
    const uint8_t irq[] = {
        0x48, 0xa9, 0, 0x8d, (POKEY + 14) & 255, POKEY >> 8,
        0xe6, 0x82, 0x68, 0x40
    };
    memcpy(fixed, main, sizeof main);
    memcpy(fixed + 0x180, irq, sizeof irq);
    rom[0x9fff] = 0x80; /* Cartridge entry at $BFFE. */
    uint8_t bios[2048] = {0x6c, 0xfe, 0xbf};
    bios[0x7fa] = 0x80; bios[0x7fb] = 0x81;
    bios[0x7fd] = 0xf8;
    bios[0x7fe] = 0x80; bios[0x7ff] = 0x81;
    return write_file(argv[1], rom, sizeof rom) || write_file(argv[2], bios, sizeof bios);
}
