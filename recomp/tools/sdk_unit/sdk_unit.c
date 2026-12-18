/* sdk_unit.c - built and run by sdk_unit.py: the natives of runtime/rt_sdk_*.c against the
 * recompiled originals, on random input. Exit status 0: no difference. */
#include "rt_sdk.h"
#include "consts.h"                             /* the constants in small data the originals load */
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---- the runtime they need */
uint8_t *g_base;
volatile uint32_t ppc_poll_counter; uint32_t ppc_trace_ring[256], ppc_trace_pos;
static uint32_t polls_seen;                     /* (at which counts, and with which stack pointer) */
void ppc_poll(ppc_context *ctx, uint8_t *base) { polls_seen = polls_seen * 31 + ppc_poll_counter + ctx->r[1]; }
uint32_t mmio_read(uint32_t a, int size) { printf("hardware read %08X\n", a); abort(); }
void mmio_write(uint32_t a, uint32_t v, int size) { printf("hardware write %08X\n", a); abort(); }
int gm_verifying(void) { return 0; }
void gm_verify(const char *name, ppc_context *ctx, uint8_t *base, gm_native_fn native, gm_native_fn orig, const gptr *r, int n, int flags) { abort(); }
void rt_log(const char *tag, const char *fmt, ...) { }
void orig_fn_801A2B10(ppc_context *ctx, uint8_t *base) { abort(); }
#define SAVE(lo) { for (int r = lo; r < 32; r++) st32(base, ctx->r[11] - 4 * (32 - r), ctx->r[r]); }
#define RESTORE(lo) { for (int r = lo; r < 32; r++) ctx->r[r] = ld32(base, ctx->r[11] - 4 * (32 - r)); }
#define REVERB_SAVED 25                         /* (its frame: r25-r31) */
#define DELAY_SAVED  20
void __save_gpr_entry_802DCD58(ppc_context *ctx, uint8_t *base) SAVE(DELAY_SAVED)
void __restore_gpr_entry_802DCDA4(ppc_context *ctx, uint8_t *base) RESTORE(DELAY_SAVED)
void __save_gpr_entry_802DCD6C(ppc_context *ctx, uint8_t *base) SAVE(REVERB_SAVED)
void __restore_gpr_entry_802DCDB8(ppc_context *ctx, uint8_t *base) RESTORE(REVERB_SAVED)

/* ---- random numbers */
static uint32_t seed = 2463534242u;
static uint32_t rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static float rnd_f(float range) { return range * ((int32_t)rnd() / 2147483648.0f); }
static void put_f(uint32_t a, float f) { uint32_t v; memcpy(&v, &f, sizeof v); W32(a, v); }
static double now_ns(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }

static int nan_round, bad;                      /* (rounds with infinities and NaNs in them) */
static float special_f(void) {
    switch (rnd() % 40) {
    case 0: return 0; case 1: return -0.0f; case 2: return 1e-40f; case 3: return 1e-38f; case 4: return 1;
    case 5: return nan_round ? INFINITY : 2; case 6: return nan_round ? NAN : 3; case 7: return nan_round ? 3e38f : 4;
    case 8: case 9: return rnd_f(1e6f); case 10: case 11: return rnd_f(1e-6f);
    default: return rnd_f(10);
    }
}

/* ---- the small functions */
#define GUEST_RAM (64u << 20)
#define SMALL     0x3A000u                      /* what they can reach here */
#define DATA      0x80010000u
#define STACK     0x80008000u
#define SDA2      0x80030000u
#define SDA       0x80038000u
#define SDA_UNIT01 (-24800)                     /* PSMTXConcatArray's {0, 1} */
typedef void (*guest_fn)(ppc_context *, uint8_t *);
static uint8_t before[SMALL], after[SMALL]; static ppc_context c0;

