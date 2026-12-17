/* rt_perf.c - where each frame's time goes: a row per frame and a trace of the slow ones.
 *
 * Off unless asked for (settings.ini perf_log = 1, or RT_PERF=1); off, every hook is one test.
 * On, it writes into the game folder, from a background thread:
 *   nsmbw_perf.csv       a line per frame: how long it was, what the game thread and the render
 *                        thread spent it on, the CPU time Windows gave each, the GPU's time, how
 *                        late the video retrace was raised, the longest oversleep
 *                        (tools/frame_perf.py sums it up: percentiles, a histogram, the parts)
 *   nsmbw_perf_slow.txt  every slow frame (over PERF_SLOW_NS) with what both threads did around it:
 *                        each thing that took PERF_EVENT_NS or more, and every sleep that ended
 *                        PERF_OVERSLEEP_NS or more too late
 *
 * A game thread's frame ends when it issues it (GXCopyDisp), a render thread's when it has shown
 * it. Busy = the frame less the waits (PS_IDLE, PS_SPIN, PS_WAIT). Busy well above the CPU time
 * means the thread wasn't running: Windows had given its core to something else. */
#include "rt.h"
#include "rt_perf.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

#define PERF_SLOW_NS      20000000ull     /* a frame longer than this goes into the slow list */
#define PERF_EVENT_NS     300000ull       /* what took at least this long is kept for it */
#define PERF_OVERSLEEP_NS 1000000ull      /* a sleep that ended this much too late is, too */
#define PERF_AROUND_NS    20000000ull     /* the list starts this long before the slow frame */
#define PERF_ROWS         4096            /* frames kept until they are written (over a minute) */
#define PERF_EVENTS       4096
#define PERF_GPU_MAX_NS   10000000000ull  /* (llvmpipe sometimes answers nonsense) */
#define PERF_SETTLE       16              /* a frame is written once it is this many frames old (the GPU's time comes late) */
#define PERF_WRITE_US     500000
#define G_NOW_SCENE       0x80428732u     /* (as rt_menu.c) the game's current scene */

int g_perf_on;
uint32_t g_perf_n[PC_COUNT];              /* (the render thread counts PC_DRAWS, the game thread the others) */
static const char *const span_name[PS_COUNT] = {"idle", "spin", "wait", "audio", "remotes", "pump", "file", "log", "drawdone", "sync", "copy", "present", "shader", "texture"};

typedef struct {
    uint64_t frame, end, ns, cpu;         /* number, when it ended, how long it took, CPU time in it */
    uint64_t span[PS_COUNT];
    uint64_t late, oversleep, gpu;        /* the latest retrace, the longest oversleep, the GPU */
    uint32_t n[PC_COUNT], fields, scene;
} perf_row;
typedef struct { uint64_t t0, ns, wanted; const char *what; int span; } perf_event;
static struct {
    perf_row row[PERF_ROWS], cur;
    perf_event ev[PERF_EVENTS];
    uint64_t nrow, nev;                   /* ever (the writer reads them: released after the entry). Both threads count the same GXCopyDisps */
    uint64_t cpu0; uint32_t n0[PC_COUNT];   /* at the end of its last frame */
} T[PERF_THREADS];
static _Thread_local int me;              /* 1 + PERF_...; 0: a thread that isn't measured */

/* the CPU time this thread has had, in ticks of cpu_tick_ns */
static double cpu_tick_ns = 1;
static uint64_t cpu_ticks(void) {
#ifdef _WIN32
    static uint64_t c0, t0;                /* (cycles of the time stamp counter: measured against our own clock) */
    ULONG64 cyc = 0; QueryThreadCycleTime(GetCurrentThread(), &cyc);
    uint64_t c = __builtin_ia32_rdtsc(), t = rt_now_ns();
    if (!c0) { c0 = c; t0 = t; cpu_tick_ns = 0; }
    else if (c > c0 && t - t0 > 100000000ull) cpu_tick_ns = (double)(t - t0) / (double)(c - c0);
    return cyc;
#else
    struct timespec t; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
#endif
}

