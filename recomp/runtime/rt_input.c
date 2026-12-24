/* rt_input.c - the buttons, from the devices to the game.
 *
 * Every device that plays (the keyboard, a controller, a real Wii Remote) is a *source* here: its
 * button changes are noted when they happen, from whatever thread hears of them first, and once per
 * video field (input_field, just before the game's field starts) each source's buttons for that
 * field are decided - one value, which everything then uses: the game, recording, our menus.
 *
 * No press is lost: a button's changes are queued, not just its latest state. A button that went
 * down and up since the last field is down for this one, and stays down until the game has sampled
 * its pads with it down (a slow frame lasts two fields or more, and the game samples once a frame);
 * let go and pressed again in between, the game sees it go up first. A release is passed on in the
 * very next field once that is done. After a long stall at most the last INPUT_PEND_MAX changes
 * are played back.
 *
 * The second half of the file measures all this.
 */
#include "rt.h"
#include <math.h>

extern uint64_t g_vi_fields;
static volatile int src_lock;
static void lock_take(volatile int *l) { while (__atomic_exchange_n(l, 1, __ATOMIC_ACQUIRE)) plat_yield(); }
static void lock_drop(volatile int *l) { __atomic_store_n(l, 0, __ATOMIC_RELEASE); }

#define INPUT_BITS          19               /* the core buttons, the shake, the keys that tilt */
#define INPUT_PEND_MAX      4                /* changes of one button kept for later fields: two presses */
#define INPUT_UNREAD_FIELDS 6                /* a change waits at most this long for the game to sample its pads (loading) */
typedef struct {
    uint32_t down;                           /* as the device has it now */
    uint32_t shown;                          /* this field's buttons */
    uint32_t value;                          /* ... and tilt: the word everything uses */
    uint8_t  pend[INPUT_BITS];               /* changes since, not shown yet */
    uint32_t samples[INPUT_BITS];            /* pad_samples() when the last change was shown ... */
    uint8_t  fields[INPUT_BITS];             /* ... and fields since */
} source_t;
static source_t src[INPUT_SOURCES];
/* how often the game has sampled its pads: mPad::beginPad counts it, once per frame, right at the
   start of a field (dGameKey_c::read makes the players' buttons of it later in the frame) */
#define PAD_SAMPLES 0x8042A470u
static uint32_t pad_samples(void) { return R32(PAD_SAMPLES); }

