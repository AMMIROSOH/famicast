/* Neo Geo protected and encrypted cartridges, ported from MAME 0.289
 * devices/bus/neogeo (prot_cmc, prot_sma, prot_pcm2, prot_pvc, prot_kof98,
 * prot_kof2k2, prot_mslugx, prot_fatfury2 with machine/alpha_8921,
 * prot_misc, prot_cthd, prot_kof2k3bl, boot_kof10th, sbp) and the slot
 * hookup in snk/neogeo.cpp set_slot_idx.
 *
 * MAME holds the 68000 ROM as host-endian words; here it is big-endian bytes,
 * the 68000's own order. Word operations go through rd/wr; MAME's raw byte
 * index i is byte i ^ 1 here (MAME's BYTE_XOR_LE is a no-op on its
 * little-endian hosts), which every byte shuffle below keeps by moving even
 * offsets and lengths, except where written out. */
#include "machine.h"

#include <stdlib.h>
#include <string.h>

#include "cmc_tables.h"

typedef struct {
    uint8_t *cpu, *spr, *fix, *ym, *ymd, *audio, *crypt;
    uint32_t cpu_size, spr_size, fix_size, ym_size, ymd_size, audio_size, crypt_size;
    NeoCart *cart;
    int failed;
} Rom;

static uint32_t swapbits(uint32_t v, int n, const int *b)
{
    uint32_t r = 0;
    for (int i = 0; i < n; ++i)
        r |= (v >> b[i] & 1) << (n - 1 - i);
    return r;
}
/* MAME's bitswap<N>(v, highest source bit first, ...) */
#define BITSWAP(v, n, ...) swapbits((uint32_t)(v), (n), (const int[]){__VA_ARGS__})

static uint16_t rd(const uint8_t *p, uint32_t word) { return (uint16_t)(p[2 * word] << 8 | p[2 * word + 1]); }
static void wr(uint8_t *p, uint32_t word, uint16_t v) { p[2 * word] = (uint8_t)(v >> 8); p[2 * word + 1] = (uint8_t)v; }

static uint8_t *scratch(Rom *r, size_t size)
{
    uint8_t *p = calloc(1, size);  /* zeroed like MAME's vectors: some shuffles leave parts unwritten */
    if (!p)
        r->failed = 1;
    return p;
}

static int fits(const uint8_t *p, uint32_t size, uint32_t need) { return p && size >= need; }

/* ---- CMC42 / CMC50 ---- */

typedef struct {
    const uint8_t *t0_03, *t0_12, *t1_03, *t1_12, *a8_1, *a8_2, *a16_1, *a16_2, *a0;
} CmcTables;

static const CmcTables cmc42 = {kof99_type0_t03, kof99_type0_t12, kof99_type1_t03, kof99_type1_t12,
    kof99_address_8_15_xor1, kof99_address_8_15_xor2, kof99_address_16_23_xor1, kof99_address_16_23_xor2,
    kof99_address_0_7_xor};
static const CmcTables cmc50 = {kof2000_type0_t03, kof2000_type0_t12, kof2000_type1_t03, kof2000_type1_t12,
    kof2000_address_8_15_xor1, kof2000_address_8_15_xor2, kof2000_address_16_23_xor1, kof2000_address_16_23_xor2,
    kof2000_address_0_7_xor};

static void cmc_pair(const CmcTables *t, uint8_t *r0, uint8_t *r1, uint8_t c0, uint8_t c1,
                     const uint8_t *hi, const uint8_t *lo, const uint8_t *t1, uint32_t base, int invert)
{
    uint8_t tmp = t1[(base & 0xff) ^ t->a0[(base >> 8) & 0xff]];
    uint8_t xor0 = (uint8_t)((hi[(base >> 8) & 0xff] & 0xfe) | (tmp & 1));
    uint8_t xor1 = (uint8_t)((tmp & 0xfe) | (lo[(base >> 8) & 0xff] & 1));
    *r0 = (uint8_t)((invert ? c1 : c0) ^ xor0);
    *r1 = (uint8_t)((invert ? c0 : c1) ^ xor1);
}

static void cmc_gfx(Rom *r, const CmcTables *t, int extra_xor)
{
    uint8_t *rom = r->spr;
    uint32_t size = r->spr_size;
    if (!rom || !size)
        return;
    uint8_t *buf = scratch(r, size);
    if (!buf)
        return;
    for (uint32_t p = 0; p < size / 4; ++p) {
        cmc_pair(t, &buf[4 * p], &buf[4 * p + 3], rom[4 * p], rom[4 * p + 3], t->t0_03, t->t0_12, t->t1_03, p, (p >> 8) & 1);
        cmc_pair(t, &buf[4 * p + 1], &buf[4 * p + 2], rom[4 * p + 1], rom[4 * p + 2], t->t0_12, t->t0_03, t->t1_12, p,
                 ((p >> 16) ^ t->a16_2[(p >> 8) & 0xff]) & 1);
    }
    for (uint32_t p = 0; p < size / 4; ++p) {
        uint32_t b = p ^ (uint32_t)extra_xor;
        b ^= (uint32_t)t->a8_1[(b >> 16) & 0xff] << 8;
        b ^= (uint32_t)t->a8_2[b & 0xff] << 8;
        b ^= (uint32_t)t->a16_1[b & 0xff] << 16;
        b ^= (uint32_t)t->a16_2[(b >> 8) & 0xff] << 16;
        b ^= t->a0[(b >> 8) & 0xff];
        if (size == 0x3000000)  /* preisle2 */
            b = p < 0x2000000 / 4 ? b & (0x2000000 / 4 - 1) : 0x2000000 / 4 + (b & (0x1000000 / 4 - 1));
        else if (size == 0x6000000)
            b = p < 0x4000000 / 4 ? b & (0x4000000 / 4 - 1) : 0x4000000 / 4 + (b & (0x1000000 / 4 - 1));
        else
            b &= size / 4 - 1;
        memcpy(&rom[4 * p], &buf[4 * b], 4);
    }
    free(buf);
}

/* the S data comes from the end of the C data */
static void sfix(Rom *r)
{
    if (!r->spr || !r->fix || r->spr_size < r->fix_size)
        return;
    const uint8_t *src = r->spr + r->spr_size - r->fix_size;
    for (uint32_t i = 0; i < r->fix_size; ++i)
        r->fix[i] = src[(i & ~0x1fu) + ((i & 7) << 2) + ((~i & 8) >> 2) + ((i & 0x10) >> 4)];
}

static uint32_t m1_scramble(uint32_t address, uint16_t key)
{
    static const int p1[8][16] = {
        {15,14,10,7,1,2,3,8,0,12,11,13,6,9,5,4},
        {7,1,8,11,15,9,2,3,5,13,4,14,10,0,6,12},
        {8,6,14,3,10,7,15,1,4,0,2,5,13,11,12,9},
        {2,8,15,9,3,4,11,7,13,6,0,10,1,12,14,5},
        {1,13,6,15,14,3,8,10,9,4,7,12,5,2,0,11},
        {11,15,3,4,7,0,9,2,6,14,12,1,8,5,10,13},
        {10,5,13,8,6,15,1,14,11,9,3,0,12,7,4,2},
        {9,3,7,0,2,12,4,11,14,10,5,8,15,13,1,6},
    };
    uint32_t block = (address >> 16) & 7, aux = address & 0xffff;
    aux ^= BITSWAP(key, 16, 12,0,2,4,8,15,7,13,10,1,3,6,11,9,14,5);
    int order[16];
    for (int i = 0; i < 16; ++i)
        order[i] = p1[block][15 - i];
    aux = swapbits(aux, 16, order);
    aux ^= m1_address_0_7_xor[(aux >> 8) & 0xff];
    aux ^= (uint32_t)m1_address_8_15_xor[aux & 0xff] << 8;
    aux = BITSWAP(aux, 16, 7,15,14,6,5,13,12,4,11,3,10,2,9,1,8,0);
    return block << 16 | aux;
}

static void cmc50_m1(Rom *r)
{
    if (!fits(r->crypt, r->crypt_size, 0x80000) || !fits(r->audio, r->audio_size, 0x90000))
        return;
    uint8_t *buf = scratch(r, 0x80000);
    if (!buf)
        return;
    uint16_t key = 0;  /* the CMC50 keys on a checksum of the first 64 KiB */
    for (uint32_t i = 0; i < 0x10000; ++i)
        key = (uint16_t)(key + r->crypt[i]);
    for (uint32_t i = 0; i < 0x80000; ++i)
        buf[i] = r->crypt[m1_scramble(i, key)];
    memcpy(r->crypt, buf, 0x80000);
    memcpy(r->audio, buf, 0x10000);
    memcpy(r->audio + 0x10000, buf, 0x80000);
    free(buf);
}

/* ---- NEO-PCM2 ---- */

static void pcm2_decrypt(Rom *r, uint32_t value)
{
    if (!r->ym)
        return;
    uint8_t buf[16];
    for (uint32_t i = 0; i + value <= r->ym_size; i += value) {
        memcpy(buf, r->ym + i, value);
        for (uint32_t j = 0; j < value / 2; ++j)
            memcpy(r->ym + i + 2 * j, buf + 2 * (j ^ (value / 4)), 2);
    }
}

static void pcm2_swap(Rom *r, int value)
{
    static const uint32_t addrs[7][2] = {
        {0x000000,0xa5000}, {0xffce20,0x01000}, {0xfe2cf6,0x4e001}, {0xffac28,0xc2000},
        {0xfeb2c0,0x0a000}, {0xff14ea,0xa7001}, {0xffb440,0x02000}};
    static const uint8_t xordata[7][8] = {
        {0xf9,0xe0,0x5d,0xf3,0xea,0x92,0xbe,0xef}, {0xc4,0x83,0xa8,0x5f,0x21,0x27,0x64,0xaf},
        {0xc3,0xfd,0x81,0xac,0x6d,0xe7,0xbf,0x9e}, {0xc3,0xfd,0x81,0xac,0x6d,0xe7,0xbf,0x9e},
        {0xcb,0x29,0x7d,0x43,0xd2,0x3a,0xc2,0xb4}, {0x4b,0xa4,0x63,0x46,0xf0,0x91,0xea,0x62},
        {0x4b,0xa4,0x63,0x46,0xf0,0x91,0xea,0x62}};
    if (!fits(r->ym, r->ym_size, 0x1000000))
        return;
    uint8_t *buf = scratch(r, 0x1000000);
    if (!buf)
        return;
    memcpy(buf, r->ym, 0x1000000);
    for (uint32_t i = 0; i < 0x1000000; ++i) {
        uint32_t j = (i & 0xfe0000) | (i & 1) << 16 | (i & 0xfffe) | (i >> 16 & 1);  /* bits 0 and 16 swapped */
        j ^= addrs[value][1];
        r->ym[j] = buf[(i + addrs[value][0]) & 0xffffff] ^ xordata[value][j & 7];
    }
    free(buf);
}

/* ---- SMA ---- */

static void sma_data(uint8_t *base, const int *bits)
{
    for (uint32_t i = 0; i < 0x800000 / 2; ++i)
        wr(base + 0x100000, i, (uint16_t)swapbits(rd(base + 0x100000, i), 16, bits));
}

