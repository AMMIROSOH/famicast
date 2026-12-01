#include "machine.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static A52Machine machine, reference;
static uint8_t rom[A52_MAX_ROM + 17], bios[2049];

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

    size_t rom_size = read_file(argv[2], rom, sizeof rom);
    size_t bios_size = read_file(argv[1], bios, sizeof bios);
    if (a52_init(&machine, rom, rom_size, bios, bios_size)) {
        fprintf(stderr, "expected a 2048-byte Atari 5200 BIOS and a supported cartridge image\n");
        return 1;
    }
#ifdef ATARI_RECOMPILED
    machine.recomp.code = atari_recompiled;
#endif
    if (diff && !machine.recomp.code) {
        fprintf(stderr, "--diff requires a recompiled build\n");
        return 2;
    }
    if (diff) {
        memcpy(&reference, &machine, sizeof reference);
        reference.cpu.bus = &reference;
        reference.recomp = (AtariRecomp){0};
    }
    static uint8_t traced[ATARI_TRACE_BYTES];
    if (trace) machine.recomp.trace = traced;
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
    if (trace && !failed) {
        FILE *file = fopen(trace, "wb");
        if (!file) {
            perror(trace);
            return 1;
        }
        if (fwrite(traced, sizeof traced, 1, file) != 1) failed = 1;
        if (fclose(file)) failed = 1;
        if (failed) fprintf(stderr, "could not write trace %s\n", trace);
    }
    if (machine.recomp.code) {
        printf("compiled instructions=%llu\n", (unsigned long long)machine.recomp.compiled);
        if (diff && !machine.recomp.compiled) {
            fprintf(stderr, "--diff executed no recompiled instructions\n");
            failed = 1;
        }
    }
    return failed || machine.cpu.jammed;

usage:
    fprintf(stderr, "usage: atari5200_headless BIOS ROM FRAMES [raw-frames] [--trace FILE] [--diff]\n");
    return 2;
}
