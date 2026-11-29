#ifndef CPS2_ROMS_H
#define CPS2_ROMS_H

#include "romset.h"

extern const RomGame cps2_games[];
extern const size_t cps2_game_count;

static inline const RomGame *cps2_find_game(const char *id)
{
    return rom_find(cps2_games, cps2_game_count, id);
}

static inline int cps2_open(const RomGame *game, const char *folder, RomSet *rom,
                            char *error, size_t error_size)
{
    return rom_open(cps2_games, cps2_game_count, game, 0, folder, rom, error, error_size);
}

#endif
