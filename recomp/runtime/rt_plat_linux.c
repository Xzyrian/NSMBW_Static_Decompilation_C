/* rt_plat_linux.c - headless Linux platform: ucontext fibers, frames dumped as PPM files. */
#define _GNU_SOURCE
#include "rt.h"
#include "rt_perf.h"
#include "rt_threads.h"
#include <ucontext.h>
#include <time.h>
#include <dlfcn.h>
#include <sys/mman.h>
#include <signal.h>
#include <unistd.h>
#include <execinfo.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <ucontext.h>

/* (guest thread fibers: rt_state.c) */

extern uint64_t g_vi_fields, g_gx_draws, g_gx_cmds, g_frames_presented;
static uint64_t rt_prof_buf[1 << 20]; static volatile int prof_n;
static void on_prof(int sig, siginfo_t *si, void *uc) {
    (void)sig; (void)si;
    if (prof_n < (1 << 20)) rt_prof_buf[prof_n++] = (uint64_t)((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP];
}
static void prof_dump(void) {
    char p[1200]; snprintf(p, sizeof p, "%s/profile_samples.txt", g_root);
    FILE *f = fopen(p, "w"); if (!f) return;
    for (int i = 0; i < prof_n; i++) fprintf(f, "%llx\n", (unsigned long long)rt_prof_buf[i]);
    fclose(f);
}
static void on_alarm(int sig) {
    (void)sig;
    prof_dump();
    void *bt[64]; int n = backtrace(bt, 64);
    fprintf(stderr, "host backtrace (addr2line -f -e out/nsmbw):");
    for (int i = 0; i < n; i++) fprintf(stderr, " %p", bt[i]);
    fprintf(stderr, "\n");
    fprintf(stderr, "\n*** watchdog: %llu VI fields, %llu GX cmds, %llu draws\n",
            (unsigned long long)g_vi_fields, (unsigned long long)g_gx_cmds, (unsigned long long)g_gx_draws);
    rt_dump_trace();
    _exit(2);
}
static void on_segv(int sig) {
    fprintf(stderr, "\n*** host signal %d\n", sig);
    rt_dump_trace();
    _exit(3);
}

/* NSMBW_PROFILE=1: SIGPROF sampler (1 kHz of CPU time); leaf addresses -> nsmbw_profile.txt on exit */
#define LPROF_N 65536
#define LPROF_THREADS 3                       /* the game thread, the render thread, all others */
static uintptr_t lprof_pc[LPROF_THREADS][LPROF_N]; static uint32_t lprof_cnt[LPROF_THREADS][LPROF_N]; static uint64_t lprof_samples[LPROF_THREADS];
static void prof_sig(int sig, siginfo_t *si, void *uc) {
    (void)sig; (void)si;
    uintptr_t pc = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP];
    uint32_t h = (uint32_t)(pc * 2654435761u) & (LPROF_N - 1);
    int t = perf_thread_id(); if (t < 0) t = LPROF_THREADS - 1;
    for (int k = 0; k < 64; k++) { uint32_t i = (h + k) & (LPROF_N - 1);
        if (lprof_pc[t][i] == pc) { lprof_cnt[t][i]++; break; }
        if (!lprof_pc[t][i]) { lprof_pc[t][i] = pc; lprof_cnt[t][i] = 1; break; } }
    lprof_samples[t]++;
}
static void prof_write(void) {
    char p[1200]; snprintf(p, sizeof p, "%s/nsmbw_profile.txt", g_root);
    FILE *f = fopen(p, "w"); if (!f) return;
    fprintf(f, "# samples (1 ms of CPU time each): game thread %llu, render thread %llu, others %llu | frames %llu\n# columns: count address 0 thread (tools/profile_report.py names them)\n",
            (unsigned long long)lprof_samples[0], (unsigned long long)lprof_samples[1], (unsigned long long)lprof_samples[2], (unsigned long long)g_frames_presented);
    for (int t = 0; t < LPROF_THREADS; t++) for (int i = 0; i < LPROF_N; i++) if (lprof_cnt[t][i]) {
        Dl_info d; int lib = dladdr((void *)lprof_pc[t][i], &d) && d.dli_fname && strstr(d.dli_fname, ".so");
        fprintf(f, "%u %lX 0 %d %s%s%s\n", lprof_cnt[t][i], (unsigned long)lprof_pc[t][i], t, lib ? strrchr(d.dli_fname, '/') ? strrchr(d.dli_fname, '/') + 1 : d.dli_fname : "", lib ? ":" : "", lib && d.dli_sname ? d.dli_sname : ""); }
    fclose(f);
}
static void prof_term(int sig) { (void)sig; prof_write(); perf_finish(); plat_file_append_finish(); _exit(0); }
void plat_prof_thread(const char *name) { (void)name; }   /* (the sampler above tells the threads apart by perf_thread) */
static void prof_start(void) {
    const char *e = getenv("NSMBW_PROFILE");
    if (!(e && *e == '1') && !rt_setting("profile", 0)) return;   /* env var, or "profile = 1" in settings.ini */
    rt_log("profile", "sampler on: writing %s/nsmbw_profile.txt at exit", g_root);
    struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = prof_sig; sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigaction(SIGPROF, &sa, NULL);
    signal(SIGTERM, prof_term); signal(SIGINT, prof_term);
    struct itimerval it = {{0, 1000}, {0, 1000}}; setitimer(ITIMER_PROF, &it, NULL);
}

