/* rt_threads.c - tiny worker pool for parallel loops (used by the renderer).
 *
 * A loop wakes only as many workers as it has use for, and they take its steps from one atomic word
 * (job: which loop, how many steps, the next one). Until 0.1.108 every loop woke all 15 workers and
 * every step took a lock twice, which for the few dozen microseconds of vertex work a frame has
 * cost more than the workers saved. */
#include "rt.h"
#include "rt_threads.h"
#ifdef _WIN32
#include <windows.h>
typedef SRWLOCK lock_t; typedef CONDITION_VARIABLE cond_t;
#define LOCK(l) AcquireSRWLockExclusive(l)
#define UNLOCK(l) ReleaseSRWLockExclusive(l)
#define WAIT(c, l) SleepConditionVariableSRW(c, l, INFINITE, 0)
#define BCAST(c) WakeAllConditionVariable(c)
#define WAKE(c) WakeConditionVariable(c)
static int ncpu(void) { SYSTEM_INFO si; GetSystemInfo(&si); return (int)si.dwNumberOfProcessors; }
#else
#include <pthread.h>
#include <unistd.h>
typedef pthread_mutex_t lock_t; typedef pthread_cond_t cond_t;
#define LOCK(l) pthread_mutex_lock(l)
#define UNLOCK(l) pthread_mutex_unlock(l)
#define WAIT(c, l) pthread_cond_wait(c, l)
#define BCAST(c) pthread_cond_broadcast(c)
#define WAKE(c) pthread_cond_signal(c)
static int ncpu(void) { long n = sysconf(_SC_NPROCESSORS_ONLN); return n > 0 ? (int)n : 1; }
#endif

static lock_t lk; static cond_t cv_job, cv_done;
static int nworkers, started;
static int wanted;                                  /* workers the current loop still waits for (under lk) */
static void (*job_fn)(int, void *); static void *job_arg;
static uint64_t job;                                /* loop number << 32 | steps << 16 | next step */
static uint32_t job_no, job_done;
#define JOB_STEPS_MAX 0xFFFF
#define DONE_SPINS 4000                             /* pauses the caller spends on the last steps before it sleeps (~50 us) */

