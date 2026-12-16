/* rt.h - shared declarations for the NSMBW native runtime */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include "recomp_funcs.h"

extern uint8_t *g_base;            /* guest physical memory (1 GB host region) */
extern char g_root[1024];          /* recomp/ folder (orig/, linked/, nand/) */
extern char g_disc[1024];          /* extracted disc (sys/, files/) */

static inline uint8_t *G(uint32_t a) { return g_base + PPC_PHYS(a); }
static inline uint32_t R32(uint32_t a) { return ld32(g_base, a); }
static inline uint16_t R16(uint32_t a) { return ld16(g_base, a); }
static inline uint8_t  R8 (uint32_t a) { return ld8(g_base, a); }
static inline void W32(uint32_t a, uint32_t v) { st32(g_base, a, v); }
static inline void W16(uint32_t a, uint16_t v) { st16(g_base, a, v); }
static inline void W8 (uint32_t a, uint8_t v)  { st8(g_base, a, v); }

/* logging */
extern int g_verbose;
void rt_log(const char *cat, const char *fmt, ...);
void rt_fatal(const char *fmt, ...);
int rt_log_enabled(const char *cat);   /* RT_LOGCAT="di,wm,..." limits verbose logging */
#define LOG(cat, ...) do { if (g_verbose && rt_log_enabled(cat)) rt_log(cat, __VA_ARGS__); } while (0)

/* time: guest timebase runs at 60.75 MHz */
#define TB_HZ 60750000ull
uint64_t rt_now_ns(void);
/* deterministic mode (online play: rt_core.c virtual clock, rt_det.c) */
extern int g_det;
extern uint64_t g_vt_ns;
uint64_t rt_emu_ns(void);                                  /* the emulated hardware's clock: virtual in det mode */
void det_field(void);                                      /* rt_det.c: a new video field (inputs, checks) */
uint32_t det_keyboard(void);                               /* the keyboard, as latched for this field */
uint32_t det_rtc_secs(void);
void det_renderer_writes(uint32_t phys, uint32_t bytes);  /* memory the renderer writes (not hashed) */
uint64_t det_state_hash(void);                             /* the game's state, without what the renderer writes */
int  net_session_det(void);                                /* this run is an online session: deterministic */
const char *rt_nand_root(void);                            /* <game>/nand, or <game>/online/nand in a session */
int  session_slot_active(int slot);                        /* online session: a player is in this slot */
uint32_t session_slot_buttons(int slot);                   /* ... and its buttons this field */
int  session_on(void);
uint32_t session_rtc(void);
const char *rt_session_dir(void);                          /* <game>/online/<name> in a session, else NULL */
void plat_title_note(const char *note);                    /* shown in the window title (NULL: none) */
int  net_start_session(void);                              /* host, in the lobby: start the online game */
void net_leave_session(void);
void rt_det_enable(void);                                  /* virtual clock from now on (rt_core.c) */
void rt_settings_reload(void);
int  net_online_starting(void);                            /* host: the online game is being started */
int  net_online_players(void);
const char *net_notice(void);                               /* why the last online game ended (a few seconds) */                             /* host: players joined */
int  net_snap_pending(void);                               /* rt_net.c: the online game starts at this field */
void net_snap_point(void);
void net_shutdown(void);                                   /* the game is closing */
uint64_t rt_tb_now(void);

/* hardware */
void hw_init(void);
void hw_update(void);
/* the game's players: four, one per Wii Remote channel */
#define RT_PLAYERS 4
/* rt_si.c - the SI library (GameCube controller ports: always empty) */
void si_tick(void);
void ios_init(void);
void ios_update(void);
void gx_fifo_write(uint32_t v, int size);
void gx_init(void);

/* disc */
int disc_init(void);
int disc_read(uint64_t part_offset, uint32_t dst, uint32_t len);   /* data-partition space */

/* platform */
/* save states (rt_state.c). The variables of a file with RT_STATE_FILE (after its #includes)
   are part of a save state, except those marked RT_LOCAL (this process's own: handles, host
   pointers, the PC's clock, renderer caches); RT_STATE puts a variable of another file in it. */
