/* Neo Geo adapter for the shared SDL frontend: a MAME set ZIP with
 * neogeo.zip (and any parent) beside it, MAME's default BIOS. The backup RAM
 * is kept in SET.nv beside the set. */
#include "machine.h"
#include "system.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static NeoMachine machine;
static RomSet rom;
static int loaded;
static char nv_path[1024];

static void close_game(void)
{
    if (!loaded)
        return;
    if (!SDL_SaveFile(nv_path, machine.sram, sizeof(machine.sram)))
        SDL_Log("%s: %s", nv_path, SDL_GetError());
    rom_unload(&rom);
    loaded = 0;
}

static int open_game(const char *path, const Settings *settings, SysInfo *info, char *error, size_t error_size)
{
    (void)settings;
    if (!path)
        return snprintf(error, error_size, "usage: retrocast SET.zip"), 2;
    const char *base = path;
    for (const char *p = path; *p; ++p)
        if (*p == '/' || *p == '\\')
            base = p + 1;
    size_t length = strlen(base);
    char id[32], folder[1024];
    if (length <= 4 || length - 4 >= sizeof(id) || SDL_strcasecmp(base + length - 4, ".zip"))
        return snprintf(error, error_size, "Expected a named Neo Geo MAME set ZIP"), 1;
    memcpy(id, base, length - 4);
    id[length - 4] = 0;
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, id);
    if (!game)
        return snprintf(error, error_size, "Unknown Neo Geo MAME set: %s", id), 1;
    snprintf(folder, sizeof folder, "%.*s", base > path ? (int)(base - path) : 1, base > path ? path : ".");
    if (rom_open(neogeo_games, neogeo_game_count, game, 0, folder, &rom, error, error_size))
        return 1;
    if (neogeo_machine_init(&machine, &rom)) {
        rom_unload(&rom);
        return snprintf(error, error_size, "%s: could not start the machine. Check neogeo.zip.", id), 1;
    }
    loaded = 1;
    snprintf(nv_path, sizeof nv_path, "%s/%s.nv", folder, id);
    snprintf(info->state_path, sizeof info->state_path, "%s/%s.state", folder, id);
    size_t size = 0;
    void *saved = SDL_LoadFile(nv_path, &size);
    if (saved && size == sizeof(machine.sram))
        memcpy(machine.sram, saved, size);
    SDL_free(saved);
    info->width = info->cols = NEOGEO_WIDTH;
    info->height = info->lines = NEOGEO_HEIGHT;
    info->fps = 12000000.0 / NEOGEO_FRAME_CLOCKS;
    info->aspect = 4.0 / 3 * NEOGEO_HEIGHT / NEOGEO_WIDTH;
    info->sample_rate = 55556;  /* 8 MHz / 144 */
    info->channels = 2;
    info->players = 2;
    snprintf(info->name, sizeof info->name, "%s", game->title);
    snprintf(info->tag, sizeof info->tag, "%.15s", id);
    return 0;
}

/* The reset button: the cartridge stays decrypted, so the machine is not rebuilt. */
static void reset(void) { neogeo_machine_reset(&machine); }

static uint8_t joystick(uint16_t pad)
{
    unsigned held = (pad & PAD_UP ? NEOGEO_UP : 0) | (pad & PAD_DOWN ? NEOGEO_DOWN : 0) |
                    (pad & PAD_LEFT ? NEOGEO_LEFT : 0) | (pad & PAD_RIGHT ? NEOGEO_RIGHT : 0) |
                    (pad & PAD_B ? NEOGEO_A : 0) | (pad & PAD_A ? NEOGEO_B : 0) |
                    (pad & PAD_X ? NEOGEO_C : 0) | (pad & PAD_Y ? NEOGEO_D : 0);
    return (uint8_t)~held;
}

static int frame(const InputFrame *input, uint32_t *rgb, float *samples, int max)
{
    machine.p1 = joystick(input->pad[0]);
    machine.p2 = joystick(input->pad[1]);
    machine.system = 0x0f;
    machine.coins = 0x1f;
    for (int p = 0; p < 2; ++p) {
        if (input->pad[p] & PAD_START)
            machine.system &= (uint8_t)~(p ? NEOGEO_START2 : NEOGEO_START1);
        if (input->pad[p] & PAD_SELECT)  /* the coin, as on the other arcade boards */
            machine.coins &= (uint8_t)~(p ? NEOGEO_COIN2 : NEOGEO_COIN1);
    }
    neogeo_machine_frame(&machine);
    memcpy(rgb, machine.frame, sizeof(machine.frame));
    int16_t sound[2 * NEOGEO_AUDIO_MAX];
    unsigned n = neogeo_take_audio(&machine, sound, max < NEOGEO_AUDIO_MAX ? (unsigned)max : NEOGEO_AUDIO_MAX);
    for (unsigned i = 0; i < 2 * n; ++i)
        samples[i] = sound[i] / 32768.0f;
    return (int)n;
}

static const char *halted(char *text, size_t size)
{
    if (!machine.cpu.halted)
        return NULL;
    snprintf(text, size, "Neo Geo 68000 halted at $%06x", (unsigned)(machine.cpu.pc - 4) & 0xffffff);
    return text;
}

static int setting(const char *key, const char *value) { (void)key; (void)value; return 0; }
/* shortcut: no save states until P8 */
static int save(const char *path) { (void)path; return -1; }
static int load(const char *path, char *error, size_t size)
{
    (void)path;
    snprintf(error, size, "Neo Geo save states are not done yet");
    return -1;
}
static const char *key(int code, char *text, size_t size) { (void)code; (void)text; (void)size; return NULL; }

extern const SystemDetector neogeo_detector;
const System neogeo_system = {&neogeo_detector, "neogeo", "", setting, open_game, reset, frame,
                              halted, save, load, key, close_game};
