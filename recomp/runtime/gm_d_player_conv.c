/* gm_d_player_conv.c - instance 2: the game's player classes daPlBase_c (E2 0x800460D0-0x8005B3A0) and
 * dAcPy_c (E2 0x80126510-0x8014A6F0) - the methods not written by hand in gm_d_player_base.c /
 * gm_d_player.c, transliterated by tools/gm_conv.py from their recompiled bodies (statement for
 * statement in the natives' macros), named from the StateID objects / vtables / NSMBW-Decomp where
 * known. Only functions the A/B inputs (tools/ab_inputs/) reach are on; the gate is the strict A/B.
 * Build flags (testing): -DGM_PL_COUNT logs each native's first call, -DGM_PL_VERIFY makes them
 * switchable (RT_GM_VERIFY=orig:<names>). */
#include "gm.h"
#include "gm_nv.h"

#define R(n) ctx->r[n]
#define F(n) ctx->f[n].d



/* ================================================================== entry points */
#define A(i) GM_ARG(i)
#ifdef GM_PL_VERIFY
#define E(name, len) GM_HLE_INT(name, A(0), len)
#elif defined(GM_PL_COUNT)
#define E(name, len) static void body_##name(GM_CTX); \
    GM_HLE(name) { static int n_; if (!n_++) rt_log("gm", "first call: " #name); body_##name(GM_PASS); } \
    static void body_##name(GM_CTX)
#else
#define E(name, len) GM_HLE(name)
#endif
