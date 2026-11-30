/* The pause menu (menu.h). Text: stb_truetype (public domain, vendored)
 * packs the embedded font's 95 ASCII glyphs into one texture at the size the
 * window needs, rebuilt when that changes, so the text is sharp at any size. */
#include "menu.h"

/* stb_truetype on SDL's allocator and maths: no libm, one copy, all static */
#define STBTT_STATIC
#define STBTT_malloc(x, u) ((void)(u), SDL_malloc(x))
#define STBTT_free(x, u) ((void)(u), SDL_free(x))
#define STBTT_assert(x) SDL_assert(x)
#define STBTT_strlen(x) SDL_strlen(x)
#define STBTT_memcpy SDL_memcpy
#define STBTT_memset SDL_memset
#define STBTT_ifloor(x) ((int)SDL_floor(x))
#define STBTT_iceil(x) ((int)SDL_ceil(x))
#define STBTT_sqrt(x) SDL_sqrt(x)
#define STBTT_pow(x, y) SDL_pow(x, y)
#define STBTT_fmod(x, y) SDL_fmod(x, y)
#define STBTT_cos(x) SDL_cos(x)
#define STBTT_acos(x) SDL_acos(x)
#define STBTT_fabs(x) SDL_fabs(x)
#define STB_TRUETYPE_IMPLEMENTATION
#if defined(_MSC_VER)
#pragma warning(push, 0)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif
#include "stb_truetype.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

extern const unsigned char menu_font[];  /* font/Roboto-Menu.ttf, written by CMake */

enum { ATLAS = 1024, FIRST = ' ', GLYPHS = 95 };

typedef struct {
    stbtt_packedchar glyph[GLYPHS];
    SDL_Texture *atlas;
    float ascent;
    int pixels;  /* the size it was packed at; 0: not yet */
} Font;

static Font text, small;

static void font_size(Font *f, SDL_Renderer *ren, int pixels) {
    if (f->pixels == pixels && f->atlas) return;
    static unsigned char alpha[ATLAS * ATLAS];
    static Uint32 argb[ATLAS * ATLAS];
    stbtt_pack_context pack;
    if (!stbtt_PackBegin(&pack, alpha, ATLAS, ATLAS, 0, 1, NULL)) return;
    stbtt_PackSetOversampling(&pack, 2, 1);
    int packed = stbtt_PackFontRange(&pack, menu_font, 0, (float)pixels, FIRST, GLYPHS, f->glyph);
    stbtt_PackEnd(&pack);
    if (!packed) return;  /* too large for the atlas: the last size stays */
    stbtt_fontinfo info;
    int ascent, descent, gap;
    stbtt_InitFont(&info, menu_font, 0);
    stbtt_GetFontVMetrics(&info, &ascent, &descent, &gap);
    f->ascent = ascent * stbtt_ScaleForPixelHeight(&info, (float)pixels);
    for (int i = 0; i < ATLAS * ATLAS; i++) argb[i] = (Uint32)alpha[i] << 24 | 0xffffff;  /* white; alpha = coverage */
    if (!f->atlas) {
        f->atlas = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, ATLAS, ATLAS);
        if (!f->atlas) return;
        SDL_SetTextureBlendMode(f->atlas, SDL_BLENDMODE_BLEND);
    }
    SDL_UpdateTexture(f->atlas, NULL, argb, ATLAS * 4);
    f->pixels = pixels;
}

