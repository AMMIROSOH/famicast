#include "cpu6502_recomp.h"

#include <stdio.h>
#include <string.h>

uint32_t cpu6502_rom_hash(const uint8_t *image, size_t size) {
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ image[i]) * 16777619u;
    return hash;
}

static void trace_header(uint8_t header[8], uint32_t hash) {
    memcpy(header, "65T1", 4);
    for (unsigned i = 0; i < 4; ++i) header[4 + i] = (uint8_t)(hash >> (8 * i));
}

int cpu6502_trace_write(const char *path, const Cpu6502Trace *trace, uint32_t hash) {
    FILE *file = fopen(path, "wb");
    if (!file) return -1;
    uint8_t header[8];
    trace_header(header, hash);
    int failed = fwrite(header, sizeof header, 1, file) != 1 ||
                 fwrite(trace, sizeof *trace, 1, file) != 1;
    if (fclose(file)) failed = 1;
    return failed ? -1 : 0;
}

int cpu6502_trace_read(const char *path, Cpu6502Trace *trace, uint32_t hash) {
    FILE *file = fopen(path, "rb");
    if (!file) return -1;
    uint8_t header[8], expected[8];
    trace_header(expected, hash);
    int failed = fread(header, sizeof header, 1, file) != 1 ||
                 memcmp(header, expected, sizeof header) ||
                 fread(trace, sizeof *trace, 1, file) != 1 ||
                 fgetc(file) != EOF || ferror(file);
    fclose(file);
    return failed ? -1 : 0;
}
