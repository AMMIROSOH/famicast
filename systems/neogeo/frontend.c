/* Neo Geo adapter for the shared SDL frontend: a MAME set ZIP with
 * neogeo.zip (and any parent) beside it, MAME's default BIOS. The backup RAM
 * is kept in SET.nv beside the set, F2/F4 save states in SET.state. A
 * recompiled game's program may hold its set (EMBED_ROM): then the saves go
 * beside the program, and NAME.misses gets the code the interpreter ran. */
#include "machine.h"
#include "system.h"
#ifdef NEOGEO_HAS_RECOMP
#include "m68k_misses.h"
#endif

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const SettingOption SETTINGS[] = {
    {"bios", "BIOS", NULL, "default",
     "A BIOS option of the set, as MAME names it (unibios40, japan, asia, ...),\n"
     "or default for MAME's (euro). A recompiled game with its set built in keeps\n"
     "the BIOS it was built with (with mode = aes, the AES's default, built in\n"
     "beside it).", 0},
    {"mode", "Console", "mvs=MVS (arcade)|aes=AES (home)", "mvs",
     "mvs = the arcade board, as MAME runs the sets; aes = the home console,\n"
     "with the AES BIOS from aes.zip beside the set (then bios is one of its\n"
     "options: asia, japan, unibios40, ...). The AES has no backup RAM (SET.nv)\n"
     "and keeps its own save states (SET.aes.state). Games save to the memory\n"
     "card, aes.card beside the sets, one card for every game.", 0},
    SETTING_CPU_SPEED,
    {NULL, NULL, NULL, NULL, NULL, 0},
};

static char bios_name[32];
static int aes_mode;
static unsigned cpu_speed = 100;

static NeoMachine machine;
static const RomGame *opened;  /* the game open, its folder and whether built in: the menu's values */
static char opened_folder[1024];
static int opened_embedded;
static RomSet rom;
static int loaded;
static char nv_path[1024], card_path[1024];

static void close_game(void)
{
    if (!loaded)
        return;
    if (*nv_path && !SDL_SaveFile(nv_path, machine.sram, sizeof(machine.sram)))
        SDL_Log("%s: %s", nv_path, SDL_GetError());
    if (*card_path && !SDL_SaveFile(card_path, machine.card, sizeof(machine.card)))
        SDL_Log("%s: %s", card_path, SDL_GetError());
#ifdef NEOGEO_HAS_RECOMP
    if (machine.executed) {  /* the code the interpreter ran, for the next build */
        char path[1024];
        uint32_t words = machine.code_size / 2;
        for (uint32_t i = 0; i < words; ++i)
            machine.executed[i] = machine.executed[2 * i];
        SDL_snprintf(path, sizeof path, "%s%s.misses", SDL_GetBasePath(), APP_NAME);
        if (m68k_misses_save(path, machine.executed, words))
            SDL_Log("%s: cannot write", path);
        free(machine.executed);
        machine.executed = NULL;
    }
#endif
    rom_unload(&rom);
    loaded = 0;
}

static int open_game(const char *path, const Settings *settings, SysInfo *info, char *error, size_t error_size)
{
    (void)settings;
    char id[32], folder[1024];
    int embedded = 0;
#ifdef NEOGEO_EMBEDDED
    if (!path) {  /* the set built in; its saves go beside the program */
        snprintf(id, sizeof id, "%s", neogeo_embedded.id);
        snprintf(folder, sizeof folder, "%s", SDL_GetBasePath());
        embedded = 1;
    }
#endif
    if (!path && !embedded)
        return snprintf(error, error_size, "usage: retrocast SET.zip"), 2;
    if (!embedded) {
        const char *base = path;
        for (const char *p = path; *p; ++p)
            if (*p == '/' || *p == '\\')
                base = p + 1;
        size_t length = strlen(base);
        if (length <= 4 || length - 4 >= sizeof(id) || SDL_strcasecmp(base + length - 4, ".zip"))
            return snprintf(error, error_size, "Expected a named Neo Geo MAME set ZIP"), 1;
        memcpy(id, base, length - 4);
        id[length - 4] = 0;
        snprintf(folder, sizeof folder, "%.*s", base > path ? (int)(base - path) : 1, base > path ? path : ".");
    }
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, id);
    if (!game)
        return snprintf(error, error_size, "Unknown Neo Geo MAME set: %s", id), 1;
    int aes = aes_mode;
    const RomGame *board = aes ? neogeo_aes_bios() : game;  /* whose BIOS options apply */
    unsigned bios = 0;
    for (unsigned i = 0; *bios_name && !embedded && i < board->bios_count; ++i)
        if (!strcmp(bios_name, board->bios[i]))
            bios = i + 1;
    if (*bios_name && !embedded && !bios) {
        size_t at = (size_t)snprintf(error, error_size, "neogeo.ini: bios = %s is not an option of %s. Options:",
                                     bios_name, aes ? "the AES" : id);
        for (unsigned i = 0; i < board->bios_count && at < error_size; ++i)
            at += (size_t)snprintf(error + at, error_size - at, " %s", board->bios[i]);
        return 1;
    }
#ifdef NEOGEO_EMBEDDED
    if (embedded && neogeo_open_embedded_as(&neogeo_embedded, aes, &rom))
        return snprintf(error, error_size, aes && !neogeo_embedded.aes_bios
                        ? "mode = aes: this program was built without aes.zip beside the set" : "out of memory"), 1;