#if !defined(__clang__)
#error "the runtime is built with clang (save state sections: #pragma clang section)"
#endif
#ifdef _WIN32
#define RT_STATE_FILE _Pragma("clang section bss=\"rtb\" data=\"rtd\"")
#define RT_STATE __attribute__((section("rtd")))
#else
#define RT_STATE_FILE _Pragma("clang section bss=\"rts_b\" data=\"rts_d\"")
#define RT_STATE __attribute__((section("rts_d")))
#endif
#define RT_LOCAL __attribute__((section("rtl")))
typedef struct rt_snap rt_snap;
uint8_t *rt_layout_init(void);                             /* guest memory + arena at fixed addresses */
int  rt_state_ok(void);                                    /* save states possible (fixed layout) */
uint8_t *rt_aram(void);                                    /* ARAM (16 MB) */
rt_snap *rt_snap_new(void);
void rt_snap_free(rt_snap *s);
int  rt_snap_take(rt_snap *s);                             /* 0 taken, 1 resumed by a load, -1 can't */
void rt_snap_load(rt_snap *s);                             /* doesn't return (resumes where it was taken) */
const uint8_t *rt_snap_data(rt_snap *s, size_t *n);        /* the state as bytes (to send) */
int  rt_snap_set(rt_snap *s, const uint8_t *p, size_t n);  /* ... and back (0: not a state of this build) */
typedef struct rt_fiber rt_fiber;
void rt_state_host_loop(rt_fiber *guest_main);
rt_fiber *plat_fiber_main(void);
rt_fiber *plat_fiber_create(void (*fn)(void *), void *arg);
void plat_fiber_switch(rt_fiber *from, rt_fiber *to);
void plat_init(void);
int rt_setting(const char *key, int def);
static inline int rt_env_on(const char *name) { const char *e = getenv(name); return e && *e && *e != '0'; }   /* a switch: set, and not 0 */              /* game/settings.ini (key = value) */
void rt_setting_set(const char *key, int val);          /* change + save */
void plat_set_fullscreen(int on); int plat_get_fullscreen(void);
void plat_set_window(int w, int h, int fixed);          /* client size, fixed (non-resizable) */
void gx_set_render_scale(int s);                        /* internal resolution, live */
/* in-game menus (rt_menu.c) */
uint32_t menu_filter_buttons(uint32_t b);               /* raw remote/keyboard buttons -> what the game sees */
void menu_draw(void);                                   /* overlay, called by the renderer before each swap */
void ui_rect(float x, float y, float w, float h, uint32_t rgba);         /* 640x480 virtual screen */
void ui_text(float x, float y, float scale, const char *s, uint32_t rgba);
void ui_image(int tex, float x, float y, float w, float h, float u0, float v0, float u1, float v1, uint32_t rgba);
int  ui_register_texture(const uint32_t *argb, int w, int h);   /* 0xAARRGGBB; returns id for ui_image */
uint32_t *gx_decode_rgba(uint32_t addr, int w, int h, int fmt); /* GX texture -> malloc'd 0xAARRGGBB */
/* game layouts (rt_lyt.c) */
uint32_t lyt_find_pane(uint32_t pane, const char *name);
void lyt_set_alpha(uint32_t pane, uint8_t a); uint8_t lyt_get_alpha(uint32_t pane); void lyt_set_visible(uint32_t pane, int v);
void plat_restart(void);                                /* start a new copy of the game and exit */
void plat_quit(const char *why);                        /* close the game: the Wii Remotes off first (no return) */
void plat_present(const uint32_t *rgba, int w, int h);   /* show a frame */
int  plat_gl_present_begin(int *x, int *y, int *w, int *h, int *cw, int *ch);   /* GL window present: picture rect + client size */
void plat_gl_present_end(void);                          /* swap buffers, FPS counter, events */
void plat_idle_wait(uint64_t ns);                           /* sleep up to ns (woken early by events) */
int  plat_pump(void);                                    /* process window events; 0 = quit */
uint32_t plat_buttons(void);                             /* keyboard -> Wii Remote buttons */
int plat_hidden(void);                    /* Windows: RT_HIDDEN=1, a test run (tools/ab_local); 0 elsewhere */
void plat_thread_start(void (*fn)(void *), void *arg);   /* a background thread */
void plat_thread_sleep_us(unsigned us);                  /* (that thread's own sleep; plat_idle_wait is the game thread's) */
void plat_thread_urgent(void);                           /* this thread mostly waits: let it run at once when it wakes */
int  plat_window_focused(void);                          /* the game's window is in front (any thread) */
/* rt_input.c: each device's buttons, decided once per video field without losing a press */
/* (not INPUT_KEYBOARD: windows.h has a macro of that name, with another value) */
#define INPUT_MAX_REMOTES 8
#define INPUT_MAX_PADS    8
enum { INPUT_KEYS, INPUT_REMOTE0, INPUT_PAD0 = INPUT_REMOTE0 + INPUT_MAX_REMOTES,   /* the keyboard, the Wii Remotes connected, the controllers */
       INPUT_SOURCES = INPUT_PAD0 + INPUT_MAX_PADS };
