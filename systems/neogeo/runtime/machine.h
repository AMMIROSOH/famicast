/* The Neo Geo MVS (MAME 0.289 snk/neogeo.cpp, neogeo_v.cpp, neogeo_spr.cpp):
 * a 12 MHz 68000, a 4 MHz Z80 and the LSPC. One cartridge slot (the MV-1,
 * MAME's neobase), no memory card. */
#ifndef NEOGEO_MACHINE_H
#define NEOGEO_MACHINE_H

#include "roms.h"
#include "m68k_cpu.h"
#include "z80_cpu.h"
#include "ym2610.h"
#include "cart.h"

enum {
    NEOGEO_LINE_CLOCKS = 768,                  /* 68000 clocks: 384 pixels at 6 MHz */
    NEOGEO_LINES = 264,
    NEOGEO_FRAME_CLOCKS = NEOGEO_LINE_CLOCKS * NEOGEO_LINES,
    NEOGEO_WIDTH = 320, NEOGEO_HEIGHT = 224,   /* pixels 28-347 of lines 16-239 */
    NEOGEO_AUDIO_MAX = 2048,                   /* stereo frames kept: two frames of sound */
    NEOGEO_CARD_SIZE = 0x800,                  /* the memory card: 2 KiB, every game's saves */
};

/* Inputs, active low as the ports read them. */
enum {
    NEOGEO_UP = 0x01, NEOGEO_DOWN = 0x02, NEOGEO_LEFT = 0x04, NEOGEO_RIGHT = 0x08,
    NEOGEO_A = 0x10, NEOGEO_B = 0x20, NEOGEO_C = 0x40, NEOGEO_D = 0x80,
};
enum { NEOGEO_START1 = 0x01, NEOGEO_SELECT1 = 0x02, NEOGEO_START2 = 0x04, NEOGEO_SELECT2 = 0x08 };
enum { NEOGEO_COIN1 = 0x01, NEOGEO_COIN2 = 0x02, NEOGEO_SERVICE = 0x04 };

/* Recompiled 68000 code (neogeorecomp): a C function per block of the
 * fixed P ROM, found by address. */
typedef void (*NeoRecompFn)(M68k *);
typedef struct {
    uint32_t opcode_hash;       /* FNV-1a of the code it was made from */
    NeoRecompFn (*lookup)(uint32_t pc);
} NeoRecomp;

/* A set built into the program (EMBED_ROM): its regions as loaded, before
 * the cartridge is decrypted, in rows of NEOGEO_EMBED_CHUNK bytes and a NUL;
 * and the AES's default main BIOS the same way, or NULL (no aes.zip at the
 * build). */
typedef struct {
    const char *id;
    const uint8_t *const *regions;
    const uint8_t *aes_bios;
} NeoEmbedded;
enum { NEOGEO_EMBED_CHUNK = 1024, NEOGEO_AES_BIOS_SIZE = 0x20000 };
extern const NeoEmbedded neogeo_embedded;
int neogeo_open_embedded(const NeoEmbedded *embedded, RomSet *rom);
/* load.c: the built-in set as an MVS (aes 0) or an AES; -1 when out of memory
 * or the AES BIOS was not built in. */
int neogeo_open_embedded_as(const NeoEmbedded *embedded, int aes, RomSet *rom);

/* A square wave: its level is base flipped by each toggle, the first at start. */
typedef struct {
    uint8_t base;
    uint64_t start;             /* 68000 clock of the first toggle */
    uint32_t rate;              /* toggles a minute; 0 when stopped */
} NeoWave;

/* The uPD4990A calendar in serial mode (C0-C2 tied high). */
typedef struct {
    uint8_t shift[7], time[6];
    uint8_t mode, data_in, clk, stb;
    NeoWave tp, data;           /* both low and still until the first command */
    uint64_t second_clock;
} NeoRtc;

