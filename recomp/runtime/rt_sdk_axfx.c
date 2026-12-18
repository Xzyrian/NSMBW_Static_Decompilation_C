/* rt_sdk_axfx.c - the AX FX library: the reverb a block at a time, the delay (STOCK.md stage 7, feature/sdk-hot).
 *
 * AXFXReverbHiExpCallback (fn_801A3880) runs for every 3 ms AX frame on the AUX bus: 96 samples
 * of left, right and surround. It was the SDK's largest cost, ~84 us of a frame: sample by
 * sample, each of the three channels goes through three early taps, a pre-delay, three combs,
 * two all-passes, a one-pole low-pass and a third all-pass - one long chain of dependent single
 * precision operations.
 *
 * Here the same chain runs stage by stage over a block: in every delay line the samples a block
 * reads were written before the block began, so a stage's loop has no dependency from one sample
 * to the next and the compiler makes it vector code. Only the low-pass stays a chain.
 *
 * The results are the Wii's bit for bit, not "close":
 *   - every value is a single, and the PowerPC's frsp(a op b) - the operation in double, rounded
 *     to single - equals the single-precision operation for +, - and * (a double has more than
 *     2 x 24 + 2 bits), denormals included; the operations and their order are the original's;
 *   - a block ends where any line's position wraps, and before an early tap would read what the
 *     block itself writes;
 *   - sdk_reverb_ahead does all samples but the last; that one goes through the original code
 *     (gm_ax.c), which so leaves every register, the stack frame and the effect's state as always;
 *   - the loops' back-edges are counted (ppc_poll_counter). With interrupts enabled nothing is
 *     done ahead: a poll could then run an interrupt in the middle (the AUX callback runs inside
 *     the audio interrupt, so this does not happen).
 * RT_SDK_ORIG=1: the original code for every sample, to compare. Test: tools/sdk_unit.
 *
 * Below it the plain delay effect (fn_801A5C10), native too. */
#include "rt_sdk.h"

#pragma STDC FP_CONTRACT OFF
#define R(n) ctx->r[n]

#define FRAME     96                            /* samples in an AX frame */
#define CHANNELS  3                             /* left, right, surround */
#define TAPS      3
#define COMBS     3
#define ALLPASSES 2                             /* (the ones the channels step through together; the third has a position per channel) */
#define WORD      4u
/* the effect's work area (r4); lengths and positions in samples, [c]: one word per channel */
enum {
    FX_EARLY_LINE = 0,    FX_EARLY_POS = 12,  FX_EARLY_LEN = 24,  FX_EARLY_GAIN = 32,   /* LINE[c]; POS[tap]: the last one is also written */
    FX_PRE_LINE   = 44,   FX_PRE_POS   = 56,  FX_PRE_LEN   = 60,                        /* (length 0: no pre-delay) */
    FX_COMB_LINE  = 68,   FX_COMB_POS  = 104, FX_COMB_LEN  = 116, FX_COMB_GAIN = 140,   /* LINE[c][comb] */
    FX_AP_LINE    = 152,  FX_AP_POS    = 176, FX_AP_LEN    = 184,                       /* LINE[c][2] */
    FX_LAST_LINE  = 200,  FX_LAST_POS  = 212, FX_LAST_LEN  = 224,                       /* the third all-pass: all [c] */
    FX_AP_GAIN    = 248,  FX_LP_STATE  = 252, FX_DAMPING   = 264,
    FX_CROSS      = 300,  FX_LEVEL     = 308,
    FX_AUX_IN     = 312,  FX_AUX_OUT   = 316, FX_OUT_GAIN  = 320, FX_AUX_GAIN  = 324,
    FX_SIZE       = 328
};
/* the callback's stack frame (r1): the running buffer pointers, a word per channel */
#define FRAME_AUX_IN 8u
#define FRAME_BUFFER 44u
/* its constants (small data, r2 - n) */
#define K_COMB_SUM0  20804u                     /* what the combs are summed onto (0) */
#define K_ONE        20800u
#define K_LEVEL      20796u
#define K_CROSS      20792u
#define BACK_EDGES_PER_SAMPLE CHANNELS          /* the channel loop's two and the sample loop's one */