static void sma_blocks(uint8_t *rom, uint32_t bytes, uint32_t block, int n, const int *bits)
{
    uint8_t buffer[0x10000];
    for (uint32_t i = 0; i + block <= bytes; i += block) {
        memcpy(buffer, rom + i, block);
        for (uint32_t j = 0; j < block / 2; ++j)
            memcpy(rom + i + 2 * j, buffer + 2 * swapbits(j, n, bits), 2);
    }
}

static void sma_fixed(uint8_t *base, uint32_t from, const int *bits)
{
    for (uint32_t i = 0; i < 0x0c0000 / 2; ++i)
        wr(base, i, rd(base, from / 2 + swapbits(i, 19, bits)));
}

static void sma_decrypt(Rom *r, int which)
{
    if (!fits(r->cpu, r->cpu_size, 0x900000))
        return;
    uint8_t *b = r->cpu;
    switch (which) {
    case CART_SMA_KOF99:
        sma_data(b, (const int[]){13,7,3,0,9,4,5,6,1,12,8,14,10,11,2,15});
        sma_blocks(b + 0x100000, 0x600000, 0x800, 10, (const int[]){6,2,4,9,8,3,1,7,0,5});
        sma_fixed(b, 0x700000, (const int[]){18,11,6,14,17,16,5,8,10,12,0,4,3,2,7,9,15,13,1});
        break;
    case CART_SMA_GAROU:
        sma_data(b, (const int[]){13,12,14,10,8,2,3,1,5,9,11,4,15,0,6,7});
        sma_fixed(b, 0x710000, (const int[]){18,4,5,16,14,7,9,6,13,17,15,3,1,2,12,11,8,10,0});
        sma_blocks(b + 0x100000, 0x800000, 0x8000, 14, (const int[]){9,4,8,3,13,6,2,7,0,12,1,11,10,5});
        break;
    case CART_SMA_GAROUH:
        sma_data(b, (const int[]){14,5,1,11,7,4,10,15,3,12,8,13,0,2,9,6});
        sma_fixed(b, 0x7f8000, (const int[]){18,5,16,11,2,6,7,17,3,12,8,14,4,0,9,1,10,15,13});
        sma_blocks(b + 0x100000, 0x800000, 0x8000, 14, (const int[]){12,8,1,7,11,3,13,10,6,9,5,4,0,2});
        break;
    case CART_SMA_MSLUG3:
        sma_data(b, (const int[]){4,11,14,3,1,13,0,7,2,8,12,15,10,9,5,6});
        sma_fixed(b, 0x5d0000, (const int[]){18,15,2,1,13,3,0,9,6,16,4,11,5,7,12,17,14,10,8});
        sma_blocks(b + 0x100000, 0x800000, 0x10000, 15, (const int[]){2,11,0,14,6,4,13,8,9,3,10,7,5,12,1});
        break;
    case CART_SMA_MSLUG3A:
        sma_data(b, (const int[]){2,11,12,14,9,3,1,4,13,7,6,8,10,15,0,5});
        sma_fixed(b, 0x5d0000, (const int[]){18,1,16,14,7,17,5,8,4,15,6,3,2,0,13,10,12,9,11});
        sma_blocks(b + 0x100000, 0x800000, 0x10000, 15, (const int[]){12,0,11,3,4,13,6,8,14,7,5,2,10,9,1});
        break;
    case CART_SMA_KOF2K:
        sma_data(b, (const int[]){12,8,11,3,15,14,7,0,10,13,6,5,9,2,1,4});
        sma_blocks(b + 0x100000, 0x63a000, 0x800, 10, (const int[]){4,1,3,8,6,2,7,0,9,5});
        sma_fixed(b, 0x73a000, (const int[]){18,8,4,15,13,3,14,16,2,6,17,7,12,10,0,5,11,1,9});
        break;
    }
}

static uint32_t sma_bank(int type, uint16_t sel)
{
    static const uint32_t kof99[64] = {
        0x000000, 0x100000, 0x200000, 0x300000, 0x3cc000, 0x4cc000, 0x3f2000, 0x4f2000,
        0x407800, 0x507800, 0x40d000, 0x50d000, 0x417800, 0x517800, 0x420800, 0x520800,
        0x424800, 0x524800, 0x429000, 0x529000, 0x42e800, 0x52e800, 0x431800, 0x531800,
        0x54d000, 0x551000, 0x567000, 0x592800, 0x588800, 0x581800, 0x599800, 0x594800,
        0x598000};
    static const uint32_t garou[64] = {
        0x000000, 0x100000, 0x200000, 0x300000, 0x280000, 0x380000, 0x2d0000, 0x3d0000,
        0x2f0000, 0x3f0000, 0x400000, 0x500000, 0x420000, 0x520000, 0x440000, 0x540000,
        0x498000, 0x598000, 0x4a0000, 0x5a0000, 0x4a8000, 0x5a8000, 0x4b0000, 0x5b0000,
        0x4b8000, 0x5b8000, 0x4c0000, 0x5c0000, 0x4c8000, 0x5c8000, 0x4d0000, 0x5d0000,
        0x458000, 0x558000, 0x460000, 0x560000, 0x468000, 0x568000, 0x470000, 0x570000,
        0x478000, 0x578000, 0x480000, 0x580000, 0x488000, 0x588000, 0x490000, 0x590000,
        0x5d0000, 0x5d8000, 0x5e0000, 0x5e8000, 0x5f0000, 0x5f8000, 0x600000};
    static const uint32_t garouh[64] = {
        0x000000, 0x100000, 0x200000, 0x300000, 0x280000, 0x380000, 0x2d0000, 0x3d0000,
        0x2c8000, 0x3c8000, 0x400000, 0x500000, 0x420000, 0x520000, 0x440000, 0x540000,
        0x598000, 0x698000, 0x5a0000, 0x6a0000, 0x5a8000, 0x6a8000, 0x5b0000, 0x6b0000,
        0x5b8000, 0x6b8000, 0x5c0000, 0x6c0000, 0x5c8000, 0x6c8000, 0x5d0000, 0x6d0000,
        0x458000, 0x558000, 0x460000, 0x560000, 0x468000, 0x568000, 0x470000, 0x570000,
        0x478000, 0x578000, 0x480000, 0x580000, 0x488000, 0x588000, 0x490000, 0x590000,
        0x5d8000, 0x6d8000, 0x5e0000, 0x6e0000, 0x5e8000, 0x6e8000, 0x6e8000};
    static const uint32_t mslug3[64] = {
        0x000000, 0x020000, 0x040000, 0x060000, 0x070000, 0x090000, 0x0b0000, 0x0d0000,
        0x0e0000, 0x0f0000, 0x120000, 0x130000, 0x140000, 0x150000, 0x180000, 0x190000,
        0x1a0000, 0x1b0000, 0x1e0000, 0x1f0000, 0x200000, 0x210000, 0x240000, 0x250000,
        0x260000, 0x270000, 0x2a0000, 0x2b0000, 0x2c0000, 0x2d0000, 0x300000, 0x310000,
        0x320000, 0x330000, 0x360000, 0x370000, 0x380000, 0x390000, 0x3c0000, 0x3d0000,
        0x400000, 0x410000, 0x440000, 0x450000, 0x460000, 0x470000, 0x4a0000, 0x4b0000,
        0x4c0000};
    static const uint32_t mslug3a[64] = {
        0x000000, 0x030000, 0x040000, 0x070000, 0x080000, 0x0a0000, 0x0c0000, 0x0e0000,
        0x0f0000, 0x100000, 0x130000, 0x140000, 0x150000, 0x160000, 0x190000, 0x1a0000,
        0x1b0000, 0x1c0000, 0x1f0000, 0x200000, 0x210000, 0x220000, 0x250000, 0x260000,
        0x270000, 0x280000, 0x2b0000, 0x2c0000, 0x2d0000, 0x2e0000, 0x310000, 0x320000,
        0x330000, 0x340000, 0x370000, 0x380000, 0x390000, 0x3a0000, 0x3d0000, 0x3e0000,
        0x400000, 0x410000, 0x440000, 0x450000, 0x460000, 0x470000, 0x4a0000, 0x4b0000,
        0x4c0000};
    static const uint32_t kof2000[64] = {
        0x000000, 0x100000, 0x200000, 0x300000, 0x3f7800, 0x4f7800, 0x3ff800, 0x4ff800,
        0x407800, 0x507800, 0x40f800, 0x50f800, 0x416800, 0x516800, 0x41d800, 0x51d800,
        0x424000, 0x524000, 0x523800, 0x623800, 0x526000, 0x626000, 0x528000, 0x628000,
        0x52a000, 0x62a000, 0x52b800, 0x62b800, 0x52d000, 0x62d000, 0x52e800, 0x62e800,
        0x618000, 0x619000, 0x61a000, 0x61a800};
    switch (type) {
    case CART_SMA_KOF99: return 0x100000 + kof99[BITSWAP(sel, 6, 5, 12, 10, 8, 6, 14)];
    case CART_SMA_GAROU: return 0x100000 + garou[BITSWAP(sel, 6, 12, 14, 6, 7, 9, 5)];
    case CART_SMA_GAROUH: return 0x100000 + garouh[BITSWAP(sel, 6, 13, 11, 2, 14, 8, 4)];
    case CART_SMA_MSLUG3: return 0x100000 + mslug3[BITSWAP(sel, 6, 9, 3, 6, 15, 12, 14)];
    case CART_SMA_MSLUG3A: return 0x100000 + mslug3a[BITSWAP(sel, 6, 11, 12, 6, 1, 3, 15)];
    default: return 0x100000 + kof2000[BITSWAP(sel, 6, 5, 10, 3, 7, 14, 15)];
    }
}

static uint16_t sma_random(NeoCart *c)
{
    uint16_t old = c->rng, r = c->rng;
    uint16_t bit = ((r >> 2) ^ (r >> 3) ^ (r >> 5) ^ (r >> 6) ^ (r >> 7) ^ (r >> 11) ^ (r >> 12) ^ (r >> 15)) & 1;
    c->rng = (uint16_t)(r << 1 | bit);
    return old;
}

/* ---- the 68000 block shuffles: kof98, kof2002 and its family ---- */