/* any thread: source s now has these buttons down */
static void source_set(source_t *s, uint32_t buttons) {
    uint32_t ch = s->down ^ buttons;
    s->down = buttons;
    for (int b = 0; ch && b < INPUT_BITS; b++) if (ch & (1u << b)) {
        ch &= ~(1u << b);
        if (++s->pend[b] > INPUT_PEND_MAX) s->pend[b] -= 2;      /* (a press and its release: too many to play back) */
    }
}
void input_source_set(int s, uint32_t buttons) {
    if (s < 0 || s >= INPUT_SOURCES) return;
    lock_take(&src_lock);
    uint32_t went = buttons & ~src[s].down;
    source_set(&src[s], buttons);
    lock_drop(&src_lock);
    if (went) input_trace_down(went, rt_now_ns());
}
void input_source_change(int s, uint32_t mask, int down, uint64_t t) {
    if (s < 0 || s >= INPUT_SOURCES || !mask) return;
    lock_take(&src_lock);
    uint32_t went = down ? mask & ~src[s].down : 0;
    source_set(&src[s], down ? src[s].down | mask : src[s].down & ~mask);
    lock_drop(&src_lock);
    if (went) input_trace_down(went, t);
}
/* a Wii Remote's input report: the core buttons are in all but the data-only ones */
#define WM_STATUS   0x20                     /* 0x20-0x22: status, memory read, acknowledge */
#define WM_ACK      0x22
#define WM_DATA     0x30                     /* 0x30-0x37: buttons, and motion / IR / extension */
#define WM_DATA_END 0x37
int input_report_buttons(const uint8_t *r, int n, uint32_t *buttons) {
    if (n < 3 || !((r[0] >= WM_STATUS && r[0] <= WM_ACK) || (r[0] >= WM_DATA && r[0] <= WM_DATA_END))) return 0;
    *buttons = (r[1] & 0x1Fu) | ((uint32_t)(r[2] & 0x9F) << 8);
    return 1;
}
void input_source_report(int s, const uint8_t *r, int n) { uint32_t b; if (input_report_buttons(r, n, &b)) input_source_set(s, b); }
uint32_t input_source_down(int s) { return s >= 0 && s < INPUT_SOURCES ? src[s].down : 0; }
/* another device is this source now: nothing held, nothing waiting */
void input_source_reset(int s) {
    if (s < 0 || s >= INPUT_SOURCES) return;
    lock_take(&src_lock); memset(&src[s], 0, sizeof src[s]); lock_drop(&src_lock);
}
#define TILT_KEY (INPUT_TILT_MAX / 2 + 1)    /* a key tilts half way (45 degrees) */
static void source_take(source_t *s, uint32_t samples) {
    for (int b = 0; b < INPUT_BITS; b++) {
        if (s->fields[b] < INPUT_UNREAD_FIELDS) s->fields[b]++;
        if (!s->pend[b]) continue;
        if (s->samples[b] == samples && s->fields[b] < INPUT_UNREAD_FIELDS) continue;   /* (the game hasn't seen the last change) */
        s->shown ^= 1u << b; s->pend[b]--;
        s->samples[b] = samples; s->fields[b] = 0;
    }
    int tilt = pads_tilt((int)(s - src)) + (s->shown & INPUT_TILT_RIGHT ? TILT_KEY : 0) - (s->shown & INPUT_TILT_LEFT ? TILT_KEY : 0);
    s->value = input_with_tilt(s->shown, tilt);
}
/* a new video field (rt_hw.c), the window's messages handled: every source's buttons for it (also
   while the Options menu has the game paused: rt_menu.c) */
void input_field(void) {
    static uint64_t newest;                    /* (not for a field that runs again after a rollback: its buttons were decided the first time) */
    if (g_resim && g_vi_fields <= newest) return;
    newest = g_vi_fields;
    lock_take(&src_lock);
    uint32_t n = pad_samples();
    for (int s = 0; s < INPUT_SOURCES; s++) source_take(&src[s], n);
    lock_drop(&src_lock);
    uint32_t all = 0; for (int s = 0; s < INPUT_SOURCES; s++) all |= src[s].shown;
    input_trace_handed(all);
}
/* A press reaches the game in the field it is decided for: its report goes out before that field's
   retrace (rt_hw.c), and twice (rt_wiimote.c: KPAD holds the newest report back). Not in
   RT_DETERMINISTIC=1 runs: recordings and the A/B inputs play with the
   timing they were made with, a field later. */
int input_early(void) { return !g_det || session_on(); }
uint32_t input_buttons(int s) { return s >= 0 && s < INPUT_SOURCES ? src[s].value : 0; }   /* source s's buttons for this field */
/* ================================================================== measuring
 * How long a press takes to reach the game, and whether it gets there at all
 * (docs/CONTROLLERS.md "Measuring").
 *
 * RT_INPUT_TRACE=file follows every press of a keyboard key through the port:
 *   event     the key went down (the time Windows gives the message; the simulator's own time)
 *   handed    the buttons the runtime gives the game first had it (plat_buttons / the field latch)
 *   read      the game's own pad read (dGameKey_c::read) first saw it go down - it acts on it now
 *   shown     the frame the game drew after that read was presented
 * One line per press in the file, and a summary in the log every TRACE_SUMMARY_PRESSES presses
 * and at exit: presses, how many the game never saw, and the delays. A press counts as missed when
 * the same button goes down again, or TRACE_GIVE_UP_FIELDS pass, before the game saw it. Presses
 * made while our menus (or the title) have the controls are left out: the game never gets those.
 *
 * RT_KEY_SIM="seed:count:shortest ms:longest ms:gap ms[:button hex][:start frame]" presses a key
 * that often at random moments of real time, from a thread of its own, through the same queue as
 * the platform's key messages (Linux: rt_plat_linux.c handles it in plat_pump, as Windows'
 * message queue is). RT_STALL="every:ms[:where]" makes every n-th field slow by that much: where = 0
 * (default) on the game thread (a slow frame), 1 inside plat_pump (Windows' message handling). */

