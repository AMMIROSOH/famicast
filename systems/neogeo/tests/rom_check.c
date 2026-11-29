/* neogeo_rom_check FOLDER SET [BIOS]: load a catalog set with the BIOS from
 * neogeo.zip and print each region's size and CRC. BIOS is a MAME option
 * name such as euro or unibios40; the set's default is used without one. */
#include "roms.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc != 3 && argc != 4) {
        fprintf(stderr, "Usage: %s ROM_FOLDER SET [BIOS]\n", argv[0]);
        return 2;
    }
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, argv[2]);
    if (!game) {
        fprintf(stderr, "%s: not a MAME Neo Geo set\n", argv[2]);
        return 2;
    }
    unsigned bios = 0;
    if (argc == 4) {
        for (unsigned i = 0; i < game->bios_count && !bios; ++i)
            if (!strcmp(argv[3], game->bios[i]))
                bios = i + 1;
        if (!bios) {
            fprintf(stderr, "%s: no BIOS option %s\n", game->id, argv[3]);
            return 2;
        }
    }
    RomSet rom;
    char error[256];
    if (rom_open(neogeo_games, neogeo_game_count, game, bios, argv[1], &rom, error, sizeof error)) {
        fprintf(stderr, "%s\n", error);
        return 1;
    }
    printf("%s: %s, BIOS %s\n", game->id, game->title,
           game->bios_count ? game->bios[(bios ? bios : game->bios_default) - 1] : "none");
    for (size_t r = 0; r < game->count; ++r)
        printf("  %-22s %8u bytes  CRC %08x\n", game->regions[r].tag, (unsigned)game->regions[r].size,
               (unsigned)zip_crc32(rom.regions[r], game->regions[r].size));
    rom_unload(&rom);
    return 0;
}
