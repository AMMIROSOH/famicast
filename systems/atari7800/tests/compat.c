#include "atari.h"
#include "palette.h"
#include <stdio.h>

int a78_run_2600(const uint8_t *rom, size_t size, unsigned long frames, const char *ppm) {
    static Atari2600 machine;
    if (a26_init(&machine, rom, size, A26_CART_AUTO, 0)) {
        fprintf(stderr, "unsupported Atari 2600 cartridge\n");
        return 1;
    }
    const InputFrame input = {0};
    for (unsigned long i = 0; i < frames; ++i) a26_frame(&machine, &input);
    if (ppm) {
        FILE *f = fopen(ppm, "wb");
        if (!f) return 1;
        fprintf(f, "P6\n%d %d\n255\n", A26_WIDTH, A26_HEIGHT);
        for (size_t i = 0; i < sizeof machine.tia.frame; ++i) {
            uint32_t color = a26_palette_color(machine.tia.frame[i], 0);
            uint8_t rgb[] = {(uint8_t)(color >> 16), (uint8_t)(color >> 8), (uint8_t)color};
            fwrite(rgb, 1, sizeof rgb, f);
        }
        int error = ferror(f);
        if (fclose(f) || error) return 1;
    }
    printf("%lu Atari 2600 frames requested, PC=%04x\n", frames, (unsigned)machine.bus.cpu.pc);
    return machine.bus.cpu.jammed ? 1 : 0;
}
