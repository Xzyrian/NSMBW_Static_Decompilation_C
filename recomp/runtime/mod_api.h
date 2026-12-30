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
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define MOD_API_VERSION 10                      /* 2: hooks, 3: share, 4: for a mod updater, 5: filters, 6: with a palette, 7: MOD_PIXEL, 8: overlays, mouse, keys, 9: sessions, keep_state, 10: two worlds */
#define MOD_OK 0                                /* what nsmbw_mod_init returns: all is well, */
#define MOD_TOO_NEW 1                           /* the game is too old for this mod (host->size), or a number of the mod's own */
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

/* ---- hooks (API 2): a mod's function in the place of a game function ----
 * The hook gets the call the game makes: it can look at and change the arguments, run the original
 * (host->original) or not, and change the result. So code before the original, after it and instead
 * of it are all the same thing. With several mods on one function, the first one in the order runs
 * first, and its host->original runs the next one's.
 * Integer and pointer arguments count from 0 (a method's object is argument 0), floats separately
 * from 0. Pointers are Wii addresses: host->memory. */
typedef struct mod_call mod_call;
typedef void (*mod_hook_fn)(void *user, mod_call *call);       /* game */

#define MOD_PIXEL(size) (-(int)((size) * 100 + 0.5))   /* API 7: a filter's pixel size that isn't whole, as MOD_PIXEL(2.5). The internal
                                                           resolution goes up to one where such pixels are all the same size: 2x, 4x ... for 2.5 */
typedef struct mod_filter {
    int pixel;                                  /* the size of its pixels, in the game's own (the picture is 640 x 480): 2-16, or MOD_PIXEL */
    uint8_t dark[3], light[3];                  /* red, green, blue: black becomes dark, white light, the rest lies in between */
    uint8_t strength;                           /* how much of that: 0 the model's own colours, 255 only these */
} mod_filter;

typedef struct mod_palette {
    int pixel;                                  /* as above */
    uint8_t weight[3];                          /* how much red, green and blue count for a pixel's brightness: 77, 150, 29 is as the eye
                                                   sees it. (white is always 255) */
    uint8_t count;                              /* tones: 1-8, */
    struct { uint8_t from, color[3]; } tone[8]; /* from dark to light: the brightness it starts at (the first: 0), red, green, blue */
} mod_palette;

/* ---- the mouse (API 8) ---- */
enum { MOD_MOUSE_LEFT = 1, MOD_MOUSE_RIGHT = 2, MOD_MOUSE_MIDDLE = 4 };
typedef struct mod_mouse {
    float x, y;                                 /* on the 640 x 480 picture (picture_edges: a widescreen one goes on to the sides) */
    int inside;                                 /* it is over the picture, and the game's window is in front */
    uint32_t down;                              /* MOD_MOUSE_... held now */
    uint32_t pressed;                           /* ... pressed since this mod's last look, however short */
    int wheel;                                  /* notches turned since this mod's last look: up is positive */
} mod_mouse;

/* ---- a session (API 9): a mod runs the game field by field, as online play needs ----
 * While one runs, the game depends on nothing of this PC but the buttons the mod gives it: with the same exe, the same
 * mods, the same files in the NAND and the same buttons, two PCs' games stay the same to the last byte.
 * At the start of every video field (60 a second; 50 on a PAL disc) the game calls field(). It answers with one of
 * MOD_FIELD_...; the game does it once field() has returned:
 *   RUN     run this field with the buttons in `pads`. With `again` 1 it ran before: it is not shown and not heard
 *   UNSEEN  the same, not shown and as fast as it goes: to catch up
 *   BACK    go back to the start of field *back (one of the last 48) and call field() for it again, and for those after it
 *   WAIT    not yet: called again in a millisecond, the picture stands still. The game doesn't catch up on it: a short WAIT now and
 *           then keeps two PCs in step
 *   TAKE    take a whole state of the game (117 MB; state_data): called again after it. Now and then it can't be taken in
 *           this field, then state_data gives NULL: run it and try the next one
 *   LOAD    go on from the state that was given to state_set or taken: called again, with that state's field number.
 *           The files in the NAND aren't in it: copy the `nand` folder at the field of the TAKE and give both to who joins
 * WARNING: a whole state has the game's stacks in it. Who sends one can run any code on the PC that loads it. Only load one from
 * someone the player chose to play with, and tell the player. When everyone starts at the same place none is needed,
 * if all of session_print is the same. */
