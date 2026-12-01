/* pce_headless ROM FRAMES OUT.ppm [PRESS...]: runs a HuCard image for
 * FRAMES frames and writes the last picture. A PRESS is FRAME:PADS, the pad
 * bits (pce.h, hex) held from that frame on, e.g. 300:8 holds Run from
 * frame 300 (0 releases). PCE_EVERY=N: also OUT-<frame>.ppm every N frames.
 * PCE_WAV=PATH: the sound, as a WAV (stereo, PSG_RATE). PCE_REGION=japan:
 * a PC Engine's region bit (default: a TurboGrafx-16's, pce.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "capture.h"
#include "file.h"
#include "pce.h"

static Pce m;

static int save(const char *path) {
    if (capture_ppm(path, m.video.frame, m.video.width, PCE_HEIGHT, PCE_MAX_WIDTH)) {
        perror(path);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 4) {
        fprintf(stderr, "usage: pce_headless ROM FRAMES OUT.ppm [FRAME:PADS...]\n");
        return 2;
    }
    size_t size;
    uint8_t *data = file_read(argv[1], &size);
    if (!data || pce_load(&m, data, size)) {
        fprintf(stderr, "%s: not a HuCard image\n", argv[1]);
        return 1;
    }
    free(data);
    const char *region = getenv("PCE_REGION");
    m.japan = region && !strcmp(region, "japan");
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
        pce_frame(&m, pad);
        unsigned n = pce_take_audio(&m, sound, PCE_AUDIO_MAX);
        if (wav) capture_wav_samples(wav, sound, n * 2);
        if (every && (f + 1) % every == 0) {
            char path[1024];
            snprintf(path, sizeof path, "%.*s-%ld.ppm", (int)(strlen(argv[3]) - 4), argv[3], f + 1);
            if (save(path)) return 1;
        }
    }
    if (wav && capture_wav_close(wav, PSG_RATE, 2)) { perror(wav_path); return 1; }
    int r = save(argv[3]);
    printf("%s: %ld frames, PC $%04X, %dx%d\n", argv[1], frames, m.cpu.pc, m.video.width, PCE_HEIGHT);
    pce_free(&m);
    return r;
}
