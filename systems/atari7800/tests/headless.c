#include "image.h"
#include "palette.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int a78_run_2600(const uint8_t *rom, size_t size, unsigned long frames, const char *ppm);

static size_t load(const char *path, uint8_t *bytes, size_t capacity) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    size_t n = fread(bytes, 1, capacity, f);
    if (ferror(f) || fgetc(f) != EOF || ferror(f)) n = 0;
    fclose(f);
    return n;
}

int main(int argc, char **argv) {
    static uint8_t buffer[A78_IMAGE_CAPACITY], bios[16384];
    static A78Machine machine, reference;
    const char *trace = NULL;
    int diff = 0;
    const char *ppm = NULL, *bios_path = NULL, *indices = NULL, *audio = NULL;
    unsigned long frames = 60;
    int compatibility = 0;
    if (argc < 2) goto usage;
    for (int i = 2; i < argc; ++i) {
        const char *option = argv[i];
        if (!strcmp(option, "--2600")) {
            compatibility = 1;
            continue;
        }
        if (!strcmp(option, "--diff")) {
            diff = 1;
            continue;
        }
        if (i + 1 == argc) goto usage;
        const char *arg = argv[++i];
        if (!strcmp(option, "--trace")) trace = arg;
        else if (!strcmp(option, "--ppm")) ppm = arg;
        else if (!strcmp(option, "--indices")) indices = arg;
        else if (!strcmp(option, "--audio")) audio = arg;
        else if (!strcmp(option, "--bios")) bios_path = arg;
        else if (!strcmp(option, "--frames")) {
            char *end;
            frames = strtoul(arg, &end, 10);
            if (*end || !frames || frames > 1000000) goto usage;
        } else goto usage;
    }
    const uint8_t *image = buffer;
    size_t size;
    int embedded = !strcmp(argv[1], "--embedded");
    if (embedded) {
#ifdef ATARI_RECOMPILED
        image = cpu6502_program.image;
        size = image ? cpu6502_program.size : 0;
#else
        size = 0;
#endif
        if (!size) {
            fprintf(stderr, "no embedded Atari 7800 cartridge\n");
            return 1;
        }
    } else size = load(argv[1], buffer, sizeof buffer);
    uint32_t hash = cpu6502_rom_hash(image, size);
    if (compatibility) {
        if (embedded || bios_path || indices || audio || trace || diff) goto usage;
        return a78_run_2600(image, size, frames, ppm);
    }
    A78Image game;
    if (a78_image_parse(&game, image, size)) {
        fprintf(stderr, "unsupported A78 cartridge image\n");
        return 1;
    }
    size_t bios_size = bios_path ? load(bios_path, bios, sizeof bios) : 0;
    if ((bios_path && !bios_size) || a78_init_with_pokey(&machine, game.rom, game.size, game.type, bios, bios_size, game.pal, game.pokey)) {
        fprintf(stderr, "cannot load cartridge or BIOS\n");
        return 1;
    }
    if (indices && ppm && !strcmp(indices, ppm)) goto usage;
    if (audio && ((indices && !strcmp(audio, indices)) || (ppm && !strcmp(audio, ppm))))
        goto usage;
    if (trace && (!strcmp(trace, argv[1]) || (bios_path && !strcmp(trace, bios_path)) ||
                  (indices && !strcmp(trace, indices)) ||
                  (ppm && !strcmp(trace, ppm)) || (audio && !strcmp(trace, audio)))) goto usage;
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
    FILE *capture = indices ? fopen(indices, "wb") : NULL;
    if (indices && !capture) {
        perror(indices);
        return 1;
    }
    FILE *pcm = audio ? fopen(audio, "wb") : NULL;
    if (audio && !pcm) {
        perror(audio);
        if (capture) fclose(capture);
        return 1;
    }
    int failed = 0;
    for (unsigned long i = 0; i < frames; ++i) {
        if (a78_diff_frame(&machine, diff ? &reference : NULL)) {
            failed = 1;
            break;
        }
        if (capture && fwrite(machine.maria.pixels, 1, sizeof machine.maria.pixels, capture)
                       != sizeof machine.maria.pixels) {
            perror(indices);
            failed = 1;
            break;
        }
        if (pcm) {
            uint8_t bytes[2 * (sizeof machine.tia.samples / sizeof machine.tia.samples[0])];
            for (unsigned sample = 0; sample < machine.tia.sample_count; ++sample) {
                float level = machine.tia.samples[sample];
                unsigned value = (unsigned)((level > 1.0f ? 1.0f : level) * 32767.0f);
                bytes[2 * sample] = (uint8_t)value;
                bytes[2 * sample + 1] = (uint8_t)(value >> 8);
            }
            if (fwrite(bytes, 2, machine.tia.sample_count, pcm) != machine.tia.sample_count) {
                perror(audio);
                failed = 1;
                break;
            }
        }
    }
    if (capture && fclose(capture)) {
        perror(indices);
        failed = 1;
    }
    if (pcm && fclose(pcm)) {
        perror(audio);
        failed = 1;
    }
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
    if (failed) return 1;
    if (ppm) {
        FILE *f = fopen(ppm, "wb");
        if (!f) return 1;
        fprintf(f, "P6\n%d %d\n255\n", A78_WIDTH, A78_HEIGHT);
        for (size_t i = 0; i < sizeof machine.maria.pixels; ++i) {
            uint32_t rgb = a26_palette_color(machine.maria.pixels[i], game.pal);
            uint8_t pixel[] = {(uint8_t)(rgb >> 16), (uint8_t)(rgb >> 8), (uint8_t)rgb};
            fwrite(pixel, 1, sizeof pixel, f);
        }
        int error = ferror(f);
        if (fclose(f) || error) return 1;
    }
    printf("%u frames, PC=%04x%s\n", machine.frames, (unsigned)machine.cpu.pc,
           machine.cpu.jammed ? " (CPU jammed)" : "");
    return machine.cpu.jammed ? 1 : 0;

usage:
    fprintf(stderr, "usage: atari7800_headless ROM|--embedded [--2600 | --bios FILE] [--frames N] [--ppm FILE] [--indices FILE] [--audio FILE] [--trace FILE] [--diff]\n"
                    "  --audio writes 44100 Hz mono signed 16-bit little-endian PCM.\n"
                    "  --indices writes one byte per pixel for each 320x240 Atari 7800 frame.\n");
    return 2;
}
