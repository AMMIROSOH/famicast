#ifndef ATARI5200_MACHINE_H
#define ATARI5200_MACHINE_H
#include "antic.h"
#include "cart.h"
#include "atari_recomp.h"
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
    AtariRecomp recomp;
} A52Machine;

/* ROM and BIOS buffers are borrowed for the lifetime of the machine. */
int a52_init(A52Machine *m, const uint8_t *rom, size_t size,
             const uint8_t *bios, size_t bios_size);
void a52_frame(A52Machine *m);
int a52_diff_frame(A52Machine *m, A52Machine *reference);
#endif