static void kof98_decrypt(Rom *r)
{
    static const uint32_t sec[] = {0x000000, 0x100000, 0x000004, 0x100004, 0x10000a, 0x00000a, 0x10000e, 0x00000e};
    static const uint32_t pos[] = {0x000, 0x004, 0x00a, 0x00e};
    uint8_t *src = r->cpu;
    if (!fits(src, r->cpu_size, 0x600000))
        return;
    uint8_t *dst = scratch(r, 0x200000);
    if (!dst)
        return;
    memcpy(dst, src, 0x200000);
    for (uint32_t i = 0x800; i < 0x100000; i += 0x200) {
        for (uint32_t j = 0; j < 0x100; j += 0x10) {
            for (uint32_t k = 0; k < 16; k += 2) {
                memcpy(&src[i + j + k], &dst[i + j + sec[k / 2] + 0x100], 2);
                memcpy(&src[i + j + k + 0x100], &dst[i + j + sec[k / 2]], 2);
            }
            if (i >= 0x080000 && i < 0x0c0000) {
                for (int k = 0; k < 4; ++k) {
                    memcpy(&src[i + j + pos[k]], &dst[i + j + pos[k]], 2);
                    memcpy(&src[i + j + pos[k] + 0x100], &dst[i + j + pos[k] + 0x100], 2);
                }
            } else if (i >= 0x0c0000) {
                for (int k = 0; k < 4; ++k) {
                    memcpy(&src[i + j + pos[k]], &dst[i + j + pos[k] + 0x100], 2);
                    memcpy(&src[i + j + pos[k] + 0x100], &dst[i + j + pos[k]], 2);
                }
            }
        }
        memcpy(&src[i], &dst[i], 2);
        memcpy(&src[i + 2], &dst[i + 0x100000], 2);
        memcpy(&src[i + 0x100], &dst[i + 0x100], 2);
        memcpy(&src[i + 0x102], &dst[i + 0x100100], 2);
    }
    memmove(&src[0x100000], &src[0x200000], 0x400000);
    r->cart->default_rom[0] = rd(src, 0x100 / 2);
    r->cart->default_rom[1] = rd(src, 0x102 / 2);
    free(dst);
}

/* Moves n blocks of block bytes: block i comes from from + sec[i]. */
static void sections(Rom *r, uint32_t from, const uint32_t *sec, int n, uint32_t block)
{
    uint32_t total = (uint32_t)n * block;
    if (!fits(r->cpu, r->cpu_size, from + total))
        return;
    uint8_t *dst = scratch(r, total);
    if (!dst)
        return;
    memcpy(dst, r->cpu + from, total);
    for (int i = 0; i < n; ++i)
        memcpy(r->cpu + from + (uint32_t)i * block, dst + sec[i], block);
    free(dst);
}

static void kof2002_decrypt(Rom *r)
{
    static const uint32_t sec[] = {0x100000,0x280000,0x300000,0x180000,0x000000,0x380000,0x200000,0x080000};
    sections(r, 0x100000, sec, 8, 0x80000);
}

static void samsho5_decrypt(Rom *r)
{
    static const uint32_t sec[] = {0x000000,0x080000,0x700000,0x680000,0x500000,0x180000,0x200000,0x480000,
                                   0x300000,0x780000,0x600000,0x280000,0x100000,0x580000,0x400000,0x380000};
    sections(r, 0, sec, 16, 0x80000);
}

static void samsh5sp_decrypt(Rom *r)
{
    static const uint32_t sec[] = {0x000000,0x080000,0x500000,0x480000,0x600000,0x580000,0x700000,0x280000,
                                   0x100000,0x680000,0x400000,0x780000,0x200000,0x380000,0x300000,0x180000};
    sections(r, 0, sec, 16, 0x80000);
}

/* ---- PVC ---- */

typedef struct {
    uint8_t xor1[0x20], xor2[0x20];
    int has_xor1, word_bits[16], first[8], second[8];
    uint32_t mask, end;  /* end: 0x800000, or 0x900000 for the kof2003 layout */
} PvcKey;

static void pvc_decrypt(Rom *r, const PvcKey *k)
{
    uint8_t *rom = r->cpu;
    if (!fits(rom, r->cpu_size, k->end))
        return;
    uint8_t *buf = scratch(r, k->end);
    if (!buf)
        return;
    if (k->end == 0x900000)
        for (uint32_t i = 0; i < 0x100000; ++i)
            rom[0x800000 + i] ^= rom[0x100002 | i];
    if (k->has_xor1)
        for (uint32_t i = 0; i < 0x100000; ++i)
            rom[i ^ 1] ^= k->xor1[i % 0x20];
    for (uint32_t i = 0x100000; i < 0x800000; ++i)
        rom[i ^ 1] ^= k->xor2[i % 0x20];
    for (uint32_t i = 0x100000; i < 0x800000; i += 4) {  /* MAME's bytes i + 1 and i + 2 */
        uint16_t v = (uint16_t)swapbits((uint32_t)(rom[i] | rom[i + 3] << 8), 16, k->word_bits);
        rom[i] = (uint8_t)v;
        rom[i + 3] = (uint8_t)(v >> 8);
    }
    if (k->end == 0x800000) {
        memcpy(buf, rom, 0x800000);
        for (uint32_t i = 0; i < 0x10; ++i)
            memcpy(&rom[i * 0x10000], &buf[((i & 0xf0) + swapbits(i & 0x0f, 8, k->first)) * 0x10000], 0x10000);
        for (uint32_t i = 0x100000; i < 0x800000; i += 0x100) {
            uint32_t o = (i & 0xf000ff) + ((i & 0x000f00) ^ k->mask) + (swapbits((i & 0x0ff000) >> 12, 8, k->second) << 12);
            memcpy(&rom[i], &buf[o], 0x100);
        }
        memcpy(buf, rom, 0x800000);
        memcpy(&rom[0x100000], &buf[0x700000], 0x100000);
        memcpy(&rom[0x200000], &buf[0x100000], 0x600000);
    } else {
        for (uint32_t i = 0; i < 0x10; ++i)
            memcpy(&buf[i * 0x10000], &rom[((i & 0xf0) + swapbits(i & 0x0f, 8, k->first)) * 0x10000], 0x10000);
        for (uint32_t i = 0x100000; i < 0x900000; i += 0x100) {
            uint32_t o = (i & 0xf000ff) + ((i & 0x000f00) ^ k->mask) + (swapbits((i & 0x0ff000) >> 12, 8, k->second) << 12);
            memcpy(&buf[i], &rom[o], 0x100);
        }
        memcpy(&rom[0x000000], &buf[0x000000], 0x100000);
        memcpy(&rom[0x100000], &buf[0x800000], 0x100000);
        memcpy(&rom[0x200000], &buf[0x100000], 0x700000);
    }
    free(buf);
}

#define XOR_A {0xc2,0x4b,0x74,0xfd,0x0b,0x34,0xeb,0xd7,0x10,0x6d,0xf9,0xce,0x5d,0xd5,0x61,0x29,0xf5,0xbe,0x0d,0x82,0x72,0x45,0x0f,0x24,0xb3,0x34,0x1b,0x99,0xea,0x09,0xf3,0x03}
#define XOR_B {0x3b,0x6a,0xf7,0xb7,0xe8,0xa9,0x20,0x99,0x9f,0x39,0x34,0x0c,0xc3,0x9a,0xa5,0xc8,0xb8,0x18,0xce,0x56,0x94,0x44,0xe3,0x7a,0xf7,0xdd,0x42,0xf0,0x18,0x60,0x92,0x9f}
static const PvcKey mslug5_key = {XOR_A,
    {0x36,0x09,0xb0,0x64,0x95,0x0f,0x90,0x42,0x6e,0x0f,0x30,0xf6,0xe5,0x08,0x30,0x64,0x08,0x04,0x00,0x2f,0x72,0x09,0xa0,0x13,0xc9,0x0b,0xa0,0x3e,0xc2,0x00,0x40,0x2b},
    1, {15,14,13,12,10,11,8,9,6,7,4,5,3,2,1,0}, {7,6,5,4,1,0,3,2}, {5,4,7,6,1,0,3,2}, 0x700, 0x800000};
static const PvcKey svc_key = {XOR_B,
    {0x69,0x0b,0x60,0xd6,0x4f,0x01,0x40,0x1a,0x9f,0x0b,0xf0,0x75,0x58,0x0e,0x60,0xb4,0x14,0x04,0x20,0xe4,0xb9,0x0d,0x10,0x89,0xeb,0x07,0x30,0x90,0x50,0x0e,0x20,0x26},
    1, {15,14,13,12,10,11,8,9,6,7,4,5,3,2,1,0}, {7,6,5,4,2,3,0,1}, {4,5,6,7,1,0,3,2}, 0xa00, 0x800000};
static const PvcKey kof2003_key = {XOR_B,
    {0x2f,0x02,0x60,0xbb,0x77,0x01,0x30,0x08,0xd8,0x01,0xa0,0xdf,0x37,0x0a,0xf0,0x65,0x28,0x03,0xd0,0x23,0xd3,0x03,0x70,0x42,0xbb,0x06,0xf0,0x28,0xba,0x0f,0xf0,0x7a},
    1, {15,14,13,12,5,4,7,6,9,8,11,10,3,2,1,0}, {7,6,5,4,0,1,2,3}, {4,5,6,7,1,0,3,2}, 0x800, 0x900000};
static const PvcKey kof2003h_key = {XOR_A,
    {0x2b,0x09,0xd0,0x7f,0x51,0x0b,0x10,0x4c,0x5b,0x07,0x70,0x9d,0x3e,0x0b,0xb0,0xb6,0x54,0x09,0xe0,0xcc,0x3d,0x0d,0x80,0x99,0x87,0x03,0x90,0x82,0xfe,0x04,0x20,0x18},
    1, {15,14,13,12,10,11,8,9,6,7,4,5,3,2,1,0}, {7,6,5,4,1,0,3,2}, {6,7,4,5,0,1,2,3}, 0x400, 0x900000};

static uint32_t pvc_bank(NeoCart *c)
{
    uint32_t bank = (uint32_t)(c->ram[0xff8] >> 8 | c->ram[0xff9] << 8);
    c->ram[0xff8] = (uint16_t)((c->ram[0xff8] & 0xfe00) | 0x00a0);
    c->ram[0xff9] &= 0x7fff;
    return bank + 0x100000;
}

static void pvc_write(NeoCart *c, uint32_t offset)
{
    if (offset == 0xff0) {
        uint16_t pen = c->ram[0xff0];
        uint8_t b = (uint8_t)(((pen & 0x000f) << 1) | ((pen & 0x1000) >> 12));
        uint8_t g = (uint8_t)(((pen & 0x00f0) >> 3) | ((pen & 0x2000) >> 13));
        uint8_t r = (uint8_t)(((pen & 0x0f00) >> 7) | ((pen & 0x4000) >> 14));
        uint8_t s = (uint8_t)((pen & 0x8000) >> 15);
        c->ram[0xff1] = (uint16_t)(g << 8 | b);
        c->ram[0xff2] = (uint16_t)(s << 8 | r);
    } else if (offset == 0xff4 || offset == 0xff5) {
        uint16_t gb = c->ram[0xff4], sr = c->ram[0xff5];
        c->ram[0xff6] = (uint16_t)(((gb & 0x001e) >> 1) | ((gb & 0x1e00) >> 5) | ((sr & 0x001e) << 7) |
                                   ((gb & 0x0001) << 12) | ((gb & 0x0100) << 5) | ((sr & 0x0001) << 14) |
                                   ((sr & 0x0100) << 7));
    }
}

/* ---- bootleg logic ---- */

static void cx_decrypt(Rom *r)
{
    if (!r->spr)
        return;
    uint8_t *buf = scratch(r, r->spr_size);
    if (!buf)
        return;
    memcpy(buf, r->spr, r->spr_size);
    for (uint32_t i = 0; i < r->spr_size / 0x40; ++i)
        memcpy(&r->spr[i * 0x40], &buf[(i ^ 1) * 0x40], 0x40);
    free(buf);
}