/* a source's buttons for a field, one word (also what an online player sends): the Wii Remote's
   core buttons, the shake, and how far the remote is tilted (signed, 6 bits, right = positive) */
#define INPUT_SHAKE      0x10000u
#define INPUT_BUTTONS    0x1FFFFu
#define INPUT_TILT_SHIFT 17
#define INPUT_TILT_MASK  (0x3Fu << INPUT_TILT_SHIFT)
#define INPUT_TILT_MAX   31
#define INPUT_TILT_LEFT  0x20000u                        /* (inside rt_input.c / rt_bind.c: a key that tilts) */
#define INPUT_TILT_RIGHT 0x40000u
static inline int input_tilt(uint32_t b) { int t = (int)(b >> INPUT_TILT_SHIFT & 0x3F); return t > INPUT_TILT_MAX ? t - 64 : t; }
static inline uint32_t input_with_tilt(uint32_t b, int t) { return (b & INPUT_BUTTONS) | ((uint32_t)t << INPUT_TILT_SHIFT & INPUT_TILT_MASK); }
static inline uint32_t input_merge(uint32_t a, uint32_t b) { return ((a | b) & INPUT_BUTTONS) | (a & INPUT_TILT_MASK ? a : b) & INPUT_TILT_MASK; }   /* two devices of one player */
void input_source_set(int source, uint32_t buttons);                         /* its buttons now (any thread) */
void input_source_report(int source, const uint8_t *report, int len);        /* ... from a Wii Remote's input report */
int  input_report_buttons(const uint8_t *report, int len, uint32_t *buttons);   /* 0: a report without buttons */
void input_source_change(int source, uint32_t mask, int down, uint64_t t);   /* buttons that went down / up at time t */
void input_source_reset(int source);                     /* another device is this source now */
uint32_t input_source_down(int source);                  /* held on the device right now */
uint32_t input_buttons(int source);                      /* its buttons for this field */
void input_field(void);                                  /* a new video field: decide them */
int  input_early(void);                                  /* they reach the game in that same field (not in RT_DETERMINISTIC=1 runs) */
/* rt_bind.c: what each key and controller input does */
enum { ACT_UP, ACT_DOWN, ACT_LEFT, ACT_RIGHT, ACT_JUMP, ACT_RUN, ACT_SHAKE, ACT_A, ACT_B, ACT_PLUS, ACT_MINUS, ACT_HOME, ACT_TILT_LEFT, ACT_TILT_RIGHT, ACT_COUNT };
enum { PAD_SOUTH, PAD_EAST, PAD_WEST, PAD_NORTH, PAD_BACK, PAD_GUIDE, PAD_START, PAD_L3, PAD_R3, PAD_L1, PAD_R1, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,   /* (SDL's button numbers) */
       PAD_MISC, PAD_PADDLE1, PAD_PADDLE2, PAD_PADDLE3, PAD_PADDLE4, PAD_TOUCHPAD,
       PAD_L2, PAD_R2, PAD_LS_UP, PAD_LS_DOWN, PAD_LS_LEFT, PAD_LS_RIGHT, PAD_RS_UP, PAD_RS_DOWN, PAD_RS_LEFT, PAD_RS_RIGHT, PAD_INPUTS };
