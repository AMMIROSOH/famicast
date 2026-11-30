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

static const struct { const char *label; MenuAction action; } items[] = {
    {"Resume", MENU_RESUME}, {"Save state", MENU_SAVE}, {"Load state", MENU_LOAD},
    {"Reset", MENU_RESET},   {"Quit", MENU_QUIT},
};
enum { ITEMS = sizeof items / sizeof *items };

MenuAction menu_key(Menu *m, SDL_Keycode key) {
    if (key == SDLK_UP) m->line = (m->line + ITEMS - 1) % ITEMS;
    if (key == SDLK_DOWN) m->line = (m->line + 1) % ITEMS;
    if (key == SDLK_RETURN || key == SDLK_KP_ENTER) return items[m->line].action;
    return MENU_NONE;
}

void menu_draw(Menu *m, SDL_Renderer *ren) {
    int w, h;
    if (!SDL_GetCurrentRenderOutputSize(ren, &w, &h)) return;
    const float line = h / 14.0f;  /* a row's height: the menu follows the window */
    font_size(&text, ren, (int)(line * 0.55f));
    font_size(&small, ren, (int)(line * 0.42f));
    const SDL_Color white = {255, 255, 255, 255}, gold = {255, 210, 80, 255}, dim = {150, 155, 170, 255};
    const float pad = line * 0.6f;
    SDL_FRect box = {w * 0.25f, 0, w * 0.5f, line * (ITEMS + 3.4f)};
    box.y = (h - box.h) / 2;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 110);  /* the game dimmed behind */
    SDL_RenderFillRect(ren, NULL);
    SDL_SetRenderDrawColor(ren, 10, 12, 20, 230);
    SDL_RenderFillRect(ren, &box);

    float y = box.y + pad * 0.7f;
    char heading[64];
    SDL_strlcpy(heading, m->heading ? m->heading : "", sizeof heading);  /* long titles: cut */
    draw(&small, ren, box.x + pad, y, heading, dim);
    y += line * 0.9f;
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 40);
    SDL_RenderFillRect(ren, &(SDL_FRect){box.x, y, box.w, 1});
    y += line * 0.35f;
    for (int i = 0; i < ITEMS; i++, y += line) {
        if (i == m->line) {
            SDL_SetRenderDrawColor(ren, 255, 210, 80, 40);
            SDL_RenderFillRect(ren, &(SDL_FRect){box.x + pad * 0.5f, y, box.w - pad, line * 0.9f});
        }
        draw(&text, ren, box.x + pad, y + line * 0.14f, items[i].label, i == m->line ? gold : white);
    }
    draw(&small, ren, box.x + pad, y + line * 0.25f,
         m->status[0] ? m->status : "Up/Down: pick   Enter: do   Esc: back", dim);
}

void menu_free(void) {
    if (text.atlas) SDL_DestroyTexture(text.atlas);
    if (small.atlas) SDL_DestroyTexture(small.atlas);
    text = small = (Font){0};
}
