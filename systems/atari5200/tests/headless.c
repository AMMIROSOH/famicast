#include "machine.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

static A52Machine machine;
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
    if (argc < 4 || argc > 5 || errno || !end || *end || !frames || frames > 1000000) {
        fprintf(stderr, "usage: atari5200_headless BIOS ROM FRAMES [raw-frames]\n");
        return 2;
    }
    size_t rom_size = read_file(argv[2], rom, sizeof rom);
    size_t bios_size = read_file(argv[1], bios, sizeof bios);
    if (a52_init(&machine, rom, rom_size, bios, bios_size)) {
        fprintf(stderr, "expected a 2048-byte Atari 5200 BIOS and a supported cartridge image\n");
        return 1;
    }
    FILE *out = argc == 5 ? fopen(argv[4], "wb") : NULL;
    if (argc == 5 && !out) {
        perror(argv[4]);
        return 1;
    }
    int failed = 0;
    for (unsigned long i = 0; i < frames; ++i) {
        a52_frame(&machine);
        if (out && fwrite(machine.video.frame, sizeof machine.video.frame, 1, out) != 1) {
            failed = 1;
            break;
        }
    }
    if (out && fclose(out)) failed = 1;
    if (failed) fprintf(stderr, "could not write frame capture\n");
    printf("frames=%u pc=%04x jammed=%u\n", machine.frames,
           (unsigned)machine.cpu.pc, (unsigned)machine.cpu.jammed);
    return failed || machine.cpu.jammed;
}
