/* The window's pause menu (sdl3_main.c): drawn over the paused game at the
 * window's own pixel size, in Roboto (font/, embedded) with stb_truetype.
 * The frontend opens it (Esc), feeds it keys and does what it returns. */
#ifndef CORE_MENU_H
#define CORE_MENU_H

#include <SDL3/SDL.h>

typedef enum { MENU_NONE, MENU_RESUME, MENU_SAVE, MENU_LOAD, MENU_RESET, MENU_QUIT } MenuAction;

typedef struct {
    int open, line;
    const char *heading;  /* the game, at the top */
    char status[160];     /* what the last action did, at the bottom */
} Menu;

/* A key while the menu is open: Up/Down pick, Enter does (the action returned). */
MenuAction menu_key(Menu *m, SDL_Keycode key);
/* Over whatever the renderer holds, before SDL_RenderPresent. */
void menu_draw(Menu *m, SDL_Renderer *ren);
/* Quitting: the font's texture. */
void menu_free(void);

#endif