enum { BIND_KEYBOARD, BIND_PAD };
void bind_load(void);
uint32_t bind_key(int vk);                               /* the buttons a key presses */
void bind_key_event(int vk, int down, uint64_t t);       /* the platform: a key (Windows virtual key code) went down / up */
void bind_keys_release(void);                            /* ... the window lost the focus */
uint32_t bind_pad(uint32_t inputs);                      /* the buttons these controller inputs (bits PAD_*) press */
uint32_t bind_pad_inputs(int action);
int  bind_pad_captured(int input);
const char *bind_action_name(int action);
void bind_text(int dev, int action, char *s, size_t n);  /* what it is on */
void bind_set(int dev, int action, int code);
void bind_defaults(int dev);
void bind_capture(int dev); int bind_capturing(void); int bind_captured(void);   /* the Controls screen: wait for a key / input */
/* rt_pads.c: controllers (SDL2) */
typedef struct { int source, id; uint64_t key; char name[48]; } pad_info;   /* id: this connection; key: the controller */
void pads_start(void);
int  pads_on(void);
int  pads_list(pad_info *out, int max);
int  pads_tilt(int source);                              /* -INPUT_TILT_MAX .. INPUT_TILT_MAX */
void pads_set_player(int source, int player);            /* its light (0-3, -1 none) */
void pads_rumble(int source, int on);
const char *pads_input_name(int input);
/* the trace (RT_INPUT_TRACE: every press from the key to the screen) and its simulated keyboard */
int  input_trace_on(void);
void input_trace_down(uint32_t mask, uint64_t t);        /* buttons that went down at time t (rt_now_ns), any thread */
void input_trace_handed(uint32_t buttons);               /* what the game is given from now on */
void input_trace_read(void);                             /* the game has read its pads */
void input_trace_field(void);
void input_trace_copy(void);
void input_trace_shown(uint64_t frame);
void input_sim_start(void);
int  input_sim_next(uint32_t *mask, int *down, uint64_t *t);
void input_test_stall(int where);
/* real Wii Remotes on the PC (rt_plat_win.c: Bluetooth HID; Linux: RT_FAKE_WM for tests).
   Each connected remote has an id (good while it stays connected) and its Bluetooth address
   (0 = unknown). Reports: id byte first. */
typedef struct { int id; uint64_t addr; } plat_wm_dev;
int  plat_wm_list(plat_wm_dev *out, int max);              /* the remotes connected now */
int  plat_wm_read(int id, uint8_t *r, int max);            /* next input report, 0 = none */
int  plat_wm_source(int id);                               /* its source in rt_input.c (its buttons), -1 = gone */
void plat_wm_write(int id, const uint8_t *r, int len);     /* output report */
/* pairing (Options > Controls): looks for remotes in pairing mode (red SYNC button) and pairs
   them with the PC for good - the remote remembers the PC and reconnects with any button */