#define MOD_PADS 16                              /* (the game itself has 4 players: pads 0-3) */
typedef struct mod_pad {
    uint32_t buttons;                           /* as local_buttons gives them */
    int connected;                              /* there is such a player */
    int local;                                  /* 1 + the player on this PC who has it (for the rumble), 0 = someone elsewhere. Not the game's business:
                                                   it may be another number on every PC */
} mod_pad;
enum { MOD_FIELD_RUN, MOD_FIELD_UNSEEN, MOD_FIELD_BACK, MOD_FIELD_WAIT, MOD_FIELD_TAKE, MOD_FIELD_LOAD };
enum { MOD_SESSION_ON = 1, MOD_SESSION_AGAIN = 2 };     /* session_state */
typedef struct mod_session {
    uint32_t size;                              /* sizeof(mod_session) */
    void *user;
    int  (*field)(void *user, uint32_t field, int again, mod_pad *pads, int count, uint32_t *back);
    void (*ended)(void *user);                  /* may be NULL: it is over, or couldn't start */
    const char *nand;                           /* the folder with the Wii's files (the saves) to play with; NULL = the player's own.
                                                   Everyone's must be the same: as a rule a copy of the host's */
    uint32_t clock;                             /* what the Wii's clock says, in seconds since 2000; 0 = some fixed time */
    int aspect;                                 /* the picture's shape is part of what the game computes: 0 = this PC's setting (a whole state brings its
                                                   sender's), 1 = 16:9, 2 = 4:3. The same for everyone */
} mod_session;
typedef struct mod_print { const char *id, *version; uint64_t hash; } mod_print;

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

    /* API 2. Game functions: names as in the port's config/symbols.txt (and config/d_...NP/symbols.txt) */
    uint32_t (*find)(const char *name);                        /* a function's address, 0 = none of that name */
    int      (*hook)(mod_self *self, uint32_t function, mod_hook_fn fn, void *user);   /* only from nsmbw_mod_init; 1 = hooked */
    void     (*original)(mod_call *call);                      /* the next hook, or the game's own function */
    uint32_t (*arg)(mod_call *call, int i);        void (*set_arg)(mod_call *call, int i, uint32_t v);     /* 0-7 */
    float    (*arg_f)(mod_call *call, int i);      void (*set_arg_f)(mod_call *call, int i, float v);      /* 0-7 */
    uint32_t (*result)(mod_call *call);            void (*set_result)(mod_call *call, uint32_t v);         /* after original, or instead of it */
    float    (*result_f)(mod_call *call);          void (*set_result_f)(mod_call *call, float v);
    /* call a game function from a hook: n arguments (0-8), its integer result. The hooked call's arguments stay as they are */
    uint32_t (*call)(mod_call *call, uint32_t function, int n, const uint32_t *args);

    /* API 3. Mods for other mods: a mod shares something under a name both know ("powerup/1"), another
     * one goes through everything shared under it, in the mods' order: shared(name, 0), (name, 1) ... until NULL.
     * What it points to stays the sharing mod's. Mods start one after the other, so look from
     * on_frame or a hook on, not in nsmbw_mod_init */
    int         (*share)(mod_self *self, const char *name, const void *what);        /* only from nsmbw_mod_init; 1 = shared */
    const void *(*shared)(const char *name, int i);

    /* API 4. For a mod updater. i as for mods_get */
    int         (*mods_value)(int i, const char *key, char *out, int cap);   /* a text from the mod's mod.toml, such as "source"; 1 = there is one */
    const char *(*mods_folder)(int i);                         /* its folder's name in game/mods, "" for a mod that is a single file */
    const char *(*mods_dir)(void);                             /* game/mods. A new version goes to <mods_dir>/.new/<folder>, whole, and then an
                                                                  empty file <mods_dir>/.new/<folder>.ready: it takes the mod's place at the next
                                                                  start, before anything is loaded; the version before it stays in .old */

    /* API 5. A filter over some of the game's 3D models: big pixels, other colours. Only from nsmbw_mod_init.
     * Gives the colour (0xRRGGBBAA) that marks a material for it, 0 if there can be no more. Every material
     * whose konst colour 0 is that (ResMatTevColor::GXSetTevKColor) is drawn with the filter; for models
     * that don't use konst colour 0 themselves. OpenGL only */
    uint32_t    (*add_filter)(mod_self *self, const struct mod_filter *f);

    /* API 6. The same with a palette: every pixel becomes one of its colours, by how bright it is */
    uint32_t    (*add_palette_filter)(mod_self *self, const struct mod_palette *p);

    /* API 8. A picture over the running game, with the mouse and the keyboard: for a mod with an interface of its own */
    int         (*add_overlay)(mod_self *self, void (*draw)(void *user), void *user);   /* only from nsmbw_mod_init. draw: over every picture of the
                                                                  game, under the Options menu; it draws as a screen's draw() does. 1 = added */
    void        (*take_input)(mod_self *self, int on);         /* 1: the game sees no buttons and no tilt until 0. (F1 and - with + still open the Options menu) */
    uint32_t    (*buttons)(int keyboard);                      /* the buttons held now, as MOD_UP ... MOD_MINUS, also while they are taken.
                                                                  keyboard 0: any controller's or Wii Remote's, 1: player 1's, with the keyboard's */
    void        (*mouse)(mod_self *self, mod_mouse *out);
    void        (*show_mouse)(mod_self *self, int on);         /* 1: the pointer is also there in fullscreen */
    int         (*key)(mod_self *self, int vk);                /* a key by its Windows virtual key code: bit 0 held, bit 1 pressed since this mod's last look */
    int         (*typed)(void);                                /* the next typed character (8 backspace, 13 Enter), 0 = none */

    /* images from memory, only from draw(): w * h pixels of 0xAARRGGBB. smooth 0: the pixels stay sharp. An image id, 0 = no room */
    int         (*make_image)(const uint32_t *argb, int w, int h, int smooth);
    void        (*drop_image)(int id);
    void        (*image_part)(int id, float x, float y, float w, float h, float u0, float v0, float u1, float v1, uint32_t tint);   /* (u, v: 0 to 1) */

    /* the font of the game's messages: a plain one, for small text. As text and text_width */
    void        (*plain_text)(float x, float y, float size, const char *s, uint32_t rgba);
    float       (*plain_text_width)(const char *s, float size);

    uint32_t    (*game_memory)(mod_self *self, uint32_t bytes);/* memory the game's code can use too, beside the Wii's own: its address (aligned to
                                                                  32), 0 = none left. Zeros at first, this mod's until the game closes. API 9: part of a session's states (session_start), and 0 while one is on */
    void       *(*read_disc)(const char *path, uint32_t *size);/* a file of the disc ("Stage/01-01.arc"), as the game would get it; NULL = none. free_disc it */
    void        (*free_disc)(void *data);
    /* call with floats: nf arguments (0-8); fresult (may be NULL) gets the float result */
    uint32_t    (*call_f)(mod_call *call, uint32_t function, int n, const uint32_t *args, int nf, const float *fargs, float *fresult);

    /* API 9. A session (above). buttons, key, typed, mouse and local_buttons are this PC's only, so what a mod does with them changes this PC's
     * game alone: in a session (session_state) a mod must not change the game after them */
    int         (*session_start)(mod_self *self, const mod_session *s);   /* from the next field on. *s stays the mod's and must stay there. 0 = one runs already, or
                                                                  this PC can't. The game goes on from where it is: start it at the same place everywhere */
    void        (*session_stop)(mod_self *self);               /* at the next field; ended() is then called */
    int         (*session_state)(void);                        /* 0 = none, MOD_SESSION_ON, or MOD_SESSION_AGAIN: this field ran before */
    int         (*session_refused)(void);                      /* the last answer that couldn't be done, such as MOD_FIELD_BACK (0 = none), since the last time this was
                                                                  asked. The field was then asked for again a millisecond later, as after WAIT */
    /* a mod's own variables the game depends on: they go back with it, are in whole states and in state_hash. Only from nsmbw_mod_init. 1 = kept.
     * Nothing in them may be a pointer of this PC, or be about menus, threads or files. A mod that keeps some gets on_frame in the fields that
     * run again too; the others don't. So a mod that changes the game from on_frame needs this in any case, if only for one variable it doesn't use */
    int         (*keep_state)(mod_self *self, void *data, uint32_t bytes);
    uint64_t    (*state_hash)(void);                           /* of the game as it is now, to compare with another PC's at the same field; ~1 ms. From field() */
    const void *(*state_data)(size_t *bytes);                  /* the state taken last; NULL = none. It stays as it is until the next TAKE */
    int         (*state_set)(const void *data, size_t bytes);  /* a state from another PC, for LOAD: 0 = it isn't one of this same game */
    /* the players at this PC, 0 first: the buttons they hold (their own bits, 0x10000 a shake) */
    int         (*local_players)(void);
    uint32_t    (*local_buttons)(int player);
    /* what must be the same on every PC of a session: 0 the game (id "game"), then every running mod, in order: its code and its files for the disc
     * (not one with personal = true in its mod.toml that has no files for the disc, no hooks and no keep_state: it is this PC's own),
     * and last "picture", the shape the game booted with ("16:9" or "4:3"): it is in the game's objects from then on. Who loads a whole state gets its
     * sender's, so then this one may differ.
     * 0 = no more. The first call takes as long as reading them does */
    int         (*session_print)(int i, mod_print *out);

    /* API 10. Two worlds: two whole games that run in turns, for players of this PC who are in different areas of a level. From world_split on (at the
     * next field) there is world 0, which goes on, and world 1, the same at that moment. Each runs every field, with the same buttons. What is in the
     * game's memory, game_memory and keep_state is each world's own; a mod's other variables are the same ones for both, so a mod that changes the
     * game and keeps notes about it should have them in keep_state, as for a session. One of them is shown and heard: the other one runs first */
    int         (*world_split)(mod_self *self);                /* 1 = there are two from the next field on. 0 = this PC can't, there are two already, or a session is on */
    int         (*worlds)(void);                               /* 1 or 2 */
    int         (*world)(void);                                /* the one that runs now: 0 or 1 */
    void        (*world_show)(int world);                      /* which one is shown and heard. At first 0 */
    void        (*world_end)(void);                            /* the one that runs now is over at its next field: the other one is the game then, as world 0 */
    void        (*world_alone)(int on);                        /* 1: only the world that runs now goes on, the other one stands still (the game is paused). 0: both again */
    void        (*world_common)(mod_self *self, uint32_t address, uint32_t bytes);  /* a part of this mod's game_memory that both have in common. Whole pages of 4096 bytes. Only from
                                                                  nsmbw_mod_init */
} mod_host;

typedef int (*nsmbw_mod_init_fn)(const mod_host *host, mod_self *self);

#ifdef __cplusplus
}
#endif
#endif
