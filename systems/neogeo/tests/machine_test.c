/* neogeo_machine_test: a hand-assembled BIOS on the machine, without ROMs.
 * It takes the power-on IRQ3 and the vblank interrupt (counting frames in
 * work RAM), kicks the watchdog, sets the backdrop and two palette entries
 * and puts one fix-layer tile in the top-left corner. Exit 1 on a failure. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const uint16_t program[] = {
    0x46fc, 0x2000,                          /* 100 move.w #$2000,sr */
    0x33fc, 0x7fff, 0x0040, 0x1ffe,          /* 104 move.w #$7fff,$401ffe   backdrop white */
    0x33fc, 0x7002, 0x003c, 0x0000,          /* 10c move.w #$7002,$3c0000   fix column 0, row 2 */
    0x33fc, 0x1041, 0x003c, 0x0002,          /* 114 move.w #$1041,$3c0002   tile $041, palette 1 */
    0x33fc, 0x4f00, 0x0040, 0x0022,          /* 11c move.w #$4f00,$400022   palette 1, colour 1: red */
    0x5281,                                  /* 124 addq.l #1,d1            the loops run */
    0x13c0, 0x0030, 0x0001,                  /* 126 move.b d0,$300001       watchdog */
    0x60f6,                                  /* 12c bra.s $124 */
};
static const uint16_t vblank[] = {
    0x5279, 0x0010, 0x0000,                  /* 140 addq.w #1,$100000 */
    0x33fc, 0x0004, 0x003c, 0x000c,          /* 146 move.w #4,$3c000c       acknowledge */
    0x4e73,                                  /* 14e rte */
};
static const uint16_t irq3[] = {
    0x33fc, 0x0001, 0x003c, 0x000c,          /* 150 move.w #1,$3c000c */
    0x4e73,                                  /* 158 rte */
};

static void put(uint8_t *bios, uint32_t at, const uint16_t *words, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        bios[at + 2 * i] = (uint8_t)(words[i] >> 8);
        bios[at + 2 * i + 1] = (uint8_t)words[i];
    }
}

static void vector(uint8_t *bios, unsigned number, uint32_t address)
{
    const uint16_t words[2] = {(uint16_t)(address >> 16), (uint16_t)address};
    put(bios, number * 4, words, 2);
}