int  plat_wm_pair_supported(void);
void plat_wm_pair(int on);                                 /* start / stop looking */
int  plat_wm_pair_state(char *msg, int n);                 /* 0 idle, 1 looking, 2 pairing one, 3 paired one (msg), -1 failed (msg) */
int  plat_wm_forget(uint64_t addr);                        /* the PC forgets it (unpair); 1 = done */
uint64_t plat_wm_pair_last(unsigned *gen);                 /* address of the remote paired last (gen counts pairings) */
/* rt_remotes.c: the 4 player slots (the game's Wii Remote channels): keyboard, a remote, or none */
enum { REMOTES_NONE, REMOTES_KEYBOARD, REMOTES_REMOTE, REMOTES_ONLINE, REMOTES_PAD };
void remotes_update(void);
int  remotes_slot_dev(int slot);                           /* remote device in slot 0-3, -1 = none */
int  remotes_slot_keyboard(int slot);                      /* the keyboard is this slot's */
uint32_t remotes_game_buttons(int slot, uint32_t device);  /* slot's buttons for the game (device = its remote's) */
int  remotes_read(int dev, uint8_t *r, int max);
uint32_t remotes_dev_buttons(int dev);                     /* a real remote's buttons for this field */
void remotes_write(int dev, const uint8_t *r, int len);    /* (puts the player lights into LED reports) */
int  remotes_player_of_slot(int slot);                     /* the game's player 0-3 for it, -1 = not in yet */
uint8_t remotes_lights_for(int player);                    /* LED pattern, bit 0 = light 1 */
void remotes_slot_info(int slot, int *kind, uint64_t *addr, int *connected, int *player);
int  remotes_addr_connected(uint64_t addr);
const char *remotes_pad_name(uint64_t key);                /* a controller (its key) */
void remotes_rumble(int slot, int on);                     /* the game rumbles an emulated remote */
int  session_slot_local(int slot);                         /* online session: which of this PC's players is in that slot (-1: none) */
int  remotes_unassigned(uint64_t *addrs, int max);         /* connected remotes without a slot */
int  remotes_choices(int *kinds, uint64_t *addrs, int max);/* none, keyboard, known remotes */
int  remotes_assign(int slot, int kind, uint64_t addr);    /* (swaps with the slot that had it) */
int  remotes_slot_emulated(int slot);                      /* keyboard or online: an emulated remote */
int  remotes_net_take(int count, int *slots);              /* host: slots for an online player's controllers */
void remotes_net_release(int slot);
int  remotes_local_players(void);                          /* client: this PC's players */
uint32_t remotes_local_buttons(int player);
int remotes_local_slot(int player);
uint32_t remotes_slot_raw(int slot);                       /* slot's own controller's buttons now */
/* profiles (rt_profiles.c) */
int  prof_count(void);
const char *prof_name(int i);
const char *prof_id(int i);
const char *prof_pref(int i);
void prof_stats(int i, uint32_t *cleared, uint32_t *deaths, uint32_t *coins);
int  prof_find_name(const char *name);
int  prof_create(const char *name, const char *pref);
int  prof_edit(int i, const char *name, const char *pref);
int  prof_of_controller(int slot);
void prof_set_controller(int slot, int i);
int  prof_of_slot(int slot);
void prof_set_slot(int slot, int i);
void prof_local_player(int k, char name[5], int *pref);
/* characters (rt_chars.c) */
const char *chars_id(int c);
int  chars_index(const char *id);
void chars_set_slot_profile(int slot, const char *name, int pref);
const char *chars_tag_of_player(int n);
const char *chars_tag_of_slot(int slot);                        /* the slot this PC's player n is in (-1 none) */
/* rt_net.c: online play (docs/ONLINE.md) */
enum { NET_OFF, NET_HOST, NET_JOINING, NET_CLIENT };
void net_update(void);
int  net_host(int port);
int  net_join(const char *addr);                           /* "ip:port" or "name:port" */
void net_leave(void);
int  net_role(void);
const char *net_status(void);
int  net_port(void);
uint32_t net_slot_buttons(int slot);
const char *net_slot_name(int slot);
int  net_slot_ping(int slot);
int  net_lobby(int i, char *name, int n, int *slot, int *ping);
int  plat_text_char(void);                                 /* a typed character (0: none) */
void remotes_forget(int slot);
int  wiimote_connected(int i);                              /* rt_wiimote.c: game remote i is in */
int  menu_owns_input(void);                                 /* rt_menu.c: our menus (or the title) have the controls */
extern uint64_t g_frames_presented;
void sfx_play(const char *dir, const char *name);         /* rt_sfx.c: ui/retro/<dir>/sfx/<name>.wav */
void sfx_stop_all(void);
void sfx_mix(int16_t *pcm, int frames);                   /* (into a 32 kHz stereo block) */
void plat_audio_push(const int16_t *lr, int frames);     /* 32 kHz stereo, interleaved L,R */
/* volume (rt_audio.c; settings volume_master / volume_music / volume_sfx, 0-100): applied only to
   what the PC plays - never to guest memory, so the game computes the same at any volume */
