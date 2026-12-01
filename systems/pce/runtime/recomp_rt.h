/* Interface between the PC Engine runtime and recompiled HuC6280 code
 * (systems/pce/recomp). A block runs from c->pc, an instruction at a time,
 * until PCE_STOP or a page check says the runtime must take over; the
 * generated code bakes the opcode and its operands into constants. */
#ifndef PCE_RECOMP_RT_H
#define PCE_RECOMP_RT_H

#include "pce.h"

typedef void (*PceRecompFn)(Huc6280 *c);

typedef struct {
    uint32_t crc;  /* of the ROM it was made from (Pce.crc) */
    /* The block with the instruction at pc, its 8 KB of addresses holding
     * ROM page `page`; NULL when that instruction was not recompiled. */
    PceRecompFn (*lookup)(uint16_t pc, unsigned page);
} PceRecompProgram;

/* Defined by the generated code; NULL in interpreter-only builds. */
extern const PceRecompProgram *const pce_recomp_program;

/* Back to the runtime when it would do something else before the next
 * instruction (pce_frame): the frame is over or an interrupt is due. */
#define PCE_STOP(m, c) ((m)->frame_done || (c)->pending)

/* A guaranteed tail call where the compiler has one, else back to the
 * runtime, which looks the next block up. */
#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 15)
#define RECOMP_CHAIN(f) __attribute__((musttail)) return f(c)
#else
#define RECOMP_CHAIN(f) return
#endif

#endif
