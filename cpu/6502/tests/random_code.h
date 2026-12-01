#ifndef TEST_6502_RANDOM_CODE_H
#define TEST_6502_RANDOM_CODE_H

#include <stdint.h>

/* Emit only balanced stack operations and branches over single-byte instructions.
 * Indexed writes stay in scratch RAM. The caller sets $C0/$C1 to $00A0. */
static unsigned randomized(uint8_t *out) {
    static const uint8_t immediate[] = {0xa9, 0x69, 0xe9, 0x29, 0x09, 0x49, 0xc9, 0xe0, 0xc0};
    static const uint8_t memory[] = {0x85, 0xa5, 0x65, 0xe6, 0xc6, 0x06, 0x66};
    static const uint8_t indexed[] = {0xbd, 0xb9, 0x9d, 0x99, 0x7d, 0xf9, 0xbe, 0xbc};
    static const uint8_t shifts[] = {0x0a, 0x2a, 0x4a, 0x6a};
    static const uint8_t branches[] = {0x10, 0x30, 0x50, 0x70, 0x90, 0xb0, 0xd0, 0xf0};
    uint32_t rng = 0x6502e1u;
    unsigned n = 0;
    for (unsigned i = 0; i < 192; ++i) {
        rng = rng * 1664525u + 1013904223u;
        unsigned value = rng >> 24;
        switch ((rng >> 16) & 7) {
        case 0:
            out[n++] = immediate[value % sizeof immediate];
            out[n++] = (uint8_t)(rng >> 8);
            break;
        case 1:
            out[n++] = memory[value % sizeof memory];
            out[n++] = (uint8_t)(0xa0 + (rng >> 8 & 31));
            break;
        case 2:
            /* Reload both indexes so neither an earlier load nor a wrapped
             * indirect pointer can send a store outside scratch RAM. */
            out[n++] = 0xa2; out[n++] = 0x0f;
            out[n++] = 0xa0; out[n++] = 0x11;
            out[n++] = indexed[value % sizeof indexed];
            out[n++] = 0xa0;
            out[n++] = 0;
            break;
        case 3:
            out[n++] = 0xa2; out[n++] = 0;
            out[n++] = value & 1 ? 0xa1 : 0x81;
            out[n++] = 0xc0;
            break;
        case 4:
            out[n++] = 0xa0; out[n++] = (uint8_t)(value & 31);
            out[n++] = value & 32 ? 0xb1 : 0x91;
            out[n++] = 0xc0;
            break;
        case 5:
            out[n++] = shifts[value & 3];
            break;
        case 6:
            out[n++] = value & 1 ? 0x48 : 0x08;
            out[n++] = shifts[value >> 1 & 3];
            out[n++] = value & 1 ? 0x68 : 0x28;
            break;
        case 7:
            out[n++] = branches[value & 7];
            out[n++] = 1;
            out[n++] = shifts[value >> 3 & 3];
            break;
        }
    }
    return n;
}
#endif