/* RT_HANGDUMP=sec: dump guest state when no frame was presented for that long */
extern uint64_t g_frames_presented;
#include <pthread.h>
#include <unistd.h>
static void *hang_thread(void *a) {
    int sec = (int)(intptr_t)a; uint64_t last = 0; int still = 0;
    for (;;) { sleep(1); uint64_t f = g_frames_presented; if (f == last && f > 0) { if (++still >= sec) on_alarm(0); } else still = 0; last = f; }
    return 0;
}
void plat_init(void) {
    const char *hd = getenv("RT_HANGDUMP");
    if (hd) { pthread_t t; pthread_create(&t, NULL, hang_thread, (void *)(intptr_t)atoi(hd)); }
    const char *w = getenv("RT_WATCHDOG");
    if (w) { signal(SIGALRM, on_alarm); alarm(atoi(w)); }
    if (getenv("RT_PROFILE")) {
        struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = on_prof; sa.sa_flags = SA_SIGINFO | SA_RESTART;
        sigaction(SIGPROF, &sa, NULL);
        struct itimerval it = {{0, 1000}, {0, 1000}}; setitimer(ITIMER_PROF, &it, NULL);
    }
    signal(SIGSEGV, on_segv); signal(SIGBUS, on_segv); signal(SIGFPE, on_segv);
    prof_start(); perf_start();
    input_trace_on(); input_sim_start();
}
static int frame_no;
void plat_present(const uint32_t *rgba, int w, int h) {
    frame_no++;
    const char *every = getenv("RT_DUMP_EVERY");
    int n = every ? atoi(every) : 60;
    if (n <= 0 || frame_no % n) return;
    { const char *from = getenv("RT_DUMP_FROM"); if (from && frame_no < atoi(from)) return; }   /* first frame to dump */
    const char *dd = getenv("RT_DUMP_DIR"); char p[1200];
    if (dd) snprintf(p, sizeof p, "%s/frame_%05d.ppm", dd, frame_no); else snprintf(p, sizeof p, "%s/frames/frame_%05d.ppm", g_root, frame_no);
    FILE *f = fopen(p, "wb"); if (!f) return;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; i++) { uint32_t c = rgba[i]; fputc((c >> 16) & 0xFF, f); fputc((c >> 8) & 0xFF, f); fputc(c & 0xFF, f); }
    fclose(f);
}
/* the simulated keyboard (rt_input.c RT_KEY_SIM): its key messages handled as Windows' are */
static void fwm_sim(uint32_t mask, int down, uint64_t t);
static void test_keys(void);
int plat_pump(void) {
    static int wm = -1; if (wm < 0) wm = getenv("RT_KEY_SIM_WM") != NULL;   /* (pressed on pretend Wii Remote 0 instead: RT_FAKE_WM) */
    uint32_t m; int down; uint64_t t;
    input_test_stall(1); test_keys();
    while (input_sim_next(&m, &down, &t)) { if (wm) fwm_sim(m, down, t); else input_source_change(INPUT_KEYS, m, down, t); }
    return 1;
}
void plat_thread_sleep_us(unsigned us) { usleep(us); }
int plat_hidden(void) { return 0; }                      /* (Windows only: no window here anyway) */
void plat_thread_urgent(void) {}
/* RT_UNFOCUS="frame:frames" (testing): the window loses the focus then */
int plat_window_focused(void) {
    static long at = -2, len; if (at == -2) { const char *e = getenv("RT_UNFOCUS"); long a = -1; if (e) sscanf(e, "%ld:%ld", &a, &len); at = a; }
    return at < 0 || (long)g_frames_presented < at || (long)g_frames_presented >= at + len;
}
/* RT_KEYS="frame:key hex:frames,..." (testing): keys (Windows virtual key codes) held then, through rt_bind.c */
static void test_keys(void) {
    static const char *spec; static int init; static uint8_t held[256];
    if (!init) { init = 1; spec = getenv("RT_KEYS"); }
    if (!spec) return;
    uint8_t now[256] = {0}; long at, n; unsigned vk;
    for (const char *p = spec; p && sscanf(p, "%ld:%x:%ld", &at, &vk, &n) == 3; p = strchr(p, ',') ? strchr(p, ',') + 1 : "")
        if (vk < 256 && (long)g_frames_presented >= at && (long)g_frames_presented < at + n) now[vk] = 1;
    static int was = 1; int f = plat_window_focused(); if (was && !f) bind_keys_release(); was = f;
    for (int k = 1; k < 256; k++) if (now[k] != held[k]) { held[k] = now[k]; if (f || !now[k]) bind_key_event(k, now[k], rt_now_ns()); }
}
/* RT_GL_PRESENT=1 (testing): frames are "shown" the way Windows shows them (rt_gxgl.inc gl_present)
   in a window of no pixels, instead of read back and dumped */
