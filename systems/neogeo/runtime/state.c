/* Save states: a header, then the machine struct with its pointers cleared
 * (docs/architecture.md, "Save states"), then for kof10th the fix layer it
 * writes into the loaded ROM. */
#include "machine.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

typedef struct {
    char magic[8], game[24];
    uint32_t size, crc;
} StateHeader;

static StateHeader header(const NeoMachine *s)
{
    StateHeader h = {.size = sizeof(NeoMachine)};
    memcpy(h.magic, "NEOGST01", sizeof(h.magic));
    snprintf(h.game, sizeof(h.game), "%s", s->game->id);
    return h;
}

/* What a state does not keep: where the ROMs and the program's hooks are. */
static void clear_pointers(NeoMachine *m)
{
    m->cpu.bus = m->audio.bus = NULL;
    memset(m->cpu.abort, 0, sizeof(m->cpu.abort));
    m->game = NULL;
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

/* the fix layer kof10th rewrites, kept after the machine */
static size_t fix_kept(const NeoMachine *s) { return s->cart.fix ? s->fix_size : 0; }

int neogeo_state_save(const NeoMachine *s, const char *path)
{
    NeoMachine *copy = malloc(sizeof(*copy));
    size_t length = strlen(path) + 32;
    char *temp = malloc(length);
    if (!copy || !temp) {
        free(copy);
        free(temp);
        return -1;
    }
    memcpy(copy, s, sizeof(*copy));
    clear_pointers(copy);
    StateHeader h = header(s);
    h.crc = zip_crc32((const uint8_t *)copy, sizeof(*copy));
#ifdef _WIN32
    unsigned long pid = GetCurrentProcessId();
#else
    unsigned long pid = (unsigned long)getpid();
#endif
    snprintf(temp, length, "%s.%lu.tmp", path, pid);
    FILE *file = fopen(temp, "wb");
    int bad = !file;
    if (file) {  /* written beside it, then moved over it: a failed save keeps the old state */
        bad = fwrite(&h, sizeof(h), 1, file) != 1 || fwrite(copy, sizeof(*copy), 1, file) != 1 ||
              (fix_kept(s) && fwrite(s->cart.fix, fix_kept(s), 1, file) != 1);
        bad |= fclose(file) != 0;
        if (!bad) {
#ifdef _WIN32
            bad = !MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING);
#else
            bad = rename(temp, path) != 0;
#endif
        }
        if (bad)
            remove(temp);
    }
    free(temp);
    free(copy);
    return bad ? -1 : 0;
}

int neogeo_state_load(NeoMachine *s, const char *path, char *error, size_t error_size)
{
    FILE *file = fopen(path, "rb");
    if (!file) {
        snprintf(error, error_size, "Cannot open the Neo Geo state");
        return -1;
    }
    NeoMachine *copy = malloc(sizeof(*copy));
    uint8_t *fix = fix_kept(s) ? malloc(fix_kept(s)) : NULL;
    StateHeader expected = header(s), found;
    int bad = !copy || (fix_kept(s) && !fix) || fread(&found, sizeof(found), 1, file) != 1 ||
              memcmp(found.magic, expected.magic, sizeof(found.magic)) ||
              memcmp(found.game, expected.game, sizeof(found.game)) ||
              found.size != sizeof(*copy) || fread(copy, sizeof(*copy), 1, file) != 1 ||
              (fix && fread(fix, fix_kept(s), 1, file) != 1) ||
              fgetc(file) != EOF || ferror(file) ||
              found.crc != zip_crc32((const uint8_t *)copy, sizeof(*copy)) ||
              copy->sample_count > NEOGEO_AUDIO_MAX || copy->cpu.ipl > 7 || copy->ym.address > 0x1ff ||
              copy->code_size != s->code_size || copy->aes != s->aes;
    fclose(file);
    if (bad) {
        free(copy);
        free(fix);
        snprintf(error, error_size, "The Neo Geo state is damaged or belongs to another set or version");
        return -1;
    }
    copy->cpu.bus = copy->audio.bus = s;
    copy->game = s->game;
    copy->program = s->program, copy->bios = s->bios;
    copy->audio_bios = s->audio_bios, copy->audio_rom = s->audio_rom;
    copy->fix = s->fix, copy->fix_bios = s->fix_bios;
    copy->sprites = s->sprites, copy->zoom = s->zoom;
    copy->ym.rom_a = s->ym.rom_a, copy->ym.rom_b = s->ym.rom_b;
    copy->cart.fix = s->cart.fix;
    copy->recomp = s->recomp;
    copy->executed = s->executed;
    copy->native_clocks = s->native_clocks;
    copy->overclock = s->overclock;  /* a setting, not the machine's state */
    copy->ym_trace = s->ym_trace;
    copy->ym_trace_context = s->ym_trace_context;
    if (fix)
        memcpy(s->cart.fix, fix, fix_kept(s));
    memcpy(s, copy, sizeof(*s));
    free(copy);
    free(fix);
    return 0;
}
