/* rt_sdk_lib.c - the Wii SDK's and C library's small functions that run all the time, native
 * (STOCK.md stage 7, "replace at the boundary"; feature/sdk-hot):
 *   - the data cache: DCInvalidateRange, DCFlushRange, DCStoreRange (+ NoSync), DCZeroRange. A PC
 *     has nothing to flush; what is left is telling the renderer (rt_gx.c) and the loops' polls;
 *   - memcpy (it is memmove: backwards when it has to);
 *   - __ieee754_sqrt (fn_802E8620): fdlibm works the root out bit by bit, 54 passes; the result is
 *     correctly rounded, which is what a PC's square root instruction gives.
 *   - AXServiceVPBs (fn_801A2B10): the SDK's code, with its memory asked for ahead.
 * Register-exact: cheap here, and nothing the game could have left over differs (tools/sdk_unit;
 * RT_GM_VERIFY=<names> RT_GM_VERIFY_REGS=1). Their stack frames are written as before, too: the
 * game copies uninitialised stack words into its heaps. Loops count their polls (rt_sdk.h).
 * Measured and left as they were (next to nothing to win): memset, __fill_mem, the interrupt
 * switches, mutexes, __cvt_fp2unsigned, __ptmf_scall, the register save / restore entries.
 * USA rev 2 main.dol addresses. */
#include "rt_sdk.h"
#include <math.h>
#define R(n) ctx->r[n]

int sdk_native_state, sdk_verify_state;
int sdk_native_init(void) {
    sdk_native_state = rt_env_on("RT_SDK_ORIG") ? -1 : 1;
    if (sdk_native_state < 0) rt_log("sdk", "the SDK's own code where there is a faster way (RT_SDK_ORIG=1)");
    return sdk_native_state > 0;
}
int sdk_verify_init(void) { sdk_verify_state = gm_verifying() ? 1 : -1; return sdk_verify_state > 0; }

/* n back-edges with interrupts enabled: the polls fall on the same counts as one at a time */
void sdk_polls_slow(ppc_context *ctx, uint8_t *base, uint32_t n) {
    while (n) {
        uint32_t to_poll = POLL_PERIOD - (ppc_poll_counter & (POLL_PERIOD - 1));
        if (n < to_poll) { ppc_poll_counter += n; return; }
        ppc_poll_counter += to_poll; n -= to_poll;
        ppc_poll(ctx, base);
    }
}

/* [a, a + n) is memory (not a hardware register, nor past the end of its mirror) */
#define PHYS_MMIO_LO 0x0C000000u
#define PHYS_MMIO_HI 0x0E000000u
#define PHYS_END     0x40000000u
static int is_memory(uint32_t a, uint32_t n) {
    uint32_t p = PPC_PHYS(a);
    return n <= PHYS_END - p && (p + n <= PHYS_MMIO_LO || p >= PHYS_MMIO_HI);
}

/* ================================================================== the data cache */
#define CACHE_LINE       32u
#define CACHE_LINE_SHIFT 5
/* the range's loop over its cache lines: returns how many */
static uint32_t cache_lines(ppc_context *ctx, uint8_t *base) {
    cr_cmp_u(ctx, 0, R(4), 0);
    if (!R(4)) return 0;
    R(5) = R(3) & (CACHE_LINE - 1);
    R(4) = (R(4) + R(5) + (CACHE_LINE - 1)) >> CACHE_LINE_SHIFT;
    R(3) += CACHE_LINE * R(4);
    ctx->ctr = 0;
    return R(4);
}
void sdk_cache_range(ppc_context *ctx, uint8_t *base) { uint32_t n = cache_lines(ctx, base); if (n) sdk_polls(ctx, base, n - 1); }
SDK_HLE(DCInvalidateRange) { sdk_cache_range(ctx, base); }
SDK_HLE(DCZeroRange, R(3) & ~(CACHE_LINE - 1), R(4) + 2 * CACHE_LINE) {
    uint32_t at = R(3), n = cache_lines(ctx, base);
    if (!n) return;
    memset(G(at & ~(CACHE_LINE - 1)), 0, (size_t)n * CACHE_LINE);
    sdk_polls(ctx, base, n - 1);
}

