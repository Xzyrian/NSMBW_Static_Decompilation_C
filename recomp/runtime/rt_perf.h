/* rt_perf.h - where each frame's time goes (rt_perf.c; settings.ini perf_log = 1, or RT_PERF=1) */
#pragma once
#include <stdint.h>

/* the threads a frame passes through, each with its own row per frame */
enum { PERF_GAME, PERF_RENDER, PERF_THREADS };
/* what a thread spends its time on. The waits first: a frame's busy time is all the rest.
   (Spans may lie inside one another - a file read inside "remotes" - and count in both.) */
typedef enum {
    PS_IDLE, PS_SPIN, PS_WAIT,                          /* asleep / spinning toward the retrace / waiting for the other thread or for work */
    PS_WAITS,
    PS_AUDIO = PS_WAITS, PS_REMOTES, PS_PUMP, PS_FILE, PS_LOG, PS_DRAWDONE,   /* the game thread's (the last: from GXDrawDone's command to its answer) */
    PS_SYNC, PS_COPY, PS_PRESENT, PS_SHADER, PS_TEXTURE,         /* the render thread's */
    PS_COUNT
} perf_span;
enum { PC_POLLS, PC_HW, PC_REMOTES, PC_SLEEPS, PC_PUTS, PC_WAKES, PC_DRAWS, PC_COUNT };   /* counters: poll points, those where something was due, looks at the
                                                          remotes, sleeps, FIFO batches to the render thread, times it had to be woken, draws */

extern int g_perf_on;                                   /* 0: every call below costs one test */
extern uint32_t g_perf_n[PC_COUNT];
uint64_t rt_now_ns(void);
void perf_finish(void);                                 /* closing: the rest written */
void perf_start(void);                                  /* plat_init: is it asked for? */
void plat_prof_thread(const char *name);                /* (rt_plat_*.c) the sampling profiler watches this thread too */
int perf_thread_id(void);                               /* PERF_GAME / PERF_RENDER, -1: another */
void perf_thread(int thread);                           /* this thread is ... */
void perf_span_end(perf_span s, uint64_t t0, uint64_t wanted_ns, const char *what);   /* from t0 until now (wanted: how long a sleep was meant to be) */
void perf_frame(int thread);                            /* this thread is done with its part of a frame */
uint64_t perf_frames(int thread);                       /* how many it has done */
void perf_retrace(uint64_t late_ns);                    /* a video field began, this much after it was due */
void perf_gpu(uint64_t frame, uint64_t ns);             /* the GPU's time for a frame (known a few frames later) */
static inline uint64_t perf_now(void) { return g_perf_on ? rt_now_ns() : 0; }
static inline void perf_span_done(perf_span s, uint64_t t0, const char *what) { if (g_perf_on) perf_span_end(s, t0, 0, what); }
static inline void perf_count(int c) { if (g_perf_on) g_perf_n[c]++; }
