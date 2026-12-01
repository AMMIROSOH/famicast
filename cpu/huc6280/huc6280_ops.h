/* HuC6280 instruction helpers, shared by the interpreter and recompiled
 * code. Flags as Mesen2's PceCpu (checked by SingleStepTests huc6280). */
#ifndef HUC6280_OPS_H
#define HUC6280_OPS_H

#include "huc6280_cpu.h"

static inline uint32_t phys(const Huc6280 *c, uint16_t a) {
    return (uint32_t)c->mpr[a >> 13] << 13 | (a & 0x1FFF);
}
/* The interrupt sample at the end of every cycle (huc6280_step takes it). */
static inline void sample(Huc6280 *c) { c->pending = (c->p & HUC_FLAG_I) ? 0 : c->irq; }

/* The bus's time for one cycle. */
static inline void pass(Huc6280 *c) {
    if ((c->wait -= c->step[c->fast]) <= 0) huc6280_clock(c);
}

static inline uint8_t rd(Huc6280 *c, uint16_t a) {
    c->cycles++;
    const uint8_t *p = c->read_map[c->mpr[a >> 13]];
    uint8_t v;
    if (p) v = p[a & 0x1FFF], pass(c);
    else v = huc6280_read(c, phys(c, a));
    sample(c);
    return v;
}
static inline void wr(Huc6280 *c, uint16_t a, uint8_t v) {
    c->cycles++;
    uint8_t *p = c->write_map[c->mpr[a >> 13]];
    if (p) p[a & 0x1FFF] = v, pass(c);
    else huc6280_write(c, phys(c, a), v);
    sample(c);
}
static inline void wp(Huc6280 *c, uint32_t physical, uint8_t v) {  /* ST0-2: the VDC, not mapped */
    c->cycles++;
    huc6280_write(c, physical, v);
    sample(c);
}
static inline void idle(Huc6280 *c) {
    c->cycles++;
    pass(c);
    sample(c);
}
/* A code byte known when recompiling (in ROM: reading it has no effect). */
static inline uint8_t fetch_k(Huc6280 *c, uint16_t a, uint8_t k) { (void)a; idle(c); return k; }
static inline void push(Huc6280 *c, uint8_t v) { wr(c, 0x2100 | c->s, v); c->s--; }
static inline uint8_t pull(Huc6280 *c) { c->s++; return rd(c, 0x2100 | c->s); }

static inline void nz(Huc6280 *c, uint8_t v) {
    c->p = (uint8_t)((c->p & ~(HUC_FLAG_Z | HUC_FLAG_N)) | (v ? 0 : HUC_FLAG_Z) | (v & HUC_FLAG_N));
}
static inline void compare(Huc6280 *c, uint8_t r, uint8_t v) {
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (r >= v ? HUC_FLAG_C : 0));
    nz(c, (uint8_t)(r - v));
}
/* N and V from the memory byte (before TSB/TRB change it), Z from it ANDed
 * with A (BIT, TSB, TRB) or the immediate (TST). */
static inline void nv(Huc6280 *c, uint8_t m, uint8_t mask) {
    c->p = (uint8_t)((c->p & ~(HUC_FLAG_Z | HUC_FLAG_V | HUC_FLAG_N)) | (m & (HUC_FLAG_V | HUC_FLAG_N)) | (m & mask ? 0 : HUC_FLAG_Z));
}
static inline void op_BIT(Huc6280 *c, uint8_t v) { nv(c, v, c->a); }
static inline void op_TST(Huc6280 *c, uint8_t imm, uint8_t v) { nv(c, v, imm); }
static inline uint8_t op_TSB(Huc6280 *c, uint8_t v) { nv(c, v, c->a); return v | c->a; }
static inline uint8_t op_TRB(Huc6280 *c, uint8_t v) { nv(c, v, c->a); return (uint8_t)(v & ~c->a); }

/* src + v + C; decimal (D): BCD with V untouched. Sets C, Z, N. */
static inline uint8_t op_ADC(Huc6280 *c, uint8_t src, uint8_t v) {
    unsigned carry = c->p & HUC_FLAG_C, r;
    if (c->p & HUC_FLAG_D) {
        r = (src & 0x0F) + (v & 0x0F) + carry;
        if (r > 0x09) r += 0x06;
        r = (src & 0xF0) + (v & 0xF0) + (r > 0x0F ? 0x10 : 0) + (r & 0x0F);
        if (r > 0x9F) r += 0x60;
    } else {
        r = src + v + carry;
        c->p = (uint8_t)((c->p & ~HUC_FLAG_V) | ((~(src ^ v) & (src ^ r) & 0x80) ? HUC_FLAG_V : 0));
    }
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (r > 0xFF ? HUC_FLAG_C : 0));
    nz(c, (uint8_t)r);
    return (uint8_t)r;
}
static inline uint8_t op_SBC(Huc6280 *c, uint8_t v) {
    v = (uint8_t)~v;
    if (!(c->p & HUC_FLAG_D)) return op_ADC(c, c->a, v);
    int r = (c->a & 0x0F) + (v & 0x0F) + (c->p & HUC_FLAG_C);
    if (r <= 0x0F) r -= 0x06;
    r = (c->a & 0xF0) + (v & 0xF0) + (r > 0x0F ? 0x10 : 0) + (r & 0x0F);
    if (r <= 0xFF) r -= 0x60;
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (r > 0xFF ? HUC_FLAG_C : 0));
    nz(c, (uint8_t)r);
    return (uint8_t)r;
}

static inline uint8_t op_ASL(Huc6280 *c, uint8_t v) {
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (v >> 7));
    v = (uint8_t)(v << 1); nz(c, v); return v;
}
static inline uint8_t op_LSR(Huc6280 *c, uint8_t v) {
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (v & 1));
    v >>= 1; nz(c, v); return v;
}
static inline uint8_t op_ROL(Huc6280 *c, uint8_t v) {
    uint8_t r = (uint8_t)(v << 1 | (c->p & HUC_FLAG_C));
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (v >> 7));
    nz(c, r); return r;
}
static inline uint8_t op_ROR(Huc6280 *c, uint8_t v) {
    uint8_t r = (uint8_t)(v >> 1 | (c->p & HUC_FLAG_C) << 7);
    c->p = (uint8_t)((c->p & ~HUC_FLAG_C) | (v & 1));
    nz(c, r); return r;
}
static inline uint8_t op_INC(Huc6280 *c, uint8_t v) { v++; nz(c, v); return v; }
static inline uint8_t op_DEC(Huc6280 *c, uint8_t v) { v--; nz(c, v); return v; }

/* TMA: the MPRs selected ORed together (none: the last TAM value); TAM sets each selected one. */
static inline uint8_t op_TMA(Huc6280 *c, uint8_t m) {
    uint8_t v = m ? 0 : c->mpr_latch;
    for (int i = 0; i < 8; i++)
        if (m >> i & 1) v |= c->mpr[i];
    return v;
}
static inline void op_TAM(Huc6280 *c, uint8_t m) {
    if (!m) return;
    c->mpr_latch = c->a;
    for (int i = 0; i < 8; i++)
        if (m >> i & 1) c->mpr[i] = c->a;
}

#endif