static void sx_decrypt(Rom *r, int value)
{
    if (!r->fix)
        return;
    if (value == 1) {
        uint8_t tmp[8];
        for (uint32_t i = 0; i + 0x10 <= r->fix_size; i += 0x10) {
            memcpy(tmp, &r->fix[i], 8);
            memcpy(&r->fix[i], &r->fix[i + 8], 8);
            memcpy(&r->fix[i + 8], tmp, 8);
        }
    } else {
        for (uint32_t i = 0; i < r->fix_size; ++i)
            r->fix[i] = (uint8_t)BITSWAP(r->fix[i], 8, 7, 6, 0, 4, 3, 2, 1, 5);
    }
}

static void kof97oro_px(Rom *r)
{
    if (!fits(r->cpu, r->cpu_size, 0x500000))
        return;
    uint8_t *tmp = scratch(r, 0x500000);
    if (!tmp)
        return;
    for (uint32_t i = 0; i < 0x500000 / 2; ++i)
        memcpy(tmp + 2 * i, r->cpu + 2 * (i ^ 0x7ffef), 2);
    memcpy(r->cpu, tmp, 0x500000);
    free(tmp);
}

static void kf10thep_px(Rom *r)
{
    static const uint32_t from[8] = {0x060000, 0x100000, 0x0e0000, 0x180000, 0x020000, 0x140000, 0x0c0000, 0x1a0000};
    uint8_t *rom = r->cpu;
    if (!fits(rom, r->cpu_size, 0x800000))
        return;
    uint8_t *buf = scratch(r, 0x100000);
    if (!buf)
        return;
    for (int i = 0; i < 8; ++i)
        memcpy(buf + i * 0x20000, rom + from[i], 0x20000);
    memcpy(buf + 0x0002e0, rom + 0x0402e0, 0x6a);
    memcpy(buf + 0x0f92bc, rom + 0x0492bc, 0xb9e);
    memcpy(rom, buf, 0x100000);
    free(buf);
    for (uint32_t i = 0xf92bc / 2; i < 0xf9e58 / 2; ++i)
        if ((rd(rom, i) == 0x4eb9 || rd(rom, i) == 0x4ef9) && rd(rom, i + 1) == 0x0000)
            wr(rom, i + 1, 0x000f);  /* the JSR and JMP in moved code */
    wr(rom, 0x00342 / 2, 0x000f);
    memmove(rom + 0x100000, rom + 0x200000, 0x600000);
}

static void kf2k5uni(Rom *r)
{
    uint8_t *src = r->cpu, dst[0x80];
    if (fits(src, r->cpu_size, 0x800000)) {
        for (uint32_t i = 0; i < 0x800000; i += 0x80) {
            for (uint32_t j = 0; j < 0x80; j += 2)
                memcpy(&dst[j], src + i + BITSWAP(j, 8, 0, 3, 4, 5, 6, 1, 2, 7), 2);
            memcpy(src + i, dst, 0x80);
        }
        memcpy(src, src + 0x600000, 0x100000);
    }
    if (fits(r->fix, r->fix_size, 0x20000))
        for (uint32_t i = 0; i < 0x20000; ++i)
            r->fix[i] = (uint8_t)BITSWAP(r->fix[i], 8, 4, 5, 6, 7, 0, 1, 2, 3);
    if (fits(r->audio, r->audio_size, 0x30000))
        for (uint32_t i = 0; i < 0x30000; ++i)
            r->audio[i] = (uint8_t)BITSWAP(r->audio[i], 8, 4, 5, 6, 7, 0, 1, 2, 3);
}

static void kof2k4se(Rom *r)
{
    static const uint32_t sec[] = {0x300000, 0x200000, 0x100000, 0x000000};
    sections(r, 0x100000, sec, 4, 0x100000);
}

static void vx_bits(Rom *r, uint32_t size)  /* lans2004 and samsho5b */
{
    if (!r->ym)
        return;
    for (uint32_t i = 0; i < size && i < r->ym_size; ++i)
        r->ym[i] = (uint8_t)BITSWAP(r->ym[i], 8, 0, 1, 5, 4, 3, 2, 6, 7);
}

/* lans2004 and kog: eight 128 KiB blocks, some code moved, the rest of the ROM after them */
static int shuffle_0x600000(Rom *r, const uint32_t (*moves)[3], int n)
{
    static const uint32_t sec[] = {0x3, 0x8, 0x7, 0xc, 0x1, 0xa, 0x6, 0xd};
    if (!fits(r->cpu, r->cpu_size, 0x600000))
        return 0;
    uint8_t *dst = scratch(r, 0x600000);
    if (!dst)
        return 0;
    for (int i = 0; i < 8; ++i)
        memcpy(dst + i * 0x20000, r->cpu + sec[i] * 0x20000, 0x20000);
    for (int i = 0; i < n; ++i)
        memcpy(dst + moves[i][0], r->cpu + moves[i][1], moves[i][2]);
    memcpy(dst + 0x100000, r->cpu + 0x200000, 0x400000);
    memcpy(r->cpu, dst, 0x600000);
    free(dst);
    return 1;
}

static void lans2004(Rom *r)
{
    static const uint32_t moves[][3] = {{0x0bbb00, 0x045b00, 0x001710}, {0x02fff0, 0x1a92be, 0x000010}};
    uint8_t *rom = r->cpu;
    if (shuffle_0x600000(r, moves, 2)) {
        for (uint32_t i = 0xbbb00 / 2; i < 0xbe000 / 2; ++i)
            if (((rd(rom, i) & 0xffbf) == 0x4eb9 || (rd(rom, i) & 0xffbf) == 0x43b9) && rd(rom, i + 1) == 0) {
                wr(rom, i + 1, 0x000b);
                wr(rom, i + 2, (uint16_t)(rd(rom, i + 2) + 0x6000));
            }
        static const uint32_t patch[][2] = {{0x2d15c, 0x000b}, {0x2d15e, 0xbb00}, {0x2d1e4, 0x6002}, {0x2ea7e, 0x6002},
                                            {0xbbcd0, 0x6002}, {0xbbdf2, 0x6002}, {0xbbe42, 0x6002}};
        for (int i = 0; i < 7; ++i)
            wr(rom, patch[i][0] / 2, (uint16_t)patch[i][1]);
    }
    vx_bits(r, 0xa00000);
    sx_decrypt(r, 1);
    cx_decrypt(r);
}

static void samsho5b(Rom *r)
{
    uint8_t *rom = r->cpu;
    uint32_t size = r->cpu_size;
    if (fits(rom, size, 0x800000)) {
        uint8_t *buf = scratch(r, size);
        if (buf) {
            memcpy(buf, rom, size);
            for (uint32_t i = 0; i < size / 2; ++i) {
                uint32_t o = (BITSWAP(i & 0xff, 8, 7, 6, 5, 4, 3, 0, 1, 2) + (i & 0xfffff00)) ^ 0x060005;
                memcpy(&rom[i * 2], &buf[o * 2], 2);
            }
            memcpy(buf, rom, size);
            memcpy(rom, buf + 0x700000, 0x100000);
            memcpy(rom + 0x100000, buf, 0x700000);
            free(buf);
        }
    }
    vx_bits(r, r->ym_size);
    sx_decrypt(r, 1);
    cx_decrypt(r);
}

static void mslug5b(Rom *r)
{
    if (r->ym)
        for (uint32_t i = 1; i < r->ym_size; i += 2)
            r->ym[i] = (uint8_t)BITSWAP(r->ym[i], 8, 3, 2, 4, 1, 5, 0, 6, 7);
    sx_decrypt(r, 2);
    if (fits(r->spr, r->spr_size, 128 * 0x80000)) {
        uint8_t *buf = scratch(r, r->spr_size);
        if (buf) {
            memcpy(buf, r->spr, r->spr_size);
            for (uint32_t i = 1; i < 128; i += 4) {
                memcpy(&r->spr[i * 0x80000], &buf[(i + 1) * 0x80000], 0x80000);
                memcpy(&r->spr[(i + 1) * 0x80000], &buf[i * 0x80000], 0x80000);
            }
            free(buf);
        }
    }
}

static void kog(Rom *r)
{
    static const uint32_t moves[][3] = {{0x0007a6, 0x0407a6, 6}, {0x0007c6, 0x0407c6, 6}, {0x0007e6, 0x0407e6, 6},
                                        {0x090000, 0x040000, 0x4000}};
    static const uint32_t patch[][2] = {
        {0x007a8, 0x0009}, {0x007c8, 0x0009}, {0x007e8, 0x0009}, {0x93408, 0xf168}, {0x9340c, 0xfb7a},
        {0x924ac, 0x0009}, {0x9251c, 0x0009}, {0x93966, 0xffda}, {0x93974, 0xffcc}, {0x93982, 0xffbe},
        {0x93990, 0xffb0}, {0x9399e, 0xffa2}, {0x939ac, 0xff94}, {0x939ba, 0xff86}, {0x939c8, 0xff78},
        {0x939d4, 0xfa5c}, {0x939e0, 0xfa50}, {0x939ec, 0xfa44}, {0x939f8, 0xfa38}, {0x93a04, 0xfa2c},
        {0x93a10, 0xfa20}, {0x93a1c, 0xfa14}, {0x93a28, 0xfa08}, {0x93a34, 0xf9fc}, {0x93a40, 0xf9f0},
        {0x93a4c, 0xfd14}, {0x93a58, 0xfd08}, {0x93a66, 0xf9ca}, {0x93a72, 0xf9be}};
    uint8_t *rom = r->cpu;
    if (shuffle_0x600000(r, moves, 4)) {
        for (uint32_t i = 0x90000 / 2; i < 0x94000 / 2; ++i) {
            if (((rd(rom, i) & 0xffbf) == 0x4eb9 || rd(rom, i) == 0x43f9) && !rd(rom, i + 1))
                wr(rom, i + 1, 0x0009);
            if (rd(rom, i) == 0x4eb8)
                wr(rom, i, 0x6100);
        }
        for (size_t i = 0; i < sizeof patch / sizeof *patch; ++i)
            wr(rom, patch[i][0] / 2, (uint16_t)patch[i][1]);
    }
    sx_decrypt(r, 1);
    cx_decrypt(r);
}

static void svcboot_px(Rom *r)
{
    static const uint8_t sec[] = {0x06, 0x07, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00};
    uint32_t size = r->cpu_size;
    if (!fits(r->cpu, size, 0x800000))
        return;
    uint8_t *dst = scratch(r, size);
    if (!dst)
        return;
    for (uint32_t i = 0; i < size / 0x100000 && i < 8; ++i)
        memcpy(&dst[i * 0x100000], &r->cpu[sec[i] * 0x100000], 0x100000);
    for (uint32_t i = 0; i < size / 2; ++i) {
        uint32_t o = BITSWAP(i & 0xff, 8, 7, 6, 1, 0, 3, 2, 5, 4) + (i & 0xffff00);
        memcpy(&r->cpu[i * 2], &dst[o * 2], 2);
    }
    free(dst);
}

