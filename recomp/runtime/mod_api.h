/* mod_api.h - what a code mod (plugin.dll in its folder under game/mods) builds against.
 *
 * The game loads an enabled mod's plugin.dll (Linux: plugin.so) at start and calls the one function
 * it must export:
 *
 *     MOD_EXPORT int nsmbw_mod_init(const mod_host *host, mod_self *self);
 *
 * It keeps `host` (valid until the game closes), registers what it needs and returns MOD_OK; any other
 * value turns the mod off for this run. Everything goes through `host`: a mod links nothing of the game.
 *
 * Compatibility: members are only ever added, at the end of mod_host. A mod says in mod.toml which
 * API it needs (api = 1); the game refuses a mod that needs a newer one than it has.
 *
 * This file stands alone (no other header of the port), so a mod's project can carry a copy.
 *
 * Threads: each callback says which thread it runs on. "game" is the thread the game itself runs
 * on; "draw" is the one that draws, which can run at the same time. Don't block either one.
 * A plugin is ordinary native code with everything the player's account can do on the PC. */
#ifndef NSMBW_MOD_API_H
#define NSMBW_MOD_API_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MOD_API_VERSION 1
#define MOD_OK 0
#ifdef _WIN32
#define MOD_EXPORT __declspec(dllexport)
#else
#define MOD_EXPORT __attribute__((visibility("default")))
#endif

typedef struct mod_self mod_self;               /* this mod, to the game: pass it back as it is */

/* ---- a mod's own screen: over the paused game, as the Options menu ---- */
enum {                                          /* the buttons a screen gets, as directions on the screen */
    MOD_UP = 1, MOD_DOWN = 2, MOD_LEFT = 4, MOD_RIGHT = 8,
    MOD_CHOOSE = 16,                            /* 2 / A */
    MOD_BACK = 32,                              /* 1 / B */
    MOD_PLUS = 64, MOD_MINUS = 128
};
typedef struct {
    const char *title;                          /* its row in the Options menu */
    void (*open)(void *user);                   /* game: about to be shown */
    int  (*input)(void *user, uint32_t pressed);/* game: MOD_* just pressed (called about 250 times a second, mostly with 0); 1 = close the screen */
    void (*draw)(void *user, float alpha);      /* draw: alpha 0 to 1 while it fades in */
    void (*close)(void *user);                  /* game: closed, whichever way */
    void *user;
} mod_screen;

/* ---- the mods in game/mods ---- */
enum {
    MOD_IS_ON      = 1,                         /* on the next time the game starts (what mod_set_on changes) */
    MOD_IS_RUNNING = 2,                         /* on now */
    MOD_HAS_FILES  = 4, MOD_HAS_TEXTURES = 8, MOD_HAS_CODE = 16,
    MOD_IS_SELF    = 32,                        /* the mod that asks */
    MOD_CANT_RUN   = 64                         /* `problem` keeps it from running (without this flag it is only a note) */
};
typedef struct {
    uint32_t flags;                             /* MOD_IS_..., MOD_HAS_... */
    const char *id, *name, *version, *authors, *description;   /* "" when mod.toml doesn't say */
    const char *problem;                        /* why it can't run (MOD_CANT_RUN), or what to know about it; "" = fine */
} mod_entry;

typedef struct mod_host {
    uint32_t api;                               /* the game's MOD_API_VERSION */
    uint32_t size;                              /* sizeof(mod_host) in the game */

    /* this mod */
    void (*log)(mod_self *self, const char *fmt, ...);         /* a line in nsmbw_log.txt */
    const char *(*folder)(mod_self *self);                     /* its folder's path */
    const char *(*game_version)(void);

    /* the game */
    uint8_t *(*memory)(uint32_t address);                      /* the game's memory (big-endian) at a Wii address; NULL if there is none */
    void (*on_frame)(mod_self *self, void (*fn)(void *user), void *user);   /* game: every video field (about 60 a second), not while paused */

    /* a screen of its own, opened from the Options menu (F1, or - and + together). `screen` has to stay valid. 1 = added, 0 = no room */
    int (*add_screen)(mod_self *self, const mod_screen *screen);

    /* drawing, only from a screen's draw(): a 640 x 480 picture (on a widescreen window it goes on to the left and right:
       picture_edges), colours 0xRRGGBBAA */
    void  (*picture_edges)(float *left, float *right);
    void  (*rect)(float x, float y, float w, float h, uint32_t rgba);
    void  (*text)(float x, float y, float size, const char *s, uint32_t rgba);   /* the game's font; x, y = top left */
    float (*text_width)(const char *s, float size);
    int   (*load_png)(const char *path, int *w, int *h);       /* an image id, 0 = couldn't */
    void  (*image)(int id, float x, float y, float w, float h, uint32_t tint);   /* (tint 0xFFFFFFFF: as it is) */

    /* managing the mods, only from a screen's callbacks on the game thread. The list is in priority order: where two mods have
       the same file, the first one's is used. Changes count from the next start on, once mods_save has written them */
    void (*mods_scan)(void);                                   /* look in game/mods again; choices not saved yet are kept */
    int  (*mods_count)(void);
    int  (*mods_get)(mod_self *self, int i, mod_entry *out);   /* (its strings are valid until the next mods_scan) 0 = no such mod */
    void (*mods_set_on)(int i, int on);
    int  (*mods_move)(int i, int to);                          /* the mod's new place */
    int  (*mods_changed)(void);                                /* 1 = the choices differ from what is running now */
    int  (*mods_save)(void);                                   /* 1 = written */
    void (*mods_discard)(void);                                /* back to what is saved */
    const char *(*mods_notice)(void);                          /* about this start ("the game closed while starting with these mods, ..."), or "" */
    void (*mods_open_folder)(void);                            /* game/mods in the file manager */
    void (*restart_game)(void);                                /* doesn't return */
} mod_host;

typedef int (*nsmbw_mod_init_fn)(const mod_host *host, mod_self *self);

#ifdef __cplusplus
}
#endif
#endif
