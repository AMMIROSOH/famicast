#ifndef ATARI5200_ANTIC_H
#define ATARI5200_ANTIC_H
#include "gtia.h"

enum { A52_WIDTH = 384, A52_HEIGHT = 240, A52_FIRST_LINE = 8, A52_LINES = 262, A52_CYCLES = 114 };

typedef struct {
    uint8_t reg[16];
    uint8_t status, instruction, row, remaining, waiting, scrolling;
    uint16_t list, screen;
    uint8_t data[48];
    uint8_t frame[A52_HEIGHT][A52_WIDTH]; /* GTIA hue/luminance codes. */
} A52Antic;

typedef uint8_t (*A52DmaRead)(void *bus, uint16_t address);
unsigned a52_antic_line(A52Antic *antic, A52Gtia *gtia, unsigned line, A52DmaRead read,
                        void *bus, uint8_t triggers, uint8_t *nmi);
#endif