static void one_nan(ppc_context *c, uint8_t *mem) {     /* every NaN the same one */
    for (int i = 0; i < 32; i++) { if (isnan(c->f[i].d)) c->f[i].u = ~0ull; if (isnan(c->ps1[i])) memset(&c->ps1[i], 0xFF, 8); }
    for (uint32_t a = 0; a < SMALL; a += 4) { uint32_t v; memcpy(&v, mem + a, 4); if ((BSWAP32(v) & 0x7FFFFFFFu) > 0x7F800000u) memset(mem + a, 0xFF, 4); }   /* (singles, and doubles' upper halves) */
}
static void compare(const char *name, guest_fn native, guest_fn orig) {
    memcpy(before, g_base, SMALL);
    const uint32_t count0 = rnd(); ppc_context c = c0, d = c0;
    ppc_poll_counter = count0; polls_seen = 0; orig(&c, g_base);
    const uint32_t count1 = ppc_poll_counter, seen1 = polls_seen;
    memcpy(after, g_base, SMALL); memcpy(g_base, before, SMALL);
    ppc_poll_counter = count0; polls_seen = 0; native(&d, g_base);
    if (nan_round) { one_nan(&c, after); one_nan(&d, g_base); }
    if (memcmp(after, g_base, SMALL) || memcmp(&c, &d, sizeof c) || count1 != ppc_poll_counter || seen1 != polls_seen) {
        if (bad++ < 12) {
            uint32_t i = 0; while (i < SMALL && after[i] == g_base[i]) i++;
            printf("%s(%08X, %08X, %08X, %08X) differs:", name, c0.r[3], c0.r[4], c0.r[5], c0.r[6]);
            if (i < SMALL) printf(" memory at %08X", 0x80000000u + i);
            for (int r = 0; r < 32; r++) if (c.r[r] != d.r[r]) printf(" r%d %08X/%08X", r, c.r[r], d.r[r]);
            for (int r = 0; r < 32; r++) if (c.f[r].u != d.f[r].u || memcmp(&c.ps1[r], &d.ps1[r], 8)) printf(" f%d", r);
            printf("%s%s%s%s; polls %u/%u%s\n", c.cr != d.cr ? " cr" : "", c.ctr != d.ctr ? " ctr" : "", c.xer_ca != d.xer_ca ? " ca" : "", c.lr != d.lr ? " lr" : "",
                   count1 - count0, ppc_poll_counter - count0, seen1 != polls_seen ? " (taken elsewhere)" : "");
        }
    }
    memcpy(g_base, before, SMALL);
}
static void cost(const char *name, guest_fn native, guest_fn orig) {
    enum { CALLS = 300000 }; double ns[2];
    for (int m = 0; m < 2; m++) {
        double t = now_ns();
        for (int i = 0; i < CALLS; i++) { static ppc_context c; memcpy(&c, &c0, offsetof(ppc_context, spr)); (m ? native : orig)(&c, g_base); }
        ns[m] = (now_ns() - t) / CALLS;
    }
    printf("  %-22s %7.1f -> %6.1f ns\n", name, ns[0], ns[1]);
}
static void random_registers(void) {
    for (int i = 0; i < 32; i++) { c0.r[i] = rnd(); c0.f[i].d = special_f(); c0.ps1[i] = special_f(); }
    c0.r[1] = STACK; c0.r[2] = SDA2; c0.r[13] = SDA; c0.lr = rnd() & ~3u; c0.ctr = rnd(); c0.cr = rnd(); c0.xer_ca = rnd() & 1; c0.msr = rnd() & 1 ? MSR_EE : 0;
}
#define COMPARE(name) compare(#name, hle_##name, orig_##name)
static void small_functions(int round) {
    random_registers();
    for (uint32_t a = DATA; a < DATA + 0x400; a += 4) put_f(a, special_f());
    for (unsigned i = 0; i < sizeof consts / sizeof *consts; i++) W32(SDA2 + consts[i].off, consts[i].v);
    put_f(SDA + SDA_UNIT01, 0); put_f(SDA + SDA_UNIT01 + 4, 1);
    /* matrices; now and then they overlap */
    for (int i = 3; i < 7; i++) c0.r[i] = DATA + 4 * (rnd() % 4 == 0 ? rnd() % 24 : 48 * (i - 3) + rnd() % 2);
    COMPARE(PSMTXCopy); COMPARE(PSMTXConcat);
    c0.r[6] = 2 + rnd() % 5; COMPARE(fn_801C0610);      /* (how many matrices) */
    /* memory: any alignment, lengths, overlaps in both directions */
    for (uint32_t a = DATA; a < DATA + 0x1800; a += 4) W32(a, rnd());
    c0.r[3] = DATA + 0x800 + rnd() % 64; c0.r[4] = DATA + 0x800 + (rnd() % 2 ? rnd() % 2048 : rnd() % 64);
    if (rnd() % 3 == 0) c0.r[4] = (c0.r[4] & ~7u) | (c0.r[3] & 7);
    c0.r[5] = rnd() % 50 == 0 ? 0 : rnd() % 4 == 0 ? rnd() % 2000 : rnd() % 160;
    COMPARE(memcpy);
    c0.r[4] = rnd() % 20 ? rnd() % 3000 : 0; COMPARE(DCInvalidateRange); COMPARE(DCZeroRange);
    /* square roots: any number, squares, and the ends of a binade */
    uint64_t u = ((uint64_t)rnd() << 32 | rnd()) & 0x7FFFFFFFFFFFFFFFull; double v;
    switch (round % 8) {
    case 0: v = special_f(); memcpy(&u, &v, 8); break;
    case 1: v = rnd() % 1000; v *= v; memcpy(&u, &v, 8); break;
    case 2: v = rnd() % 100000; v *= v / 4294967296.0; memcpy(&u, &v, 8); break;
    case 3: u |= 0x000FFFFFFFFFFFFFull; break;
    case 4: u &= ~0x000FFFFFFFFFFFFFull; break;
    case 5: if (rnd() % 8 == 0) u |= 1ull << 63; break;
    }
    c0.f[1].u = u; COMPARE(fn_802E8620);
}
/* AXFXDelayCallback: random settings and buffers; now and then no aux in / out, or not running */
static void delay(int timed) {
    const uint32_t fx = DATA + 0x100, sets = DATA + 0x200, bufs = DATA + 0x400, lines = DATA + 0x3000;
    nan_round = 0; random_registers(); if (timed) c0.msr = 0;
    const uint32_t length = timed ? 400 : 1 + rnd() % 400;
    for (uint32_t a = DATA; a < DATA + 0x6000; a += 4) W32(a, rnd() % 4 ? (uint32_t)((int32_t)rnd() >> 14) : rnd());
    for (int c = 0; c < 3; c++) {
        W32(fx + 4 * c, lines + 0x800 * c);
        for (int k = 0; k < 3; k++) W32(sets + 16 * k + 4 * c, bufs + 0x200 * (3 * k + c));
    }
    W32(fx + 12, rnd() % length); W32(fx + 16, length);
    for (int o = 24; o <= 48; o += 4) W32(fx + o, o >= 28 && o < 40 ? rnd() >> 8 : rnd() % 129);
    W32(fx + 52, !timed && rnd() % 16 == 0 ? 3 : 0);
    W32(fx + 72, timed || rnd() % 2 ? sets + 16 : 0); W32(fx + 76, timed || rnd() % 2 ? sets + 32 : 0);
    c0.r[3] = sets; c0.r[4] = fx;
}

