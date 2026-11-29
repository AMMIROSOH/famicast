#ifndef ATARI7800_MACHINE_H
#define ATARI7800_MACHINE_H
#include "cart.h"
#include "cpu6502.h"
#include "riot.h"
#include "tia.h"
#include "maria.h"

typedef struct {
    Cpu cpu;
    A78Cart cart;
    A26Riot riot;
    A26Tia tia;
    A78Maria maria;
    const uint8_t *bios;
    size_t bios_size;
    uint8_t ram[4096];
    unsigned clock, line, frames, ri_phase;
    int pal;
    uint8_t control, locked, wsync;
} A78Machine;

int a78_init(A78Machine *m, const uint8_t *rom, size_t size, A78CartType type,
             const uint8_t *bios, size_t bios_size, int pal);
void a78_frame(A78Machine *m);
#endif
