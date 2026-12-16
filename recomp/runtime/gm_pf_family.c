/* gm_pf_family.c - instance 2 (track B): the rest of the player family in the DOL - the player's
 * ice classes (E2 0x8014A6F0-0x8015F4F0: daPlyIce_c ...; daYoshi_c is in gm_d_yoshi.c), the player
 * models, effects and parts (0x800D1500-0x800D8400: dPc_c, dPyEffectMng_c, dPyMdlBase_c,
 * dPyMdlMng_c, dPlayerOrchestra_c, dPropelParts_c; 0x800CAA10-0x800CCA40: dMarioMdl_c ...).
 * Transliterated by tools/gm_conv.py from the recompiled bodies; only functions the A/B inputs
 * reach are on, the gate is the strict A/B (against the previous build and the build with no
 * natives). Functions another runtime file defines or calls by symbol are left to their owners.
 * Names are owed (pf_m_<addr>). Flags: -DGM_PF_COUNT / -DGM_PF_VERIFY. */

#include "gm.h"
#include "gm_nv.h"

#define R(n) ctx->r[n]
#define F(n) ctx->f[n].d


/* fn_8015F3B0 (fn_8015F3B0, 4 bytes) */
static void pf_m_5f3b0(GM_CTX) {
    GM_TAIL(0x8015F3C0u, 0); return;
}

/* fn_8015F410 (fn_8015F410, 4 bytes) */
static void pf_m_5f410(GM_CTX) {
    GM_TAIL(0x8015F420u, 0); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
#ifdef GM_PF_VERIFY
#define E(name, len) GM_HLE_INT(name, A(0), len)
#elif defined(GM_PF_COUNT)
#define E(name, len) static void body_##name(GM_CTX); \
    GM_HLE(name) { static int n_; if (!n_++) rt_log("gm", "first call: " #name); body_##name(GM_PASS); } \
    static void body_##name(GM_CTX)
#else
#define E(name, len) GM_HLE(name)
#endif
E(fn_8015F3B0, 4) { pf_m_5f3b0(GM_PASS); }
E(fn_8015F410, 4) { pf_m_5f410(GM_PASS); }