static void small_costs(void) {
    nan_round = 0; random_registers(); c0.msr = 0;
    for (uint32_t a = DATA; a < DATA + 0x2000; a += 4) put_f(a, 1 + rnd() % 100 / 50.0f);
    for (int i = 3; i < 7; i++) c0.r[i] = DATA + 0x200 * (i - 3);
    for (int i = 0; i < 32; i++) c0.f[i].d = c0.ps1[i] = 1.5;
#define COST(name) cost(#name, hle_##name, orig_##name)
    COST(PSMTXCopy); COST(PSMTXConcat); c0.r[6] = 4; COST(fn_801C0610); COST(fn_802E8620);
    c0.r[5] = 8; cost("memcpy (8 bytes)", hle_memcpy, orig_memcpy); c0.r[5] = 64; cost("memcpy (64)", hle_memcpy, orig_memcpy); c0.r[5] = 512; cost("memcpy (512)", hle_memcpy, orig_memcpy);
    c0.r[4] = 512; COST(DCInvalidateRange);
    delay(1); cost("fn_801A5C10 (delay)", hle_fn_801A5C10, orig_fn_801A5C10);
}

/* ---- the reverb (AXFXReverbHiExpCallback) on random AXFX_REVERBHI_EXP blocks */
#define REVERB_RAM (24u << 20)
#define FX      0x80100000u
#define LINES   0x80200000u
#define SAMPLES 96
void hle_fn_801A3880(ppc_context *ctx, uint8_t *base);
static uint32_t line_at;
static uint32_t delay_line(uint32_t samples) { uint32_t a = line_at; line_at += (samples * 4 + 31) & ~31u; if (rnd() % 4 == 0) line_at += 64; return a; }
static uint32_t line_length(int tiny, uint32_t lo, uint32_t span) { return tiny ? 1 + rnd() % 130 : lo + rnd() % span; }
static void random_reverb(int round, int tiny) {
    memset(g_base, 0, REVERB_RAM); line_at = LINES;
    const uint32_t early = line_length(tiny, 500, 3000), pre = rnd() % 3 ? line_length(tiny, 100, 3000) : 0;
    W32(FX + 24, early); for (int i = 0; i < 3; i++) { W32(FX + 12 + 4 * i, rnd() % early); put_f(FX + 32 + 4 * i, rnd_f(1)); }
    W32(FX + 60, pre); W32(FX + 56, pre ? rnd() % pre : 0);
    for (int c = 0; c < 3; c++) { W32(FX + 4 * c, delay_line(early)); W32(FX + 44 + 4 * c, pre ? delay_line(pre) : 0); }
    for (int i = 0; i < 3; i++) {               /* combs */
        uint32_t l = line_length(tiny, 97, 4000); W32(FX + 116 + 4 * i, l); W32(FX + 104 + 4 * i, rnd() % l); put_f(FX + 140 + 4 * i, rnd_f(1));
        for (int c = 0; c < 3; c++) W32(FX + 68 + 12 * c + 4 * i, delay_line(l));
    }
    for (int i = 0; i < 2; i++) {               /* all-passes */
        uint32_t l = line_length(tiny, 97, 1000); W32(FX + 184 + 4 * i, l); W32(FX + 176 + 4 * i, rnd() % l);
        for (int c = 0; c < 3; c++) W32(FX + 152 + 8 * c + 4 * i, delay_line(l));
    }
    for (int c = 0; c < 3; c++) { uint32_t l = line_length(tiny, 97, 1000); W32(FX + 224 + 4 * c, l); W32(FX + 212 + 4 * c, rnd() % l); W32(FX + 200 + 4 * c, delay_line(l)); }
    put_f(FX + 248, rnd_f(1)); put_f(FX + 264, rnd_f(1)); for (int c = 0; c < 3; c++) put_f(FX + 252 + 4 * c, rnd_f(1000));
    put_f(FX + 300, rnd_f(1)); put_f(FX + 308, rnd_f(1)); put_f(FX + 320, rnd_f(2)); put_f(FX + 324, rnd_f(2));
    static const float loud[4] = { 1e-38f, 1e9f, 30000.0f, 1e-30f };
    for (uint32_t a = LINES; a < line_at; a += 4) put_f(a, round % 7 == 0 && rnd() % 4 == 0 ? 0 : rnd_f(loud[round % 4]));
    uint32_t set[3];                            /* buffers: the input, two more outputs */
    for (int s = 0; s < 3; s++) {
        set[s] = 0x80120000u + 16 * s;
        for (int c = 0; c < 3; c++) { uint32_t b = 0x80130000u + 0x1000 * (3 * s + c); W32(set[s] + 4 * c, b); for (int k = 0; k < SAMPLES; k++) W32(b + 4 * k, round % 4 == 0 ? rnd() % 3 - 1 : (uint32_t)((int32_t)rnd() >> round % 9)); }
    }
    W32(FX + 312, rnd() % 2 ? set[1] : 0); W32(FX + 316, rnd() % 2 ? set[2] : 0); W32(FX + 268, rnd() % 20 == 0 ? 2 : 0);
    /* its constants: 0, 1, 0.6, -0.35 and the integer conversion's */
    put_f(SDA2 - 20804, 0); put_f(SDA2 - 20800, 1); put_f(SDA2 - 20796, 0.6f); put_f(SDA2 - 20792, -0.35f); W32(SDA2 - 20784, 0x43300000u); W32(SDA2 - 20780, 0x80000000u);
    nan_round = 0; random_registers(); c0.msr = 0; c0.r[1] = 0x80010000u; c0.r[3] = set[0]; c0.r[4] = FX;
}
static void reverb(int rounds) {
    enum { WARM = 50 }; static uint8_t *start, *result; if (!start) { start = malloc(REVERB_RAM); result = malloc(REVERB_RAM); }
    double us[2] = { 0, 0 }; int timed = 0;
    for (int round = 0; round < rounds; round++) {
        const int tiny = round % 3 == 1; random_reverb(round, tiny); memcpy(start, g_base, REVERB_RAM);
        const uint32_t count0 = rnd(); ppc_context c = c0, d = c0;
        sdk_native_state = -1; ppc_poll_counter = count0; hle_fn_801A3880(&c, g_base); const uint32_t count1 = ppc_poll_counter;
        memcpy(result, g_base, REVERB_RAM); memcpy(g_base, start, REVERB_RAM);
        sdk_native_state = 1; ppc_poll_counter = count0; hle_fn_801A3880(&d, g_base);
        if (memcmp(result, g_base, REVERB_RAM) || memcmp(&c, &d, sizeof c) || count1 != ppc_poll_counter) { if (bad++ < 12) printf("reverb differs: round %d\n", round); }
        if (round % 4 != 2 || tiny) continue;   /* (timed on ordinary loudness) */
        for (int m = 0; m < 2; m++) { sdk_native_state = m ? 1 : -1; double t = now_ns(); for (int k = 0; k < WARM; k++) { ppc_context e = c0; hle_fn_801A3880(&e, g_base); } us[m] += (now_ns() - t) / 1e3 / WARM; }
        timed++;
    }
    printf("  %-22s %7.1f -> %6.1f us\n", "reverb (96 samples)", us[0] / timed, us[1] / timed);
}

int main(void) {
    enum { ROUNDS = 40000, NAN_ROUNDS = 10000, REVERBS = 600 };
    setvbuf(stdout, NULL, _IOLBF, 0); g_base = calloc(1, GUEST_RAM);
    for (int round = 0; round < ROUNDS; round++) { nan_round = round >= ROUNDS - NAN_ROUNDS; small_functions(round); if (round % 8 == 0) { delay(0); COMPARE(fn_801A5C10); } }
    small_costs(); reverb(REVERBS);
    printf("sdk_unit: %s (%d differences)\n", bad ? "DIFFERENT" : "the same", bad);
    return bad != 0;
}
