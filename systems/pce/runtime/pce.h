/* The PC Engine / TurboGrafx-16 with a HuCard: the HuC6280 and its on-chip
 * timer, interrupt controller and I/O port, 8 KB of RAM, the VDC and VCE
 * (video.h). Times are master clocks (21.477 MHz): a CPU cycle is 3 of them
 * at high speed, 12 at low speed; a line 1,365. */
#ifndef PCE_H
#define PCE_H

#include <stddef.h>
#include <stdint.h>

#include "huc6280_cpu.h"
#include "psg.h"
#include "video.h"

enum { PCE_AUDIO_MAX = 4096 };  /* stereo frames held between pce_take_audio calls */

/* Pad bits as pce_frame takes them (1 = pressed). */
enum { PAD_I = 1, PAD_II = 2, PAD_SELECT = 4, PAD_RUN = 8, PAD_UP = 16, PAD_RIGHT = 32, PAD_DOWN = 64, PAD_LEFT = 128 };

typedef struct Pce {
    Huc6280 cpu;
    PceVideo video;
    Psg psg;
    unsigned psg_rest;        /* master clocks not yet run by the PSG (under 6) */
    int16_t audio[2 * PCE_AUDIO_MAX];
    unsigned audio_count;     /* stereo frames waiting in audio */
    uint8_t ram[0x2000];
    /* The CD-ROM interface unit MAME's PC Engine always has (so the I/O
     * port's bit 7 reads 0): 64 KB of RAM at banks $80-$87 and the 2 KB
     * backup RAM at $F7, locked by reading $1803, unlocked by writing $1807
     * with bit 7 set; locked, it reads $FF. It starts formatted (an empty
     * directory, as MAME's); not saved to a file yet (P5). */
    uint8_t cd_ram[0x10000];
    uint8_t bram[0x800];
    uint8_t bram_locked, bram_status;
    uint8_t *rom;             /* owned; banks of 8 KB */
    size_t rom_size;
    const uint8_t *bank[128]; /* physical banks $00-$7F */
    int sf2;                  /* Street Fighter II's mapper: $1FF0-$1FF3 picks the upper 512 KB */
    int populous;             /* Populous: 32 KB of RAM on the card at banks $40-$43 */
    uint8_t cart_ram[0x8000];
    int japan;                /* the I/O port's region bit: 1 = PC Engine; 0 (default) = TurboGrafx-16,
                               * which US games require and the Japanese ones tried run on */

    uint8_t timer_reload, timer_count, timer_on;
    uint32_t timer_clock;     /* master clocks into the current count */
    uint8_t timer_irq;
    uint8_t irq_mask;         /* $1402: HUC_* disabled */
    uint8_t io_buffer;        /* the last value on the internal bus ($0800-$17FF) */
    uint8_t pad_sel, pad_clr;
    uint8_t pad;              /* PAD_* held */

    uint64_t clock;           /* master clocks since power-on */
    uint64_t line_end;        /* when the current line ends */
    int line;                 /* 0-262; 0 = the start of vsync */
    int point;                /* the next point of the line to reach (video.h) */
    int frame_done;
} Pce;

/* Takes a copy of the HuCard image (.pce, with or without the 512-byte
 * header; a dump with its bits reversed, as US HuCards wire them, is put right). 0, or
 * -1 when it is not one. */
int pce_load(Pce *m, const uint8_t *data, size_t size);
void pce_reset(Pce *m);
void pce_frame(Pce *m, uint8_t pad);  /* runs until the frame's last line is drawn */
void pce_free(Pce *m);
/* Moves up to max stereo frames of sound (PSG_RATE, psg.h) to out; returns how many. */
unsigned pce_take_audio(Pce *m, int16_t *out, unsigned max);

#endif