static void svcboot_cx(Rom *r)
{
    static const uint8_t idx_tbl[16] = {0, 1, 0, 1, 2, 3, 2, 3, 3, 4, 3, 4, 4, 5, 4, 5};
    static const uint8_t tbl[6][4] = {{3, 0, 1, 2}, {2, 3, 0, 1}, {1, 2, 3, 0}, {0, 1, 2, 3}, {3, 2, 1, 0}, {3, 0, 2, 1}};
    uint32_t size = r->spr_size;
    if (!r->spr)
        return;
    uint8_t *dst = scratch(r, size);
    if (!dst)
        return;
    memcpy(dst, r->spr, size);
    for (uint32_t i = 0; i < size / 0x80; ++i) {
        const uint8_t *b = tbl[idx_tbl[(i & 0xf00) >> 8]];
        uint32_t o = BITSWAP(i & 0xff, 8, 7, 6, 5, 4, b[3], b[2], b[1], b[0]) + (i & 0xfffff00);
        memcpy(&r->spr[i * 0x80], &dst[o * 0x80], 0x80);
    }
    free(dst);
}

static void svcplus_px(Rom *r)
{
    static const uint32_t sec[] = {0x000000, 0x300000, 0x200000, 0x500000, 0x400000, 0x100000};
    uint32_t size = r->cpu_size;
    if (!fits(r->cpu, size, 0x600000))
        return;
    uint8_t *dst = scratch(r, size);
    if (!dst)
        return;
    memcpy(dst, r->cpu, size);
    for (uint32_t i = 0; i < size / 2; ++i) {
        uint32_t o = BITSWAP(i & 0xfffff, 24, 0x17, 0x16, 0x15, 0x14, 0x13, 0x00, 0x01, 0x02,
                             0x0f, 0x0e, 0x0d, 0x0c, 0x0b, 0x0a, 0x09, 0x08,
                             0x07, 0x06, 0x05, 0x04, 0x03, 0x10, 0x11, 0x12);
        o = (o ^ 0x0f0007) + (i & 0xff00000);
        memcpy(&r->cpu[i * 2], &dst[o * 2], 2);
    }
    free(dst);
    sections(r, 0, sec, 6, 0x100000);
}

static void svcplusa_px(Rom *r)
{
    static const uint32_t sec[] = {0x100000, 0x200000, 0x300000, 0x400000, 0x500000, 0x000000};
    sections(r, 0, sec, 6, 0x100000);
}

static void svcsplus_px(Rom *r)
{
    static const uint8_t sec[] = {0x06, 0x07, 0x01, 0x02, 0x03, 0x04, 0x05, 0x00};
    uint32_t size = r->cpu_size;
    if (!fits(r->cpu, size, 0x800000))
        return;
    uint8_t *dst = scratch(r, size);
    if (!dst)
        return;
    memcpy(dst, r->cpu, size);
    for (uint32_t i = 0; i < size / 2; ++i) {
        uint32_t o = BITSWAP(i & 0x7fff, 16, 0x0f, 0x00, 0x08, 0x09, 0x0b, 0x0a, 0x0c, 0x0d,
                             0x04, 0x03, 0x01, 0x07, 0x06, 0x02, 0x05, 0x0e);
        o += (i & 0x078000) + ((uint32_t)sec[(i & 0xf80000) >> 19 & 7] << 19);
        memcpy(&r->cpu[i * 2], &dst[o * 2], 2);
    }
    free(dst);
}

static void kof2002b_gfx(uint8_t *src, uint32_t size)
{
    static const uint8_t t[8][6] = {{0, 8, 7, 6, 2, 1}, {1, 0, 8, 7, 6, 2}, {2, 1, 0, 8, 7, 6}, {6, 2, 1, 0, 8, 7},
                                    {7, 6, 2, 1, 0, 8}, {0, 1, 2, 6, 7, 8}, {2, 1, 0, 6, 7, 8}, {8, 0, 7, 6, 2, 1}};
    static uint8_t dst[0x10000];
    if (!src)
        return;
    for (uint32_t i = 0; i + 0x10000 <= size; i += 0x10000) {
        memcpy(dst, src + i, 0x10000);
        for (uint32_t j = 0; j < 0x200; ++j) {
            const uint8_t *n = t[(j & 0x38) >> 3];
            uint32_t o = BITSWAP(j, 16, 15, 14, 13, 12, 11, 10, 9, n[0], n[1], n[2], 5, 4, 3, n[3], n[4], n[5]);
            memcpy(src + i + o * 128, &dst[j * 128], 128);
        }
    }
}

static void kf2k2mp_px(Rom *r)
{
    uint8_t *src = r->cpu, dst[0x80];
    if (!fits(src, r->cpu_size, 0x800000))
        return;
    memmove(src, src + 0x300000, 0x500000);
    for (uint32_t i = 0; i < 0x800000; i += 0x80) {
        for (uint32_t j = 0; j < 0x40; ++j)
            memcpy(dst + j * 2, src + i + BITSWAP(j, 8, 6, 7, 2, 3, 4, 5, 0, 1) * 2, 2);
        memcpy(src + i, dst, 0x80);
    }
}

static void kf2k2mp2_px(Rom *r)
{
    uint8_t *src = r->cpu;
    if (!fits(src, r->cpu_size, 0x600000))
        return;
    uint8_t *dst = scratch(r, 0x600000);
    if (!dst)
        return;
    memcpy(dst, src + 0x1c0000, 0x040000);
    memcpy(dst + 0x040000, src + 0x140000, 0x080000);
    memcpy(dst + 0x0c0000, src + 0x100000, 0x040000);
    memcpy(dst + 0x100000, src + 0x200000, 0x400000);
    memcpy(src, dst, 0x600000);
    free(dst);
}

static void kof10th_px(Rom *r)
{
    uint8_t *src = r->cpu;
    if (!fits(src, r->cpu_size, 0x900000))
        return;
    uint8_t *dst = scratch(r, 0x900000);
    if (!dst)
        return;
    memcpy(dst, src + 0x700000, 0x100000);
    memcpy(dst + 0x100000, src, 0x800000);
    for (uint32_t i = 0; i < 0x900000; ++i)
        src[BITSWAP(i, 24, 23,22,21,20,19,18,17,16,15,14,13,12,11,2,9,8,7,1,5,4,3,10,6,0)] = dst[i];
    free(dst);
    wr(src, 0x0124 / 2, 0x000d);  /* XOR for RAM moves, soft DIPs and the USA region */
    wr(src, 0x0126 / 2, 0xf7a8);
    wr(src, 0x8bf4 / 2, 0x4ef9);  /* runs the code that changes the S data */
    wr(src, 0x8bf6 / 2, 0x000d);
    wr(src, 0x8bf8 / 2, 0xf980);
}

/* cthd2003 and its clones */
static void cthd_fix_do(uint8_t *spr, uint32_t start, uint32_t end, int b3, int b2, int b1, int b0)
{
    static uint8_t tiles[16 * 128];
    uint8_t *real = spr + start * 128;
    for (uint32_t i = 0; i < (end - start) / 16; ++i) {
        for (unsigned j = 0; j < 16; ++j) {
            unsigned o = (j & 1) << b0 | (j >> 1 & 1) << b1 | (j >> 2 & 1) << b2 | (j >> 3 & 1) << b3;
            memcpy(&tiles[j * 128], real + o * 128, 128);
        }
        memcpy(real, tiles, sizeof tiles);
        real += sizeof tiles;
    }
}

static void cthd_sprites(Rom *r)
{
    if (!fits(r->spr, r->spr_size, 1024 * 512 * 128))
        return;
    for (uint32_t i = 0; i <= 1016; i += 8) {  /* MAME's six runs 0-192, ..., 1000-1016 join up */
        uint32_t s = i * 512, e = s + 512;
        cthd_fix_do(r->spr, s + 512 * 0, e + 512 * 0, 0, 3, 2, 1);
        cthd_fix_do(r->spr, s + 512 * 1, e + 512 * 1, 1, 0, 3, 2);
        cthd_fix_do(r->spr, s + 512 * 2, e + 512 * 2, 2, 1, 0, 3);
        cthd_fix_do(r->spr, s + 512 * 5, e + 512 * 5, 0, 1, 2, 3);
        cthd_fix_do(r->spr, s + 512 * 6, e + 512 * 6, 0, 1, 2, 3);
        cthd_fix_do(r->spr, s + 512 * 7, e + 512 * 7, 0, 2, 3, 1);
    }
}

static void quarters(uint8_t *p)  /* swaps the second and third 32 KiB of 128 KiB */
{
    static uint8_t tmp[8 * 128 * 128];
    memcpy(tmp, p, 8 * 32 * 128);
    memcpy(tmp + 8 * 32 * 128, p + 8 * 64 * 128, 8 * 32 * 128);
    memcpy(tmp + 8 * 64 * 128, p + 8 * 32 * 128, 8 * 32 * 128);
    memcpy(tmp + 8 * 96 * 128, p + 8 * 96 * 128, 8 * 32 * 128);
    memcpy(p, tmp, sizeof tmp);
}

static void cthd_audio(Rom *r)
{
    if (!fits(r->audio, r->audio_size, 0x30000))
        return;
    quarters(r->audio + 0x10000);
    memcpy(r->audio, r->audio + 0x10000, 0x10000);
}

static void cthd_patch(Rom *r)
{
    uint8_t *m = r->cpu;
    if (!fits(m, r->cpu_size, 0x200000))
        return;
    wr(m, 0xf415a / 2, 0x4ef9);
    wr(m, 0xf415c / 2, 0x000f);
    wr(m, 0xf415e / 2, 0x4cf2);
    for (uint32_t i = 0x1ae290 / 2; i < 0x1ae8d0 / 2; ++i)
        wr(m, i, 0);
    for (uint32_t i = 0x1f8ef0 / 2; i < 0x1fa1f0 / 2; i += 2) {
        wr(m, i, (uint16_t)(rd(m, i) - 0x7000));
        wr(m, i + 1, (uint16_t)(rd(m, i + 1) - 0x0010));
    }
    for (uint32_t i = 0xac500 / 2; i < 0xac520 / 2; ++i)
        wr(m, i, 0xffff);
    wr(m, 0x991d0 / 2, 0xdd03);
    wr(m, 0x99306 / 2, 0xdd03);
    wr(m, 0x99354 / 2, 0xdd03);
    wr(m, 0x9943e / 2, 0xdd03);
}

static void ct2k3sp_sx(Rom *r)
{
    uint32_t size = r->fix_size;
    if (!fits(r->fix, size, 0x38000))
        return;
    uint8_t *buf = scratch(r, size);
    if (!buf)
        return;
    memcpy(buf, r->fix, size);
    for (uint32_t i = 0; i < size; ++i) {
        uint32_t o = BITSWAP(i & 0x1ffff, 24, 23, 22, 21, 20, 19, 18, 17, 3, 0, 1, 4, 2, 13, 14, 16, 15,
                             5, 6, 11, 10, 9, 8, 7, 12) + ((i >> 17) << 17);
        r->fix[i] = buf[o];
    }
    memcpy(buf, r->fix, size);
    memcpy(r->fix + 0x08000, buf + 0x10000, 0x8000);
    memcpy(r->fix + 0x10000, buf + 0x08000, 0x8000);
    memcpy(r->fix + 0x28000, buf + 0x30000, 0x8000);
    memcpy(r->fix + 0x30000, buf + 0x28000, 0x8000);
    free(buf);
}

