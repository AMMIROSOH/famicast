#include "settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char HEAD[] =
    "# retrocast settings: changed by the menu (Esc) while playing, or edit\n"
    "# this file and restart the game.\n";

const SettingOption settings_options[] = {
    {"scale", "Scale", "fit=Fit|integer=Integer|stretch=Stretch", "fit",
     "How the picture fills the window or screen: fit = as large as possible,\n"
     "aspect ratio kept; integer = whole multiples only, sharpest pixels, may\n"
     "leave a border; stretch = fill everything, aspect ratio not kept.", 1},
    {"tv_frame", "TV frame", "0=Off|1=On", "0", "Show the picture inside a TV-like frame (F10 while playing).", 1},
    {"fullscreen", "Fullscreen", "0=Off|1=On", "0",
     "Start in fullscreen, at the desktop's resolution (F11 or Alt+Enter while playing).", 1},
    {"aspect", "Pixel shape", "tv=As on a TV|square=Square", "tv",
     "tv = pixels the shape the console's screen gave them (NES: 8:7, PAL\n"
     "1.39:1; Game Boy: square); square = square pixels.", 0},
    {"window_scale", "Window size", "1=1x|2=2x|3=3x|4=4x|5=5x|6=6x|7=7x|8=8x", "3",
     "The window's starting size, in multiples of the picture.", 0},
    {NULL, NULL, NULL, NULL, NULL, 0},
};

/* After the system's: only for recompiled games, so not in the menu. */
static const SettingOption TAIL[] = {
    {"record_misses", NULL, "0|1", "1",
     "1 = remember game code that ran in the interpreter because the recompiler\n"
     "had not found it, in <program>.misses next to the program; the next build\n"
     "of this game recompiles it (recompiled games only).", 0},
    {NULL, NULL, NULL, NULL, NULL, 0},
};

/* A list's options as the file has them: the help as comments, the values, the default. */
static void write_options(FILE *f, const SettingOption *o) {
    for (; o && o->key; o++) {
        fprintf(f, "\n# %s: ", o->key);
        for (const char *h = o->help; *h; h++)
            fputs(*h == '\n' ? "\n# " : (char[2]){*h, 0}, f);
        if (o->choices) {  /* the values as the file spells them */
            fputs("\n# values:", f);
            for (const char *c = o->choices; *c;) {
                size_t len = strcspn(c, "|"), eq = strcspn(c, "=");
                fprintf(f, " %.*s", (int)(eq < len ? eq : len), c);
                c += len + (c[len] == '|');
            }
        }
        fprintf(f, "\n%s = %s\n", o->key, o->def);
    }
}

static int write_defaults(const char *path, const SettingOption *sys) {
    FILE *f = fopen(path, "w");
    if (!f) return -1;
    fputs(HEAD, f);
    write_options(f, settings_options);
    write_options(f, sys);
    write_options(f, TAIL);
    return fclose(f) ? -1 : 0;
}

/* A "key = value" line, comments cut: 1 with both filled, else 0. */
static int parse_line(const char *text, char key[32], char val[512]) {
    char line[1024];
    snprintf(line, sizeof line, "%s", text);
    char *hash = strchr(line, '#');
    if (hash) *hash = 0;
    if (sscanf(line, " %31[a-z_0-9] = %511[^\r\n]", key, val) != 2) return 0;
    for (size_t len = strlen(val); len && (val[len - 1] == ' ' || val[len - 1] == '\t');) val[--len] = 0;
    return 1;
}

static const char *default_of(const SettingOption *o, const char *key) {
    for (; o && o->key; o++)
        if (!strcmp(o->key, key)) return o->def;
    return NULL;
}

int settings_value(const char *path, const SettingOption *sys, const char *key, char *out, size_t size) {
    FILE *f = fopen(path, "r");
    char line[1024], k[32], v[512];
    int found = 0;
    while (f && !found && fgets(line, sizeof line, f))
        if (parse_line(line, k, v) && !strcmp(k, key)) found = 1, snprintf(out, size, "%s", v);
    if (f) fclose(f);
    if (found) return 1;
    const char *def = default_of(settings_options, key);
    if (!def) def = default_of(sys, key);
    if (!def) def = default_of(TAIL, key);
    return def ? (snprintf(out, size, "%s", def), 1) : 0;
}

