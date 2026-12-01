#include "machine.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static A52Machine machine, reference;
static uint8_t buffer[A52_MAX_ROM + 17], bios[2049];

static size_t read_file(const char *path, uint8_t *buffer, size_t capacity) {
    FILE *file = fopen(path, "rb");
    if (!file) return 0;
    size_t size = fread(buffer, 1, capacity, file);
    int failed = ferror(file);
    fclose(file);
    return failed || size == capacity ? 0 : size;
}

int main(int argc, char **argv) {
    char *end = NULL;
    errno = 0;
    unsigned long frames = argc >= 4 ? strtoul(argv[3], &end, 10) : 0;
    const char *capture = NULL, *trace = NULL;
    int diff = 0;
    if (argc < 4 || errno || !end || *end || !frames || frames > 1000000) goto usage;
    for (int i = 4; i < argc; ++i) {
        if (!strcmp(argv[i], "--diff")) diff = 1;
        else if (!strcmp(argv[i], "--trace") && i + 1 < argc) trace = argv[++i];
        else if (argv[i][0] != '-' && !capture) capture = argv[i];
        else goto usage;
    }
    if (trace && (!strcmp(trace, argv[1]) || !strcmp(trace, argv[2]) ||
                  (capture && !strcmp(trace, capture)))) goto usage;

    const uint8_t *rom = buffer;
    size_t size;
    int bootstrap = !strcmp(argv[1], "--cart-boot");
    int embedded = !strcmp(argv[1], "--embedded");
    if (embedded) {
#ifdef ATARI_RECOMPILED
        rom = cpu6502_program.image;
        size = rom ? cpu6502_program.size : 0;
#else
        size = 0;
#endif
        if (!size) {
            fprintf(stderr, "no embedded Atari 5200 cartridge\n");
            return 1;
        }
    } else size = read_file(argv[2], buffer, sizeof buffer);
    uint32_t hash = cpu6502_rom_hash(rom, size);
    size_t bios_size;
    if (bootstrap) {
        if (!trace || diff || capture) goto usage;
        /* Trace cartridge code without redistributing the real BIOS. A real
         * BIOS run may find additional entries and can supply its own trace. */
        const uint8_t entry[] = {0x6c, 0xfe, 0xbf}; /* JMP ($BFFE) */
        memcpy(bios, entry, sizeof entry);
        bios[0x7fb] = bios[0x7fd] = bios[0x7ff] = 0xf8;
        bios_size = 2048;
    } else bios_size = read_file(argv[embedded ? 2 : 1], bios, sizeof bios);
    if (a52_init(&machine, rom, size, bios, bios_size)) {
        fprintf(stderr, "expected a 2048-byte Atari 5200 BIOS and a supported cartridge image\n");
        return 1;
    }
#ifdef ATARI_RECOMPILED
    if (size != cpu6502_program.size || hash != cpu6502_program.hash) {
        fprintf(stderr, "cartridge does not match the recompiled program\n");
        return 1;
    }
    machine.recomp.program = &cpu6502_program;
#endif
    if (diff && !machine.recomp.program) {
        fprintf(stderr, "--diff requires a recompiled build\n");
        return 2;
    }
    if (diff) {
        memcpy(&reference, &machine, sizeof reference);
        reference.cpu.bus = &reference;
        reference.recomp = (Cpu6502RecompRun){0};
    }
    static Cpu6502Trace traced;
    if (trace) machine.recomp.trace = &traced;
    FILE *out = capture ? fopen(capture, "wb") : NULL;
    if (capture && !out) {
        perror(capture);
        return 1;
    }
    int failed = 0;
    for (unsigned long i = 0; i < frames; ++i) {
        if (a52_diff_frame(&machine, diff ? &reference : NULL)) {
            failed = 1;
            break;
        }
        if (bootstrap && machine.cpu.jammed) break;
        if (out && fwrite(machine.video.frame, sizeof machine.video.frame, 1, out) != 1) {
            perror(capture);
            failed = 1;
            break;
        }
    }
    if (out && fclose(out)) {
        perror(capture);
        failed = 1;
    }
    printf("frames=%u pc=%04x jammed=%u\n", machine.frames,
           (unsigned)machine.cpu.pc, (unsigned)machine.cpu.jammed);
    if (trace && !failed && cpu6502_trace_write(trace, &traced, hash)) {
        fprintf(stderr, "could not write trace %s\n", trace);
        failed = 1;
    }
    if (machine.recomp.program) {
        printf("compiled instructions=%llu blocks=%llu\n",
               (unsigned long long)machine.recomp.instructions,
               (unsigned long long)machine.recomp.blocks);
        printf("compiled cycles=%llu total cycles=%llu\n",
               (unsigned long long)machine.recomp.cycles,
               (unsigned long long)machine.cpu.cycles);
        if (diff && !machine.recomp.instructions) {
            fprintf(stderr, "--diff executed no recompiled instructions\n");
            failed = 1;
        }
    }
    return failed || (!bootstrap && machine.cpu.jammed);

usage:
    fprintf(stderr, "usage: atari5200_headless {BIOS ROM|--embedded BIOS|--cart-boot ROM} FRAMES [raw-frames] [--trace FILE] [--diff]\n");
    return 2;
}
