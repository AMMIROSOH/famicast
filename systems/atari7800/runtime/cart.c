#include "cart.h"

int a78_cart_init(A78Cart *cart, const uint8_t *rom, size_t size, A78CartType type) {
    if (!cart || !rom || !size) return -1;
    if (type == A78_LINEAR) {
        if (size > 0xc000) return -1;
    } else if (type == A78_SUPERGAME) {
        size_t banks = size / 0x4000;
        if (size % 0x4000 || banks < 2 || banks > 256 || (banks & (banks - 1))) return -1;
    } else return -1;
    cart->rom = rom;
    cart->size = size;
    cart->type = type;
    cart->bank = 0;
    return 0;
}

uint8_t a78_cart_read(const A78Cart *cart, uint16_t address) {
    if (address < 0x4000) return 0xff;
    if (cart->type == A78_LINEAR) {
        size_t base = 0x10000 - cart->size;
        return address < base ? 0xff : cart->rom[address - base];
    }
    size_t banks = cart->size / 0x4000;
    size_t bank = address < 0x8000 ? banks - 2 : address < 0xc000 ? cart->bank : banks - 1;
    return cart->rom[bank * 0x4000 + (address & 0x3fff)];
}

void a78_cart_write(A78Cart *cart, uint16_t address, uint8_t value) {
    if (cart->type == A78_SUPERGAME && address >= 0x8000 && address < 0xc000)
        cart->bank = value & (unsigned)(cart->size / 0x4000 - 1);
}
