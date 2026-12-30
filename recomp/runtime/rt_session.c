/* rt_session.c - a mod runs the game field by field (mod_api.h, API 9: session_start): what online
 * play needs. The game goes over to deterministic mode (rt_det.c); at the start of every video field
 * the mod says which buttons each player has, or that the game goes back to an earlier field and
 * runs the ones since again (rt_state.c rb_*).
 *
 * The order at the start of a field (session_step, from rt_hw.c before anything else of the field):
 *   1. the field's state is kept,
 *   2. the mod is asked; it only answers, and what it answers is done here once it has returned,
 *   3. the mods' on_frame, then the game's field.
 * So no code of the session's mod is on a stack that is saved: a plugin is at another address on
 * another PC. Other mods' hooks can be there (rt_modhook.c counts them): a whole state is only
 * taken when none is.
 *
 * The number of the field and the buttons belong to the game's state (RT_STATE), all else is this
 * PC's. */
#include "rt.h"
#include "rt_mods.h"
#define XXH_INLINE_ALL
#include "xxhash.h"

#define WAIT_NS       1000000ull                /* asked again this often while it waits */

static uint32_t field_now RT_STATE;             /* fields since the session's start */
static mod_pad pads_now[MOD_PADS] RT_STATE;
static const mod_session *S; static mod_self *owner;    /* the session that runs */
static const mod_session *S_next; static mod_self *owner_next;
static int stopping, refused, told_back, told_load;     /* (told: once until the answer can be done again; a mod can repeat it every millisecond) */
static uint32_t again_to; static int again;     /* fields before again_to ran already */
static rt_snap *snap; static int snap_ok, snap_blocked;
static char nand_dir[1200];
volatile uint32_t g_session_waits;               /* (standing still on purpose: not a hang) */

/* two worlds (rt_state.c): a session of our own, which only gives the game this PC's buttons. The mods don't see it: this is no online game */
static int w_asked, w_ending, w_alone;            /* w_ending: 1 + the world that ends */
static int local_field(void *u, uint32_t f, int a, mod_pad *p, int n, uint32_t *back) {
    (void)u; (void)f; (void)a; (void)back;
    for (int i = 0; i < n && i < 4; i++) { int s = remotes_local_place(i); if (s < 0) break; if (s < n) p[s] = (mod_pad){ .buttons = remotes_local_buttons(i), .connected = 1, .local = i + 1 }; }
    return MOD_FIELD_RUN;
}
static const mod_session local_session = { .size = sizeof(mod_session), .field = local_field };
int session_world_split(void) { if (S || S_next || w_asked || !rb_supported()) return 0; w_asked = 1; return 1; }
void session_world_alone(int on) { w_alone = on != 0; }
void session_world_end(void) { w_alone = 0; if (world_count() > 1) w_ending = 1 + world_now(); }

int session_on(void) { return S != NULL; }
int session_state(void) { return !S || S == &local_session ? 0 : again ? MOD_SESSION_AGAIN : MOD_SESSION_ON; }
const char *session_nand(void) { return S && nand_dir[0] ? nand_dir : NULL; }
uint32_t session_rtc(void) { return S && S != &local_session ? S->clock : 0; }
int session_pad(int slot, uint32_t *buttons, int *local) {   /* rt_remotes.c: 1 = there is a player's controller in that slot */
    if (slot < 0 || slot >= MOD_PADS || !pads_now[slot].connected) { *buttons = 0; *local = 0; return 0; }
    *buttons = pads_now[slot].buttons; *local = pads_now[slot].local; return 1;
}

int session_refused(void) { int r = refused; refused = 0; return r; }
int session_start(mod_self *self, const mod_session *s) {
    if (!rt_exe_hash()) { rt_log("session", "can't start: the exe can't be read, so nobody can say it is the same one"); return 0; }
    if (S || S_next || !s || !s->field || s->size < sizeof(mod_session)) { rt_log("session", "can't start: %s", S || S_next ? "one is running" : "it isn't complete"); return 0; }
    if (!rb_supported()) { rt_log("session", "can't start: the game's memory isn't at its fixed place, or Windows doesn't tell what was written"); return 0; }
    S_next = s; owner_next = self; stopping = 0;
    return 1;
}
void session_stop(mod_self *self) {
    if (S_next && owner_next == self) { S_next = NULL; return; }
    if (S && owner == self) stopping = 1;
}
static void begin(void) {
    const mod_session *s = S_next; S_next = NULL;
    nand_dir[0] = 0; if (s->nand && s->nand[0]) snprintf(nand_dir, sizeof nand_dir, "%s", s->nand);
    rt_det_enable();
    aspect_session(s->aspect);
    S = s; owner = owner_next;
    void ios_state_loaded(void); ios_state_loaded();    /* (files open in the NAND: again, from the session's) */
    field_now = 0; memset(pads_now, 0, sizeof pads_now); again_to = 0; again = 0; snap_ok = snap_blocked = 0;
    if (!rb_start()) { S = NULL; aspect_session(-1); if (!session_det_run) rt_det_disable(); rt_log("session", "no states can be kept: not started"); if (s->ended) s->ended(s->user); return; }
    remotes_session(1);
    rt_log("session", "started");
}
static void end(void) {
    const mod_session *s = S;
    stopping = 0; g_resim = 0; g_det_fast = 0; again = 0;
    rb_stop(); S = NULL; owner = NULL; aspect_session(-1);
    void ios_state_loaded(void); ios_state_loaded();
    remotes_session(0);
    if (!session_det_run) rt_det_disable();
    rt_log("session", "ended at field %u", field_now);
    if (s->ended) s->ended(s->user);
}
int session_det_run;                            /* (the whole run is deterministic, RT_DETERMINISTIC=1: it stays so) */

