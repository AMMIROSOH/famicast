#ifndef ATARI5200_MACHINE_H
#define ATARI5200_MACHINE_H
#include "antic.h"
#include "cart.h"
#include "cpu6502_recomp.h"
#include "pokey.h"

typedef struct {
    Cpu cpu;
    A52Cart cart;
    A52Antic video;
    A52Gtia gtia;
    Pokey pokey;
    const uint8_t *bios;
    uint8_t ram[0x4000];
    unsigned cycle, line, frames, dma;
    uint8_t wsync, triggers;
    Cpu6502RecompRun recomp;
} A52Machine;

/* ROM and BIOS buffers are borrowed for the lifetime of the machine. */
int a52_init(A52Machine *m, const uint8_t *rom, size_t size,
             const uint8_t *bios, size_t bios_size);
static inline int a52_bank_fetch_ready(const A52Machine *m) {
    return !m->dma && !m->wsync && (m->cycle < 2 || m->cycle >= 8);
}

int a52_block_ready(A52Machine *m, uint16_t pc);
void a52_frame(A52Machine *m);
int a52_diff_frame(A52Machine *m, A52Machine *reference);
#endif
