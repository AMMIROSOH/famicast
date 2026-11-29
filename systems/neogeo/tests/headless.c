/* neogeo_headless FOLDER SET FRAMES [BIOS]: run a set from power-on and
 * print the final 68000 PC and frame CRC. NEOGEO_FRAME=PATH writes the last
 * frame as a PPM; with NEOGEO_EVERY=N, every Nth frame as PATH.NNNNN.ppm.
 * NEOGEO_COIN=FRAME inserts a coin and presses start a second later.
 * NEOGEO_RTC="YYYY-MM-DD HH:MM:SS W" (W: 0 for Sunday) sets the calendar, as
 * MAME takes it from the host clock at start.
 * NEOGEO_PCM=PATH writes the sound as raw signed 16-bit little-endian stereo
 * at 8 MHz / 144 (55,555.6 Hz). NEOGEO_YMLOG=PATH writes every YM2610 port
 * write as 10 bytes: the samples made before it (64-bit little-endian), the
 * port and the value. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trace_ym(void *context, uint64_t sample, unsigned port, uint8_t value)
{
    uint8_t record[10];
    for (int i = 0; i < 8; ++i)
        record[i] = (uint8_t)(sample >> (8 * i));
    record[8] = (uint8_t)port;
    record[9] = value;
    fwrite(record, sizeof record, 1, context);
}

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
    const char *rtc = getenv("NEOGEO_RTC");
    if (rtc) {
        unsigned y, mo, d, h, mi, se, w;
        if (sscanf(rtc, "%u-%u-%u %u:%u:%u %u", &y, &mo, &d, &h, &mi, &se, &w) != 7 || mo < 1 || mo > 12 || w > 6) {
            fprintf(stderr, "NEOGEO_RTC: expected \"YYYY-MM-DD HH:MM:SS W\"\n");
            return 2;
        }
        unsigned v[6] = {se, mi, h, d, 0, y % 100};
        for (int i = 0; i < 6; ++i)
            machine->rtc.time[i] = (uint8_t)(v[i] / 10 << 4 | v[i] % 10);
        machine->rtc.time[4] = (uint8_t)(mo << 4 | w);
    }
    unsigned frames = (unsigned)strtoul(argv[3], NULL, 10);
    const char *path = getenv("NEOGEO_FRAME"), *every = getenv("NEOGEO_EVERY"), *coin = getenv("NEOGEO_COIN");
    unsigned interval = every ? (unsigned)strtoul(every, NULL, 10) : 0;
    unsigned coin_at = coin ? (unsigned)strtoul(coin, NULL, 10) : 0;
    const char *pcm_path = getenv("NEOGEO_PCM");
    FILE *pcm = pcm_path ? fopen(pcm_path, "wb") : NULL;
    if (pcm_path && !pcm) {
        perror(pcm_path);
        return 1;
    }
    const char *log_path = getenv("NEOGEO_YMLOG");
    FILE *ym_log = log_path ? fopen(log_path, "wb") : NULL;
    if (ym_log) {
        machine->ym_trace = trace_ym;
        machine->ym_trace_context = ym_log;
    }
    for (unsigned f = 1; f <= frames && !machine->cpu.halted; ++f) {
        if (coin_at) {
            machine->coins = (uint8_t)(f >= coin_at && f < coin_at + 6 ? 0x1e : 0x1f);
            machine->system = (uint8_t)(f >= coin_at + 60 && f < coin_at + 66 ? 0x0e : 0x0f);
        }
        neogeo_machine_frame(machine);
        int16_t sound[2 * NEOGEO_AUDIO_MAX];
        unsigned n = neogeo_take_audio(machine, sound, NEOGEO_AUDIO_MAX);
        for (unsigned i = 0; pcm && i < 2 * n; ++i) {
            uint8_t le[2] = {(uint8_t)sound[i], (uint8_t)((uint16_t)sound[i] >> 8)};
            fwrite(le, 2, 1, pcm);
        }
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
    if (pcm)
        failed |= fclose(pcm) != 0;
    if (ym_log)
        failed |= fclose(ym_log) != 0;
    free(machine);
    rom_unload(&rom);
    return failed;
}