/* a whole state of the game, for a player who joins (117 MB) */
const uint8_t *session_state_data(size_t *n) { if (!snap_ok) { *n = 0; return NULL; } return rt_snap_data(snap, n); }
int session_state_set(const uint8_t *p, size_t n) {
    if (!S) return 0;
    if (!snap) snap = rt_snap_new();
    return snap_ok = rt_snap_set(snap, p, n);
}
uint64_t session_hash(void) { return rb_mem_hash(det_hash_skip()) ^ rb_mods_hash(); }

/* the start of a video field. Everything here that must be right after going back is read again after rb_save */
__attribute__((noinline)) static void ask(void) {
    for (;;) {
        uint32_t F = field_now, back = F; mod_pad p[MOD_PADS]; memset(p, 0, sizeof p);
        again = (int32_t)(again_to - F) > 0;
        int r = S->field(S->user, F, again, p, MOD_PADS, &back);
        if (stopping) return;
        switch (r) {
        case MOD_FIELD_RUN: case MOD_FIELD_UNSEEN:
            memcpy(pads_now, p, sizeof p);
            g_resim = again || r == MOD_FIELD_UNSEEN; g_det_fast = r == MOD_FIELD_UNSEEN;
            field_now = F + 1;
            return;
        case MOD_FIELD_BACK:
            if (!rb_can_go_back(back) || back == F) { if (!told_back++) rt_log("session", "field %u: can't go back to %u", F, back); goto no; }
            told_back = 0;
            if (!again) again_to = F;
            rb_rollback(back);                  /* (goes on in session_step, at that field) */
        case MOD_FIELD_TAKE: {
            uint32_t fn = 0;
            if (modhook_depth(&fn)) { snap_ok = 0; if (!snap_blocked++) rt_log("session", "field %u: no whole state here, inside a mod's hook on %08X (%s)", F, fn, rt_func_name(fn, NULL)); goto no; }
            snap_blocked = 0; refused = 0; if (!snap) snap = rt_snap_new();
            int t = rt_snap_take(snap);
            if (t == 1) { again_to = 0; again = 0; if (!rb_start()) { rt_log("session", "no states can be kept any more"); stopping = 1; return; } rt_log("session", "a whole state loaded: field %u", field_now); rb_save(field_now, 1); }   /* (loaded, maybe on another PC) */
            else { snap_ok = t == 0; void ios_state_loaded(void); ios_state_loaded(); }   /* (what was written to the NAND's files is in them now: the mod copies them) */
            break; }
        case MOD_FIELD_LOAD:
            if (snap_ok) { snap_ok = 0; told_load = 0; rt_snap_load(snap); }   /* (goes on after rt_snap_take, above) */
            if (!told_load++) rt_log("session", "no whole state to load");
            goto no;
        no: refused = r;                        /* (the mod is told, and it isn't asked again at once: the window stays alive) */
        default: {                              /* MOD_FIELD_WAIT: the game runs that much later from now on */
            uint64_t t0 = rt_now_ns(); g_session_waits++; plat_pump(); plat_idle_wait(WAIT_NS); det_pace_slow(rt_now_ns() - t0); break; }
        }
        if (stopping) return;
    }
}
static void local_begin(void) {
    void det_pace_reset(void); rt_det_enable(); det_pace_reset(); aspect_session(0);
    S = &local_session; owner = NULL; nand_dir[0] = 0; memset(pads_now, 0, sizeof pads_now); again_to = 0; again = 0; stopping = 0; remotes_session(1);
    if (world_split() < 0) end();                /* (both go on after it) */
}
void session_step(void) {
    if (w_asked && !S) { w_asked = w_alone = 0; local_begin(); }
    else if (S == &local_session) {
        if (w_ending) { int over = w_ending - 1 == world_now(); w_ending = 0; if (!over) world_turn(0); world_turn(1); }
        else if (!w_alone) world_turn(0);
        if (world_count() == 1) end();
    }
    if (S_next && !S) begin();
    if (!S) return;
    if (stopping) { end(); return; }
    rb_save(field_now, 1);                      /* (a rollback to this field goes on here too) */
    ask();
    if (stopping) end();
}

/* ---- are two PCs' games the same? ---- */
static uint64_t file_hash(const char *path, uint64_t h) {
    FILE *f = fopen(path, "rb"); if (!f) return h ^ 1;
    XXH3_state_t *st = XXH3_createState(); XXH3_64bits_reset_withSeed(st, h);
    uint8_t *b = malloc(1 << 20); size_t n;
    while ((n = fread(b, 1, 1 << 20, f)) > 0) XXH3_64bits_update(st, b, n);
    h = XXH3_64bits_digest(st); XXH3_freeState(st); free(b); fclose(f);
    return h;
}
uint64_t session_file_hash(const char *path, uint64_t h) { return file_hash(path, h); }
uint64_t rt_exe_hash(void) {
    static uint64_t h;
    if (!h) { char p[1200]; plat_exe_path(p, sizeof p); FILE *f = fopen(p, "rb"); if (f) { fclose(f); h = file_hash(p, 1) | 1; } }
    return h;                                  /* 0: it can't be read */
}