typedef struct {
    M68k cpu;
    const NeoRecomp *recomp;    /* NULL: the interpreter runs everything */
    uint8_t *executed;          /* optional: a byte per code address, set where the interpreter ran */
    uint64_t deadline, native_clocks;
    uint32_t code_size;         /* neogeo_code_size */
    uint32_t overclock;         /* the 68000's speed in percent, set after init: 0 or 100 = 12 MHz */
    uint32_t overclock_rest;    /* the clocks' remainder, below overclock */
    Z80 audio;
    const RomGame *game;
    const uint8_t *program, *bios, *audio_bios, *audio_rom, *fix, *fix_bios, *sprites, *zoom;
    size_t program_size, bios_size, audio_bios_size, audio_size, fix_size, fix_bios_size, sprite_size;
    uint8_t aes;                /* the AES console: no fix-layer BIOS (its sets have none) */
    uint8_t card_inserted;      /* the AES's memory card (the caller fills card) */
    uint8_t ctrl_sel;           /* the AES's controller select outputs: P1 bits 0-2, P2 bits 3-5 */
    uint8_t card[NEOGEO_CARD_SIZE];
    uint32_t sprite_mask;       /* pixel addresses wrap at the sprite ROM's size rounded up to a power of 2 */

    uint8_t work[0x10000], sram[0x10000], audio_ram[0x800];
    uint16_t vram[0x8800], palette[0x2000];
    uint32_t pens[0x4000];      /* palette RGB: normal, then shadow */
    uint32_t bank_base;         /* the 1 MiB of P ROM at 0x200000 */
    uint32_t audio_bank[4];     /* Z80 0xf000, 0xe000, 0xc000, 0x8000 windows */
    uint8_t latch;              /* the HC259 system latch */
    uint8_t sound_command, sound_reply, command_pending, nmi_enabled, nmi_line;
    uint8_t p1, p2, system, coins;
    uint16_t test;

    /* LSPC */
    uint16_t vram_offset, vram_buffer, vram_modulo;
    uint8_t anim_speed, anim_disabled, anim_counter, anim_frame;
    uint16_t irq2_control;
    uint32_t display_counter;
    uint8_t irq_pending;        /* bit 0 IRQ3 (reset), bit 1 display position, bit 2 vblank */
    uint64_t irq2_due;          /* 68000 clock of the display position interrupt, 0 when off */
    uint64_t frame_start;       /* 68000 clock of the frame's first line, 240 (vblank) */
    unsigned line;              /* the line drawn next */

    uint64_t watchdog_due;
    Ym2610 ym;
    uint64_t sample_due;        /* Z80 T-state of the next YM2610 sample */
    int16_t samples[2 * NEOGEO_AUDIO_MAX];
    unsigned sample_count;      /* stereo frames waiting in samples */
    uint64_t samples_made;      /* YM2610 samples since power-on */
    /* Optional: each YM2610 port write, with the samples made before it. */
    void (*ym_trace)(void *context, uint64_t sample, unsigned port, uint8_t value);
    void *ym_trace_context;
    NeoRtc rtc;
    NeoCart cart;
    uint32_t frame[NEOGEO_WIDTH * NEOGEO_HEIGHT];
    unsigned frames;
} NeoMachine;

/* load.c: opens a set as an MVS (aes 0: MAME's set, bios an option of it) or an
 * AES (the cartridge with the main BIOS of MAME's aes set, bios an option of
 * that; 0 is the default). The AES needs aes.zip, not neogeo.zip. */
int neogeo_open(const RomGame *game, int aes, unsigned bios, const char *folder, RomSet *rom,
                char *error, size_t error_size);
const RomGame *neogeo_aes_bios(void);

/* The set must outlive the machine; its cartridge is decrypted in place, so
 * give each loaded set to one machine once. */
int neogeo_machine_init(NeoMachine *machine, RomSet *rom);
void neogeo_machine_reset(NeoMachine *machine);
/* Runs to the end of the current frame (the start of line 0). */
void neogeo_machine_frame(NeoMachine *machine);
/* The fixed P ROM recompiled code may stand for: bytes from address 0, 0 for
 * cartridges that change what the 68000 fetches there. */
uint32_t neogeo_code_size(const NeoMachine *machine);
/* Uses program when it was made from this set's code; 1 when it was. */
int neogeo_machine_set_recomp(NeoMachine *machine, const NeoRecomp *program);
/* state.c: the whole machine in a file, for this set and build; 0 on success.
 * A failed save keeps the file that was there. */
int neogeo_state_save(const NeoMachine *machine, const char *path);
int neogeo_state_load(NeoMachine *machine, const char *path, char *error, size_t error_size);
/* Moves up to max stereo frames of sound (YM2610 samples, 8 MHz / 144) to out. */
unsigned neogeo_take_audio(NeoMachine *machine, int16_t *out, unsigned max);

/* cart.c: a protected cartridge's answer on the 68000 bus; 0 leaves the access to the board. */
int neogeo_cart_read(NeoMachine *machine, uint32_t address, uint16_t *value);
int neogeo_cart_write(NeoMachine *machine, uint32_t address, uint16_t value, unsigned strobe);

/* video.c */
void neogeo_palette_write(NeoMachine *machine, unsigned index, uint16_t value);
void neogeo_draw_line(NeoMachine *machine, unsigned line);
void neogeo_parse_sprites(NeoMachine *machine, unsigned line);
void neogeo_vram_write(NeoMachine *machine, unsigned reg, uint16_t value);

#endif