enum { VOL_MASTER, VOL_MUSIC, VOL_SFX, VOL_COUNT };
#define VOL_MAX 100
#define VOL_UNITY_Q15 32768                                   /* a gain of 1.0 in Q15 */
int  audio_volume(int which);                             /* 0-100 */
void audio_volume_set(int which, int percent);            /* live (settings.ini: the caller, rt_setting_set) */
int32_t audio_gain_q15(int which);                        /* the volume as a Q15 gain */
int  audio_volume_split(void);                            /* music or sound effects below 100: rt_ax.c keeps the music apart */
const char *audio_volume_key(int which);                  /* its settings.ini key */
void plat_parallel_for(int n, void (*fn)(int i, void *arg), void *arg);   /* rt_threads.c */
int plat_parallel_threads(void);                                              /* (workers + the caller) */
void plat_idle_wake(void);                     /* ends a plat_idle_wait early (any thread) */
void plat_yield(void);                         /* the rest of this time slice to another thread */
int plat_gl_acquire(void);                     /* the GL context current on this thread */
void plat_gl_release(void);                    /* ... not current on this one any more */
void gxt_poll_events(void);                    /* rt_gxthread.c (game thread) */
int gxt_events_waiting(void);
void gxt_stop(void);
extern int g_gxt_on;                           /* the graphics on their own thread */
void gx_quiesce(void);                         /* rt_gx.c: the render thread done and parked */

/* trace */
const char *rt_func_name(uint32_t addr, uint32_t *off);
uint32_t rt_guest_of_host(uintptr_t fn_start);          /* (profiler) guest address of a recompiled function's host code, or 0 */
void rt_dump_trace(void);
int rt_widescreen(void);       /* 1 = 16:9 mode (aspect_4_3 = 0) */
void gx_set_filter(int mode);   /* 0 nearest, 1 bilinear, 2..5 anisotropic 2x..16x */
uint32_t *ui_load_png(const char *path, int *w, int *h);   /* 0xAARRGGBB, malloc'd */
int wm_status(void);           /* 0 no remote channel yet, 1 emulated (keyboard), 2 real Wii Remote */
/* call a guest function from native code: fn(args...) with up to 8 integer arguments in r3..r10;
   returns r3. Volatile registers, lr and ctr are kept. (rt_core.c) */
uint32_t rt_gcall_(const char *file, int line, ppc_context *ctx, uint8_t *base, uint32_t fn, int n, ...);
#define rt_gcall(...) rt_gcall_(__FILE__, __LINE__, __VA_ARGS__)
/* give a native function a guest address, so guest code can call it (function pointers, vtables) */
void rt_register_native(uint32_t addr, ppc_func fn);
void rt_post_callback(uint32_t fn, uint32_t a0, uint32_t a1);
void rt_post_interrupt(uint32_t fn, uint32_t intr);                /* an SDK interrupt handler (intr, current OSContext) as a native event */   /* rt_core.c: a guest callback "from an interrupt" (track A) */
int  rt_events_pending(void);