#define MAX_LINE (1u << 20)                     /* (samples: a longer "length" is not one) */

static inline float rf(uint32_t a) { uint32_t v = R32(a); float f; memcpy(&f, &v, sizeof f); return f; }
static inline void  wf(uint32_t a, float f) { uint32_t v; memcpy(&v, &f, sizeof v); W32(a, v); }
static inline void load_f(float *restrict d, const uint8_t *restrict s, uint32_t n) {
    for (uint32_t k = 0; k < n; k++) { uint32_t v; memcpy(&v, s + WORD * k, sizeof v); v = BSWAP32(v); memcpy(d + k, &v, sizeof v); }
}
static inline void store_f(uint8_t *restrict d, const float *restrict s, uint32_t n) {
    for (uint32_t k = 0; k < n; k++) { uint32_t v; memcpy(&v, s + k, sizeof v); v = BSWAP32(v); memcpy(d + WORD * k, &v, sizeof v); }
}
static inline int32_t be_s32(const uint8_t *s) { uint32_t v; memcpy(&v, s, sizeof v); return (int32_t)BSWAP32(v); }
/* the PowerPC's float -> int, rounding towards zero: past the ends it stays at the end, a NaN is the lowest */
static inline int32_t to_int(float f) { return f >= 2147483648.0f ? INT32_MAX : f > -2147483648.0f ? (int32_t)f : INT32_MIN; }

typedef struct { uint32_t lo, hi; } span;       /* guest addresses [lo, hi) */
static int in_ram(uint32_t a, uint32_t bytes) {
    return !(a & (WORD - 1)) && ((a >= 0x80000000u && a + bytes <= 0x81800000u) || (a >= 0x90000000u && a + bytes <= 0x94000000u));
}
static int apart(span a, span b) { return a.hi <= b.lo || b.hi <= a.lo; }

/* The blocks are only right if no two lines share memory. They are the effect's own allocations:
   looked at once, and again only when a pointer or a length changes. */
#define N_LINES (CHANNELS * (1 + 1 + COMBS + ALLPASSES + 1))
static struct { uint32_t fx; uint8_t work[FX_SIZE]; int ok; span all; } seen;
static const struct { uint16_t line, per_channel, len, n; int shared_len; } line_kinds[] = {
    {FX_EARLY_LINE, WORD,             FX_EARLY_LEN, 1,         1},
    {FX_PRE_LINE,   WORD,             FX_PRE_LEN,   1,         1},
    {FX_COMB_LINE,  COMBS * WORD,     FX_COMB_LEN,  COMBS,     1},
    {FX_AP_LINE,    ALLPASSES * WORD, FX_AP_LEN,    ALLPASSES, 1},
    {FX_LAST_LINE,  WORD,             FX_LAST_LEN,  1,         0},
};
static int lines_changed(uint32_t fx) {
    if (seen.fx != fx) return 1;
    static const struct { uint16_t at, words; } keep[] = {    /* (the pointers and the lengths) */
        {FX_EARLY_LINE, 3}, {FX_EARLY_LEN, 1}, {FX_PRE_LINE, 3}, {FX_PRE_LEN, 1}, {FX_COMB_LINE, 9}, {FX_COMB_LEN, 3},
        {FX_AP_LINE, 6}, {FX_AP_LEN, 2}, {FX_LAST_LINE, 3}, {FX_LAST_LEN, 3} };
    for (size_t i = 0; i < sizeof keep / sizeof *keep; i++)
        if (memcmp(seen.work + keep[i].at, G(fx + keep[i].at), keep[i].words * WORD)) return 1;
    return 0;
}
static int lines_ok(uint32_t fx) {
    if (!lines_changed(fx)) return seen.ok;
    span s[N_LINES + 1]; int n = 0;
    seen.fx = fx; memcpy(seen.work, G(fx), FX_SIZE); seen.ok = 0;
    for (size_t t = 0; t < sizeof line_kinds / sizeof *line_kinds; t++)
        for (uint32_t c = 0; c < CHANNELS; c++) for (uint32_t i = 0; i < line_kinds[t].n; i++) {
            uint32_t at = R32(fx + line_kinds[t].line + c * line_kinds[t].per_channel + i * WORD);
            uint32_t len = R32(fx + line_kinds[t].len + (line_kinds[t].shared_len ? i : c) * WORD);
            if (line_kinds[t].line == FX_PRE_LINE && !len) continue;
            if (!len || len > MAX_LINE || !in_ram(at, len * WORD)) return 0;
            s[n].lo = at; s[n++].hi = at + len * WORD;
        }
    seen.all = s[0];
    for (int i = 0; i < n; i++) {
        if (s[i].lo < seen.all.lo) seen.all.lo = s[i].lo;
        if (s[i].hi > seen.all.hi) seen.all.hi = s[i].hi;
        for (int k = 0; k < i; k++) if (!apart(s[i], s[k])) return 0;
    }
    return seen.ok = 1;
}
/* the buffers: apart from the lines, the work area and each other (an input may be its own output) */
static int buffers_ok(uint32_t fx, const uint32_t *buf, const uint32_t *in, const uint32_t *out) {
    span work = {fx, fx + FX_SIZE}, s[3 * CHANNELS]; int n = 0;
    for (int k = 0; k < 3; k++) {
        const uint32_t *p = k == 0 ? buf : k == 1 ? in : out;
        if (p) for (int c = 0; c < CHANNELS; c++) {
            if (!in_ram(p[c], FRAME * WORD)) return 0;
            s[n].lo = p[c]; s[n++].hi = p[c] + FRAME * WORD;
        }
    }
    for (int i = 0; i < n; i++) {
        if (!apart(s[i], work) || !apart(s[i], seen.all)) return 0;
        for (int k = 0; k < i; k++) if (!apart(s[i], s[k])) return 0;
    }
    return apart(work, seen.all);
}

