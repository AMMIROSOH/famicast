/* neogeo_recompile CODE OUTPUT_C [EXECUTED] [--misses FILE]: C for the fixed
 * P ROM a run of neogeo_headless wrote (NEOGEO_CODE), from the cartridge's
 * vectors, the BIOS's calls into the game header, with EXECUTED
 * (NEOGEO_EXECUTED) every address the interpreter ran, and with FILE the
 * "MISS $PC" lines a recompiled window saved (NAME.misses). */
#include "file.h"
#include "m68k_recomp.h"
#include "recomp/template.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    const char *misses = NULL;
    if (argc >= 5 && !strcmp(argv[argc - 2], "--misses")) {
        misses = argv[argc - 1];
        argc -= 2;
    }
    if (argc != 3 && argc != 4) {
        fprintf(stderr, "Usage: %s CODE OUTPUT_C [EXECUTED] [--misses FILE]\n", argv[0]);
        return 2;
    }
    size_t size;
    uint8_t *code = file_read(argv[1], &size);
    if (!code || size < 0x200 || size > 0x100000 || size % 2) {
        fputs("Invalid Neo Geo code image\n", stderr);
        free(code);
        return 1;
    }
    uint32_t end = (uint32_t)size;
    uint8_t *entries = calloc(end + 8, 1);
    if (!entries) {
        free(code);
        return 1;
    }
    for (unsigned v = 1; v < 64; ++v) {
        const uint8_t *p = code + v * 4;
        uint32_t address = (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
        if (!(address & 1) && address >= 0x80 && address < end)
            entries[address] = 1;
    }
    /* the header's jumps the BIOS calls: USER, PLAYER_START, DEMO_END, COIN_SOUND */
    for (uint32_t a = 0x122; a <= 0x134; a += 6)
        entries[a] = 1;
    if (argc == 4) {
        size_t trace_size;
        uint8_t *trace = file_read(argv[3], &trace_size);
        if (!trace || trace_size != end) {
            fputs("Executed-address map has the wrong size\n", stderr);
            free(trace);
            free(entries);
            free(code);
            return 1;
        }
        for (uint32_t i = 0; i < end; i += 2)
            entries[i] |= trace[i] != 0;
        free(trace);
    }
    if (misses) {
        FILE *file = fopen(misses, "r");
        char line[64];
        unsigned pc;
        while (file && fgets(line, sizeof line, file))
            if (sscanf(line, "MISS $%6x", &pc) == 1 && !(pc & 1) && pc < end)
                entries[pc] = 1;
        int bad = !file || ferror(file);
        if (file)
            fclose(file);
        if (bad) {
            fprintf(stderr, "%s: cannot read misses\n", misses);
            free(entries);
            free(code);
            return 1;
        }
    }
    M68kRecomp recomp = {
        .code = code, .end = end, .entries = entries,
        .bus_decl = "NeoMachine *const s = c->bus;", .after = "",
        .stop = "NEOGEO_STOP(s, c)", .fn_type = "NeoRecompFn",
    };
    Buf output = {0};
    bprintf(&output, "/* Generated Neo Geo 68000 code. */\n"
                     "#include \"m68k_ops.h\"\n#include \"recomp_rt.h\"\n");
    int failed = m68k_recomp_analyse(&recomp) || m68k_recomp_emit(&recomp, &output);
    if (!failed) {
        bprintf(&output, "\nconst NeoRecomp neogeo_recomp_program = {0x%08xu, lookup};\n",
                (unsigned)m68k_recomp_hash(code, end));
        buf_write_file(argv[2], &output);
        printf("%ld blocks, %ld instructions\n", recomp.nblocks, recomp.ninstr);
    }
    m68k_recomp_free(&recomp);
    free(output.s);
    free(entries);
    free(code);
    return failed;
}