static void draw(Font *f, SDL_Renderer *ren, float x, float y, const char *s, SDL_Color c) {
    if (!f->atlas) return;
    SDL_SetTextureColorMod(f->atlas, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(f->atlas, c.a);
    y += f->ascent;  /* stb's y is the baseline */
    for (; *s; s++) {
        if (*s < FIRST || *s >= FIRST + GLYPHS) continue;
        stbtt_aligned_quad q;
        stbtt_GetPackedQuad(f->glyph, ATLAS, ATLAS, *s - FIRST, &x, &y, &q, 0);
        SDL_FRect src = {q.s0 * ATLAS, q.t0 * ATLAS, (q.s1 - q.s0) * ATLAS, (q.t1 - q.t0) * ATLAS};
        SDL_RenderTexture(ren, f->atlas, &src, &(SDL_FRect){q.x0, q.y0, q.x1 - q.x0, q.y1 - q.y0});
    }
}


static float width_of(Font *f, const char *s) {
    float x = 0, y = 0;
    stbtt_aligned_quad q;
    for (; *s; s++)
        if (*s >= FIRST && *s < FIRST + GLYPHS) stbtt_GetPackedQuad(f->glyph, ATLAS, ATLAS, *s - FIRST, &x, &y, &q, 0);
    return x;
}


/* text in lines no wider than width (words kept whole; the help's '\n' are
 * the file's line breaks, so a space here), at most max lines. */
static void draw_wrapped(Font *f, SDL_Renderer *ren, float x, float y, float width, float step, int max,
                         const char *s, SDL_Color c) {
    char line[256] = "", word[64];
    int n = 0;
    while (*s && n < max) {
        size_t len = 0;
        while (*s == ' ' || *s == '\n') s++;
        while (s[len] && s[len] != ' ' && s[len] != '\n' && len < sizeof word - 1) len++;
        if (!len) break;
        SDL_snprintf(word, sizeof word, "%.*s", (int)len, s);
        char next[256];
        SDL_snprintf(next, sizeof next, "%s%s%s", line, *line ? " " : "", word);
        if (*line && width_of(f, next) > width) {  /* this word starts the next line */
            draw(f, ren, x, y + n++ * step, line, c);
            SDL_strlcpy(line, word, sizeof line);
        } else {
            SDL_strlcpy(line, next, sizeof line);
        }
        s += len;
        if (!*s || n == max) break;
    }
    if (*line && n < max) draw(f, ren, x, y + n * step, line, c);
}

static const struct { const char *label; MenuAction action; } actions[] = {
    {"Resume", MENU_RESUME}, {"Save state", MENU_SAVE}, {"Load state", MENU_LOAD},
    {"Reset", MENU_RESET},   {"Quit", MENU_QUIT},
};
enum { ACTIONS = sizeof actions / sizeof *actions };

/* Tabs: 0 the game's actions; then the lists with something to show: the
 * system's (list 0), the window's (list 1). */
static int list_of(const Menu *m, int tab) {
    if (tab == 0) return -1;
    return tab == 1 && m->count[0] ? 0 : 1;
}
static int tab_count(const Menu *m) { return m->count[0] ? 3 : 2; }
static const SettingOption *table_of(const Menu *m, int list) { return list == 0 ? m->system : settings_options; }
static const char *tab_name(const Menu *m, int tab) {
    return tab == 0 ? "Game" : list_of(m, tab) == 0 ? m->system_name : "Video";
}
static int rows_in(const Menu *m, int tab) { return tab == 0 ? ACTIONS : m->count[list_of(m, tab)]; }
static const SettingOption *option_at(const Menu *m, int list, int row) { return &table_of(m, list)[m->index[list][row]]; }

/* Characters before c (or the end). */
static size_t until(const char *s, char c) {
    size_t n = 0;
    while (s[n] && s[n] != c) n++;
    return n;
}

/* The n-th of a choices string ("a=Name|b|..."): its value and its name. 0 past the end. */
static int choice(const char *choices, int n, char *value, size_t vsize, char *name, size_t nsize) {
    for (int i = 0; *choices; i++) {
        size_t len = until(choices, '|');
        if (i == n) {
            size_t eq = until(choices, '=');
            size_t vlen = eq < len ? eq : len;
            SDL_snprintf(value, vsize, "%.*s", (int)vlen, choices);
            if (eq < len) SDL_snprintf(name, nsize, "%.*s", (int)(len - eq - 1), choices + eq + 1);
            else SDL_snprintf(name, nsize, "%.*s", (int)vlen, choices);
            return 1;
        }
        choices += len + (choices[len] == '|');
    }
    return 0;
}

/* The same setting? "on" and "1" are (settings_bool). */
static int same(const char *a, const char *b) {
    int x, y;
    return !SDL_strcmp(a, b) || (settings_bool(a, &x) && settings_bool(b, &y) && x == y);
}

static int index_of(const char *choices, const char *current) {
    char value[MENU_VALUE], name[64];
    for (int i = 0; choice(choices, i, value, sizeof value, name, sizeof name); i++)
        if (same(value, current)) return i;
    return -1;
}

/* A row's values now: the system's for this game and its files (choices_now),
 * else the table's. "": none now (why says why). NULL: the setting has none. */
static const char *values_now(Menu *m, int list, int row, const SettingOption *o) {
    char *buf = m->now[list][row], *why = m->why[list][row];
    why[0] = 0;
    const char *now = list == 0 && m->choices_now ? m->choices_now(o->key, buf, MENU_CHOICES, why, MENU_WHY) : NULL;
    if (now && now != buf) SDL_strlcpy(buf, now, MENU_CHOICES);
    if (!now && o->choices) SDL_strlcpy(buf, o->choices, MENU_CHOICES);
    return now || o->choices ? buf : NULL;
}

void menu_refresh(Menu *m) {
    for (int list = 0; list < 2; list++)
        for (int row = 0; row < m->count[list]; row++) values_now(m, list, row, option_at(m, list, row));
}

void menu_show(Menu *m) {
    m->open = 1, m->tab = 0, m->status[0] = 0;
    m->line[0] = 0;
    for (int list = 0; list < 2; list++) {  /* the settings with a menu line, and their values in the file */
        const SettingOption *o = table_of(m, list);
        m->count[list] = 0;
        for (int i = 0; o && o[i].key && m->count[list] < MENU_OPTIONS; i++) {
            if (!o[i].label) continue;
            int row = m->count[list];
            m->index[list][row] = i;
            if (!values_now(m, list, row, &o[i])) continue;  /* free text only: the file's */
            m->count[list]++;
            if (!settings_value(m->ini, m->system, o[i].key, m->value[list][row], MENU_VALUE)) m->value[list][row][0] = 0;
        }
    }
}

MenuAction menu_key(Menu *m, SDL_Keycode key) {
    const int tabs = tab_count(m);
    if (key == SDLK_Q || key == SDLK_PAGEUP) m->tab = (m->tab + tabs - 1) % tabs, m->status[0] = 0;
    if (key == SDLK_E || key == SDLK_PAGEDOWN || key == SDLK_TAB) m->tab = (m->tab + 1) % tabs, m->status[0] = 0;
    const int rows = rows_in(m, m->tab);
    int *line = &m->line[m->tab];
    if (*line >= rows) *line = 0;
    if (key == SDLK_UP) *line = (*line + rows - 1) % rows;
    if (key == SDLK_DOWN) *line = (*line + 1) % rows;
    const int list = list_of(m, m->tab);
    if (list < 0) return key == SDLK_RETURN || key == SDLK_KP_ENTER ? actions[*line].action : MENU_NONE;
    if (key != SDLK_LEFT && key != SDLK_RIGHT && key != SDLK_RETURN && key != SDLK_KP_ENTER) return MENU_NONE;

    /* the next or the last value, written to the file */
    const SettingOption *o = option_at(m, list, *line);
    const char *choices = m->now[list][*line];
    char *current = m->value[list][*line], value[MENU_VALUE], name[64];
    int count = 0;
    while (choice(choices, count, value, sizeof value, name, sizeof name)) count++;
    if (count < 2) {  /* nothing to choose from now: why */
        SDL_snprintf(m->status, sizeof m->status, "%s: %s", o->label, m->why[list][*line][0] ? m->why[list][*line] : "no other value now");
        return MENU_NONE;
    }
    int at = index_of(choices, current);
    at = at < 0 ? 0 : (at + (key == SDLK_LEFT ? count - 1 : 1)) % count;
    choice(choices, at, value, sizeof value, name, sizeof name);
    if (settings_set(m->ini, m->system, o->key, value)) {
        SDL_snprintf(m->status, sizeof m->status, "Could not write %s", m->ini);
        return MENU_NONE;
    }
    SDL_strlcpy(current, value, MENU_VALUE);
    m->changed = o;
    SDL_strlcpy(m->changed_value, value, sizeof m->changed_value);
    SDL_snprintf(m->status, sizeof m->status, o->live ? "%s: %s" : "%s: %s, when the game is opened again", o->label, name);
    return MENU_SET;
}

void menu_draw(Menu *m, SDL_Renderer *ren) {
    int w, h;
    if (!SDL_GetCurrentRenderOutputSize(ren, &w, &h)) return;
    const float lh = h / 16.0f;  /* a row: the menu follows the window */
    font_size(&text, ren, (int)(lh * 0.55f));
    font_size(&small, ren, (int)(lh * 0.42f));
    const SDL_Color white = {255, 255, 255, 255}, gold = {255, 210, 80, 255}, dim = {150, 155, 170, 255};
    const float pad = lh * 0.6f;
    const int list = list_of(m, m->tab);
    /* a wide window: the picked setting's help in a panel on the right; else under the list */
    const int side = list >= 0 && w > h * 1.25f;
    const float margin = side ? 0.08f : w < h ? 0.04f : 0.15f;  /* a narrow window: nearly all of it */
    SDL_FRect box = {w * margin, h * 0.1f, w * (1 - 2 * margin), h * 0.8f};
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 110);  /* the game dimmed behind */
    SDL_RenderFillRect(ren, NULL);
    SDL_SetRenderDrawColor(ren, 10, 12, 20, 230);
    SDL_RenderFillRect(ren, &box);

    /* the game, then the tabs: Q < ... > E */
    float y = box.y + pad * 0.5f;
    char heading[80];
    SDL_strlcpy(heading, m->heading ? m->heading : "", sizeof heading);
    draw(&small, ren, box.x + pad, y, heading, dim);
    y += lh * 0.7f;
    /* too wide for the box: the small font; still too wide: only the picked tab */
    const float room = box.w - pad * 2 - lh * 1.4f, gap = lh * 0.7f;
    float wide = 0;
    for (int t = 0; t < tab_count(m); t++) wide += width_of(&text, tab_name(m, t)) + gap;
    Font *tf = wide - gap <= room ? &text : &small;
    if (tf == &small) {
        wide = 0;
        for (int t = 0; t < tab_count(m); t++) wide += width_of(&small, tab_name(m, t)) + gap;
    }
    const int only = wide - gap > room;
    float x = box.x + pad;
    draw(&small, ren, x, y + lh * 0.08f, "Q", dim);
    x += gap;
    for (int t = 0; t < tab_count(m); t++) {
        if (only && t != m->tab) continue;
        const char *name = tab_name(m, t);
        float tw = width_of(tf, name);
        draw(tf, ren, x, y + (tf == &small ? lh * 0.08f : 0), name, t == m->tab ? gold : dim);
        if (t == m->tab) {
            SDL_SetRenderDrawColor(ren, 255, 210, 80, 255);
            SDL_RenderFillRect(ren, &(SDL_FRect){x, y + lh * 0.72f, tw, SDL_max(1.0f, lh * 0.05f)});
        }
        x += tw + gap;
    }
    draw(&small, ren, x, y + lh * 0.08f, "E", dim);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 40);
    SDL_RenderFillRect(ren, &(SDL_FRect){box.x, y + lh * 0.95f, box.w, 1});

    /* the rows: as many as fit, scrolled to keep the picked one in view */
    const int count = rows_in(m, m->tab);
    int *line = &m->line[m->tab], *top = &m->top[m->tab];
    if (*line >= count) *line = 0;
    const float first = y + lh * 1.3f, bottom = box.y + box.h - lh * 1.1f;
    const float help_h = list >= 0 && !side ? lh * 1.7f : 0;  /* under the list: two lines of help */
    const int rows = SDL_max(1, (int)((bottom - help_h - first) / lh));
    if (*line < *top) *top = *line;
    if (*line >= *top + rows) *top = *line - rows + 1;
    if (*top > count - rows) *top = SDL_max(0, count - rows);
    const float list_w = (side ? box.w * 0.58f : box.w) - pad * 2 - lh * 0.3f;
    for (int i = *top; i < count && i < *top + rows; i++) {
        const float ry = first + (i - *top) * lh, ty = ry + lh * 0.14f;
        if (i == *line) {
            SDL_SetRenderDrawColor(ren, 255, 210, 80, 40);
            SDL_RenderFillRect(ren, &(SDL_FRect){box.x + pad * 0.5f, ry, list_w + pad * 0.5f, lh * 0.9f});
        }
        const SDL_Color c = i == *line ? gold : white;
        if (list < 0) {
            draw(&text, ren, box.x + pad, ty, actions[i].label, c);
            continue;
        }
        const SettingOption *o = option_at(m, list, i);
        const char *choices = m->now[list][i];
        char value[MENU_VALUE], name[64], shown[80];
        const int fixed = !choice(choices, 1, value, sizeof value, name, sizeof name);  /* one value or none: dimmed */
        const SDL_Color c2 = fixed ? dim : c;
        draw(&text, ren, box.x + pad, ty, o->label, c2);
        const char *current = m->value[list][i];
        int at = fixed && choice(choices, 0, value, sizeof value, name, sizeof name) ? 0 : index_of(choices, current);
        if (at >= 0) choice(choices, at, value, sizeof value, name, sizeof name);  /* one value: that one, whatever the file says */
        else SDL_strlcpy(name, current, sizeof name);  /* a value only the file has: as written */
        SDL_snprintf(shown, sizeof shown, i == *line && !fixed ? "<  %s  >" : "%s", name);
        const float room = list_w - width_of(&text, o->label) - lh * 0.5f;  /* no room beside the label: smaller */
        Font *vf = width_of(&text, shown) <= room ? &text : &small;
        draw(vf, ren, box.x + pad + list_w - width_of(vf, shown), ty + (vf == &small ? lh * 0.08f : 0), shown, c2);
    }
    if (count > rows) {  /* the scroll bar */
        const float bx = box.x + pad + list_w + lh * 0.25f, track = rows * lh;
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 30);
        SDL_RenderFillRect(ren, &(SDL_FRect){bx, first, SDL_max(2.0f, lh * 0.08f), track});
        SDL_SetRenderDrawColor(ren, 255, 210, 80, 200);
        SDL_RenderFillRect(ren, &(SDL_FRect){bx, first + track * *top / count, SDL_max(2.0f, lh * 0.08f), track * rows / count});
    }
    if (list >= 0 && count) {  /* what the picked setting does, and why it can't change now */
        const SettingOption *o = option_at(m, list, *line);
        char help[1024];
        const char *why = m->why[list][*line];
        SDL_snprintf(help, sizeof help, "%s%s%s", why, *why ? ". " : "", o->help);
        const float step = lh * 0.55f;
        if (side) {
            const float px = box.x + pad + list_w + lh * 0.9f;
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 25);
            SDL_RenderFillRect(ren, &(SDL_FRect){px - lh * 0.4f, first, 1, bottom - first});
            draw(&text, ren, px, first + lh * 0.14f, o->label, white);
            draw_wrapped(&small, ren, px, first + lh * 1.1f, box.x + box.w - pad - px, step,
                         (int)((bottom - first - lh * 1.1f) / step), help, dim);
        } else {
            const float under = first + SDL_min(count, rows) * lh + lh * 0.3f;  /* the space the list leaves */
            draw_wrapped(&small, ren, box.x + pad, under, box.w - pad * 2, step, (int)((bottom - under) / step), help, dim);
        }
    }
    const char *help = m->status[0] ? m->status
                       : list >= 0 ? "Up/Down: pick   Left/Right: change   Q/E: tab   Esc: back"
                                   : "Up/Down: pick   Enter: do   Q/E: tab   Esc: back";
    draw(&small, ren, box.x + pad, box.y + box.h - lh * 0.8f, help, m->status[0] ? gold : dim);
}

void menu_free(void) {
    if (text.atlas) SDL_DestroyTexture(text.atlas);
    if (small.atlas) SDL_DestroyTexture(small.atlas);
    text = small = (Font){0};
}