static uint32_t matrimbl_z80(uint32_t i)
{
    return i ^ (BITSWAP(i & 3, 8, 4, 3, 1, 2, 0, 7, 6, 5) << 8);
}

static void matrimbl_audio(Rom *r)
{
    if (!fits(r->audio, r->audio_size, 0x30000))
        return;
    uint8_t *rom = r->audio + 0x10000, *buf = scratch(r, 0x20000);
    if (!buf)
        return;
    memcpy(buf, rom, 0x20000);
    for (uint32_t i = 0; i < 0x20000; ++i) {
        int high = i & 0x10000 ? 1 : 0, mid = i & 0x800 ? 1 : 0;
        uint32_t j = high == mid ? matrimbl_z80(i) : matrimbl_z80(i ^ 1);
        if (mid)
            j ^= 0x10000;
        rom[j] = buf[i];
    }
    memcpy(rom - 0x10000, rom, 0x10000);
    free(buf);
}

/* kof2003 bootlegs */
static void kf2k3pl_px(Rom *r)
{
    uint8_t *rom = r->cpu;
    if (!fits(rom, r->cpu_size, 0x700000))
        return;
    uint8_t *tmp = scratch(r, 0x100000);
    if (!tmp)
        return;
    for (uint32_t i = 0; i < 0x700000 / 2; i += 0x100000 / 2) {
        memcpy(tmp, rom + 2 * i, 0x100000);
        for (uint32_t j = 0; j < 0x100000 / 2; ++j)
            memcpy(rom + 2 * (i + j), tmp + 2 * BITSWAP(j, 24, 23, 22, 21, 20, 19, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                                         10, 11, 12, 13, 14, 15, 16, 17, 18), 2);
    }
    free(tmp);
    wr(rom, 0xf38ac / 2, 0x4e75);  /* patched by the board's ALTERA */
    r->cart->overlay = rd(rom, 0x58196 / 2);
}

static void kf2k3upl_px(Rom *r)
{
    uint8_t *src = r->cpu;
    if (!fits(src, r->cpu_size, 0x800000))
        return;
    memmove(src + 0x100000, src, 0x600000);
    memmove(src, src + 0x700000, 0x100000);
    uint8_t *rom = src + 0xfe000, *buf = src + 0xd0610;
    for (uint32_t i = 0; i < 0x2000 / 2; ++i)
        memcpy(&rom[i * 2], &buf[((i & 0xff00) + BITSWAP(i & 0xff, 8, 7, 6, 0, 4, 3, 2, 1, 5)) * 2], 2);
    r->cart->overlay = rd(src, 0x58196 / 2);
}

static void sbp_patch(Rom *r)
{
    if (!fits(r->cpu, r->cpu_size, 0x40000))
        return;
    wr(r->cpu, 0x2a6f8 / 2, 0x4e71);
    wr(r->cpu, 0x2a6fa / 2, 0x4e71);
    wr(r->cpu, 0x2a6fc / 2, 0x4e71);
    wr(r->cpu, 0x3ff2d / 2, 0x7001);
}

/* ---- the boards ---- */

enum { KOF99_KEY = 0x00, GAROU_KEY = 0x06, MSLUG3_KEY = 0xad, ZUPAPA_KEY = 0xbd, GANRYU_KEY = 0x07,
       S1945P_KEY = 0x05, PREISLE2_KEY = 0x9f, BANGBEAD_KEY = 0xf8, NITD_KEY = 0xff, SENGOKU3_KEY = 0xfe,
       KOF2000_KEY = 0x00, KOF2001_KEY = 0x1e, MSLUG4_KEY = 0x31, ROTD_KEY = 0x3f, PNYAA_KEY = 0x2e,
       KOF2002_KEY = 0xec, MATRIM_KEY = 0x6a, SAMSHO5_KEY = 0x0f, SAMSHO5SP_KEY = 0x0d, MSLUG5_KEY = 0x19,
       SVC_KEY = 0x57, KOF2003_KEY = 0x9d, JOCKEYGP_KEY = 0xac };

typedef struct {
    const char *board;
    uint8_t type, fix_bank;
    int cmc;               /* CMC graphics key, -1 none */
    uint8_t cmc50, sfix;   /* CMC50 (else CMC42); fix layer from the sprites */
    void (*decrypt)(Rom *r);
} Board;

static void d_kof98(Rom *r) { kof98_decrypt(r); }
static void d_sma(Rom *r) { sma_decrypt(r, r->cart->type); }
static void d_m1(Rom *r) { cmc50_m1(r); }
static void d_mslug4(Rom *r) { cmc50_m1(r); pcm2_decrypt(r, 8); }
static void d_rotd(Rom *r) { cmc50_m1(r); pcm2_decrypt(r, 16); }
static void d_pnyaa(Rom *r) { cmc50_m1(r); pcm2_decrypt(r, 4); }
static void d_kof2002(Rom *r) { kof2002_decrypt(r); cmc50_m1(r); pcm2_swap(r, 0); }
static void d_matrim(Rom *r) { kof2002_decrypt(r); cmc50_m1(r); pcm2_swap(r, 1); }
static void d_samsho5(Rom *r) { samsho5_decrypt(r); cmc50_m1(r); pcm2_swap(r, 4); }
static void d_samsh5sp(Rom *r) { samsh5sp_decrypt(r); cmc50_m1(r); pcm2_swap(r, 6); }
static void d_mslug5(Rom *r) { pvc_decrypt(r, &mslug5_key); pcm2_swap(r, 2); cmc50_m1(r); }
static void d_svc(Rom *r) { pvc_decrypt(r, &svc_key); pcm2_swap(r, 3); cmc50_m1(r); }
static void d_kof2003(Rom *r) { pvc_decrypt(r, &kof2003_key); pcm2_swap(r, 5); cmc50_m1(r); }
static void d_kof2003h(Rom *r) { pvc_decrypt(r, &kof2003h_key); pcm2_swap(r, 5); cmc50_m1(r); }
static void d_cthd2k3(Rom *r)
{
    if (fits(r->fix, r->fix_size, 0x20000))
        quarters(r->fix);
    cthd_audio(r);
    cthd_sprites(r);
    cthd_patch(r);
}
static void d_ct2k3sp(Rom *r) { cthd_audio(r); ct2k3sp_sx(r); cthd_sprites(r); cthd_patch(r); }
static void d_ct2k3sa(Rom *r) { cthd_audio(r); cthd_sprites(r); cthd_patch(r); }
static void d_matrimbl(Rom *r) { kof2002_decrypt(r); sfix(r); matrimbl_audio(r); cthd_sprites(r); }
static void d_svcboot(Rom *r) { svcboot_px(r); svcboot_cx(r); }
static void d_svcplus(Rom *r)
{
    svcplus_px(r);
    svcboot_cx(r);
    sx_decrypt(r, 1);
    if (fits(r->cpu, r->cpu_size, 0x100000))
        wr(r->cpu, 0x0f8016 / 2, 0x33c1);
}
static void d_svcplusa(Rom *r)
{
    svcplusa_px(r);
    svcboot_cx(r);
    if (fits(r->cpu, r->cpu_size, 0x100000))
        wr(r->cpu, 0x0f8016 / 2, 0x33c1);
}
static void d_svcsplus(Rom *r)
{
    svcsplus_px(r);
    sx_decrypt(r, 2);
    svcboot_cx(r);
    if (fits(r->cpu, r->cpu_size, 0x100000)) {
        static const uint32_t patch[][2] = {{0x9e90, 0x000f}, {0x9e92, 0xc9c0}, {0xa10c, 0x4eb9}, {0xa10e, 0x000e}, {0xa110, 0x9750}};
        for (int i = 0; i < 5; ++i)
            wr(r->cpu, patch[i][0] / 2, (uint16_t)patch[i][1]);
    }
}
static void d_kof2002b(Rom *r)
{
    kof2002_decrypt(r);
    pcm2_swap(r, 0);
    cmc50_m1(r);
    kof2002b_gfx(r->spr, r->spr_size < 0x4000000 ? r->spr_size : 0x4000000);
    kof2002b_gfx(r->fix, r->fix_size < 0x20000 ? r->fix_size : 0x20000);
}
static void d_kf2k2mp(Rom *r) { kf2k2mp_px(r); pcm2_swap(r, 0); cmc50_m1(r); sx_decrypt(r, 2); }
static void d_kf2k2mp2(Rom *r) { kf2k2mp2_px(r); pcm2_swap(r, 0); cmc50_m1(r); sx_decrypt(r, 1); }
static void d_kf2k3bl(Rom *r) { pcm2_swap(r, 5); sx_decrypt(r, 1); }
static void d_kf2k3pl(Rom *r) { pcm2_swap(r, 5); kf2k3pl_px(r); sx_decrypt(r, 1); }
static void d_kf2k3upl(Rom *r) { pcm2_swap(r, 5); kf2k3upl_px(r); sx_decrypt(r, 2); }
static void d_garoubl(Rom *r) { sx_decrypt(r, 2); cx_decrypt(r); }
static void d_kof97oro(Rom *r) { kof97oro_px(r); sx_decrypt(r, 1); cx_decrypt(r); }
static void d_kf10thep(Rom *r) { kf10thep_px(r); sx_decrypt(r, 1); }
static void d_kf2k4se(Rom *r) { kof2k4se(r); }
static void d_mslug3b6(Rom *r) { sx_decrypt(r, 2); }
static void d_ms5plus(Rom *r) { cmc50_m1(r); pcm2_swap(r, 2); }
static void d_ms5plus_sx(Rom *r) { sx_decrypt(r, 1); }
static void d_kof10th(Rom *r)
{
    kof10th_px(r);
    if (fits(r->cpu, r->cpu_size, 0x100000))
        for (uint32_t i = 0; i < 0x10000; ++i)
            r->cart->ram2[i] = rd(r->cpu + 0xe0000, i);
}

/* MAME's order per board: the 68000 ROM, then the M ROM, the C ROMs (the CMC
 * key), the fix layer and the V ROMs; the ones that differ list their order
 * in full. post runs after the CMC pass. */
typedef struct {
    Board b;
    void (*post)(Rom *r);
} BoardEntry;

