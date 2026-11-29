/* A Neo Geo set as an MVS or an AES runs it. The MVS is the set as MAME lists
 * it. The AES is the same cartridge with the AES BIOS from aes.zip: the set's
 * own regions without the MVS BIOS ones (the AES has no fix-layer or Z80 BIOS,
 * and needs no neogeo.zip), and the main BIOS of MAME's aes set. */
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

int neogeo_open(const RomGame *game, int aes, unsigned bios, const char *folder, RomSet *rom,
                char *error, size_t error_size)
{
    if (!aes)
        return rom_open(neogeo_games, neogeo_game_count, game, bios, folder, rom, error, error_size);
    /* shortcut: one AES set at a time, as the window and the runner open one;
     * a second neogeo_open while the first set is loaded reuses these tables */
    static RomRegion regions[MAX_REGIONS], cart_regions[MAX_REGIONS];
    static RomGame cart, combined;
    const RomGame *board = neogeo_aes_bios();
    size_t n = 0;
    for (size_t i = 0; i < game->count && n < MAX_REGIONS - 1; ++i)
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
    size_t bios_index = 0;
    while (bios_index < board->count && strcmp(board->regions[bios_index].tag, "mainbios"))
        ++bios_index;
    uint8_t **data = calloc(n + 1, sizeof(*data));
    if (!data || bios_index == board->count) {
        free(data);
        rom_unload(&cart_set);
        rom_unload(&bios_set);
        snprintf(error, error_size, data ? "aes: no main BIOS region" : "out of memory");
        return -1;
    }
    memcpy(regions, cart_regions, n * sizeof(*regions));
    regions[n] = board->regions[bios_index];
    memcpy(data, cart_set.regions, n * sizeof(*data));
    data[n] = bios_set.regions[bios_index];
    bios_set.regions[bios_index] = NULL;  /* now the combined set's */
    free(cart_set.regions);
    rom_unload(&bios_set);
    combined = *game;
    combined.regions = regions;
    combined.count = n + 1;
    combined.bios = board->bios;
    combined.bios_count = board->bios_count;
    combined.bios_default = board->bios_default;
    *rom = (RomSet){&combined, data};
    return 0;
}
