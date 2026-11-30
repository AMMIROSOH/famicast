/* neogeo_headless FOLDER SET FRAMES [BIOS]: run a set from power-on and
 * print the final 68000 PC and frame CRC. NEOGEO_FRAME=PATH writes the last
 * frame as a PPM; with NEOGEO_EVERY=N, every Nth frame as PATH.NNNNN.ppm.
 * NEOGEO_COIN=FRAME inserts a coin and presses start a second later.
 * NEOGEO_RTC="YYYY-MM-DD HH:MM:SS W" (W: 0 for Sunday) sets the calendar, as
 * MAME takes it from the host clock at start.
 * NEOGEO_PCM=PATH writes the sound as raw signed 16-bit little-endian stereo
 * at 8 MHz / 144 (55,555.6 Hz). NEOGEO_YMLOG=PATH writes every YM2610 port
 * write as 10 bytes: the samples made before it (64-bit little-endian), the
 * port and the value.
 * NEOGEO_CODE=PATH writes the fixed P ROM neogeorecomp reads, and
 * NEOGEO_EXECUTED=PATH a byte per address of it, set where the interpreter
 * ran. Built with generated code (neogeo_recompile() in CMakeLists.txt), it
 * runs that code; --diff also runs an interpreter-only machine beside it and
 * compares the two every frame. NEOGEO_STATE_AT=F saves a state at frame F,
 * then loads it and runs from there again: the machine must end the same.
 * NEOGEO_EMBED_OUTPUT=PATH writes the loaded set as C, for EMBED_ROM.
 * NEOGEO_MODE=aes runs the set on an AES with the AES BIOS from aes.zip (the
 * BIOS argument is then one of its options); mvs (the default) as MAME does.
 * NEOGEO_CARD=PATH inserts an AES memory card, read from PATH when it is there
 * (2 KiB), written back at the end; without it no card is in, as in MAME.
 * NEOGEO_CPU_SPEED=PERCENT runs the 68000 faster (100 to 400), as cpu_speed
 * in neogeo.ini. */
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

#ifdef NEOGEO_HAS_RECOMP
extern const NeoRecomp neogeo_recomp_program;
#endif

/* what the two machines of --diff may differ in: where their ROMs are */
static void scrub(NeoMachine *m)
{
    m->cpu.bus = m->audio.bus = NULL;
    memset(m->cpu.abort, 0, sizeof(m->cpu.abort));
    m->program = m->bios = m->audio_bios = m->audio_rom = NULL;
    m->fix = m->fix_bios = m->sprites = m->zoom = NULL;
    m->ym.rom_a = m->ym.rom_b = NULL;
    m->cart.fix = NULL;
    m->recomp = NULL;
    m->executed = NULL;
    m->native_clocks = 0;
    m->ym_trace = NULL;
    m->ym_trace_context = NULL;
}

/* One frame, and with a reference the same frame on it, compared as they go. */
static int frame(NeoMachine *m, NeoMachine *reference)
{
    if (!reference) {
        neogeo_machine_frame(m);
        return 0;
    }
    static NeoMachine actual, expected;
    reference->p1 = m->p1, reference->p2 = m->p2;
    reference->system = m->system, reference->coins = m->coins;
    neogeo_machine_frame(m);
    neogeo_machine_frame(reference);
    actual = *m;
    expected = *reference;
    scrub(&actual);
    scrub(&expected);
    if (memcmp(&actual, &expected, sizeof(actual))) {
        size_t at = 0;
        while (((uint8_t *)&actual)[at] == ((uint8_t *)&expected)[at])
            ++at;
        fprintf(stderr, "lockstep mismatch in frame %u at byte %zu of the machine (PC %06x, interpreter %06x)\n",
                m->frames, at, (unsigned)(m->cpu.pc - 4) & 0xffffff, (unsigned)(reference->cpu.pc - 4) & 0xffffff);
        return -1;
    }
    int16_t sound[2 * NEOGEO_AUDIO_MAX];  /* as main takes the machine's */
    neogeo_take_audio(reference, sound, NEOGEO_AUDIO_MAX);
    return 0;
}