/* ------------------------------------------------------------------ the trace */
#define TRACE_BITS            16              /* the core buttons (the game never sees one for the shake or the tilt) */
#define TRACE_GIVE_UP_FIELDS  30              /* half a second: the game isn't going to see it */
#define TRACE_SUMMARY_PRESSES 100
#define GAME_KEY_P            0x80429F50u     /* dGameKey_c::m_instance: +4 a dGameKeyCore_c per player */
#define CORE_HOLD             12              /* dGameKeyCore_c: the buttons held */

static int tr_on = -1; static FILE *tr_f;
typedef struct { int on; uint64_t t_ev, t_hand, t_read, f_ev, f_hand, f_read, frame; } tr_press;
static tr_press tr_p[TRACE_BITS], tr_s[TRACE_BITS];   /* on its way to the game / to the screen */
typedef struct { uint64_t n; double sum, max; } tr_stat;
static tr_stat st_hand, st_read, st_total, st_show, st_fread, st_fcopy, st_fshow;
static uint64_t tr_presses, tr_missed, tr_seen, tr_spurious, tr_t_field;
static uint32_t tr_last_hold, tr_last_handed;
static volatile int tr_lock;         /* (events come from other threads) */
static void lock(void) { lock_take(&tr_lock); }
static void unlock(void) { lock_drop(&tr_lock); }
static void stat_add(tr_stat *s, double v) { s->n++; s->sum += v; if (v > s->max) s->max = v; }
static double stat_avg(const tr_stat *s) { return s->n ? s->sum / (double)s->n : 0; }
#define NS_MS 1e6

