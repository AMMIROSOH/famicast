#include "machine.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static uint8_t memory(void *bus, uint16_t address) {
    A52Machine *m = bus;
    if (address < 0x4000) return m->ram[address];
    if (address < 0xc000) return a52_cart_read(&m->cart, address);
    if (address >= 0xf800) return m->bios[address - 0xf800];
    return 0xff;
}

static void tick(A52Machine *m) {
    pokey_tick(&m->pokey);
    m->cpu.irq = pokey_irq(&m->pokey) != 0;
    if (++m->cycle == A52_CYCLES) {
        m->cycle = 0;
        if (++m->line == A52_LINES) {
            m->line = 0;
            ++m->frames;
        }
    }
    if (m->cycle == 105 && m->wsync) --m->wsync;
    /* Schedule scanline DMA as one block. Overscan and refresh still clock POKEY. */
    if (m->cycle == 8) {
        m->dma += a52_antic_line(&m->video, &m->gtia, m->line, memory,
                                 m, m->triggers, &m->cpu.nmi);
    }
}

static void wait_for_bus(A52Machine *m, int reading) {
    while (m->dma || (reading && m->wsync)) {
        if (m->dma) --m->dma;
        tick(m);
    }
}

uint8_t cpu_read(Cpu *cpu, uint16_t addr) {
    A52Machine *m = cpu->bus;
    wait_for_bus(m, 1);
    tick(m);
    uint8_t value;
    if ((addr & 0xf000) == 0xc000) value = a52_gtia_read(&m->gtia, addr, m->triggers);
    else if ((addr & 0xff00) == 0xd400) {
        switch (addr & 15) {
        case 11: value = (uint8_t)(m->line >> 1); break;
        case 15: value = m->video.status | 0x1f; break;
        default: value = 0xff; break;
        }
    } else if ((addr & 0xf800) == 0xe800) value = pokey_read(&m->pokey, addr);
    else value = memory(m, addr);
    return cpu->open_bus = value;
}

void cpu_write(Cpu *cpu, uint16_t addr, uint8_t value) {
    A52Machine *m = cpu->bus;
    /* ANTIC HALT holds both bus directions. WSYNC asserts RDY for reads. */
    wait_for_bus(m, 0);
    tick(m);
    cpu->open_bus = value;
    if (addr < 0x4000) m->ram[addr] = value;
    else if (addr < 0xc000) a52_cart_select(&m->cart, addr);
    else if ((addr & 0xf000) == 0xc000) a52_gtia_write(&m->gtia, addr, value);
    else if ((addr & 0xff00) == 0xd400) {
        unsigned reg = addr & 15;
        /* A cycle-104 write misses the current line's release at 105. */
        if (reg == 10) m->wsync = m->cycle == 104 ? 2 : 1;
        else if (reg == 15) m->video.status = 0;
        else {
            m->video.reg[reg] = value;
            if (reg == 2) m->video.list = (uint16_t)((m->video.list & 0xff00) | value);
            if (reg == 3) m->video.list = (uint16_t)((m->video.list & 0x00ff) | ((unsigned)value << 8));
        }
    } else if ((addr & 0xf800) == 0xe800) {
        pokey_write(&m->pokey, addr, value);
        m->cpu.irq = pokey_irq(&m->pokey) != 0;
    }
}

int a52_init(A52Machine *m, const uint8_t *rom, size_t size,
             const uint8_t *bios, size_t bios_size) {
    A52Cart cart;
    if (!bios || bios_size != 0x800 || a52_cart_init(&cart, rom, size)) return -1;
    memset(m, 0, sizeof *m);
    m->cart = cart;
    m->bios = bios;
    m->triggers = m->gtia.trigger_latch = 15;
    m->cpu.bus = m;
    m->cpu.decimal_enabled = 1;
    cpu_reset(&m->cpu);
    return 0;
}

static void step(A52Machine *m) {
    if (m->cpu.jammed) {
        if (m->dma) --m->dma;
        tick(m);
    } else if (m->recomp.code || m->recomp.trace) {
        cpu_step_dispatch(&m->cpu, atari_dispatch, &m->recomp);
    } else cpu_step(&m->cpu);
}

int a52_diff_frame(A52Machine *m, A52Machine *reference) {
    unsigned frame = m->frames;
    while (m->frames == frame) {
        unsigned pc = m->cpu.pc;
        step(m);
        if (!reference) continue;
        step(reference);
        if (memcmp(&m->cpu, &reference->cpu, offsetof(Cpu, bus)) ||
            memcmp((const unsigned char *)&m->cpu + offsetof(Cpu, open_bus),
                   (const unsigned char *)&reference->cpu + offsetof(Cpu, open_bus),
                   sizeof(Cpu) - offsetof(Cpu, open_bus)) ||
            m->frames != reference->frames) {
            fprintf(stderr, "Atari diff: CPU or frame timing diverged at $%04x, cycle %llu\n",
                    pc, (unsigned long long)m->cpu.cycles);
            return -1;
        }
    }
    if (reference && memcmp((const unsigned char *)m + offsetof(A52Machine, cart),
                            (const unsigned char *)reference + offsetof(A52Machine, cart),
                            offsetof(A52Machine, recomp) - offsetof(A52Machine, cart))) {
        fprintf(stderr, "Atari diff: machine state diverged at frame %u\n", m->frames);
        return -1;
    }
    return 0;
}

void a52_frame(A52Machine *m) {
    (void)a52_diff_frame(m, NULL);
}