static int write_file(const char *path, const uint8_t *data, size_t size)
{
    FILE *file = fopen(path, "wb");
    if (!file)
        return -1;
    int failed = fwrite(data, 1, size, file) != size;
    return fclose(file) || failed ? -1 : 0;
}

/* one array of NEOGEO_EMBED_CHUNK-byte rows, each a string literal */
static void write_rows(FILE *file, const char *name, const uint8_t *data, size_t length)
{
    fprintf(file, "static const uint8_t %s[][NEOGEO_EMBED_CHUNK + 1] = {\n", name);
    for (size_t i = 0; i < length; i += NEOGEO_EMBED_CHUNK) {
        size_t size = length - i < NEOGEO_EMBED_CHUNK ? length - i : NEOGEO_EMBED_CHUNK;
        char row[4 * NEOGEO_EMBED_CHUNK];
        for (size_t j = 0; j < size; ++j) {
            unsigned byte = data[i + j];
            row[4 * j] = '\\';
            row[4 * j + 1] = (char)('0' + (byte >> 6));
            row[4 * j + 2] = (char)('0' + (byte >> 3 & 7));
            row[4 * j + 3] = (char)('0' + (byte & 7));
        }
        fputc('"', file);
        fwrite(row, 4, size, file);
        fputs("\",\n", file);
    }
    fputs("};\n", file);
}

/* NEOGEO_EMBED_OUTPUT: the loaded set as C (NeoEmbedded), before it is
 * decrypted, in the game's own region layout, and the AES's BIOS. From an MVS
 * run, the AES's default BIOS when aes.zip is in the folder; from an AES run
 * (no neogeo.zip at the build), the MVS BIOS regions are left empty. */
