/* HuC6280 CPU core (the PC Engine's): state, bus interface, interpreter.
 *
 * Logical addresses are 16 bits; the MPRs map each 8 KB of them onto a
 * 21-bit physical bus (MPR i holds address bits 13-20 for $i000-$iFFF / 2).
 * The bus is the system's: it implements huc6280_read/write/idle, one CPU
 * cycle per call, with physical addresses. The on-chip timer, interrupt
 * controller, I/O port and PSG are the system's devices too: they sit on
 * the physical bus ($1FE800-$1FFFFF). */
#ifndef HUC6280_CPU_H
#define HUC6280_CPU_H

#include <stdint.h>

enum {
    HUC_FLAG_C = 0x01, HUC_FLAG_Z = 0x02, HUC_FLAG_I = 0x04, HUC_FLAG_D = 0x08,
    HUC_FLAG_B = 0x10, HUC_FLAG_T = 0x20, HUC_FLAG_V = 0x40, HUC_FLAG_N = 0x80
};

/* The interrupt lines, as the interrupt controller's bits ($1402/$1403). */
enum { HUC_IRQ2 = 1, HUC_IRQ1 = 2, HUC_TIMER = 4 };

typedef struct Huc6280 {
    uint16_t pc;
    uint8_t a, x, y, s, p;
    uint8_t mpr[8];
    uint8_t mpr_latch;  /* the last value TAM wrote: TMA #0 reads it */
    uint8_t t;          /* T was set when this instruction started (it is cleared then) */
    uint8_t fast;       /* CSH: 7.16 MHz; CSL (reset): 1.79 MHz */
    uint8_t irq;        /* HUC_* lines asserted and not disabled, set by the system */
    uint8_t pending;    /* irq unless I, sampled every cycle: taken before the next instruction */
    uint64_t cycles;    /* CPU cycles since power-on; +1 per read, write or idle cycle */
    void *bus;          /* the system's context */
    /* Optional fast path, set up by the bus (all NULL/0: every cycle goes
     * through huc6280_read/write/idle, as the test bus wants). By physical
     * bank, memory without side effects; `wait` is how many of the bus's
     * clocks may pass before it must run, step[fast] how many a cycle takes. */
    const uint8_t *read_map[256];
    uint8_t *write_map[256];
    int32_t wait, step[2];
} Huc6280;

/* The system's bus. Each call is one CPU cycle; c->cycles is already counted.
 * huc6280_clock: the cycle is off `wait`, which has run out (with no fast
 * path: on every idle cycle). */
uint8_t huc6280_read(Huc6280 *c, uint32_t addr);
void huc6280_write(Huc6280 *c, uint32_t addr, uint8_t v);
void huc6280_clock(Huc6280 *c);

void huc6280_reset(Huc6280 *c);  /* MPR7 = 0, slow, I set, D and T clear; PC from $FFFE */
void huc6280_step(Huc6280 *c);   /* one instruction, or one interrupt entry */
int huc6280_interrupt(Huc6280 *c);  /* the entry alone, when one is due: 1 = taken (for recompiled code's runtime) */

#endif
