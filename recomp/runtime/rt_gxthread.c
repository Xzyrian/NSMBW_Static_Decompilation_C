/* rt_gxthread.c - the GX commands executed on a thread of their own (track A1)
 *
 * The game issues GX commands through the native FIFO (rt_gx.c). They used to be parsed and
 * drawn right there on the game thread, so a frame cost the game's work plus all of the
 * rendering. Here the command bytes go into a ring instead, and a render thread - which holds
 * the GL context - parses and draws them while the game goes on, as the Wii's CPU and graphics
 * chip run side by side. The game finds out the way it does on the console: GXDrawDone /
 * GXSetDrawSync complete through the PE interrupts, which the render thread raises when it gets
 * there (events: delivered on the game thread, in hw_update; they wake the idle loop). What the
 * renderer reads from memory (indexed vertex data, display lists, textures) it reads when it
 * gets there, as the graphics chip does; what it writes (EFB copies) lands then.
 *
 * Records in the ring: FIFO bytes; the texture-dirty marks of the data-cache flushes (in order
 * with the draws); renderer settings from the runtime's menu; the paused game's picture with the
 * Options menu over it (R_REPAINT); quit. The game thread never
 * waits for the renderer, except: when it is more than GXT_MAX_LAG frames ahead (GXCopyDisp:
 * latency stays bounded), when the ring is full, and gxt_sync (a save state: everything
 * executed, the renderer parked - its state is then the game thread's to read and write).
 *
 * Off (everything on the game thread as before): RT_GXTHREAD=0, deterministic mode (replays
 * need the PE interrupts at exact points), the software / null renderer, a single core. */
#include "rt.h"
#include "rt_gx.h"
#include "rt_perf.h"
#ifdef _WIN32
#include <windows.h>
typedef SRWLOCK lock_t; typedef CONDITION_VARIABLE cond_t;
#define LOCK(l) AcquireSRWLockExclusive(l)
#define UNLOCK(l) ReleaseSRWLockExclusive(l)
#define TWAIT(c, l, ms) SleepConditionVariableSRW(c, l, ms, 0)
#define BCAST(c) WakeAllConditionVariable(c)
#else
#include <pthread.h>
#include <time.h>
typedef pthread_mutex_t lock_t; typedef pthread_cond_t cond_t;
#define LOCK(l) pthread_mutex_lock(l)
#define UNLOCK(l) pthread_mutex_unlock(l)
#define BCAST(c) pthread_cond_broadcast(c)
static void TWAIT(cond_t *c, lock_t *l, int ms) {
    struct timespec t; clock_gettime(CLOCK_REALTIME, &t);
    t.tv_nsec += (long)ms * 1000000L; t.tv_sec += t.tv_nsec / 1000000000L; t.tv_nsec %= 1000000000L;
    pthread_cond_timedwait(c, l, &t);
}
#endif
#define LD(x)     __atomic_load_n(&(x), __ATOMIC_ACQUIRE)
#define ST(x, v)  __atomic_store_n(&(x), (v), __ATOMIC_RELEASE)
#define LDS(x)    __atomic_load_n(&(x), __ATOMIC_SEQ_CST)
#define STS(x, v) __atomic_store_n(&(x), (v), __ATOMIC_SEQ_CST)

#define RING        (32u << 20)      /* bytes of records in flight, at most */
#define GXT_MAX_LAG 2                /* frames the game may be ahead of the renderer */
/* Waking a sleeping thread costs both sides a trip through the system (60 a frame, until 0.1.108),
   so the render thread is woken when there is something worth it: this many bytes of commands, a
   frame or a draw-done issued, the game thread going idle (gxt_kick). While it is awake it takes
   whatever is there. */
#define GXT_KICK    (32u << 10)
enum { R_FIFO = 1, R_DIRTY, R_SCALE, R_FILTER, R_ABORT, R_QUIT, R_REPAINT };   /* (R_REPAINT: the Options menu over the paused game) */

int g_gxt_on;                        /* the render thread is running (rt_gx.c, rt_gxrender.c) */
static int gxt_state;                /* 0: not decided yet, 1: on, -1: off */
static uint8_t *ring;
static uint64_t wr, rd;              /* bytes written / consumed, ever (ring offset: % RING) */
static int rsleeping;                /* the render thread waits for records */
static lock_t lk; static cond_t cv_work, cv_done;
static uint64_t frames_issued, frames_done;
uint64_t g_gxt_wait_ns;              /* stats: the game thread waiting for the renderer */

