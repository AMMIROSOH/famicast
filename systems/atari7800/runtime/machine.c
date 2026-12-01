#include "machine.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int ram_index(uint16_t a) {
    if (a >= 0x1800 && a < 0x2800) return a - 0x1800;
    if (a < 0x200) return a + 0x800;
    return -1;
}

static uint16_t io_address(uint16_t a) {
    uint16_t video = a & ~0x0300;
    if (video < 0x40) return video;
    uint16_t riot = a & ~0x0160;
    if (riot >= 0x280 && riot < 0x2a0) return riot;
    return a;
}

static int riot_ram(uint16_t a) {
    return (a & 0xfe80) == 0x0480;
}

static Pokey *mapped_pokey(A78Machine *m, uint16_t a) {
    unsigned base = a & 0xfff0u;
    if (a >= 0x0800 && a < 0x1000) base = 0x0800;
    if (a >= 0x4000 && a < 0x8000) base = 0x4000;
    if (base && base == m->pokey_config.base[0]) return &m->pokey[0];
    if (base && base == m->pokey_config.base[1]) return &m->pokey[1];
    return NULL;
}

static void update_irq(A78Machine *m) {
    m->cpu.irq = ((m->pokey_config.irq_mask & 1) && pokey_irq(&m->pokey[0])) ||
                 ((m->pokey_config.irq_mask & 2) && pokey_irq(&m->pokey[1]));
}

static uint8_t memory(A78Machine *m, uint16_t a) {
    if (m->bios_size && !(m->control & 4) && (size_t)a >= 0x10000 - m->bios_size)
        return m->bios[a - (0x10000 - m->bios_size)];
    Pokey *pokey = mapped_pokey(m, a);
    if (pokey) return pokey_read(pokey, a);
    int ram = ram_index(a);
    if (ram >= 0) return m->ram[ram];
    if (a >= 0x4000) return a78_cart_read(&m->cart, a);
    return m->cpu.open_bus;
}

static uint8_t dma_read(void *ctx, uint16_t a) { return memory(ctx, a); }

static unsigned vblank_start(const A78Machine *m) {
    return m->pal ? 308 : 258;
}

static void tick(A78Machine *m, unsigned clocks) {
    while (clocks--) {
        /* The cartridge clock runs during CPU stalls and slower TIA/RIOT accesses. */
        if (m->pokey_config.base[0] || m->pokey_config.base[1]) {
            m->pokey_phase = (m->pokey_phase + 1) & 3;
            if (!m->pokey_phase) {
                if (m->pokey_config.base[0]) pokey_tick(&m->pokey[0]);
                if (m->pokey_config.base[1]) pokey_tick(&m->pokey[1]);
                update_irq(m);
            }
        }
        if (!(m->clock & 1)) {
            unsigned count = m->tia.sample_count;
            a26_tia_tick(&m->tia);
            if (m->tia.sample_count != count && (m->pokey_config.base[0] || m->pokey_config.base[1])) {
                /* Point sampling can alias high POKEY tones at the output rate. */
                unsigned level = pokey_level(&m->pokey[0]) + pokey_level(&m->pokey[1]);
                unsigned chips = m->pokey_config.base[0] && m->pokey_config.base[1] ? 2 : 1;
                /* Average the TIA and installed POKEYs to keep full-scale output in range. */
                m->tia.samples[count] = (m->tia.samples[count] + (float)level / 60.0f) /
                                        (float)(chips + 1);
            }
        }
        if (++m->ri_phase == 6) {
            m->ri_phase = 0;
            a26_riot_tick(&m->riot);
        }
        if (++m->clock == 454) {
            m->clock = 0;
            m->wsync = 0;
            if (++m->line == (m->pal ? 313u : 263u)) {
                m->line = 0;
                ++m->frames;
            }
        }
        if (m->clock == 28 && m->line >= 16 && m->line < vblank_start(m)) {
            int nmi = 0;
            unsigned dma = a78_maria_line(&m->maria, dma_read, m, m->line - 16, &nmi);
            if (nmi) m->cpu.nmi = 1;
            unsigned stall = (dma + 3) & ~3u;
            clocks += stall < 426 ? stall : 426;
        }
    }
}

uint8_t cpu_read(Cpu *cpu, uint16_t a) {
    A78Machine *m = cpu->bus;
    a = io_address(a);
    while (m->wsync) tick(m, 1);
    tick(m, a < 0x20 || (a >= 0x280 && a < 0x2a0) || riot_ram(a) ? 6 : 4);
    uint8_t value;
    if (a < 0x20) value = a26_tia_read(&m->tia, a, cpu->open_bus);
    else if (a == 0x28) value = (m->line < 16 || m->line >= vblank_start(m)) ? 0x80 : 0;
    else if ((a >= 0x280 && a < 0x2a0) || riot_ram(a)) value = a26_riot_read(&m->riot, a);
    else value = memory(m, a);
    return cpu->open_bus = value;
}

