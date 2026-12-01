#ifndef ATARI7800_CART_H
#define ATARI7800_CART_H

#include <stddef.h>
#include <stdint.h>

typedef enum { A78_LINEAR, A78_SUPERGAME } A78CartType;

typedef struct {
    const uint8_t *rom;
    size_t size;
    A78CartType type;
    unsigned bank;
} A78Cart;

int a78_cart_init(A78Cart *cart, const uint8_t *rom, size_t size, A78CartType type);
uint8_t a78_cart_read(const A78Cart *cart, uint16_t address);
void a78_cart_write(A78Cart *cart, uint16_t address, uint8_t value);

unsigned a78_code_bank(const A78Cart *cart, uint16_t address);
int a78_code_byte(const A78Cart *cart, unsigned bank, uint16_t address);
unsigned a78_code_banks(const A78Cart *cart);
#endif
