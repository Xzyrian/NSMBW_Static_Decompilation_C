/* rt_sdk.h - shared by the native replacements of the Wii SDK / C library functions that run
 * every frame (rt_sdk_*.c: STOCK.md stage 7, "replace at the boundary"; feature/sdk-hot).
 *
 * They need not keep the PowerPC's scratch registers, but a replay has to stay the same game:
 *   - the same guest memory, results and callbacks, in the same order;
 *   - the same poll points. A recompiled loop polls at every back-edge (PPC_POLL) and the
 *     deterministic clock counts those, so a native counts what the loop would have:
 *     sdk_polls(ctx, base, n). Where interrupts are enabled it takes them at the same counts.
 * RT_SDK_ORIG=1 runs the original code instead, to compare ( = the recompiled functions). */
#ifndef RT_SDK_H
#define RT_SDK_H
#include "gm.h"

#define MSR_EE 0x8000u                          /* external interrupts enabled */
#define POLL_PERIOD 256u                        /* PPC_POLL looks for interrupts at every 256th back-edge */

extern int sdk_native_state;                    /* rt_sdk_lib.c: 0 not looked yet, 1 native, -1 RT_SDK_ORIG=1 */
int sdk_native_init(void);
static inline int sdk_native(void) { int s = sdk_native_state; return __builtin_expect(s > 0, 1) ? 1 : s ? 0 : sdk_native_init(); }

void sdk_polls_slow(ppc_context *ctx, uint8_t *base, uint32_t n);
/* n loop back-edges */
static inline void sdk_polls(ppc_context *ctx, uint8_t *base, uint32_t n) {
    uint32_t c = ppc_poll_counter;
    if (!(ctx->msr & MSR_EE) || (c & (POLL_PERIOD - 1)) + n < POLL_PERIOD) { ppc_poll_counter = c + n; return; }
    sdk_polls_slow(ctx, base, n);
}

/* An entry point: the hle_ function of a name in hle_funcs.txt, with the memory ranges (address,
   length pairs) a call may change - as GM_HLE_VOID (gm.h: RT_GM_VERIFY, the strict A/B's orig:
   lists), but when nothing is verified it costs one comparison. */
extern int sdk_verify_state;                    /* 0 not looked yet, 1 verifying, -1 not */
int sdk_verify_init(void);
static inline int sdk_verifying(void) { int s = sdk_verify_state; return __builtin_expect(s < 0, 1) ? 0 : s ? 1 : sdk_verify_init(); }
#define SDK_HLE(name, ...) \
    static void name##_native(ppc_context *ctx, uint8_t *base); \
    void hle_##name(ppc_context *ctx, uint8_t *base) { \
        if (sdk_verifying()) { const gptr r_[] = { __VA_ARGS__ }; \
                               gm_verify(#name, ctx, base, name##_native, orig_##name, r_, (int)(sizeof r_ / sizeof *r_) / 2, 0); } \
        else name##_native(ctx, base); } \
    static void name##_native(ppc_context *ctx, uint8_t *base)

uint32_t sdk_reverb_ahead(ppc_context *ctx, uint32_t fx, uint32_t sp, uint32_t sda2, uint32_t *aux_out[3]);   /* rt_sdk_axfx.c */
#endif