static void run_tasks(void) {
    uint64_t v = __atomic_load_n(&job, __ATOMIC_ACQUIRE);
    for (;;) {
        uint32_t next = (uint32_t)(v & JOB_STEPS_MAX), n = (uint32_t)(v >> 16 & JOB_STEPS_MAX);
        if (next >= n) return;
        if (!__atomic_compare_exchange_n(&job, &v, v + 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) continue;
        job_fn((int)next, job_arg);                 /* (this loop can't end, nor another begin, before the step is counted) */
        if (__atomic_add_fetch(&job_done, 1, __ATOMIC_ACQ_REL) == n) { LOCK(&lk); BCAST(&cv_done); UNLOCK(&lk); }
        v = __atomic_load_n(&job, __ATOMIC_ACQUIRE);
    }
}
#ifdef _WIN32
static DWORD WINAPI worker(void *p) {
#else
static void *worker(void *p) {
#endif
    (void)p;
    for (;;) {
        LOCK(&lk);
        while (wanted <= 0) WAIT(&cv_job, &lk);
        wanted--;
        UNLOCK(&lk);
        run_tasks();
    }
    return 0;
}
static void start(void) {
    started = 1;
#ifdef _WIN32
    InitializeSRWLock(&lk); InitializeConditionVariable(&cv_job); InitializeConditionVariable(&cv_done);
#else
    pthread_mutex_init(&lk, NULL); pthread_cond_init(&cv_job, NULL); pthread_cond_init(&cv_done, NULL);
#endif
    nworkers = ncpu() - 1; if (nworkers > 15) nworkers = 15;
    const char *e = getenv("RT_THREADS"); if (e) nworkers = atoi(e) - 1;
    if (nworkers < 0) nworkers = 0;
    for (int i = 0; i < nworkers; i++) {
#ifdef _WIN32
        CreateThread(NULL, 1 << 20, worker, NULL, 0, NULL);
#else
        pthread_t t; pthread_create(&t, NULL, worker, NULL); pthread_detach(t);
#endif
    }
    rt_log("threads", "renderer using %d threads", nworkers + 1);
}
void plat_parallel_for_n(int n, int helpers, void (*fn)(int, void *), void *arg) {
    if (!started) start();
    if (helpers > nworkers) helpers = nworkers;
    if (helpers > n - 1) helpers = n - 1;
    if (helpers <= 0 || n > JOB_STEPS_MAX) { for (int i = 0; i < n; i++) fn(i, arg); return; }
    job_fn = fn; job_arg = arg; __atomic_store_n(&job_done, 0, __ATOMIC_RELAXED);
    __atomic_store_n(&job, (uint64_t)++job_no << 32 | (uint64_t)n << 16, __ATOMIC_RELEASE);
    LOCK(&lk); wanted = helpers; UNLOCK(&lk);
    for (int i = 0; i < helpers; i++) WAKE(&cv_job);
    run_tasks();
    for (int i = 0; i < DONE_SPINS && __atomic_load_n(&job_done, __ATOMIC_ACQUIRE) < (uint32_t)n; i++) __builtin_ia32_pause();
    if (__atomic_load_n(&job_done, __ATOMIC_ACQUIRE) == (uint32_t)n) return;
    LOCK(&lk);
    while (__atomic_load_n(&job_done, __ATOMIC_ACQUIRE) < (uint32_t)n) WAIT(&cv_done, &lk);
    UNLOCK(&lk);
}
void plat_parallel_for(int n, void (*fn)(int, void *), void *arg) { plat_parallel_for_n(n, n, fn, arg); }
int plat_parallel_threads(void) { if (!started) start(); return nworkers + 1; }

/* ------------------------------------------------------------------ files written in the background
   Appending to a file opens it, which Windows may take milliseconds over (a virus scanner looks at
   it, the disk sleeps): the threads a frame waits for hand the bytes over instead. One thread
   writes them, in order. */
typedef struct append { struct append *next; char path[1200]; uint8_t head[32]; size_t nhead, n; void *data; } append;
static append *ap_first, *ap_last;                  /* under ap_lk */
static lock_t ap_lk; static cond_t ap_cv; static volatile int ap_state, ap_busy;   /* ap_state: 0 not started, 1 starting, 2 on */
static void append_now(const append *a) {
    FILE *f = fopen(a->path, "r+b");
    if (f) fseek(f, 0, SEEK_END);
    else { f = fopen(a->path, "wb"); if (!f) return; fwrite(a->head, 1, a->nhead, f); }
    fwrite(a->data, 1, a->n, f); fclose(f);
}
static void append_thread(void *unused) {
    (void)unused;
    for (;;) {
        LOCK(&ap_lk);
        ap_busy = 0;
        while (!ap_first) WAIT(&ap_cv, &ap_lk);
        append *a = ap_first; ap_first = a->next; if (!ap_first) ap_last = NULL;
        ap_busy = 1;
        UNLOCK(&ap_lk);
        append_now(a); free(a->data); free(a);
    }
}
void plat_file_append(const char *path, const void *head, size_t nhead, void *data, size_t n) {
    int none = 0;
    if (__atomic_compare_exchange_n(&ap_state, &none, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
#ifdef _WIN32
        InitializeSRWLock(&ap_lk); InitializeConditionVariable(&ap_cv);
#else
        pthread_mutex_init(&ap_lk, NULL); pthread_cond_init(&ap_cv, NULL);
#endif
        plat_thread_start(append_thread, NULL);
        __atomic_store_n(&ap_state, 2, __ATOMIC_RELEASE);
    }
    while (__atomic_load_n(&ap_state, __ATOMIC_ACQUIRE) != 2) __builtin_ia32_pause();
    append *a = calloc(1, sizeof *a); if (!a || nhead > sizeof a->head) { free(a); free(data); return; }
    snprintf(a->path, sizeof a->path, "%s", path); memcpy(a->head, head, nhead); a->nhead = nhead; a->data = data; a->n = n;
    LOCK(&ap_lk);
    if (ap_last) ap_last->next = a; else ap_first = a;
    ap_last = a; WAKE(&ap_cv);
    UNLOCK(&ap_lk);
}
void plat_file_append_finish(void) {                /* the game closes: up to a second for what is left */
    if (ap_state != 2) return;
    for (int i = 0; i < 100; i++) {
        LOCK(&ap_lk); int left = ap_first != NULL || ap_busy; UNLOCK(&ap_lk);
        if (!left) return;
        plat_thread_sleep_us(10000);
    }
}