int plat_gl_present_begin(int *x, int *y, int *w, int *h, int *cw, int *ch) {
    static int on = -1; if (on < 0) on = rt_env_on("RT_GL_PRESENT");
    *x = *y = 0; *w = *cw = 1280; *h = *ch = 960; return on;
}
void *plat_gl_proc(const char *name);
void plat_gl_present_end(void) { static void (*flush)(void); if (!flush) *(void **)&flush = plat_gl_proc("glFlush"); if (flush) flush(); }
/* (woken early by another thread: the render thread's PE interrupts, rt_gxthread.c) */
static pthread_mutex_t idle_lk = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t idle_cv = PTHREAD_COND_INITIALIZER;
static int idle_woken;
#include <sched.h>
void plat_yield(void) { sched_yield(); }
void plat_idle_wake(void) { pthread_mutex_lock(&idle_lk); idle_woken = 1; pthread_cond_signal(&idle_cv); pthread_mutex_unlock(&idle_lk); }
void plat_idle_wait(uint64_t ns) {
    struct timespec t; clock_gettime(CLOCK_REALTIME, &t);
    t.tv_nsec += (long)ns; t.tv_sec += t.tv_nsec / 1000000000L; t.tv_nsec %= 1000000000L;
    pthread_mutex_lock(&idle_lk);
    while (!idle_woken) if (pthread_cond_timedwait(&idle_cv, &idle_lk, &t)) break;
    idle_woken = 0;
    pthread_mutex_unlock(&idle_lk);
}
/* RT_AUTOPRESS="sec:mask[:ms],..." presses buttons at given wall-clock seconds after start (testing) */
uint32_t plat_buttons(void) {
    /* (the script is parsed once: parsing it at every call was half the CPU in profiles) */
    typedef struct { double at, until; uint32_t mask; } press_t;
    static uint64_t t0; static int init, n, fr; static press_t *pr;
    { extern void chars_test_frame(void); chars_test_frame(); }   /* rt_chars.c: RT_SELECT_SCRIPT */
    extern uint32_t g_retro_test_buttons;                 /* rt_retro.c: RT_RETRO_SCRIPT */
    if (!init) {
        init = 1; t0 = rt_now_ns(); fr = getenv("RT_AUTOPRESS_FRAMES") != NULL;
        const char *p = getenv("RT_AUTOPRESS");
        for (int pass = 0; p && pass < 2; pass++) {       /* (count, then fill) */
            const char *q = p; int k = 0;
            while (*q) {
                double at = strtod(q, (char **)&q); if (*q != ':') break; q++;
                uint32_t m = (uint32_t)strtoul(q, (char **)&q, 16); double dur = 0.2;
                if (*q == ':') { q++; dur = strtod(q, (char **)&q) / 1000.0; }
                if (pass) { pr[k].at = at; pr[k].until = at + dur; pr[k].mask = m; }
                k++;
                if (*q == ',') q++; else break;
            }
            if (!pass) { n = k; pr = calloc((size_t)(n ? n : 1), sizeof *pr); }
        }
    }
    if (!pr) return g_retro_test_buttons | input_buttons(INPUT_KEYS);
    double t = (double)(rt_now_ns() - t0) / 1e9;
    { extern uint64_t g_frames_presented; if (fr) t = (double)g_frames_presented / 60.0; }   /* RT_AUTOPRESS_FRAMES=1: seconds of game frames (renderer speed doesn't matter) */
    uint32_t b = 0;
    for (int i = 0; i < n; i++) if (t >= pr[i].at && t < pr[i].until) b |= pr[i].mask;
    return b | g_retro_test_buttons | input_buttons(INPUT_KEYS);
}

