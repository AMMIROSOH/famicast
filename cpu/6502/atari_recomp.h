#ifndef ATARI_6502_RECOMP_H
#define ATARI_6502_RECOMP_H

#include "cpu6502.h"

enum { ATARI_TRACE_BYTES = 65536 * 32 };

typedef int (*AtariRecompCode)(Cpu *, uint16_t, uint8_t);
typedef struct {
    AtariRecompCode code;
    uint8_t *trace;
    uint64_t compiled;
} AtariRecomp;

static inline int atari_dispatch(void *context, Cpu *cpu, uint16_t pc, uint8_t opcode) {
    AtariRecomp *recomp = context;
    if (recomp->trace)
        recomp->trace[(unsigned)pc * 32 + opcode / 8] |= (uint8_t)(1u << (opcode % 8));
    if (!recomp->code || !recomp->code(cpu, pc, opcode)) return 0;
    ++recomp->compiled;
    return 1;
}

#ifdef ATARI_RECOMPILED
int atari_recompiled(Cpu *, uint16_t, uint8_t);
#endif

#endif
