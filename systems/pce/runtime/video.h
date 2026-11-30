/* The PC Engine's video: the HuC6270 VDC (VRAM, background, sprites, DMA,
 * its interrupts) and the HuC6260 VCE (the 512 colours). Drawn a line at a
 * time, at the end of each line, with the registers as they are then. */
#ifndef PCE_VIDEO_H
#define PCE_VIDEO_H

#include <stdint.h>

enum {
    PCE_LINES = 263,           /* a frame */
    PCE_LINE_CLOCKS = 1365,    /* master clocks (21.477 MHz) a line */
    PCE_FIRST_LINE = 14,       /* the first line of the picture kept */
    PCE_HEIGHT = 242,
    PCE_MAX_WIDTH = 512,
};

typedef struct {
    uint16_t vram[0x8000];
    uint16_t sat[256];        /* sprite attribute table, copied from VRAM */
    uint16_t reg[32];
    uint8_t ar;               /* the register selected */
    uint8_t status;           /* CR OR RR DS DV VD (bits 0-5) */
    uint16_t read_latch;
    uint8_t satb_pending;     /* DVSSR written: copy the SAT at the next vblank */
    uint16_t bg_y;            /* the background line drawn next */
    uint16_t raster;          /* raster counter: 64 on the first displayed line */
    int start, end;           /* displayed lines this frame */

    uint16_t pal[512];        /* VCE: 9-bit GRB; 0-255 background, 256-511 sprites */
    uint32_t rgb[512];
    uint16_t vce_addr;
    uint8_t vce_ctrl;

    uint32_t frame[PCE_HEIGHT * PCE_MAX_WIDTH];  /* 0x00RRGGBB */
    int width;                /* of the picture this frame */
} PceVideo;

void video_reset(PceVideo *v);
uint8_t vdc_read(PceVideo *v, unsigned port);              /* port 0-3 */
void vdc_write(PceVideo *v, unsigned port, uint8_t value);
uint8_t vce_read(PceVideo *v, unsigned port);              /* port 0-7 */
void vce_write(PceVideo *v, unsigned port, uint8_t value);
/* The end of line `line` (0 = the first line of vsync): draws it, then
 * sets up the next (raster compare, vblank, SAT DMA). */
void video_line(PceVideo *v, int line);
/* The VDC's interrupt line (IRQ1). */
static inline int vdc_irq(const PceVideo *v) { return (v->status & 0x3F) != 0; }

#endif