/* ------------------------------------------------------------------ OpenGL context (EGL, headless)
 * Surfaceless EGL context for testing the GL renderer without a display (Mesa llvmpipe works). */
static void *(*p_eglGetProcAddress)(const char *);
static unsigned (*egl_make)(void *, void *, void *, void *); static void *egl_dpy, *egl_ctx;
static void *egl_cfg; static void *(*egl_create)(void *, void *, void *, const int *);
void *plat_gl_proc(const char *name) { return p_eglGetProcAddress ? p_eglGetProcAddress(name) : NULL; }
int plat_gl_create(void) {
    void *h = dlopen("libEGL.so.1", RTLD_NOW);
    if (!h) { rt_log("gl", "libEGL.so.1 not found"); return 0; }
    p_eglGetProcAddress = (void *(*)(const char *))dlsym(h, "eglGetProcAddress");
    void *(*getplat)(unsigned, void *, const int *) = (void *(*)(unsigned, void *, const int *))p_eglGetProcAddress("eglGetPlatformDisplayEXT");
    unsigned (*init)(void *, int *, int *) = (unsigned (*)(void *, int *, int *))dlsym(h, "eglInitialize");
    unsigned (*bind)(unsigned) = (unsigned (*)(unsigned))dlsym(h, "eglBindAPI");
    unsigned (*choose)(void *, const int *, void **, int, int *) = (unsigned (*)(void *, const int *, void **, int, int *))dlsym(h, "eglChooseConfig");
    void *(*create)(void *, void *, void *, const int *) = (void *(*)(void *, void *, void *, const int *))dlsym(h, "eglCreateContext");
    unsigned (*make)(void *, void *, void *, void *) = (unsigned (*)(void *, void *, void *, void *))dlsym(h, "eglMakeCurrent");
    if (!getplat || !init || !bind || !choose || !create || !make) return 0;
    void *d = getplat(0x31DD, NULL, NULL);                   /* EGL_PLATFORM_SURFACELESS_MESA */
    int ma, mi; if (!d || !init(d, &ma, &mi)) return 0;
    bind(0x30A2);                                            /* EGL_OPENGL_API */
    const int ca[] = {0x3040, 0x0008, 0x3033, 0, 0x3038};    /* RENDERABLE_TYPE=OPENGL_BIT, SURFACE_TYPE=0 */
    void *cfg = NULL; int n = 0; choose(d, ca, &cfg, 1, &n);
    const int attr[] = {0x3098, 3, 0x30FB, 3, 0x30FD, 1, 0x3038};
    void *c = create(d, n ? cfg : NULL, NULL, attr);
    if (!c || !make(d, NULL, NULL, c)) return 0;
    egl_make = make; egl_dpy = d; egl_ctx = c; egl_cfg = n ? cfg : NULL; egl_create = create;
    return 1;
}
/* a second context for the shader precompiler's thread (rt_gxgl.inc); nothing shared */
void *plat_gl_worker_create(void) {
    if (!egl_dpy || !egl_create) return NULL;
    const int attr[] = {0x3098, 3, 0x30FB, 3, 0x30FD, 1, 0x3038};
    return egl_create(egl_dpy, egl_cfg, NULL, attr);
}
int plat_gl_worker_bind(void *h) { return h && egl_make(egl_dpy, NULL, NULL, h); }
typedef struct { void (*fn)(void *); void *arg; } thread_start_t;
static void *thread_tramp(void *p) { thread_start_t t = *(thread_start_t *)p; free(p); t.fn(t.arg); return NULL; }
/* running a program (rt_selfupdate.c): hidden, its output captured; a console window: Windows only */
int plat_run_hidden(const char *cmdline, char *out, int n) {
    if (n > 0) out[0] = 0;
    char cmd[2048]; snprintf(cmd, sizeof cmd, "%s 2>&1", cmdline);
    FILE *p = popen(cmd, "r");
    if (!p) return -1;
    int got = 0, c;
    while ((c = fgetc(p)) != EOF) if (got < n - 1) out[got++] = (char)c;
    if (n > 0) out[got] = 0;
    int st = pclose(p);
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}
int plat_launch_console(const char *cmdline, const char *dir) { (void)cmdline; (void)dir; return -1; }
void plat_env_set(const char *name, const char *value) { setenv(name, value, 1); }
void plat_thread_start(void (*fn)(void *), void *arg) {     /* a detached background thread */
    thread_start_t *t = malloc(sizeof *t); t->fn = fn; t->arg = arg;
    pthread_t th; if (!pthread_create(&th, NULL, thread_tramp, t)) pthread_detach(th); else free(t);
}
/* the context moves to the render thread and back (rt_gxthread.c) */
int plat_gl_acquire(void) { return egl_make && egl_make(egl_dpy, NULL, NULL, egl_ctx); }
void plat_gl_release(void) { if (egl_make) egl_make(egl_dpy, NULL, NULL, NULL); }

