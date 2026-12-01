/* pce_headless ROM FRAMES OUT.ppm [PRESS...]: runs a HuCard image for
 * FRAMES frames and writes the last picture. A PRESS is FRAME:PADS, the pad
 * bits (pce.h, hex) held from that frame on, e.g. 300:8 holds Run from
 * frame 300 (0 releases). PCE_EVERY=N: also OUT-<frame>.ppm every N frames.
 * PCE_WAV=PATH: the sound, as a WAV (stereo, PSG_RATE). PCE_REGION=japan:
 * a PC Engine's region bit (default: a TurboGrafx-16's, pce.h).
 * OUT.ppm "-": no picture. Anywhere after it: --play (scripted pad: Run and
 * I taps, then Right and I), --misses FILE (the ROM code interpreted, for
 * pcerecomp), --diff (the interpreter alongside, the whole machine compared
 * after every frame) and --coverage. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "capture.h"
#include "file.h"
#include "pce.h"

static Pce m, reference;

static uint8_t scripted(long f) {
    long k = f % 60;
    uint8_t pad = 0;
    if (f >= 60 && f <= 600 && k < 4) pad |= PAD_RUN;
    if (f >= 60 && k >= 30 && k < 34) pad |= PAD_I;
    if (f > 600) pad |= PAD_RIGHT;
    return pad;
}

/* The first byte of the machine that differs, or -1. Copied as bytes, the
 * pointers made comparable and what only one run keeps cleared. */
static long differs(const Pce *a, const Pce *b) {
    static Pce copy[2];
    for (int i = 0; i < 2; i++) {
        const Pce *s = i ? b : a;
        memcpy(&copy[i], s, sizeof *s);
        for (int k = 0; k < 128; k++)  /* the RAM is in the machine, what is mapped there never changes */
            copy[i].cpu.read_map[k] = s->cpu.write_map[k] ? NULL : (const uint8_t *)(uintptr_t)(s->cpu.read_map[k] - s->rom);
        for (int k = 128; k < 256; k++) copy[i].cpu.read_map[k] = NULL;
        memset(copy[i].cpu.write_map, 0, sizeof copy[i].cpu.write_map);
        copy[i].rom = copy[i].misses = NULL;
        copy[i].cpu.bus = NULL;
        copy[i].recomp_on = 0;
        copy[i].cycles_native = copy[i].cycles_interp = 0;
    }
    const uint8_t *x = (const uint8_t *)&copy[0], *y = (const uint8_t *)&copy[1];
    for (size_t k = 0; k < sizeof copy[0]; k++)
        if (x[k] != y[k]) return (long)k;
    return -1;
}

static int save(const char *path) {
    if (capture_ppm(path, m.video.frame, m.video.width, PCE_HEIGHT, PCE_MAX_WIDTH)) {
        perror(path);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: pce_headless ROM FRAMES OUT.ppm|- [FRAME:PADS...] [--play] [--misses FILE] [--diff] [--coverage]\n");
        return 2;
    }
    size_t size;
    uint8_t *data = file_read(argv[1], &size);
    if (!data || pce_load(&m, data, size)) {
        fprintf(stderr, "%s: not a HuCard image\n", argv[1]);
        return 1;
    }
    const char *misses = NULL;
    int play = 0, diff = 0, coverage = 0;
    for (int i = 4; i < argc; i++) {
        if (!strcmp(argv[i], "--play")) play = 1;
        else if (!strcmp(argv[i], "--diff")) diff = 1;
        else if (!strcmp(argv[i], "--coverage")) coverage = 1;
        else if (!strcmp(argv[i], "--misses") && i + 1 < argc) misses = argv[++i];
        else if (argv[i][0] == '-') { fprintf(stderr, "pce_headless: unknown option %s\n", argv[i]); return 2; }
    }
    if (misses && !(m.misses = calloc(pce_code_index((unsigned)(m.rom_size / 0x2000), 0), 1))) { perror("misses"); return 1; }
    if (diff) {
        if (!m.recomp_on) { fprintf(stderr, "--diff needs recompiled code for this ROM\n"); return 2; }
        if (pce_load(&reference, data, size)) return 1;
        reference.recomp_on = 0;
    }
    free(data);
    const char *region = getenv("PCE_REGION");
    m.japan = reference.japan = region && !strcmp(region, "japan");
    long frames = strtol(argv[2], NULL, 10);
    const char *every_s = getenv("PCE_EVERY");
    long every = every_s ? strtol(every_s, NULL, 10) : 0;
    uint8_t pad = 0;
    const char *wav_path = getenv("PCE_WAV");
    FILE *wav = wav_path ? capture_wav_open(wav_path) : NULL;
    if (wav_path && !wav) { perror(wav_path); return 1; }
    static int16_t sound[2 * PCE_AUDIO_MAX];
    for (long f = 0; f < frames; f++) {
        for (int i = 4; i < argc; i++) {
            long at;
            unsigned bits;
            if (sscanf(argv[i], "%ld:%x", &at, &bits) == 2 && at == f) pad = (uint8_t)bits;
        }
        if (play) pad = scripted(f);
        pce_frame(&m, pad);
        if (diff) {
            pce_frame(&reference, pad);
            long at = differs(&m, &reference);
            if (at >= 0) {
                printf("diff: frame %ld: byte %ld of the machine (pc=%04X/%04X)\n", f, at, m.cpu.pc, reference.cpu.pc);
                return 1;
            }
            pce_take_audio(&reference, sound, PCE_AUDIO_MAX);
        }
        unsigned n = pce_take_audio(&m, sound, PCE_AUDIO_MAX);
        if (wav) capture_wav_samples(wav, sound, n * 2);
        if (every && strcmp(argv[3], "-") && (f + 1) % every == 0) {
            char path[1024];
            snprintf(path, sizeof path, "%.*s-%ld.ppm", (int)(strlen(argv[3]) - 4), argv[3], f + 1);
            if (save(path)) return 1;
        }
    }
    if (wav && capture_wav_close(wav, PSG_RATE, 2)) { perror(wav_path); return 1; }
    int r = strcmp(argv[3], "-") ? save(argv[3]) : 0;
    printf("%s: %ld frames, PC $%04X, %dx%d\n", argv[1], frames, m.cpu.pc, m.video.width, PCE_HEIGHT);
    if (diff) printf("diff: %ld frames, no difference\n", frames);
    if (coverage) {
        double total = (double)(m.cycles_native + m.cycles_interp);
        printf("coverage: %.3f%%\n", total ? 100.0 * (double)m.cycles_native / total : 0.0);
    }
    if (misses) {
        FILE *f = fopen(misses, "w");
        if (!f) { perror(misses); return 1; }
        for (size_t i = 0, n = pce_code_index((unsigned)(m.rom_size / 0x2000), 0); i < n; i++)
            if (m.misses[i]) fprintf(f, "MISS $%04X page %u\n", (unsigned)(i & 0xFFFF), (unsigned)(i >> 16));
        if (fclose(f)) { perror(misses); return 1; }
        free(m.misses);
    }
    if (diff) pce_free(&reference);
    pce_free(&m);
    return r;
}
