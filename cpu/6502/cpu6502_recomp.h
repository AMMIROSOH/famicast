#ifndef CPU6502_RECOMP_H
#define CPU6502_RECOMP_H

#include <stddef.h>
#include "cpu6502.h"

typedef unsigned (*Cpu6502Block)(Cpu *);
typedef struct {
    uint32_t hash;
    size_t size;
    const uint8_t *image;
    Cpu6502Block (*lookup)(unsigned bank, uint16_t pc);
} Cpu6502Program;

enum { CPU6502_TRACE_BANKS = 256, CPU6502_TRACE_BANK_BYTES = 65536 / 8 };

typedef struct {
    uint8_t bits[CPU6502_TRACE_BANKS][CPU6502_TRACE_BANK_BYTES];
} Cpu6502Trace;

static inline void cpu6502_trace_mark(Cpu6502Trace *trace, unsigned bank, uint16_t pc) {
    trace->bits[bank][pc / 8] |= (uint8_t)(1u << (pc % 8));
}

typedef struct {
    const Cpu6502Program *program;
    Cpu6502Trace *trace;
    uint64_t instructions, blocks, cycles;
} Cpu6502RecompRun;

uint32_t cpu6502_rom_hash(const uint8_t *image, size_t size);
int cpu6502_trace_write(const char *path, const Cpu6502Trace *trace, uint32_t hash);
int cpu6502_trace_read(const char *path, Cpu6502Trace *trace, uint32_t hash);

typedef struct {
    void *context;
    /* Return a ROM byte or -1 for RAM, I/O, mapper hotspots or another bank. */
    int (*code)(void *context, unsigned bank, uint16_t pc);
    unsigned banks, page_shift;
    const uint16_t *entries;
    size_t entry_count;
    const Cpu6502Trace *trace;
    const char *header, *block_decl;
    void (*block_stop)(void *context, unsigned bank, uint16_t pc, char *out, size_t size);
} Cpu6502Recomp;

void cpu6502_recomp_emit(const Cpu6502Recomp *r, const char *path,
                         const uint8_t *image, size_t size, int embed);

extern const Cpu6502Program cpu6502_program;
#endif
