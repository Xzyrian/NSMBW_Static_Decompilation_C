/* gm_en_enemies.c - instance 1: the enemy module d_enemiesNP (fn_3_*, linked at 0x809A2EE0-0x80ACD1F8)
 * as natives - the enemy classes on top of dEn_c (gm_d_enemy.c).
 *
 * Each function is a transliteration by tools/gm_conv.py of its recompiled body (out/recomp_*.c),
 * statement for statement in the natives' macros (GM_FN + GM_NV_KEEP + GM_LR_KEEP for functions
 * with a frame and calls, GM_CALLV for calls, GM_TAIL for tail calls; computed frames "raw"), then
 * named and described. Only functions the A/B inputs (tools/ab_inputs/) reach are on; the gate is
 * the strict A/B (RT_DET_HASH_LIVE) against a build without them.
 *
 * Build flags (testing): -DGM_EN_COUNT logs each native's first call ("first call: name"),
 * -DGM_EN_VERIFY makes them switchable (RT_GM_VERIFY=orig:<names>).
 * The names: <role>_<last five hex digits of the address>; the enemy classes have no symbols,
 * so the role in a name is read from the code (see each comment). */
#include "gm.h"
#include "gm_nv.h"

#define R(n) ctx->r[n]
#define F(n) ctx->f[n].d

/* ---- batch 1 (transliterated by tools/gm_conv.py; named and described afterwards) */
/* (a deleting destructor with nothing else to destroy: operator delete (0x802B9280) on this
   when this is non-null and r4 > 0; returns this) */
static void dtor_empty_a2ee0(GM_CTX) {
    GM_FN(0x809A2EE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809A2F08; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809A2F08; }
    GM_CALLV(0x809A2F08u, 0x802B9280u, 0);
L_809A2F08:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}
/* (a deleting destructor with nothing else to destroy, the same code as 0x809A2EE0: operator
   delete (0x802B9280) on this when this is non-null and r4 > 0; returns this) */
static void dtor_empty_a2f20(GM_CTX) {
    GM_FN(0x809A2F20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809A2F48; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809A2F48; }
    GM_CALLV(0x809A2F48u, 0x802B9280u, 0);
L_809A2F48:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}
/* ================================================================== entry points */
#define A(i) GM_ARG(i)
#ifdef GM_EN_VERIFY
#define E(name, len) GM_HLE_INT(name, A(0), len)
#elif defined(GM_EN_COUNT)   /* (testing: log each native's first call - which ones the tests reach) */
#define E(name, len) static void body_##name(GM_CTX); \
    GM_HLE(name) { static int n_; if (!n_++) rt_log("gm", "first call: " #name); body_##name(GM_PASS); } \
    static void body_##name(GM_CTX)
#else
#define E(name, len) GM_HLE(name)
#endif
E(fn_3_110, 4) { dtor_empty_a2ee0(GM_PASS); }
E(fn_3_150, 4) { dtor_empty_a2f20(GM_PASS); }
