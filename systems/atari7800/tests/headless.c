#include "machine.h"
#include "palette.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int a78_run_2600(const uint8_t *rom, size_t size, unsigned long frames, const char *ppm);

/* The v4 audio field encodes one of five supported chip placements. */
static int configure_pokey(A78PokeyConfig *config, unsigned audio, unsigned interrupts) {
    static const uint16_t primary[] = {0, 0, 0x450, 0x450, 0x800, 0x4000};
    if (audio >= sizeof primary / sizeof primary[0]) return -1;
    config->base[0] = primary[audio];
    config->base[1] = audio == 1 || audio == 3 ? 0x440 : 0;
    unsigned wired = (config->base[0] ? 1u : 0u) | (config->base[1] ? 2u : 0u);
    if (interrupts & ~wired) return -1;
    config->irq_mask = (uint8_t)interrupts;
    return 0;
}

static int legacy_pokey(A78PokeyConfig *config, unsigned flags) {
    switch (flags) {
    case 0: return configure_pokey(config, 0, 0);
    case 0x400: return configure_pokey(config, 1, 0);
    case 0x040: return configure_pokey(config, 2, 0);
    case 0x440: return configure_pokey(config, 3, 0);
    case 0x8000: return configure_pokey(config, 4, 0);
    case 1: return configure_pokey(config, 5, 0);
    default: return -1;
    }
}

static size_t load(const char *path, uint8_t *bytes, size_t capacity) {
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    size_t n = fread(bytes, 1, capacity, f);
    if (ferror(f) || fgetc(f) != EOF || ferror(f)) n = 0;
    fclose(f);
    return n;
}

int main(int argc, char **argv) {
    static uint8_t image[4 * 1024 * 1024 + 128], bios[16384];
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
    size_t size = load(argv[1], image, sizeof image);
    if (compatibility) {
        if (bios_path || indices || audio || trace || diff) goto usage;
        return a78_run_2600(image, size, frames, ppm);
    }
    const uint8_t *rom = image;
    A78CartType type = A78_LINEAR;
    int pal = 0;
    A78PokeyConfig pokey = {0};
    if (size >= 128 && !memcmp(image + 1, "ATARI7800", 9)) {
        uint32_t declared = ((uint32_t)image[49] << 24) | ((uint32_t)image[50] << 16) |
                            ((uint32_t)image[51] << 8) | image[52];
        unsigned mapper = ((unsigned)image[53] << 8) | image[54];
        int unsupported;
        if (image[0] >= 4) {
            /* V4 mapper and expansion fields take precedence over the legacy field. */
            mapper = image[64];
            unsupported = mapper > 1 || image[65] || image[66] || image[68] ||
                          configure_pokey(&pokey, image[67], image[69]);
            type = mapper == 1 ? A78_SUPERGAME : A78_LINEAR;
        } else {
            unsupported = legacy_pokey(&pokey, mapper & ~2u) != 0;
            type = mapper & 2 ? A78_SUPERGAME : A78_LINEAR;
        }
        if (declared != size - 128 || unsupported) {
            fprintf(stderr, "unsupported A78 cartridge header\n");
            return 1;
        }
        rom += 128;
        size -= 128;
        pal = image[57] & 1;
    }
    size_t bios_size = bios_path ? load(bios_path, bios, sizeof bios) : 0;
    if ((bios_path && !bios_size) || a78_init_with_pokey(&machine, rom, size, type, bios, bios_size, pal, pokey)) {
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
    if (failed) return 1;
    if (ppm) {
        FILE *f = fopen(ppm, "wb");
        if (!f) return 1;
        fprintf(f, "P6\n%d %d\n255\n", A78_WIDTH, A78_HEIGHT);
        for (size_t i = 0; i < sizeof machine.maria.pixels; ++i) {
            uint32_t rgb = a26_palette_color(machine.maria.pixels[i], pal);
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
    fprintf(stderr, "usage: atari7800_headless ROM [--2600 | --bios FILE] [--frames N] [--ppm FILE] [--indices FILE] [--audio FILE] [--trace FILE] [--diff]\n"
                    "  --audio writes 44100 Hz mono signed 16-bit little-endian PCM.\n"
                    "  --indices writes one byte per pixel for each 320x240 Atari 7800 frame.\n");
    return 2;
}