void cpu_write(Cpu *cpu, uint16_t a, uint8_t value) {
    A78Machine *m = cpu->bus;
    a = io_address(a);
    tick(m, a < 0x20 || (a >= 0x280 && a < 0x2a0) || riot_ram(a) ? 6 : 4);
    cpu->open_bus = value;
    Pokey *pokey = mapped_pokey(m, a);
    if (pokey) {
        pokey_write(pokey, a, value);
        update_irq(m);
    } else if (a < 0x20) {
        if (!m->locked) {
            m->control = value;
            m->locked = value & 1;
        }
        a26_tia_write(&m->tia, a, value);
    } else if (a < 0x40) {
        if (a == 0x24) m->wsync = 1;
        else if (a != 0x28) m->maria.regs[a - 0x20] = value;
    } else if ((a >= 0x280 && a < 0x2a0) || riot_ram(a)) {
        a26_riot_write(&m->riot, a, value);
    } else if (a >= 0x4000) {
        a78_cart_write(&m->cart, a, value);
    } else {
        int ram = ram_index(a);
        if (ram >= 0) m->ram[ram] = value;
    }
}

int a78_init(A78Machine *m, const uint8_t *rom, size_t size, A78CartType type,
             const uint8_t *bios, size_t bios_size, int pal) {
    return a78_init_with_pokey(m, rom, size, type, bios, bios_size, pal, (A78PokeyConfig){0});
}

int a78_init_with_pokey(A78Machine *m, const uint8_t *rom, size_t size, A78CartType type,
                        const uint8_t *bios, size_t bios_size, int pal, A78PokeyConfig pokey) {
    if ((bios_size && !bios) || bios_size > 0x4000) return -1;
    memset(m, 0, sizeof *m);
    if (a78_cart_init(&m->cart, rom, size, type)) return -1;
    m->pokey_config = pokey;
    m->bios = bios;
    m->bios_size = bios_size;
    m->pal = pal;
    m->control = bios_size ? 0 : 4;
    m->cpu.bus = m;
    m->cpu.decimal_enabled = 1;
    a26_riot_init(&m->riot);
    a26_tia_init(&m->tia);
    if (pal) m->tia.color_rate = 3546894;
    cpu_reset(&m->cpu);
    return 0;
}

int a78_block_ready(A78Machine *m, uint16_t pc) {
    return pc >= 0x4000 && a78_cart_visible(m, pc) && !mapped_pokey(m, pc);
}

static unsigned step(A78Machine *m) {
    Cpu *cpu = &m->cpu;
    if (cpu->jammed) {
        tick(m, 4);
        return 1;
    }
    if ((m->recomp.program || m->recomp.trace) && !cpu->poll_prev &&
        a78_block_ready(m, cpu->pc)) {
        unsigned bank = a78_code_bank(&m->cart, cpu->pc);
        if (m->recomp.trace) cpu6502_trace_mark(m->recomp.trace, bank, cpu->pc);
        Cpu6502Block fn = m->recomp.program ? m->recomp.program->lookup(bank, cpu->pc) : NULL;
        if (fn) {
            uint64_t before = cpu->cycles;
            unsigned count = fn(cpu);
            m->recomp.cycles += cpu->cycles - before;
            m->recomp.instructions += count;
            ++m->recomp.blocks;
            return count;
        }
    }
    cpu_step(cpu);
    return 1;
}

int a78_diff_frame(A78Machine *m, A78Machine *reference) {
    unsigned frame = m->frames;
    m->tia.sample_count = 0;
    if (reference) reference->tia.sample_count = 0;
    while (m->frames == frame) {
        unsigned pc = m->cpu.pc;
        unsigned count = step(m);
        if (!reference) continue;
        while (count--) step(reference);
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
    if (reference && memcmp((const unsigned char *)m + offsetof(A78Machine, cart),
                            (const unsigned char *)reference + offsetof(A78Machine, cart),
                            offsetof(A78Machine, recomp) - offsetof(A78Machine, cart))) {
        fprintf(stderr, "Atari diff: machine state diverged at frame %u\n", m->frames);
        return -1;
    }
    return 0;
}

void a78_frame(A78Machine *m) {
    (void)a78_diff_frame(m, NULL);
}
