#include "cart.h"
#include "zip.h"
#include <string.h>

/* Atari800 CART format type IDs. */
enum { LINEAR_32 = 4, TWO_CHIP_16 = 6, BANKED_40 = 7, LINEAR_16 = 16,
       MIRRORED_8 = 19, MIRRORED_4 = 20, SUPER_64 = 71, SUPER_512 = 74,
       BANKED_40_ALT = 159 };

static unsigned raw_16k_type(const uint8_t *rom, size_t size) {
    /* Known two-chip dumps from MAME 0.289 hash/a5200.xml. */
    static const uint32_t two_chip_crc[] = {
        0x04807705u, 0x04b299a4u, 0x0af19345u, 0x0f996184u, 0x10f33c90u,
        0x1d1cee27u, 0x2a640143u, 0x2c676662u, 0x4019ececu, 0x4336c2ccu,
        0x536a70feu, 0x59983c40u, 0x69f23548u, 0x6a687f9cu, 0x73b5b6fbu,
        0x752f5efdu, 0x75f566dfu, 0x7d819a9fu, 0x84df4925u, 0x8873ef51u,
        0x931a454au, 0xa18a9a40u, 0xa97606abu, 0xabc2d1e4u, 0xaea6d2c2u,
        0xb3b8e314u, 0xb68d61e8u, 0xb8faaec3u, 0xbd52623bu, 0xbfd30c01u,
        0xc597c087u, 0xce07d9adu, 0xcfd4a7f9u, 0xd9ae4518u, 0xe8b130c4u,
        0xecbd1853u, 0xecfa624fu, 0xf1f42bbdu, 0xfd541c80u,
    };
    uint32_t crc = zip_crc32(rom, size);
    for (size_t i = 0; i < sizeof two_chip_crc / sizeof *two_chip_crc; ++i)
        if (two_chip_crc[i] == crc) return TWO_CHIP_16;
    return LINEAR_16;
}

int a52_cart_init(A52Cart *cart, const uint8_t *rom, size_t size) {
    if (!rom) return -1;
    unsigned type = 0;
    if (size >= 16 && size % 1024 == 16 && !memcmp(rom, "CART", 4)) {
        if (rom[4] || rom[5] || rom[6]) return -1;
        type = rom[7];
        if (!type) return -1;
        uint32_t expected = 0, sum = 0;
        for (unsigned i = 8; i < 12; ++i) expected = (expected << 8) | rom[i];
        rom += 16;
        size -= 16;
        if (size > A52_MAX_ROM) return -1;
        for (size_t i = 0; i < size; ++i) sum += rom[i];
        if (sum != expected) return -1;
    }
    switch (size) {
    case 4096: if (!type) type = MIRRORED_4; if (type != MIRRORED_4) return -1; break;
    case 8192: if (!type) type = MIRRORED_8; if (type != MIRRORED_8) return -1; break;
    case 16384:
        if (!type) type = raw_16k_type(rom, size);
        if (type != LINEAR_16 && type != TWO_CHIP_16) return -1;
        break;
    case 32768: if (!type) type = LINEAR_32; if (type != LINEAR_32) return -1; break;
    case 40960:
        if (!type) type = BANKED_40;
        if (type != BANKED_40 && type != BANKED_40_ALT) return -1;
        break;
    default:
        if (type < SUPER_64 || type > SUPER_512 || size != (65536u << (type - SUPER_64)))
            return -1;
        break;
    }
    *cart = (A52Cart){rom, size, type, {0, 0}};
    return 0;
}

void a52_cart_select(A52Cart *cart, uint16_t address) {
    if (cart->type >= SUPER_64 && cart->type <= SUPER_512) {
        if (address < 0xbfc0 || address >= 0xc000) return;
        unsigned bank = cart->bank[0];
        switch (address & 0x30) {
        case 0x00: bank = (bank & 3) | (address & 12); break;
        case 0x10: bank = (bank & 12) | ((address & 12) >> 2); break;
        default: bank = 15; break;
        }
        cart->bank[0] = (uint8_t)(bank & (cart->size / 32768 - 1));
        return;
    }
    if (cart->size != 40960 || address < 0x4000 || address >= 0x6000) return;
    unsigned offset = address & 0xfff;
    if (offset >= 0xff6 && offset <= 0xff9)
        cart->bank[(address >> 12) & 1] = (uint8_t)(offset - 0xff6);
}

uint8_t a52_cart_read(A52Cart *cart, uint16_t address) {
    a52_cart_select(cart, address);
    if (address < 0x4000 || address >= 0xc000) return 0xff;
    if (cart->type >= SUPER_64 && cart->type <= SUPER_512)
        return cart->rom[cart->bank[0] * 32768u + address - 0x4000];
    if (cart->size == 40960) {
        unsigned alt = cart->type == BANKED_40_ALT;
        if (address < 0x6000) {
            unsigned half = (address >> 12) & 1;
            return cart->rom[alt * 0x2000 + half * 0x4000 +
                             cart->bank[half] * 0x1000 + (address & 0xfff)];
        }
        if (address < 0x8000) return 0xff;
        return cart->rom[(alt ? 0 : 0x8000) + (address & 0x1fff)];
    }
    if (cart->type == LINEAR_32) return cart->rom[address - 0x4000];
    if (cart->type == TWO_CHIP_16)
        return cart->rom[(address >= 0x6000 && address < 0xa000) ? address - 0x6000 : address & 0x3fff];
    if (address < 0x8000) return 0xff;
    return cart->rom[address & (cart->size - 1)];
}

int a52_code_banked(const A52Cart *cart, uint16_t address) {
    return (cart->type >= SUPER_64 && cart->type <= SUPER_512) ||
           (cart->size == 40960 && address < 0x6000);
}

unsigned a52_code_bank(const A52Cart *cart, uint16_t address) {
    if (!a52_code_banked(cart, address)) return 0;
    return cart->bank[cart->size == 40960 ? (address >> 12) & 1 : 0];
}

unsigned a52_code_banks(const A52Cart *cart) {
    if (cart->size == 40960) return 4;
    return a52_code_banked(cart, 0x4000) ? (unsigned)(cart->size / 32768) : 1;
}

int a52_code_byte(const A52Cart *cart, unsigned bank, uint16_t address) {
    if (address < 0x4000 || address >= 0xc000) return -1;
    if (cart->size == 40960) {
        if (address >= 0x6000 && address < 0x8000) return -1;
        if (address < 0x6000 && (address & 0xfff) >= 0xff6 && (address & 0xfff) <= 0xff9)
            return -1;
    } else if (a52_code_banked(cart, address)) {
        if (address >= 0xbfc0) return -1;
    } else if ((cart->size < 32768 && cart->type != TWO_CHIP_16) && address < 0x8000) {
        return -1;
    }
    if (bank >= a52_code_banks(cart) || (bank && !a52_code_banked(cart, address))) return -1;
    A52Cart mapped = *cart;
    mapped.bank[0] = mapped.bank[1] = (uint8_t)bank;
    return a52_cart_read(&mapped, address);
}
