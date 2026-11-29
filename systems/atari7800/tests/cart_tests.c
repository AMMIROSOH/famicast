#include "cart.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    static unsigned char rom[8 * 16384];
    A78Cart cart;
    for (unsigned i = 0; i < 8; ++i) memset(rom + i * 16384, (int)i, 16384);
    assert(a78_cart_init(&cart, rom, sizeof rom, A78_SUPERGAME) == 0);
    assert(a78_cart_read(&cart, 0x8000) == 0);
    assert(a78_cart_read(&cart, 0xc000) == 7);
    a78_cart_write(&cart, 0x8000, 3);
    assert(a78_cart_read(&cart, 0x8000) == 3);
    assert(a78_cart_read(&cart, 0xc000) == 7);
    assert(a78_cart_init(&cart, rom, 32768, A78_LINEAR) == 0);
    assert(a78_cart_read(&cart, 0x4000) == 0xff);
    assert(a78_cart_read(&cart, 0x8000) == 0);
    assert(a78_cart_read(&cart, 0xc000) == 1);
    assert(a78_cart_init(&cart, rom, 0, A78_LINEAR) != 0);
    puts("atari7800 cartridge tests passed");
    return 0;
}
