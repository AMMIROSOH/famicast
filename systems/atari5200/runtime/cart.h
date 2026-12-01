#ifndef ATARI5200_CART_H
#define ATARI5200_CART_H
#include <stddef.h>
#include <stdint.h>

enum { A52_MAX_ROM = 512 * 1024 };

typedef struct {
    const uint8_t *rom;
    size_t size;
    unsigned type;
    uint8_t bank[2];
} A52Cart;

int a52_cart_init(A52Cart *cart, const uint8_t *rom, size_t size);
uint8_t a52_cart_read(A52Cart *cart, uint16_t address);
void a52_cart_select(A52Cart *cart, uint16_t address);
/* Identity of the 4 KiB executable page containing address. */
unsigned a52_code_bank(const A52Cart *cart, uint16_t address);
int a52_code_banked(const A52Cart *cart, uint16_t address);
int a52_code_byte(const A52Cart *cart, unsigned bank, uint16_t address);
unsigned a52_code_banks(const A52Cart *cart);
#endif