static const BoardEntry boards[] = {
    {{"fatfur2", CART_FATFURY2, 0, -1, 0, 0, NULL}, NULL},
    {{"kof98", CART_KOF98, 0, -1, 0, 0, d_kof98}, NULL},
    {{"mslugx", CART_MSLUGX, 0, -1, 0, 0, NULL}, NULL},
    {{"vliner", CART_RAM, 0, -1, 0, 0, NULL}, NULL},
    {{"zupapa", CART_STD, 1, ZUPAPA_KEY, 0, 1, NULL}, NULL},
    {{"mslug3h", CART_STD, 1, MSLUG3_KEY, 0, 1, NULL}, NULL},
    {{"ganryu", CART_STD, 1, GANRYU_KEY, 0, 1, NULL}, NULL},
    {{"s1945p", CART_STD, 1, S1945P_KEY, 0, 1, NULL}, NULL},
    {{"preisle2", CART_STD, 1, PREISLE2_KEY, 0, 1, NULL}, NULL},
    {{"bangbead", CART_STD, 1, BANGBEAD_KEY, 0, 1, NULL}, NULL},
    {{"nitd", CART_STD, 1, NITD_KEY, 0, 1, NULL}, NULL},
    {{"sengoku3", CART_STD, 1, SENGOKU3_KEY, 0, 1, NULL}, NULL},
    {{"kof99k", CART_STD, 1, KOF99_KEY, 0, 1, NULL}, NULL},
    {{"kof2001", CART_STD, 1, KOF2001_KEY, 1, 1, d_m1}, NULL},
    {{"kof2000n", CART_STD, 2, KOF2000_KEY, 1, 1, d_m1}, NULL},
    {{"jockeygp", CART_RAM, 1, JOCKEYGP_KEY, 1, 1, d_m1}, NULL},
    {{"kof99", CART_SMA_KOF99, 1, KOF99_KEY, 0, 1, d_sma}, NULL},
    {{"garou", CART_SMA_GAROU, 1, GAROU_KEY, 0, 1, d_sma}, NULL},
    {{"garouh", CART_SMA_GAROUH, 1, GAROU_KEY, 0, 1, d_sma}, NULL},
    {{"mslug3", CART_SMA_MSLUG3, 1, MSLUG3_KEY, 0, 1, d_sma}, NULL},
    {{"mslug3a", CART_SMA_MSLUG3A, 1, MSLUG3_KEY, 0, 1, d_sma}, NULL},
    {{"kof2000", CART_SMA_KOF2K, 2, KOF2000_KEY, 1, 1, d_sma}, d_m1},
    {{"mslug4", CART_STD, 1, MSLUG4_KEY, 1, 1, d_mslug4}, NULL},
    {{"ms4plus", CART_STD, 0, MSLUG4_KEY, 1, 0, d_mslug4}, NULL},
    {{"rotd", CART_STD, 1, ROTD_KEY, 1, 1, d_rotd}, NULL},
    {{"pnyaa", CART_STD, 1, PNYAA_KEY, 1, 1, d_pnyaa}, NULL},
    {{"kof2002", CART_STD, 0, KOF2002_KEY, 1, 1, d_kof2002}, NULL},
    {{"kf2k2pls", CART_STD, 0, KOF2002_KEY, 1, 0, d_kof2002}, NULL},
    {{"matrim", CART_STD, 2, MATRIM_KEY, 1, 1, d_matrim}, NULL},
    {{"samsho5", CART_STD, 1, SAMSHO5_KEY, 1, 1, d_samsho5}, NULL},
    {{"samsh5sp", CART_STD, 1, SAMSHO5SP_KEY, 1, 1, d_samsh5sp}, NULL},
    {{"mslug5", CART_PVC, 1, MSLUG5_KEY, 1, 1, d_mslug5}, NULL},
    {{"svc", CART_PVC, 2, SVC_KEY, 1, 1, d_svc}, NULL},
    {{"kof2003", CART_PVC, 2, KOF2003_KEY, 1, 1, d_kof2003}, NULL},
    {{"kof2003h", CART_PVC, 2, KOF2003_KEY, 1, 1, d_kof2003h}, NULL},
    {{"cthd2k3", CART_CTHD, 0, -1, 0, 0, d_cthd2k3}, NULL},
    {{"ct2k3sp", CART_CTHD, 0, -1, 0, 0, d_ct2k3sp}, NULL},
    {{"ct2k3sa", CART_STD, 0, -1, 0, 0, d_ct2k3sa}, NULL},
    {{"matrimbl", CART_STD, 2, -1, 0, 0, d_matrimbl}, NULL},
    {{"svcboot", CART_PVC, 0, -1, 0, 0, d_svcboot}, NULL},
    {{"svcplus", CART_STD, 0, -1, 0, 0, d_svcplus}, NULL},
    {{"svcplusa", CART_STD, 0, -1, 0, 0, d_svcplusa}, NULL},
    {{"svcsplus", CART_PVC, 0, -1, 0, 0, d_svcsplus}, NULL},
    {{"kof2002b", CART_STD, 0, -1, 0, 0, d_kof2002b}, NULL},
    {{"kf2k2mp", CART_STD, 0, KOF2002_KEY, 1, 0, d_kf2k2mp}, NULL},
    {{"kf2k2mp2", CART_STD, 0, KOF2002_KEY, 1, 0, d_kf2k2mp2}, NULL},
    {{"kf2k3bl", CART_KF2K3BL, 0, KOF2003_KEY, 1, 0, d_kf2k3bl}, NULL},
    {{"kf2k3pl", CART_KF2K3PL, 0, KOF2003_KEY, 1, 0, d_kf2k3pl}, NULL},
    {{"kf2k3upl", CART_KF2K3UPL, 0, KOF2003_KEY, 1, 0, d_kf2k3upl}, NULL},
    {{"garoubl", CART_STD, 0, -1, 0, 0, d_garoubl}, NULL},
    {{"kof97oro", CART_STD, 0, -1, 0, 0, d_kof97oro}, NULL},
    {{"kf10thep", CART_STD, 0, -1, 0, 0, d_kf10thep}, NULL},
    {{"kf2k5uni", CART_STD, 0, -1, 0, 0, kf2k5uni}, NULL},
    {{"kof2k4se", CART_STD, 0, -1, 0, 0, d_kf2k4se}, NULL},
    {{"lans2004", CART_STD, 0, -1, 0, 0, lans2004}, NULL},
    {{"samsho5b", CART_STD, 0, -1, 0, 0, samsho5b}, NULL},
    {{"mslug3b6", CART_STD, 0, MSLUG3_KEY, 0, 0, d_mslug3b6}, NULL},
    {{"ms5plus", CART_MS5PLUS, 1, MSLUG5_KEY, 1, 0, d_ms5plus}, d_ms5plus_sx},
    {{"mslug5b", CART_STD, 0, -1, 0, 0, mslug5b}, NULL},
    {{"kog", CART_KOG, 0, -1, 0, 0, kog}, NULL},
    {{"kof10th", CART_KOF10TH, 0, -1, 0, 0, d_kof10th}, NULL},
    {{"sbp", CART_SBP, 0, -1, 0, 0, sbp_patch}, NULL},
};

static uint8_t *region_rw(RomSet *rom, const char *tag, uint32_t *size)
{
    char cart[40] = "cslot1:";
    size_t n;
    strncat(cart, tag, sizeof(cart) - 8);
    uint8_t *p = (uint8_t *)rom_region(rom, cart, &n);  /* the set's own buffers */
    if (!p)
        p = (uint8_t *)rom_region(rom, tag, &n);
    *size = p ? (uint32_t)n : 0;
    return p;
}

int neogeo_cart_init(NeoCart *cart, RomSet *set)
{
    memset(cart, 0, sizeof(*cart));
    const BoardEntry *e = NULL;
    for (size_t i = 0; i < sizeof boards / sizeof *boards; ++i)
        if (set->game->machine && !strcmp(boards[i].b.board, set->game->machine))
            e = &boards[i];
    Rom r = {0};
    r.cart = cart;
    r.cpu = region_rw(set, "maincpu", &r.cpu_size);
    r.spr = region_rw(set, "sprites", &r.spr_size);
    r.fix = region_rw(set, "fixed", &r.fix_size);
    r.ym = region_rw(set, "ymsnd:adpcma", &r.ym_size);
    r.ymd = region_rw(set, "ymsnd:adpcmb", &r.ymd_size);
    r.audio = region_rw(set, "audiocpu", &r.audio_size);
    r.crypt = region_rw(set, "audiocrypt", &r.crypt_size);
    cart->fix = r.fix;
    if (!e)
        return 0;
    cart->type = e->b.type;
    cart->fix_bank = e->b.fix_bank;
    /* MAME's order: the 68000 ROM and M ROM first, then the C ROMs and the fix layer */
    if (e->b.decrypt)
        e->b.decrypt(&r);
    if (e->b.cmc >= 0)
        cmc_gfx(&r, e->b.cmc50 ? &cmc50 : &cmc42, e->b.cmc);
    if (e->b.sfix)
        sfix(&r);
    if (e->post)
        e->post(&r);
    return r.failed ? -1 : 0;
}

void neogeo_cart_reset(NeoCart *c)
{
    c->rng = 0x2345;
    if (c->type == CART_KF2K3BL || c->type == CART_KF2K3PL || c->type == CART_KF2K3UPL) {
        memset(c->ram, 0, sizeof c->ram);
        c->overlay = 0;
        c->bank = 0;
    }
    if (c->type == CART_KOF10TH) {
        c->special_bank = 0;
        memset(c->ram, 0, sizeof c->ram);
        memset(c->ram2, 0, sizeof c->ram2);
    }
    c->alpha_sr = 0;
}

/* ---- the 68000 bus ---- */

static uint16_t mask_of(unsigned strobe) { return (uint16_t)((strobe & 2 ? 0xff00 : 0) | (strobe & 1 ? 0x00ff : 0)); }
static void combine(uint16_t *p, uint16_t v, unsigned strobe)
{
    uint16_t m = mask_of(strobe);
    *p = (uint16_t)((*p & ~m) | (v & m));
}

static uint16_t program_word(const NeoMachine *s, uint32_t a)
{
    return s->program && a + 1 < s->program_size ? rd(s->program, a / 2) : 0xffff;
}

static uint8_t program_byte(const NeoMachine *s, uint32_t a)
{
    return s->program && a < s->program_size ? s->program[a] : 0xff;
}

static void alpha_output(const NeoCart *c, uint8_t *gad, uint8_t *gbd)
{
    uint32_t sr = c->alpha_sr;
    if (c->alpha_h) {
        *gbd = (uint8_t)((sr >> 30 & 1) << 3 | (sr >> 22 & 1) << 2 | (sr >> 14 & 1) << 1 | (sr >> 6 & 1));
        *gad = (uint8_t)((sr >> 31 & 1) << 3 | (sr >> 23 & 1) << 2 | (sr >> 15 & 1) << 1 | (sr >> 7 & 1));
    } else {
        *gbd = (uint8_t)((sr >> 25 & 1) << 3 | (sr >> 17 & 1) << 2 | (sr >> 9 & 1) << 1 | (sr >> 1 & 1));
        *gad = (uint8_t)((sr >> 24 & 1) << 3 | (sr >> 16 & 1) << 2 | (sr >> 8 & 1) << 1 | (sr & 1));
    }
    if (c->alpha_even) {
        uint8_t t = *gad;
        *gad = *gbd;
        *gbd = t;
    }
}

