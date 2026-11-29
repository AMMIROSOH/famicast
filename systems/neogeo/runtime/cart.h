/* Neo Geo cartridges with protection or encryption, after MAME 0.289
 * devices/bus/neogeo: the decryptions applied to the ROMs at load, the chips
 * answering in the 68000's 0x2xxxxx window (SMA, PVC, the ALTERA parts of
 * kof98 and mslugx, Fatal Fury 2's ALPHA-8921) and the bootleg logic. */
#ifndef NEOGEO_CART_H
#define NEOGEO_CART_H

#include <stdint.h>

#include "romset.h"

/* The bus handlers a board needs (MAME's cart types, grouped). */
enum {
    CART_STD, CART_RAM, CART_FATFURY2, CART_KOF98, CART_MSLUGX,
    CART_SMA_KOF99, CART_SMA_GAROU, CART_SMA_GAROUH, CART_SMA_MSLUG3, CART_SMA_MSLUG3A, CART_SMA_KOF2K,
    CART_PVC, CART_CTHD, CART_MS5PLUS, CART_KOG, CART_KF2K3BL, CART_KF2K3PL, CART_KF2K3UPL,
    CART_SBP, CART_KOF10TH,
};

typedef struct {
    uint8_t type;               /* the bus handlers, from the set's board */
    uint8_t fix_bank;           /* fix layer banking: 0 none, 1 Garou, 2 KOF2000 */
    uint8_t prot_state;         /* kof98 */
    uint16_t default_rom[2];    /* kof98: the words at 0x100 */
    uint16_t rng;               /* SMA */
    uint16_t command;           /* mslugx */
    uint32_t counter;
    uint32_t alpha_sr, alpha_c; /* fatfur2: ALPHA-8921 */
    uint8_t alpha_clk, alpha_load, alpha_even, alpha_h;
    uint16_t overlay;           /* kof2003 bootlegs */
    uint32_t bank;              /* kof2003 bootlegs: the bank their RAM selects */
    uint32_t special_bank;      /* kof10th, in words */
    uint16_t ram[0x1000];       /* PVC, bootleg RAM, kof10th, jockeygp and vliner RAM */
    uint16_t ram2[0x10000];     /* kof10th RAM bank */
    uint8_t *fix;               /* kof10th writes its fix layer */
} NeoCart;

/* Decrypts the set's cartridge in place (call once per loaded set) and sets
 * up cart. Nonzero when memory runs out. */
int neogeo_cart_init(NeoCart *cart, RomSet *rom);
void neogeo_cart_reset(NeoCart *cart);

#endif