static void summary(const char *when) {
    rt_log("input", "%s: %llu presses, %llu reached the game, %llu missed, %llu the game saw twice | key -> handed %.1f ms (max %.1f), "
           "handed -> game %.1f ms (max %.1f), key -> game %.1f ms (max %.1f), game -> shown %.1f ms (max %.1f)", when,
           (unsigned long long)tr_presses, (unsigned long long)tr_seen, (unsigned long long)tr_missed, (unsigned long long)tr_spurious,
           stat_avg(&st_hand), st_hand.max, stat_avg(&st_read), st_read.max, stat_avg(&st_total), st_total.max, stat_avg(&st_show), st_show.max);
    rt_log("input", "%s: in a field of 16.7 ms: the game reads its pads at +%.2f ms (max %.1f), copies its frame at +%.2f, it is shown at +%.2f",
           when, stat_avg(&st_fread), st_fread.max, stat_avg(&st_fcopy), stat_avg(&st_fshow));
}
static void at_exit(void) { if (tr_on > 0 && tr_presses) summary("at the end"); if (tr_f) fflush(tr_f); }
int input_trace_on(void) {
    if (tr_on < 0) {
        const char *p = getenv("RT_INPUT_TRACE"); tr_on = 0;
        if (p && *p) {
            tr_f = fopen(p, "w"); tr_on = 1; atexit(at_exit);
            if (tr_f) { setvbuf(tr_f, NULL, _IOLBF, 1024); fprintf(tr_f, "# button  key (field)  -> handed (field, ms)  -> game (field, ms since the key)  -> shown (ms since the key)\n"); }
            rt_log("input", "trace: every press to %s%s", p, tr_f ? "" : " - can't write it");
        }
    }
    return tr_on;
}
static void missed(int b) {
    tr_press *p = &tr_p[b];
    tr_missed++; p->on = 0;
    if (tr_f) fprintf(tr_f, "%05X  %llu  %s  MISSED\n", 1u << b, (unsigned long long)p->f_ev, p->t_hand ? "handed" : "never handed");
}
/* any thread: keys that went down at time t */
void input_trace_down(uint32_t mask, uint64_t t) {
    if (input_trace_on() <= 0 || menu_owns_input()) return;
    lock();
    for (int b = 0; b < TRACE_BITS; b++) if (mask & (1u << b)) {
        if (tr_p[b].on) missed(b);
        memset(&tr_p[b], 0, sizeof tr_p[b]); tr_p[b].on = 1; tr_p[b].t_ev = t; tr_p[b].f_ev = g_vi_fields;
        tr_presses++;
    }
    unlock();
}
/* the buttons the game is given from now on */
void input_trace_handed(uint32_t buttons) {
    if (tr_on <= 0) return;
    if (g_resim || buttons == tr_last_handed) return;
    tr_last_handed = buttons;
    uint64_t now = rt_now_ns();
    lock();
    for (int b = 0; b < TRACE_BITS; b++) if ((buttons & (1u << b)) && tr_p[b].on && !tr_p[b].t_hand) { tr_p[b].t_hand = now; tr_p[b].f_hand = g_vi_fields; stat_add(&st_hand, (now - tr_p[b].t_ev) / NS_MS); }
    unlock();
}
/* the game has just read its pads (rt_menu.c: dGameKey_c::read) */
/* dGameKey_c::read (the game reads its pads): the native (gm_d_sys.c), then the trace notes it */
void gm_sys_gamekey_read(ppc_context *ctx, uint8_t *base);
void hle_read__10dGameKey_cFv(ppc_context *ctx, uint8_t *base) {
    gm_sys_gamekey_read(ctx, base);
    input_trace_read();
}
void input_trace_read(void) {
    if (tr_on <= 0 || g_resim) return;
    uint32_t key = R32(GAME_KEY_P), core = key ? R32(key + 4) : 0; if (!core) return;
    uint32_t hold = R32(core + CORE_HOLD), down = hold & ~tr_last_hold; tr_last_hold = hold;
    uint64_t now = rt_now_ns();
    if (tr_t_field) stat_add(&st_fread, (now - tr_t_field) / NS_MS);
    lock();
    for (int b = 0; b < TRACE_BITS; b++) {
        tr_press *p = &tr_p[b];
        if ((down & (1u << b)) && !p->on && tr_presses) tr_spurious++;
        if ((down & (1u << b)) && p->on) {
            if (!p->t_hand) { p->t_hand = now; p->f_hand = g_vi_fields; }
            p->t_read = now; p->f_read = g_vi_fields; p->frame = g_frames_presented; tr_seen++;
            stat_add(&st_read, (now - p->t_hand) / NS_MS); stat_add(&st_total, (now - p->t_ev) / NS_MS);
            tr_s[b] = *p; p->on = 0;
            if (tr_seen % TRACE_SUMMARY_PRESSES == 0) summary("so far");
        } else if (p->on && g_vi_fields - p->f_ev > TRACE_GIVE_UP_FIELDS) missed(b);
    }
    unlock();
}
void input_trace_field(void) { if (tr_on > 0) tr_t_field = rt_now_ns(); }          /* a new video field */
void input_trace_copy(void) { if (tr_on > 0 && tr_t_field && !g_resim) stat_add(&st_fcopy, (rt_now_ns() - tr_t_field) / NS_MS); }   /* the game issued its frame */
/* frame number `frame` (g_frames_presented once it was issued) is on the screen; the render thread or the game's */
void input_trace_shown(uint64_t frame) {
    if (tr_on <= 0) return;
    uint64_t now = rt_now_ns();
    if (tr_t_field) stat_add(&st_fshow, (now - tr_t_field) / NS_MS);
    lock();
    for (int b = 0; b < TRACE_BITS; b++) if (tr_s[b].on && frame > tr_s[b].frame) {
        tr_press *p = &tr_s[b]; p->on = 0;
        stat_add(&st_show, (now - p->t_read) / NS_MS);
        if (tr_f) fprintf(tr_f, "%05X  %llu  +%llu %.1f  +%llu %.1f  %.1f\n", 1u << b, (unsigned long long)p->f_ev, (unsigned long long)(p->f_hand - p->f_ev), (p->t_hand - p->t_ev) / NS_MS,
                          (unsigned long long)(p->f_read - p->f_ev), (p->t_read - p->t_ev) / NS_MS, (now - p->t_ev) / NS_MS);
    }
    unlock();
}