static uint16_t fatfury2_read(NeoCart *c, uint32_t offset)
{
    c->alpha_even = offset >> 1 & 1;
    c->alpha_h = offset >> 2 & 1;
    uint8_t gad, gbd;
    alpha_output(c, &gad, &gbd);
    return (uint16_t)((gbd & 3) << 6 | (gbd >> 2 & 3) << 4 | (gad & 3) << 2 | (gad >> 2 & 3));
}

static void fatfury2_write(NeoCart *c, uint32_t offset, uint16_t data)
{
    c->alpha_clk = 1;
    c->alpha_load = offset & 1;
    c->alpha_even = offset >> 1 & 1;
    c->alpha_h = offset >> 2 & 1;
    static const int order[16] = {15, 11, 14, 10, 13, 9, 12, 8, 7, 3, 6, 2, 5, 1, 4, 0};
    c->alpha_c = swapbits(offset >> 3 & 0xffff, 16, order) << 16 | swapbits(data, 16, order);
    c->alpha_clk = 0;  /* the falling edge shifts or loads */
    uint32_t sr = c->alpha_sr;
    if (c->alpha_load)
        sr = c->alpha_c;
    else if (c->alpha_h)
        sr = (sr >> 24 & 0x3f) << 26 | (sr >> 16 & 0x3f) << 18 | (sr >> 8 & 0x3f) << 10 | (sr & 0x3f) << 2;
    else
        sr = (sr >> 26 & 0x3f) << 24 | (sr >> 18 & 0x3f) << 16 | (sr >> 10 & 0x3f) << 8 | (sr >> 2 & 0x3f);
    c->alpha_sr = sr;
}

static uint16_t mslugx_read(NeoMachine *s)
{
    NeoCart *c = &s->cart;
    switch (c->command) {
    case 0x0001: {
        uint16_t res = (uint16_t)(program_byte(s, 0xdedd2 + ((c->counter >> 3) & 0xfff)) >> (~c->counter & 7) & 1);
        ++c->counter;
        return res;
    }
    case 0x0fff: {
        int32_t select = (int32_t)(s->work[0xf00a] << 8 | s->work[0xf00b]) - 1;
        return (uint16_t)(program_byte(s, 0xdedd2 + (uint32_t)((select >> 3) & 0x0fff)) >> (~select & 7) & 1);
    }
    }
    return 0;
}

static void mslugx_write(NeoCart *c, uint32_t offset, uint16_t data)
{
    switch (offset) {
    case 0: c->command = 0; break;
    case 1: case 2: c->command |= data; break;
    case 5: c->counter = 0; c->command = 0; break;
    }
}

static void kf2k3bl_write(NeoMachine *s, uint32_t offset, uint16_t v, unsigned strobe)
{
    NeoCart *c = &s->cart;
    combine(&c->ram[offset], v, strobe);
    if (offset != 0xff8 && offset != 0xff9)
        return;
    /* MAME's bytes 0x1ff0-0x1ff3 of its little-endian words */
    uint8_t b0 = (uint8_t)c->ram[0xff8], b1 = (uint8_t)(c->ram[0xff8] >> 8);
    uint8_t b2 = (uint8_t)c->ram[0xff9], b3 = (uint8_t)(c->ram[0xff9] >> 8);
    if (c->type == CART_KF2K3PL) {
        c->bank = 0x100000 + ((uint32_t)b3 << 16 | (uint32_t)b2 << 8 | b0);
        b0 &= 0xfe;
    } else {
        c->bank = 0x100000 + ((uint32_t)b3 << 16 | (uint32_t)b2 << 8 | b1);
        b0 = 0xa0;
        b1 &= 0xfe;
    }
    b3 &= 0x7f;
    c->ram[0xff8] = (uint16_t)(b1 << 8 | b0);
    c->ram[0xff9] = (uint16_t)(b3 << 8 | b2);
    c->overlay = (uint16_t)(b2 | (c->overlay & 0xff00));
    s->bank_base = c->bank;
}

static int sma_rng_at(int type, uint32_t a)
{
    switch (type) {
    case CART_SMA_KOF99: return a == 0x2ffff8 || a == 0x2ffffa;
    case CART_SMA_GAROU: case CART_SMA_GAROUH: return a == 0x2fffcc || a == 0x2ffff0;
    case CART_SMA_KOF2K: return a == 0x2fffd8 || a == 0x2fffda;
    }
    return 0;
}

static uint32_t sma_bank_at(int type)
{
    switch (type) {
    case CART_SMA_KOF99: return 0x2ffff0;
    case CART_SMA_GAROU: case CART_SMA_GAROUH: return 0x2fffc0;
    case CART_SMA_MSLUG3: case CART_SMA_MSLUG3A: return 0x2fffe4;
    default: return 0x2fffec;
    }
}

int neogeo_cart_read(NeoMachine *s, uint32_t a, uint16_t *out)
{
    NeoCart *c = &s->cart;
    switch (c->type) {
    case CART_FATFURY2:
        if (a >= 0x200000 && a < 0x300000)
            return *out = fatfury2_read(c, (a - 0x200000) / 2), 1;
        return 0;
    case CART_KOF98:
        if (a == 0x100 || a == 0x102) {
            uint32_t o = (a - 0x100) / 2;
            *out = c->prot_state == 1 ? (o ? 0x00fd : 0x00c2) : c->prot_state == 2 ? (o ? 0x4f2d : 0x4e45) : c->default_rom[o];
            return 1;
        }
        return 0;
    case CART_MSLUGX:
        if (a >= 0x2fffe0 && a < 0x2ffff0)
            return *out = mslugx_read(s), 1;
        return 0;
    case CART_SMA_KOF99: case CART_SMA_GAROU: case CART_SMA_GAROUH:
    case CART_SMA_MSLUG3: case CART_SMA_MSLUG3A: case CART_SMA_KOF2K:
        if (a == 0x2fe446)
            return *out = 0x9a37, 1;
        if (sma_rng_at(c->type, a))
            return *out = sma_random(c), 1;
        return 0;
    case CART_PVC: case CART_KF2K3BL: case CART_KF2K3PL: case CART_KF2K3UPL:
        if (a >= 0x2fe000 && a < 0x300000)
            return *out = c->ram[(a - 0x2fe000) / 2], 1;
        if (a == 0x58196 && c->type != CART_PVC && c->type != CART_KF2K3PL)
            return *out = c->overlay, 1;
        return 0;
    case CART_MS5PLUS:
        if (a >= 0x2ffff0 && a < 0x300000)
            return *out = 0xa0, 1;
        return 0;
    case CART_KOG:
        if (a == 0x0ffffe)
            return *out = 0xff01, 1;  /* the title-language jumper: English */
        return 0;
    case CART_SBP:
        if (a >= 0x200 && a < 0x2000) {
            uint16_t orig = program_word(s, a);
            *out = a == 0xd5e ? orig : (uint16_t)((orig & 0x0f0f) << 4 | (orig & 0xf0f0) >> 4);
            return 1;
        }
        return 0;
    case CART_KOF10TH:
        if (a >= 0x80 && a < 0xe0000) {
            *out = program_word(s, a >= 0x10000 ? a + 2 * c->special_bank : a);
            return 1;
        }
        if (a >= 0xe0000 && a < 0x100000)
            return *out = c->ram2[(a - 0xe0000) / 2], 1;
        if (a >= 0x2fe000 && a < 0x300000)
            return *out = c->ram[(a - 0x2fe000) / 2], 1;
        return 0;
    case CART_RAM:
        if (a >= 0x200000 && a < 0x202000)
            return *out = c->ram[(a - 0x200000) / 2], 1;
        return 0;
    }
    return 0;
}

int neogeo_cart_write(NeoMachine *s, uint32_t a, uint16_t v, unsigned strobe)
{
    NeoCart *c = &s->cart;
    switch (c->type) {
    case CART_FATFURY2:
        if (a >= 0x200000 && a < 0x300000)
            return fatfury2_write(c, (a - 0x200000) / 2, v), 1;
        return 0;
    case CART_KOF98:
        if (a == 0x20aaaa) {
            if (v == 0x0090)
                c->prot_state = 1;
            else if (v == 0x00f0)
                c->prot_state = 2;
            return 1;
        }
        return 0;
    case CART_MSLUGX:
        if (a >= 0x2fffe0 && a < 0x2ffff0)
            return mslugx_write(c, (a - 0x2fffe0) / 2, v), 1;
        return 0;
    case CART_SMA_KOF99: case CART_SMA_GAROU: case CART_SMA_GAROUH:
    case CART_SMA_MSLUG3: case CART_SMA_MSLUG3A: case CART_SMA_KOF2K:
        if (a == sma_bank_at(c->type))
            return s->bank_base = sma_bank(c->type, v), 1;
        return 0;
    case CART_PVC:
        if (a >= 0x2fe000 && a < 0x300000) {
            uint32_t o = (a - 0x2fe000) / 2;
            combine(&c->ram[o], v, strobe);
            pvc_write(c, o);
            if (o >= 0xff8)
                s->bank_base = pvc_bank(c);
            return 1;
        }
        return 0;
    case CART_CTHD:
        if (a == 0x2ffff0) {
            static const uint8_t banks[8] = {1, 0, 1, 0, 1, 0, 3, 2};
            return s->bank_base = (banks[v & 7] + 1u) * 0x100000, 1;
        }
        return 0;
    case CART_MS5PLUS:
        if (a >= 0x2ffff0 && a < 0x300000) {
            uint32_t o = (a - 0x2ffff0) / 2;
            if (o == 0 && v == 0xa0)
                s->bank_base = 0xa0;
            else if (o == 2)
                s->bank_base = (uint32_t)(v >> 4) * 0x100000;
            return 1;
        }
        return 0;
    case CART_KF2K3BL: case CART_KF2K3PL: case CART_KF2K3UPL:
        if (a >= 0x2fe000 && a < 0x300000)
            return kf2k3bl_write(s, (a - 0x2fe000) / 2, v, strobe), 1;
        return 0;
    case CART_SBP:
        return a >= 0x200 && a < 0x2000;
    case CART_KOF10TH:
        if (a >= 0x200000 && a < 0x300000) {
            uint32_t o = (a - 0x200000) / 2;
            if (o < 0x40000 / 2) {
                if (!c->ram[0xffe])
                    combine(&c->ram2[o & 0xffff], v, strobe);  /* RAM bank A */
                else if (c->fix && o < s->fix_size)
                    c->fix[o] = (uint8_t)BITSWAP(v, 8, 7, 6, 0, 4, 3, 2, 1, 5);  /* S data on the fly */
            } else if (o >= 0xfe000 / 2) {
                if (o == 0xffff8 / 2 && c->ram[0xffc] != v)
                    c->special_bank = v & 1 ? 0x800000 / 2 : 0x700000 / 2;
                combine(&c->ram[o & 0xfff], v, strobe);
            }
            if (o == 0xffff0 / 2) {
                uint32_t bank = 0x100000 + ((uint32_t)(v & 7) << 20);
                s->bank_base = bank >= 0x700000 ? 0x100000 : bank;
            }
            return 1;
        }
        return 0;
    case CART_RAM:
        if (a >= 0x200000 && a < 0x202000)
            return combine(&c->ram[(a - 0x200000) / 2], v, strobe), 1;
        return 0;
    }
    return 0;
}
