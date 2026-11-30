/* The HuC6280 instruction templates (huc6280.c), for the interpreter's
 * opcode switch (huc6280_gen) and for recompiled blocks. */
#ifndef HUC6280_H
#define HUC6280_H

#include "template.h"  /* Lines, Buf (core/recomp) */

/* Opcode op's mnemonic and addressing mode (each up to 3 letters). */
void huc6280_name(int op, char *mn, char *mode);
/* The template lines of opcode op. */
void huc6280_body(int op, Lines *out);
/* The interpreter's switch (huc6280_cpu.c), one case per opcode. */
void huc6280_cpu_switch(Buf *out);

#endif
