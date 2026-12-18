/* tools/coverage/rt_cov.c - the counters of a coverage build (build_cov.sh). With RT_COVERAGE_OUT=<file>
 * a thread writes every entered function ("ADDRESS COUNT") to <file> every 5 seconds (the runs end by
 * a timeout's SIGTERM, which RT_GM_VERIFY's own handler takes). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
uint32_t ppc_cov[0x400000];
static void dump(const char *path) {
    char tmp[512]; snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = fopen(tmp, "w"); if (!f) return;
    for (uint32_t i = 0; i < 0x400000; i++) if (ppc_cov[i]) fprintf(f, "%08X %u\n", 0x80000000u | (i << 4), ppc_cov[i]);
    fclose(f); rename(tmp, path);
}
static const char *out_path;
__attribute__((destructor)) static void cov_end(void) { if (out_path) dump(out_path); }   /* (a run that ends by itself, RT_DET_STOP: the exact counts) */
static void *loop(void *p) { for (;;) { sleep(5); dump((const char *)p); } return 0; }
__attribute__((constructor)) static void cov_start(void) {
    const char *p = getenv("RT_COVERAGE_OUT"); if (!p) return;
    out_path = p;
    pthread_t t; pthread_create(&t, 0, loop, (void *)p); pthread_detach(t);
}
