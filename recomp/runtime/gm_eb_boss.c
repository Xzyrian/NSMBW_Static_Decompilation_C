/* gm_eb_boss.c - instance 2 (track B): the boss module d_en_bossNP (fn_4_*, linked at
 * 0x80B1CA50-0x80B74000) - the castle / tower / airship bosses and their parts. Transliterated by
 * tools/gm_conv.py from the recompiled bodies (statement for statement in the natives' macros);
 * only functions the A/B inputs (tools/ab_inputs/) reach are on, the gate is the strict A/B
 * (against the previous build and against the build with no natives, CHANGELOG (115)).
 * Functions another runtime file defines or calls by symbol are left to their owners.
 * Names are owed (eb_m_<addr>).
 * Build flags (testing): -DGM_EB_COUNT logs each native's first call, -DGM_EB_VERIFY makes them
 * switchable (RT_GM_VERIFY=orig:<names>). */

#include "gm.h"
#include "gm_nv.h"

#define R(n) ctx->r[n]
#define F(n) ctx->f[n].d

/* fn_4_110 (fn_4_110, 64 bytes) */
static void eb_m_1cb60(GM_CTX) {
    GM_FN(0x80B1CB60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80B1CB88; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80B1CB88; }
    GM_CALLV(0x80B1CB88u, 0x802B9280u, 0);
L_80B1CB88:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
#ifdef GM_EB_VERIFY
#define E(name, len) GM_HLE_INT(name, A(0), len)
#elif defined(GM_EB_COUNT)
#define E(name, len) static void body_##name(GM_CTX); \
    GM_HLE(name) { static int n_; if (!n_++) rt_log("gm", "first call: " #name); body_##name(GM_PASS); } \
    static void body_##name(GM_CTX)
#else
#define E(name, len) GM_HLE(name)
#endif
E(fn_4_110, 4) { eb_m_1cb60(GM_PASS); }