/* ------------------------------------------------------------------ the simulated keyboard */
#define SIMQ 1024
static struct { uint32_t mask; int down; uint64_t t; } simq[SIMQ]; static uint32_t sim_w, sim_r;
static struct { unsigned seed; int count, lo, hi, gap; uint32_t mask; long start; } sim;
static void sim_push(uint32_t mask, int down) {
    uint32_t w = sim_w; if (w - __atomic_load_n(&sim_r, __ATOMIC_ACQUIRE) >= SIMQ) return;
    simq[w % SIMQ].mask = mask; simq[w % SIMQ].down = down; simq[w % SIMQ].t = rt_now_ns();
    __atomic_store_n(&sim_w, w + 1, __ATOMIC_RELEASE);
}
static void sim_sleep(double ms) { uint64_t until = rt_now_ns() + (uint64_t)(ms * NS_MS); while (rt_now_ns() < until) plat_thread_sleep_us(200); }
static double sim_rnd(void) { sim.seed = sim.seed * 1103515245u + 12345u; return (double)((sim.seed >> 8) & 0xFFFF) / 65536.0; }
static void sim_main(void *unused) {
    (void)unused;
    while ((long)g_frames_presented < sim.start) sim_sleep(10);
    for (int i = 0; i < sim.count; i++) {
        sim_sleep(sim.gap * (0.5 + sim_rnd()));
        sim_push(sim.mask, 1);
        sim_sleep(sim.lo + (sim.hi - sim.lo) * sim_rnd());
        sim_push(sim.mask, 0);
    }
    sim_sleep(1000); summary("simulated keyboard done");
}
void input_sim_start(void) {
    const char *e = getenv("RT_KEY_SIM"); if (!e) return;
    sim.mask = 0x0100; sim.start = 600;
    if (sscanf(e, "%u:%d:%d:%d:%d:%x:%ld", &sim.seed, &sim.count, &sim.lo, &sim.hi, &sim.gap, &sim.mask, &sim.start) < 5) { rt_log("input", "RT_KEY_SIM: seed:count:shortest:longest:gap[:button][:frame]"); return; }
    rt_log("input", "simulated keyboard: %d presses of %05X, %d-%d ms long, about %d ms apart, from frame %ld", sim.count, sim.mask, sim.lo, sim.hi, sim.gap, sim.start);
    plat_thread_start(sim_main, NULL);
}
/* the next key message of the simulated queue (0: none) */
int input_sim_next(uint32_t *mask, int *down, uint64_t *t) {
    uint32_t r = sim_r; if (r == __atomic_load_n(&sim_w, __ATOMIC_ACQUIRE)) return 0;
    *mask = simq[r % SIMQ].mask; *down = simq[r % SIMQ].down; *t = simq[r % SIMQ].t;
    __atomic_store_n(&sim_r, r + 1, __ATOMIC_RELEASE);
    return 1;
}
/* RT_STALL (above): where = 0 from the field clock, 1 from plat_pump */
void input_test_stall(int where) {
    static int every = -1, len, at; static uint64_t last;
    if (every < 0) { every = 0; const char *e = getenv("RT_STALL"); if (e) sscanf(e, "%d:%d:%d", &every, &len, &at); }
    if (every <= 0 || where != at || g_vi_fields == last || g_vi_fields % (uint64_t)every) return;
    last = g_vi_fields;
    sim_sleep(len);
}