/* audio: RT_AUDIO_WAV=path writes the output to a WAV file (for testing) */
void plat_audio_push(const int16_t *lr, int frames) {
    static FILE *f; static int init; static uint32_t total;
    if (!init) { init = 1; const char *p = getenv("RT_AUDIO_WAV"); if (p && (f = fopen(p, "wb"))) fwrite("RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x02\0\x00\x7d\0\0\0\xf4\x01\0\x04\0\x10\0data\0\0\0\0", 1, 44, f); }
    if (!f) return;
    fwrite(lr, 4, (size_t)frames, f); total += (uint32_t)frames * 4;
    long here = ftell(f); uint32_t riff = total + 36;
    fseek(f, 4, SEEK_SET); fwrite(&riff, 4, 1, f); fseek(f, 40, SEEK_SET); fwrite(&total, 4, 1, f); fseek(f, here, SEEK_SET);
}

/* real Wii Remotes: none on Linux - but for tests, RT_FAKE_WM="n" connects n pretend remotes
   (addresses AABBCC00000i) that answer like real ones (status, memory reads, acks, reporting
   modes), with buttons from RT_FAKE_WM_SCRIPT="remote:frame:buttons hex:frames,..." (remote
   0-7; buttons in report order: 0x0100 2, 0x0200 1, 0x0800 A, 0x0010 +, 0x0008 up...) and
   RT_FAKE_WM_GONE="remote:frame,..." taking one away; RT_FAKE_WM_AT=frame connects them only
   from that frame on (a remote found after the boot). Their LED reports are logged. */