typedef struct {                                /* what a block needs besides the lines */
    float early[TAPS], comb[COMBS], comb_sum0, ap, damp, pass, level;
    uint32_t early_pos[TAPS], pre_pos, comb_pos[COMBS], ap_pos[ALLPASSES];
    int pre;
} block_set;

/* an all-pass: x the delayed sample, what goes into the line is v + x g, what comes out x - that g */
static inline void all_pass(float *restrict v, uint8_t *restrict line, float g, uint32_t n) {
    float x[FRAME], y[FRAME];
    load_f(x, line, n);
    for (uint32_t k = 0; k < n; k++) y[k] = v[k] + x[k] * g;
    store_f(line, y, n);
    for (uint32_t k = 0; k < n; k++) v[k] = x[k] - y[k] * g;
}
/* one channel, n samples: v comes in as the input and goes out wet (before the channels are crossed) */
static void channel(uint32_t fx, uint32_t c, const block_set *b, float *restrict v, uint32_t n) {
    float tap[TAPS][FRAME], early[FRAME], x[FRAME], y[FRAME], sum[FRAME];
    uint8_t *line = G(R32(fx + FX_EARLY_LINE + c * WORD));
    for (int t = 0; t < TAPS; t++) load_f(tap[t], line + b->early_pos[t] * WORD, n);
    store_f(line + b->early_pos[TAPS - 1] * WORD, v, n);
    for (uint32_t k = 0; k < n; k++) { float s = b->early[0] * tap[0][k] + b->early[1] * tap[1][k]; early[k] = b->early[2] * tap[2][k] + s; }
    if (b->pre) {
        line = G(R32(fx + FX_PRE_LINE + c * WORD) + b->pre_pos * WORD);
        load_f(x, line, n); store_f(line, v, n); memcpy(v, x, n * sizeof *v);
    }
    for (uint32_t k = 0; k < n; k++) sum[k] = b->comb_sum0;
    for (uint32_t i = 0; i < COMBS; i++) {
        line = G(R32(fx + FX_COMB_LINE + (c * COMBS + i) * WORD) + b->comb_pos[i] * WORD);
        load_f(x, line, n);
        for (uint32_t k = 0; k < n; k++) { y[k] = v[k] + x[k] * b->comb[i]; sum[k] = sum[k] + x[k]; }
        store_f(line, y, n);
    }
    for (uint32_t i = 0; i < ALLPASSES; i++)
        all_pass(sum, G(R32(fx + FX_AP_LINE + (c * ALLPASSES + i) * WORD) + b->ap_pos[i] * WORD), b->ap, n);
    float lp = rf(fx + FX_LP_STATE + c * WORD);
    for (uint32_t k = 0; k < n; k++) { lp = b->pass * sum[k] + b->damp * lp; sum[k] = lp; }
    wf(fx + FX_LP_STATE + c * WORD, lp);
    all_pass(sum, G(R32(fx + FX_LAST_LINE + c * WORD) + R32(fx + FX_LAST_POS + c * WORD) * WORD), b->ap, n);
    for (uint32_t k = 0; k < n; k++) v[k] = sum[k] * b->level + early[k];
}
static inline uint32_t room(uint32_t n, uint32_t pos, uint32_t len) { return pos >= len ? 0 : len - pos < n ? len - pos : n; }
static inline void step(uint32_t pos_at, uint32_t pos, uint32_t len, uint32_t n) { pos += n; W32(pos_at, pos >= len ? 0 : pos); }