void perf_thread(int thread) { me = thread + 1; }
int perf_thread_id(void) { return me - 1; }
void perf_span_end(perf_span s, uint64_t t0, uint64_t wanted, const char *what) {
    if (!me || !t0) return;
    uint64_t now = rt_now_ns(), ns = now > t0 ? now - t0 : 0;
    perf_row *c = &T[me - 1].cur;
    c->span[s] += ns;
    uint64_t over = wanted && ns > wanted ? ns - wanted : 0;
    if (over > c->oversleep) c->oversleep = over;
    if (s < PS_WAITS ? over < PERF_OVERSLEEP_NS && !(s == PS_WAIT && !wanted && ns >= PERF_EVENT_NS) : ns < PERF_EVENT_NS) return;
    uint64_t n = T[me - 1].nev;
    T[me - 1].ev[n % PERF_EVENTS] = (perf_event){t0, ns, wanted, what, (int)s};
    __atomic_store_n(&T[me - 1].nev, n + 1, __ATOMIC_RELEASE);
}
void perf_retrace(uint64_t late) { if (!g_perf_on) return; perf_row *c = &T[PERF_GAME].cur; c->fields++; if (late > c->late) c->late = late; }
uint64_t perf_frames(int thread) { return T[thread].nrow; }
void perf_gpu(uint64_t frame, uint64_t ns) { perf_row *r = &T[PERF_RENDER].row[frame % PERF_ROWS]; if (r->frame == frame && ns < PERF_GPU_MAX_NS) r->gpu = ns; }
void perf_frame(int thread) {
    if (!g_perf_on) return;
    perf_row *c = &T[thread].cur;
    uint64_t now = rt_now_ns(), cpu = cpu_ticks(), frame = T[thread].nrow + 1;
    c->frame = frame; c->ns = c->end ? now - c->end : 0; c->end = now;
    c->cpu = T[thread].cpu0 ? (uint64_t)((double)(cpu - T[thread].cpu0) * cpu_tick_ns) : 0; T[thread].cpu0 = cpu;
    for (int i = 0; i < PC_COUNT; i++) { c->n[i] = g_perf_n[i] - T[thread].n0[i]; T[thread].n0[i] = g_perf_n[i]; }
    if (thread == PERF_GAME) c->scene = R16(G_NOW_SCENE);
    T[thread].row[frame % PERF_ROWS] = *c;
    __atomic_store_n(&T[thread].nrow, frame, __ATOMIC_RELEASE);
    memset(c, 0, sizeof *c); c->end = now;
}

