/* A Neo Geo set: a zip holding a cartridge chip of a game in the table, found
 * by CRC and size (cmake/detect_system.cmake has the same rule). */
#include "detect.h"
#include "roms.h"

#include <string.h>

static int score(const uint8_t *data, size_t size)
{
    Zip archive;
    if (zip_open(&archive, data, size))
        return 0;
    int found = 0;
    for (size_t g = 0; g < neogeo_game_count && !found; ++g) {
        const RomGame *game = &neogeo_games[g];
        for (size_t r = 0; r < game->count && !found; ++r) {
            const RomRegion *region = &game->regions[r];
            if (strncmp(region->tag, "cslot1:", 7))  /* clones may hold only their own sound or sprite chips */
                continue;
            for (size_t i = 0; i < region->count && !found; ++i) {
                const RomLoad *chip = &region->loads[i];
                found = chip->wiring < ROM_FILL &&
                        zip_find_crc(&archive, chip->crc, chip->chip_size) != NULL;
            }
        }
    }
    zip_close(&archive);
    return found ? 100 : 0;
}

const SystemDetector neogeo_detector = {"neogeo", "Neo Geo", ".zip", score};