/* the character list (rt_chars.c, docs/CHARACTERS.md) */
int chars_count(void);
const char *chars_name(int c);
int chars_of_player(int player);          /* roster index of player slot 0-3, -1 none */
int chars_style_of_player(int player);    /* 0 normal, 1 SMB1, 2 SMW, 3 SM64 */
int chars_is_smb1(int player);
int chars_select_facing(int player);       /* character select: -1 / 1 the way it last pressed left / right */
void chars_keep_choice(int player);        /* it took its character back: its card comes back on it */
void chars_select_reset(void);             /* a new character select: the cards start over */
int chars_model_of_type(int type);         /* CM_*: how player type `type` looks (its player's character) */
int chars_title_char(int player);
/* rt_osalarm.c: OS alarms without the decrementer */
int osalarm_native(void);
uint32_t osalarm_due(void);
int64_t osalarm_ticks_until(void);
void charmdl_rebuild_2d(ppc_context *ctx, uint8_t *base, uint32_t tdp);   /* rt_charmdl.c: a select figure shows its player's character */          /* title screen: the character of figure n (-1 none) */
#define CHARS_MAX 32
/* character models (rt_charmdl.c); CM_MARIO .. CM_YELLOW_TOAD are the game's model types 0-3 */
enum { CM_MARIO, CM_LUIGI, CM_BLUE_TOAD, CM_YELLOW_TOAD, CM_TOADETTE, CM_TOADSWORTH, CM_DAISY, CM_ROSALINA, CM_GOOMBA, CM_COUNT };


/* hashes and signatures (rt_crypto.c) */
typedef struct { uint32_t h[8]; uint64_t len; uint8_t buf[64]; size_t n; } sha256_ctx;
void sha256_init(sha256_ctx *c);
void sha256_update(sha256_ctx *c, const void *data, size_t n);
void sha256_final(sha256_ctx *c, uint8_t out[32]);
int  ed25519_verify(const uint8_t sig[64], const void *msg, size_t n, const uint8_t pk[32]);   /* 1 = good */

/* updates (rt_update.c, docs/UPDATES.md) */
const char *rt_version(void);              /* this build's version ("0.1.0") */
int  rt_version_cmp(const char *a, const char *b);   /* <0, 0, >0 (dotted numbers) */
void update_install_pending(void);         /* at start: put the files the last run downloaded in place */
void update_begin(void);                   /* at start: look for an update in the background */
int  update_boot_hold(void);               /* the boot waits on the update screen (title not started yet) */
enum { UPD_IDLE, UPD_CHECKING, UPD_LATEST, UPD_NO_SERVER, UPD_DOWNLOADING, UPD_INSTALLING, UPD_RESTART, UPD_FAILED, UPD_SKIPPED, UPD_OFF,
       UPD_ASK,          /* a newer version: the player chooses Yes (download, restart) or No (play this one) */
       UPD_DECLINED,     /* the player said No to this version before: shown a moment (2 updates after all) */
       UPD_REFUSED };    /* No, just now: on to the title */
int  update_status(char *msg, int cap, int64_t *got, int64_t *total, double *bytes_per_s, char *new_version, int vcap);
void update_skip(void);                    /* the player skips the download */
void update_answer(int yes);               /* UPD_ASK: Yes / No; UPD_DECLINED: yes = update after all */
const char *update_notes(void);            /* the update list's "notes" lines, '\n' between them (what changed; "" if none) */
int  update_screen_active(void);           /* the boot is waiting on the update screen */
void update_screen_times(double *t0, double *t_end);   /* (wall-clock seconds: shown, finished) */

/* rollback states: one per video field, kept cheaply (rt_state.c; online play) */
int  rb_start(void);                       /* 1 = on (from the current state) */
void rb_stop(void);
int  rb_active(void);
int  rb_supported(void);
int  rb_save(uint32_t field, int keep);            /* at the start of a field: 0 kept, 1 = a rollback resumed here, -1 off */
int  rb_can_go_back(uint32_t field);
uint32_t rb_newest(void);
void rb_rollback(uint32_t field);          /* back to that field's state (doesn't return) */
void rb_stats(double *save_ms, uint64_t *saves, uint64_t *skips);
size_t rt_fread_guest(void *dst, size_t n, FILE *f);   /* fread into guest memory (Linux: pages may be read-only) */
extern int g_resim;                        /* running fields again after a rollback / catching up: nothing drawn or heard */