#endif
    if (!embedded && neogeo_open(game, aes, bios, folder, &rom, error, error_size))
        return 1;
    if (neogeo_machine_init(&machine, &rom)) {
        rom_unload(&rom);
        if (embedded && !aes)  /* built from a folder with aes.zip and no neogeo.zip */
            return snprintf(error, error_size, "%s was built for the AES only: set mode = aes in neogeo.ini", id), 1;
        return snprintf(error, error_size, "%s: could not start the machine. Check %s.zip.", id, aes ? "aes" : "neogeo"), 1;
    }
#ifdef NEOGEO_HAS_RECOMP
    extern const NeoRecomp neogeo_recomp_program;
    if (!neogeo_machine_set_recomp(&machine, &neogeo_recomp_program)) {
        rom_unload(&rom);
        return snprintf(error, error_size, "%s: this program was built for another set", id), 1;
    }
    if (settings->record_misses && !(machine.executed = calloc(machine.code_size + 1, 1)))
        SDL_Log("No memory to record the code the interpreter runs");
#endif
    /* the saves beside the set: a path that does not fit would save somewhere else */
    int card_n = snprintf(card_path, sizeof card_path, "%s/aes.card", folder);
    int nv_n = snprintf(nv_path, sizeof nv_path, "%s/%s.nv", folder, id);
    int state_n = snprintf(info->state_path, sizeof info->state_path, "%s/%s%s.state", folder, id, aes ? ".aes" : "");
    if (card_n < 0 || nv_n < 0 || state_n < 0 || (size_t)card_n >= sizeof card_path ||
        (size_t)nv_n >= sizeof nv_path || (size_t)state_n >= sizeof info->state_path) {
        free(machine.executed);
        machine.executed = NULL;
        rom_unload(&rom);
        return snprintf(error, error_size, "%s: the folder's path is too long for its saves", id), 1;
    }
    loaded = 1;
    opened = game, opened_embedded = embedded;
    snprintf(opened_folder, sizeof opened_folder, "%s", folder);
    machine.overclock = cpu_speed;
    if (aes)  /* the AES keeps no SET.nv, the MVS no card */
        nv_path[0] = 0;
    else
        card_path[0] = 0;
    if (aes) {  /* one memory card for every game, as a player's card holds them all */
        machine.card_inserted = 1;
        size_t length = 0;
        void *card = SDL_LoadFile(card_path, &length);
        if (card && length == sizeof(machine.card))
            memcpy(machine.card, card, length);
        SDL_free(card);
    }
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
    if (aes)  /* the title: "Game (set - AES)" */
        snprintf(info->tag, sizeof info->tag, "%.9s - AES", id);
    else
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
    machine.overclock = cpu_speed;  /* the menu may change it */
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

static int setting(const char *key, const char *value)
{
    if (!strcmp(key, "mode") && (!strcmp(value, "mvs") || !strcmp(value, "aes")))
        return aes_mode = !strcmp(value, "aes"), 1;
    if (!strcmp(key, "cpu_speed"))
        return m68k_speed_parse(value, &cpu_speed);
    if (strcmp(key, "bios") || strlen(value) >= sizeof(bios_name))
        return 0;
    snprintf(bios_name, sizeof bios_name, "%s", strcmp(value, "default") ? value : "");
    return 1;
}
static int neogeo_embedded_has_aes(void)
{
#ifdef NEOGEO_EMBEDDED
    return neogeo_embedded.aes_bios != NULL;
#else
    return 0;
#endif
}

/* The menu's values for this game: its BIOS options (the AES's in AES mode),
 * and the consoles whose BIOS is beside the set. */
static const char *choices_now(const char *key, char *buf, size_t size, char *why, size_t why_size)
{
    if (!opened)
        return NULL;
    if (!strcmp(key, "bios")) {
        if (opened_embedded)  /* the set's default option, built in when the program was built; the file's bios is not read */
            return snprintf(why, why_size, "Built into this program with its set"), "default=Built in";
        const RomGame *board = aes_mode ? neogeo_aes_bios() : opened;
        size_t at = (size_t)snprintf(buf, size, "default=Default");
        if (board->bios_default)
            at += (size_t)snprintf(buf + at, size - at, " (%s)", board->bios[board->bios_default - 1]);
        for (unsigned i = 0; i < board->bios_count && at < size; ++i)
            at += (size_t)snprintf(buf + at, size - at, "|%s", board->bios[i]);
        return buf;
    }
    if (!strcmp(key, "mode")) {
        char path[1100];
        snprintf(path, sizeof path, "%s/neogeo.zip", opened_folder);
        int mvs = opened_embedded || SDL_GetPathInfo(path, NULL);
        snprintf(path, sizeof path, "%s/aes.zip", opened_folder);
        int aes = opened_embedded ? neogeo_embedded_has_aes() : SDL_GetPathInfo(path, NULL);
        if (!aes)
            snprintf(why, why_size, opened_embedded ? "Built without aes.zip" : "No aes.zip beside the set");
        else if (!mvs)
            snprintf(why, why_size, "No neogeo.zip beside the set");
        if (!(mvs && aes))  /* one console: the one running */
            return snprintf(buf, size, aes_mode ? "aes=AES (home)" : "mvs=MVS (arcade)"), buf;
        snprintf(buf, size, "mvs=MVS (arcade)|aes=AES (home)");
        return buf;
    }
    return NULL;
}

static int save(const char *path) { return neogeo_state_save(&machine, path); }
static int load(const char *path, char *error, size_t size) { return neogeo_state_load(&machine, path, error, size); }
static const char *key(int code, char *text, size_t size) { (void)code; (void)text; (void)size; return NULL; }

extern const SystemDetector neogeo_detector;
const System neogeo_system = {&neogeo_detector, "neogeo", SETTINGS, setting, open_game, reset, frame,
                              halted, save, load, key, close_game, choices_now};