/* ================================================================== memcpy(dst r3, src r4, n r5) */
#define COPY_BLOCKS_MIN 128u                    /* from here on 32-byte blocks through f1-f4, when dst and src are aligned alike */
#define COPY_WORDS_MIN  20u                     /* above this 16-byte blocks through r9-r12 */
#define BLOCK32 32u
#define BLOCK16 16u
static inline uint64_t be64(const uint8_t *p) { uint64_t v; memcpy(&v, p, sizeof v); return BSWAP64(v); }
static inline uint32_t be32p(const uint8_t *p) { uint32_t v; memcpy(&v, p, sizeof v); return BSWAP32(v); }
/* The bytes move at once; the rest of each branch is what the original's loops leave in the
   registers (the last thing each loop loaded: read from dst, which holds the source's bytes) and
   how often they branch back. */
static void copy_forwards(ppc_context *ctx, uint8_t *base) {
    const uint32_t dst = R(3), src = R(4), n = R(5);
    const uint8_t *d = G(dst);
    uint32_t polls, at = 0, align, size;
    R(6) = COPY_BLOCKS_MIN;
    cr_cmp_u(ctx, 5, n, COPY_BLOCKS_MIN);
    if (n >= COPY_BLOCKS_MIN) { align = 8; size = BLOCK32; R(8) = dst - (dst & 7); }
    else { align = 4; size = BLOCK16; R(6) = COPY_WORDS_MIN; cr_cmp_u(ctx, 5, n, COPY_WORDS_MIN); }
    if (size == BLOCK32 || n > COPY_WORDS_MIN) {
        R(9) = src & (align - 1); R(10) = dst & (align - 1);
        R(11) = R(10) ^ R(9);
        CR0(ctx, R(11));
        if (!R(11)) {
            uint32_t lead = align - R(9);                  /* (the 16-byte way copies 4 bytes first even when aligned) */
            polls = 0;
            if (size == BLOCK32) { CR0(ctx, R(10)); if (!R(10)) lead = 0; }
            if (lead) { R(6) = align; R(8) = dst; R(9) = d[lead - 1]; R(5) = n - lead; R(4) += lead; R(8) += lead; polls += lead - 1; at = lead; }
            uint32_t blocks = R(5) / size;
            polls += blocks - 1; at += blocks * size; R(4) += blocks * size; R(8) += blocks * size;
            const uint8_t *last = d + at - size;
            if (size == BLOCK32) for (int i = 0; i < 4; i++) ctx->f[1 + i].u = be64(last + 8 * i);
            else for (int i = 0; i < 4; i++) R(9 + i) = be32p(last + 4 * i);
            R(6) = R(5) & (size - 1);
            CR0(ctx, R(6));
            if (R(6)) { R(9) = d[n - 1]; R(4) += R(6) - 1; R(8) += R(6) - 1; polls += R(6) - 1; }
            ctx->ctr = 0;
            sdk_polls(ctx, base, polls);
            return;
        }
    }
    R(7) = src - 1 + n; R(8) = dst - 1 + n;                 /* a byte at a time */
    R(9) = d[n - 1];
    ctx->ctr = 0;
    sdk_polls(ctx, base, n - 1);
}
static void copy_backwards(ppc_context *ctx, uint8_t *base) {
    const uint32_t dst = R(3), n = R(5);
    const uint8_t *d = G(dst);
    uint32_t align, size, polls = 0;
    R(4) += n; R(12) = dst + n;
    R(6) = COPY_BLOCKS_MIN;
    cr_cmp_u(ctx, 5, n, COPY_BLOCKS_MIN);
    if (n >= COPY_BLOCKS_MIN) { align = 8; size = BLOCK32; }
    else { align = 4; size = BLOCK16; R(6) = COPY_WORDS_MIN; cr_cmp_u(ctx, 5, n, COPY_WORDS_MIN); }
    if (size == BLOCK32 || n > COPY_WORDS_MIN) {
        R(9) = R(4) & (align - 1); R(10) = R(12) & (align - 1);
        R(11) = R(10) ^ R(9);
        CR0(ctx, R(11));
        if (!R(11)) {
            CR0(ctx, R(10));
            if (R(10)) { R(9) = d[n - R(10)]; R(4) -= R(10); R(12) -= R(10); polls += R(10) - 1; }
            R(5) = n - R(10);
            uint32_t blocks = R(5) / size, rest = R(5) & (size - 1);
            R(4) -= blocks * size; R(12) -= blocks * size; polls += blocks - 1;
            const uint8_t *last = d + rest;                /* (the lowest block) */
            if (size == BLOCK32) for (int i = 0; i < 4; i++) ctx->f[1 + i].u = be64(last + BLOCK32 - 8 * (i + 1));
            else { R(9) = be32p(last + 12); R(10) = be32p(last + 8); R(11) = be32p(last + 4); R(8) = be32p(last); }
            R(6) = rest;
            CR0(ctx, rest);
            if (rest) { R(9) = d[0]; R(4) -= rest; R(12) -= rest; polls += rest - 1; }
            ctx->ctr = 0;
            sdk_polls(ctx, base, polls);
            return;
        }
    }
    R(9) = d[0]; R(4) -= n; R(12) -= n;
    ctx->ctr = 0;
    sdk_polls(ctx, base, n - 1);
}
SDK_HLE(memcpy, R(3), R(5)) {
    const uint32_t dst = R(3), src = R(4), n = R(5);
    if (n && dst != src && (!is_memory(dst, n) || !is_memory(src, n))) { orig_memcpy(ctx, base); return; }
    cr_cmp_u(ctx, 1, n, 0);
    if (!n) return;
    cr_cmp_u(ctx, 1, src, dst);
    if (src == dst) return;
    memmove(G(dst), G(src), n);
    if (src < dst) copy_backwards(ctx, base); else copy_forwards(ctx, base);
}

