/* Frontend settings: an INI-style file next to the program
 * (<program>.ini; in retrocast <system>.ini), created with defaults and
 * comments when missing. The settings are tables (SettingOption): the
 * frontend's own (settings_options) and each system's (System.settings);
 * one entry gives the file its comment and default and the window's menu
 * its line. Keys the frontend does not know go to the system
 * (system.h: System.setting). */
#ifndef CORE_SETTINGS_H
#define CORE_SETTINGS_H

#include <stddef.h>

enum { SCALE_FIT, SCALE_INTEGER, SCALE_STRETCH };

typedef struct {
    int fullscreen;    /* 0/1 */
    int scale;         /* SCALE_* */
    int tv_frame;      /* 0/1 */
    int window_scale;  /* starting window size, multiples of the content size */
    int record_misses; /* recompiled games: keep interpreted ROM code in <program>.misses */
    int aspect_tv;     /* 1: pixels as on a TV (the system's aspect); 0: square */
} Settings;

/* One setting. A list ends with a NULL key. */
typedef struct {
    const char *key;
    const char *label;    /* its name in the menu; NULL: only in the file */
    const char *choices;  /* the values as the file spells them, '|' between, each with
                           * an optional "=Name" the menu shows ("0=Off|1=On");
                           * NULL: free text, only in the file */
    const char *def;      /* the default, as the file spells it */
    const char *help;     /* what it does: the file's comment and the menu's description ('\n': a new line in the file) */
    int live;             /* the system's setting() takes it at once; else when the game is opened again */
} SettingOption;

/* The 68000 systems' cpu_speed (cpu/m68k/m68k_cpu.h: m68k_speed). */
#define SETTING_CPU_SPEED                                                                            \
    {"cpu_speed", "CPU speed", "100=100%|150=150%|200=200%|300=300%|400=400%", "100",                 \
     "The 68000's speed in percent of the real one (100 to 400). Above 100, busy\n"                    \
     "scenes slow down less; a game timed to the CPU may then run wrong.", 1}

/* The frontend's own, for the menu's Video tab. */
extern const SettingOption settings_options[];

/* Fills s with defaults, then the values found in path. Writes a commented
 * default file if path does not exist, with the system's own settings (sys)
 * in it. Bad lines are reported on stderr. Every other key is passed to
 * sys_setting (1 = taken). */
void settings_load(Settings *s, const char *path, const SettingOption *sys,
                   int (*sys_setting)(const char *key, const char *value));

/* "1"/"on"/"yes"/"true" or "0"/"off"/"no"/"false" into *out; 0 if neither. */
int settings_bool(const char *value, int *out);

/* A key's value: from the file, else its default (sys: the system's). 1 if found. */
int settings_value(const char *path, const SettingOption *sys, const char *key, char *out, size_t size);

/* Set a key in the file, keeping every other line and comment (a key not in
 * it is added at the end; no file: written with the defaults first). 0 on success. */
int settings_set(const char *path, const SettingOption *sys, const char *key, const char *value);

#endif
