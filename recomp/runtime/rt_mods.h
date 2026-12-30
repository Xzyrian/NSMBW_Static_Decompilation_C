/* rt_mods.h - the mods in game/mods, for the rest of the runtime (rt_mods.c) */
#pragma once
#include <stdint.h>
#include "mod_api.h"

uint32_t gx_filter_add(const mod_filter *f);           /* rt_gxrender.c */
uint32_t gx_filter_add_palette(const mod_palette *p);
void mods_init(void);                                     /* at start, before the disc: which mods run */
/* every file the running mods put on the disc, the most important mod's first */
typedef void (*mods_file_fn)(const char *disc_path, const char *host_path, const uint8_t *data, uint32_t size, int mod);   /* data: a file in a .arc mod (host_path: the .arc), else NULL */
void mods_each_file(mods_file_fn fn);
uint32_t arc_entries(const uint8_t *d, size_t size);      /* rt_disc.c: a whole, well-formed archive's number of entries, or 0 */
int  mods_running(void);
void mods_overlap(int mod, int first, int files);         /* mod has that many files that `first` has too */
void mods_each_textures(void (*fn)(const char *dir));     /* the running mods' textures/ folders, the most important first */
void mods_load_code(void);                                /* the plugins, once the game is set up */
void mods_field(void);                                    /* game thread, every video field */
void mods_started(void);                                  /* this start went well (or ended on purpose) */
int  mods_screens(void);                                  /* the plugins' screens: rows of the Options menu */
const mod_screen *mods_screen(int i);
/* rt_session.c, for the plugins */
int  session_start(mod_self *self, const mod_session *s);
void session_stop(mod_self *self);
int  session_state(void);
int  session_world_split(void);
void session_world_end(void);
void session_world_alone(int on);
int  remotes_local_place(int player);
int  session_refused(void);
const uint8_t *session_state_data(size_t *n);
int  session_state_set(const uint8_t *p, size_t n);
uint64_t session_hash(void);
uint64_t session_file_hash(const char *path, uint64_t seed);
void modhook_host(mod_host *h, const char *(*id_of)(const mod_self *));   /* rt_modhook.c fills in the hooks */
void modhook_inside(int in);                              /* on_frame's code runs (it counts as a hook) */
int  modhook_count(void);                                 /* hooks so far, all mods' */
void modhook_mark(void);                                  /* the hooks added from here on ... */
void modhook_undo(void);                                  /* ... taken back (a mod that failed) */
void modhook_done(void);                                  /* no more hooks: written into the game */
void menu_mod_host(mod_host *h);                          /* rt_menu.c fills in the drawing */
void mods_draw(void);                                     /* draw thread: the plugins' overlays */
int  mods_take_input(void);                               /* a plugin has the buttons: the game sees none */
void mods_buttons_seen(int keyboard, uint32_t mod_buttons);   /* player 1's, without / with the keyboard's (rt_menu.c) */
void menu_pad_buttons(int player, uint32_t b);            /* rt_remotes.c -> rt_menu.c: the raw ones without the keyboard's */
