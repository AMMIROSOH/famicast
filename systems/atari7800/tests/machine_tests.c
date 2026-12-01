#include "machine.h"
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failed: %s\n", #x); return 1; } } while (0)

static uint8_t empty_dma(void *ctx, uint16_t address) {
    (void)ctx;
    (void)address;
    return 0;
}

static uint8_t zone_dma(void *ctx, uint16_t address) {
    (void)ctx;
    /* Two single-line zones. The second requests a display-list interrupt. */
    return address == 3 ? 0x80 : 0;
}

static int recompiler_pokey_overlay(void) {
    static A78Machine m;
    CHECK(a78_block_ready(&m, 0x4000));
    m.pokey_config.base[0] = 0x4000;
    CHECK(!a78_block_ready(&m, 0x4000));
    CHECK(!a78_block_ready(&m, 0x7fff));
    CHECK(a78_block_ready(&m, 0x8000));
    return 0;
}

int main(void) {
    CHECK(recompiler_pokey_overlay() == 0);
    static uint8_t rom[32768];
    static A78Machine m;
    /* Paint the background and stop on a loop. */
    const uint8_t program[] = {0xa9, 0x3a, 0x85, 0x20, 0x4c, 4, 0x80};
    for (unsigned i = 0; i < sizeof program; i++) rom[i] = program[i];
    rom[0x7ffc] = 0;
    rom[0x7ffd] = 0x80;
    CHECK(a78_init(&m, rom, sizeof rom, A78_LINEAR, NULL, 0, 0) == 0);
    a78_frame(&m);
    CHECK(m.frames == 1);
    CHECK(m.maria.pixels[0] == 0x3a);
    CHECK(m.maria.pixels[A78_WIDTH * A78_HEIGHT - 1] == 0x3a);

    /* A one-byte direct object in a one-line zone. MARIA displays it
       on the scanline after the fetch, with transparent pixels left clear. */
    m.maria.regs[1] = 0x52;
    m.maria.regs[12] = 0x18;
    m.maria.regs[28] = 0x40;
    m.ram[1] = 0x18;
    m.ram[2] = 0x10;
    m.ram[0x10] = 0x20;
    m.ram[0x11] = 31;
    m.ram[0x12] = 0x18;
    m.ram[0x13] = 5;
    m.ram[0x20] = 0x40;
    a78_frame(&m);
    CHECK(m.maria.pixels[10] == 0x3a);
    CHECK(m.maria.pixels[A78_WIDTH + 9] == 0x3a);
    CHECK(m.maria.pixels[A78_WIDTH + 10] == 0x52);
    CHECK(m.maria.pixels[A78_WIDTH + 11] == 0x52);
    CHECK(m.maria.pixels[A78_WIDTH + 12] == 0x3a);

    /* 320B takes one color bit from each of the two packed bit pairs. */
    m.maria.regs[1] = 0x52;
    m.maria.regs[2] = 0x63;
    m.maria.regs[28] = 0x42;
    m.maria.buffer[0] = 0x09;
    int nmi = 0;
    a78_maria_line(&m.maria, empty_dma, NULL, 2, &nmi);
    CHECK(m.maria.pixels[2 * A78_WIDTH] == 0x52);
    CHECK(m.maria.pixels[2 * A78_WIDTH + 1] == 0x63);

    A78Maria zones = {0};
    zones.regs[28] = 0x40;
    nmi = 0;
    a78_maria_line(&zones, zone_dma, NULL, 0, &nmi);
    CHECK(nmi == 0);
    a78_maria_line(&zones, zone_dma, NULL, 1, &nmi);
    CHECK(nmi == 1);
    nmi = 0;
    a78_maria_line(&zones, zone_dma, NULL, 2, &nmi);
    CHECK(nmi == 0);

    cpu_write(&m.cpu, 0x0040, 0x53);
    m.cpu.open_bus = 0;
    CHECK(cpu_read(&m.cpu, 0x2040) == 0x53);
    cpu_write(&m.cpu, 0x0480, 0x71);
    m.cpu.open_bus = 0;
    CHECK(cpu_read(&m.cpu, 0x0580) == 0x71);
    cpu_write(&m.cpu, 0x03a1, 0xff);
    CHECK(cpu_read(&m.cpu, 0x0281) == 0xff);
    cpu_write(&m.cpu, 0x0320, 0x44);
    CHECK(m.maria.regs[0] == 0x44);

    /* The BIOS switches to the cartridge and locks the mapping using a TIA mirror. */
    static uint8_t bios[4096];
    bios[0xffd] = 0xf0;
    CHECK(a78_init(&m, rom, sizeof rom, A78_LINEAR, bios, sizeof bios, 0) == 0);
    CHECK(m.cpu.pc == 0xf000);
    cpu_write(&m.cpu, 0x0301, 5);
    CHECK(cpu_read(&m.cpu, 0xfffd) == 0x80);
    cpu_write(&m.cpu, 0x0000, 0);
    CHECK(cpu_read(&m.cpu, 0xfffd) == 0x80);

    /* A display-list interrupt on scanline 257 still reaches the CPU,
       even though scanline 257 is outside the exported framebuffer. */
    rom[0x10] = 0xe6; /* INC $40 */
    rom[0x11] = 0x40;
    rom[0x12] = 0x40; /* RTI */
    rom[0x7ffa] = 0x10;
    rom[0x7ffb] = 0x80;
    CHECK(a78_init(&m, rom, sizeof rom, A78_LINEAR, NULL, 0, 0) == 0);
    m.maria.regs[12] = 0x18;
    m.maria.regs[28] = 0x40;
    for (unsigned zone = 0; zone <= 16; ++zone) {
        m.ram[zone * 3] = zone < 15 ? 15 : zone == 16 ? 0x80 : 0;
        m.ram[zone * 3 + 1] = 0x19;
    }
    a78_frame(&m);
    CHECK(cpu_read(&m.cpu, 0x0040) == 1);
    /* The two POKEYs decode independently and only wired IRQs reach SALLY. */
    A78PokeyConfig pokey = {{0x0450, 0x0440}, 2};
    CHECK(a78_init_with_pokey(&m, rom, sizeof rom, A78_LINEAR, NULL, 0, 0, pokey) == 0);
    cpu_write(&m.cpu, 0x045f, 3);
    cpu_write(&m.cpu, 0x045e, 1);
    cpu_write(&m.cpu, 0x0459, 0);
    a78_frame(&m);
    CHECK((cpu_read(&m.cpu, 0x045e) & 1) == 0);
    CHECK(cpu_read(&m.cpu, 0x044e) == 0xff);
    CHECK(!m.cpu.irq);

    cpu_write(&m.cpu, 0x044f, 3);
    cpu_write(&m.cpu, 0x044e, 1);
    cpu_write(&m.cpu, 0x0449, 0);
    cpu_write(&m.cpu, 0x0441, 0x1f);
    a78_frame(&m);
    CHECK(m.cpu.irq);
    CHECK(m.tia.sample_count > 0 && m.tia.samples[0] > 0);
    cpu_write(&m.cpu, 0x044e, 0);
    CHECK(!m.cpu.irq);
    return 0;
}