int settings_set(const char *path, const SettingOption *sys, const char *key, const char *value) {
    FILE *in = fopen(path, "r");
    if (!in && (write_defaults(path, sys) || !(in = fopen(path, "r")))) return -1;
    char tmp[1100];
    snprintf(tmp, sizeof tmp, "%s.new", path);
    FILE *out = fopen(tmp, "w");
    if (!out) return fclose(in), -1;
    char line[1024], k[32], v[512];
    int done = 0;
    while (fgets(line, sizeof line, in)) {
        const char *eq = strchr(line, '=');
        if (done || !parse_line(line, k, v) || strcmp(k, key) || !eq) {
            fputs(line, out);
            continue;
        }
        const char *hash = strchr(eq, '#');  /* a comment after the value stays, as spaced */
        if (hash) {
            const char *gap = hash;
            while (gap > eq + 1 && (gap[-1] == ' ' || gap[-1] == '\t')) gap--;
            fprintf(out, "%.*s %s%s", (int)(eq - line + 1), line, value, gap);
        } else {
            fprintf(out, "%.*s %s\n", (int)(eq - line + 1), line, value);
        }
        done = 1;
    }
    if (!done) fprintf(out, "%s = %s\n", key, value);
    fclose(in);
    if (fclose(out)) return remove(tmp), -1;
    remove(path);  /* rename does not replace a file on Windows */
    return rename(tmp, path) ? -1 : 0;
}

int settings_bool(const char *v, int *out) {
    if (!strcmp(v, "1") || !strcmp(v, "on") || !strcmp(v, "yes") || !strcmp(v, "true")) return *out = 1, 1;
    if (!strcmp(v, "0") || !strcmp(v, "off") || !strcmp(v, "no") || !strcmp(v, "false")) return *out = 0, 1;
    return 0;
}

void settings_load(Settings *s, const char *path, const SettingOption *sys,
                   int (*sys_setting)(const char *key, const char *value)) {
    *s = (Settings){.scale = SCALE_FIT, .window_scale = 3, .record_misses = 1, .aspect_tv = 1};
    FILE *f = fopen(path, "r");
    if (!f) {
        write_defaults(path, sys);
        return;
    }
    char line[1024];
    for (int n = 1; fgets(line, sizeof line, f); n++) {
        char key[32], val[512];
        if (!parse_line(line, key, val)) {
            char *hash = strchr(line, '#');
            if (hash) *hash = 0;
            if (strspn(line, " \t\r\n") != strlen(line)) fprintf(stderr, "%s:%d: not 'key = value'\n", path, n);
            continue;
        }
        int ok = 0;
        if (!strcmp(key, "fullscreen")) ok = settings_bool(val, &s->fullscreen);
        else if (!strcmp(key, "tv_frame")) ok = settings_bool(val, &s->tv_frame);
        else if (!strcmp(key, "record_misses")) ok = settings_bool(val, &s->record_misses);
        else if (!strcmp(key, "aspect")) {
            if (!strcmp(val, "tv")) s->aspect_tv = 1, ok = 1;
            else if (!strcmp(val, "square")) s->aspect_tv = 0, ok = 1;
        }
        else if (!strcmp(key, "scale")) {
            static const char *const NAMES[] = {"fit", "integer", "stretch"};
            for (int i = 0; i < 3; i++)
                if (!strcmp(val, NAMES[i])) s->scale = i, ok = 1;
        } else if (!strcmp(key, "window_scale")) {
            int k = atoi(val);
            if (k >= 1 && k <= 8) s->window_scale = k, ok = 1;
        } else {
            ok = sys_setting(key, val);
        }
        if (!ok) fprintf(stderr, "%s:%d: ignored '%s = %s'\n", path, n, key, val);
    }
    fclose(f);
}