/* ---- events, render thread -> game thread (the PE interrupts) */
#define NEV 1024
static uint32_t evq[NEV]; static uint32_t ev_w, ev_r;
void gxt_event(uint32_t e) {         /* render thread */
    uint32_t w = ev_w;
    while (w - LD(ev_r) >= NEV) plat_idle_wake();          /* (never in practice: the game takes them) */
    evq[w % NEV] = e; ST(ev_w, w + 1);
    plat_idle_wake();
}
int gxt_events_waiting(void) { return g_gxt_on && LD(ev_w) != ev_r; }
void gx_pe_event(uint32_t e);        /* rt_gx.c: raise it */
void gxt_poll_events(void) {          /* game thread (hw_update) */
    if (!g_gxt_on) return;
    uint32_t w = LD(ev_w);
    while (ev_r != w) { gx_pe_event(evq[ev_r % NEV]); ST(ev_r, ev_r + 1); }
}

/* ---- the ring */
static uint64_t kicked;              /* (game thread) wr when the render thread was last told */
static void wake_renderer(void) { kicked = wr; if (LDS(rsleeping)) { perf_count(PC_WAKES); LOCK(&lk); BCAST(&cv_work); UNLOCK(&lk); } }
static void put(uint32_t type, const void *a, uint32_t na, const void *b, uint32_t nb) {
    uint32_t n = na + nb; uint64_t need = 8 + ((n + 7u) & ~7u);
    if (LD(rd) + RING < wr + need) {                        /* full: the renderer is far behind */
        uint64_t t0 = rt_now_ns();
        LOCK(&lk);
        while (LD(rd) + RING < wr + need) { BCAST(&cv_work); TWAIT(&cv_done, &lk, 2); }
        UNLOCK(&lk);
        g_gxt_wait_ns += rt_now_ns() - t0; perf_span_done(PS_WAIT, t0, "the ring to the render thread is full");
    }
    perf_count(PC_PUTS);
    uint32_t hdr[2] = {type, n};
    uint64_t o = wr % RING;                                 /* (a header never wraps: 8-aligned) */
    memcpy(ring + o, hdr, 8); o = (o + 8) % RING;
    const uint8_t *src[2] = {a, b}; uint32_t len[2] = {na, nb};
    for (int k = 0; k < 2; k++) {
        uint32_t l = len[k]; const uint8_t *s = src[k];
        while (l) { uint32_t c = (uint32_t)(RING - o); if (c > l) c = l; memcpy(ring + o, s, c); s += c; l -= c; o = (o + c) % RING; }
    }
    STS(wr, wr + need);
    if (wr - kicked >= GXT_KICK) wake_renderer();
}
void gxt_kick(void) { if (g_gxt_on && kicked != wr) wake_renderer(); }
void gxt_fifo(const uint8_t *p, uint32_t n) { if (n) put(R_FIFO, p, n, NULL, 0); }
void gxt_cmd(int type, uint32_t a, uint32_t b) { uint32_t v[2] = {a, b}; put((uint32_t)type, v, 8, NULL, 0); if (type != GXT_DIRTY) gxt_kick(); }

/* ---- the render thread */
void gx_render_feed(const uint8_t *p, uint32_t n);          /* rt_gx.c */
void gx_render_feed_abort(void);
void gx_mark_dirty(uint32_t addr, uint32_t len);            /* rt_gxrender.c */
void gx_render_set_scale(int s);
void gx_render_set_filter(int mode);
void gx_render_pause_repaint(void);
int plat_gl_acquire(void);
void plat_gl_release(void);
static volatile int quit_done;
static void render_main(void) {
    perf_thread(PERF_RENDER); plat_prof_thread("render");
    plat_gl_acquire();
    for (;;) {
        uint64_t w = LDS(wr);
        if (rd == w) {                                      /* nothing to do: say so, then wait */
            gx_render_swap();
            if (gx_render_warm_up()) { LOCK(&lk); BCAST(&cv_done); UNLOCK(&lk); continue; }   /* (the shaders known so far: one, then see if there is work) */
            uint64_t t0 = perf_now();
            LOCK(&lk); BCAST(&cv_done);
            STS(rsleeping, 1);
            if (LDS(wr) == rd) TWAIT(&cv_work, &lk, 50);
            STS(rsleeping, 0);
            UNLOCK(&lk);
            perf_span_done(PS_IDLE, t0, NULL);
            continue;
        }
        uint32_t hdr[2]; uint64_t o = rd % RING;
        memcpy(hdr, ring + o, 8); o = (o + 8) % RING;
        uint32_t n = hdr[1], first = (uint32_t)(RING - o) < n ? (uint32_t)(RING - o) : n;
        uint32_t small[2] = {0, 0};
        if (hdr[0] != R_FIFO) { memcpy(small, ring + o, first); if (first < n) memcpy((uint8_t *)small + first, ring, n - first); }
        switch (hdr[0]) {
        case R_FIFO: gx_render_feed(ring + o, first); if (first < n) gx_render_feed(ring, n - first); break;
        case R_DIRTY: gx_mark_dirty(small[0], small[1]); break;
        case R_SCALE: gx_render_set_scale((int)small[0]); break;
        case R_FILTER: gx_render_set_filter((int)small[0]); break;
        case R_ABORT: gx_render_feed_abort(); break;
        case R_REPAINT: gx_render_pause_repaint(); break;
        case R_QUIT:
            gx_render_swap();
            plat_gl_release();
            ST(rd, rd + 8 + ((n + 7u) & ~7u));
            LOCK(&lk); quit_done = 1; BCAST(&cv_done); UNLOCK(&lk);
            return;
        }
        ST(rd, rd + 8 + ((n + 7u) & ~7u));
    }
}
#ifdef _WIN32
static DWORD WINAPI render_entry(LPVOID p) { (void)p; render_main(); return 0; }
#else
static void *render_entry(void *p) { (void)p; render_main(); return NULL; }
#endif

