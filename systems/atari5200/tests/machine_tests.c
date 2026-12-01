#include "machine.h"
#include <stdio.h>
#include <string.h>

#define CHECK(test) do { if (!(test)) { fprintf(stderr, "%d: %s\n", __LINE__, #test); return 1; } } while (0)

static A52Machine machine;
static uint8_t bios[2048], rom[40960], super[65536 + 16];

static uint8_t video_read(void *bus, uint16_t address) {
    return ((uint8_t *)bus)[address & 0x3fff];
}

static void video_setup(unsigned instruction) {
    memset(&machine, 0, sizeof machine);
    machine.video.reg[0] = 0x22;
    machine.video.reg[9] = 4;
    machine.video.list = 0x200;
    machine.ram[0x200] = (uint8_t)(instruction | 0x40); /* LMS $0300. */
    machine.ram[0x202] = 3;
    machine.ram[0x203] = 0x41;
    machine.ram[0x205] = 2;
    machine.gtia.reg[0x16] = 0x24;
    machine.gtia.reg[0x17] = 0x0e;
    machine.gtia.reg[0x18] = 0x32;
}

static unsigned video_line(unsigned row) {
    return a52_antic_line(&machine.video, &machine.gtia, A52_FIRST_LINE + row,
                          video_read, machine.ram, 15, &machine.cpu.nmi);
}

static int mode3_descenders(void) {
    video_setup(3);
    machine.ram[0x300] = 0x60;
    for (unsigned i = 0; i < 8; ++i) machine.ram[0x700 + i] = (uint8_t)(0x80 >> i);
    for (unsigned row = 0; row < 10; ++row) {
        video_line(row);
        for (unsigned x = 0; x < 8; ++x)
            CHECK(machine.video.frame[row][32 + x] == (row >= 2 && x == (row & 7) ? 0x3e : 0x32));
    }
    return 0;
}

static int bitmap_dma_replay(void) {
    for (unsigned mode = 8; mode <= 13; ++mode) {
        if (mode == 12) continue; /* A one-scanline instruction has no replay. */
        video_setup(mode);
        machine.ram[0x300] = 0x40;
        unsigned fetch = video_line(0);
        CHECK(fetch > 12);
        machine.ram[0x300] = 0xff;
        CHECK(video_line(1) == 9);
        CHECK(!memcmp(machine.video.frame[0], machine.video.frame[1], A52_WIDTH));
    }
    return 0;
}

static int hires_collisions(void) {
    const unsigned modes[] = {2, 3, 15};
    for (unsigned i = 0; i < sizeof modes / sizeof *modes; ++i) {
        video_setup(modes[i]);
        a52_gtia_write(&machine.gtia, 0, 48);
        a52_gtia_write(&machine.gtia, 4, 48);
        a52_gtia_write(&machine.gtia, 0x0d, 0x80);
        a52_gtia_write(&machine.gtia, 0x11, 2);
        a52_gtia_write(&machine.gtia, 0x12, 0x6a);
        a52_gtia_write(&machine.gtia, 0x1b, 4);
        video_line(0);
        CHECK(machine.video.frame[0][32] == 0x32);
        CHECK(a52_gtia_read(&machine.gtia, 4, 15) == 0);
        CHECK(a52_gtia_read(&machine.gtia, 0, 15) == 0);
        machine.ram[modes[i] == 15 ? 0x300 : 0x400] = 0x40;
        machine.video.list = 0x200;
        video_line(0);
        CHECK(a52_gtia_read(&machine.gtia, 4, 15) == 4);
        CHECK(a52_gtia_read(&machine.gtia, 0, 15) == 4);
    }
    return 0;
}

static int special_text_modes(void) {
    for (unsigned mode = 2; mode <= 3; ++mode) {
        video_setup(mode);
        machine.gtia.reg[0x1a] = 0x20;
        machine.gtia.reg[0x1b] = 0x40;
        machine.ram[0x400] = 0xab;
        video_line(0);
        for (unsigned x = 0; x < 8; ++x)
            CHECK(machine.video.frame[0][32 + x] == (x < 4 ? 0x2a : 0x2b));
    }
    return 0;
}

static int vertical_scroll_edges(void) {
    video_setup(0x2f);
    machine.video.reg[5] = 13;
    machine.ram[0x203] = 0x00; /* A blank instruction terminates the scroll region. */
    machine.ram[0x204] = 0x41;
    machine.ram[0x205] = 0;
    machine.ram[0x206] = 2;
    machine.ram[0x300] = 0x80;
    for (unsigned row = 0; row < 4; ++row) {
        video_line(row);
        CHECK(machine.video.frame[row][32] == 0x3e);
    }
    for (unsigned row = 4; row < 18; ++row) {
        video_line(row);
        CHECK(machine.video.frame[row][32] == 0);
        CHECK(machine.video.list == 0x204);
    }
    video_line(18);
    CHECK(machine.video.list == 0x200);
    return 0;
}