/* Called by AXFXReverbHiExpCallback (gm_ax.c) where its sample loop starts: does the first samples,
   moves the buffer pointers on and returns how many it did (0: none, the original does them all).
   sp: the callback's frame, sda2: r2, aux_out: r3, r5, r6 - the running pointers of the second output. */
uint32_t sdk_reverb_ahead(ppc_context *ctx, uint32_t fx, uint32_t sp, uint32_t sda2, uint32_t *aux_out[3]) {
    const uint32_t todo = FRAME - 1;
    if (!sdk_native() || (ctx->msr & MSR_EE) || !in_ram(fx, FX_SIZE) || !lines_ok(fx)) return 0;
    uint32_t buf[CHANNELS], in[CHANNELS], out[CHANNELS];
    const int has_in = R32(fx + FX_AUX_IN) != 0, has_out = R32(fx + FX_AUX_OUT) != 0;
    for (uint32_t c = 0; c < CHANNELS; c++) { buf[c] = R32(sp + FRAME_BUFFER + c * WORD); in[c] = R32(sp + FRAME_AUX_IN + c * WORD); out[c] = *aux_out[c]; }
    if (!buffers_ok(fx, buf, has_in ? in : NULL, has_out ? out : NULL)) return 0;

    block_set b;
    for (uint32_t i = 0; i < TAPS; i++)  b.early[i] = rf(fx + FX_EARLY_GAIN + i * WORD);
    for (uint32_t i = 0; i < COMBS; i++) b.comb[i] = rf(fx + FX_COMB_GAIN + i * WORD);
    b.comb_sum0 = rf(sda2 - K_COMB_SUM0); b.ap = rf(fx + FX_AP_GAIN); b.damp = rf(fx + FX_DAMPING);
    b.pass = rf(sda2 - K_ONE) - b.damp; b.level = rf(sda2 - K_LEVEL) * rf(fx + FX_LEVEL);
    const float cross = rf(sda2 - K_CROSS) * rf(fx + FX_CROSS), gain = rf(fx + FX_OUT_GAIN), aux_gain = rf(fx + FX_AUX_GAIN);
    const uint32_t early_len = R32(fx + FX_EARLY_LEN), pre_len = R32(fx + FX_PRE_LEN);
    b.pre = pre_len != 0;

    uint32_t done = 0;
    while (done < todo) {
        uint32_t n = todo - done, last_pos[CHANNELS], last_len[CHANNELS], comb_len[COMBS], ap_len[ALLPASSES];
        for (uint32_t i = 0; i < TAPS; i++) { b.early_pos[i] = R32(fx + FX_EARLY_POS + i * WORD); n = room(n, b.early_pos[i], early_len); }
        for (uint32_t i = 0; i < TAPS - 1; i++) {          /* (a tap just behind the writing one: no further than what is written already) */
            uint32_t w = b.early_pos[TAPS - 1], r = b.early_pos[i];
            if (w > r && w - r < n) n = w - r;
        }
        b.pre_pos = R32(fx + FX_PRE_POS); if (b.pre) n = room(n, b.pre_pos, pre_len);
        for (uint32_t i = 0; i < COMBS; i++) { b.comb_pos[i] = R32(fx + FX_COMB_POS + i * WORD); comb_len[i] = R32(fx + FX_COMB_LEN + i * WORD); n = room(n, b.comb_pos[i], comb_len[i]); }
        for (uint32_t i = 0; i < ALLPASSES; i++) { b.ap_pos[i] = R32(fx + FX_AP_POS + i * WORD); ap_len[i] = R32(fx + FX_AP_LEN + i * WORD); n = room(n, b.ap_pos[i], ap_len[i]); }
        for (uint32_t c = 0; c < CHANNELS; c++) { last_pos[c] = R32(fx + FX_LAST_POS + c * WORD); last_len[c] = R32(fx + FX_LAST_LEN + c * WORD); n = room(n, last_pos[c], last_len[c]); }
        if (!n) break;                                     /* (a position outside its line: not ours to guess) */

        float v[CHANNELS][FRAME];
        for (uint32_t c = 0; c < CHANNELS; c++) {
            const uint8_t *s = G(buf[c] + done * WORD), *a = has_in ? G(in[c] + done * WORD) : NULL;
            if (a) for (uint32_t k = 0; k < n; k++) v[c][k] = (float)(int32_t)((uint32_t)be_s32(s + WORD * k) + (uint32_t)be_s32(a + WORD * k));
            else   for (uint32_t k = 0; k < n; k++) v[c][k] = (float)be_s32(s + WORD * k);
            channel(fx, c, &b, v[c], n);
        }
        float o[CHANNELS][FRAME];                          /* each channel with a part of the other two */
        for (uint32_t k = 0; k < n; k++) {
            float l = v[0][k], r = v[1][k], s = v[2][k];
            o[0][k] = l + (r + s) * cross; o[1][k] = r + (l + s) * cross; o[2][k] = s + (l + r) * cross;
        }
        for (uint32_t c = 0; c < CHANNELS; c++) {
            uint8_t *d = G(buf[c] + done * WORD);
            for (uint32_t k = 0; k < n; k++) { uint32_t w = BSWAP32((uint32_t)to_int(o[c][k] * gain)); memcpy(d + WORD * k, &w, sizeof w); }
            if (has_out) { d = G(out[c] + done * WORD); for (uint32_t k = 0; k < n; k++) { uint32_t w = BSWAP32((uint32_t)to_int(o[c][k] * aux_gain)); memcpy(d + WORD * k, &w, sizeof w); } }
        }
        for (uint32_t i = 0; i < TAPS; i++) step(fx + FX_EARLY_POS + i * WORD, b.early_pos[i], early_len, n);
        if (b.pre) step(fx + FX_PRE_POS, b.pre_pos, pre_len, n);
        for (uint32_t i = 0; i < COMBS; i++) step(fx + FX_COMB_POS + i * WORD, b.comb_pos[i], comb_len[i], n);
        for (uint32_t i = 0; i < ALLPASSES; i++) step(fx + FX_AP_POS + i * WORD, b.ap_pos[i], ap_len[i], n);
        for (uint32_t c = 0; c < CHANNELS; c++) step(fx + FX_LAST_POS + c * WORD, last_pos[c], last_len[c], n);
        done += n;
    }
    for (uint32_t c = 0; c < CHANNELS; c++) {
        W32(sp + FRAME_BUFFER + c * WORD, buf[c] + done * WORD);
        if (has_in) W32(sp + FRAME_AUX_IN + c * WORD, in[c] + done * WORD);
        if (has_out) *aux_out[c] += done * WORD;
    }
    ppc_poll_counter += done * BACK_EDGES_PER_SAMPLE;
    return done;
}

