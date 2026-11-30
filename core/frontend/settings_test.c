/* settings_test [DIR]: the settings file from the tables (settings.h), and
 * settings_value and settings_set as the window's menu uses them, on a file
 * in DIR (default: the current one). Exit 1 on a failure. */
#include "settings.h"

#include <stdio.h>
#include <string.h>

static const SettingOption SYS[] = {
    {"region", "Region", "auto=From the ROM|ntsc=NTSC|pal=PAL", "auto", "The console to run as:\nauto = the ROM's.", 0},
    {"bios", NULL, NULL, "default", "A file name.", 0},
    {NULL, NULL, NULL, NULL, NULL, 0},
};

static int taken(const char *key, const char *value) { (void)key, (void)value; return 1; }

static int read_all(const char *path, char *text, size_t size) {
    FILE *f = fopen(path, "r");  /* text: CRLF on Windows */
    if (!f) return -1;
    size_t n = fread(text, 1, size - 1, f);
    text[n] = 0;
    return fclose(f);
}

int main(int argc, char **argv) {
    char path[1024], value[64], text[8192];
    snprintf(path, sizeof path, "%s/settings_test.ini", argc > 1 ? argv[1] : ".");
    remove(path);
    int failures = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); failures++; } } while (0)

    /* no file: the defaults, the frontend's and the system's */
    CHECK(settings_value(path, SYS, "scale", value, sizeof value) && !strcmp(value, "fit"));
    CHECK(settings_value(path, SYS, "region", value, sizeof value) && !strcmp(value, "auto"));
    CHECK(settings_value(path, SYS, "record_misses", value, sizeof value) && !strcmp(value, "1"));
    CHECK(!settings_value(path, SYS, "nothing", value, sizeof value));

    /* settings_load writes the file from the tables: help, values, default */
    Settings s;
    settings_load(&s, path, SYS, taken);
    CHECK(read_all(path, text, sizeof text) == 0);
    CHECK(strstr(text, "\n# region: The console to run as:\n# auto = the ROM's.\n# values: auto ntsc pal\nregion = auto\n"));
    CHECK(strstr(text, "\n# bios: A file name.\nbios = default\n"));  /* free text: no values */
    CHECK(strstr(text, "\nscale = fit\n") && strstr(text, "\nrecord_misses = 1\n"));
    CHECK(strstr(text, "scale = fit") < strstr(text, "region = auto") &&
          strstr(text, "region = auto") < strstr(text, "record_misses = 1"));  /* the frontend's, the system's, the tail */

    /* set: the value replaced, the rest kept */
    CHECK(settings_set(path, SYS, "region", "pal") == 0);
    CHECK(settings_value(path, SYS, "region", value, sizeof value) && !strcmp(value, "pal"));
    CHECK(read_all(path, text, sizeof text) == 0 && strstr(text, "# values: auto ntsc pal\nregion = pal\n"));

    /* a comment after the value stays, with its spacing; a key the file lacks is added */
    FILE *f = fopen(path, "w");
    if (f) fputs("# old\nscale = integer\nregion = auto   # auto or pal\n", f), fclose(f);
    CHECK(settings_set(path, SYS, "region", "ntsc") == 0);
    CHECK(settings_set(path, SYS, "cpu_speed", "150") == 0);
    CHECK(read_all(path, text, sizeof text) == 0 &&
          !strcmp(text, "# old\nscale = integer\nregion = ntsc   # auto or pal\ncpu_speed = 150\n"));
    settings_load(&s, path, SYS, taken);
    CHECK(s.scale == SCALE_INTEGER);

    /* no file: set writes the defaults first */
    remove(path);
    CHECK(settings_set(path, SYS, "tv_frame", "1") == 0);
    CHECK(read_all(path, text, sizeof text) == 0 && strstr(text, "\ntv_frame = 1\n") && strstr(text, "\nregion = auto\n"));

    remove(path);
    if (!failures) puts("settings: all checks passed");
    return failures != 0;
}