static int dma_halts_writes(void) {
    CHECK(a52_init(&machine, rom, 8192, bios, sizeof bios) == 0);
    machine.cycle = 20;
    machine.dma = 3;
    machine.wsync = 1;
    cpu_write(&machine.cpu, 0x10, 0x42);
    CHECK(machine.cycle == 24);
    CHECK(machine.dma == 0 && machine.wsync == 1 && machine.ram[0x10] == 0x42);
    return 0;
}

static int recompiler_fetch_guards(void) {
    memset(&machine, 0, sizeof machine);
    CHECK(a52_cart_init(&machine.cart, rom, sizeof rom) == 0);

    machine.cycle = 1;
    CHECK(a52_block_ready(&machine, 0x4000));
    for (unsigned cycle = 2; cycle < 8; ++cycle) {
        machine.cycle = cycle;
        CHECK(!a52_block_ready(&machine, 0x4000));
        CHECK(a52_block_ready(&machine, 0x8000));
    }
    machine.cycle = 8;
    CHECK(a52_block_ready(&machine, 0x4000));
    machine.dma = 1;
    CHECK(!a52_block_ready(&machine, 0x4000));
    machine.dma = 0;
    machine.wsync = 1;
    CHECK(!a52_block_ready(&machine, 0x4000));

    CHECK(a52_code_byte(&machine.cart, 0, 0x4ff5) >= 0);
    CHECK(a52_code_byte(&machine.cart, 0, 0x4ffa) >= 0);
    for (unsigned i = 0; i < 4; ++i) {
        CHECK(a52_code_byte(&machine.cart, i, (uint16_t)(0x4ff6 + i)) < 0);
        CHECK(a52_code_byte(&machine.cart, i, (uint16_t)(0x5ff6 + i)) < 0);
    }
    return 0;
}

