#ifndef NEOGEO_RECOMP_RT_H
#define NEOGEO_RECOMP_RT_H

#include "machine.h"

/* A block hands back where run_until would act between instructions. */
#define NEOGEO_STOP(s, c) ((c)->cycles >= (s)->deadline || (c)->cycles >= (s)->watchdog_due || \
                          ((s)->irq2_due && (c)->cycles >= (s)->irq2_due) || (c)->ipl || \
                          (c)->ipl_seen || (c)->stopped || (c)->halted || (c)->trace)

/* The dispatcher rechecks the queued opcode and instruction boundary. */
#define RECOMP_CHAIN(f) return

#endif
