#ifndef CPS2_MACHINE_H
#define CPS2_MACHINE_H
#include "roms.h"
#include "m68k_cpu.h"
#include "eeprom93c46.h"
#include "z80_cpu.h"
#include "qsound.h"

typedef void (*Cps2RecompFn)(M68k *);
typedef struct {
    uint32_t opcode_hash;
    Cps2RecompFn (*lookup)(uint32_t pc);
} Cps2Recomp;

typedef struct {
    const char *id;
    const uint8_t *const *regions;
    const uint16_t *dsp;
} Cps2Embedded;

enum { CPS2_EMBED_CHUNK = 1024 };
extern const Cps2Embedded cps2_embedded;
int cps2_open_embedded(const Cps2Embedded *embedded, RomSet *rom);

typedef struct {
    M68k cpu;
    const Cps2Recomp *recomp;
    uint8_t *executed;
    uint64_t deadline, native_clocks;
    Z80 audio_cpu;
    QSound sound;
    uint16_t dsp[4096];
    const uint8_t *audio_program;
    size_t audio_size;
    uint8_t audio_ram[0x1000], audio_bank, audio_irq;
    uint64_t audio_irq_clock, sample_clock;
    void (*audio_sample)(void *context, const int16_t sample[2]);
    void *audio_context;
    Eeprom93c46 eeprom;
    const uint8_t *program;
    uint16_t *opcodes;
    size_t program_size;
    uint8_t *tiles;
    size_t tile_size;
    uint8_t work[0x10000], graphics[0x30000], objects[2][0x2000];
    uint8_t output[12], cps_a[64], cps_b[64], shared[0x1000];
    uint16_t inputs[3]; /* raw port levels, active low except EEPROM DO */
    uint8_t object_bank, sound_control, dead_board;
    uint8_t record_misses; /* Uses the alignment byte before raster_reload to preserve save-state layout. */
    uint16_t raster_reload[2], raster_counter[2], scanline;
    uint64_t line_clock, raster_clock;
    uint8_t latched_objects[0x2000];
    uint16_t palette[0xc00], priority;
    uint32_t frame[384 * 224];
    unsigned rendered;
} Cps2Machine;

/* The ROM must outlive the machine. */
int cps2_machine_init(Cps2Machine *machine, const RomSet *rom);
void cps2_machine_destroy(Cps2Machine *machine);
/* cpu_speed: the 68000 in percent of its real clock (100 = real); the remainder of its clocks */
extern unsigned cps2_cpu_speed, cps2_cpu_speed_rest;
int cps2_state_save(const Cps2Machine *machine, const RomSet *rom, const char *path);
int cps2_state_load(Cps2Machine *machine, const RomSet *rom, const char *path,
                    char *error, size_t error_size);
void cps2_machine_run(Cps2Machine *machine, uint64_t until);
int cps2_machine_set_recomp(Cps2Machine *machine, const Cps2Recomp *program);
uint16_t cps2_opcode(const Cps2Machine *machine, uint32_t address);
int cps2_sound_init(Cps2Machine *machine, const RomSet *rom, const Zip *archive);
int cps2_sound_from_dsp(Cps2Machine *machine, const RomSet *rom, const uint16_t *dsp);
int cps2_sound_open(Cps2Machine *machine, const RomSet *rom, const char *folder);
void cps2_sound_run(Cps2Machine *machine);
void cps2_sound_control(Cps2Machine *machine, uint8_t value);
int cps2_video_init(Cps2Machine *machine, const RomSet *rom);
void cps2_palette_upload(Cps2Machine *machine);
void cps2_video_render(Cps2Machine *machine, unsigned end);

#endif
