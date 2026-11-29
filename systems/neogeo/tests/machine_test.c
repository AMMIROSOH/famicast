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
    0x13c0, 0x0030, 0x0001,                  /* 124 move.b d0,$300001       watchdog */
    0x60f8,                                  /* 12a bra.s $124 */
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
    if (!failures)
        puts("neogeo machine: all checks passed");
    free(machine);
    return failures != 0;
}
