#include "romset.h"
#include "file.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const RomGame *rom_find(const RomGame *games, size_t count, const char *id)
{
    for (size_t i = 0; i < count; ++i)
        if (!strcmp(id, games[i].id))
            return &games[i];
    return NULL;
}

void rom_unload(RomSet *rom)
{
    if (rom->regions)
        for (size_t i = 0; i < rom->game->count; ++i)
            free(rom->regions[i]);
    free(rom->regions);
    *rom = (RomSet){0};
}

static int region_index(const RomGame *game, const char *tag, size_t limit)
{
    for (size_t i = 0; i < limit; ++i)
        if (!strcmp(tag, game->regions[i].tag))
            return (int)i;
    return -1;
}

const uint8_t *rom_region(const RomSet *rom, const char *tag, size_t *size)
{
    *size = 0;
    if (!rom->game)
        return NULL;
    int i = region_index(rom->game, tag, rom->game->count);
    if (i < 0)
        return NULL;
    *size = rom->game->regions[i].size;
    return rom->regions[i];
}

static int read_chip(const RomLoad *load, const Zip *archives, size_t count, uint8_t *chip)
{
    for (size_t i = 0; i < count; ++i) {
        const ZipEntry *entry = zip_find_crc(&archives[i], load->crc, load->chip_size);
        if (entry && !zip_read(&archives[i], entry, chip))
            return 0;
    }
    return -1;
}

static size_t wired_offset(RomWiring wiring, size_t byte)
{
    switch (wiring) {
    case ROM_BYTE16: return byte * 2;
    case ROM_SWAP16: return byte ^ 1;
    case ROM_BYTE32: return byte * 4;
    case ROM_SWAP32: return byte / 2 * 4 + (byte % 2 ^ 1);
    case ROM_BYTE64: return byte * 8;
    case ROM_WORD64: return byte / 2 * 8 + byte % 2;
    default: return byte;
    }
}

int rom_load(const RomGame *game, unsigned bios, const Zip *archives, size_t archive_count,
             RomSet *out, char *error, size_t error_size)
{
    *out = (RomSet){.game = game, .regions = calloc(game->count, sizeof(*out->regions))};
    uint8_t *chip = NULL;
    const char *problem = "out of memory", *tag = "", *name = "";
    if (!bios)
        bios = game->bios_default;
    if (!out->regions)
        goto fail;
    if (bios > game->bios_count) {
        problem = "no such BIOS option";
        goto fail;
    }

    for (size_t r = 0; r < game->count; ++r) {
        const RomRegion *region = &game->regions[r];
        tag = region->tag;
        name = "";
        problem = "out of memory";
        uint8_t *bytes = out->regions[r] = malloc(region->size ? region->size : 1);
        if (!bytes)
            goto fail;
        memset(bytes, region->erase, region->size);
        const RomLoad *previous = NULL;
        for (size_t i = 0; i < region->count; ++i) {
            const RomLoad *load = &region->loads[i];
            name = load->name ? load->name : "";
            if (load->bios && load->bios != bios)
                continue;
            if (load->wiring == ROM_UNDUMPED) {
                problem = "undumped in MAME";
                goto fail;
            }
            int swapped = load->wiring == ROM_SWAP16 || load->wiring == ROM_SWAP32;
            if (load->offset > region->size || !load->length ||
                ((swapped || load->wiring == ROM_WORD64) && load->length % 2) ||
                wired_offset(load->wiring, load->length - 1) + swapped >=
                region->size - load->offset) {
                problem = "load outside region";
                goto fail;
            }
            if (load->wiring == ROM_FILL) {
                memset(bytes + load->offset, (int)load->crc, load->length);
                continue;
            }
            if (load->wiring == ROM_COPY) {
                int from = region_index(game, load->name, r + 1);
                size_t size = from < 0 ? 0 : game->regions[from].size;
                if (from < 0 || load->source > size || load->length > size - load->source) {
                    problem = "copy source outside loaded regions";
                    goto fail;
                }
                memmove(bytes + load->offset, out->regions[from] + load->source, load->length);
                continue;
            }
            if (load->source > load->chip_size || load->length > load->chip_size - load->source) {
                problem = "load outside chip";
                goto fail;
            }
            if (!previous || previous->crc != load->crc || previous->chip_size != load->chip_size) {
                uint8_t *buffer = realloc(chip, load->chip_size);
                problem = "out of memory";
                if (!buffer)
                    goto fail;
                chip = buffer;
                problem = "missing or damaged chip";
                if (read_chip(load, archives, archive_count, chip))
                    goto fail;
                previous = load;
            }
            for (size_t b = 0; b < load->length; ++b)
                bytes[load->offset + wired_offset(load->wiring, b)] = chip[load->source + b];
        }
    }
    free(chip);
    return 0;

fail:
    snprintf(error, error_size, "%s %s %s: %s", game->id, tag, name, problem);
    free(chip);
    rom_unload(out);
    return -1;
}

int rom_open(const RomGame *games, size_t count, const RomGame *game, unsigned bios,
             const char *folder, RomSet *rom, char *error, size_t error_size)
{
    size_t depth = 0;
    for (const RomGame *g = game; g && depth <= count; g = g->parent ? rom_find(games, count, g->parent) : NULL)
        ++depth;
    Zip *archives = calloc(depth + 1, sizeof(*archives));
    uint8_t **data = calloc(depth + 1, sizeof(*data));
    size_t opened = 0, visited = 0;
    int status = -1;
    if (!archives || !data) {
        snprintf(error, error_size, "out of memory");
        goto done;
    }

    for (const char *id = game->id; id && visited++ <= depth;) {
        size_t capacity = strlen(folder) + strlen(id) + sizeof("/.zip");
        char *path = malloc(capacity);
        if (!path) {
            snprintf(error, error_size, "out of memory");
            goto done;
        }
        snprintf(path, capacity, "%s/%s.zip", folder, id);
        size_t size;
        uint8_t *bytes = file_read(path, &size);
        if (bytes) {
            if (zip_open(&archives[opened], bytes, size)) {
                snprintf(error, error_size, "%s: invalid ZIP", path);
                free(bytes);
                free(path);
                goto done;
            }
            data[opened++] = bytes;
        }
        free(path);
        const RomGame *entry = rom_find(games, count, id);
        id = entry ? entry->parent : NULL;
    }

    status = rom_load(game, bios, archives, opened, rom, error, error_size);
done:
    while (opened) {
        --opened;
        zip_close(&archives[opened]);
        free(data[opened]);
    }
    free(archives);
    free(data);
    return status;
}