int main(int argc, char **argv)
{
    const char *state = argc > 1 ? argv[1] : "neogeo_machine_test.state";
    static uint8_t bios[0x20000], fix[0x20000], zoom[0x20000];
    vector(bios, 0, 0x10f300);
    vector(bios, 1, 0xc00100);
    vector(bios, 25, 0xc00140);  /* level 1 autovector: vblank */
    vector(bios, 27, 0xc00150);  /* level 3: power-on */
    put(bios, 0x100, program, sizeof(program) / 2);
    put(bios, 0x140, vblank, sizeof(vblank) / 2);
    put(bios, 0x150, irq3, sizeof(irq3) / 2);
    memset(fix + 0x41 * 32, 0x11, 32);  /* every pixel colour 1 */

    const RomRegion regions[] = {
        {"mainbios", sizeof bios, 0, NULL, 0},
        {"fixedbios", sizeof fix, 0, NULL, 0},
        {"spritegen:zoomy", sizeof zoom, 0, NULL, 0},
    };
    const RomGame game = {"test", NULL, NULL, NULL, NULL, NULL, "Test", regions, 3, NULL, 0, 0};
    uint8_t *data[] = {bios, fix, zoom};
    RomSet rom = {&game, data};
    NeoMachine *machine = malloc(sizeof(*machine));
    if (!machine || neogeo_machine_init(machine, &rom)) {
        puts("FAIL init");
        return 1;
    }
    for (int i = 0; i < 30; ++i)
        neogeo_machine_frame(machine);

    int failures = 0;
    unsigned frames = (unsigned)(machine->work[0] << 8 | machine->work[1]);
    uint32_t tile = machine->frame[0], backdrop = machine->frame[8];
    if (frames != 30) {
        printf("FAIL vblank interrupts: %u in 30 frames\n", frames);
        ++failures;
    }
    if (machine->cpu.halted || (machine->cpu.pc - 4) < 0xc00124 || (machine->cpu.pc - 4) > 0xc0015a) {
        printf("FAIL 68000 at %06x%s (the watchdog or an unhandled interrupt)\n",
               (unsigned)(machine->cpu.pc - 4), machine->cpu.halted ? ", halted" : "");
        ++failures;
    }
    if (backdrop != 0xffffff) {
        printf("FAIL backdrop %06x\n", (unsigned)backdrop);
        ++failures;
    }
    if ((tile >> 16) < 0xc0 || (tile & 0xffff)) {
        printf("FAIL fix tile %06x, expected red\n", (unsigned)tile);
        ++failures;
    }
    if (machine->frame[NEOGEO_WIDTH * 8] != 0xffffff) {
        printf("FAIL fix row 3 %06x, expected the backdrop\n", (unsigned)machine->frame[NEOGEO_WIDTH * 8]);
        ++failures;
    }
    /* a state saved, the machine run on, the state loaded and run on again: the same machine */
    static NeoMachine later;
    char error[128];
    int saved = !neogeo_state_save(machine, state);
    for (int i = 0; i < 10; ++i)
        neogeo_machine_frame(machine);
    later = *machine;
    if (!saved || neogeo_state_load(machine, state, error, sizeof error)) {
        printf("FAIL state save or load\n");
        ++failures;
    } else {
        for (int i = 0; i < 10; ++i)
            neogeo_machine_frame(machine);
        if (memcmp(machine, &later, sizeof later)) {
            printf("FAIL state: the machine ran on differently after loading\n");
            ++failures;
        }
    }
    FILE *file = fopen(state, "r+b");  /* one byte of the machine changed: refused, nothing loaded */
    if (file && !fseek(file, 4096, SEEK_SET)) {
        int byte = fgetc(file);
        fseek(file, 4096, SEEK_SET);
        fputc(byte ^ 1, file);
    }
    if (file)
        fclose(file);
    if (!file || !neogeo_state_load(machine, state, error, sizeof error) || memcmp(machine, &later, sizeof later)) {
        printf("FAIL state: a damaged state loaded\n");
        ++failures;
    }
    remove(state);

    /* The AES (a set with no fix-layer BIOS) and its memory card, by MAME's ng_memcard rules */
    const RomRegion aes_regions[] = {
        {"mainbios", sizeof bios, 0, NULL, 0},
        {"spritegen:zoomy", sizeof zoom, 0, NULL, 0},
    };
    const RomGame aes_game = {"aestest", NULL, NULL, NULL, NULL, NULL, "AES", aes_regions, 2, NULL, 0, 0};
    uint8_t *aes_data[] = {bios, zoom};
    RomSet aes_rom = {&aes_game, aes_data};
    if (neogeo_machine_init(machine, &aes_rom) || !machine->aes) {
        puts("FAIL AES: a set without a fix-layer BIOS is not an AES");
        ++failures;
    } else {
        M68k *c = &machine->cpu;
#define LATCH(bit, on) m68k_write(c, 0x3a0000 + (((on) << 3 | (bit)) << 1), 0, 1, 1)
        if (m68k_read(c, 0x380000, 1, 3) != 0x7fff) {  /* AES (bit 15 0), no card (bits 12-14 1) */
            printf("FAIL AES status %04x without a card\n", m68k_read(c, 0x380000, 1, 3));
            ++failures;
        }
        machine->card_inserted = 1;
        machine->card[0x123] = 0x5a;
        if (m68k_read(c, 0x380000, 1, 3) != 0x0fff) {
            printf("FAIL AES status %04x with a card\n", m68k_read(c, 0x380000, 1, 3));
            ++failures;
        }
        LATCH(4, 0);  /* register select off: the card reads as nothing */
        if (m68k_read(c, 0x800000 + 0x123 * 2, 1, 3) != 0xffff) {
            puts("FAIL AES card read with register select off");
            ++failures;
        }
        LATCH(4, 1);
        if (m68k_read(c, 0x800000 + 0x123 * 2, 1, 3) != 0xff5a || m68k_read(c, 0x800000 + 0x123 * 2, 1, 1) != 0xffff) {
            puts("FAIL AES card read (the byte on the upper strobe only)");
            ++failures;
        }
        LATCH(2, 1);  /* locked: lock 1 on */
        LATCH(3, 1);
        m68k_write(c, 0x800000 + 0x10 * 2, 0x7777, 1, 2);
        LATCH(2, 0);  /* lock 1 off, unlock 2 on: writable, a byte write on both halves of the bus */
        m68k_write(c, 0x800000 + 0x11 * 2, 0x6363, 1, 2);
        m68k_write(c, 0x800000 + 0x12 * 2, 0x4444, 1, 1);  /* the lower strobe: not the card */
        if (machine->card[0x10] || machine->card[0x11] != 0x63 || machine->card[0x12]) {
            printf("FAIL AES card writes %02x %02x %02x\n", machine->card[0x10], machine->card[0x11], machine->card[0x12]);
            ++failures;
        }
        /* a joystick holds bit 7 low while its select output 2 is high (MAME's neogeo_joystick) */
        m68k_write(c, 0x380000, 0x2424, 1, 1);  /* P1 select 4, P2 select 4 */
        uint16_t p1 = m68k_read(c, 0x300000, 1, 3), p2 = m68k_read(c, 0x340000, 1, 3);
        m68k_write(c, 0x380000, 0x1212, 1, 1);
        if (p1 != 0x7f00 || p2 != 0x7f00 || m68k_read(c, 0x300000, 1, 3) != 0xff00) {
            printf("FAIL AES joystick %04x %04x %04x\n", p1, p2, m68k_read(c, 0x300000, 1, 3));
            ++failures;
        }
        machine->sram[0] = 0x12, machine->sram[1] = 0x34;  /* no backup RAM: the open bus, not this */
        machine->cpu.ir = 0x4e71;
        if (m68k_read(c, 0xd00000, 1, 3) != 0x4e71) {
            puts("FAIL AES has backup RAM");
            ++failures;
        }
#undef LATCH
    }
    /* cpu_speed: at 200% the 68000 runs the loop twice as often, the frames the same */
    uint32_t loops[2];
    for (int i = 0; i < 2; ++i) {
        neogeo_machine_init(machine, &rom);
        machine->overclock = i ? 200 : 100;
        for (int f = 0; f < 10; ++f)
            neogeo_machine_frame(machine);
        loops[i] = machine->cpu.d[1];
        if ((machine->work[0] << 8 | machine->work[1]) != 10) {
            printf("FAIL cpu_speed %u%%: %u vblanks in 10 frames\n", machine->overclock,
                   (unsigned)(machine->work[0] << 8 | machine->work[1]));
            ++failures;
        }
    }
    unsigned percent = 0;  /* the cpu_speed parser every system uses */
    if (!m68k_speed_parse("150", &percent) || percent != 150 || m68k_speed_parse("99", &percent) ||
        m68k_speed_parse("401", &percent) || m68k_speed_parse("", &percent) || m68k_speed_parse("15o", &percent) ||
        m68k_speed_parse("99999999999", &percent) || percent != 150) {
        puts("FAIL cpu_speed parser");
        ++failures;
    }
    if (loops[1] < loops[0] * 19 / 10 || loops[1] > loops[0] * 21 / 10) {
        printf("FAIL cpu_speed 200%%: %u loops, %u at 100%%\n", (unsigned)loops[1], (unsigned)loops[0]);
        ++failures;
    }
    if (!failures)
        puts("neogeo machine: all checks passed");
    free(machine);
    return failures != 0;
}
