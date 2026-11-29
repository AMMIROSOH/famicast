/* A Neo Geo set as an MVS or an AES runs it. The MVS is the set as MAME lists
 * it. The AES is the same cartridge with the AES BIOS from aes.zip: the set's
 * own regions without the MVS BIOS ones (the AES has no fix-layer or Z80 BIOS,
 * and needs no neogeo.zip), and the main BIOS of MAME's aes set. A set built
 * into the program (EMBED_ROM) carries the AES default BIOS beside its own. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_REGIONS = 32 };

static int mvs_only(const char *tag)
{
    return !strcmp(tag, "mainbios") || !strcmp(tag, "audiobios") || !strcmp(tag, "fixedbios");
}

const RomGame *neogeo_aes_bios(void) { return rom_find(neogeo_games, neogeo_game_count, "aes"); }

/* shortcut: one AES set at a time, as the window and the runner open one;
 * a second AES set while the first is loaded reuses these tables */
static RomRegion regions[MAX_REGIONS];
static RomGame combined;

/* set (consumed) without its MVS BIOS regions, then the AES main BIOS (bios,
 * 128 KiB, now the set's), as game's. */
static int with_aes_bios(const RomGame *game, RomSet *set, uint8_t *bios, RomSet *out)
{
    const RomGame *board = neogeo_aes_bios();
    const RomRegion *bios_region = NULL;
    for (size_t i = 0; board && i < board->count; ++i)
        if (!strcmp(board->regions[i].tag, "mainbios"))
            bios_region = &board->regions[i];
    uint8_t **data = calloc(set->game->count + 1, sizeof(*data));
    if (!data || !bios_region) {
        free(data);
        free(bios);
        rom_unload(set);
        return -1;
    }
    size_t n = 0;
    for (size_t i = 0; i < set->game->count && n < MAX_REGIONS - 1; ++i) {
        if (mvs_only(set->game->regions[i].tag)) {
            free(set->regions[i]);
        } else {
            regions[n] = set->game->regions[i];
            data[n++] = set->regions[i];
        }
    }
    regions[n] = *bios_region;
    data[n++] = bios;
    free(set->regions);
    *set = (RomSet){0};
    combined = *game;
    combined.regions = regions;
    combined.count = n;
    combined.bios = board->bios;
    combined.bios_count = board->bios_count;
    combined.bios_default = board->bios_default;
    *out = (RomSet){&combined, data};
    return 0;
}

int neogeo_open(const RomGame *game, int aes, unsigned bios, const char *folder, RomSet *rom,
                char *error, size_t error_size)
{
    if (!aes)
        return rom_open(neogeo_games, neogeo_game_count, game, bios, folder, rom, error, error_size);
    static RomRegion cart_regions[MAX_REGIONS];
    static RomGame cart;
    const RomGame *board = neogeo_aes_bios();
    size_t n = 0;
    for (size_t i = 0; i < game->count && n < MAX_REGIONS; ++i)
        if (!mvs_only(game->regions[i].tag))
            cart_regions[n++] = game->regions[i];
    cart = *game;
    cart.regions = cart_regions;
    cart.count = n;
    RomSet cart_set, bios_set;
    if (!board || rom_open(neogeo_games, neogeo_game_count, &cart, 0, folder, &cart_set, error, error_size))
        return -1;
    if (rom_open(neogeo_games, neogeo_game_count, board, bios, folder, &bios_set, error, error_size)) {
        rom_unload(&cart_set);
        return -1;
    }
    uint8_t *main_bios = NULL;
    for (size_t i = 0; i < board->count; ++i)
        if (!strcmp(board->regions[i].tag, "mainbios"))
            main_bios = bios_set.regions[i], bios_set.regions[i] = NULL;  /* now the combined set's */
    rom_unload(&bios_set);
    if (with_aes_bios(game, &cart_set, main_bios, rom)) {
        snprintf(error, error_size, "out of memory");
        return -1;
    }
    return 0;
}

int neogeo_open_embedded_as(const NeoEmbedded *embedded, int aes, RomSet *rom)
{
    if (neogeo_open_embedded(embedded, rom))
        return -1;
    if (!aes)
        return 0;
    uint8_t *bios = embedded->aes_bios ? malloc(NEOGEO_AES_BIOS_SIZE) : NULL;
    if (!bios) {
        rom_unload(rom);
        return -1;
    }
    for (size_t at = 0; at < NEOGEO_AES_BIOS_SIZE; at += NEOGEO_EMBED_CHUNK)
        memcpy(bios + at, embedded->aes_bios + at + at / NEOGEO_EMBED_CHUNK, NEOGEO_EMBED_CHUNK);
    RomSet mvs = *rom;
    return with_aes_bios(mvs.game, &mvs, bios, rom);
}
