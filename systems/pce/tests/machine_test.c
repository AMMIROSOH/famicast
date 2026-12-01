/* pce_machine_test: a HuCard made here (no game needed) that sets up the
 * VCE, a background tile and the display, and counts the VDC's vblank and
 * the timer's interrupts. Checks the picture's pixels and the counts. */
#include <stdio.h>
#include <string.h>

#include "pce.h"

static const uint8_t CODE[] = {  /* at $E000 */
    0x78, 0xD4,                          /* SEI; CSH */
    0xA9, 0xFF, 0x53, 0x01,              /* MPR0 = $FF: I/O at $0000 */
    0xA9, 0xF8, 0x53, 0x02,              /* MPR1 = $F8: RAM at $2000 */
    0x9C, 0x02, 0x04, 0x9C, 0x03, 0x04,  /* VCE address 0 */
    0xA9, 0x38, 0x8D, 0x04, 0x04, 0x9C, 0x05, 0x04,  /* colour 0: red */
    0xA9, 0x07, 0x8D, 0x04, 0x04, 0x9C, 0x05, 0x04,  /* colour 1: blue */
    0x03, 0x00, 0x13, 0x00, 0x23, 0x00,  /* MAWR = 0 */
    0x03, 0x02, 0x13, 0x00, 0x23, 0x01,  /* BAT[0] = tile $100 */
    0x03, 0x00, 0x13, 0x00, 0x23, 0x10,  /* MAWR = $1000: tile $100 */
    0x03, 0x02,                          /* its 8 rows: plane 0 all set */
    0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00,
    0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00, 0x13, 0xFF, 0x23, 0x00,
    0x03, 0x0B, 0x13, 0x1F, 0x23, 0x00,  /* HDR: 256 wide */
    0x03, 0x0C, 0x13, 0x02, 0x23, 0x0F,  /* VPR: VSW 2, VDS 15 */
    0x03, 0x0D, 0x13, 0xEF, 0x23, 0x00,  /* VDW: 240 lines */
    0x03, 0x05, 0x13, 0x88, 0x23, 0x00,  /* CR: background, vblank interrupt */
    0xA9, 0x01, 0x8D, 0x00, 0x0C, 0x8D, 0x01, 0x0C,  /* timer: reload 1, on */
    0x9C, 0x02, 0x14,                    /* no interrupt disabled */
    0x58, 0x80, 0xFE,                    /* CLI; BRA * */
};
static const uint8_t VBLANK[] = {0xAD, 0x00, 0x00, 0xEE, 0x00, 0x20, 0x40};  /* LDA $0000; INC $2000; RTI */
static const uint8_t TIMER[] = {
    0xA9, 0x04, 0x8D, 0x02, 0x14, 0x58,  /* mask timer; CLI */
    0x9C, 0x02, 0x14, 0x9C, 0x03, 0x14,  /* unmask; acknowledge before re-entry */
    0xEE, 0x01, 0x20, 0x40,              /* INC $2001; RTI */
};

static uint8_t rom[0x2000];
static Pce m;

int main(void) {
    int failures = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)
    memcpy(rom, CODE, sizeof CODE);
    memcpy(rom + 0x100, VBLANK, sizeof VBLANK);
    memcpy(rom + 0x120, TIMER, sizeof TIMER);
    rom[0x1FF8] = 0x00, rom[0x1FF9] = 0xE1;  /* IRQ1 (VDC) */
    rom[0x1FFA] = 0x20, rom[0x1FFB] = 0xE1;  /* timer */
    rom[0x1FFE] = 0x00, rom[0x1FFF] = 0xE0;  /* reset */
    CHECK(pce_load(&m, rom, sizeof rom) == 0);
    pce_frame(&m, 0);
    pce_frame(&m, 0);

    /* one vblank a frame: the set-up is done long before the first one */
    CHECK(m.ram[0] == 2);
    /* the timer: every 2 x 1,024 fast cycles, 6,144 master clocks; two frames hold 116.9 */
    CHECK(m.ram[1] >= 110 && m.ram[1] <= 117);
    /* The display starts 2 + 1 + 15 + 2 = 20 lines after vsync and the picture at line 22
     * (PCE_FIRST_LINE): rows 0-5 are the tile's rows 2-7, row 6 the next row of tiles. */
    const uint32_t *row = &m.video.frame[0];
    CHECK(m.video.width == 256);
    CHECK(row[0] == 0x0000FF && row[7] == 0x0000FF);  /* the tile, colour 1 */
    CHECK(row[8] == 0xFF0000);                       /* BAT[1]: tile 0 is blank here: the backdrop */
    CHECK(m.video.frame[5 * PCE_MAX_WIDTH] == 0x0000FF && m.video.frame[6 * PCE_MAX_WIDTH] == 0xFF0000);
    CHECK(m.video.frame[241 * PCE_MAX_WIDTH] == 0);  /* line 0, in vsync: the border, black */
    video_line(&m.video, m.video.start - 2);
    CHECK(m.video.raster == 64);
    vdc_write(&m.video, 0, 8);  /* BYR */
    vdc_write(&m.video, 2, 5);
    CHECK(m.video.bg_y == 5);
    video_line(&m.video, m.video.start - 1);
    CHECK(m.video.raster == 65 && m.video.bg_y == 5);
    if (!failures) puts("pce machine: all checks passed");
    pce_free(&m);
    return failures != 0;
}
