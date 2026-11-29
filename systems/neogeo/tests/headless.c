/* neogeo_headless FOLDER SET FRAMES [BIOS]: run a set from power-on and
 * print the final 68000 PC and frame CRC. NEOGEO_FRAME=PATH writes the last
 * frame as a PPM; with NEOGEO_EVERY=N, every Nth frame as PATH.NNNNN.ppm.
 * NEOGEO_COIN=FRAME inserts a coin and presses start a second later. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int write_ppm(const char *path, const uint32_t *rgb)
{
    FILE *file = fopen(path, "wb");
    if (!file)
        return -1;
    fprintf(file, "P6\n%d %d\n255\n", NEOGEO_WIDTH, NEOGEO_HEIGHT);
    for (int i = 0; i < NEOGEO_WIDTH * NEOGEO_HEIGHT; ++i) {
        uint8_t px[3] = {(uint8_t)(rgb[i] >> 16), (uint8_t)(rgb[i] >> 8), (uint8_t)rgb[i]};
        fwrite(px, 3, 1, file);
    }
    return fclose(file);
}

int main(int argc, char **argv)
{
    if (argc != 4 && argc != 5) {
        fprintf(stderr, "Usage: %s ROM_FOLDER SET FRAMES [BIOS]\n", argv[0]);
        return 2;
    }
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, argv[2]);
    if (!game) {
        fprintf(stderr, "%s: not a MAME Neo Geo set\n", argv[2]);
        return 2;
    }
    unsigned bios = 0;
    for (unsigned i = 0; argc == 5 && i < game->bios_count; ++i)
        if (!strcmp(argv[4], game->bios[i]))
            bios = i + 1;
    if (argc == 5 && !bios) {
        fprintf(stderr, "%s: no BIOS option %s\n", game->id, argv[4]);
        return 2;
    }
    RomSet rom;
    char error[256];
    if (rom_open(neogeo_games, neogeo_game_count, game, bios, argv[1], &rom, error, sizeof error)) {
        fprintf(stderr, "%s\n", error);
        return 1;
    }
    NeoMachine *machine = malloc(sizeof(*machine));
    if (!machine || neogeo_machine_init(machine, &rom)) {
        fprintf(stderr, "%s: could not start the machine\n", game->id);
        return 1;
    }
    unsigned frames = (unsigned)strtoul(argv[3], NULL, 10);
    const char *path = getenv("NEOGEO_FRAME"), *every = getenv("NEOGEO_EVERY"), *coin = getenv("NEOGEO_COIN");
    unsigned interval = every ? (unsigned)strtoul(every, NULL, 10) : 0;
    unsigned coin_at = coin ? (unsigned)strtoul(coin, NULL, 10) : 0;
    for (unsigned f = 1; f <= frames && !machine->cpu.halted; ++f) {
        if (coin_at) {
            machine->coins = (uint8_t)(f >= coin_at && f < coin_at + 6 ? 0x1e : 0x1f);
            machine->system = (uint8_t)(f >= coin_at + 60 && f < coin_at + 66 ? 0x0e : 0x0f);
        }
        neogeo_machine_frame(machine);
        if (path && interval && f % interval == 0) {
            char name[1024];
            snprintf(name, sizeof name, "%s.%05u.ppm", path, f);
            write_ppm(name, machine->frame);
        }
    }
    printf("%s: %u frames, pc %06x, frame %08x%s\n", game->id, machine->frames,
           (unsigned)(machine->cpu.pc - 4) & 0xffffff,
           (unsigned)zip_crc32((const uint8_t *)machine->frame, sizeof(machine->frame)),
           machine->cpu.halted ? ", 68000 halted" : "");
    int failed = path && write_ppm(path, machine->frame);
    free(machine);
    rom_unload(&rom);
    return failed;
}