#define FWM 8
static struct { int on; uint8_t mode, cont, leds; uint8_t q[64][23]; int qn[64], nq; uint64_t last_frame; uint16_t last_btn; } fwm[FWM];
static int fwm_n = -1;
static void fwm_push(int i, const uint8_t *r, int n) { input_source_report(INPUT_REMOTE0 + i, r, n); if (fwm[i].nq < 64) { memcpy(fwm[i].q[fwm[i].nq], r, n); fwm[i].qn[fwm[i].nq++] = n; } }
static uint16_t fwm_held;                                       /* (pressed by the simulated keyboard: RT_KEY_SIM_WM) */
static uint16_t fwm_buttons(int i) {
    const char *sp = getenv("RT_FAKE_WM_SCRIPT"); if (!sp) return i == 0 ? fwm_held : 0;
    uint16_t b = 0; const char *p = sp;
    while (*p) {
        long who = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long at = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        uint32_t m = (uint32_t)strtoul(p, (char **)&p, 16); long dur = 10;
        if (*p == ':') { p++; dur = strtol(p, (char **)&p, 10); }
        if (who == i && (long)g_frames_presented >= at && (long)g_frames_presented < at + dur) b |= (uint16_t)m;
        if (*p == ',') p++; else break;
    }
    return b;
}
static void fwm_sim(uint32_t mask, int down, uint64_t t) {    /* a report per change, as a real remote sends them */
    if (fwm_n <= 0 || !fwm[0].on) return;
    if (down) fwm_held |= (uint16_t)mask; else fwm_held &= (uint16_t)~mask;
    uint8_t q[6] = {0x30, fwm_held & 0x1F, (fwm_held >> 8) & 0x9F, 0x80, 0x80, 0x9A};
    if (fwm[0].mode == 0x31) q[0] = 0x31;
    fwm_push(0, q, q[0] == 0x31 ? 6 : 3);
    fwm[0].last_btn = fwm_held; (void)t;
}
static void fwm_init(void) {
    if (fwm_n >= 0) return;
    const char *e = getenv("RT_FAKE_WM"); fwm_n = e ? atoi(e) : 0; if (fwm_n > FWM) fwm_n = FWM;
    for (int i = 0; i < fwm_n; i++) { fwm[i].on = 1; fwm[i].mode = 0x30; }
}
int plat_wm_list(plat_wm_dev *out, int max) {
    fwm_init();
    { static const char *at_ = (const char *)1; if (at_ == (const char *)1) { at_ = getenv("RT_FAKE_WM_AT"); if (at_) for (int i = 0; i < fwm_n; i++) fwm[i].on = 0; }
      if (at_ && (long)g_frames_presented >= atol(at_)) { for (int i = 0; i < fwm_n; i++) if (!fwm[i].on) { fwm[i].on = 1; fwm[i].mode = 0x30; rt_log("fakewm", "remote %d appears", i); } at_ = NULL; } }   /* RT_FAKE_WM_AT=frame: they connect late (testing) */
    const char *gone = getenv("RT_FAKE_WM_GONE");
    for (const char *p = gone; p && *p; ) {
        long who = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long at = strtol(p, (char **)&p, 10);
        if (who >= 0 && who < fwm_n && (long)g_frames_presented >= at && fwm[who].on) { fwm[who].on = 0; rt_log("fakewm", "remote %ld goes away", who); }
        if (*p == ',') p++; else break;
    }
    int n = 0;
    for (int i = 0; i < fwm_n && n < max; i++) if (fwm[i].on) { out[n].id = 100 + i; out[n].addr = 0xAABBCC000000ull + (uint64_t)i; n++; }
    return n;
}
void plat_wm_write(int id, const uint8_t *r, int len) {
    int i = id - 100; if (i < 0 || i >= fwm_n || !fwm[i].on || len < 2) return;
    uint16_t b = fwm_buttons(i); uint8_t b1 = b & 0x1F, b2 = (b >> 8) & 0x9F;
    int ack = r[1] & 0x02;
    switch (r[0]) {
    case 0x11: if (fwm[i].leds != (r[1] >> 4)) rt_log("fakewm", "remote %d lights %c%c%c%c", i, r[1] & 0x10 ? '1' : '0', r[1] & 0x20 ? '1' : '0', r[1] & 0x40 ? '1' : '0', r[1] & 0x80 ? '1' : '0');
        fwm[i].leds = r[1] >> 4; break;
    case 0x12: fwm[i].cont = (r[1] & 4) != 0; fwm[i].mode = len > 2 ? r[2] : 0x30; break;
    case 0x15: { uint8_t q[7] = {0x20, b1, b2, (uint8_t)(fwm[i].leds << 4), 0, 0, 0xC0}; fwm_push(i, q, 7); return; }
    case 0x16: { uint8_t q[5] = {0x22, b1, b2, 0x16, 0}; fwm_push(i, q, 5); return; }
    case 0x17: {
        int left = (r[5] << 8) | r[6]; uint32_t addr = (r[2] << 16) | (r[3] << 8) | r[4];
        int reg = (r[1] & 4) != 0, err = reg && ((addr >> 16) & 0xFE) == 0xA4 ? 7 : 0;
        while (left > 0) { int k = left > 16 ? 16 : left; uint8_t q[22] = {0x21, b1, b2, (uint8_t)(((k - 1) << 4) | err), (uint8_t)(addr >> 8), (uint8_t)addr};
            if (!reg && addr < 0x30) { static const uint8_t cal[0x30] = {0x66,0x6E,0x77,0xB8,0x83,0x71,0x89,0x88,0x30,0,0,0x66,0x6E,0x77,0xB8,0x83,0x71,0x89,0x88,0x30,0,0,0x80,0x80,0x80,0,0x9A,0x9A,0x9A,0,0x40,0xE3,0x80,0x80,0x80,0,0x9A,0x9A,0x9A,0,0x40,0xE3};
                for (int j = 0; j < k && addr + j < 0x30; j++) q[6 + j] = cal[addr + j]; }
            fwm_push(i, q, 22); if (err) break; addr += k; left -= k; }
        return;
    }
    }
    if (ack) { uint8_t q[5] = {0x22, b1, b2, r[0], 0}; fwm_push(i, q, 5); }
    if (r[0] == 0x12) fwm[i].last_btn = 0xFFFF;                 /* report in the new mode */
}
int plat_wm_read(int id, uint8_t *r, int max) {
    int i = id - 100; if (i < 0 || i >= fwm_n || !fwm[i].on) return 0;
    if (!fwm[i].nq) {                                           /* a data report when buttons change / continuous */
        uint16_t b = fwm_buttons(i);
        if (b != fwm[i].last_btn || (fwm[i].cont && g_frames_presented != fwm[i].last_frame)) {
            uint8_t q[22]; memset(q, 0, sizeof q); q[0] = fwm[i].mode; q[1] = b & 0x1F; q[2] = (b >> 8) & 0x9F;
            int n = fwm[i].mode == 0x30 ? 3 : fwm[i].mode == 0x31 ? 6 : fwm[i].mode == 0x33 ? 18 : 22;
            if (n > 3) { q[3] = 0x80; q[4] = 0x80; q[5] = 0x9A; }
            if (n > 6) memset(q + 6, 0xFF, n - 6);
            fwm_push(i, q, n); fwm[i].last_btn = b; fwm[i].last_frame = g_frames_presented;
        }
    }
    if (!fwm[i].nq) return 0;
    int n = fwm[i].qn[0] < max ? fwm[i].qn[0] : max; memcpy(r, fwm[i].q[0], n);
    memmove(fwm[i].q, fwm[i].q + 1, sizeof fwm[i].q[0] * (fwm[i].nq - 1)); memmove(fwm[i].qn, fwm[i].qn + 1, sizeof fwm[i].qn[0] * (fwm[i].nq - 1)); fwm[i].nq--;
    return n;
}
int plat_wm_source(int id) { int i = id - 100; return i >= 0 && i < fwm_n && fwm[i].on ? INPUT_REMOTE0 + i : -1; }
int plat_wm_pair_supported(void) { return 0; }
void plat_wm_pair(int on) { (void)on; }
int plat_wm_pair_state(char *msg, int n) { if (msg && n) snprintf(msg, n, "Pairing isn't available here"); return -1; }
int plat_wm_forget(uint64_t addr) { (void)addr; return 0; }
/* RT_FAKE_WM_PAIRED="frame:remote,...": pretend that fake remote was just paired then */
uint64_t plat_wm_pair_last(unsigned *gen) {
    static const char *spec; static int init; static unsigned g; static uint64_t last;
    if (!init) { init = 1; spec = getenv("RT_FAKE_WM_PAIRED"); }
    for (const char *p = spec; p && *p; ) {
        long at = strtol(p, (char **)&p, 10); if (*p != ':') break; p++;
        long r = strtol(p, (char **)&p, 10);
        if ((long)g_frames_presented >= at && (unsigned)(r + 1) > g) { g = (unsigned)(r + 1); last = 0xAABBCC000000ull + (uint64_t)r; }
        if (*p == ',') p++; else break;
    }
    *gen = g; return last;
}
void plat_set_fullscreen(int on) { (void)on; }
int plat_get_fullscreen(void) { return 0; }
void plat_set_window(int w, int h, int fixed) { (void)w; (void)h; (void)fixed; }
void plat_title_note(const char *note) { static char last[120]; if (note && strcmp(last, note)) { snprintf(last, sizeof last, "%s", note); rt_log("title", "%s", note); } else if (!note) last[0] = 0; }
void plat_restart(void) { rt_log("linux", "restart requested"); exit(0); }
void plat_quit(const char *why) { rt_log("linux", "%s", why); net_shutdown(); plat_file_append_finish(); exit(0); }   /* (no real remotes here) */

/* typed characters (the Online screen's address): none here; tests use RT_NET_JOIN */
/* RT_TYPE="sec:text" (testing): typed on the keyboard from that many seconds of game frames on; '|' = Enter */
int plat_text_char(void) {
    static const char *p; static double at = -1;
    if (at < 0) { const char *e = getenv("RT_TYPE"); at = 1e9; if (e && strchr(e, ':')) { at = atof(e); p = strchr(e, ':') + 1; } }
    extern uint64_t g_frames_presented;
    if (!p || !*p || (double)g_frames_presented / 60.0 < at) return 0;
    char c = *p++; return c == '|' ? 13 : (unsigned char)c;
}
