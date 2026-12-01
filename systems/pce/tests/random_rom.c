/* Makes a .pce of random HuC6280 instructions for the recompiler's lockstep
 * test: every opcode but BRK, TXS and lone returns and pulls, in four ROM
 * pages run in turn at $C000 (switched by TAM), with the timer and vblank
 * interrupts on, and short loops. Writes through random pointers go anywhere, the I/O page
 * included; what they do does not matter, the recompiled and interpreted
 * runs only have to agree (pce_headless --diff). */
#include <stdio.h>
#include <string.h>

#include "huc6280.h"

enum { PAGES = 4, SIZE = 0x600 };  /* bytes of random code a page */
static uint8_t rom[(PAGES + 1) * 0x2000];
static unsigned at;
static uint32_t seed = 0x1234567u;
static uint32_t rnd(void) {
    seed ^= seed << 13, seed ^= seed >> 17, seed ^= seed << 5;
    return seed;
}
static void put(unsigned v) { rom[at++] = (uint8_t)v; }
static void put16(unsigned v) { put(v), put(v >> 8); }
#define CODE(...) do { static const uint8_t b[] = {__VA_ARGS__}; memcpy(rom + at, b, sizeof b), at += sizeof b; } while (0)

static unsigned ram(void) { return 0x2200 + rnd() % 0x1C00; }  /* + X stays in RAM, above the stack */

static void instruction(void) {
    if (rnd() % 16 == 0) {  /* a loop: LDX #n; NOPs; DEX; BNE back */
        unsigned nops = rnd() % 3;
        put(0xA2), put(1 + rnd() % 4);
        for (unsigned k = 0; k < nops; k++) put(0xEA);
        put(0xCA), put(0xD0), put(0xFD - nops);
        return;
    }
    int op = (int)(rnd() & 0xFF);
    char mn[4], mode[4];
    huc6280_name(op, mn, mode);
    if (strstr("RTS RTI TXS PLP PLA PLX PLY BRK", mn)) return;
    if (mn[0] == 'P') {  /* PHA, PHX, PHY, PHP: pulled again */
        put((unsigned)op), put(op == 0x08 ? 0x28 : op == 0x48 ? 0x68 : op == 0xDA ? 0xFA : 0x7A);
    } else if (!strcmp(mn, "TAM")) {
        put((unsigned)op), put(rnd() & 0x3C);  /* $4000-$BFFF: not the code, RAM and I/O */
    } else if (!strcmp(mn, "JMP")) {
        if (!strcmp(mode, "AXI")) put(0x82);  /* CLX */
        unsigned next = 0xC003 + (at & 0x1FFF);
        put((unsigned)op), put16(next);
        if (strcmp(mode, "ABS")) put16(next + 2);  /* the pointer follows it */
    } else if (!strcmp(mn, "JSR")) {
        put(0x20), put16(0xE120);
    } else if (!strcmp(mn, "BSR")) {
        CODE(0x44, 0x02, 0x80, 0x01, 0x60);  /* BSR to the RTS; BRA over it */
    } else if (!strcmp(mode, "BLK")) {
        put((unsigned)op), put16(ram()), put16(ram()), put16(1 + rnd() % 32);
    } else if (!strcmp(mode, "REL") || !strcmp(mode, "ZRL")) {  /* forward over 0-2 NOPs */
        unsigned skip = rnd() % 3;
        put((unsigned)op);
        if (*mode == 'Z') put(rnd());
        put(skip);
        while (skip--) put(0xEA);
    } else {
        put((unsigned)op);
        if (*mode == '#') put(rnd());
        if (!strcmp(mode, "#AB") || !strcmp(mode, "#AX") || !strncmp(mode, "AB", 2)) put16(ram());
        else if (strcmp(mode, "IMP") && strcmp(mode, "ACC")) put(rnd());
    }
}

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "usage: pce_random_rom OUT.pce\n"); return 2; }
    memset(rom, 0xFF, sizeof rom);
    /* page 0, $E000: reset */
    CODE(0x78, 0xD4, 0xA9, 0xFF, 0x53, 0x01, 0xA9, 0xF8, 0x53, 0x02, 0xA2, 0xFF, 0x9A,     /* SEI; CSH; MPR0: I/O, MPR1: RAM; S */
         0x03, 0x05, 0x13, 0x88, 0x23, 0x00, 0xA9, 0x03, 0x8D, 0x00, 0x0C, 0x8D, 0x01, 0x0C,  /* VDC: vblank interrupt; timer on */
         0xA9, 0x01, 0x53, 0x40, 0x58, 0x4C, 0x00, 0xC0);                                    /* page 1 at $C000; CLI; JMP $C000 */
    at = 0x100;
    CODE(0x48, 0xAD, 0x00, 0x00, 0x8D, 0x03, 0x14, 0x68, 0x40);  /* interrupts: acknowledge both; RTI */
    at = 0x120;
    CODE(0x60);                                                  /* the subroutine: RTS */
    for (unsigned v = 0x1FF6; v < 0x1FFE; v += 2) rom[v] = 0x00, rom[v + 1] = 0xE1;
    rom[0x1FFE] = 0x00, rom[0x1FFF] = 0xE0;
    for (unsigned p = 1; p <= PAGES; p++) {
        /* where the page ends up: page 0 puts the next one at $C000 */
        unsigned tail = 0x200 + p * 16;
        at = tail;
        put(0xA9), put(p == PAGES ? 1 : p + 1);
        CODE(0x53, 0x40, 0x58, 0xD4, 0x4C, 0x00, 0xC0);  /* TAM #$40; CLI; CSH; JMP $C000 */
        at = p * 0x2000;
        if (p == 2) CODE(0x53, 0x40);  /* the same page again, from inside it: A is still its number */
        while ((at & 0x1FFF) < SIZE) instruction();
        if (p == PAGES) {  /* switches itself out: the byte after TAM is page 1's */
            while ((at & 0x1FFF) < SIZE + 0x40) put(0xEA);  /* past where page 1 ends */
            put(0xA9), put(1), put(0x53), put(0x40);
            unsigned off = at & 0x1FFF;
            rom[0x2000 + off] = 0x4C, rom[0x2000 + off + 1] = 0x00, rom[0x2000 + off + 2] = 0xC0;  /* JMP $C000 */
        }
        put(0x4C), put16(0xE000 + tail);
    }
    FILE *f = fopen(argv[1], "wb");
    if (!f || fwrite(rom, 1, sizeof rom, f) != sizeof rom || fclose(f)) { perror(argv[1]); return 1; }
    return 0;
}
