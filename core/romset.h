/* MAME ROM sets: chips found in ZIPs by size and CRC and wired into regions.
 * The tables come from tools/mame_table.py. */
#ifndef ROMSET_H
#define ROMSET_H

#include "zip.h"

typedef enum {
    ROM_LINEAR, ROM_BYTE16, ROM_SWAP16, ROM_BYTE64, ROM_WORD64, ROM_BYTE32, ROM_SWAP32,
    ROM_FILL,     /* crc is the byte value */
    ROM_COPY,     /* name is the source region tag, source its offset */
    ROM_UNDUMPED
} RomWiring;

typedef struct {
    const char *name;
    uint32_t crc, chip_size, source, offset, length;
    RomWiring wiring;
    uint8_t bios; /* 0 for every BIOS option, else the 1-based option */
} RomLoad;

typedef struct {
    const char *tag;
    uint32_t size;
    uint8_t erase;
    const RomLoad *loads;
    size_t count;
} RomRegion;

typedef struct {
    const char *id, *parent, *machine, *inputs, *init, *rotation, *title;
    const RomRegion *regions;
    size_t count;
    const char *const *bios; /* option names, NULL when the set has none */
    uint8_t bios_count, bios_default; /* bios_default is 1-based */
} RomGame;

typedef struct {
    const RomGame *game;
    uint8_t **regions;
} RomSet;

const RomGame *rom_find(const RomGame *games, size_t count, const char *id);
/* Archives are supplied in set-to-parent order; bios 0 picks the default.
 * On failure out is empty. */
int rom_load(const RomGame *game, unsigned bios, const Zip *archives, size_t archive_count,
             RomSet *out, char *error, size_t error_size);
/* Opens FOLDER/ID.zip and the ZIPs of its parents, then loads the set. */
int rom_open(const RomGame *games, size_t count, const RomGame *game, unsigned bios,
             const char *folder, RomSet *out, char *error, size_t error_size);
void rom_unload(RomSet *rom);
const uint8_t *rom_region(const RomSet *rom, const char *tag, size_t *size);

#endif