int main(void) {
    int regressions = mode3_descenders();
    regressions |= bitmap_dma_replay();
    regressions |= hires_collisions();
    regressions |= special_text_modes();
    regressions |= vertical_scroll_edges();
    regressions |= dma_halts_writes();
    regressions |= recompiler_fetch_guards();
    if (regressions) return 1;
    CHECK(a52_init(&machine, rom, 8192, NULL, 0) != 0);
    CHECK(a52_init(&machine, rom, 8193, bios, sizeof bios) != 0);
    /* Reset enters the BIOS, which jumps to the mirrored 8 KB cartridge. */
    bios[0] = 0x4c; bios[1] = 0x00; bios[2] = 0xa0;
    bios[0x7fc] = 0x00; bios[0x7fd] = 0xf8;
    static const uint8_t program[] = {0xa9, 0x2a, 0x85, 0x10, 0x4c, 0x04, 0xa0};
    memcpy(rom, program, sizeof program);
    static const uint8_t interrupt[] = {0xe6, 0x11, 0x40}; /* INC $11; RTI */
    memcpy(bios + 0x10, interrupt, sizeof interrupt);
    bios[0x7fa] = 0x10; bios[0x7fb] = 0xf8;
    CHECK(a52_init(&machine, rom, 8192, bios, sizeof bios) == 0);
    CHECK(machine.cpu.pc == 0xf800);
    CHECK(cpu_read(&machine.cpu, 0x8000) == 0xa9);
    cpu_write(&machine.cpu, 0xc0fa, 0x25);
    cpu_write(&machine.cpu, 0xc016, 0x48);
    cpu_write(&machine.cpu, 0xd4f0, 0x22);
    cpu_write(&machine.cpu, 0xd402, 0x00);
    cpu_write(&machine.cpu, 0xd403, 0x02);
    machine.ram[0x200] = 0x4e;
    machine.ram[0x201] = 0x00;
    machine.ram[0x202] = 0x03;
    machine.ram[0x203] = 0x41;
    machine.ram[0x204] = 0x00;
    machine.ram[0x205] = 0x02;
    machine.ram[0x300] = 0x40;
    cpu_write(&machine.cpu, 0xd40e, 0x40);  /* Enable VBLANK NMI. */
    a52_frame(&machine);
    CHECK(machine.ram[0x10] == 0x2a);
    CHECK(machine.ram[0x11] == 1);
    CHECK(machine.video.frame[0][31] == 0x24);
    CHECK(machine.video.frame[0][32] == 0x48);
    CHECK(machine.video.frame[0][33] == 0x48);
    CHECK(machine.video.frame[0][34] == 0x24);
    CHECK(machine.video.frame[1][32] == 0x24);
    CHECK((cpu_read(&machine.cpu, 0xd40f) & 0x40) != 0);
    cpu_write(&machine.cpu, 0xd40f, 0);
    CHECK((cpu_read(&machine.cpu, 0xd40f) & 0xc0) == 0);
    cpu_write(&machine.cpu, 0xc000, 48);    /* Player 0 over the first PF0 pixel. */
    cpu_write(&machine.cpu, 0xc00d, 0x80);
    cpu_write(&machine.cpu, 0xc012, 0xaa);
    cpu_write(&machine.cpu, 0xc01b, 1);
    a52_frame(&machine);
    CHECK(machine.video.frame[0][32] == 0xaa);
    CHECK(cpu_read(&machine.cpu, 0xc004) == 1);
    cpu_write(&machine.cpu, 0xc01e, 0);
    CHECK(cpu_read(&machine.cpu, 0xc004) == 0);
    unsigned line = machine.line;
    machine.cycle = 20;
    cpu_write(&machine.cpu, 0xd40a, 0);
    (void)cpu_read(&machine.cpu, 0);
    CHECK(machine.line == line && machine.cycle == 106);
    machine.cycle = 103;
    cpu_write(&machine.cpu, 0xd40a, 0);
    (void)cpu_read(&machine.cpu, 0);
    CHECK(machine.line == line + 1 && machine.cycle == 106);
    cpu_write(&machine.cpu, 0xe8ff, 3);
    CHECK(machine.pokey.skctl == 3);

    /* PRIOR=0 combines player 0 and PF0; disabling DMA keeps the graphics latch. */
    A52Gtia gtia = {0};
    a52_gtia_write(&gtia, 0x12, 0x24);
    const uint8_t graphics[] = {0x80, 0, 0, 0, 0};
    a52_gtia_latch(&gtia, graphics, 1, 0, 15);
    a52_gtia_latch(&gtia, graphics, 0, 1, 15);
    CHECK(a52_gtia_pixel(&gtia, 0, 1, 0x42, 0) == 0x66);
    a52_gtia_write(&gtia, 0x1b, 4);
    CHECK(a52_gtia_pixel(&gtia, 0, 1, 0x42, 0) == 0x42);

    /* A regular display-list jump uses one blank scanline before its target. */
    CHECK(a52_init(&machine, rom, 8192, bios, sizeof bios) == 0);
    cpu_write(&machine.cpu, 0xd400, 0x22);
    cpu_write(&machine.cpu, 0xd403, 2);
    cpu_write(&machine.cpu, 0xc016, 0x48);
    machine.ram[0x200] = 0x01;
    machine.ram[0x201] = 0x03;
    machine.ram[0x202] = 0x02;
    machine.ram[0x203] = 0x4e;
    machine.ram[0x205] = 0x03;
    machine.ram[0x300] = 0x40;
    a52_frame(&machine);
    CHECK(machine.video.frame[0][32] == 0);
    CHECK(machine.video.frame[1][32] == 0x48);

    rom[0x2000] = 0x42;
    rom[0x7000] = 0x57;
    rom[0x8000] = 0x58;
    CHECK(a52_init(&machine, rom, sizeof rom, bios, sizeof bios) == 0);
    (void)cpu_read(&machine.cpu, 0x4ff8);
    cpu_write(&machine.cpu, 0x5ff9, 0);
    CHECK(cpu_read(&machine.cpu, 0x4000) == 0x42);
    CHECK(cpu_read(&machine.cpu, 0x5000) == 0x57);
    CHECK(cpu_read(&machine.cpu, 0xa000) == 0x58);
    memcpy(super, "CART", 4);
    super[7] = 71;
    super[11] = 0x6a;
    super[16] = 0x12;
    super[16 + 32768] = 0x58;
    CHECK(a52_init(&machine, super, sizeof super, bios, sizeof bios) == 0);
    CHECK(cpu_read(&machine.cpu, 0x4000) == 0x12);
    cpu_write(&machine.cpu, 0xbfd4, 0);
    CHECK(cpu_read(&machine.cpu, 0x4000) == 0x58);
    (void)cpu_read(&machine.cpu, 0xbfd0);
    CHECK(cpu_read(&machine.cpu, 0x4000) == 0x12);
    (void)cpu_read(&machine.cpu, 0xbfe0);
    CHECK(cpu_read(&machine.cpu, 0x4000) == 0x58);
    ++super[11];
    CHECK(a52_init(&machine, super, sizeof super, bios, sizeof bios) != 0);
    return 0;
}