/* ================================================================== AXServiceVPBs (fn_801A2B10)
   Every 3 ms it goes through all 96 voices, the unused ones too, along their lists, and touches the
   first 64 bytes of each voice and of its parameter block: nearly all of its time was waiting for
   those ~190 cache lines, one after the other. Asked for all at once they come in together. */
#define SDA_AX_VOICES  (-20588)                 /* r13 + n: how many voices */
#define SDA_AX_PBS     (-20600)                 /* the DSP's parameter blocks */
#define SDA_AX_VPBS    (-20592)                 /* the voices (AXVPB) */
#define AX_PB_BYTES    320u
#define AX_VPB_BYTES   360u
#define AX_VOICES_MAX  96u
void hle_fn_801A2B10(ppc_context *ctx, uint8_t *base) {
    const uint32_t n = R32(R(13) + SDA_AX_VOICES), pbs = R32(R(13) + SDA_AX_PBS), vpbs = R32(R(13) + SDA_AX_VPBS);
    if (n <= AX_VOICES_MAX && sdk_native()) for (uint32_t i = 0; i < n; i++) {
        __builtin_prefetch(G(vpbs + AX_VPB_BYTES * i), 1);
        __builtin_prefetch(G(pbs + AX_PB_BYTES * i), 1);
    }
    orig_fn_801A2B10(ctx, base);
}

/* ================================================================== __ieee754_sqrt (f1 -> f1)
   Positive normal numbers here, everything else (0, negative, denormal, infinite, NaN) the original. */