/* ------------------------------------------------------------------ writing (a background thread) */
static FILE *f_csv, *f_slow;
#define MS(ns) ((double)(ns) / 1e6)
static uint64_t busy(const perf_row *r) { uint64_t w = r->span[PS_IDLE] + r->span[PS_SPIN] + r->span[PS_WAIT]; return r->ns > w ? r->ns - w : 0; }
static void write_events(int th, const char *who, uint64_t from, uint64_t to, uint64_t zero) {
    uint64_t n = __atomic_load_n(&T[th].nev, __ATOMIC_ACQUIRE), i = n > PERF_EVENTS - 64 ? n - (PERF_EVENTS - 64) : 0;
    for (; i < n; i++) {
        perf_event e = T[th].ev[i % PERF_EVENTS];
        if (e.t0 + e.ns < from || e.t0 > to) continue;
        fprintf(f_slow, "    %+7.2f ms  %-6s %-8s %6.2f ms", ((double)e.t0 - (double)zero) / 1e6, who, span_name[e.span], MS(e.ns));
        if (e.wanted) fprintf(f_slow, " (asked for %.2f)", MS(e.wanted));
        fprintf(f_slow, "%s%s\n", e.what ? "  " : "", e.what ? e.what : "");
    }
}
static void write_row(uint64_t f) {
    const perf_row *g = &T[PERF_GAME].row[f % PERF_ROWS], *r = &T[PERF_RENDER].row[f % PERF_ROWS];
    static const perf_row none;
    if (g->frame != f) return;
    if (r->frame != f) r = &none;                          /* (no render thread: its spans are in the game thread's row) */
    fprintf(f_csv, "%llu,%u,%u,%.3f,%.3f,%.3f,%.3f,%.3f", (unsigned long long)f, g->scene, g->fields, MS(g->ns), MS(busy(g)), MS(g->cpu), MS(g->late), MS(g->oversleep));
    for (int s = 0; s < PS_COUNT; s++) fprintf(f_csv, ",%.3f", MS(g->span[s]));
    fprintf(f_csv, ",%.3f,%.3f,%.3f,%.3f", MS(r->ns), MS(busy(r)), MS(r->cpu), MS(r->gpu));
    for (int s = 0; s < PS_COUNT; s++) fprintf(f_csv, ",%.3f", MS(r->span[s]));
    for (int i = 0; i < PC_COUNT; i++) fprintf(f_csv, ",%u", i == PC_DRAWS && r != &none ? r->n[i] : g->n[i]);
    fputc('\n', f_csv);
    if (g->ns > PERF_SLOW_NS || r->ns > PERF_SLOW_NS) {
        uint64_t t0 = g->end - g->ns, t1 = r->end > g->end ? r->end : g->end;
        fprintf(f_slow, "frame %llu (scene %u): game thread %.1f ms over %u fields, busy %.2f, on the CPU %.2f, latest retrace +%.2f | render thread %.1f ms, busy %.2f, on the CPU %.2f, GPU %.2f\n",
                (unsigned long long)f, g->scene, MS(g->ns), g->fields, MS(busy(g)), MS(g->cpu), MS(g->late), MS(r->ns), MS(busy(r)), MS(r->cpu), MS(r->gpu));
        write_events(PERF_GAME, "game", t0 - PERF_AROUND_NS, t1, t0);
        write_events(PERF_RENDER, "render", t0 - PERF_AROUND_NS, t1, t0);
    }
}
static void write_rows(uint64_t settle) {
    static uint64_t next = 1;
    uint64_t last = __atomic_load_n(&T[PERF_GAME].nrow, __ATOMIC_ACQUIRE);
    if (last < next) return;
    if (last - next >= PERF_ROWS) next = last - PERF_ROWS + 64;   /* (fell behind: frames lost) */
    for (; next + settle <= last; next++) write_row(next);
    fflush(f_csv); fflush(f_slow);
}
static volatile int writing;
static void writer(void *unused) {
    (void)unused;
    for (;;) {
        plat_thread_sleep_us(PERF_WRITE_US);
        if (!__atomic_exchange_n(&writing, 1, __ATOMIC_ACQUIRE)) { write_rows(PERF_SETTLE); __atomic_store_n(&writing, 0, __ATOMIC_RELEASE); }
    }
}
void perf_finish(void) {                                   /* (the game closes: what is left) */
    if (!g_perf_on) return;
    for (int i = 0; i < 100 && __atomic_exchange_n(&writing, 1, __ATOMIC_ACQUIRE); i++) plat_thread_sleep_us(10000);
    write_rows(0);
}
void perf_start(void) {
    perf_thread(PERF_GAME);                                /* (plat_init runs on the game thread) */
    if (!rt_env_on("RT_PERF") && !rt_setting("perf_log", 0)) return;
    char p[1200];
    snprintf(p, sizeof p, "%s/nsmbw_perf.csv", g_root); f_csv = fopen(p, "w");
    snprintf(p, sizeof p, "%s/nsmbw_perf_slow.txt", g_root); f_slow = fopen(p, "w");
    if (!f_csv || !f_slow) { rt_log("perf", "can't write %s", p); return; }
    extern const char *rt_version(void);
    fprintf(f_slow, "# nsmbw %s: frames over %llu ms. Times from the start of the frame; what took %.1f ms or more, sleeps that ended %.0f ms or more too late\n",
            rt_version(), (unsigned long long)(PERF_SLOW_NS / 1000000), MS(PERF_EVENT_NS), MS(PERF_OVERSLEEP_NS));
    fprintf(f_csv, "frame,scene,fields,g_ms,g_busy,g_cpu,retrace_late,oversleep");
    for (int s = 0; s < PS_COUNT; s++) fprintf(f_csv, ",g_%s", span_name[s]);
    fprintf(f_csv, ",r_ms,r_busy,r_cpu,gpu");
    for (int s = 0; s < PS_COUNT; s++) fprintf(f_csv, ",r_%s", span_name[s]);
    fprintf(f_csv, ",polls,hw,remotes,sleeps,puts,wakes,draws\n");
    g_perf_on = 1;
    atexit(perf_finish);
    plat_thread_start(writer, NULL);
    rt_log("perf", "frame log on: %s/nsmbw_perf.csv, nsmbw_perf_slow.txt", g_root);
}
