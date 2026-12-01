#ifndef ATARI7800_MACHINE_H
#define ATARI7800_MACHINE_H
#include "cart.h"
#include "cpu6502_recomp.h"
#include "riot.h"
#include "tia.h"
#include "maria.h"
#include "pokey.h"

typedef struct {
    uint16_t base[2]; /* Primary chip, then the optional $0440 chip. */
    uint8_t irq_mask;
} A78PokeyConfig;

typedef struct {
    Cpu cpu;
    A78Cart cart;
    A26Riot riot;
    A26Tia tia;
    A78Maria maria;
    A78PokeyConfig pokey_config;
    Pokey pokey[2];
    unsigned pokey_phase;
    const uint8_t *bios;
    size_t bios_size;
    uint8_t ram[4096];
    unsigned clock, line, frames, ri_phase;
    int pal;
    uint8_t control, locked, wsync;
    Cpu6502RecompRun recomp;
} A78Machine;

int a78_init(A78Machine *m, const uint8_t *rom, size_t size, A78CartType type,
             const uint8_t *bios, size_t bios_size, int pal);
int a78_init_with_pokey(A78Machine *m, const uint8_t *rom, size_t size, A78CartType type,
                        const uint8_t *bios, size_t bios_size, int pal, A78PokeyConfig pokey);
static inline int a78_cart_visible(const A78Machine *m, uint16_t pc) {
    return !m->bios_size || (m->control & 4) ||
           (unsigned)pc + 3 < 0x10000 - m->bios_size;
}

int a78_block_ready(A78Machine *m, uint16_t pc);
void a78_frame(A78Machine *m);
int a78_diff_frame(A78Machine *m, A78Machine *reference);
#endif
