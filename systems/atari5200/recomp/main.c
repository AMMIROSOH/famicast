#include "cart.h"
#include "cpu6502_recomp.h"

#include <stdio.h>
#include <string.h>

static int code(void *context, unsigned bank, uint16_t pc) {
    return a52_code_byte(context, bank, pc);
}

static void stop(void *context, unsigned bank, uint16_t pc, char *out, size_t size) {
    const A52Cart *cart = context;
    if (a52_code_banked(cart, pc)) {
        unsigned slot = cart->size == 40960 ? (pc >> 12) & 1 : 0;
        snprintf(out, size, "m->frames != frame || !a52_bank_fetch_ready(m) || m->cart.bank[%u] != %u",
                 slot, bank);
    } else snprintf(out, size, "m->frames != frame");
}

int main(int argc, char **argv) {
    const char *trace_path = NULL;
    int embed = 1;
    if (argc < 3) goto usage;
    for (int i = 3; i < argc; ++i) {
        if (!strcmp(argv[i], "--no-rom")) embed = 0;
        else if (!strcmp(argv[i], "--trace") && i + 1 < argc) trace_path = argv[++i];
        else goto usage;
    }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 1; }
    static uint8_t image[A52_MAX_ROM + 17];
    size_t size = fread(image, 1, sizeof image, f);
    int failed = ferror(f) || size == sizeof image;
    fclose(f);
    if (failed) goto invalid;
    A52Cart cart;
    if (a52_cart_init(&cart, image, size)) goto invalid;
    /* Atari 5200 cartridges give the BIOS their entry at $BFFE. Sample
     * the bytes through the initial mapper, even if they are hotspots. */
    unsigned lo = a52_cart_read(&cart, 0xbffe);
    const uint16_t entries[] = {(uint16_t)(lo | a52_cart_read(&cart, 0xbfff) << 8)};
    static Cpu6502Trace trace;
    if (trace_path && cpu6502_trace_read(trace_path, &trace, cpu6502_rom_hash(image, size))) {
        fprintf(stderr, "invalid or mismatched 6502 trace: %s\n", trace_path);
        return 1;
    }
    const Cpu6502Recomp recomp = {
        &cart, code, a52_code_banks(&cart), 12, entries, sizeof entries / sizeof *entries,
        trace_path ? &trace : NULL,
        "machine.h", "A52Machine *const m = c->bus; const unsigned frame = m->frames;", stop
    };
    cpu6502_recomp_emit(&recomp, argv[2], image, size, embed);
    return 0;

invalid:
    fprintf(stderr, "invalid atari5200 cartridge: %s\n", argv[1]);
    return 1;
usage:
    fprintf(stderr, "usage: atari5200recomp ROM OUTPUT.c [--trace FILE] [--no-rom]\n");
    return 2;
}