/* on first use (rt_gx.c): decide, and start it */
extern int g_det, g_gx_software, g_null_render;
int gxt_wanted(void) {
    if (gxt_state) return gxt_state > 0;
    gxt_state = -1;
    const char *e = getenv("RT_GXTHREAD");
    extern int gl_active(void);
    const char *why = (e && *e == '0') ? "RT_GXTHREAD=0" : g_det ? "deterministic mode" : !gl_active() ? "not the OpenGL renderer" :
                      plat_parallel_threads() < 2 ? "one core" : NULL;
    if (why) { rt_log("gxt", "graphics on the game thread (%s)", why); return 0; }
    if (!ring) ring = malloc(RING);
    if (!ring) return 0;
#ifdef _WIN32
    InitializeSRWLock(&lk); InitializeConditionVariable(&cv_work); InitializeConditionVariable(&cv_done);
#else
    pthread_mutex_init(&lk, NULL); pthread_cond_init(&cv_work, NULL); pthread_cond_init(&cv_done, NULL);
#endif
    plat_gl_release();                                      /* the GL context goes to the render thread */
    g_gxt_on = 1; gxt_state = 1; quit_done = 0;
#ifdef _WIN32
    HANDLE h = CreateThread(NULL, 1 << 20, render_entry, NULL, 0, NULL);
    if (!h) { g_gxt_on = 0; gxt_state = -1; plat_gl_acquire(); return 0; }
    SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL); CloseHandle(h);
#else
    pthread_t t; pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 1 << 20);
    if (pthread_create(&t, &at, render_entry, NULL)) { g_gxt_on = 0; gxt_state = -1; plat_gl_acquire(); return 0; }
    pthread_detach(t);
#endif
    gx_fifo_thread_changed();
    rt_log("gxt", "graphics on a render thread of their own (RT_GXTHREAD=0: on the game thread)");
    return 1;
}

/* everything issued executed, the renderer parked (game thread) */
void gx_fifo_push_all(void);                                /* rt_gx.c: the batch it holds */
void gxt_sync(void) {
    if (!g_gxt_on) return;
    gx_fifo_push_all();
    if (LDS(rd) == wr) return;
    uint64_t t0 = rt_now_ns();
    LOCK(&lk);
    while (LDS(rd) != wr) { BCAST(&cv_work); TWAIT(&cv_done, &lk, 2); }
    UNLOCK(&lk);
    g_gxt_wait_ns += rt_now_ns() - t0; perf_span_done(PS_WAIT, t0, "gxt_sync: everything drawn");
}
/* back to the game thread for good */
void gxt_stop(void) {
    if (!g_gxt_on) return;
    gxt_sync();
    gxt_poll_events();
    put(R_QUIT, NULL, 0, NULL, 0);
    LOCK(&lk); while (!quit_done) { BCAST(&cv_work); TWAIT(&cv_done, &lk, 2); } UNLOCK(&lk);
    g_gxt_on = 0; gxt_state = -1;
    plat_gl_acquire();
    void gx_fifo_take_back(void); gx_fifo_take_back();      /* (the start of a command it hadn't all of) */
    gx_fifo_thread_changed();
    rt_log("gxt", "graphics back on the game thread");
}
/* a render thread again, if this PC gets one (gxt_wanted decides at the next chance) */
void gxt_again(void) { if (!g_gxt_on) gxt_state = 0; }

/* frames: issued by the game (GXCopyDisp), shown by the renderer (its copy to the XFB) */
void gxt_frame_done(void) { uint64_t f = frames_done + 1; ST(frames_done, f); LOCK(&lk); BCAST(&cv_done); UNLOCK(&lk); }
void gxt_frame_issued(void) {
    if (!g_gxt_on) return;
    frames_issued++;
    gx_fifo_push_all(); gxt_kick();
    if (frames_issued - LD(frames_done) <= GXT_MAX_LAG) return;
    uint64_t t0 = rt_now_ns();
    LOCK(&lk);
    while (frames_issued - LD(frames_done) > GXT_MAX_LAG) { BCAST(&cv_work); TWAIT(&cv_done, &lk, 2); }
    UNLOCK(&lk);
    g_gxt_wait_ns += rt_now_ns() - t0; perf_span_done(PS_WAIT, t0, "GXT_MAX_LAG frames ahead of the render thread");
}