/* ================================================================== AXFXDelayCallback (fn_801A5C10)
   (AXFX_BUFFERUPDATE *r3, AXFX_DELAY *r4): an echo in whole numbers, 96 samples of left, right and
   surround: a one-pole low-pass on the input (+ aux A's output), into a delay line with feedback;
   out comes the line's old sample, scaled, and scaled again for aux B. Register-exact:
   the scratch registers, CTR, CR0 and CA end as the original leaves them. */
#define DLY_LINE     0                          /* s32 *line[3] */
#define DLY_POS      12
#define DLY_LENGTH   16
#define DLY_FEEDBACK 24                         /* s32, 128 = 1 (all the gains) */
#define DLY_LOWPASS  28                         /* s32 last[3] */
#define DLY_LPF_GAIN 40
#define DLY_OUT_GAIN 44
#define DLY_AUX_GAIN 48
#define DLY_STATE    52                         /* != 0: not running (bit 1 is cleared) */
#define DLY_AUX_IN   72                         /* buffers of three channels, or 0 */
#define DLY_AUX_OUT  76
#define DLY_BYTES    80u
#define DLY_ONE      128
#define DLY_SHIFT    7
#define DLY_FRAME    64u
#define DLY_SAVED    20                         /* r20-r31, at the frame's top */
#define DLY_SAMPLES  96u
static inline uint32_t get32(const uint8_t *p) { uint32_t v; memcpy(&v, p, sizeof v); return BSWAP32(v); }
static inline void put32(uint8_t *p, uint32_t v) { v = BSWAP32(v); memcpy(p, &v, sizeof v); }
static int clear_of(uint32_t a, uint32_t bytes, uint32_t fx) { return apart((span){a, a + bytes}, (span){fx, fx + DLY_BYTES}); }
SDK_HLE(fn_801A5C10, R(4), DLY_BYTES, R(1) - DLY_FRAME, DLY_FRAME + 8,
        R32(R(3)), 4 * DLY_SAMPLES, R32(R(3) + 4), 4 * DLY_SAMPLES, R32(R(3) + 8), 4 * DLY_SAMPLES,
        R32(R(4) + DLY_LINE), 4 * R32(R(4) + DLY_LENGTH), R32(R(4) + DLY_LINE + 4), 4 * R32(R(4) + DLY_LENGTH), R32(R(4) + DLY_LINE + 8), 4 * R32(R(4) + DLY_LENGTH),
        R32(R(4) + DLY_AUX_OUT) ? R32(R32(R(4) + DLY_AUX_OUT)) : 0, R32(R(4) + DLY_AUX_OUT) ? 4 * DLY_SAMPLES : 0,
        R32(R(4) + DLY_AUX_OUT) ? R32(R32(R(4) + DLY_AUX_OUT) + 4) : 0, R32(R(4) + DLY_AUX_OUT) ? 4 * DLY_SAMPLES : 0,
        R32(R(4) + DLY_AUX_OUT) ? R32(R32(R(4) + DLY_AUX_OUT) + 8) : 0, R32(R(4) + DLY_AUX_OUT) ? 4 * DLY_SAMPLES : 0) {
    const uint32_t fx = R(4), sp = R(1), aux_in = R32(fx + DLY_AUX_IN), aux_out = R32(fx + DLY_AUX_OUT), length = R32(fx + DLY_LENGTH);
    uint32_t pos = R32(fx + DLY_POS), io[3], in[3], out[3], line[3];
    for (int c = 0; c < 3; c++) {
        io[c] = R32(R(3) + 4 * c); line[c] = R32(fx + DLY_LINE + 4 * c);
        in[c] = aux_in ? R32(aux_in + 4 * c) : 0; out[c] = aux_out ? R32(aux_out + 4 * c) : 0;
    }
    int plain = !R32(fx + DLY_STATE) && pos < length && sdk_native();      /* (the settings must lie outside all it writes) */
    for (int c = 0; plain && c < 3; c++)
        plain = clear_of(io[c], WORD * DLY_SAMPLES, fx) && clear_of(line[c], WORD * length, fx) && (!aux_out || clear_of(out[c], WORD * DLY_SAMPLES, fx));
    if (!plain) { orig_fn_801A5C10(ctx, base); return; }
    /* its frame: the link, LR, r20-r31 */
    st32(base, sp - DLY_FRAME, sp); st32(base, sp + 4, ctx->lr);
    for (int r = DLY_SAVED; r < 32; r++) st32(base, sp - 4 * (32 - r), R(r));
    const uint32_t lpf = R32(fx + DLY_LPF_GAIN), dry = DLY_ONE - lpf, feedback = R32(fx + DLY_FEEDBACK), gain = R32(fx + DLY_OUT_GAIN), aux_gain = R32(fx + DLY_AUX_GAIN);
    uint32_t last[3]; for (int c = 0; c < 3; c++) last[c] = R32(fx + DLY_LOWPASS + 4 * c);
    uint32_t aux_raw = 0;
#define SCALED(x, g) ((uint32_t)((int32_t)((x) * (g)) >> DLY_SHIFT))
    uint8_t *const l0 = G(line[0]), *const l1 = G(line[1]), *const l2 = G(line[2]), *const b0 = G(io[0]), *const b1 = G(io[1]), *const b2 = G(io[2]);
    const uint8_t *const i0 = G(in[0]), *const i1 = G(in[1]), *const i2 = G(in[2]); uint8_t *const o0 = G(out[0]), *const o1 = G(out[1]), *const o2 = G(out[2]);
    uint32_t y0 = last[0], y1 = last[1], y2 = last[2];
    for (uint32_t s = 0; s < WORD * DLY_SAMPLES; s += WORD) {     /* (in the original's order: buffers may be shared) */
        const uint32_t at = WORD * pos, old0 = get32(l0 + at), old1 = get32(l1 + at), old2 = get32(l2 + at);
        uint32_t x0 = get32(b0 + s), x1 = get32(b1 + s), x2 = get32(b2 + s);
        if (aux_in) { x0 += get32(i0 + s); x1 += get32(i1 + s); x2 += get32(i2 + s); }
        y0 = (uint32_t)((int32_t)(dry * x0 + lpf * y0) >> DLY_SHIFT); y1 = (uint32_t)((int32_t)(dry * x1 + lpf * y1) >> DLY_SHIFT); y2 = (uint32_t)((int32_t)(dry * x2 + lpf * y2) >> DLY_SHIFT);
        put32(l0 + at, y0 + SCALED(old0, feedback)); put32(l1 + at, y1 + SCALED(old1, feedback)); put32(l2 + at, y2 + SCALED(old2, feedback));
        if (++pos >= length) pos = 0;
        put32(b0 + s, SCALED(old0, gain)); put32(b1 + s, SCALED(old1, gain)); put32(b2 + s, SCALED(old2, gain));
        if (aux_out) { put32(o0 + s, SCALED(old0, aux_gain)); put32(o1 + s, SCALED(old1, aux_gain)); put32(o2 + s, SCALED(old2, aux_gain)); }
        aux_raw = old2 * (aux_out ? aux_gain : gain);
    }
    last[0] = y0; last[1] = y1; last[2] = y2;
    for (int c = 0; c < 3; c++) W32(fx + DLY_LOWPASS + 4 * c, last[c]);
    W32(fx + DLY_POS, pos);
    ctx->xer_ca = (int32_t)aux_raw < 0 && (aux_raw & (DLY_ONE - 1)) != 0;
    cr_cmp_s(ctx, 0, (int32_t)aux_out, 0);
    if (aux_in) { R(3) = in[0] + 4 * DLY_SAMPLES; R(5) = in[1] + 4 * DLY_SAMPLES; R(6) = in[2] + 4 * DLY_SAMPLES; } else R(6) = 0;
    if (aux_out) for (int c = 0; c < 3; c++) R(7 + c) = out[c] + 4 * DLY_SAMPLES;
    R(0) = ctx->lr; R(10) = lpf; R(11) = sp; R(12) = io[1] + 4 * DLY_SAMPLES;
    ctx->ctr = 0;
    R(1) = sp - DLY_FRAME; sdk_polls(ctx, base, DLY_SAMPLES - 1); R(1) = sp;
}