static int write_embedded(const char *path, const RomSet *rom, const char *folder)
{
    FILE *file = fopen(path, "wb");
    if (!file)
        return -1;
    fputs("#include \"machine.h\"\n", file);
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, rom->game->id);
    size_t ignored;
    int aes_run = !rom_region(rom, "fixedbios", &ignored);  /* the AES has no fix-layer BIOS */
    const uint8_t *data[64] = {0};
    for (size_t r = 0; r < game->count && r < 64; ++r) {
        const char *tag = game->regions[r].tag;
        int mvs_bios = !strcmp(tag, "mainbios") || !strcmp(tag, "audiobios") || !strcmp(tag, "fixedbios");
        data[r] = aes_run && mvs_bios ? NULL : rom_region(rom, tag, &ignored);
        char name[32];
        snprintf(name, sizeof name, "region%zu", r);
        if (game->regions[r].size && data[r])
            write_rows(file, name, data[r], game->regions[r].size);
    }
    fputs("static const uint8_t *const regions[] = {\n", file);
    for (size_t r = 0; r < game->count; ++r)
        if (game->regions[r].size && data[r])
            fprintf(file, "(const uint8_t *)&region%zu,\n", r);
        else
            fputs("NULL,\n", file);
    fputs("};\n", file);
    RomSet aes;
    char error[256];
    const RomGame *board = neogeo_aes_bios();
    size_t size = 0;
    const uint8_t *bios = NULL;
    int opened = !aes_run && board && !rom_open(neogeo_games, neogeo_game_count, board, 0, folder, &aes, error, sizeof error);
    if (aes_run)
        bios = rom_region(rom, "mainbios", &size);
    if (opened)
        bios = rom_region(&aes, "mainbios", &size);
    if (bios && size == NEOGEO_AES_BIOS_SIZE)
        write_rows(file, "aes_bios", bios, size);
    fprintf(file, "const NeoEmbedded neogeo_embedded = {\"%s\", regions, %s};\n", game->id,
            bios && size == NEOGEO_AES_BIOS_SIZE ? "(const uint8_t *)aes_bios" : "NULL");
    if (opened)
        rom_unload(&aes);
    int failed = ferror(file);
    return fclose(file) || failed ? -1 : 0;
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
    int diff = argc > 1 && !strcmp(argv[argc - 1], "--diff");
    argc -= diff;
    if (argc != 4 && argc != 5) {
        fprintf(stderr, "Usage: %s ROM_FOLDER SET FRAMES [BIOS] [--diff]\n", argv[0]);
        return 2;
    }
    const RomGame *game = rom_find(neogeo_games, neogeo_game_count, argv[2]);
    if (!game) {
        fprintf(stderr, "%s: not a MAME Neo Geo set\n", argv[2]);
        return 2;
    }
    const char *mode = getenv("NEOGEO_MODE");
    int aes = mode && !strcmp(mode, "aes");
    if (mode && !aes && strcmp(mode, "mvs")) {
        fputs("NEOGEO_MODE: mvs or aes\n", stderr);
        return 2;
    }
    const RomGame *board = aes ? neogeo_aes_bios() : game;  /* whose BIOS options apply */
    unsigned bios = 0;
    for (unsigned i = 0; argc == 5 && i < board->bios_count; ++i)
        if (!strcmp(argv[4], board->bios[i]))
            bios = i + 1;
    if (argc == 5 && !bios) {
        fprintf(stderr, "%s: no BIOS option %s\n", game->id, argv[4]);
        return 2;
    }
    RomSet rom;
    char error[256];
    if (neogeo_open(game, aes, bios, argv[1], &rom, error, sizeof error)) {
        fprintf(stderr, "%s\n", error);
        return 1;
    }
    const char *embed_path = getenv("NEOGEO_EMBED_OUTPUT");
    if (embed_path && write_embedded(embed_path, &rom, argv[1])) {
        perror(embed_path);
        return 1;
    }
    NeoMachine *machine = malloc(sizeof(*machine));
    if (!machine || neogeo_machine_init(machine, &rom)) {
        fprintf(stderr, "%s: could not start the machine\n", game->id);
        return 1;
    }
    const char *speed = getenv("NEOGEO_CPU_SPEED");
    if (speed) {
        char *end;
        long percent = strtol(speed, &end, 10);
        if (*end || percent < 100 || percent > 400) {
            fputs("NEOGEO_CPU_SPEED: a percent from 100 to 400\n", stderr);
            return 2;
        }
        machine->overclock = (uint32_t)percent;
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
    const char *code_path = getenv("NEOGEO_CODE"), *trace_path = getenv("NEOGEO_EXECUTED");
    if (code_path && !machine->code_size) {
        fprintf(stderr, "%s: its cartridge changes the fixed P ROM as it runs; it cannot be recompiled\n", game->id);
        return 1;
    }
    if (code_path && write_file(code_path, machine->program, machine->code_size)) {
        perror(code_path);
        return 1;
    }
    if (trace_path && !(machine->executed = calloc(machine->code_size + 1, 1)))
        return 1;
    NeoMachine *reference = NULL;
    RomSet reference_rom;
#ifdef NEOGEO_HAS_RECOMP
    if (!neogeo_machine_set_recomp(machine, &neogeo_recomp_program)) {
        fprintf(stderr, "%s: the generated code is not this set's\n", game->id);
        return 1;
    }
    if (diff) {  /* a second copy of the set: the cartridge is decrypted in place */
        reference = malloc(sizeof(*reference));
        if (!reference || neogeo_open(game, aes, bios, argv[1], &reference_rom,
                                   error, sizeof error) || neogeo_machine_init(reference, &reference_rom)) {
            fprintf(stderr, "%s: could not start the interpreter for --diff\n", game->id);
            return 1;
        }
        memcpy(reference->rtc.time, machine->rtc.time, sizeof(reference->rtc.time));
        reference->overclock = machine->overclock;
    }
#else
    if (diff) {
        fputs("--diff needs a build with generated code\n", stderr);
        return 2;
    }
#endif
    int mismatch = 0;
    const char *card_path = getenv("NEOGEO_CARD");
    if (card_path && !aes) {
        fputs("NEOGEO_CARD: the memory card is the AES's (NEOGEO_MODE=aes)\n", stderr);
        return 2;
    }
    if (card_path) {
        machine->card_inserted = 1;
        FILE *card = fopen(card_path, "rb");
        if (card) {
            size_t got = fread(machine->card, 1, sizeof(machine->card), card);
            fclose(card);
            if (got != sizeof(machine->card)) {
                fprintf(stderr, "%s: not a 2 KiB memory card\n", card_path);
                return 1;
            }
        }
        if (reference) {  /* --diff: the same card in both */
            reference->card_inserted = 1;
            memcpy(reference->card, machine->card, sizeof(reference->card));
        }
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
    const char *state_env = getenv("NEOGEO_STATE_AT");
    unsigned state_at = state_env ? (unsigned)strtoul(state_env, NULL, 10) : 0, first = 1;
    const char *state_path = "neogeo_headless.state";
    NeoMachine *ended = NULL;
    if (state_at && (reference || state_at >= frames)) {
        fputs("NEOGEO_STATE_AT: a frame before the last, without --diff\n", stderr);
        return 2;
    }
replay:
    for (unsigned f = first; f <= frames && !machine->cpu.halted && !mismatch; ++f) {
        if (coin_at) {
            machine->coins = (uint8_t)(f >= coin_at && f < coin_at + 6 ? 0x1e : 0x1f);
            machine->system = (uint8_t)(f >= coin_at + 60 && f < coin_at + 66 ? 0x0e : 0x0f);
        }
        mismatch = frame(machine, reference);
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
        if (f == state_at && !ended && neogeo_state_save(machine, state_path)) {
            perror(state_path);
            return 1;
        }
    }
    /* NEOGEO_STATE_AT=F: the state saved at frame F, loaded and run to the end again, must
     * end in the same machine */
    if (state_at && !ended) {
        char error[128];
        if (!(ended = malloc(sizeof(*ended))))
            return 1;
        machine->ym_trace = NULL;
        *ended = *machine;
        if (pcm && fclose(pcm)) {  /* the sound and frames are the first run's */
            perror(pcm_path);
            return 1;
        }
        pcm = NULL;
        interval = 0;
        if (neogeo_state_load(machine, state_path, error, sizeof error)) {
            fprintf(stderr, "%s\n", error);
            return 1;
        }
        first = state_at + 1;
        goto replay;
    }
    if (ended) {
        machine->native_clocks = ended->native_clocks = 0;
        int same = !memcmp(machine, ended, sizeof(*ended));
        printf("state at frame %u: %s\n", state_at, same ? "replayed to the same machine" : "MISMATCH");
        remove(state_path);
        if (!same)
            return 1;
        free(ended);
    }
    printf("%s: %u frames, pc %06x, frame %08x%s\n", game->id, machine->frames,
           (unsigned)(machine->cpu.pc - 4) & 0xffffff,
           (unsigned)zip_crc32((const uint8_t *)machine->frame, sizeof(machine->frame)),
           machine->cpu.halted ? ", 68000 halted" : "");
    int failed = path && write_ppm(path, machine->frame);
    if (machine->recomp)
        printf("%llu of %llu clocks in generated code\n",(unsigned long long)machine->native_clocks,
               (unsigned long long)machine->cpu.cycles);
    if (reference) {
        failed |= mismatch || !machine->native_clocks;
        puts(mismatch ? "lockstep failed" : machine->native_clocks ? "lockstep passed" : "lockstep: no generated code ran");
        free(reference);
        rom_unload(&reference_rom);
    }
    if (trace_path && write_file(trace_path, machine->executed, machine->code_size)) {
        perror(trace_path);
        failed = 1;
    }
    if (card_path && write_file(card_path, machine->card, sizeof(machine->card))) {
        perror(card_path);
        failed = 1;
    }
    free(machine->executed);
    if (pcm)
        failed |= fclose(pcm) != 0;
    if (ym_log)
        failed |= fclose(ym_log) != 0;
    free(machine);
    rom_unload(&rom);
    return failed;
}
