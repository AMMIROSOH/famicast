/* cart_test: every protected board's load-time decryption, run on generated
 * regions of the set's own sizes and hashed against pinned values (the
 * decryptions were checked against MAME 0.289 on the real sets:
 * docs/verification-log.md, P4), and the protection chips' bus behaviour:
 * the SMA random numbers, the PVC colour packing and bank, kof98's overlay
 * and the ALPHA-8921. Exit 1 on a failure; with -print, the hashes. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const char *set; uint32_t hash; } Pin;

static const Pin pins[] = {
#include "cart_test_pins.h"
};

static uint32_t fnv(uint32_t h, const uint8_t *p, size_t n)
{
    for (size_t i = 0; i < n; ++i)
        h = (h ^ p[i]) * 16777619u;
    return h;
}

/* The set's decrypted regions, hashed; 0 when out of memory. */
static uint32_t decrypt_hash(const RomGame *game)
{
    RomSet rom = {game, calloc(game->count, sizeof(uint8_t *))};
    uint32_t seed = 1, hash = 2166136261u;
    int ok = rom.regions != NULL;
    for (size_t i = 0; ok && i < game->count; ++i) {
        rom.regions[i] = malloc(game->regions[i].size);
        ok = rom.regions[i] != NULL;
        for (uint32_t j = 0; ok && j < game->regions[i].size; ++j) {
            seed = seed * 1103515245u + 12345u;
            rom.regions[i][j] = (uint8_t)(seed >> 16);
        }
    }
    static NeoCart cart;
    if (ok && !neogeo_cart_init(&cart, &rom))
        for (size_t i = 0; i < game->count; ++i)
            hash = fnv(hash, rom.regions[i], game->regions[i].size);
    else
        hash = 0;
    for (size_t i = 0; rom.regions && i < game->count; ++i)
        free(rom.regions[i]);
    free(rom.regions);
    return hash;
}

static int failures;

static void expect(const char *what, uint32_t got, uint32_t want)
{
    if (got != want) {
        printf("FAIL %s: %x, expected %x\n", what, (unsigned)got, (unsigned)want);
        ++failures;
    }
}

static uint16_t bus_read(NeoMachine *m, uint32_t a)
{
    uint16_t v = 0xdead;
    neogeo_cart_read(m, a, &v);
    return v;
}

static void bus_checks(void)
{
    static NeoMachine m;
    static uint8_t program[0x900000];
    m.program = program;
    m.program_size = sizeof program;

    /* SMA (kof99): 0x9a37 at 0x2fe446; the RNG from 0x2345 (MAME's random_r) */
    memset(&m.cart, 0, sizeof m.cart);
    m.cart.type = CART_SMA_KOF99;
    neogeo_cart_reset(&m.cart);
    expect("SMA 0x2fe446", bus_read(&m, 0x2fe446), 0x9a37);
    expect("SMA random 1", bus_read(&m, 0x2ffff8), 0x2345);
    expect("SMA random 2", bus_read(&m, 0x2ffffa), 0x468a);
    neogeo_cart_write(&m, 0x2ffff0, 0x0000, 3);
    expect("SMA bank 0", m.bank_base, 0x100000);

    /* PVC: unpacking 0x8fff and packing it back, then a bank switch */
    memset(&m.cart, 0, sizeof m.cart);
    m.cart.type = CART_PVC;
    neogeo_cart_write(&m, 0x2fffe0, 0x8fff, 3);
    expect("PVC unpack g/b", bus_read(&m, 0x2fffe2), 0x1e1e);
    expect("PVC unpack s/r", bus_read(&m, 0x2fffe4), 0x011e);
    neogeo_cart_write(&m, 0x2fffe8, 0x1e1e, 3);
    neogeo_cart_write(&m, 0x2fffea, 0x011e, 3);
    expect("PVC pack", bus_read(&m, 0x2fffec), 0x8fff);
    neogeo_cart_write(&m, 0x2ffff0, 0x1200, 3);
    neogeo_cart_write(&m, 0x2ffff2, 0x0034, 3);
    expect("PVC bank", m.bank_base, 0x100000 + 0x3412);

    /* kof98: the overlay at 0x100 after 0x0090 and 0x00f0 at 0x20aaaa */
    memset(&m.cart, 0, sizeof m.cart);
    m.cart.type = CART_KOF98;
    m.cart.default_rom[0] = 0x4e45;
    neogeo_cart_write(&m, 0x20aaaa, 0x0090, 3);
    expect("kof98 0x0090", bus_read(&m, 0x100), 0x00c2);
    neogeo_cart_write(&m, 0x20aaaa, 0x00f0, 3);
    expect("kof98 0x00f0", bus_read(&m, 0x102), 0x4f2d);

    /* ALPHA-8921: load a pattern, then read it back through GAD/GBD */
    memset(&m.cart, 0, sizeof m.cart);
    m.cart.type = CART_FATFURY2;
    neogeo_cart_write(&m, 0x200002, 0x0055, 3);  /* A1 set: load */
    expect("ALPHA-8921 read", bus_read(&m, 0x200000), 0x0044);
}

int main(int argc, char **argv)
{
    int print = argc > 1 && !strcmp(argv[1], "-print");
    for (size_t i = 0; i < sizeof pins / sizeof *pins; ++i) {
        const RomGame *game = rom_find(neogeo_games, neogeo_game_count, pins[i].set);
        uint32_t hash = game ? decrypt_hash(game) : 0;
        if (print)
            printf("    {\"%s\", 0x%08xu},\n", pins[i].set, (unsigned)hash);
        else
            expect(pins[i].set, hash, pins[i].hash);
    }
    if (!print)
        bus_checks();
    if (!failures && !print)
        puts("cart: all checks passed");
    return failures != 0;
}