#define SQRT_FRAME     32u
#define HI_EXPONENT    0x7FF00000u
#define HI_MANTISSA    0x000FFFFFu
#define HI_ONE         0x00100000u             /* (the hidden bit) */
#define EXPONENT_SHIFT 20
#define EXPONENT_BIAS  1023u
#define HALF_BIASED    0x3FE00000u
#define ROOT_PASSES    54u                     /* 22 for the high word, 32 for the low: one back-edge each */
#define ROOT_SCALE     53                      /* the mantissa (doubled, twice if the exponent is odd) << 53 has a 54-bit root */
#define K_ONE          13512u                  /* r2 - n: 1.0 */
typedef unsigned __int128 u128; typedef __int128 s128;
SDK_HLE(fn_802E8620, R(1) - SQRT_FRAME, 4, R(1) - SQRT_FRAME + 8, SQRT_FRAME - 8) {   /* (+ 4: where an interrupt's code saves LR) */
    const uint64_t x = ctx->f[1].u;
    const uint32_t hi = (uint32_t)(x >> 32), sp = R(1);
    if (hi >= HI_EXPONENT || hi < HI_ONE) { orig_fn_802E8620(ctx, base); return; }
    st32(base, sp - SQRT_FRAME, sp);
    const uint32_t f = sp - SQRT_FRAME;
    st64(base, f + 8, x);
    cr_cmp_s(ctx, 1, (int32_t)hi, 0);
    R(3) = hi >> EXPONENT_SHIFT;
    const uint32_t odd = (R(3) - EXPONENT_BIAS) & 1;
    uint64_t m = ((uint64_t)((hi & HI_MANTISSA) | HI_ONE) << 32 | (uint32_t)x) << (1 + odd);
    /* the root's 54 bits, rounded down: the PC's root has 53, rounded to nearest - one step off at most */
    ppc_fpr d; d.d = sqrt(ctx->f[1].d);
    uint64_t q = ((d.u & 0x000FFFFFFFFFFFFFull) | 0x0010000000000000ull) << 1;
    const u128 X = (u128)m << ROOT_SCALE;
    s128 rest = (s128)(X - (u128)q * q);
    if (rest < 0) { q--; rest = (s128)(X - (u128)q * q); }
    else if (rest > (s128)(2 * (u128)q)) { q++; rest = (s128)(X - (u128)q * q); }
    /* what the passes leave: the root (r12, r10), twice it (r11, r9), the last trial (r8), the rest (r6, r0) */
    const uint64_t twice = 2 * q, left = (uint64_t)(2 * rest);
    R(12) = (uint32_t)(q >> 32); R(10) = (uint32_t)q;
    R(11) = (uint32_t)(twice >> 32); R(9) = (uint32_t)twice;
    R(8) = (uint32_t)(2 * (q & ~1ull)) + 1;
    R(6) = (uint32_t)(left >> 32); R(7) = 0;
    R(0) = R(6) | (uint32_t)left;
    CR0(ctx, R(0));
    if (R(0)) {                                            /* not exact: to nearest (one - tiny and one + tiny are both folded to one) */
        ctx->f[0].u = ld64(base, R(2) - K_ONE);
        st64(base, f + 16, ctx->f[0].u);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[0].d);
        if (R(10) == 0xFFFFFFFFu) { R(10) = 0; R(12)++; }
        else { R(0) = R(10) & 1; R(10) += R(0); }
    }
    /* the root's bits as a double: half the mantissa's exponent on top */
    R(0) = R(12) & 1;
    ctx->xer_ca = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(5) = R(10) >> 1 | R(0) << 31;
    R(4) = (R(12) >> 1) + HALF_BIASED;
    st32(base, f + 20, R(5));
    R(0) = ((R(3) - EXPONENT_BIAS) << (EXPONENT_SHIFT - 1)) & ~HI_MANTISSA;
    R(4) += R(0);
    st32(base, f + 16, R(4));
    ctx->f[1].u = (uint64_t)R(4) << 32 | R(5);
    R(1) = f;                                              /* (an interrupt's code uses the stack below this frame) */
    sdk_polls(ctx, base, ROOT_PASSES);
    R(1) = sp;
}
