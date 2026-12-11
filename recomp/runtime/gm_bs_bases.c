/* gm_bs_bases.c - instance 2 (track B): the stage-objects module d_basesNP (fn_2_*, linked at
 * 0x8076D8C0-0x80933800) - course objects, items, platforms, scenes' actors. Transliterated by
 * tools/gm_conv.py from the recompiled bodies (statement for statement in the natives' macros);
 * only functions the A/B inputs (tools/ab_inputs/) reach are on, the gate is the strict A/B.
 * Functions another runtime file defines or calls by symbol (the menus' natives, the state-ID
 * templates ...) are left to their owners. Names are owed (bs_m_<addr>).
 * Build flags (testing): -DGM_BS_COUNT logs each native's first call, -DGM_BS_VERIFY makes them
 * switchable (RT_GM_VERIFY=orig:<names>). */

#include "gm.h"
#include "gm_nv.h"

#define R(n) ctx->r[n]
#define F(n) ctx->f[n].d

/* fn_2_FF7E0 (fn_2_FF7E0, 12 bytes) */
static void bs_m_86cf90(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_1007D0 (fn_2_1007D0, 852 bytes) */
static void bs_m_86df80(GM_CTX) {
    GM_FN(0x8086DF80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 4256);
    R(5) = (R(29) + 844);
    R(11) = ld32(base, (R(29) + 844));
    R(4) = (R(29) + 856);
    R(3) = (R(29) + 868);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + -12376);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 992);
    R(8) = ld32(base, (R(29) + 856));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 868));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 116), R(11));
    st32(base, (f + 120), R(10));
    st32(base, (f + 124), R(9));
    st32(base, (f + 128), R(8));
    st32(base, (f + 132), R(7));
    st32(base, (f + 136), R(6));
    st32(base, (f + 140), R(5));
    st32(base, (f + 144), R(4));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x8086E000u, 0x8086CF90u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x8086E010u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(31) = ld32(base, (f + 140));
    R(27) = ld32(base, (f + 144));
    R(6) = (0 + 0x80970000u);
    R(12) = ld32(base, (f + 148));
    R(6) = (R(6) + 5404);
    R(11) = ld32(base, (f + 128));
    R(30) = (0 + 0x80970000u);
    R(10) = ld32(base, (f + 132));
    R(4) = (0 + 0x80870000u);
    R(9) = ld32(base, (f + 136));
    R(30) = (R(30) + 5456);
    R(8) = ld32(base, (f + 116));
    R(4) = (R(4) + -7360);
    R(7) = ld32(base, (f + 120));
    R(5) = (R(28) + 0);
    R(0) = ld32(base, (f + 124));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(27));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 12), R(6));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8086E084u, 0x8076D820u, 0);
    R(3) = (R(29) + 880);
    R(6) = (R(29) + 892);
    R(5) = (R(29) + 904);
    R(27) = ld32(base, (R(29) + 880));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1032);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 892));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 904));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8086E0E4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -7456);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8086E144u, 0x8076D820u, 0);
    R(3) = (R(29) + 916);
    R(6) = (R(29) + 928);
    R(5) = (R(29) + 940);
    R(27) = ld32(base, (R(29) + 916));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1076);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 928));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 940));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8086E1A4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -7456);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8086E200u, 0x8076D820u, 0);
    R(3) = (R(29) + 952);
    R(6) = (R(29) + 964);
    R(5) = (R(29) + 976);
    R(27) = ld32(base, (R(29) + 952));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1112);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 964));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 976));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8086E260u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -7456);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 192);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8086E2BCu, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_100F20 (fn_2_100F20, 428 bytes) */
static void bs_m_86e6d0(GM_CTX) {
    GM_FN(0x8086E6D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x43300000u);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -25728);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].u = ld64(base, ea_); }
    R(11) = ld32(base, (R(3) + 4));
    st32(base, (f + 32), R(4));
    R(6) = rotl32(R(11), 28) & 0xFu;
    R(5) = rotl32(R(11), 24) & 0xFu;
    R(6) = (R(6) + 1);
    st32(base, (f + 24), R(4));
    R(0) = rotl32(R(6), 4) & 0xFFFF0u;
    R(7) = (R(5) + 1);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 36), R(0));
    R(0) = rotl32(R(7), 4) & 0xFFFF0u;
    R(5) = R(11) & 0xFu;
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 28), R(0));
    R(5) = (rotl32(R(11), 16) & 0xF0u) | (R(5) & ~0xF0u);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(10) = rotl32(R(11), 16) & 0x3u;
    R(9) = rotl32(R(11), 4) & 0xFu;
    R(8) = rotl32(R(11), 8) & 0x3u;
    R(0) = rotl32(R(11), 6) & 0x1u;
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    st8(base, (R(3) + 1042), R(5));
    R(4) = R(30) |R(30);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    R(5) = (R(31) + 0);
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    st16(base, (R(3) + 1016), R(10));
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[1].d * ctx->f[2].d);
    st32(base, (R(3) + 1008), R(9));
    st16(base, (R(3) + 1028), R(8));
    st8(base, (R(3) + 1043), R(0));
    st16(base, (R(3) + 1012), R(7));
    st16(base, (R(3) + 1014), R(6));
    { uint32_t ea_ = (R(3) + 976); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(3) + 980); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 984); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(3) + 988); stfs(base, ea_, ctx->f[31].d); }
    R(3) = (R(3) + 328);
    GM_CALLV(0x8086E7B0u, 0x8008C3E0u, 0);
    { uint32_t ea_ = (R(30) + 976); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 328);
    { uint32_t ea_ = (R(30) + 980); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 984); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 988); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 356); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 364); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 368); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8086E7D8u, 0x8008C330u, 0);
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -12104);
    ctx->ctr = R(12);
    GM_CALLV(0x8086E7F4u, ctx->ctr, 0);
    R(5) = (0 + 0x80430000u);
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 40); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[5].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 44); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(5) + -17652); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[30].d);
    { uint32_t ea_ = (R(4) + -17656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 800); stfs(base, ea_, ctx->f[30].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[31].d);
    { uint32_t ea_ = (R(30) + 804); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(30) + 792); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 796); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 824); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 828); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 832); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 836); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_1010D0 (fn_2_1010D0, 76 bytes) */
static void bs_m_86e880(GM_CTX) {
    GM_FN(0x8086E880); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x8086E8A8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8086E8B4u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_101230 (fn_2_101230, 36 bytes) */
static void bs_m_86e9e0(GM_CTX) {
    R(3) = (0 + 0x80430000u);
    R(0) = ld32(base, (R(3) + -24032));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) return;
    R(3) = (0 + 0x80430000u);
    R(0) = (0 + -1);
    R(3) = ld32(base, (R(3) + -25452));
    st32(base, (R(3) + 128), R(0));
}

/* fn_2_101470 (fn_2_101470, 268 bytes) */
static void bs_m_86ec20(GM_CTX) {
    GM_FN(0x8086EC20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80970000u);
    R(7) = (R(7) + 5512);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 280);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -12104);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8086ECA4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(29) + -12104);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 5824);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -4816);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -12120);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -12104), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8086ED10u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_1018E0 (fn_2_1018E0, 132 bytes) */
static void bs_m_86f090(GM_CTX) {
    GM_FN(0x8086F090); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8086F0ACu, 0x8016A740u, 0);
    R(3) = (R(30) + 28);
    GM_CALLV(0x8086F0B4u, 0x800CCD90u, 0);
    R(3) = (R(30) + 84);
    GM_CALLV(0x8086F0BCu, 0x8016A740u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 112), R(31));
    R(3) = (R(30) + 116);
    GM_CALLV(0x8086F0CCu, 0x80169CD0u, 0);
    R(3) = (0 + 0x80330000u);
    st32(base, (R(30) + 184), R(31));
    R(3) = (R(3) + -27176);
    st32(base, (R(30) + 180), R(3));
    R(3) = (R(30) + 192);
    st32(base, (R(30) + 188), R(31));
    GM_CALLV(0x8086F0E8u, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    st32(base, (R(30) + 220), R(31));
    R(3) = (R(3) + -27272);
    st32(base, (R(30) + 180), R(3));
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_101970 (fn_2_101970, 128 bytes) */
static void bs_m_86f120(GM_CTX) {
    GM_FN(0x8086F120); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8086F184; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 180);
    GM_CALLV(0x8086F150u, 0x801676A0u, 0);
    R(3) = (R(30) + 116);
    R(4) = (0 + -1);
    GM_CALLV(0x8086F15Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 84);
    R(4) = (0 + -1);
    GM_CALLV(0x8086F168u, 0x8016A780u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    GM_CALLV(0x8086F174u, 0x8016A780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8086F184; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8086F184u, 0x802B9280u, 0);
L_8086F184:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_1019F0 (fn_2_1019F0, 88 bytes) */
static void bs_m_86f1a0(GM_CTX) {
    GM_FN(0x8086F1A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 88);
    GM_CALLV(0x8086F1BCu, 0x8016A740u, 0);
    R(3) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -25664); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80310000u);
    R(3) = (R(3) + 30816);
    st32(base, (R(31) + 116), R(3));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 132); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(31) + 136), R(0));
    st32(base, (R(31) + 140), R(0));
    R(0) = lr;
}

/* fn_2_101A50 (fn_2_101A50, 92 bytes) */
static void bs_m_86f200(GM_CTX) {
    GM_FN(0x8086F200); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8086F240; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 88);
    GM_CALLV(0x8086F230u, 0x8016A780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8086F240; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8086F240u, 0x802B9280u, 0);
L_8086F240:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_101AF0 (fn_2_101AF0, 72 bytes) */
static void bs_m_86f2a0(GM_CTX) {
    GM_FN(0x8086F2A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8086F2B8u, 0x80088DD0u, 0);
    R(12) = ld32(base, (R(31) + 116));
    R(3) = (R(31) + 116);
    R(4) = (R(31) + 88);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 8));
    ctx->ctr = R(12);
    GM_CALLV(0x8086F2D4u, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_101B40 (fn_2_101B40, 44 bytes) */
static void bs_m_86f2f0(GM_CTX) {
    { uint32_t ea_ = (R(4) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 120); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 124); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 128); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 132); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_101B70 (fn_2_101B70, 52 bytes) */
static void bs_m_86f320(GM_CTX) {
    R(5) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(5) + -25644); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(4) + -25640); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 0); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 16), R(0));
    st8(base, (R(3) + 17), R(0));
    st8(base, (R(3) + 18), R(0));
}

/* fn_2_101BB0 (fn_2_101BB0, 56 bytes) */
static void bs_m_86f360(GM_CTX) {
    R(5) = (0 + 0x80940000u);
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(5) + -25644); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + -1);
    { uint32_t ea_ = (R(3) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 16), R(4));
    st8(base, (R(3) + 17), R(4));
    st8(base, (R(3) + 18), R(4));
    st8(base, (R(3) + 19), R(4));
    st8(base, (R(3) + 20), R(0));
    st8(base, (R(3) + 21), R(0));
}

/* fn_2_101CF0 (fn_2_101CF0, 76 bytes) */
static void bs_m_86f4a0(GM_CTX) {
    GM_FN(0x8086F4A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = R(4) |R(4);
    R(6) = (0 + 0x80970000u);
    R(4) = (0 + 0);
    R(7) = (0 + 0);
    R(31) = R(3) |R(3);
    R(3) = (R(6) + 5892);
    R(6) = (0 + 0);
    GM_CALLV(0x8086F4D0u, 0x8016C890u, 0);
    R(0) = (0 + 0);
    st8(base, (R(31) + 17), R(0));
    R(0) = lr;
}

/* fn_2_101D40 (fn_2_101D40, 132 bytes) */
static void bs_m_86f4f0(GM_CTX) {
    GM_FN(0x8086F4F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(3) = ld8(base, (R(3) + 20));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8086F520u, 0x80069530u, 0);
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(30) = ld32(base, (R(4) + -25248));
    R(4) = R(29) |R(29);
    R(3) = (f + 8);
    GM_CALLV(0x8086F538u, 0x8006A4B0u, 0);
    R(3) = R(30) |R(30);
    R(6) = R(31) |R(31);
    R(5) = (f + 8);
    R(4) = (0 + 678);
    GM_CALLV(0x8086F54Cu, 0x80198C30u, 0);
    R(0) = (0 + 0);
    st8(base, (R(28) + 18), R(0));
    R(0) = lr;
}

/* fn_2_101E60 (fn_2_101E60, 308 bytes) */
static void bs_m_86f610(GM_CTX) {
    GM_FN(0x8086F610); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(8) = (0 + 0);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 5880);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 84);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x8086F654u, 0x8016A7F0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 28);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 56);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8086F66Cu, 0x800DF180u, 0);
    st32(base, (R(29) + 112), R(3));
    R(3) = (R(29) + 112);
    R(4) = (R(31) + 72);
    GM_CALLV(0x8086F67Cu, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 116);
    R(4) = (f + 16);
    R(5) = (R(29) + 84);
    R(6) = (0 + 804);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8086F6A0u, 0x80169D90u, 0);
    R(3) = (R(29) + 116);
    GM_CALLV(0x8086F6A8u, 0x80064BF0u, 0);
    R(3) = (R(29) + 116);
    R(4) = (0 + 127);
    R(5) = (0 + 134);
    GM_CALLV(0x8086F6B8u, 0x8016A2A0u, 0);
    R(3) = (R(29) + 112);
    R(4) = (R(31) + 72);
    GM_CALLV(0x8086F6C4u, 0x8023A270u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 180);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(29) + 84);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x8086F6ECu, 0x80167420u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(29) + 180);
    R(4) = (R(29) + 116);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x8086F708u, 0x80167800u, 0);
    R(12) = ld32(base, (R(29) + 116));
    R(3) = (R(29) + 116);
    R(4) = (R(29) + 180);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8086F720u, ctx->ctr, 0);
    R(3) = (R(29) + 84);
    GM_CALLV(0x8086F728u, 0x8016A8E0u, 0);
    R(0) = lr;
}

/* fn_2_101FA0 (fn_2_101FA0, 76 bytes) */
static void bs_m_86f750(GM_CTX) {
    GM_FN(0x8086F750); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 7);
    R(31) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(3) + 28));
    R(12) = ld32(base, (R(12) + 8));
    ctx->ctr = R(12);
    R(3) = (R(3) + 28);
    GM_CALLV(0x8086F780u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8086F788u, 0x8086F610u, 0);
    R(0) = lr;
}

/* fn_2_101FF0 (fn_2_101FF0, 448 bytes) */
static void bs_m_86f7a0(GM_CTX) {
    GM_FN(0x8086F7A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(4) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -25664);
    { uint32_t ea_ = (R(4) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(30) = R(5) |R(5);
    { uint32_t ea_ = (R(31) + 0); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(29) = R(4) |R(4);
    { uint32_t ea_ = (R(31) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(28) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 224); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 40); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 44); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 48); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 52); stfs(base, ea_, ctx->f[4].d); }
    st16(base, (R(3) + 56), R(0));
    st16(base, (R(3) + 58), R(5));
    { uint32_t ea_ = (R(3) + 60); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 64); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = R(3) + 28; R(12) = ld32(base, ea_); R(3) = ea_; }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[5].d); }
    R(12) = ld32(base, (R(12) + 12));
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    ctx->ctr = R(12);
    GM_CALLV(0x8086F830u, ctx->ctr, 0);
    R(12) = ld32(base, (R(28) + 180));
    R(3) = (R(28) + 180);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8086F844u, ctx->ctr, 0);
    R(5) = (0 + 0x809A0000u);
    R(0) = ld8(base, (R(5) + -12056));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8086F878; }
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(31) + 60); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(4) + -12052);
    { uint32_t ea_ = (R(31) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(4) + -12052); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(5) + -12056), R(0));
L_8086F878:;
    { uint32_t ea_ = (R(29) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 128);
    { uint32_t ea_ = (R(29) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 64); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x8086F88Cu, 0x801C0BD0u, 0);
    R(0) = -(int32_t)R(30);
    st16(base, (f + 8), R(0));
    R(3) = (f + 128);
    R(4) = (f + 8);
    GM_CALLV(0x8086F8A0u, 0x8016EEF0u, 0);
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 80);
    { uint32_t ea_ = (f + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x8086F8B4u, 0x801C0BD0u, 0);
    R(3) = (f + 128);
    R(4) = (f + 80);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8086F8C4u, 0x801C0540u, 0);
    { uint32_t ea_ = (R(31) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 32);
    { uint32_t ea_ = (R(31) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    GM_CALLV(0x8086F8D8u, 0x801C0BD0u, 0);
    R(3) = (f + 128);
    R(4) = (f + 32);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8086F8E8u, 0x801C0540u, 0);
    R(3) = (R(28) + 116);
    R(4) = (f + 128);
    GM_CALLV(0x8086F8F4u, 0x8016A170u, 0);
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(28) + 116);
    R(4) = (R(4) + -12052);
    GM_CALLV(0x8086F904u, 0x8016A150u, 0);
    R(3) = (f + 16);
    R(4) = (R(28) + 116);
    R(5) = (0 + 0);
    R(6) = (0 + 2);
    GM_CALLV(0x8086F918u, 0x8000D500u, 0);
    R(0) = ld8(base, (R(28) + 228));
    R(3) = (R(28) + 116);
    st8(base, (f + 19), R(0));
    R(6) = (f + 12);
    R(4) = (0 + 0);
    R(5) = (0 + 2);
    R(0) = ld32(base, (f + 16));
    R(7) = (0 + 0);
    st32(base, (f + 12), R(0));
    GM_CALLV(0x8086F940u, 0x801685E0u, 0);
    R(0) = lr;
}

/* fn_2_1021B0 (fn_2_1021B0, 80 bytes) */
static void bs_m_86f960(GM_CTX) {
    GM_FN(0x8086F960); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 28));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 28);
    GM_CALLV(0x8086F988u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 116));
    R(3) = (R(31) + 116);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8086F99Cu, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_102200 (fn_2_102200, 16 bytes) */
static void bs_m_86f9b0(GM_CTX) {
    R(0) = (0 + 255);
    st8(base, (R(3) + 0), R(0));
    st8(base, (R(3) + 1), R(0));
}

/* fn_2_102230 (fn_2_102230, 36 bytes) */
static void bs_m_86f9e0(GM_CTX) {
    R(0) = ld8(base, (R(3) + 0));
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086F9F4; }
    R(3) = (0 + 1);
    return;
L_8086F9F4:;
    R(3) = ld8(base, (R(3) + 1));
    R(0) = (R(3) + -5);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* fn_2_102260 (fn_2_102260, 236 bytes) */
static void bs_m_86fa10(GM_CTX) {
    GM_FN(0x8086FA10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    GM_CALLV(0x8086FA30u, 0x8086F9E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8086FAE4; }
    R(0) = ld8(base, (R(31) + 2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8086FAD8; }
    R(3) = ld8(base, (R(31) + 0));
    R(0) = ld8(base, (R(31) + 1));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8086FA6C; }
    R(0) = ((int32_t)R(3) * 144);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) + R(0);
    GM_CALLV(0x8086FA68u, 0x800D81D0u, 0);
    goto L_8086FAA8;
L_8086FA6C:;
    cr_cmp_u(ctx, 0, R(3), 0x5u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086FA88; }
    R(0) = ((int32_t)R(3) * 144);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) + R(0);
    GM_CALLV(0x8086FA88u, 0x800D81D0u, 0);
L_8086FA88:;
    R(0) = ld8(base, (R(31) + 1));
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086FAA8; }
    R(0) = ((int32_t)R(0) * 144);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) + R(0);
    GM_CALLV(0x8086FAA8u, 0x800D81D0u, 0);
L_8086FAA8:;
    R(3) = ld8(base, (R(31) + 0));
    cr_cmp_u(ctx, 0, R(3), 0x5u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086FABC; }
    R(0) = (R(3) + 1);
    st8(base, (R(31) + 0), R(0));
L_8086FABC:;
    R(3) = ld8(base, (R(31) + 1));
    cr_cmp_u(ctx, 0, R(3), 0x5u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086FAD0; }
    R(0) = (R(3) + -1);
    st8(base, (R(31) + 1), R(0));
L_8086FAD0:;
    R(0) = (0 + 4);
    st8(base, (R(31) + 2), R(0));
L_8086FAD8:;
    R(3) = ld8(base, (R(31) + 2));
    R(0) = (R(3) + -1);
    st8(base, (R(31) + 2), R(0));
L_8086FAE4:;
    R(0) = lr;
}

/* fn_2_102350 (fn_2_102350, 72 bytes) */
static void bs_m_86fb00(GM_CTX) {
    GM_FN(0x8086FB00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8086FB34; }
    R(3) = R(4) |R(4);
    R(4) = (0 + 21);
    GM_CALLV(0x8086FB2Cu, 0x800B3600u, 0);
    R(0) = (0 + 1);
    st8(base, (R(31) + 0), R(0));
L_8086FB34:;
    R(0) = lr;
}

/* fn_2_1023A0 (fn_2_1023A0, 76 bytes) */
static void bs_m_86fb50(GM_CTX) {
    GM_FN(0x8086FB50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8086FB88; }
    R(3) = R(4) |R(4);
    R(4) = (0 + 21);
    R(5) = (0 + 0);
    GM_CALLV(0x8086FB80u, 0x800B3750u, 0);
    R(0) = (0 + 0);
    st8(base, (R(31) + 0), R(0));
L_8086FB88:;
    R(0) = lr;
}

/* fn_2_1023F0 (fn_2_1023F0, 16 bytes) */
static void bs_m_86fba0(GM_CTX) {
    R(0) = (0 + 0);
    st8(base, (R(3) + 0), R(0));
    st8(base, (R(3) + 1), R(0));
}

/* fn_2_102400 (fn_2_102400, 152 bytes) */
static void bs_m_86fbb0(GM_CTX) {
    GM_FN(0x8086FBB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(8) = ld8(base, (R(3) + 1));
    cr_cmp_u(ctx, 0, R(8), 0x2u);
    if ((!CR_BIT(ctx, 0))) { goto L_8086FC34; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(5));
    if ((!CR_BIT(ctx, 2))) { goto L_8086FC10; }
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8086FC10; }
    R(0) = (R(8) + 1);
    st8(base, (R(3) + 1), R(0));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 0))) { goto L_8086FC10; }
    R(3) = R(4) |R(4);
    R(4) = (0 + 21);
    R(5) = (0 + 0);
    GM_CALLV(0x8086FC00u, 0x800B3720u, 0);
    R(0) = (0 + 0);
    st8(base, (R(31) + 0), R(0));
    goto L_8086FC34;
    goto L_8086FC34;
L_8086FC10:;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8086FC2C; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(5));
    if ((!CR_BIT(ctx, 2))) { goto L_8086FC2C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8086FC28u, 0x8086FB00u, 0);
    goto L_8086FC34;
L_8086FC2C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8086FC34u, 0x8086FB50u, 0);
L_8086FC34:;
    R(0) = lr;
}

/* fn_2_102630 (fn_2_102630, 540 bytes) */
static void bs_m_86fde0(GM_CTX) {
    GM_FN(0x8086FDE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 5880);
    R(28) = R(3) |R(3);
    R(3) = (R(3) + 1112);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x8086FE24u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 84);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 112);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8086FE3Cu, 0x800DF180u, 0);
    st32(base, (R(28) + 1140), R(3));
    R(3) = (R(28) + 1140);
    R(4) = (R(31) + 112);
    GM_CALLV(0x8086FE4Cu, 0x80239E30u, 0);
    st32(base, (f + 32), R(3));
    R(29) = R(3) |R(3);
    R(3) = (R(28) + 1144);
    R(4) = (f + 32);
    R(5) = (R(28) + 1112);
    R(6) = (0 + 815);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8086FE70u, 0x80169D90u, 0);
    R(3) = (R(28) + 1144);
    GM_CALLV(0x8086FE78u, 0x80064BF0u, 0);
    R(3) = (R(28) + 1140);
    R(4) = (R(31) + 112);
    GM_CALLV(0x8086FE84u, 0x8023A200u, 0);
    st32(base, (f + 24), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(28) + 1208);
    R(4) = (f + 28);
    st32(base, (f + 28), R(29));
    R(5) = (f + 24);
    R(6) = (R(28) + 1112);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x8086FEACu, 0x80166830u, 0);
    st32(base, (f + 44), R(30));
    R(3) = (R(28) + 1208);
    R(4) = (R(28) + 1144);
    R(5) = (f + 44);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x8086FEC8u, 0x80166BD0u, 0);
    R(12) = ld32(base, (R(28) + 1144));
    R(3) = (R(28) + 1144);
    R(4) = (R(28) + 1208);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8086FEE0u, ctx->ctr, 0);
    R(3) = (R(28) + 1140);
    R(4) = (R(31) + 128);
    GM_CALLV(0x8086FEECu, 0x8023A270u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(28) + 1252);
    R(4) = (f + 20);
    st32(base, (f + 20), R(29));
    R(5) = (f + 16);
    R(6) = (R(28) + 1112);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x8086FF14u, 0x80167420u, 0);
    st32(base, (f + 40), R(30));
    R(3) = (R(28) + 1252);
    R(4) = (R(28) + 1144);
    R(5) = (f + 40);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x8086FF30u, 0x80167800u, 0);
    R(12) = ld32(base, (R(28) + 1144));
    R(3) = (R(28) + 1144);
    R(4) = (R(28) + 1252);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8086FF48u, ctx->ctr, 0);
    R(30) = (0 + 0x80940000u);
    R(3) = (R(28) + 1252);
    { uint32_t ea_ = (R(30) + -25664); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    GM_CALLV(0x8086FF5Cu, 0x80167B20u, 0);
    R(3) = (R(28) + 1140);
    R(4) = (R(31) + 128);
    GM_CALLV(0x8086FF68u, 0x8023A190u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(28) + 1296);
    R(4) = (f + 12);
    st32(base, (f + 12), R(29));
    R(5) = (f + 8);
    R(6) = (R(28) + 1112);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x8086FF90u, 0x80165C30u, 0);
    st32(base, (f + 36), R(31));
    R(3) = (R(28) + 1296);
    R(4) = (R(28) + 1144);
    R(5) = (f + 36);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x8086FFACu, 0x80165FD0u, 0);
    R(12) = ld32(base, (R(28) + 1144));
    R(3) = (R(28) + 1144);
    R(4) = (R(28) + 1296);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8086FFC4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(30) + -25664); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(28) + 1296);
    R(4) = (0 + 0);
    GM_CALLV(0x8086FFD4u, 0x801662F0u, 0);
    R(3) = (R(28) + 1112);
    GM_CALLV(0x8086FFDCu, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_102850 (fn_2_102850, 180 bytes) */
static void bs_m_870000(GM_CTX) {
    GM_FN(0x80870000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 12);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 12), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 14), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 20);
    st16(base, (f + 16), R(0));
    GM_CALLV(0x80870054u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x80870068u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 16));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x8087007Cu, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1144);
    R(4) = (R(31) + 124);
    GM_CALLV(0x80870088u, 0x8016A170u, 0);
    R(3) = (R(31) + 1144);
    R(4) = (R(31) + 220);
    GM_CALLV(0x80870094u, 0x8016A150u, 0);
    R(3) = (R(31) + 1144);
    R(4) = (0 + 0);
    GM_CALLV(0x808700A0u, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_102910 (fn_2_102910, 104 bytes) */
static void bs_m_8700c0(GM_CTX) {
    GM_FN(0x808700C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80940000u);
    R(4) = (0 + 0x80970000u);
    R(4) = (R(4) + 6024);
    { uint32_t ea_ = (R(5) + -25508); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (f + 8);
    { uint32_t ea_ = (R(3) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(3) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(7) = (0 + 0);
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = R(3) + 2652; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 160));
    ctx->ctr = R(12);
    GM_CALLV(0x80870118u, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_102980 (fn_2_102980, 276 bytes) */
static void bs_m_870130(GM_CTX) {
    GM_FN(0x80870130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(4) = (0 + 0x80940000u);
    R(25) = (R(3) + 1860);
    R(4) = (R(4) + -25576);
    R(24) = (R(3) + 2580);
    { uint32_t ea_ = (R(4) + 16); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(26) = (0 + 128);
    { uint32_t ea_ = (R(4) + 20); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(27) = (0 + 768);
    { uint32_t ea_ = (R(4) + 24); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    R(28) = (0 + 64);
    { uint32_t ea_ = (R(4) + 28); ctx->f[28].d = ctx->ps1[28] = ldfs(base, ea_); }
    R(29) = (0 + 32);
    { uint32_t ea_ = (R(4) + 32); ctx->f[27].d = ctx->ps1[27] = ldfs(base, ea_); }
    R(30) = (0 + 2);
    { uint32_t ea_ = (R(4) + 36); ctx->f[26].d = ctx->ps1[26] = ldfs(base, ea_); }
    R(31) = (0 + 8);
L_808701B4:;
    { uint32_t ea_ = (R(25) + 60); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(25) |R(25);
    { uint32_t ea_ = (R(25) + 64); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(25) + 68); stfs(base, ea_, ctx->f[29].d); }
    { uint32_t ea_ = (R(25) + 72); stfs(base, ea_, ctx->f[28].d); }
    { uint32_t ea_ = (R(25) + 76); stfs(base, ea_, ctx->f[27].d); }
    { uint32_t ea_ = (R(25) + 80); stfs(base, ea_, ctx->f[26].d); }
    st16(base, (R(25) + 84), R(26));
    st16(base, (R(25) + 86), R(27));
    st16(base, (R(25) + 38), R(28));
    st16(base, (R(25) + 28), R(29));
    st16(base, (R(25) + 30), R(30));
    st16(base, (R(25) + 34), R(31));
    st16(base, (R(25) + 36), R(26));
    GM_CALLV(0x808701F0u, 0x8086F2A0u, 0);
    R(25) = (R(25) + 144);
    cr_cmp_u(ctx, 0, R(25), R(24));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808701B4; }
    R(11) = (f + 48);
    R(0) = lr;
}

/* fn_2_102AA0 (fn_2_102AA0, 276 bytes) */
static void bs_m_870250(GM_CTX) {
    GM_FN(0x80870250); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(4) = (0 + 0x80940000u);
    R(25) = (R(3) + 1860);
    R(4) = (R(4) + -25576);
    R(24) = (R(3) + 2580);
    { uint32_t ea_ = (R(4) + 16); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(26) = (0 + 128);
    { uint32_t ea_ = (R(4) + 20); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(27) = (0 + 768);
    { uint32_t ea_ = (R(4) + 24); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    R(28) = (0 + 64);
    { uint32_t ea_ = (R(4) + 28); ctx->f[28].d = ctx->ps1[28] = ldfs(base, ea_); }
    R(29) = (0 + 32);
    { uint32_t ea_ = (R(4) + 32); ctx->f[27].d = ctx->ps1[27] = ldfs(base, ea_); }
    R(30) = (0 + 2);
    { uint32_t ea_ = (R(4) + 36); ctx->f[26].d = ctx->ps1[26] = ldfs(base, ea_); }
    R(31) = (0 + 8);
L_808702D4:;
    { uint32_t ea_ = (R(25) + 60); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(25) |R(25);
    { uint32_t ea_ = (R(25) + 64); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(25) + 68); stfs(base, ea_, ctx->f[29].d); }
    { uint32_t ea_ = (R(25) + 72); stfs(base, ea_, ctx->f[28].d); }
    { uint32_t ea_ = (R(25) + 76); stfs(base, ea_, ctx->f[27].d); }
    { uint32_t ea_ = (R(25) + 80); stfs(base, ea_, ctx->f[26].d); }
    st16(base, (R(25) + 84), R(26));
    st16(base, (R(25) + 86), R(27));
    st16(base, (R(25) + 38), R(28));
    st16(base, (R(25) + 28), R(29));
    st16(base, (R(25) + 30), R(30));
    st16(base, (R(25) + 34), R(31));
    st16(base, (R(25) + 36), R(26));
    GM_CALLV(0x80870310u, 0x80088E80u, 0);
    R(25) = (R(25) + 144);
    cr_cmp_u(ctx, 0, R(25), R(24));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808702D4; }
    R(11) = (f + 48);
    R(0) = lr;
}

/* fn_2_102BC0 (fn_2_102BC0, 168 bytes) */
static void bs_m_870370(GM_CTX) {
    GM_FN(0x80870370); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -25576);
    { uint32_t ea_ = (R(4) + 40); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -25588);
    R(30) = (R(31) + 5);
    R(29) = (R(3) + 1860);
    R(28) = R(3) |R(3);
L_808703B4:;
    R(4) = ld8(base, (R(31) + 0));
    R(3) = (R(28) + 1144);
    R(5) = (f + 24);
    GM_CALLV(0x808703C4u, 0x80168180u, 0);
    R(3) = (f + 24);
    R(4) = (f + 8);
    GM_CALLV(0x808703D0u, 0x8016F130u, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(29) |R(29);
    R(4) = (f + 8);
    GM_CALLV(0x808703E0u, 0x8086F2F0u, 0);
    R(31) = (R(31) + 1);
    R(29) = (R(29) + 144);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808703B4; }
    R(0) = lr;
}

/* fn_2_102C70 (fn_2_102C70, 84 bytes) */
static void bs_m_870420(GM_CTX) {
    GM_FN(0x80870420); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1860);
    R(30) = (R(3) + 2580);
L_8087043C:;
    R(12) = ld32(base, (R(31) + 116));
    R(3) = (R(31) + 116);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80870450u, ctx->ctr, 0);
    R(31) = (R(31) + 144);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087043C; }
    R(0) = lr;
}

/* fn_2_102CD0 (fn_2_102CD0, 72 bytes) */
static void bs_m_870480(GM_CTX) {
    GM_FN(0x80870480); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 2604);
    R(30) = (R(3) + 2652);
L_8087049C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808704A4u, 0x8086F9B0u, 0);
    R(31) = (R(31) + 3);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087049C; }
    R(0) = lr;
}

/* fn_2_102D20 (fn_2_102D20, 88 bytes) */
static void bs_m_8704d0(GM_CTX) {
    GM_FN(0x808704D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 2604);
    R(30) = (R(3) + 2652);
    R(29) = R(3) |R(3);
L_808704F4:;
    R(3) = R(31) |R(31);
    R(4) = (R(29) + 1860);
    GM_CALLV(0x80870500u, 0x8086FA10u, 0);
    R(31) = (R(31) + 3);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808704F4; }
    R(0) = lr;
}

/* fn_2_102E20 (fn_2_102E20, 136 bytes) */
static void bs_m_8705d0(GM_CTX) {
    GM_FN(0x808705D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(24) = R(3) |R(3);
    R(26) = (R(3) + 2948);
    R(25) = (R(3) + 3500);
    R(30) = (0 + 10);
    R(31) = (0 + 4);
    R(27) = (0 + 0x80430000u);
    R(28) = (0 + 3);
    R(29) = (0 + 0x80940000u);
L_80870604:;
    { uint32_t ea_ = (R(29) + -25664); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(26) |R(26);
    R(0) = ld8(base, (R(27) + -25304));
    R(4) = R(24) |R(24);
    st8(base, (R(26) + 74), R(0));
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[4].u = ctx->f[1].u;
    st8(base, (R(26) + 69), R(28));
    GM_CALLV(0x8087062Cu, 0x800DB530u, 0);
    st8(base, (R(26) + 71), R(30));
    st32(base, (R(26) + 60), R(31));
    R(26) = (R(26) + 92);
    cr_cmp_u(ctx, 0, R(26), R(25));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80870604; }
    R(11) = (f + 48);
    R(0) = lr;
}

/* fn_2_102EB0 (fn_2_102EB0, 516 bytes) */
static void bs_m_870660(GM_CTX) {
    GM_FN(0x80870660); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 240);
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -25664);
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 160); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
    R(27) = R(3) |R(3);
    R(30) = (R(31) + 76);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 80); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(5) = (f + 160);
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (0 + 1);
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(3) + 1144);
    GM_CALLV(0x808706D8u, 0x80168180u, 0);
    R(3) = (f + 160);
    R(4) = (f + 96);
    GM_CALLV(0x808706E4u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 96); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(27) + 2948);
    { uint32_t ea_ = (f + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 48);
    { uint32_t ea_ = (f + 100); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (f + 40);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 104); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x8087074Cu, 0x800DB590u, 0);
    { uint32_t ea_ = (f + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(28) = (R(30) + 5);
    { uint32_t ea_ = (f + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = (R(27) + 3040);
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[1].d); }
    R(30) = (R(30) + 1);
    { uint32_t ea_ = (f + 72); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 76); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 80); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80870774:;
    R(4) = ld8(base, (R(30) + 0));
    R(3) = (R(27) + 1144);
    R(5) = (f + 112);
    GM_CALLV(0x80870784u, 0x80168180u, 0);
    R(3) = (f + 112);
    R(4) = (f + 84);
    GM_CALLV(0x80870790u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 84); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (f + 88); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 32);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[29].d);
    { uint32_t ea_ = (f + 92); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[30].d);
    { uint32_t ea_ = (f + 68); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
    { uint32_t ea_ = (f + 64); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 84); stfs(base, ea_, ctx->f[2].d); }
    R(5) = (f + 24);
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x808707E4u, 0x800DB590u, 0);
    R(30) = (R(30) + 1);
    { uint32_t ea_ = (f + 56); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(30), R(28));
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[3].d); }
    R(29) = (R(29) + 92);
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[2].d); }
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80870774; }
    { uint32_t ea_ = (f + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(31) + 164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    R(5) = (f + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80870834u, 0x800DB590u, 0);
    R(11) = (f + 240);
    R(0) = lr;
}

/* fn_2_1030C0 (fn_2_1030C0, 72 bytes) */
static void bs_m_870870(GM_CTX) {
    GM_FN(0x80870870); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 2948);
    R(30) = (R(3) + 3500);
L_8087088C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80870894u, 0x800DAE80u, 0);
    R(31) = (R(31) + 92);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087088C; }
    R(0) = lr;
}

/* fn_2_103110 (fn_2_103110, 84 bytes) */
static void bs_m_8708c0(GM_CTX) {
    GM_FN(0x808708C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 2948);
    R(30) = (R(3) + 3500);
L_808708DC:;
    R(12) = ld32(base, (R(31) + 0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x808708F0u, ctx->ctr, 0);
    R(31) = (R(31) + 92);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808708DC; }
    R(0) = lr;
}

/* fn_2_103170 (fn_2_103170, 72 bytes) */
static void bs_m_870920(GM_CTX) {
    GM_FN(0x80870920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 2948);
    R(30) = (R(3) + 3500);
L_8087093C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80870944u, 0x800DAED0u, 0);
    R(31) = (R(31) + 92);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087093C; }
    R(0) = lr;
}

/* fn_2_103270 (fn_2_103270, 196 bytes) */
static void bs_m_870a20(GM_CTX) {
    GM_FN(0x80870A20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 2597));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870A68; }
    R(5) = (f + 144);
    R(4) = (0 + 2);
    R(3) = (R(3) + 1144);
    GM_CALLV(0x80870A50u, 0x80168180u, 0);
    R(3) = (f + 144);
    R(4) = (f + 32);
    GM_CALLV(0x80870A5Cu, 0x8016F130u, 0);
    R(3) = (R(31) + 2580);
    R(4) = (f + 32);
    GM_CALLV(0x80870A68u, 0x8086F4A0u, 0);
L_80870A68:;
    R(0) = ld8(base, (R(31) + 2598));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870A9C; }
    R(3) = (R(31) + 1144);
    R(5) = (f + 96);
    R(4) = (0 + 3);
    GM_CALLV(0x80870A84u, 0x80168180u, 0);
    R(3) = (f + 96);
    R(4) = (f + 20);
    GM_CALLV(0x80870A90u, 0x8016F130u, 0);
    R(3) = (R(31) + 2580);
    R(4) = (f + 20);
    GM_CALLV(0x80870A9Cu, 0x8086F4F0u, 0);
L_80870A9C:;
    R(0) = ld8(base, (R(31) + 2599));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870AD0; }
    R(3) = (R(31) + 1144);
    R(5) = (f + 48);
    R(4) = (0 + 3);
    GM_CALLV(0x80870AB8u, 0x80168180u, 0);
    R(3) = (f + 48);
    R(4) = (f + 8);
    GM_CALLV(0x80870AC4u, 0x8016F130u, 0);
    R(3) = (R(31) + 2580);
    R(4) = (f + 8);
    GM_CALLV(0x80870AD0u, 0x8086F580u, 0);
L_80870AD0:;
    R(0) = lr;
}

/* fn_2_103340 (fn_2_103340, 220 bytes) */
static void bs_m_870af0(GM_CTX) {
    GM_FN(0x80870AF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 3592));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870B1C; }
    R(3) = (0 + 0);
    goto L_80870BB4;
L_80870B1C:;
    R(31) = (0 + 0x80970000u);
    R(3) = (R(3) + 1140);
    R(4) = (R(31) + 6008);
    GM_CALLV(0x80870B2Cu, 0x8023A270u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (R(30) + 1252);
    R(4) = (R(30) + 1144);
    R(5) = (f + 12);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80870B48u, 0x80167800u, 0);
    R(12) = ld32(base, (R(30) + 1144));
    R(3) = (R(30) + 1144);
    R(4) = (R(30) + 1252);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80870B60u, ctx->ctr, 0);
    R(3) = (R(30) + 1140);
    R(4) = (R(31) + 6008);
    GM_CALLV(0x80870B6Cu, 0x8023A190u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1296);
    R(4) = (R(30) + 1144);
    R(5) = (f + 8);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80870B88u, 0x80165FD0u, 0);
    R(12) = ld32(base, (R(30) + 1144));
    R(3) = (R(30) + 1144);
    R(4) = (R(30) + 1296);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80870BA0u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = (0 + 0);
    st8(base, (R(30) + 3592), R(3));
    R(3) = (0 + 1);
    st8(base, (R(30) + 3593), R(0));
L_80870BB4:;
    R(0) = lr;
}

/* fn_2_103520 (fn_2_103520, 268 bytes) */
static void bs_m_870cd0(GM_CTX) {
    GM_FN(0x80870CD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 3592));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870DC4; }
    { uint32_t ea_ = R(3) + 1252; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80870D04u, ctx->ctr, 0);
    R(12) = ld32(base, (R(30) + 1296));
    R(3) = (R(30) + 1296);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80870D18u, ctx->ctr, 0);
    R(0) = ld8(base, (R(30) + 3593));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80870DC4; }
    R(3) = (R(30) + 1252);
    R(4) = (0 + 0);
    GM_CALLV(0x80870D30u, 0x80167B50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870DC4; }
    R(31) = (0 + 0x80970000u);
    R(3) = (R(30) + 1140);
    R(4) = (R(31) + 6036);
    GM_CALLV(0x80870D48u, 0x8023A270u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (R(30) + 1252);
    R(4) = (R(30) + 1144);
    R(5) = (f + 12);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80870D64u, 0x80167800u, 0);
    R(12) = ld32(base, (R(30) + 1144));
    R(3) = (R(30) + 1144);
    R(4) = (R(30) + 1252);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80870D7Cu, ctx->ctr, 0);
    R(3) = (R(30) + 1140);
    R(4) = (R(31) + 6036);
    GM_CALLV(0x80870D88u, 0x8023A190u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1296);
    R(4) = (R(30) + 1144);
    R(5) = (f + 8);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80870DA4u, 0x80165FD0u, 0);
    R(12) = ld32(base, (R(30) + 1144));
    R(3) = (R(30) + 1144);
    R(4) = (R(30) + 1296);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80870DBCu, ctx->ctr, 0);
    R(0) = (0 + 1);
    st8(base, (R(30) + 3593), R(0));
L_80870DC4:;
    R(0) = lr;
}

/* fn_2_103630 (fn_2_103630, 228 bytes) */
static void bs_m_870de0(GM_CTX) {
    GM_FN(0x80870DE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + -1);
    R(0) = (R(4) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(29) = R(3) |R(3);
    st8(base, (R(3) + 3598), R(4));
    st8(base, (R(3) + 1072), R(5));
    if ((CR_BIT(ctx, 1))) { goto L_80870E68; }
    R(4) = (0 + 0x80430000u);
    R(4) = (R(4) + -25320);
    R(0) = ld8(base, (R(4) + 1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80870E6C; }
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(6) = ld32(base, (R(4) + -24456));
    R(4) = (R(5) + -25312);
    R(0) = ld32(base, (R(5) + -25312));
    R(5) = ld32(base, (R(6) + 0));
    R(6) = ld32(base, (R(6) + 4));
    R(4) = ld32(base, (R(4) + 4));
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) |R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80870E6C; }
    GM_CALLV(0x80870E64u, 0x80870AF0u, 0);
    goto L_80870E6C;
L_80870E68:;
    GM_CALLV(0x80870E6Cu, 0x80870AF0u, 0);
L_80870E6C:;
    R(3) = (0 + 0x80940000u);
    R(30) = (R(29) + 1396);
    R(3) = (R(3) + -25576);
    R(29) = (R(29) + 1860);
    { uint32_t ea_ = (R(3) + 12); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(31) = (0 + 40);
L_80870E84:;
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(30) |R(30);
    st8(base, (R(30) + 228), R(31));
    GM_CALLV(0x80870E94u, 0x8086F750u, 0);
    R(30) = (R(30) + 232);
    cr_cmp_u(ctx, 0, R(30), R(29));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80870E84; }
    R(0) = lr;
}

/* fn_2_103A20 (fn_2_103A20, 180 bytes) */
static void bs_m_8711d0(GM_CTX) {
    GM_FN(0x808711D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(5) = (f + 24);
    R(28) = R(3) |R(3);
    R(3) = (R(3) + 1144);
    GM_CALLV(0x80871208u, 0x80168180u, 0);
    R(3) = (f + 24);
    R(4) = (f + 8);
    GM_CALLV(0x80871214u, 0x8016F130u, 0);
    R(3) = (0 + 0x80940000u);
    R(30) = (int16_t)ld16(base, (R(28) + 3588));
    R(3) = (R(3) + -25576);
    R(29) = (R(28) + 1396);
    { uint32_t ea_ = (R(3) + 12); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(28) = (R(28) + 1860);
    R(31) = (0 + 40);
L_80871230:;
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(29) |R(29);
    R(4) = (f + 8);
    R(5) = (int16_t)R(30);
    st8(base, (R(29) + 228), R(31));
    GM_CALLV(0x80871248u, 0x8086F7A0u, 0);
    R(29) = (R(29) + 232);
    R(30) = (R(30) + 0x10000u);
    cr_cmp_u(ctx, 0, R(29), R(28));
    R(30) = (R(30) + -32768);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80871230; }
    R(0) = lr;
}

/* fn_2_103AE0 (fn_2_103AE0, 72 bytes) */
static void bs_m_871290(GM_CTX) {
    GM_FN(0x80871290); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1396);
    R(30) = (R(3) + 1860);
L_808712AC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808712B4u, 0x8086F960u, 0);
    R(31) = (R(31) + 232);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808712AC; }
    R(0) = lr;
}

/* fn_2_103B30 (fn_2_103B30, 72 bytes) */
static void bs_m_8712e0(GM_CTX) {
    GM_FN(0x808712E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 3500);
    R(30) = (R(3) + 3508);
L_808712FC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871304u, 0x8086FBA0u, 0);
    R(31) = (R(31) + 2);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808712FC; }
    R(0) = lr;
}

/* fn_2_103C50 (fn_2_103C50, 80 bytes) */
static void bs_m_871400(GM_CTX) {
    GM_FN(0x80871400); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 3500);
    R(30) = (0 + 0);
L_8087141C:;
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x80871428u, 0x8086FB50u, 0);
    R(30) = (R(30) + 1);
    R(31) = (R(31) + 2);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087141C; }
    R(0) = lr;
}

/* fn_2_103F30 (fn_2_103F30, 108 bytes) */
static void bs_m_8716e0(GM_CTX) {
    GM_FN(0x808716E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 8);
    R(31) = R(3) |R(3);
    R(5) = (int16_t)ld16(base, (R(3) + 3584));
    R(5) = (R(5) + -256);
    st16(base, (R(3) + 3584), R(5));
    st16(base, (f + 8), R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25480); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8087171Cu, 0x80237BD0u, 0);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(31) + 3580); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + -25576);
    { uint32_t ea_ = (R(3) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_103FA0 (fn_2_103FA0, 112 bytes) */
static void bs_m_871750(GM_CTX) {
    GM_FN(0x80871750); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 8);
    R(31) = R(3) |R(3);
    R(5) = (int16_t)ld16(base, (R(3) + 3586));
    R(5) = (R(5) + 512);
    st16(base, (R(3) + 3586), R(5));
    st16(base, (f + 8), R(5));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25480); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8087178Cu, 0x80237BD0u, 0);
    R(3) = (0 + 0x80940000u);
    R(3) = (R(3) + -25576);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 20));
    st16(base, (R(31) + 260), R(0));
    R(0) = lr;
}

/* fn_2_104010 (fn_2_104010, 128 bytes) */
static void bs_m_8717c0(GM_CTX) {
    GM_FN(0x808717C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(5) = (f + 24);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1144);
    GM_CALLV(0x808717E4u, 0x80168180u, 0);
    R(3) = (f + 24);
    R(4) = (f + 8);
    GM_CALLV(0x808717F0u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(31) + 1372); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(3) + -25576);
    { uint32_t ea_ = (R(3) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 1368);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1376); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1380); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 1384); stfs(base, ea_, ctx->f[1].d); }
    R(12) = ld32(base, (R(31) + 1368));
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x8087182Cu, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_104090 (fn_2_104090, 572 bytes) */
static void bs_m_871840(GM_CTX) {
    GM_FN(0x80871840); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -25664);
    { uint32_t ea_ = (R(4) + 0); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 32); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 200); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(4) + 188); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 192); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 196); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 800); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 804); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 792); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 796); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808718ACu, 0x80043CA0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808718B4u, 0x8086FDE0u, 0);
    R(12) = ld32(base, (R(29) + 1368));
    R(3) = (R(29) + 1368);
    R(4) = (R(29) + 1340);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 8));
    ctx->ctr = R(12);
    GM_CALLV(0x808718D0u, ctx->ctr, 0);
    R(31) = ld32(base, (R(29) + 4));
    R(30) = R(31) & 0x1u;
    CR0(ctx, R(30));
    if ((CR_BIT(ctx, 2))) { goto L_8087192C; }
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(29) + 3516);
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = rotl32(R(31), 12) & 0xFu;
    { uint32_t ea_ = (R(29) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (R(29) + 3568);
    { uint32_t ea_ = (R(29) + 3568); stfs(base, ea_, ctx->f[2].d); }
    R(6) = (R(29) + 232);
    R(7) = (R(29) + 268);
    R(8) = rotl32(R(31), 8) & 0xFFu;
    { uint32_t ea_ = (R(29) + 3572); stfs(base, ea_, ctx->f[1].d); }
    R(9) = rotl32(R(31), 16) & 0x1u;
    { uint32_t ea_ = (R(29) + 3576); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80871914u, 0x800D9130u, 0);
    { uint32_t ea_ = (R(29) + 3568); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 3572); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 3576); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 180); stfs(base, ea_, ctx->f[0].d); }
L_8087192C:;
    R(3) = (R(29) + 2580);
    GM_CALLV(0x80871934u, 0x8086F360u, 0);
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x10000u);
    { uint32_t ea_ = (R(29) + 3580); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80871944u, 0x800B2EE0u, 0);
    st16(base, (R(29) + 3584), R(3));
    R(3) = (0 + 0x10000u);
    GM_CALLV(0x80871950u, 0x800B2EE0u, 0);
    st16(base, (R(29) + 3586), R(3));
    R(3) = R(29) |R(29);
    GM_CALLV(0x8087195Cu, 0x80870130u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80871964u, 0x80870480u, 0);
    R(3) = R(29) |R(29);
    R(4) = rotl32(R(31), 20) & 0x3u;
    GM_CALLV(0x80871970u, 0x80870DE0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80871978u, 0x808712E0u, 0);
    R(3) = (R(29) + 1144);
    R(4) = (R(29) + 3508);
    GM_CALLV(0x80871984u, 0x8016A000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808719AC; }
    R(12) = ld32(base, (R(29) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(29) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -11896);
    ctx->ctr = R(12);
    GM_CALLV(0x808719A8u, ctx->ctr, 0);
    goto L_808719C8;
L_808719AC:;
    R(12) = ld32(base, (R(29) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(29) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -12024);
    ctx->ctr = R(12);
    GM_CALLV(0x808719C8u, ctx->ctr, 0);
L_808719C8:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x808719D0u, 0x80870000u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808719D8u, 0x808705D0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808719E0u, 0x80870660u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808719E8u, 0x80870870u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808719F0u, 0x80870370u, 0);
    R(3) = (0 + 0x80310000u);
    R(4) = (0 + 0x80430000u);
    R(3) = (R(3) + 23440);
    R(5) = ld32(base, (R(4) + -24120));
    R(0) = ld32(base, (R(3) + 8));
    R(4) = rotl32(R(31), 28) & 0x1u;
    R(3) = ld8(base, (R(5) + 4620));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    R(0) = ld8(base, (R(5) + 4621));
    if ((!CR_BIT(ctx, 2))) { goto L_80871A38; }
    cr_cmp_u(ctx, 0, R(3), 0x5u);
    if ((!CR_BIT(ctx, 2))) { goto L_80871A38; }
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    if ((!CR_BIT(ctx, 2))) { goto L_80871A38; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80871A5C; }
    R(3) = (0 + 2);
    goto L_80871A60;
L_80871A38:;
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -24708));
    R(0) = ld32(base, (R(3) + 2804));
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) ^ 0x1u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80871A5C; }
    R(3) = (0 + 2);
    goto L_80871A60;
L_80871A5C:;
    R(3) = (0 + 1);
L_80871A60:;
    R(0) = lr;
}

/* fn_2_1042D0 (fn_2_1042D0, 324 bytes) */
static void bs_m_871a80(GM_CTX) {
    GM_FN(0x80871A80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x80871AA8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -11896);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80871AC0u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80871B28; }
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80871AE4u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -11832);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80871AFCu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80871B28; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80871B18u, 0x80064F50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80871B28; }
    R(3) = (0 + 1);
    goto L_80871BB0;
L_80871B28:;
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80871B3Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B44u, 0x808716E0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B4Cu, 0x80871750u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B54u, 0x808704D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B5Cu, 0x80870250u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B64u, 0x808710D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B6Cu, 0x80870970u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B74u, 0x80871330u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B7Cu, 0x80870000u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B84u, 0x808717C0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B8Cu, 0x80870660u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B94u, 0x808708C0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871B9Cu, 0x80870370u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871BA4u, 0x808711D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871BACu, 0x80870A20u, 0);
    R(3) = (0 + 1);
L_80871BB0:;
    R(0) = lr;
}

/* fn_2_104420 (fn_2_104420, 112 bytes) */
static void bs_m_871bd0(GM_CTX) {
    GM_FN(0x80871BD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 1144));
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    R(3) = (R(3) + 1144);
    GM_CALLV(0x80871BF8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 1368));
    R(3) = (R(31) + 1368);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80871C0Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871C14u, 0x80870420u, 0);
    R(0) = ld8(base, (R(31) + 3592));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80871C28; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871C28u, 0x80871290u, 0);
L_80871C28:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_104490 (fn_2_104490, 56 bytes) */
static void bs_m_871c40(GM_CTX) {
    GM_FN(0x80871C40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80871C58u, 0x80871400u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80871C60u, 0x80870920u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1045D0 (fn_2_1045D0, 4 bytes) */
static void bs_m_871d80(GM_CTX) {

}

/* fn_2_1045E0 (fn_2_1045E0, 4 bytes) */
static void bs_m_871d90(GM_CTX) {

}

/* fn_2_1045F0 (fn_2_1045F0, 96 bytes) */
static void bs_m_871da0(GM_CTX) {
    GM_FN(0x80871DA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(30) = R(3) |R(3);
    R(31) = ld32(base, (R(4) + -25440));
    GM_CALLV(0x80871DC4u, 0x80871450u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
    if ((CR_BIT(ctx, 0))) { goto L_80871DE8; }
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -11832);
    ctx->ctr = R(12);
    GM_CALLV(0x80871DE8u, ctx->ctr, 0);
L_80871DE8:;
    R(0) = lr;
}

/* fn_2_104650 (fn_2_104650, 4 bytes) */
static void bs_m_871e00(GM_CTX) {

}

/* fn_2_104670 (fn_2_104670, 208 bytes) */
static void bs_m_871e20(GM_CTX) {
    GM_FN(0x80871E20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x80871E3Cu, 0x80871450u, 0);
    R(3) = (R(30) + 3516);
    GM_CALLV(0x80871E44u, 0x800D9560u, 0);
    { uint32_t ea_ = (R(30) + 3568); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (R(30) + 3572); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 3576); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 3572); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 3580); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_80871EC4; }
    R(4) = (0 + 0x80940000u);
    R(3) = (int16_t)ld16(base, (R(30) + 3546));
    R(4) = (R(4) + -25456);
    R(5) = (R(4) + 8);
    R(0) = R(0) | 0x0u;
L_80871E80:;
    R(0) = ld8(base, (R(4) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80871EB8; }
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 8);
    R(31) = ld32(base, (R(4) + -25248));
    R(4) = (R(30) + 172);
    GM_CALLV(0x80871EA0u, 0x8006A4B0u, 0);
    R(3) = R(31) |R(31);
    R(5) = (f + 8);
    R(4) = (0 + 682);
    R(6) = (0 + 0);
    GM_CALLV(0x80871EB4u, 0x80198C30u, 0);
    goto L_80871EC4;
L_80871EB8:;
    R(4) = (R(4) + 1);
    cr_cmp_u(ctx, 0, R(4), R(5));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80871E80; }
L_80871EC4:;
    R(0) = ld16(base, (R(30) + 3554));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80871ED8; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80871ED8u, 0x808700C0u, 0);
L_80871ED8:;
    R(0) = lr;
}

/* fn_2_104740 (fn_2_104740, 316 bytes) */
static void bs_m_871ef0(GM_CTX) {
    GM_FN(0x80871EF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8087200C; }
    R(4) = (0 + 0x80800000u);
    R(5) = (0 + 92);
    R(4) = (R(4) + 8064);
    R(6) = (0 + 6);
    R(3) = (R(3) + 2948);
    GM_CALLV(0x80871F30u, 0x802DCA98u, 0);
    { uint32_t a_ = R(29); R(31) = a_ + 0xA5Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80871F60; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x80871F4Cu, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80871F60; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80871F60u, 0x802D7B20u, 0);
L_80871F60:;
    R(4) = (0 + 0x80870000u);
    R(3) = (R(29) + 1860);
    R(4) = (R(4) + -3584);
    R(5) = (0 + 144);
    R(6) = (0 + 5);
    GM_CALLV(0x80871F78u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80870000u);
    R(3) = (R(29) + 1396);
    R(4) = (R(4) + -3808);
    R(5) = (0 + 232);
    R(6) = (0 + 2);
    GM_CALLV(0x80871F90u, 0x802DCA98u, 0);
    R(3) = (R(29) + 1340);
    R(4) = (0 + -1);
    GM_CALLV(0x80871F9Cu, 0x8016A780u, 0);
    R(3) = (R(29) + 1296);
    R(4) = (0 + -1);
    GM_CALLV(0x80871FA8u, 0x80165E70u, 0);
    R(3) = (R(29) + 1252);
    R(4) = (0 + -1);
    GM_CALLV(0x80871FB4u, 0x801676A0u, 0);
    R(3) = (R(29) + 1208);
    R(4) = (0 + -1);
    GM_CALLV(0x80871FC0u, 0x80166A70u, 0);
    R(3) = (R(29) + 1144);
    R(4) = (0 + -1);
    GM_CALLV(0x80871FCCu, 0x80169D20u, 0);
    R(3) = (R(29) + 1112);
    R(4) = (0 + -1);
    GM_CALLV(0x80871FD8u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80871FFC; }
    { uint32_t a_ = R(29); R(3) = a_ + 0x3D0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80871FF0; }
    R(4) = (0 + 0);
    GM_CALLV(0x80871FF0u, 0x800DAE00u, 0);
L_80871FF0:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80871FFCu, 0x800671B0u, 0);
L_80871FFC:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8087200C; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x8087200Cu, 0x80162920u, 0);
L_8087200C:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_104880 (fn_2_104880, 824 bytes) */
static void bs_m_872030(GM_CTX) {
    GM_FN(0x80872030); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 5880);
    R(3) = (R(29) + 472);
    R(27) = ld32(base, (R(29) + 472));
    R(6) = (R(29) + 484);
    R(5) = (R(29) + 496);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -12056);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 616);
    R(10) = ld32(base, (R(29) + 484));
    R(3) = (R(28) + 32);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 496));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808720B4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 32);
    R(27) = ld32(base, (f + 140));
    R(30) = (R(30) + 6612);
    R(12) = ld32(base, (f + 144));
    R(31) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(31) + 9072);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 16);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 32), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087211Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 508);
    R(6) = (R(29) + 520);
    R(5) = (R(29) + 532);
    R(27) = ld32(base, (R(29) + 508));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 644);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 96);
    R(10) = ld32(base, (R(29) + 520));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 532));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8087217Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 96);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 9072);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 80);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 96), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808721D8u, 0x8076D820u, 0);
    R(3) = (R(29) + 544);
    R(6) = (R(29) + 556);
    R(5) = (R(29) + 568);
    R(27) = ld32(base, (R(29) + 544));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 672);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 160);
    R(10) = ld32(base, (R(29) + 556));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 568));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80872238u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 160);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 9072);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 144);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 160), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80872294u, 0x8076D820u, 0);
    R(3) = (R(29) + 580);
    R(6) = (R(29) + 592);
    R(5) = (R(29) + 604);
    R(27) = ld32(base, (R(29) + 580));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 704);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 224);
    R(10) = ld32(base, (R(29) + 592));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 604));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808722F4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 224);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 9072);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 208);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 224), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80872350u, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_104D40 (fn_2_104D40, 76 bytes) */
static void bs_m_8724f0(GM_CTX) {
    GM_FN(0x808724F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1008);
    GM_CALLV(0x80872508u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80872524; }
    GM_CALLV(0x80872518u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80970000u);
    R(3) = (R(3) + 6688);
    st32(base, (R(31) + 96), R(3));
L_80872524:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_104D90 (fn_2_104D90, 76 bytes) */
static void bs_m_872540(GM_CTX) {
    GM_FN(0x80872540); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1008);
    GM_CALLV(0x80872558u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80872574; }
    GM_CALLV(0x80872568u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80970000u);
    R(3) = (R(3) + 6688);
    st32(base, (R(31) + 96), R(3));
L_80872574:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_104DE0 (fn_2_104DE0, 268 bytes) */
static void bs_m_872590(GM_CTX) {
    GM_FN(0x80872590); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    R(0) = ld16(base, (R(3) + 8));
    st32(base, (R(3) + 984), R(4));
    cr_cmp_u(ctx, 0, R(0), 0x251u);
    if ((!CR_BIT(ctx, 2))) { goto L_808725C0; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 984), R(0));
L_808725C0:;
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(6) = ld8(base, (R(4) + -25304));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(3) = ld32(base, (R(3) + -25136));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(5) = ld32(base, (f + 20));
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x80872600u, 0x80077810u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80872610; }
    R(3) = (0 + 2);
    goto L_80872688;
L_80872610:;
    R(5) = ld32(base, (R(31) + 4));
    R(0) = (0 + 0);
    st32(base, (R(31) + 980), R(0));
    R(3) = rotl32(R(5), 24) & 0xFFu;
    CR0(ctx, R(3));
    R(4) = R(5) & 0xFu;
    R(0) = rotl32(R(5), 16) & 0xFFu;
    st32(base, (R(31) + 976), R(4));
    st32(base, (R(31) + 988), R(3));
    st32(base, (R(31) + 992), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80872648; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80872648; }
    R(0) = (0 + 2);
    st32(base, (R(31) + 980), R(0));
L_80872648:;
    R(0) = ld32(base, (R(31) + 988));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80872668; }
    R(0) = ld32(base, (R(31) + 992));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80872668; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 980), R(0));
L_80872668:;
    R(12) = ld32(base, (R(31) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -11768);
    ctx->ctr = R(12);
    GM_CALLV(0x80872684u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_80872688:;
    R(0) = lr;
}

/* fn_2_104EF0 (fn_2_104EF0, 48 bytes) */
static void bs_m_8726a0(GM_CTX) {
    GM_FN(0x808726A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808726BCu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_104F20 (fn_2_104F20, 8 bytes) */
static void bs_m_8726d0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_104F30 (fn_2_104F30, 8 bytes) */
static void bs_m_8726e0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_104F40 (fn_2_104F40, 4 bytes) */
static void bs_m_8726f0(GM_CTX) {

}

/* fn_2_104F60 (fn_2_104F60, 232 bytes) */
static void bs_m_872710(GM_CTX) {
    GM_FN(0x80872710); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0);
    R(31) = R(3) |R(3);
    R(5) = ld32(base, (R(3) + 980));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8087273C; }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80872750; }
L_8087273C:;
    R(4) = ld32(base, (R(3) + 996));
    R(0) = ld32(base, (R(3) + 988));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80872750; }
    R(6) = (0 + 1);
L_80872750:;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80872778; }
    R(0) = (R(5) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_80872778; }
    R(4) = ld32(base, (R(3) + 1000));
    R(0) = ld32(base, (R(3) + 992));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80872778; }
    R(6) = (0 + 1);
L_80872778:;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808727E4; }
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -24656));
    GM_CALLV(0x8087278Cu, 0x800CE8C0u, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(3) = ld32(base, (R(3) + -25136));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(6) = ld8(base, (R(31) + 911));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(5) = ld32(base, (f + 20));
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x808727C8u, 0x800777B0u, 0);
    R(12) = ld32(base, (R(31) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -11704);
    ctx->ctr = R(12);
    GM_CALLV(0x808727E4u, ctx->ctr, 0);
L_808727E4:;
    R(0) = lr;
}

/* fn_2_105080 (fn_2_105080, 88 bytes) */
static void bs_m_872830(GM_CTX) {
    GM_FN(0x80872830); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8087286C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8087285Cu, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8087286C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8087286Cu, 0x80162920u, 0);
L_8087286C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_1050E0 (fn_2_1050E0, 448 bytes) */
static void bs_m_872890(GM_CTX) {
    GM_FN(0x80872890); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 6664);
    R(3) = (R(29) + 248);
    R(27) = ld32(base, (R(29) + 248));
    R(6) = (R(29) + 260);
    R(5) = (R(29) + 272);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -11784);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 320);
    R(10) = ld32(base, (R(29) + 260));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 272));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80872914u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 7048);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + 10832);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087297Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 284);
    R(6) = (R(29) + 296);
    R(5) = (R(29) + 308);
    R(27) = ld32(base, (R(29) + 284));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 352);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 296));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 308));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808729DCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 10832);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80872A38u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_1068F0 (fn_2_1068F0, 448 bytes) */
static void bs_m_8740a0(GM_CTX) {
    GM_FN(0x808740A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 7400);
    R(3) = (R(29) + 264);
    R(27) = ld32(base, (R(29) + 264));
    R(6) = (R(29) + 276);
    R(5) = (R(29) + 288);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -11656);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 336);
    R(10) = ld32(base, (R(29) + 276));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 288));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80874124u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 7784);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + 16992);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087418Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 300);
    R(6) = (R(29) + 312);
    R(5) = (R(29) + 324);
    R(27) = ld32(base, (R(29) + 300));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 360);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 312));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 324));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808741ECu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 16992);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80874248u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_106C30 (fn_2_106C30, 76 bytes) */
static void bs_m_8743e0(GM_CTX) {
    GM_FN(0x808743E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 928);
    GM_CALLV(0x808743F8u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80874414; }
    GM_CALLV(0x80874408u, 0x80064110u, 0);
    R(3) = (0 + 0x80970000u);
    R(3) = (R(3) + 7852);
    st32(base, (R(31) + 96), R(3));
L_80874414:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_106C80 (fn_2_106C80, 164 bytes) */
static void bs_m_874430(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -25192); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(7) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 208); stfs(base, ea_, ctx->f[0].d); }
    R(0) = rotl32(R(7), 20) & 0x1u;
    CR0(ctx, R(0));
    R(6) = rotl32(R(7), 15) & 0x7800u;
    R(5) = rotl32(R(7), 17) & 0x1E0u;
    { uint32_t ea_ = (R(3) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 216); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 924), R(7));
    st16(base, (R(3) + 920), R(6));
    st16(base, (R(3) + 918), R(5));
    st8(base, (R(3) + 923), R(4));
    st8(base, (R(3) + 922), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808744B4; }
    R(4) = (int16_t)R(5);
    R(0) = (0 + 0x43300000u);
    R(4) = R(4) ^ 0x80000000u;
    st32(base, (f + 12), R(4));
    R(5) = (0 + 0x80940000u);
    st32(base, (f + 8), R(0));
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(5) + -25184); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(4) + -25188); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 20));
    st16(base, (R(3) + 918), R(0));
L_808744B4:;
    R(4) = (0 + 0);
    R(0) = (0 + -16384);
    st16(base, (R(3) + 914), R(4));
    st16(base, (R(3) + 916), R(4));
    st16(base, (R(3) + 260), R(0));
    R(3) = (0 + 1);
}

/* fn_2_106D30 (fn_2_106D30, 312 bytes) */
static void bs_m_8744e0(GM_CTX) {
    GM_FN(0x808744E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld8(base, (R(3) + 923));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80874510; }
    R(0) = (R(4) + -1);
    st8(base, (R(3) + 923), R(0));
    R(3) = (0 + 1);
    goto L_80874604;
L_80874510:;
    R(0) = (int16_t)ld16(base, (R(3) + 916));
    R(4) = (f + 8);
    st16(base, (R(3) + 914), R(0));
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80874534u, 0x80237BD0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 920));
    R(4) = (0 + 0x43300000u);
    R(5) = (0 + 0x80940000u);
    R(3) = (0 + 0x80940000u);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 20), R(0));
    { uint32_t ea_ = (R(3) + -25172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 16), R(4));
    { uint32_t ea_ = (R(5) + -25184); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[2].u = ld64(base, ea_); }
    R(0) = ld8(base, (R(31) + 922));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    R(3) = (int16_t)ld16(base, (R(31) + 916));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = (int16_t)ld16(base, (R(31) + 918));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    R(3) = R(3) + R(0);
    st16(base, (R(31) + 916), R(3));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 24); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 28));
    st16(base, (R(31) + 260), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808745CC; }
    R(0) = (int16_t)ld16(base, (R(31) + 914));
    R(3) = R(3) & 0xC000u;
    R(0) = R(0) & 0xC000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80874600; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808745BC; }
    R(0) = (R(3) + 0x0u);
    cr_cmp_u(ctx, 0, R(0), 0x8000u);
    if ((!CR_BIT(ctx, 2))) { goto L_80874600; }
L_808745BC:;
    R(0) = ld32(base, (R(31) + 4));
    R(0) = rotl32(R(0), 20) & 0xF0u;
    st8(base, (R(31) + 923), R(0));
    goto L_80874600;
L_808745CC:;
    R(0) = (int16_t)ld16(base, (R(31) + 914));
    R(3) = R(3) & 0xC000u;
    R(0) = R(0) & 0xC000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80874600; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 16384);
    if ((CR_BIT(ctx, 2))) { goto L_808745F4; }
    R(0) = (R(3) + 0x0u);
    cr_cmp_u(ctx, 0, R(0), 0xC000u);
    if ((!CR_BIT(ctx, 2))) { goto L_80874600; }
L_808745F4:;
    R(0) = ld32(base, (R(31) + 4));
    R(0) = rotl32(R(0), 20) & 0xF0u;
    st8(base, (R(31) + 923), R(0));
L_80874600:;
    R(3) = (0 + 1);
L_80874604:;
    R(0) = lr;
}

/* fn_2_106E70 (fn_2_106E70, 88 bytes) */
static void bs_m_874620(GM_CTX) {
    GM_FN(0x80874620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8087465C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8087464Cu, 0x800642B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8087465C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8087465Cu, 0x80162920u, 0);
L_8087465C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_106ED0 (fn_2_106ED0, 76 bytes) */
static void bs_m_874680(GM_CTX) {
    GM_FN(0x80874680); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1000);
    GM_CALLV(0x80874698u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808746B4; }
    GM_CALLV(0x808746A8u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80970000u);
    R(3) = (R(3) + 8080);
    st32(base, (R(31) + 96), R(3));
L_808746B4:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_106F20 (fn_2_106F20, 92 bytes) */
static void bs_m_8746d0(GM_CTX) {
    GM_FN(0x808746D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = rotl32(R(0), 23) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80874718; }
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 8);
    R(31) = ld32(base, (R(4) + -25248));
    R(4) = (R(5) + 172);
    GM_CALLV(0x80874704u, 0x8006A4B0u, 0);
    R(3) = R(31) |R(31);
    R(5) = (f + 8);
    R(4) = (0 + 571);
    R(6) = (0 + 0);
    GM_CALLV(0x80874718u, 0x80198C30u, 0);
L_80874718:;
    R(0) = lr;
}

/* fn_2_106F80 (fn_2_106F80, 520 bytes) */
static void bs_m_874730(GM_CTX) {
    GM_FN(0x80874730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(7) = (0 + 0x80430000u);
    R(31) = (0 + 0x809A0000u);
    R(31) = (R(31) + -11528);
    R(30) = R(3) |R(3);
    R(6) = (R(30) + 986);
    R(8) = ld32(base, (R(3) + 4));
    st8(base, (R(3) + 910), R(4));
    R(4) = (R(30) + 172);
    R(0) = rotl32(R(8), 20) & 0x1u;
    R(5) = R(8) & 0xFFu;
    st8(base, (R(3) + 993), R(0));
    st8(base, (R(3) + 994), R(8));
    R(3) = ld32(base, (R(7) + -24976));
    GM_CALLV(0x80874780u, 0x8008DD50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808747B4; }
    R(3) = (0 + 0x80430000u);
    R(4) = ld8(base, (R(30) + 993));
    R(3) = (R(3) + -15968);
    R(0) = ld32(base, (R(30) + 4));
    R(3) = ld8(base, (R(3) + R(4)));
    R(0) = rotl32(R(0), 16) & 0xF000u;
    R(3) = (int8_t)R(3);
    R(3) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = (R(3) + 0x10000u);
    R(0) = (R(3) + -16384);
    st16(base, (R(30) + 986), R(0));
L_808747B4:;
    R(0) = ld32(base, (R(30) + 4));
    R(4) = rotl32(R(0), 12) & 0x7u;
    cr_cmp_u(ctx, 0, R(4), 0x7u);
    if ((CR_BIT(ctx, 0))) { goto L_808747C8; }
    R(4) = (0 + 0);
L_808747C8:;
    R(3) = (0 + 0x80940000u);
    R(0) = ld32(base, (R(30) + 4));
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(5) = (int16_t)ld16(base, (R(30) + 986));
    R(3) = (R(3) + -25168);
    R(6) = rotl32(R(0), 16) & 0x3u;
    R(3) = (int16_t)ld16(base, (R(3) + R(4)));
    R(0) = rotl32(R(0), 22) & 0x3u;
    st16(base, (R(30) + 984), R(3));
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x80430000u);
    st8(base, (R(30) + 992), R(6));
    R(3) = (R(3) + -25320);
    st16(base, (R(30) + 260), R(5));
    st8(base, (R(30) + 995), R(0));
    R(4) = ld32(base, (R(4) + -25136));
    R(4) = (R(4) + 0x90000u);
    st8(base, (R(4) + 277), R(0));
    R(0) = ld8(base, (R(3) + 1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808748B8; }
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 0x80430000u);
    R(5) = ld32(base, (R(3) + -24456));
    R(3) = (R(4) + -25312);
    R(0) = ld32(base, (R(4) + -25312));
    R(4) = ld32(base, (R(5) + 0));
    R(5) = ld32(base, (R(5) + 4));
    R(3) = ld32(base, (R(3) + 4));
    R(0) = R(4) &R(0);
    R(3) = R(5) &R(3);
    R(0) = R(3) |R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808748B8; }
    R(0) = ld8(base, (R(30) + 992));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808748A4; }
    R(3) = (0 + 0x80430000u);
    R(4) = ld8(base, (R(30) + 993));
    R(3) = (R(3) + -15968);
    R(0) = ld32(base, (R(30) + 4));
    R(4) = ld8(base, (R(3) + R(4)));
    R(3) = (R(30) + 916);
    R(0) = rotl32(R(0), 20) & 0xF000u;
    R(6) = (int16_t)ld16(base, (R(30) + 986));
    R(5) = (int8_t)R(4);
    R(4) = (R(31) + 80);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(0) = R(6) + R(0);
    st16(base, (R(30) + 260), R(0));
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8087489Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80874920;
L_808748A4:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_808748B8; }
    R(0) = ld8(base, (R(30) + 993));
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(30) + 993), R(0));
L_808748B8:;
    R(0) = ld8(base, (R(30) + 992));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808748E0; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 16);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808748DCu, ctx->ctr, 0);
    goto L_8087491C;
L_808748E0:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80874904; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 144);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80874900u, ctx->ctr, 0);
    goto L_8087491C;
L_80874904:;
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 80);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8087491Cu, ctx->ctr, 0);
L_8087491C:;
    R(3) = (0 + 1);
L_80874920:;
    R(0) = lr;
}

/* fn_2_107190 (fn_2_107190, 284 bytes) */
static void bs_m_874940(GM_CTX) {
    GM_FN(0x80874940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(4) + -25350));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8087497C; }
    R(0) = (0 + 0);
    st8(base, (R(3) + 990), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8087497Cu, ctx->ctr, 0);
L_8087497C:;
    R(0) = ld8(base, (R(31) + 995));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80874A44; }
    R(3) = (int16_t)ld16(base, (R(31) + 260));
    R(0) = (0 + 0x43300000u);
    R(5) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    R(3) = R(3) ^ 0x80000000u;
    st32(base, (f + 28), R(3));
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(5) + -25144); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 24), R(0));
    { uint32_t ea_ = (R(4) + -25152); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(3) + -25148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808749DC; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    goto L_808749E0;
L_808749DC:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
L_808749E0:;
    R(3) = (0 + 0x80940000u);
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(3) + -25148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 3);
    R(3) = ld32(base, (R(4) + -25136));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[0].d);
    R(3) = (R(3) + 0x90000u);
    st8(base, (R(3) + 276), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[2].d);
    R(3) = ld32(base, (R(4) + -25136));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    R(3) = (R(3) + 0x90000u);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(4) + -25136));
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 260); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 264); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[0].d); }
L_80874A44:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1072B0 (fn_2_1072B0, 48 bytes) */
static void bs_m_874a60(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(5) = ld8(base, (R(3) + 993));
    R(4) = (R(4) + -15968);
    R(0) = ld32(base, (R(3) + 4));
    R(3) = ld8(base, (R(4) + R(5)));
    R(0) = rotl32(R(0), 16) & 0xF000u;
    R(3) = (int8_t)R(3);
    R(3) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = (R(3) + 0x10000u);
    R(0) = (R(3) + -16384);
    R(3) = (int16_t)R(0);
}

/* fn_2_1072E0 (fn_2_1072E0, 76 bytes) */
static void bs_m_874a90(GM_CTX) {
    GM_FN(0x80874A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 990));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80874AC8; }
    R(0) = ld8(base, (R(3) + 991));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80874AC8; }
    GM_CALLV(0x80874AC0u, 0x808746D0u, 0);
    R(0) = (0 + 1);
    st8(base, (R(31) + 991), R(0));
L_80874AC8:;
    R(0) = lr;
}

/* fn_2_107330 (fn_2_107330, 72 bytes) */
static void bs_m_874ae0(GM_CTX) {
    R(5) = ld32(base, (R(3) + 4));
    R(4) = (0 + 0x80430000u);
    R(0) = (int16_t)ld16(base, (R(3) + 986));
    R(8) = (0 + 1);
    R(5) = rotl32(R(5), 20) & 0x1u;
    R(7) = (0 + 0);
    R(6) = R(5) ^ 0x1u;
    R(4) = (R(4) + -15968);
    R(4) = ld8(base, (R(4) + R(6)));
    R(5) = (int16_t)ld16(base, (R(3) + 984));
    R(4) = (int8_t)R(4);
    st8(base, (R(3) + 990), R(8));
    R(4) = ((int32_t)R(5) * (int32_t)R(4));
    st8(base, (R(3) + 991), R(7));
    st8(base, (R(3) + 993), R(6));
    st32(base, (R(3) + 976), R(4));
    st16(base, (R(3) + 988), R(0));
}

/* fn_2_107390 (fn_2_107390, 236 bytes) */
static void bs_m_874b40(GM_CTX) {
    GM_FN(0x80874B40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(6) = ld32(base, (R(4) + -24456));
    R(0) = ld32(base, (R(3) + 856));
    R(5) = ld32(base, (R(6) + 0));
    R(4) = ld32(base, (R(3) + 860));
    R(6) = ld32(base, (R(6) + 4));
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) |R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80874BA0; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -11448);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80874B9Cu, ctx->ctr, 0);
    goto L_80874C10;
L_80874BA0:;
    R(0) = (int16_t)ld16(base, (R(3) + 988));
    R(5) = (int16_t)ld16(base, (R(3) + 260));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
    if ((CR_BIT(ctx, 2))) { goto L_80874C10; }
    R(4) = ld32(base, (R(3) + 976));
    R(0) = (int16_t)R(4);
    R(0) = R(5) + R(0);
    st16(base, (R(3) + 260), R(0));
    R(3) = R(4) |R(4);
    GM_CALLV(0x80874BC8u, 0x802DE524u, 0);
    R(29) = (int16_t)ld16(base, (R(31) + 988));
    R(30) = R(3) |R(3);
    R(0) = (int16_t)ld16(base, (R(31) + 260));
    R(3) = R(0) - R(29);
    GM_CALLV(0x80874BDCu, 0x802DE514u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(30));
    if ((!CR_BIT(ctx, 0))) { goto L_80874C10; }
    R(0) = ld32(base, (R(31) + 4));
    st16(base, (R(31) + 260), R(29));
    R(0) = rotl32(R(0), 24) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80874C10; }
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 0);
    R(3) = ld32(base, (R(3) + -24568));
    R(5) = (0 + 3);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80874C10u, 0x800D8C60u, 0);
L_80874C10:;
    R(0) = lr;
}

/* fn_2_1076A0 (fn_2_1076A0, 48 bytes) */
static void bs_m_874e50(GM_CTX) {
    R(0) = ld8(base, (R(3) + 993));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80874E70; }
    R(0) = (int16_t)ld16(base, (R(3) + 984));
    R(0) = -(int32_t)R(0);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    st32(base, (R(3) + 976), R(0));
    return;
L_80874E70:;
    R(0) = (int16_t)ld16(base, (R(3) + 984));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    st32(base, (R(3) + 976), R(0));
}

/* fn_2_1076E0 (fn_2_1076E0, 224 bytes) */
static void bs_m_874e90(GM_CTX) {
    GM_FN(0x80874E90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(6) = ld32(base, (R(4) + -24456));
    R(0) = ld32(base, (R(3) + 856));
    R(5) = ld32(base, (R(6) + 0));
    R(4) = ld32(base, (R(3) + 860));
    R(6) = ld32(base, (R(6) + 4));
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) |R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80874EE0; }
    R(0) = (int16_t)ld16(base, (R(3) + 984));
    R(0) = -(int32_t)R(0);
    R(30) = rotl32(R(0), 12) & 0xFFFFF000u;
    goto L_80874EE8;
L_80874EE0:;
    R(0) = (int16_t)ld16(base, (R(3) + 984));
    R(30) = rotl32(R(0), 12) & 0xFFFFF000u;
L_80874EE8:;
    R(0) = ld8(base, (R(3) + 993));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80874EF8; }
    R(30) = -(int32_t)R(30);
L_80874EF8:;
    { int32_t v_ = (int32_t)R(30); ctx->xer_ca = v_ < 0 && (v_ & 0x7Fu) != 0; R(3) = (v_ >> 7); }
    GM_CALLV(0x80874F00u, 0x802DE524u, 0);
    R(0) = ld32(base, (R(31) + 976));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(30));
    if ((CR_BIT(ctx, 2))) { goto L_80874F40; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 0))) { goto L_80874F2C; }
    R(0) = R(0) - R(3);
    st32(base, (R(31) + 976), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(30));
    if ((!CR_BIT(ctx, 0))) { goto L_80874F40; }
    st32(base, (R(31) + 976), R(30));
    goto L_80874F40;
L_80874F2C:;
    R(0) = R(0) + R(3);
    st32(base, (R(31) + 976), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(30));
    if ((!CR_BIT(ctx, 1))) { goto L_80874F40; }
    st32(base, (R(31) + 976), R(30));
L_80874F40:;
    R(0) = ld32(base, (R(31) + 976));
    R(3) = (int16_t)ld16(base, (R(31) + 260));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0xFFFu) != 0; R(0) = (v_ >> 12); }
    R(0) = (int16_t)R(0);
    R(0) = R(3) + R(0);
    st16(base, (R(31) + 260), R(0));
    R(0) = lr;
}

/* fn_2_1077C0 (fn_2_1077C0, 88 bytes) */
static void bs_m_874f70(GM_CTX) {
    GM_FN(0x80874F70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80874FAC; }
    R(4) = (0 + 0);
    GM_CALLV(0x80874F9Cu, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80874FAC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80874FACu, 0x80162920u, 0);
L_80874FAC:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_107820 (fn_2_107820, 636 bytes) */
static void bs_m_874fd0(GM_CTX) {
    GM_FN(0x80874FD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(28) = (0 + 0x80970000u);
    R(29) = (0 + 0x809A0000u);
    R(28) = (R(28) + 8064);
    R(3) = (R(28) + 240);
    R(27) = ld32(base, (R(28) + 240));
    R(6) = (R(28) + 252);
    R(5) = (R(28) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + -11528);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 348);
    R(10) = ld32(base, (R(28) + 252));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80875054u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 8512);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 21072);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808750BCu, 0x8076D820u, 0);
    R(3) = (R(28) + 276);
    R(6) = (R(28) + 288);
    R(5) = (R(28) + 300);
    R(27) = ld32(base, (R(28) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 384);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8087511Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 21072);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80875178u, 0x8076D820u, 0);
    R(3) = (R(28) + 312);
    R(6) = (R(28) + 324);
    R(5) = (R(28) + 336);
    R(27) = ld32(base, (R(28) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 416);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 336));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808751D8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 21072);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80875234u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_1080A0 (fn_2_1080A0, 268 bytes) */
static void bs_m_875850(GM_CTX) {
    GM_FN(0x80875850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80970000u);
    R(7) = (R(7) + 8568);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 280);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -11320);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808758D4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(29) + -11320);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 8880);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80870000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 22880);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -11336);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -11320), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80875940u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_108AE0 (fn_2_108AE0, 1016 bytes) */
static void bs_m_876290(GM_CTX) {
    GM_FN(0x80876290); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 9840);
    R(30) = R(3) |R(3);
    R(28) = (0 + 0);
    R(4) = ld32(base, (R(4) + -24120));
    R(29) = ld32(base, (R(3) + 4));
    R(3) = ld32(base, (R(5) + -25104));
    R(5) = (0 + 1);
    R(4) = ld8(base, (R(4) + 4622));
    GM_CALLV(0x808762DCu, 0x800813F0u, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808762FC; }
    R(4) = (R(31) + 12);
    GM_CALLV(0x808762F0u, 0x802E1AB4u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808762FC; }
    R(28) = (0 + 1);
L_808762FC:;
    R(3) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -25044); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = R(29) & 0xFFu;
    CR0(ctx, R(4));
    st8(base, (R(30) + 9334), R(0));
    { uint32_t ea_ = (R(30) + 9336); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 9340), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80876348; }
    R(0) = rotl32(R(29), 24) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80876334; }
    R(0) = (0 + 7);
    st8(base, (R(30) + 9292), R(0));
    goto L_8087634C;
L_80876334:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8087634C; }
    R(0) = (0 + 6);
    st8(base, (R(30) + 9292), R(0));
    goto L_8087634C;
L_80876348:;
    st8(base, (R(30) + 9292), R(4));
L_8087634C:;
    R(0) = ld8(base, (R(30) + 9292));
    cr_cmp_u(ctx, 1, R(0), 0x6u);
    if ((!CR_BIT(ctx, 4))) { goto L_808763B4; }
    R(4) = (0 + 0x80370000u);
    R(3) = (R(30) + 296);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    GM_CALLV(0x80876374u, 0x800690C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80876398; }
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 28);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 48);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80876394u, 0x800DF180u, 0);
    goto L_80876664;
L_80876398:;
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 60);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 92);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808763B0u, 0x800DF180u, 0);
    goto L_80876664;
L_808763B4:;
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_80876558; }
    R(4) = (0 + 0x80370000u);
    R(3) = (R(30) + 296);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    GM_CALLV(0x808763D8u, 0x800690C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808763FC; }
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 28);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 48);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808763F8u, 0x800DF180u, 0);
    goto L_80876414;
L_808763FC:;
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 60);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 92);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80876414u, 0x800DF180u, 0);
L_80876414:;
    st32(base, (R(30) + 9268), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 112);
    GM_CALLV(0x80876424u, 0x80239F20u, 0);
    st32(base, (f + 56), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 124);
    GM_CALLV(0x80876434u, 0x80239F20u, 0);
    st32(base, (f + 60), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 136);
    GM_CALLV(0x80876444u, 0x80239F20u, 0);
    st32(base, (f + 64), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 112);
    GM_CALLV(0x80876454u, 0x80239F20u, 0);
    st32(base, (f + 68), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 124);
    GM_CALLV(0x80876464u, 0x80239F20u, 0);
    st32(base, (f + 72), R(3));
    R(0) = (R(30) + 296);
    R(3) = (R(30) + 324);
    R(4) = (f + 72);
    st32(base, (f + 8), R(0));
    R(5) = (f + 68);
    R(6) = (f + 64);
    R(7) = (f + 60);
    R(8) = (f + 56);
    R(9) = (0 + -1);
    R(10) = (0 + 5);
    GM_CALLV(0x80876494u, 0x8000A0C0u, 0);
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 148);
    GM_CALLV(0x808764A0u, 0x80239F20u, 0);
    st32(base, (f + 36), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 148);
    GM_CALLV(0x808764B0u, 0x80239F20u, 0);
    st32(base, (f + 40), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 148);
    GM_CALLV(0x808764C0u, 0x80239F20u, 0);
    st32(base, (f + 44), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 148);
    GM_CALLV(0x808764D0u, 0x80239F20u, 0);
    st32(base, (f + 48), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 148);
    GM_CALLV(0x808764E0u, 0x80239F20u, 0);
    st32(base, (f + 52), R(3));
    R(0) = (R(30) + 296);
    R(3) = (R(30) + 4796);
    R(4) = (f + 52);
    st32(base, (f + 8), R(0));
    R(5) = (f + 48);
    R(6) = (f + 44);
    R(7) = (f + 40);
    R(8) = (f + 36);
    R(9) = (0 + -1);
    R(10) = (0 + 5);
    GM_CALLV(0x80876510u, 0x8000A0C0u, 0);
    R(3) = (0 + 2);
    R(0) = (0 + 1);
    st8(base, (R(30) + 492), R(3));
    R(3) = (R(30) + 296);
    st8(base, (R(30) + 4964), R(0));
    GM_CALLV(0x80876528u, 0x800690E0u, 0);
    R(3) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -25040); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 9272); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 9308), R(0));
    { uint32_t ea_ = (R(30) + 9312); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 32));
    ctx->ctr = R(12);
    GM_CALLV(0x80876554u, ctx->ctr, 0);
    goto L_80876664;
L_80876558:;
    if ((!CR_BIT(ctx, 6))) { goto L_80876664; }
    R(4) = (0 + 0x80370000u);
    R(3) = (R(30) + 296);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    GM_CALLV(0x80876578u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 164);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 184);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80876590u, 0x800DF180u, 0);
    st32(base, (R(30) + 9268), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 196);
    GM_CALLV(0x808765A0u, 0x80239F20u, 0);
    st32(base, (f + 16), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 208);
    GM_CALLV(0x808765B0u, 0x80239F20u, 0);
    st32(base, (f + 20), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 220);
    GM_CALLV(0x808765C0u, 0x80239F20u, 0);
    st32(base, (f + 24), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 232);
    GM_CALLV(0x808765D0u, 0x80239F20u, 0);
    st32(base, (f + 28), R(3));
    R(3) = (R(30) + 9268);
    R(4) = (R(31) + 244);
    GM_CALLV(0x808765E0u, 0x80239F20u, 0);
    st32(base, (f + 32), R(3));
    R(0) = (R(30) + 296);
    R(3) = (R(30) + 324);
    R(4) = (f + 32);
    st32(base, (f + 8), R(0));
    R(5) = (f + 28);
    R(6) = (f + 24);
    R(7) = (f + 20);
    R(8) = (f + 16);
    R(9) = (0 + -1);
    R(10) = (0 + 5);
    GM_CALLV(0x80876610u, 0x8000A0C0u, 0);
    R(31) = (0 + 0);
    st8(base, (R(30) + 492), R(31));
    R(3) = (R(30) + 296);
    GM_CALLV(0x80876620u, 0x800690E0u, 0);
    R(4) = (0 + 0x80940000u);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -25044); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(4) + -25040); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 9272); stfs(base, ea_, ctx->f[1].d); }
    st16(base, (R(30) + 9308), R(31));
    { uint32_t ea_ = (R(30) + 9312); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 9316); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 9320); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 9324); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 9328); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 9332), R(31));
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 32));
    ctx->ctr = R(12);
    GM_CALLV(0x80876664u, ctx->ctr, 0);
L_80876664:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_109B20 (fn_2_109B20, 120 bytes) */
static void bs_m_8772d0(GM_CTX) {
    GM_FN(0x808772D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 9292));
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_80877318; }
    { uint32_t ea_ = R(3) + 324; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80877300u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 4796));
    R(3) = (R(31) + 4796);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80877314u, ctx->ctr, 0);
    goto L_80877330;
L_80877318:;
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_80877330; }
    { uint32_t ea_ = R(3) + 324; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80877330u, ctx->ctr, 0);
L_80877330:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_109BA0 (fn_2_109BA0, 160 bytes) */
static void bs_m_877350(GM_CTX) {
    GM_FN(0x80877350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 9292));
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_808773AC; }
    GM_CALLV(0x80877374u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 316));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808773D8; }
    R(12) = ld32(base, (R(31) + 4796));
    R(3) = (R(31) + 4796);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80877394u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 324));
    R(3) = (R(31) + 324);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808773A8u, ctx->ctr, 0);
    goto L_808773D8;
L_808773AC:;
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_808773D8; }
    GM_CALLV(0x808773B8u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 316));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808773D8; }
    R(12) = ld32(base, (R(31) + 324));
    R(3) = (R(31) + 324);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808773D8u, ctx->ctr, 0);
L_808773D8:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_109C40 (fn_2_109C40, 4 bytes) */
static void bs_m_8773f0(GM_CTX) {
    GM_TAIL(0x8000A3D0u, 0); return;
}

/* fn_2_109C60 (fn_2_109C60, 272 bytes) */
static void bs_m_877410(GM_CTX) {
    GM_FN(0x80877410); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80877500; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x12BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80877488; }
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 2972);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 100);
    GM_CALLV(0x80877458u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 172);
    R(4) = (R(4) + -3120);
    R(5) = (0 + 8);
    R(6) = (0 + 100);
    GM_CALLV(0x80877470u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80877488; }
    if ((CR_BIT(ctx, 2))) { goto L_80877488; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80877488u, 0x8016A030u, 0);
L_80877488:;
    { uint32_t a_ = R(29); R(31) = a_ + 0x144u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_808774D8; }
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 2972);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 100);
    GM_CALLV(0x808774A8u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 172);
    R(4) = (R(4) + -3120);
    R(5) = (0 + 8);
    R(6) = (0 + 100);
    GM_CALLV(0x808774C0u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808774D8; }
    if ((CR_BIT(ctx, 2))) { goto L_808774D8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808774D8u, 0x8016A030u, 0);
L_808774D8:;
    R(3) = (R(29) + 296);
    R(4) = (0 + -1);
    GM_CALLV(0x808774E4u, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x808774F0u, 0x8006C7F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80877500; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80877500u, 0x80162920u, 0);
L_80877500:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_10AC10 (fn_2_10AC10, 484 bytes) */
static void bs_m_8783c0(GM_CTX) {
    GM_FN(0x808783C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 10288);
    R(3) = (0 + 0x80940000u);
    R(3) = (R(3) + -24888);
    R(28) = (R(28) + -11272);
    R(7) = (R(29) + 1008);
    R(6) = (R(29) + 1020);
    R(5) = (R(29) + 1032);
    { uint32_t ea_ = (R(3) + 196); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(27) = ld32(base, (R(29) + 1008));
    R(30) = (R(28) + 0);
    { uint32_t ea_ = (R(3) + 108); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1080);
    { uint32_t ea_ = (R(3) + 156); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(28) + 24);
    R(12) = ld32(base, (R(7) + 4));
    R(11) = ld32(base, (R(7) + 8));
    R(10) = ld32(base, (R(29) + 1020));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1032));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80878468u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 24);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 11436);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -31312);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 12);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 24), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808784D0u, 0x8076D820u, 0);
    R(3) = (R(29) + 1044);
    R(6) = (R(29) + 1056);
    R(5) = (R(29) + 1068);
    R(27) = ld32(base, (R(29) + 1044));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1112);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 88);
    R(10) = ld32(base, (R(29) + 1056));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1068));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80878530u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 88);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -31312);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 72);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 88), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087858Cu, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_10E980 (fn_2_10E980, 1612 bytes) */
static void bs_m_87c130(GM_CTX) {
    GM_FN(0x8087C130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 11488);
    R(3) = (0 + 0x80940000u);
    R(3) = (R(3) + -24688);
    R(28) = (R(28) + -11136);
    R(7) = (R(29) + 1128);
    R(6) = (R(29) + 1140);
    R(5) = (R(29) + 1152);
    { uint32_t ea_ = (R(3) + 332); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(27) = ld32(base, (R(29) + 1128));
    R(30) = (R(28) + 0);
    { uint32_t ea_ = (R(3) + 336); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1416);
    { uint32_t ea_ = (R(3) + 204); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(28) + 24);
    R(12) = ld32(base, (R(7) + 4));
    R(11) = ld32(base, (R(7) + 8));
    R(10) = ld32(base, (R(29) + 1140));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1152));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 260), R(27));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x8087C1D8u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 24);
    R(27) = ld32(base, (f + 284));
    R(30) = (R(30) + 13204);
    R(12) = ld32(base, (f + 288));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(31) + -14464);
    R(10) = ld32(base, (f + 272));
    R(5) = (R(28) + 12);
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 24), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C240u, 0x8076D820u, 0);
    R(3) = (R(29) + 1164);
    R(6) = (R(29) + 1176);
    R(5) = (R(29) + 1188);
    R(27) = ld32(base, (R(29) + 1164));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1456);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 88);
    R(10) = ld32(base, (R(29) + 1176));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1188));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x8087C2A0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 88);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 72);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 88), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C2FCu, 0x8076D820u, 0);
    R(3) = (R(29) + 1200);
    R(6) = (R(29) + 1212);
    R(5) = (R(29) + 1224);
    R(27) = ld32(base, (R(29) + 1200));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1488);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 152);
    R(10) = ld32(base, (R(29) + 1212));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1224));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x8087C35Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 152);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 136);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 152), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C3B8u, 0x8076D820u, 0);
    R(3) = (R(29) + 1236);
    R(6) = (R(29) + 1248);
    R(5) = (R(29) + 1260);
    R(27) = ld32(base, (R(29) + 1236));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1528);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 216);
    R(10) = ld32(base, (R(29) + 1248));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1260));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x8087C418u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 216);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 200);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 216), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C474u, 0x8076D820u, 0);
    R(3) = (R(29) + 1272);
    R(6) = (R(29) + 1284);
    R(5) = (R(29) + 1296);
    R(27) = ld32(base, (R(29) + 1272));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1564);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 280);
    R(10) = ld32(base, (R(29) + 1284));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1296));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x8087C4D4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 280);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 264);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 280), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C530u, 0x8076D820u, 0);
    R(3) = (R(29) + 1308);
    R(6) = (R(29) + 1320);
    R(5) = (R(29) + 1332);
    R(27) = ld32(base, (R(29) + 1308));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1604);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 344);
    R(10) = ld32(base, (R(29) + 1320));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1332));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8087C590u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 344);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 328);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 344), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C5ECu, 0x8076D820u, 0);
    R(3) = (R(29) + 1344);
    R(6) = (R(29) + 1356);
    R(5) = (R(29) + 1368);
    R(27) = ld32(base, (R(29) + 1344));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1648);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 408);
    R(10) = ld32(base, (R(29) + 1356));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1368));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8087C64Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 408);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -14464);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 392);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 408), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C6A8u, 0x8076D820u, 0);
    R(3) = (R(29) + 1380);
    R(6) = (R(29) + 1392);
    R(5) = (R(29) + 1404);
    R(27) = ld32(base, (R(29) + 1380));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1680);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 472);
    R(10) = ld32(base, (R(29) + 1392));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1404));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8087C708u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 472);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -14464);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 456);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 472), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087C764u, 0x8076D820u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}

/* fn_2_111770 (fn_2_111770, 1148 bytes) */
static void bs_m_87ef20(GM_CTX) {
    GM_FN(0x8087EF20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 240);
    R(28) = (0 + 0x80970000u);
    R(7) = (0 + 0x80370000u);
    R(28) = (R(28) + 13256);
    R(27) = (0 + 0x809A0000u);
    R(4) = (R(7) + 32200);
    { uint32_t ea_ = (R(7) + 32200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(27) = (R(27) + -10616);
    R(3) = (R(28) + 3120);
    R(6) = (R(28) + 3132);
    R(5) = (R(28) + 3144);
    R(26) = ld32(base, (R(28) + 3120));
    R(29) = (0 + 0x80940000u);
    R(12) = ld32(base, (R(3) + 4));
    R(30) = (R(27) + 0);
    R(11) = ld32(base, (R(3) + 8));
    R(29) = (R(29) + -24312);
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(27) + 40);
    { uint32_t ea_ = (R(4) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(28) + 3300);
    R(10) = ld32(base, (R(28) + 3132));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 3144));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(27) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 176), R(26));
    st32(base, (f + 180), R(12));
    st32(base, (f + 184), R(11));
    st32(base, (f + 188), R(10));
    st32(base, (f + 192), R(9));
    st32(base, (f + 196), R(8));
    st32(base, (f + 200), R(7));
    st32(base, (f + 204), R(6));
    st32(base, (f + 208), R(0));
    GM_CALLV(0x8087EFD0u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(27) + 40);
    R(26) = ld32(base, (f + 200));
    R(30) = (R(30) + 16708);
    R(12) = ld32(base, (f + 204));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 208));
    R(4) = (R(31) + -3168);
    R(10) = ld32(base, (f + 188));
    R(5) = (R(27) + 28);
    R(9) = ld32(base, (f + 192));
    R(8) = ld32(base, (f + 196));
    R(7) = ld32(base, (f + 176));
    R(6) = ld32(base, (f + 180));
    R(0) = ld32(base, (f + 184));
    st32(base, (R(27) + 40), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087F038u, 0x8076D820u, 0);
    R(3) = (R(28) + 3156);
    R(6) = (R(28) + 3168);
    R(5) = (R(28) + 3180);
    R(26) = ld32(base, (R(28) + 3156));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3328);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 104);
    R(10) = ld32(base, (R(28) + 3168));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 3180));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 140), R(26));
    st32(base, (f + 144), R(12));
    st32(base, (f + 148), R(11));
    st32(base, (f + 152), R(10));
    st32(base, (f + 156), R(9));
    st32(base, (f + 160), R(8));
    st32(base, (f + 164), R(7));
    st32(base, (f + 168), R(6));
    st32(base, (f + 172), R(0));
    GM_CALLV(0x8087F098u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 104);
    R(26) = ld32(base, (f + 164));
    R(12) = ld32(base, (f + 168));
    R(4) = (R(31) + -3168);
    R(11) = ld32(base, (f + 172));
    R(5) = (R(27) + 88);
    R(10) = ld32(base, (f + 152));
    R(9) = ld32(base, (f + 156));
    R(8) = ld32(base, (f + 160));
    R(7) = ld32(base, (f + 140));
    R(6) = ld32(base, (f + 144));
    R(0) = ld32(base, (f + 148));
    st32(base, (R(27) + 104), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087F0F4u, 0x8076D820u, 0);
    R(3) = (R(28) + 3192);
    R(6) = (R(28) + 3204);
    R(5) = (R(28) + 3216);
    R(26) = ld32(base, (R(28) + 3192));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3360);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 168);
    R(10) = ld32(base, (R(28) + 3204));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 3216));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 104), R(26));
    st32(base, (f + 108), R(12));
    st32(base, (f + 112), R(11));
    st32(base, (f + 116), R(10));
    st32(base, (f + 120), R(9));
    st32(base, (f + 124), R(8));
    st32(base, (f + 128), R(7));
    st32(base, (f + 132), R(6));
    st32(base, (f + 136), R(0));
    GM_CALLV(0x8087F154u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 168);
    R(26) = ld32(base, (f + 128));
    R(12) = ld32(base, (f + 132));
    R(4) = (R(31) + -3168);
    R(11) = ld32(base, (f + 136));
    R(5) = (R(27) + 152);
    R(10) = ld32(base, (f + 116));
    R(9) = ld32(base, (f + 120));
    R(8) = ld32(base, (f + 124));
    R(7) = ld32(base, (f + 104));
    R(6) = ld32(base, (f + 108));
    R(0) = ld32(base, (f + 112));
    st32(base, (R(27) + 168), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087F1B0u, 0x8076D820u, 0);
    R(3) = (R(28) + 3228);
    R(6) = (R(28) + 3240);
    R(5) = (R(28) + 3252);
    R(26) = ld32(base, (R(28) + 3228));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3392);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 232);
    R(10) = ld32(base, (R(28) + 3240));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 3252));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 68), R(26));
    st32(base, (f + 72), R(12));
    st32(base, (f + 76), R(11));
    st32(base, (f + 80), R(10));
    st32(base, (f + 84), R(9));
    st32(base, (f + 88), R(8));
    st32(base, (f + 92), R(7));
    st32(base, (f + 96), R(6));
    st32(base, (f + 100), R(0));
    GM_CALLV(0x8087F210u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 232);
    R(26) = ld32(base, (f + 92));
    R(12) = ld32(base, (f + 96));
    R(4) = (R(31) + -3168);
    R(11) = ld32(base, (f + 100));
    R(5) = (R(27) + 216);
    R(10) = ld32(base, (f + 80));
    R(9) = ld32(base, (f + 84));
    R(8) = ld32(base, (f + 88));
    R(7) = ld32(base, (f + 68));
    R(6) = ld32(base, (f + 72));
    R(0) = ld32(base, (f + 76));
    st32(base, (R(27) + 232), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087F26Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 3264);
    R(6) = (R(28) + 3276);
    R(5) = (R(28) + 3288);
    R(26) = ld32(base, (R(28) + 3264));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3420);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 296);
    R(10) = ld32(base, (R(28) + 3276));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 3288));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 32), R(26));
    st32(base, (f + 36), R(12));
    st32(base, (f + 40), R(11));
    st32(base, (f + 44), R(10));
    st32(base, (f + 48), R(9));
    st32(base, (f + 52), R(8));
    st32(base, (f + 56), R(7));
    st32(base, (f + 60), R(6));
    st32(base, (f + 64), R(0));
    GM_CALLV(0x8087F2CCu, 0x8015F7C0u, 0);
    R(3) = (R(27) + 296);
    R(26) = ld32(base, (f + 56));
    R(12) = ld32(base, (f + 60));
    R(4) = (R(31) + -3168);
    R(11) = ld32(base, (f + 64));
    R(5) = (R(27) + 280);
    R(10) = ld32(base, (f + 44));
    R(9) = ld32(base, (f + 48));
    R(8) = ld32(base, (f + 52));
    R(7) = ld32(base, (f + 32));
    R(6) = ld32(base, (f + 36));
    R(0) = ld32(base, (f + 40));
    st32(base, (R(27) + 296), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8087F328u, 0x8076D820u, 0);
    R(0) = ld8(base, (R(27) + 344));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8087F384; }
    { uint32_t ea_ = (R(29) + 4); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(28) + 360);
    { uint32_t ea_ = (R(29) + 60); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(29) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1296); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 1300); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 1320); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 1324); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1328); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1332); stfs(base, ea_, ctx->f[3].d); }
    st8(base, (R(27) + 344), R(0));
L_8087F384:;
    R(11) = (f + 240);
    R(0) = lr;
}

/* fn_2_111D70 (fn_2_111D70, 200 bytes) */
static void bs_m_87f520(GM_CTX) {
    GM_FN(0x8087F520); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1616);
    GM_CALLV(0x8087F53Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8087F5CC; }
    GM_CALLV(0x8087F54Cu, 0x80064110u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (R(31) + 916);
    R(4) = (R(4) + 16940);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x8087F560u, 0x80069020u, 0);
    R(30) = (R(31) + 948);
    R(0) = (0 + 0);
    R(4) = (0 + 0x80170000u);
    R(5) = (0 + 0x80170000u);
    st32(base, (R(31) + 944), R(0));
    R(3) = R(30) |R(30);
    R(4) = (R(4) + -25392);
    R(5) = (R(5) + -25312);
    R(6) = (0 + 64);
    R(7) = (0 + 3);
    GM_CALLV(0x8087F58Cu, 0x802DC9A0u, 0);
    R(4) = (0 + 0x80830000u);
    R(5) = (0 + 0x80160000u);
    R(3) = (R(30) + 204);
    R(6) = (0 + 44);
    R(4) = (R(4) + 27680);
    R(5) = (R(5) + 27248);
    R(7) = (0 + 3);
    GM_CALLV(0x8087F5ACu, 0x802DC9A0u, 0);
    R(4) = (0 + 0x800E0000u);
    R(5) = (0 + 0x807D0000u);
    R(3) = (R(31) + 1284);
    R(6) = (0 + 96);
    R(4) = (R(4) + -20176);
    R(5) = (R(5) + 26720);
    R(7) = (0 + 3);
    GM_CALLV(0x8087F5CCu, 0x802DC9A0u, 0);
L_8087F5CC:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_111E40 (fn_2_111E40, 204 bytes) */
static void bs_m_87f5f0(GM_CTX) {
    GM_FN(0x8087F5F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    R(31) = R(4) |R(4);
    R(4) = (0 + -1);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 916);
    R(5) = ld32(base, (R(5) + 31816));
    GM_CALLV(0x8087F640u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (0 + 0x80970000u);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (0 + 0x80970000u);
    R(5) = (R(5) + 16904);
    R(4) = (R(4) + 16928);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8087F660u, 0x800DF180u, 0);
    R(0) = ((int32_t)R(31) * 24);
    R(6) = (0 + 0x80940000u);
    ctx->f[1].u = ctx->f[29].u;
    st32(base, (R(30) + 944), R(3));
    R(6) = (R(6) + -24176);
    ctx->f[2].u = ctx->f[30].u;
    ctx->f[3].u = ctx->f[31].u;
    R(3) = (R(30) + 948);
    R(4) = (R(30) + 916);
    R(5) = (R(30) + 944);
    R(6) = R(6) + R(0);
    GM_CALLV(0x8087F690u, 0x800BC2E0u, 0);
    R(3) = (R(30) + 916);
    GM_CALLV(0x8087F698u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_111F10 (fn_2_111F10, 72 bytes) */
static void bs_m_87f6c0(GM_CTX) {
    GM_FN(0x8087F6C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1284);
    R(30) = (R(3) + 1572);
L_8087F6DC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8087F6E4u, 0x800DAE80u, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087F6DC; }
    R(0) = lr;
}

/* fn_2_111F60 (fn_2_111F60, 84 bytes) */
static void bs_m_87f710(GM_CTX) {
    GM_FN(0x8087F710); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1284);
    R(30) = (R(3) + 1572);
L_8087F72C:;
    R(12) = ld32(base, (R(31) + 0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x8087F740u, ctx->ctr, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087F72C; }
    R(0) = lr;
}

/* fn_2_111FC0 (fn_2_111FC0, 72 bytes) */
static void bs_m_87f770(GM_CTX) {
    GM_FN(0x8087F770); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1284);
    R(30) = (R(3) + 1572);
L_8087F78C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8087F794u, 0x800DAED0u, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8087F78C; }
    R(0) = lr;
}

/* original_onCreate__13daObjKinoko_cFv (original_onCreate__13daObjKinoko_cFv, 712 bytes) */
static void bs_original_onCreate__13daObjKinoko_cFv_87f8e0(GM_CTX) {
    GM_FN(0x8087F8E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(6) = ld32(base, (R(3) + 4));
    R(28) = (0 + 0x80940000u);
    R(28) = (R(28) + -24224);
    R(4) = (0 + 0x43300000u);
    R(7) = R(6) & 0xFu;
    st32(base, (f + 24), R(4));
    { uint32_t ea_ = (R(28) + 104); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = R(6) & 0x1000u;
    CR0(ctx, R(0));
    st32(base, (f + 28), R(7));
    R(4) = rotl32(R(6), 28) & 0x1u;
    { uint32_t ea_ = (R(28) + 152); ctx->f[1].u = ld64(base, ea_); }
    R(0) = rotl32(R(6), 30) & 0x4u;
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    R(5) = (R(28) + 96);
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[2].d); }
    R(31) = R(3) |R(3);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(5) + R(0)); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[2].d); }
    st8(base, (R(3) + 1612), R(4));
    if ((CR_BIT(ctx, 2))) { goto L_8087F96C; }
    { uint32_t ea_ = (R(28) + 108); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
L_8087F96C:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8087F99C; }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 116); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    { uint32_t ea_ = (R(28) + 112); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    { uint32_t ea_ = (R(28) + 120); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[0].d); }
    goto L_8087F9C4;
L_8087F99C:;
    R(0) = R(7) & 0x1u;
    CR0(ctx, R(0));
    { uint32_t ea_ = (R(28) + 124); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    if ((CR_BIT(ctx, 2))) { goto L_8087F9B0; }
    { uint32_t ea_ = (R(28) + 128); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    goto L_8087F9C4;
L_8087F9B0:;
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 116); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 112); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 172); stfs(base, ea_, ctx->f[0].d); }
L_8087F9C4:;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[30].d);
    R(5) = rotl32(R(6), 24) & 0x1u;
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(28) + 120); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 28), R(5));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    st32(base, (f + 24), R(0));
    { uint32_t ea_ = (R(28) + 132); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 136); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 800); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(28) + 152); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(28) + 104); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 804); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 792); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 796); stfs(base, ea_, ctx->f[4].d); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8087FA10u, 0x8087F5F0u, 0);
    R(29) = (0 + 128);
    st32(base, (f + 8), R(29));
    R(3) = (R(31) + 1572);
    R(4) = (0 + 64);
    R(5) = (0 + 32);
    R(6) = (0 + 2);
    R(7) = (0 + 2048);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    R(10) = (0 + 8);
    GM_CALLV(0x8087FA3Cu, 0x800DF860u, 0);
    st32(base, (f + 8), R(29));
    R(3) = (R(31) + 1592);
    R(4) = (0 + 64);
    R(5) = (0 + 32);
    R(6) = (0 + 2);
    R(7) = (0 + 2048);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    R(10) = (0 + 8);
    GM_CALLV(0x8087FA64u, 0x800DF860u, 0);
    { uint32_t ea_ = (R(28) + 120); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 8192);
    { uint32_t ea_ = (R(28) + 140); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 16);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[31].d);
    st16(base, (f + 16), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[30].d * ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(28) + 144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8087FA98u, 0x80237C40u, 0);
    { uint32_t ea_ = (R(28) + 120); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(27) = (R(31) + 1284);
    { uint32_t ea_ = (R(28) + 128); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].u = ctx->f[31].u;
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[30].d);
    R(3) = R(27) |R(27);
    ctx->f[5].u = ctx->f[31].u ^ 0x8000000000000000ull;
    R(4) = R(31) |R(31);
    R(5) = (0 + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[29].d);
    ctx->f[3].u = ctx->f[29].u;
    R(6) = (0 + 1);
    R(7) = (0 + 0);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d / ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    GM_CALLV(0x8087FADCu, 0x800DB180u, 0);
    { uint32_t ea_ = (R(28) + 148); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(30) = (0 + 0x80000u);
    R(0) = (R(30) + 384);
    R(29) = (0 + 10);
    ctx->f[1].u = ctx->f[31].u;
    R(0) = R(0) | 0xC00u;
    ctx->f[2].u = ctx->f[29].u;
    st8(base, (R(27) + 71), R(29));
    ctx->f[4].u = ctx->f[30].u;
    R(4) = R(31) |R(31);
    ctx->f[5].u = ctx->f[3].u;
    st32(base, (R(27) + 60), R(0));
    R(3) = (R(27) + 96);
    R(5) = (0 + -8192);
    R(6) = (0 + 1);
    R(7) = (0 + 0);
    GM_CALLV(0x8087FB20u, 0x800DB180u, 0);
    { uint32_t ea_ = (R(28) + 148); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (R(30) + 256);
    R(0) = R(0) | 0x800u;
    ctx->f[2].u = ctx->f[29].u;
    ctx->f[4].u = ctx->f[3].u;
    st8(base, (R(27) + 167), R(29));
    ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
    R(4) = R(31) |R(31);
    ctx->f[5].u = ctx->f[30].u ^ 0x8000000000000000ull;
    st32(base, (R(27) + 156), R(0));
    R(3) = (R(27) + 192);
    R(5) = (0 + 8192);
    R(6) = (0 + 1);
    R(7) = (0 + 0);
    GM_CALLV(0x8087FB5Cu, 0x800DB180u, 0);
    R(0) = (R(30) + 128);
    st8(base, (R(27) + 263), R(29));
    R(0) = R(0) | 0x400u;
    R(3) = R(31) |R(31);
    st32(base, (R(27) + 252), R(0));
    GM_CALLV(0x8087FB74u, 0x8087F6C0u, 0);
    R(3) = (0 + 1);
    R(11) = (f + 64);
    R(0) = lr;
}

/* fn_2_112400 (fn_2_112400, 240 bytes) */
static void bs_m_87fbb0(GM_CTX) {
    GM_FN(0x8087FBB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8087FBD0u, 0x80064F50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8087FBE0; }
    R(3) = (0 + 1);
    goto L_8087FC88;
L_8087FBE0:;
    R(0) = ld8(base, (R(31) + 1612));
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -24216);
    R(3) = R(31) |R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(12) = R(4) + R(0);
    R(30) = (int16_t)ld16(base, (R(4) + R(0)));
    R(11) = (int16_t)ld16(base, (R(12) + 4));
    R(10) = (int16_t)ld16(base, (R(12) + 8));
    R(9) = (int16_t)ld16(base, (R(12) + 12));
    R(8) = (int16_t)ld16(base, (R(12) + 16));
    R(7) = (int16_t)ld16(base, (R(12) + 20));
    R(6) = (int16_t)ld16(base, (R(12) + 24));
    R(5) = (int16_t)ld16(base, (R(12) + 28));
    R(4) = (int16_t)ld16(base, (R(12) + 32));
    R(0) = (int16_t)ld16(base, (R(12) + 36));
    st16(base, (R(31) + 1586), R(30));
    st16(base, (R(31) + 1576), R(11));
    st16(base, (R(31) + 1578), R(10));
    st16(base, (R(31) + 1582), R(9));
    st16(base, (R(31) + 1584), R(8));
    st16(base, (R(31) + 1606), R(7));
    st16(base, (R(31) + 1596), R(6));
    st16(base, (R(31) + 1598), R(5));
    st16(base, (R(31) + 1602), R(4));
    st16(base, (R(31) + 1604), R(0));
    GM_CALLV(0x8087FC4Cu, 0x8087F7C0u, 0);
    R(0) = ld8(base, (R(31) + 1613));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8087FC68; }
    R(4) = (int16_t)ld16(base, (R(31) + 1586));
    R(0) = (int16_t)ld16(base, (R(31) + 1606));
    st16(base, (R(31) + 1572), R(4));
    st16(base, (R(31) + 1592), R(0));
L_8087FC68:;
    st8(base, (R(31) + 1613), R(3));
    R(3) = (R(31) + 1572);
    GM_CALLV(0x8087FC74u, 0x800DF890u, 0);
    R(3) = (R(31) + 1592);
    GM_CALLV(0x8087FC7Cu, 0x800DF890u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8087FC84u, 0x8087F710u, 0);
    R(3) = (0 + 1);
L_8087FC88:;
    R(0) = lr;
}

/* fn_2_1124F0 (fn_2_1124F0, 124 bytes) */
static void bs_m_87fca0(GM_CTX) {
    GM_FN(0x8087FCA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(3) + 124);
    GM_CALLV(0x8087FCC8u, 0x801C0BD0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 1574));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x8087FCDCu, 0x8016ECB0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 1594));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x8087FCF0u, 0x8016EEF0u, 0);
    R(4) = (0 + 0x80940000u);
    R(3) = (R(31) + 948);
    { uint32_t ea_ = (R(4) + -24076); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(31) + 124);
    GM_CALLV(0x8087FD04u, 0x800BC6B0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_112570 (fn_2_112570, 36 bytes) */
static void bs_m_87fd20(GM_CTX) {
    GM_FN(0x8087FD20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x8087FD30u, 0x8087F770u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_1125A0 (fn_2_1125A0, 200 bytes) */
static void bs_m_87fd50(GM_CTX) {
    GM_FN(0x8087FD50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8087FDF8; }
    R(4) = (0 + 0x807D0000u);
    R(5) = (0 + 96);
    R(4) = (R(4) + 26720);
    R(6) = (0 + 3);
    R(3) = (R(3) + 1284);
    GM_CALLV(0x8087FD90u, 0x802DCA98u, 0);
    { uint32_t a_ = R(29); R(31) = a_ + 0x3B4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_8087FDD0; }
    R(4) = (0 + 0x80160000u);
    R(3) = (R(31) + 204);
    R(4) = (R(4) + 27248);
    R(5) = (0 + 44);
    R(6) = (0 + 3);
    GM_CALLV(0x8087FDB0u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8087FDD0; }
    R(4) = (0 + 0x80170000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -25312);
    R(5) = (0 + 64);
    R(6) = (0 + 3);
    GM_CALLV(0x8087FDD0u, 0x802DCA98u, 0);
L_8087FDD0:;
    R(3) = (R(29) + 916);
    R(4) = (0 + -1);
    GM_CALLV(0x8087FDDCu, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8087FDE8u, 0x800642B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8087FDF8; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x8087FDF8u, 0x80162920u, 0);
L_8087FDF8:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_112750 (fn_2_112750, 12 bytes) */
static void bs_m_87ff00(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_112760 (fn_2_112760, 12 bytes) */
static void bs_m_87ff10(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_112770 (fn_2_112770, 12 bytes) */
static void bs_m_87ff20(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_112780 (fn_2_112780, 12 bytes) */
static void bs_m_87ff30(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_113C30 (fn_2_113C30, 924 bytes) */
static void bs_m_8813e0(GM_CTX) {
    GM_FN(0x808813E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 192);
    R(29) = (0 + 0x80970000u);
    R(7) = (0 + 0x80370000u);
    R(29) = (R(29) + 17152);
    R(28) = (0 + 0x809A0000u);
    R(6) = (R(7) + 32200);
    R(11) = ld32(base, (R(29) + 928));
    R(5) = (R(29) + 928);
    R(3) = (R(29) + 952);
    R(28) = (R(28) + -10264);
    { uint32_t ea_ = (R(7) + 32200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(29) + 940);
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(12) = (R(28) + 0);
    { uint32_t ea_ = (R(6) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = (R(29) + 1072);
    { uint32_t ea_ = (R(6) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(8) = ld32(base, (R(29) + 940));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 952));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(12) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(12) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 116), R(11));
    st32(base, (f + 120), R(10));
    st32(base, (f + 124), R(9));
    st32(base, (f + 128), R(8));
    st32(base, (f + 132), R(7));
    st32(base, (f + 136), R(6));
    st32(base, (f + 140), R(5));
    st32(base, (f + 144), R(4));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80881484u, 0x8087FF00u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(28) + 28);
    GM_CALLV(0x80881494u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 28);
    R(25) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(30) = (0 + 0x80970000u);
    R(11) = ld32(base, (f + 148));
    R(30) = (R(30) + 18336);
    R(10) = ld32(base, (f + 128));
    R(31) = (0 + 0x80880000u);
    R(9) = ld32(base, (f + 132));
    R(4) = (R(31) + 6112);
    R(8) = ld32(base, (f + 136));
    R(5) = (R(28) + 16);
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 28), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80881500u, 0x8076D820u, 0);
    R(5) = (R(29) + 964);
    R(4) = (R(29) + 976);
    R(3) = (R(29) + 988);
    R(11) = ld32(base, (R(29) + 964));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1100);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 976));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 988));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 80), R(11));
    st32(base, (f + 84), R(10));
    st32(base, (f + 88), R(9));
    st32(base, (f + 92), R(8));
    st32(base, (f + 96), R(7));
    st32(base, (f + 100), R(6));
    st32(base, (f + 104), R(5));
    st32(base, (f + 108), R(4));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8088155Cu, 0x8087FF10u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 92);
    GM_CALLV(0x8088156Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 92);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 6112);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 80);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 92), R(30));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x808815CCu, 0x8076D820u, 0);
    R(5) = (R(29) + 1000);
    R(4) = (R(29) + 1012);
    R(3) = (R(29) + 1024);
    R(11) = ld32(base, (R(29) + 1000));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1128);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1012));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1024));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 44), R(11));
    st32(base, (f + 48), R(10));
    st32(base, (f + 52), R(9));
    st32(base, (f + 56), R(8));
    st32(base, (f + 60), R(7));
    st32(base, (f + 64), R(6));
    st32(base, (f + 68), R(5));
    st32(base, (f + 72), R(4));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80881628u, 0x8087FF20u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 156);
    GM_CALLV(0x80881638u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 156);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 6112);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 144);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 156), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80881698u, 0x8076D820u, 0);
    R(5) = (R(29) + 1036);
    R(4) = (R(29) + 1048);
    R(3) = (R(29) + 1060);
    R(11) = ld32(base, (R(29) + 1036));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1156);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1048));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1060));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 8), R(11));
    st32(base, (f + 12), R(10));
    st32(base, (f + 16), R(9));
    st32(base, (f + 20), R(8));
    st32(base, (f + 24), R(7));
    st32(base, (f + 28), R(6));
    st32(base, (f + 32), R(5));
    st32(base, (f + 36), R(4));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808816F4u, 0x8087FF30u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 220);
    GM_CALLV(0x80881704u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 220);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 6112);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 208);
    R(10) = ld32(base, (f + 20));
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 220), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80881764u, 0x8076D820u, 0);
    R(11) = (f + 192);
    R(0) = lr;
}

/* fn_2_115230 (fn_2_115230, 824 bytes) */
static void bs_m_8829e0(GM_CTX) {
    GM_FN(0x808829E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 18440);
    R(3) = (R(29) + 804);
    R(27) = ld32(base, (R(29) + 804));
    R(6) = (R(29) + 816);
    R(5) = (R(29) + 828);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -9992);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 948);
    R(10) = ld32(base, (R(29) + 816));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 828));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80882A64u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 140));
    R(30) = (R(30) + 19516);
    R(12) = ld32(base, (f + 144));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(31) + 11552);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80882ACCu, 0x8076D820u, 0);
    R(3) = (R(29) + 840);
    R(6) = (R(29) + 852);
    R(5) = (R(29) + 864);
    R(27) = ld32(base, (R(29) + 840));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 976);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 852));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 864));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80882B2Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 11552);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80882B88u, 0x8076D820u, 0);
    R(3) = (R(29) + 876);
    R(6) = (R(29) + 888);
    R(5) = (R(29) + 900);
    R(27) = ld32(base, (R(29) + 876));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1012);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 888));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 900));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80882BE8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 11552);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80882C44u, 0x8076D820u, 0);
    R(3) = (R(29) + 912);
    R(6) = (R(29) + 924);
    R(5) = (R(29) + 936);
    R(27) = ld32(base, (R(29) + 912));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1044);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 924));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 936));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80882CA4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 11552);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 192);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80882D00u, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_116B70 (fn_2_116B70, 3268 bytes) */
static void bs_m_884320(GM_CTX) {
    GM_FN(0x80884320); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 656);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 19568);
    R(3) = (R(29) + 752);
    R(27) = ld32(base, (R(29) + 752));
    R(6) = (R(29) + 764);
    R(5) = (R(29) + 776);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -9736);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1364);
    R(10) = ld32(base, (R(29) + 764));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 776));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 584), R(27));
    st32(base, (f + 588), R(12));
    st32(base, (f + 592), R(11));
    st32(base, (f + 596), R(10));
    st32(base, (f + 600), R(9));
    st32(base, (f + 604), R(8));
    st32(base, (f + 608), R(7));
    st32(base, (f + 612), R(6));
    st32(base, (f + 616), R(0));
    GM_CALLV(0x808843A4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 608));
    R(30) = (R(30) + 21516);
    R(12) = ld32(base, (f + 612));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 616));
    R(4) = (R(31) + 20464);
    R(10) = ld32(base, (f + 596));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 600));
    R(8) = ld32(base, (f + 604));
    R(7) = ld32(base, (f + 584));
    R(6) = ld32(base, (f + 588));
    R(0) = ld32(base, (f + 592));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088440Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 788);
    R(6) = (R(29) + 800);
    R(5) = (R(29) + 812);
    R(27) = ld32(base, (R(29) + 788));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1392);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 800));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 812));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 548), R(27));
    st32(base, (f + 552), R(12));
    st32(base, (f + 556), R(11));
    st32(base, (f + 560), R(10));
    st32(base, (f + 564), R(9));
    st32(base, (f + 568), R(8));
    st32(base, (f + 572), R(7));
    st32(base, (f + 576), R(6));
    st32(base, (f + 580), R(0));
    GM_CALLV(0x8088446Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 572));
    R(12) = ld32(base, (f + 576));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 580));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 560));
    R(9) = ld32(base, (f + 564));
    R(8) = ld32(base, (f + 568));
    R(7) = ld32(base, (f + 548));
    R(6) = ld32(base, (f + 552));
    R(0) = ld32(base, (f + 556));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808844C8u, 0x8076D820u, 0);
    R(3) = (R(29) + 824);
    R(6) = (R(29) + 836);
    R(5) = (R(29) + 848);
    R(27) = ld32(base, (R(29) + 824));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1424);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 836));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 848));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 512), R(27));
    st32(base, (f + 516), R(12));
    st32(base, (f + 520), R(11));
    st32(base, (f + 524), R(10));
    st32(base, (f + 528), R(9));
    st32(base, (f + 532), R(8));
    st32(base, (f + 536), R(7));
    st32(base, (f + 540), R(6));
    st32(base, (f + 544), R(0));
    GM_CALLV(0x80884528u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 536));
    R(12) = ld32(base, (f + 540));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 544));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 524));
    R(9) = ld32(base, (f + 528));
    R(8) = ld32(base, (f + 532));
    R(7) = ld32(base, (f + 512));
    R(6) = ld32(base, (f + 516));
    R(0) = ld32(base, (f + 520));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884584u, 0x8076D820u, 0);
    R(3) = (R(29) + 860);
    R(6) = (R(29) + 872);
    R(5) = (R(29) + 884);
    R(27) = ld32(base, (R(29) + 860));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1456);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 872));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 884));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 476), R(27));
    st32(base, (f + 480), R(12));
    st32(base, (f + 484), R(11));
    st32(base, (f + 488), R(10));
    st32(base, (f + 492), R(9));
    st32(base, (f + 496), R(8));
    st32(base, (f + 500), R(7));
    st32(base, (f + 504), R(6));
    st32(base, (f + 508), R(0));
    GM_CALLV(0x808845E4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 500));
    R(12) = ld32(base, (f + 504));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 508));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 488));
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884640u, 0x8076D820u, 0);
    R(3) = (R(29) + 896);
    R(6) = (R(29) + 908);
    R(5) = (R(29) + 920);
    R(27) = ld32(base, (R(29) + 896));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1488);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 908));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 920));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 440), R(27));
    st32(base, (f + 444), R(12));
    st32(base, (f + 448), R(11));
    st32(base, (f + 452), R(10));
    st32(base, (f + 456), R(9));
    st32(base, (f + 460), R(8));
    st32(base, (f + 464), R(7));
    st32(base, (f + 468), R(6));
    st32(base, (f + 472), R(0));
    GM_CALLV(0x808846A0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
    st32(base, (R(28) + 272), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808846FCu, 0x8076D820u, 0);
    R(3) = (R(29) + 932);
    R(6) = (R(29) + 944);
    R(5) = (R(29) + 956);
    R(27) = ld32(base, (R(29) + 932));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1520);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 944));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 956));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 404), R(27));
    st32(base, (f + 408), R(12));
    st32(base, (f + 412), R(11));
    st32(base, (f + 416), R(10));
    st32(base, (f + 420), R(9));
    st32(base, (f + 424), R(8));
    st32(base, (f + 428), R(7));
    st32(base, (f + 432), R(6));
    st32(base, (f + 436), R(0));
    GM_CALLV(0x8088475Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(27) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
    st32(base, (R(28) + 336), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808847B8u, 0x8076D820u, 0);
    R(3) = (R(29) + 968);
    R(6) = (R(29) + 980);
    R(5) = (R(29) + 992);
    R(27) = ld32(base, (R(29) + 968));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1556);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 980));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 992));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 368), R(27));
    st32(base, (f + 372), R(12));
    st32(base, (f + 376), R(11));
    st32(base, (f + 380), R(10));
    st32(base, (f + 384), R(9));
    st32(base, (f + 388), R(8));
    st32(base, (f + 392), R(7));
    st32(base, (f + 396), R(6));
    st32(base, (f + 400), R(0));
    GM_CALLV(0x80884818u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(27) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 380));
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(28) + 400), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884874u, 0x8076D820u, 0);
    R(3) = (R(29) + 1004);
    R(6) = (R(29) + 1016);
    R(5) = (R(29) + 1028);
    R(27) = ld32(base, (R(29) + 1004));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1596);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 464);
    R(10) = ld32(base, (R(29) + 1016));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1028));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(27));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x808848D4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 464);
    R(27) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(28) + 448);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(28) + 464), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884930u, 0x8076D820u, 0);
    R(3) = (R(29) + 1040);
    R(6) = (R(29) + 1052);
    R(5) = (R(29) + 1064);
    R(27) = ld32(base, (R(29) + 1040));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1632);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 528);
    R(10) = ld32(base, (R(29) + 1052));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1064));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(27));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x80884990u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 528);
    R(27) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(28) + 512);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 528), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808849ECu, 0x8076D820u, 0);
    R(3) = (R(29) + 1076);
    R(6) = (R(29) + 1088);
    R(5) = (R(29) + 1100);
    R(27) = ld32(base, (R(29) + 1076));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1672);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 592);
    R(10) = ld32(base, (R(29) + 1088));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1100));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(27));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x80884A4Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 592);
    R(27) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 576);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 592), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884AA8u, 0x8076D820u, 0);
    R(3) = (R(29) + 1112);
    R(6) = (R(29) + 1124);
    R(5) = (R(29) + 1136);
    R(27) = ld32(base, (R(29) + 1112));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1712);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 656);
    R(10) = ld32(base, (R(29) + 1124));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1136));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x80884B08u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 656);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 640);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 656), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884B64u, 0x8076D820u, 0);
    R(3) = (R(29) + 1148);
    R(6) = (R(29) + 1160);
    R(5) = (R(29) + 1172);
    R(27) = ld32(base, (R(29) + 1148));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1752);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 720);
    R(10) = ld32(base, (R(29) + 1160));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1172));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x80884BC4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 720);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 704);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 720), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884C20u, 0x8076D820u, 0);
    R(3) = (R(29) + 1184);
    R(6) = (R(29) + 1196);
    R(5) = (R(29) + 1208);
    R(27) = ld32(base, (R(29) + 1184));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1784);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 784);
    R(10) = ld32(base, (R(29) + 1196));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1208));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80884C80u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 784);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 768);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 784), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884CDCu, 0x8076D820u, 0);
    R(3) = (R(29) + 1220);
    R(6) = (R(29) + 1232);
    R(5) = (R(29) + 1244);
    R(27) = ld32(base, (R(29) + 1220));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1816);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 848);
    R(10) = ld32(base, (R(29) + 1232));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1244));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80884D3Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 848);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 832);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 848), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884D98u, 0x8076D820u, 0);
    R(3) = (R(29) + 1256);
    R(6) = (R(29) + 1268);
    R(5) = (R(29) + 1280);
    R(27) = ld32(base, (R(29) + 1256));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1848);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 912);
    R(10) = ld32(base, (R(29) + 1268));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1280));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80884DF8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 912);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 896);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 912), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884E54u, 0x8076D820u, 0);
    R(3) = (R(29) + 1292);
    R(6) = (R(29) + 1304);
    R(5) = (R(29) + 1316);
    R(27) = ld32(base, (R(29) + 1292));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1880);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 976);
    R(10) = ld32(base, (R(29) + 1304));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1316));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80884EB4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 976);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 20464);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 960);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 976), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884F10u, 0x8076D820u, 0);
    R(3) = (R(29) + 1328);
    R(6) = (R(29) + 1340);
    R(5) = (R(29) + 1352);
    R(27) = ld32(base, (R(29) + 1328));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1916);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 1040);
    R(10) = ld32(base, (R(29) + 1340));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1352));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80884F70u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1040);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 20464);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 1024);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 1040), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80884FCCu, 0x8076D820u, 0);
    R(11) = (f + 656);
    R(0) = lr;
}

/* fn_2_119780 (fn_2_119780, 728 bytes) */
static void bs_m_886f30(GM_CTX) {
    GM_FN(0x80886F30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 160);
    R(29) = (0 + 0x80970000u);
    R(4) = (0 + 0x80370000u);
    R(29) = (R(29) + 23000);
    R(28) = (0 + 0x809A0000u);
    R(3) = (R(4) + 32200);
    { uint32_t ea_ = (R(4) + 32200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(28) = (R(28) + -8648);
    R(7) = (R(29) + 1072);
    R(6) = (R(29) + 1084);
    R(5) = (R(29) + 1096);
    R(27) = ld32(base, (R(29) + 1072));
    R(30) = (R(28) + 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (R(29) + 1180);
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(28) + 24);
    R(12) = ld32(base, (R(7) + 4));
    R(11) = ld32(base, (R(7) + 8));
    R(10) = ld32(base, (R(29) + 1084));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1096));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 92), R(27));
    st32(base, (f + 96), R(12));
    st32(base, (f + 100), R(11));
    st32(base, (f + 104), R(10));
    st32(base, (f + 108), R(9));
    st32(base, (f + 112), R(8));
    st32(base, (f + 116), R(7));
    st32(base, (f + 120), R(6));
    st32(base, (f + 124), R(0));
    GM_CALLV(0x80886FD8u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 24);
    R(27) = ld32(base, (f + 116));
    R(30) = (R(30) + 24264);
    R(12) = ld32(base, (f + 120));
    R(31) = (0 + 0x80880000u);
    R(11) = ld32(base, (f + 124));
    R(4) = (R(31) + 29200);
    R(10) = ld32(base, (f + 104));
    R(5) = (R(28) + 12);
    R(9) = ld32(base, (f + 108));
    R(8) = ld32(base, (f + 112));
    R(7) = ld32(base, (f + 92));
    R(6) = ld32(base, (f + 96));
    R(0) = ld32(base, (f + 100));
    st32(base, (R(28) + 24), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80887040u, 0x8076D820u, 0);
    R(3) = (R(29) + 1108);
    R(6) = (R(29) + 1120);
    R(5) = (R(29) + 1132);
    R(27) = ld32(base, (R(29) + 1108));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1208);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 88);
    R(10) = ld32(base, (R(29) + 1120));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1132));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 56), R(27));
    st32(base, (f + 60), R(12));
    st32(base, (f + 64), R(11));
    st32(base, (f + 68), R(10));
    st32(base, (f + 72), R(9));
    st32(base, (f + 76), R(8));
    st32(base, (f + 80), R(7));
    st32(base, (f + 84), R(6));
    st32(base, (f + 88), R(0));
    GM_CALLV(0x808870A0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 88);
    R(27) = ld32(base, (f + 80));
    R(12) = ld32(base, (f + 84));
    R(4) = (R(31) + 29200);
    R(11) = ld32(base, (f + 88));
    R(5) = (R(28) + 72);
    R(10) = ld32(base, (f + 68));
    R(9) = ld32(base, (f + 72));
    R(8) = ld32(base, (f + 76));
    R(7) = ld32(base, (f + 56));
    R(6) = ld32(base, (f + 60));
    R(0) = ld32(base, (f + 64));
    st32(base, (R(28) + 88), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808870FCu, 0x8076D820u, 0);
    R(3) = (R(29) + 1144);
    R(6) = (R(29) + 1156);
    R(5) = (R(29) + 1168);
    R(27) = ld32(base, (R(29) + 1144));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1236);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 152);
    R(10) = ld32(base, (R(29) + 1156));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1168));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 20), R(27));
    st32(base, (f + 24), R(12));
    st32(base, (f + 28), R(11));
    st32(base, (f + 32), R(10));
    st32(base, (f + 36), R(9));
    st32(base, (f + 40), R(8));
    st32(base, (f + 44), R(7));
    st32(base, (f + 48), R(6));
    st32(base, (f + 52), R(0));
    GM_CALLV(0x8088715Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 152);
    R(27) = ld32(base, (f + 44));
    R(12) = ld32(base, (f + 48));
    R(4) = (R(31) + 29200);
    R(11) = ld32(base, (f + 52));
    R(5) = (R(28) + 136);
    R(10) = ld32(base, (f + 32));
    R(9) = ld32(base, (f + 36));
    R(8) = ld32(base, (f + 40));
    R(7) = ld32(base, (f + 20));
    R(6) = ld32(base, (f + 24));
    R(0) = ld32(base, (f + 28));
    st32(base, (R(28) + 152), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808871B8u, 0x8076D820u, 0);
    R(0) = ld8(base, (R(28) + 200));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808871F0; }
    R(3) = (0 + 0x80940000u);
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(3) + -23388); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 140);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 72); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 76); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 80); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(28) + 200), R(0));
L_808871F0:;
    R(11) = (f + 160);
    R(0) = lr;
}

/* fn_2_119BE0 (fn_2_119BE0, 132 bytes) */
static void bs_m_887390(GM_CTX) {
    GM_FN(0x80887390); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1480);
    GM_CALLV(0x808873ACu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808873F8; }
    GM_CALLV(0x808873BCu, 0x80094E80u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + 24384);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x808873D0u, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1344), R(0));
    R(3) = (R(31) + 1348);
    GM_CALLV(0x808873E0u, 0x80169CD0u, 0);
    R(30) = (R(31) + 1412);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808873ECu, 0x80168D10u, 0);
    R(3) = (0 + 0x80950000u);
    R(3) = (R(3) + 5416);
    st32(base, (R(30) + 0), R(3));
L_808873F8:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_119C70 (fn_2_119C70, 436 bytes) */
static void bs_m_887420(GM_CTX) {
    GM_FN(0x80887420); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 24320);
    R(29) = (0 + 0x80940000u);
    R(29) = (R(29) + -23352);
    R(28) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    st32(base, (R(3) + 1468), R(0));
    R(3) = (R(3) + 1316);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x80887478u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 12);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 40);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80887490u, 0x800DF180u, 0);
    st32(base, (R(28) + 1344), R(3));
    R(3) = (R(28) + 1344);
    R(4) = (R(31) + 40);
    GM_CALLV(0x808874A0u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(28) + 1348);
    R(4) = (f + 16);
    R(5) = (R(28) + 1316);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x808874C4u, 0x80169D90u, 0);
    R(3) = (R(28) + 1348);
    GM_CALLV(0x808874CCu, 0x80064BF0u, 0);
    R(3) = (R(28) + 1344);
    R(4) = (R(31) + 56);
    GM_CALLV(0x808874D8u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(28) + 1412);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(28) + 1316);
    R(7) = (0 + 0);
    GM_CALLV(0x808874FCu, 0x801650D0u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(28) + 1412);
    R(4) = (R(28) + 1348);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    GM_CALLV(0x80887514u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(29) + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(28) + 1348);
    R(4) = (R(28) + 1412);
    GM_CALLV(0x80887524u, 0x80169F80u, 0);
    { uint32_t ea_ = (R(28) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 1452); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 172); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 176); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8088754Cu, 0x802DCC4Cu, 0);
    { uint32_t ea_ = (R(28) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80430000u);
    R(0) = (0 + 0x43300000u);
    R(4) = ld32(base, (R(4) + -24064));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    st32(base, (f + 32), R(0));
    { uint32_t ea_ = (R(29) + 56); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 24); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 28));
    R(4) = R(0) + R(4);
    R(0) = divwu(R(4), R(3));
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (R(28) + 1412);
    R(0) = R(4) - R(0);
    st32(base, (f + 36), R(0));
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    GM_CALLV(0x80887594u, 0x80168FE0u, 0);
    R(3) = (R(28) + 1316);
    GM_CALLV(0x8088759Cu, 0x800690E0u, 0);
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 32));
    ctx->ctr = R(12);
    GM_CALLV(0x808875B0u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_119E30 (fn_2_119E30, 204 bytes) */
static void bs_m_8875e0(GM_CTX) {
    GM_FN(0x808875E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 1468));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80887624; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80887630; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80887640; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80887650; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_80887660; }
    goto L_80887670;
L_80887624:;
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -23352); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80887678;
L_80887630:;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -23352);
    { uint32_t ea_ = (R(4) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80887678;
L_80887640:;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -23352);
    { uint32_t ea_ = (R(4) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80887678;
L_80887650:;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -23352);
    { uint32_t ea_ = (R(4) + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80887678;
L_80887660:;
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -23352);
    { uint32_t ea_ = (R(4) + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80887678;
L_80887670:;
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -23312); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_80887678:;
    R(3) = (R(3) + 1412);
    GM_CALLV(0x80887680u, 0x801680E0u, 0);
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80887694u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_119F00 (fn_2_119F00, 436 bytes) */
static void bs_m_8876b0(GM_CTX) {
    GM_FN(0x808876B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 20);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -23352);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 20), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 22), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 28);
    st16(base, (f + 24), R(0));
    GM_CALLV(0x80887710u, 0x80064AF0u, 0);
    R(0) = ld8(base, (R(30) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80887728; }
    { uint32_t ea_ = (R(31) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    goto L_80887730;
L_80887728:;
    { uint32_t ea_ = (R(31) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
L_80887730:;
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 124);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80887744u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(30) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80887758u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(30) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x8088776Cu, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(30) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80887780u, 0x8016EEF0u, 0);
    R(0) = ld32(base, (R(30) + 1468));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808877B0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_808877BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808877C8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_808877D4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_808877E0; }
    goto L_808877EC;
L_808877B0:;
    R(3) = (R(31) + 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808877F0;
L_808877BC:;
    R(3) = (R(31) + 0);
    { uint32_t ea_ = (R(3) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808877F0;
L_808877C8:;
    R(3) = (R(31) + 0);
    { uint32_t ea_ = (R(3) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808877F0;
L_808877D4:;
    R(3) = (R(31) + 0);
    { uint32_t ea_ = (R(3) + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808877F0;
L_808877E0:;
    R(3) = (R(31) + 0);
    { uint32_t ea_ = (R(3) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808877F0;
L_808877EC:;
    { uint32_t ea_ = (R(31) + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_808877F0:;
    ctx->f[2].u = ctx->f[1].u;
    R(3) = (f + 40);
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80887800u, 0x801C0C60u, 0);
    R(3) = (R(30) + 124);
    R(4) = (f + 40);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80887810u, 0x801C0540u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (R(30) + 124);
    GM_CALLV(0x8088781Cu, 0x8016A170u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (R(30) + 220);
    GM_CALLV(0x80887828u, 0x8016A150u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (0 + 0);
    GM_CALLV(0x80887834u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(30) + 1348));
    R(3) = (R(30) + 1348);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80887848u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11A0C0 (fn_2_11A0C0, 80 bytes) */
static void bs_m_887870(GM_CTX) {
    GM_FN(0x80887870); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80887888u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 1336));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808878A8; }
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808878A8u, ctx->ctr, 0);
L_808878A8:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11A110 (fn_2_11A110, 132 bytes) */
static void bs_m_8878c0(GM_CTX) {
    GM_FN(0x808878C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80887928; }
    { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808878F4; }
    R(4) = (0 + 0);
    GM_CALLV(0x808878F4u, 0x80168D80u, 0);
L_808878F4:;
    R(3) = (R(30) + 1348);
    R(4) = (0 + -1);
    GM_CALLV(0x80887900u, 0x80169D20u, 0);
    R(3) = (R(30) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x8088790Cu, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80887918u, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80887928; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80887928u, 0x80162920u, 0);
L_80887928:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_11A1A0 (fn_2_11A1A0, 188 bytes) */
static void bs_m_887950(GM_CTX) {
    GM_FN(0x80887950); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 6088);
    GM_CALLV(0x8088796Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808879F0; }
    GM_CALLV(0x8088797Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + 25192);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x80887990u, 0x80069020u, 0);
    R(30) = (R(31) + 1348);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1344), R(0));
    R(3) = R(30) |R(30);
    GM_CALLV(0x808879A4u, 0x8016A010u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (0 + 0x80940000u);
    R(4) = (R(4) + 25832);
    st32(base, (R(30) + 0), R(4));
    { uint32_t ea_ = (R(3) + -23280); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80770000u);
    { uint32_t ea_ = (R(30) + 104); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (0 + 0x80770000u);
    R(6) = (0 + -1);
    R(0) = (0 + 255);
    { uint32_t ea_ = (R(30) + 108); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(30) + 1920);
    R(4) = (R(4) + -2784);
    R(5) = (R(5) + -3184);
    st32(base, (R(30) + 112), R(6));
    R(6) = (0 + 12);
    R(7) = (0 + 200);
    st32(base, (R(30) + 116), R(0));
    GM_CALLV(0x808879F0u, 0x802DC9A0u, 0);
L_808879F0:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_11A2E0 (fn_2_11A2E0, 340 bytes) */
static void bs_m_887a90(GM_CTX) {
    GM_FN(0x80887A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 25048);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 1316);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x80887ACCu, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 12);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 32);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80887AE4u, 0x800DF180u, 0);
    R(0) = ld32(base, (R(30) + 4));
    st32(base, (R(30) + 1344), R(3));
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80887B54; }
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 44);
    GM_CALLV(0x80887B04u, 0x80239F20u, 0);
    st32(base, (f + 20), R(3));
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 60);
    GM_CALLV(0x80887B14u, 0x80239F20u, 0);
    st32(base, (f + 24), R(3));
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 76);
    GM_CALLV(0x80887B24u, 0x80239F20u, 0);
    st32(base, (f + 28), R(3));
    R(3) = (R(30) + 1348);
    R(4) = (f + 28);
    R(5) = (f + 24);
    R(6) = (f + 20);
    R(9) = (R(30) + 1316);
    R(7) = (0 + -1);
    R(8) = (0 + 133);
    GM_CALLV(0x80887B48u, 0x80007BC0u, 0);
    R(0) = (0 + 1);
    st8(base, (R(30) + 6070), R(0));
    goto L_80887BAC;
L_80887B54:;
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 92);
    GM_CALLV(0x80887B60u, 0x80239F20u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 108);
    GM_CALLV(0x80887B70u, 0x80239F20u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (R(30) + 1344);
    R(4) = (R(31) + 124);
    GM_CALLV(0x80887B80u, 0x80239F20u, 0);
    st32(base, (f + 16), R(3));
    R(3) = (R(30) + 1348);
    R(4) = (f + 16);
    R(5) = (f + 12);
    R(6) = (f + 8);
    R(9) = (R(30) + 1316);
    R(7) = (0 + -1);
    R(8) = (0 + 133);
    GM_CALLV(0x80887BA4u, 0x80007BC0u, 0);
    R(0) = (0 + 0);
    st8(base, (R(30) + 6070), R(0));
L_80887BAC:;
    R(3) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -23256); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(30) + 1316);
    { uint32_t ea_ = (R(30) + 6080); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 6084), R(0));
    GM_CALLV(0x80887BC8u, 0x800690E0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11A440 (fn_2_11A440, 2044 bytes) */
static void bs_m_887bf0(GM_CTX) {
    GM_FN(0x80887BF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(0) = ld32(base, (R(3) + 4));
    R(4) = (0 + 0x80430000u);
    R(31) = (0 + 0x80940000u);
    R(25) = ld32(base, (R(4) + -25088));
    R(0) = R(0) & 0xFFu;
    R(23) = R(3) |R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(31) = (R(31) + -23280);
    if ((!CR_BIT(ctx, 2))) { goto L_80887FCC; }
    { uint32_t ea_ = (R(31) + 24); ctx->f[21].d = ctx->ps1[21] = ldfs(base, ea_); }
    R(3) = (0 + 121);
    R(4) = (0 + 0);
    GM_CALLV(0x80887CB8u, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80887CC4; }
    { uint32_t ea_ = (R(3) + 916); ctx->f[21].d = ctx->ps1[21] = ldfs(base, ea_); }
L_80887CC4:;
    { uint32_t ea_ = (R(31) + 48); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(22) = R(23) |R(23);
    { uint32_t ea_ = (R(31) + 32); ctx->f[23].d = ctx->ps1[23] = ldfs(base, ea_); }
    R(27) = R(23) |R(23);
    { uint32_t ea_ = (R(31) + 36); ctx->f[24].d = ctx->ps1[24] = ldfs(base, ea_); }
    R(28) = R(23) |R(23);
    { uint32_t ea_ = (R(31) + 40); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(29) = (R(23) + 3268);
    { uint32_t ea_ = (R(31) + 44); ctx->f[22].d = ctx->ps1[22] = ldfs(base, ea_); }
    R(24) = (f + 10);
    { uint32_t ea_ = (R(31) + 52); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    R(30) = (0 + 0);
    { uint32_t ea_ = (R(31) + 56); ctx->f[28].d = ctx->ps1[28] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 60); ctx->f[27].d = ctx->ps1[27] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 64); ctx->f[26].d = ctx->ps1[26] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 68); ctx->f[25].d = ctx->ps1[25] = ldfs(base, ea_); }
L_80887D04:;
    { uint32_t ea_ = (R(31) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80887D0Cu, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d + ctx->f[1].d);
    R(26) = R(23) + R(30);
    R(0) = ld8(base, (R(26) + 1468));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[24].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80887D34; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80887D9C; }
    goto L_80887F1C;
L_80887D34:;
    { uint32_t ea_ = (R(22) + 1668); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[20].d = ctx->ps1[20] = frsp(ctx->f[30].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(22) + 2468); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[20].d); }
    { uint32_t ea_ = (R(25) + 68); ctx->f[19].d = ctx->ps1[19] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 60); ctx->f[18].d = ctx->ps1[18] = ldfs(base, ea_); }
    GM_CALLV(0x80887D54u, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[19].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 64); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[19].d = ctx->ps1[19] = frsp(ctx->f[18].d - ctx->f[0].d);
    GM_CALLV(0x80887D6Cu, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[17].d * ctx->f[1].d);
    R(3) = (0 + 0x10000u);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[16].d + ctx->f[0].d);
    { uint32_t ea_ = (R(27) + 3268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(27) + 3272); stfs(base, ea_, ctx->f[19].d); }
    { uint32_t ea_ = (R(27) + 3276); stfs(base, ea_, ctx->f[20].d); }
    R(4) = ld8(base, (R(26) + 1468));
    R(0) = (R(4) + 1);
    st8(base, (R(26) + 1468), R(0));
    GM_CALLV(0x80887D94u, 0x800B2EE0u, 0);
    st16(base, (R(28) + 5668), R(3));
    goto L_80887F1C;
L_80887D9C:;
    R(26) = (int16_t)ld16(base, (R(28) + 5668));
    st16(base, (f + 10), R(26));
    { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[29].d * ctx->f[0].d);
    GM_CALLV(0x80887DB0u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(22) + 2468); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[31].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[28].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 72); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 76));
    R(0) = R(26) + R(0);
    st16(base, (R(28) + 5668), R(0));
    { uint32_t ea_ = (R(22) + 1668); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(22) + 2468); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[21].d * ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[7].d);
    { uint32_t ea_ = (R(29) + 4); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[27].d * ctx->f[6].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 56); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[26].d * ctx->f[6].d);
    { uint32_t ea_ = (R(29) + 0); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[9].d + ctx->f[5].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[7].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[8].d - ctx->f[22].d);
    ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[9].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[9].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80887E3C; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[25].d * ctx->f[22].d);
    { uint32_t ea_ = (R(25) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_80887E60;
L_80887E3C:;
    { uint32_t ea_ = (R(25) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[8].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[22].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80887E60; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[25].d * ctx->f[22].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_80887E60:;
    { uint32_t ea_ = (R(25) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[22].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80887EBC; }
    { uint32_t ea_ = (R(25) + 64); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80887E8Cu, 0x800B2F10u, 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[16].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[25].d * ctx->f[22].d);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[17].d - ctx->f[22].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[22].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    goto L_80887F04;
L_80887EBC:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[22].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80887F04; }
    { uint32_t ea_ = (R(25) + 64); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80887ED8u, 0x800B2F10u, 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[16].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[25].d * ctx->f[22].d);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[17].d - ctx->f[22].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[22].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_80887F04:;
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 3268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 3272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 3276); stfs(base, ea_, ctx->f[0].d); }
L_80887F1C:;
    R(30) = (R(30) + 1);
    R(27) = (R(27) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 200);
    R(28) = (R(28) + 2);
    R(29) = (R(29) + 12);
    R(22) = (R(22) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80887D04; }
    ctx->f[0].u = ctx->f[21].u & ~0x8000000000000000ull;
    R(6) = (0 + 255);
    R(4) = (0 + 0x43300000u);
    R(5) = (0 + 30);
    R(3) = (0 + 220);
    R(0) = (0 + 120);
    ctx->f[0].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    st32(base, (f + 76), R(5));
    { uint32_t ea_ = (R(31) + 104); ctx->f[2].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[0].d);
    st32(base, (f + 72), R(4));
    { uint32_t ea_ = (f + 72); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[1].d);
    st32(base, (f + 92), R(6));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[2].d);
    st32(base, (f + 88), R(4));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[4].d);
    { uint32_t ea_ = (f + 88); ctx->f[0].u = ld64(base, ea_); }
    st8(base, (R(23) + 1461), R(3));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    st8(base, (R(23) + 1462), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    st8(base, (R(23) + 1460), R(6));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    st8(base, (R(23) + 1464), R(6));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 80); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 96); st64(base, ea_, ctx->f[0].u); }
    R(3) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 100));
    st8(base, (R(23) + 1463), R(3));
    st8(base, (R(23) + 1465), R(6));
    st8(base, (R(23) + 1466), R(6));
    st8(base, (R(23) + 1467), R(0));
    goto L_808882F4;
L_80887FCC:;
    R(3) = (0 + 1);
    GM_CALLV(0x80887FD4u, 0x8006A200u, 0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80887FE4; }
    { uint32_t ea_ = (R(31) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(23) + 6080); stfs(base, ea_, ctx->f[0].d); }
L_80887FE4:;
    { uint32_t ea_ = (R(31) + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(23) + 6080);
    { uint32_t ea_ = (R(31) + 72); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80887FF4u, 0x8015F470u, 0);
    { uint32_t ea_ = (R(31) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(29) = R(23) |R(23);
    { uint32_t ea_ = (R(23) + 6080); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(28) = R(23) |R(23);
    R(4) = (int16_t)ld16(base, (R(23) + 6084));
    R(27) = R(23) |R(23);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    st16(base, (R(23) + 6068), R(4));
    { uint32_t ea_ = (R(31) + 40); ctx->f[25].d = ctx->ps1[25] = ldfs(base, ea_); }
    R(26) = (R(23) + 3268);
    { uint32_t ea_ = (R(31) + 84); ctx->f[26].d = ctx->ps1[26] = ldfs(base, ea_); }
    R(30) = (f + 8);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (R(31) + 32); ctx->f[27].d = ctx->ps1[27] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[28].d = ctx->ps1[28] = ldfs(base, ea_); }
    R(24) = (0 + 0);
    { uint32_t ea_ = (f + 96); st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = (R(31) + 96); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(3) = ld32(base, (f + 100));
    { uint32_t ea_ = (R(31) + 92); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    R(0) = (R(3) + 100);
    { uint32_t ea_ = (R(31) + 68); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(0) = (int16_t)R(0);
    R(0) = R(4) + R(0);
    st16(base, (R(23) + 6084), R(0));
L_80888058:;
    { uint32_t ea_ = (R(31) + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888060u, 0x800B2F10u, 0);
    ctx->f[21].d = ctx->ps1[21] = frsp(ctx->f[25].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8088806Cu, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[16].d = ctx->ps1[16] = frsp(ctx->f[21].d * ctx->f[0].d);
    GM_CALLV(0x8088807Cu, 0x800B2F10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(24), 10);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[27].d + ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80888090; }
    { uint32_t ea_ = (R(31) + 88); ctx->f[23].d = ctx->ps1[23] = ldfs(base, ea_); }
    goto L_80888094;
L_80888090:;
    { uint32_t ea_ = (R(31) + 28); ctx->f[23].d = ctx->ps1[23] = ldfs(base, ea_); }
L_80888094:;
    R(22) = R(23) + R(24);
    R(0) = ld8(base, (R(22) + 1468));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808880B0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80888120; }
    goto L_808882A8;
L_808880B0:;
    { uint32_t ea_ = (R(29) + 1668); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 2468); stfs(base, ea_, ctx->f[16].d); }
    { uint32_t ea_ = (R(25) + 68); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 60); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    GM_CALLV(0x808880C8u, 0x800B2F10u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[16].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 64); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d + ctx->f[17].d);
    { uint32_t ea_ = (R(25) + 56); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[23].d);
    ctx->f[19].d = ctx->ps1[19] = frsp(ctx->f[0].d - ctx->f[2].d);
    GM_CALLV(0x808880E8u, 0x800B2F10u, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[16].d * ctx->f[1].d);
    R(3) = (0 + 0x10000u);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[17].d - ctx->f[23].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[23].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 3268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 3272); stfs(base, ea_, ctx->f[19].d); }
    { uint32_t ea_ = (R(28) + 3276); stfs(base, ea_, ctx->f[21].d); }
    R(4) = ld8(base, (R(22) + 1468));
    R(0) = (R(4) + 1);
    st8(base, (R(22) + 1468), R(0));
    GM_CALLV(0x80888118u, 0x800B2EE0u, 0);
    st16(base, (R(27) + 5668), R(3));
    goto L_808882A8;
L_80888120:;
    R(22) = (int16_t)ld16(base, (R(27) + 5668));
    st16(base, (f + 8), R(22));
    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[28].d * ctx->f[0].d);
    GM_CALLV(0x80888134u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(29) + 2468); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(24), 10);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[25].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 96); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 100));
    R(0) = R(22) + R(0);
    st16(base, (R(27) + 5668), R(0));
    { uint32_t ea_ = (R(26) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(26) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(26) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 0))) { goto L_80888184; }
    { uint32_t ea_ = (R(29) + 2468); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_80888184:;
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (R(29) + 2468); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[23].d);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    if ((!CR_BIT(ctx, 0))) { goto L_808881C8; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[23].d);
    { uint32_t ea_ = (R(25) + 64); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_808881EC;
L_808881C8:;
    { uint32_t ea_ = (R(25) + 64); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_808881EC; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[23].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_808881EC:;
    { uint32_t ea_ = (R(25) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[23].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80888248; }
    { uint32_t ea_ = (R(25) + 64); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888218u, 0x800B2F10u, 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[16].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[23].d);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[17].d - ctx->f[23].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[23].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    goto L_80888290;
L_80888248:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80888290; }
    { uint32_t ea_ = (R(25) + 64); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 56); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888264u, 0x800B2F10u, 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[16].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[23].d);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[17].d - ctx->f[23].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[23].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_80888290:;
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 3268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 3272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 3276); stfs(base, ea_, ctx->f[0].d); }
L_808882A8:;
    R(24) = (R(24) + 1);
    R(28) = (R(28) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(24), 200);
    R(27) = (R(27) + 2);
    R(26) = (R(26) + 12);
    R(29) = (R(29) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80888058; }
    R(5) = (0 + 255);
    R(4) = (0 + 100);
    R(3) = (0 + 135);
    R(0) = (0 + 230);
    st8(base, (R(23) + 1460), R(5));
    st8(base, (R(23) + 1461), R(5));
    st8(base, (R(23) + 1462), R(5));
    st8(base, (R(23) + 1463), R(4));
    st8(base, (R(23) + 1464), R(3));
    st8(base, (R(23) + 1465), R(0));
    st8(base, (R(23) + 1466), R(5));
    st8(base, (R(23) + 1467), R(5));
L_808882F4:;
    { uint32_t ea_ = (R(31) + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(23) + 124);
    { uint32_t ea_ = (R(31) + 100); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    { uint32_t ea_ = (R(23) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(23) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(23) + 180); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x80888314u, 0x801C0BD0u, 0);
    { uint32_t ea_ = (R(31) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 24);
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80888328u, 0x801C0C60u, 0);
    R(3) = (R(23) + 124);
    R(4) = (f + 24);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80888338u, 0x801C0540u, 0);
    R(3) = (R(23) + 1348);
    R(4) = (R(23) + 124);
    GM_CALLV(0x80888344u, 0x8016A170u, 0);
    { uint32_t ea_ = (R(31) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(23) + 1452); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(23) + 1456); stfs(base, ea_, ctx->f[0].d); }
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_11AC40 (fn_2_11AC40, 48 bytes) */
static void bs_m_8883f0(GM_CTX) {
    GM_FN(0x808883F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8088840Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_11AC70 (fn_2_11AC70, 80 bytes) */
static void bs_m_888420(GM_CTX) {
    GM_FN(0x80888420); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80888438u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 1336));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80888458; }
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80888458u, ctx->ctr, 0);
L_80888458:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11ACC0 (fn_2_11ACC0, 4 bytes) */
static void bs_m_888470(GM_CTX) {
    GM_TAIL(0x80007DE0u, 0); return;
}

/* fn_2_11ACE0 (fn_2_11ACE0, 168 bytes) */
static void bs_m_888490(GM_CTX) {
    GM_FN(0x80888490); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80888518; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_808884F0; }
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 1920);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 200);
    GM_CALLV(0x808884D8u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808884F0; }
    if ((CR_BIT(ctx, 2))) { goto L_808884F0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808884F0u, 0x8016A030u, 0);
L_808884F0:;
    R(3) = (R(29) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x808884FCu, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80888508u, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80888518; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80888518u, 0x80162920u, 0);
L_80888518:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_11AD90 (fn_2_11AD90, 188 bytes) */
static void bs_m_888540(GM_CTX) {
    GM_FN(0x80888540); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 4880);
    GM_CALLV(0x8088855Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808885E0; }
    GM_CALLV(0x8088856Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + 26000);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x80888580u, 0x80069020u, 0);
    R(30) = (R(31) + 1348);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1344), R(0));
    R(3) = R(30) |R(30);
    GM_CALLV(0x80888594u, 0x8016A010u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (0 + 0x80940000u);
    R(4) = (R(4) + 26640);
    st32(base, (R(30) + 0), R(4));
    { uint32_t ea_ = (R(3) + -23168); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80770000u);
    { uint32_t ea_ = (R(30) + 40); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (0 + 0x80770000u);
    R(6) = (0 + -1);
    R(0) = (0 + 255);
    { uint32_t ea_ = (R(30) + 44); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(30) + 1408);
    R(4) = (R(4) + -2784);
    R(5) = (R(5) + -3184);
    st32(base, (R(30) + 48), R(6));
    R(6) = (0 + 12);
    R(7) = (0 + 150);
    st32(base, (R(30) + 52), R(0));
    GM_CALLV(0x808885E0u, 0x802DC9A0u, 0);
L_808885E0:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_11AED0 (fn_2_11AED0, 308 bytes) */
static void bs_m_888680(GM_CTX) {
    GM_FN(0x80888680); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80970000u);
    R(31) = (R(31) + 25928);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -23168);
    R(29) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    st32(base, (R(3) + 4856), R(0));
    R(3) = (R(3) + 1316);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + 580);
    GM_CALLV(0x808886D4u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 16);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 40);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808886ECu, 0x800DF180u, 0);
    st32(base, (R(29) + 1344), R(3));
    R(3) = (R(29) + 1344);
    R(4) = (R(31) + 56);
    GM_CALLV(0x808886FCu, 0x80239F20u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 1348);
    R(4) = (f + 8);
    R(7) = (R(29) + 1316);
    R(5) = (0 + -1);
    R(6) = (0 + 127);
    GM_CALLV(0x80888718u, 0x80008440u, 0);
    R(3) = (R(29) + 1316);
    GM_CALLV(0x80888720u, 0x800690E0u, 0);
    R(0) = ld32(base, (R(29) + 4856));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_80888750; }
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 2))) { goto L_80888768; }
    { uint32_t ea_ = (R(30) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 150);
    { uint32_t ea_ = (R(30) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st16(base, (R(29) + 4860), R(0));
    { uint32_t ea_ = (R(29) + 4864); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 4868); stfs(base, ea_, ctx->f[0].d); }
    goto L_80888780;
L_80888750:;
    { uint32_t ea_ = (R(30) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 80);
    st16(base, (R(29) + 4860), R(0));
    { uint32_t ea_ = (R(29) + 4864); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 4868); stfs(base, ea_, ctx->f[0].d); }
    goto L_80888780;
L_80888768:;
    { uint32_t ea_ = (R(30) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 20);
    { uint32_t ea_ = (R(30) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st16(base, (R(29) + 4860), R(0));
    { uint32_t ea_ = (R(29) + 4864); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 4868); stfs(base, ea_, ctx->f[0].d); }
L_80888780:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 32));
    ctx->ctr = R(12);
    GM_CALLV(0x80888794u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11B010 (fn_2_11B010, 1488 bytes) */
static void bs_m_8887c0(GM_CTX) {
    GM_FN(0x808887C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(0) = (int16_t)ld16(base, (R(3) + 4860));
    R(28) = (0 + 0x80940000u);
    R(28) = (R(28) + -23168);
    R(5) = (0 + 0x80430000u);
    R(4) = (0 + 0x80430000u);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 150);
    R(20) = ld32(base, (R(5) + -24120));
    R(17) = R(3) |R(3);
    R(19) = ld32(base, (R(4) + -25088));
    R(29) = (0 + 150);
    { uint32_t ea_ = (R(28) + 28); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 0))) { goto L_80888898; }
    R(29) = R(0) |R(0);
L_80888898:;
    { uint32_t ea_ = (R(28) + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(25) = R(17) |R(17);
    { uint32_t ea_ = (f + 96); st64(base, ea_, ctx->f[0].u); }
    R(24) = R(17) |R(17);
    { uint32_t ea_ = (R(28) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(23) = R(17) |R(17);
    { uint32_t ea_ = (R(28) + 36); ctx->f[18].d = ctx->ps1[18] = ldfs(base, ea_); }
    R(22) = (R(3) + 2756);
    { uint32_t ea_ = (R(28) + 44); ctx->f[19].d = ctx->ps1[19] = ldfs(base, ea_); }
    R(27) = (f + 10);
    { uint32_t ea_ = (R(28) + 68); ctx->f[24].d = ctx->ps1[24] = ldfs(base, ea_); }
    R(26) = (f + 8);
    { uint32_t ea_ = (R(28) + 64); ctx->f[25].d = ctx->ps1[25] = ldfs(base, ea_); }
    R(18) = (0 + 0);
    { uint32_t ea_ = (R(28) + 60); ctx->f[22].d = ctx->ps1[22] = ldfs(base, ea_); }
    R(30) = (0 + 0x55550000u);
    { uint32_t ea_ = (R(28) + 56); ctx->f[23].d = ctx->ps1[23] = ldfs(base, ea_); }
    R(31) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(28) + 52); ctx->f[20].d = ctx->ps1[20] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 48); ctx->f[21].d = ctx->ps1[21] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 72); ctx->f[26].d = ctx->ps1[26] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 76); ctx->f[27].d = ctx->ps1[27] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 88); ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 104); st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = (R(28) + 24); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 32); ctx->f[17].d = ctx->ps1[17] = ldfs(base, ea_); }
L_80888900:;
    cr_cmp_s(ctx, 0, (int32_t)R(18), (int32_t)R(29));
    if ((CR_BIT(ctx, 0))) { goto L_80888910; }
    { uint32_t ea_ = (R(25) + 1556); stfs(base, ea_, ctx->f[17].d); }
    goto L_80888C50;
L_80888910:;
    R(21) = R(17) + R(18);
    R(0) = ld8(base, (R(21) + 1404));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8088892C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80888AC8; }
    goto L_80888C50;
L_8088892C:;
    { uint32_t ea_ = (R(28) + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888934u, 0x800B2F10u, 0);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[18].d + ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888940u, 0x800B2F10u, 0);
    ctx->f[14].d = ctx->ps1[14] = frsp(ctx->f[19].d + ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8088894Cu, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(25) + 1556); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[14].d * ctx->f[30].d);
    { uint32_t ea_ = (R(25) + 2156); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(20) + 4620));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80888A60; }
    R(0) = ld8(base, (R(20) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_80888A60; }
    R(0) = ld8(base, (R(20) + 4622));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80888A60; }
    R(0) = (R(30) + 21846);
    R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(18)) >> 32);
    R(0) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(3) + R(0);
    R(0) = ((int32_t)R(0) * 3);
    R(0) = R(18) - R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808889D8; }
    { uint32_t ea_ = (R(19) + 68); ctx->f[14].d = ctx->ps1[14] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(19) + 60); ctx->f[15].d = ctx->ps1[15] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808889A8u, 0x800B2F10u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[14].d * ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[15].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
    ctx->f[14].d = ctx->ps1[14] = frsp(ctx->f[0].d - ctx->f[2].d);
    GM_CALLV(0x808889C0u, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[20].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[21].d + ctx->f[0].d);
    { uint32_t ea_ = (R(24) + 2756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(24) + 2760); stfs(base, ea_, ctx->f[14].d); }
    { uint32_t ea_ = (R(24) + 2764); stfs(base, ea_, ctx->f[30].d); }
    goto L_80888AAC;
L_808889D8:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80888A20; }
    { uint32_t ea_ = (R(19) + 68); ctx->f[14].d = ctx->ps1[14] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(19) + 60); ctx->f[15].d = ctx->ps1[15] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808889F0u, 0x800B2F10u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[14].d * ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[15].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
    ctx->f[14].d = ctx->ps1[14] = frsp(ctx->f[0].d - ctx->f[2].d);
    GM_CALLV(0x80888A08u, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[22].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[23].d + ctx->f[0].d);
    { uint32_t ea_ = (R(24) + 2756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(24) + 2760); stfs(base, ea_, ctx->f[14].d); }
    { uint32_t ea_ = (R(24) + 2764); stfs(base, ea_, ctx->f[30].d); }
    goto L_80888AAC;
L_80888A20:;
    { uint32_t ea_ = (R(19) + 68); ctx->f[14].d = ctx->ps1[14] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(19) + 60); ctx->f[15].d = ctx->ps1[15] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888A30u, 0x800B2F10u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[14].d * ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[15].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
    ctx->f[14].d = ctx->ps1[14] = frsp(ctx->f[0].d - ctx->f[2].d);
    GM_CALLV(0x80888A48u, 0x800B2F10u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[24].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[25].d + ctx->f[0].d);
    { uint32_t ea_ = (R(24) + 2756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(24) + 2760); stfs(base, ea_, ctx->f[14].d); }
    { uint32_t ea_ = (R(24) + 2764); stfs(base, ea_, ctx->f[30].d); }
    goto L_80888AAC;
L_80888A60:;
    { uint32_t ea_ = (R(19) + 68); ctx->f[14].d = ctx->ps1[14] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(19) + 60); ctx->f[16].d = ctx->ps1[16] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80888A70u, 0x800B2F10u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[14].d * ctx->f[1].d);
    { uint32_t ea_ = (R(19) + 64); ctx->f[15].d = ctx->ps1[15] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[16].d);
    { uint32_t ea_ = (R(19) + 56); ctx->f[14].d = ctx->ps1[14] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
    ctx->f[16].d = ctx->ps1[16] = frsp(ctx->f[0].d - ctx->f[2].d);
    GM_CALLV(0x80888A90u, 0x800B2F10u, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[15].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[14].d - ctx->f[31].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(24) + 2756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(24) + 2760); stfs(base, ea_, ctx->f[16].d); }
    { uint32_t ea_ = (R(24) + 2764); stfs(base, ea_, ctx->f[30].d); }
L_80888AAC:;
    R(4) = ld8(base, (R(21) + 1404));
    R(3) = (0 + 0x10000u);
    R(0) = (R(4) + 1);
    st8(base, (R(21) + 1404), R(0));
    GM_CALLV(0x80888AC0u, 0x800B2EE0u, 0);
    st16(base, (R(23) + 4556), R(3));
    goto L_80888C50;
L_80888AC8:;
    R(21) = (int16_t)ld16(base, (R(23) + 4556));
    st16(base, (f + 10), R(21));
    { uint32_t ea_ = (R(27) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[26].d * ctx->f[0].d);
    GM_CALLV(0x80888ADCu, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(25) + 2156); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 80), R(31));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[27].d * ctx->f[2].d);
    ctx->f[14].d = ctx->ps1[14] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 72); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 76));
    R(0) = R(21) + R(0);
    st16(base, (R(23) + 4556), R(0));
    R(0) = (int16_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 84), R(0));
    { uint32_t ea_ = (f + 80); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[28].d);
    { uint32_t ea_ = (f + 96); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 88); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 92));
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[26].d * ctx->f[0].d);
    GM_CALLV(0x80888B38u, 0x80237BD0u, 0);
    { uint32_t ea_ = (f + 104); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(17) + 4864); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(25) + 1556); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(25) + 2156); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(17) + 4868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(22) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    { uint32_t ea_ = (R(22) + 4); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(20) + 4620));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[14].d);
    { uint32_t ea_ = (R(22) + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80888B9C; }
    R(0) = ld8(base, (R(20) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_80888B9C; }
    R(0) = ld8(base, (R(20) + 4622));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80888BEC; }
L_80888B9C:;
    { uint32_t ea_ = (R(19) + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80888BC8; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[31].d);
    { uint32_t ea_ = (R(19) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_80888BEC;
L_80888BC8:;
    { uint32_t ea_ = (R(19) + 64); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80888BEC; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_80888BEC:;
    { uint32_t ea_ = (R(19) + 68); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(19) + 60); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80888C1C; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    goto L_80888C38;
L_80888C1C:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80888C38; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_80888C38:;
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(24) + 2756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(24) + 2760); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(24) + 2764); stfs(base, ea_, ctx->f[0].d); }
L_80888C50:;
    R(18) = (R(18) + 1);
    R(24) = (R(24) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(18), 150);
    R(23) = (R(23) + 2);
    R(22) = (R(22) + 12);
    R(25) = (R(25) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80888900; }
    { uint32_t ea_ = (R(28) + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(17) + 124);
    { uint32_t ea_ = (R(28) + 84); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    { uint32_t ea_ = (R(17) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(17) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(17) + 180); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x80888C8Cu, 0x801C0BD0u, 0);
    { uint32_t ea_ = (R(28) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 24);
    ctx->f[2].u = ctx->f[1].u;
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80888CA0u, 0x801C0C60u, 0);
    R(3) = (R(17) + 124);
    R(4) = (f + 24);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80888CB0u, 0x801C0540u, 0);
    R(3) = (R(17) + 1348);
    R(4) = (R(17) + 124);
    GM_CALLV(0x80888CBCu, 0x8016A170u, 0);
    R(4) = (0 + 255);
    R(0) = (0 + 0);
    st8(base, (R(17) + 1396), R(4));
    R(3) = (0 + 1);
    st8(base, (R(17) + 1397), R(4));
    st8(base, (R(17) + 1398), R(0));
    st8(base, (R(17) + 1399), R(4));
    st8(base, (R(17) + 1400), R(4));
    st8(base, (R(17) + 1401), R(0));
    st8(base, (R(17) + 1402), R(0));
    st8(base, (R(17) + 1403), R(4));
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_11B5E0 (fn_2_11B5E0, 48 bytes) */
static void bs_m_888d90(GM_CTX) {
    GM_FN(0x80888D90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80888DACu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_11B610 (fn_2_11B610, 80 bytes) */
static void bs_m_888dc0(GM_CTX) {
    GM_FN(0x80888DC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80888DD8u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 1336));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80888DF8; }
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80888DF8u, ctx->ctr, 0);
L_80888DF8:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11B660 (fn_2_11B660, 4 bytes) */
static void bs_m_888e10(GM_CTX) {
    GM_TAIL(0x800086C0u, 0); return;
}

/* fn_2_11B680 (fn_2_11B680, 168 bytes) */
static void bs_m_888e30(GM_CTX) {
    GM_FN(0x80888E30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80888EB8; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80888E90; }
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 1408);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 150);
    GM_CALLV(0x80888E78u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80888E90; }
    if ((CR_BIT(ctx, 2))) { goto L_80888E90; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80888E90u, 0x8016A030u, 0);
L_80888E90:;
    R(3) = (R(29) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x80888E9Cu, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80888EA8u, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80888EB8; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80888EB8u, 0x80162920u, 0);
L_80888EB8:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_11E520 (fn_2_11E520, 1116 bytes) */
static void bs_m_88bcd0(GM_CTX) {
    GM_FN(0x8088BCD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 224);
    R(27) = (0 + 0x80970000u);
    R(7) = (0 + 0x80370000u);
    R(27) = (R(27) + 27592);
    R(28) = (0 + 0x809A0000u);
    R(4) = (R(7) + 32200);
    { uint32_t ea_ = (R(7) + 32200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(28) = (R(28) + -8440);
    R(3) = (R(27) + 728);
    R(6) = (R(27) + 740);
    R(5) = (R(27) + 752);
    R(26) = ld32(base, (R(27) + 728));
    R(29) = (0 + 0x80940000u);
    R(12) = ld32(base, (R(3) + 4));
    R(30) = (R(28) + 0);
    R(11) = ld32(base, (R(3) + 8));
    R(29) = (R(29) + -22880);
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(28) + 32);
    { uint32_t ea_ = (R(4) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(27) + 908);
    R(10) = ld32(base, (R(27) + 740));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 752));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 164), R(26));
    st32(base, (f + 168), R(12));
    st32(base, (f + 172), R(11));
    st32(base, (f + 176), R(10));
    st32(base, (f + 180), R(9));
    st32(base, (f + 184), R(8));
    st32(base, (f + 188), R(7));
    st32(base, (f + 192), R(6));
    st32(base, (f + 196), R(0));
    GM_CALLV(0x8088BD80u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(28) + 32);
    R(26) = ld32(base, (f + 188));
    R(30) = (R(30) + 28640);
    R(12) = ld32(base, (f + 192));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 196));
    R(4) = (R(31) + -16080);
    R(10) = ld32(base, (f + 176));
    R(5) = (R(28) + 16);
    R(9) = ld32(base, (f + 180));
    R(8) = ld32(base, (f + 184));
    R(7) = ld32(base, (f + 164));
    R(6) = ld32(base, (f + 168));
    R(0) = ld32(base, (f + 172));
    st32(base, (R(28) + 32), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088BDE8u, 0x8076D820u, 0);
    R(3) = (R(27) + 764);
    R(6) = (R(27) + 776);
    R(5) = (R(27) + 788);
    R(26) = ld32(base, (R(27) + 764));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 936);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 96);
    R(10) = ld32(base, (R(27) + 776));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 788));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 128), R(26));
    st32(base, (f + 132), R(12));
    st32(base, (f + 136), R(11));
    st32(base, (f + 140), R(10));
    st32(base, (f + 144), R(9));
    st32(base, (f + 148), R(8));
    st32(base, (f + 152), R(7));
    st32(base, (f + 156), R(6));
    st32(base, (f + 160), R(0));
    GM_CALLV(0x8088BE48u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 96);
    R(26) = ld32(base, (f + 152));
    R(12) = ld32(base, (f + 156));
    R(4) = (R(31) + -16080);
    R(11) = ld32(base, (f + 160));
    R(5) = (R(28) + 80);
    R(10) = ld32(base, (f + 140));
    R(9) = ld32(base, (f + 144));
    R(8) = ld32(base, (f + 148));
    R(7) = ld32(base, (f + 128));
    R(6) = ld32(base, (f + 132));
    R(0) = ld32(base, (f + 136));
    st32(base, (R(28) + 96), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088BEA4u, 0x8076D820u, 0);
    R(3) = (R(27) + 800);
    R(6) = (R(27) + 812);
    R(5) = (R(27) + 824);
    R(26) = ld32(base, (R(27) + 800));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 964);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 160);
    R(10) = ld32(base, (R(27) + 812));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 824));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 92), R(26));
    st32(base, (f + 96), R(12));
    st32(base, (f + 100), R(11));
    st32(base, (f + 104), R(10));
    st32(base, (f + 108), R(9));
    st32(base, (f + 112), R(8));
    st32(base, (f + 116), R(7));
    st32(base, (f + 120), R(6));
    st32(base, (f + 124), R(0));
    GM_CALLV(0x8088BF04u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 160);
    R(26) = ld32(base, (f + 116));
    R(12) = ld32(base, (f + 120));
    R(4) = (R(31) + -16080);
    R(11) = ld32(base, (f + 124));
    R(5) = (R(28) + 144);
    R(10) = ld32(base, (f + 104));
    R(9) = ld32(base, (f + 108));
    R(8) = ld32(base, (f + 112));
    R(7) = ld32(base, (f + 92));
    R(6) = ld32(base, (f + 96));
    R(0) = ld32(base, (f + 100));
    st32(base, (R(28) + 160), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088BF60u, 0x8076D820u, 0);
    R(3) = (R(27) + 836);
    R(6) = (R(27) + 848);
    R(5) = (R(27) + 860);
    R(26) = ld32(base, (R(27) + 836));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 992);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 224);
    R(10) = ld32(base, (R(27) + 848));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 860));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 56), R(26));
    st32(base, (f + 60), R(12));
    st32(base, (f + 64), R(11));
    st32(base, (f + 68), R(10));
    st32(base, (f + 72), R(9));
    st32(base, (f + 76), R(8));
    st32(base, (f + 80), R(7));
    st32(base, (f + 84), R(6));
    st32(base, (f + 88), R(0));
    GM_CALLV(0x8088BFC0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 224);
    R(26) = ld32(base, (f + 80));
    R(12) = ld32(base, (f + 84));
    R(4) = (R(31) + -16080);
    R(11) = ld32(base, (f + 88));
    R(5) = (R(28) + 208);
    R(10) = ld32(base, (f + 68));
    R(9) = ld32(base, (f + 72));
    R(8) = ld32(base, (f + 76));
    R(7) = ld32(base, (f + 56));
    R(6) = ld32(base, (f + 60));
    R(0) = ld32(base, (f + 64));
    st32(base, (R(28) + 224), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088C01Cu, 0x8076D820u, 0);
    R(3) = (R(27) + 872);
    R(6) = (R(27) + 884);
    R(5) = (R(27) + 896);
    R(26) = ld32(base, (R(27) + 872));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 1020);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 288);
    R(10) = ld32(base, (R(27) + 884));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 896));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 20), R(26));
    st32(base, (f + 24), R(12));
    st32(base, (f + 28), R(11));
    st32(base, (f + 32), R(10));
    st32(base, (f + 36), R(9));
    st32(base, (f + 40), R(8));
    st32(base, (f + 44), R(7));
    st32(base, (f + 48), R(6));
    st32(base, (f + 52), R(0));
    GM_CALLV(0x8088C07Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 288);
    R(26) = ld32(base, (f + 44));
    R(12) = ld32(base, (f + 48));
    R(4) = (R(31) + -16080);
    R(11) = ld32(base, (f + 52));
    R(5) = (R(28) + 272);
    R(10) = ld32(base, (f + 32));
    R(9) = ld32(base, (f + 36));
    R(8) = ld32(base, (f + 40));
    R(7) = ld32(base, (f + 20));
    R(6) = ld32(base, (f + 24));
    R(0) = ld32(base, (f + 28));
    st32(base, (R(28) + 288), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088C0D8u, 0x8076D820u, 0);
    R(0) = ld8(base, (R(28) + 336));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8088C114; }
    { uint32_t ea_ = (R(29) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(27) + 232);
    { uint32_t ea_ = (R(29) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(29) + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(28) + 336), R(0));
L_8088C114:;
    R(11) = (f + 224);
    R(0) = lr;
}

/* fn_2_11EB00 (fn_2_11EB00, 180 bytes) */
static void bs_m_88c2b0(GM_CTX) {
    GM_FN(0x8088C2B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1376);
    GM_CALLV(0x8088C2CCu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8088C348; }
    GM_CALLV(0x8088C2DCu, 0x80064110u, 0);
    R(4) = (0 + 0x80970000u);
    R(3) = (R(31) + 916);
    R(4) = (R(4) + 28820);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x8088C2F0u, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 944), R(0));
    R(3) = (R(31) + 948);
    GM_CALLV(0x8088C300u, 0x80169CD0u, 0);
    R(30) = (R(31) + 1012);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8088C30Cu, 0x80168D10u, 0);
    R(4) = (0 + 0x80950000u);
    R(3) = (0 + 0x80970000u);
    R(4) = (R(4) + 5416);
    st32(base, (R(30) + 0), R(4));
    R(3) = (R(3) + 29032);
    R(5) = (0 + 0x807D0000u);
    st32(base, (R(31) + 1068), R(3));
    R(4) = (0 + 0x800E0000u);
    R(3) = (R(31) + 1076);
    R(5) = (R(5) + 26720);
    st32(base, (R(31) + 1072), R(31));
    R(4) = (R(4) + -20176);
    R(6) = (0 + 96);
    R(7) = (0 + 3);
    GM_CALLV(0x8088C348u, 0x802DC9A0u, 0);
L_8088C348:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_11EC90 (fn_2_11EC90, 300 bytes) */
static void bs_m_88c440(GM_CTX) {
    GM_FN(0x8088C440); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(29) = (0 + 0x80940000u);
    R(29) = (R(29) + -22816);
    R(28) = R(3) |R(3);
    R(3) = (R(3) + 916);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x8088C484u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (0 + 0x80970000u);
    R(3) = ld32(base, (R(3) + -24520));
    R(30) = (0 + 0x80970000u);
    R(5) = (R(5) + 28788);
    R(4) = (R(30) + 28808);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8088C4A4u, 0x800DF180u, 0);
    st32(base, (R(28) + 944), R(3));
    R(3) = (R(28) + 944);
    R(4) = (R(30) + 28808);
    GM_CALLV(0x8088C4B4u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(28) + 948);
    R(4) = (f + 16);
    R(5) = (R(28) + 916);
    R(6) = (0 + 37);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8088C4D8u, 0x80169D90u, 0);
    R(3) = (R(28) + 948);
    GM_CALLV(0x8088C4E0u, 0x80064BF0u, 0);
    R(4) = ld32(base, (R(29) + 20));
    R(3) = (R(28) + 944);
    GM_CALLV(0x8088C4ECu, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(28) + 1012);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(28) + 916);
    R(7) = (0 + 0);
    GM_CALLV(0x8088C510u, 0x801650D0u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(28) + 1012);
    R(4) = (R(28) + 948);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    GM_CALLV(0x8088C528u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(29) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(28) + 948);
    R(4) = (R(28) + 1012);
    GM_CALLV(0x8088C538u, 0x80169F80u, 0);
    { uint32_t ea_ = (R(29) + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(28) + 1012);
    GM_CALLV(0x8088C544u, 0x801680E0u, 0);
    R(3) = (R(28) + 916);
    GM_CALLV(0x8088C54Cu, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_11EDC0 (fn_2_11EDC0, 204 bytes) */
static void bs_m_88c570(GM_CTX) {
    GM_FN(0x8088C570); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = (0 + 0);
    R(29) = R(4) |R(4);
    R(31) = ld32(base, (R(3) + 952));
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088C5CC; }
    R(4) = (0 + 0x80300000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -28688);
    st32(base, (f + 8), R(4));
    R(4) = (f + 8);
    R(12) = ld32(base, (R(31) + 0));
    R(12) = ld32(base, (R(12) + 8));
    ctx->ctr = R(12);
    GM_CALLV(0x8088C5C0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088C5CC; }
    R(30) = (0 + 1);
L_8088C5CC:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = (f + 64);
    if ((CR_BIT(ctx, 2))) { goto L_8088C5E0; }
    R(4) = R(31) |R(31);
    goto L_8088C5E4;
L_8088C5E0:;
    R(4) = (0 + 0);
L_8088C5E4:;
    R(5) = (0 + 1);
    GM_CALLV(0x8088C5ECu, 0x8025C660u, 0);
    R(3) = (f + 64);
    R(4) = (0 + 0);
    GM_CALLV(0x8088C5F8u, 0x8025C470u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (f + 16);
    { uint32_t ea_ = (R(29) + 8); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8088C610u, 0x801C0C60u, 0);
    R(3) = (f + 12);
    R(5) = (f + 16);
    R(4) = (0 + 0);
    GM_CALLV(0x8088C620u, 0x8023CFA0u, 0);
    R(0) = lr;
}

/* fn_2_11EE90 (fn_2_11EE90, 152 bytes) */
static void bs_m_88c640(GM_CTX) {
    GM_FN(0x8088C640); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80940000u);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = (R(6) + -22796);
    ctx->f[31].u = ctx->f[2].u;
    R(4) = ld32(base, (R(6) + R(0)));
    ctx->f[30].u = ctx->f[1].u;
    R(31) = R(5) |R(5);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 944);
    GM_CALLV(0x8088C684u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(6) = R(31) |R(31);
    R(3) = (R(30) + 1012);
    R(4) = (R(30) + 948);
    R(5) = (f + 8);
    GM_CALLV(0x8088C69Cu, 0x801651F0u, 0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = (R(30) + 948);
    R(4) = (R(30) + 1012);
    GM_CALLV(0x8088C6ACu, 0x80169F80u, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(30) + 1012);
    GM_CALLV(0x8088C6B8u, 0x801680E0u, 0);
    R(0) = lr;
}

/* fn_2_11EF30 (fn_2_11EF30, 96 bytes) */
static void bs_m_88c6e0(GM_CTX) {
    GM_FN(0x8088C6E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(3) + 124);
    GM_CALLV(0x8088C708u, 0x801C0BD0u, 0);
    R(3) = (R(31) + 948);
    R(4) = (R(31) + 124);
    GM_CALLV(0x8088C714u, 0x8016A170u, 0);
    R(3) = (R(31) + 948);
    R(4) = (R(31) + 220);
    GM_CALLV(0x8088C720u, 0x8016A150u, 0);
    R(3) = (R(31) + 948);
    R(4) = (0 + 0);
    GM_CALLV(0x8088C72Cu, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_11EF90 (fn_2_11EF90, 104 bytes) */
static void bs_m_88c740(GM_CTX) {
    GM_FN(0x8088C740); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 948);
    R(5) = (f + 24);
    R(31) = R(4) |R(4);
    R(4) = (0 + 4);
    GM_CALLV(0x8088C764u, 0x80168180u, 0);
    R(3) = (f + 24);
    R(4) = (f + 8);
    GM_CALLV(0x8088C770u, 0x8016F130u, 0);
    R(3) = (0 + 0x80940000u);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + -22784);
    R(5) = (f + 8);
    R(3) = ld32(base, (R(3) + R(0)));
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x8088C794u, 0x8016C890u, 0);
    R(0) = lr;
}

/* fn_2_11F000 (fn_2_11F000, 356 bytes) */
static void bs_m_88c7b0(GM_CTX) {
    GM_FN(0x8088C7B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(29) = (0 + 0x80940000u);
    R(0) = (0 + 8192);
    R(29) = (R(29) + -22816);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    R(27) = R(3) |R(3);
    ctx->f[29].u = ctx->f[1].u;
    { uint32_t ea_ = (R(29) + 52); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(29) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8088C80Cu, 0x80237C40u, 0);
    ctx->f[2].u = ctx->f[31].u;
    R(28) = (R(27) + 1076);
    { uint32_t ea_ = (R(29) + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[29].u;
    ctx->f[4].u = ctx->f[31].u;
    R(3) = R(28) |R(28);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d / ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = R(27) |R(27);
    R(5) = (0 + 0);
    R(6) = (0 + 1);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d + ctx->f[5].d);
    R(7) = (0 + 0);
    ctx->f[5].u = ctx->f[31].u ^ 0x8000000000000000ull;
    GM_CALLV(0x8088C84Cu, 0x800DB180u, 0);
    { uint32_t ea_ = (R(29) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0x20000u);
    { uint32_t ea_ = (R(29) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (R(31) + 384);
    ctx->f[1].u = ctx->f[31].u;
    R(0) = R(0) | 0xC00u;
    R(30) = (0 + 10);
    ctx->f[4].u = ctx->f[30].u;
    ctx->f[5].u = ctx->f[3].u;
    st8(base, (R(28) + 71), R(30));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[29].d);
    st32(base, (R(28) + 60), R(0));
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 96);
    R(5) = (0 + -8192);
    R(6) = (0 + 1);
    R(7) = (0 + 0);
    GM_CALLV(0x8088C894u, 0x800DB180u, 0);
    { uint32_t ea_ = (R(29) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (R(31) + 256);
    { uint32_t ea_ = (R(29) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = R(0) | 0x800u;
    ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
    st8(base, (R(28) + 167), R(30));
    ctx->f[4].u = ctx->f[3].u;
    R(4) = R(27) |R(27);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[29].d);
    st32(base, (R(28) + 156), R(0));
    ctx->f[5].u = ctx->f[30].u ^ 0x8000000000000000ull;
    R(3) = (R(28) + 192);
    R(5) = (0 + 8192);
    R(6) = (0 + 1);
    R(7) = (0 + 0);
    GM_CALLV(0x8088C8D4u, 0x800DB180u, 0);
    R(0) = (R(31) + 128);
    st8(base, (R(28) + 263), R(30));
    R(0) = R(0) | 0x400u;
    st32(base, (R(28) + 252), R(0));
    R(11) = (f + 48);
    R(0) = lr;
}

/* fn_2_11F170 (fn_2_11F170, 72 bytes) */
static void bs_m_88c920(GM_CTX) {
    GM_FN(0x8088C920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1076);
    R(30) = (R(3) + 1364);
L_8088C93C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8088C944u, 0x800DAE80u, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8088C93C; }
    R(0) = lr;
}

/* fn_2_11F1C0 (fn_2_11F1C0, 84 bytes) */
static void bs_m_88c970(GM_CTX) {
    GM_FN(0x8088C970); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1076);
    R(30) = (R(3) + 1364);
L_8088C98C:;
    R(12) = ld32(base, (R(31) + 0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x8088C9A0u, ctx->ctr, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8088C98C; }
    R(0) = lr;
}

/* fn_2_11F220 (fn_2_11F220, 72 bytes) */
static void bs_m_88c9d0(GM_CTX) {
    GM_FN(0x8088C9D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (R(3) + 1076);
    R(30) = (R(3) + 1364);
L_8088C9EC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8088C9F4u, 0x800DAED0u, 0);
    R(31) = (R(31) + 96);
    cr_cmp_u(ctx, 0, R(31), R(30));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8088C9EC; }
    R(0) = lr;
}

/* fn_2_11F270 (fn_2_11F270, 412 bytes) */
static void bs_m_88ca20(GM_CTX) {
    GM_FN(0x8088CA20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(29) = R(3) |R(3);
    R(30) = R(4) |R(4);
    R(5) = (R(3) + 1368);
    R(6) = (R(3) + 1372);
    R(0) = R(0) | 0x0u;
L_8088CA48:;
    R(4) = ld8(base, (R(5) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CA5C; }
    R(0) = (R(4) + -1);
    st8(base, (R(5) + 0), R(0));
L_8088CA5C:;
    R(5) = (R(5) + 1);
    cr_cmp_u(ctx, 0, R(5), R(6));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8088CA48; }
    R(24) = (R(3) + 1076);
    R(23) = (R(3) + 1364);
    R(25) = (0 + 0);
    R(26) = (0 + 1);
    R(28) = (0 + 4);
L_8088CA7C:;
    R(22) = ld32(base, (R(24) + 16));
    goto L_8088CB8C;
L_8088CA84:;
    R(27) = ld32(base, (R(22) + 4));
    R(21) = (0 + 0);
    R(0) = ld8(base, (R(27) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8088CB14; }
    R(12) = ld32(base, (R(27) + 96));
    R(3) = R(27) |R(27);
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x8088CAACu, ctx->ctr, 0);
    R(31) = ld8(base, (R(3) + 0));
    R(31) = (int8_t)R(31);
    cr_cmp_u(ctx, 0, R(31), 0x4u);
    if ((!CR_BIT(ctx, 0))) { goto L_8088CB54; }
    R(3) = R(27) |R(27);
    GM_CALLV(0x8088CAC4u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8088CB54; }
    { uint32_t s_ = R(31) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
    R(21) = R(27) |R(27);
    R(3) = R(27) |R(27);
    R(25) = R(25) |R(0);
    GM_CALLV(0x8088CAE0u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CB54; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x8088CAF8u, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(0);
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if ((!CR_BIT(ctx, 0))) { goto L_8088CB54; }
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
    R(25) = R(25) |R(0);
    goto L_8088CB54;
L_8088CB14:;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8088CB54; }
    R(12) = ld32(base, (R(27) + 96));
    R(3) = R(27) |R(27);
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x8088CB30u, ctx->ctr, 0);
    R(31) = ld8(base, (R(3) + 0));
    R(31) = (int8_t)R(31);
    cr_cmp_u(ctx, 0, R(31), 0x4u);
    if ((!CR_BIT(ctx, 0))) { goto L_8088CB50; }
    { uint32_t s_ = R(31) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
    R(21) = R(27) |R(27);
    R(25) = R(25) |R(0);
    goto L_8088CB54;
L_8088CB50:;
    R(25) = R(25) | 0x10u;
L_8088CB54:;
    cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CB88; }
    R(27) = R(29) + R(31);
    R(0) = ld8(base, (R(27) + 1368));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8088CB88; }
    R(3) = R(21) |R(21);
    R(4) = (0 + 28);
    GM_CALLV(0x8088CB78u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CB88; }
    st32(base, (R(30) + 0), R(26));
    st8(base, (R(27) + 1368), R(28));
L_8088CB88:;
    R(22) = ld32(base, (R(22) + 12));
L_8088CB8C:;
    cr_cmp_s(ctx, 0, (int32_t)R(22), 0);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_8088CA84; }
    R(24) = (R(24) + 96);
    cr_cmp_u(ctx, 0, R(24), R(23));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8088CA7C; }
    R(11) = (f + 64);
    R(3) = R(25) |R(25);
    R(0) = lr;
}

/* fn_2_11F410 (fn_2_11F410, 252 bytes) */
static void bs_m_88cbc0(GM_CTX) {
    GM_FN(0x8088CBC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22816);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 48); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 68); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 72); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 800); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 804); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 792); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 796); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8088CC1Cu, 0x8088C440u, 0);
    R(4) = ld32(base, (R(30) + 4));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 24), R(0));
    R(3) = R(30) |R(30);
    R(0) = rotl32(R(4), 4) & 0x70u;
    { uint32_t ea_ = (R(31) + 88); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 28), R(0));
    R(4) = (f + 8);
    { uint32_t ea_ = (R(31) + 80); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 84); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1364); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x8088CC6Cu, 0x8088C570u, 0);
    { uint32_t ea_ = (R(31) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[31].d);
    GM_CALLV(0x8088CC7Cu, 0x8088C7B0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8088CC84u, 0x8088C920u, 0);
    R(3) = (R(30) + 948);
    R(4) = (R(30) + 1068);
    GM_CALLV(0x8088CC90u, 0x8016A000u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8088CC98u, 0x8088C6E0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_11F510 (fn_2_11F510, 336 bytes) */
static void bs_m_88ccc0(GM_CTX) {
    GM_FN(0x8088CCC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(29) = R(3) |R(3);
    GM_CALLV(0x8088CCE4u, 0x80064F50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CCF4; }
    R(3) = (0 + 1);
    goto L_8088CDF4;
L_8088CCF4:;
    R(12) = ld32(base, (R(29) + 948));
    R(3) = (R(29) + 948);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x8088CD08u, ctx->ctr, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x8088CD10u, 0x8088C6E0u, 0);
    R(0) = (0 + 0);
    st32(base, (f + 8), R(0));
    R(3) = R(29) |R(29);
    R(4) = (f + 8);
    GM_CALLV(0x8088CD24u, 0x8088CA20u, 0);
    R(0) = ld32(base, (f + 8));
    R(31) = R(3) |R(3);
    R(4) = ld8(base, (R(29) + 1372));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CD44; }
    R(4) = (0 + 2);
    R(30) = (0 + 1);
    goto L_8088CD5C;
L_8088CD44:;
    cr_cmp_u(ctx, 0, R(3), R(4));
    if ((CR_BIT(ctx, 2))) { goto L_8088CD58; }
    R(4) = (0 + 1);
    R(30) = (0 + 0);
    goto L_8088CD5C;
L_8088CD58:;
    R(4) = (0 + 3);
L_8088CD5C:;
    cr_cmp_u(ctx, 0, R(4), 0x3u);
    if ((!CR_BIT(ctx, 0))) { goto L_8088CDB4; }
    R(3) = (0 + 0x80940000u);
    R(5) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -22772); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(5) + -22776); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    GM_CALLV(0x8088CD80u, 0x8088C640u, 0);
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    GM_CALLV(0x8088CD8Cu, 0x8088C740u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 16);
    R(30) = ld32(base, (R(4) + -25248));
    R(4) = (R(29) + 172);
    GM_CALLV(0x8088CDA0u, 0x8006A4B0u, 0);
    R(3) = R(30) |R(30);
    R(5) = (f + 16);
    R(4) = (0 + 709);
    R(6) = (0 + 0);
    GM_CALLV(0x8088CDB4u, 0x80198C30u, 0);
L_8088CDB4:;
    st8(base, (R(29) + 1372), R(31));
    R(3) = (R(29) + 1012);
    GM_CALLV(0x8088CDC0u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8088CDE8; }
    R(3) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -22772); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(4) + -22776); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(5) = (0 + 0);
    GM_CALLV(0x8088CDE8u, 0x8088C640u, 0);
L_8088CDE8:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x8088CDF0u, 0x8088C970u, 0);
    R(3) = (0 + 1);
L_8088CDF4:;
    R(0) = lr;
}

/* fn_2_11F660 (fn_2_11F660, 48 bytes) */
static void bs_m_88ce10(GM_CTX) {
    GM_FN(0x8088CE10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 948; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8088CE2Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_11F690 (fn_2_11F690, 36 bytes) */
static void bs_m_88ce40(GM_CTX) {
    GM_FN(0x8088CE40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x8088CE50u, 0x8088C9D0u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_11F6C0 (fn_2_11F6C0, 156 bytes) */
static void bs_m_88ce70(GM_CTX) {
    GM_FN(0x8088CE70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8088CEF0; }
    R(4) = (0 + 0x807D0000u);
    R(5) = (0 + 96);
    R(4) = (R(4) + 26720);
    R(6) = (0 + 3);
    R(3) = (R(3) + 1076);
    GM_CALLV(0x8088CEACu, 0x802DCA98u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x3F4u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_8088CEBC; }
    R(4) = (0 + 0);
    GM_CALLV(0x8088CEBCu, 0x80168D80u, 0);
L_8088CEBC:;
    R(3) = (R(30) + 948);
    R(4) = (0 + -1);
    GM_CALLV(0x8088CEC8u, 0x80169D20u, 0);
    R(3) = (R(30) + 916);
    R(4) = (0 + -1);
    GM_CALLV(0x8088CED4u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x8088CEE0u, 0x800642B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8088CEF0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8088CEF0u, 0x80162920u, 0);
L_8088CEF0:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_11F820 (fn_2_11F820, 12 bytes) */
static void bs_m_88cfd0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_11FF30 (fn_2_11FF30, 476 bytes) */
static void bs_m_88d6e0(GM_CTX) {
    GM_FN(0x8088D6E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(30) = (0 + 0x80970000u);
    R(29) = (0 + 0x809A0000u);
    R(30) = (R(30) + 29056);
    R(5) = (R(30) + 816);
    R(11) = ld32(base, (R(30) + 816));
    R(4) = (R(30) + 828);
    R(3) = (R(30) + 840);
    R(10) = ld32(base, (R(5) + 4));
    R(29) = (R(29) + -8096);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(30) + 888);
    R(8) = ld32(base, (R(30) + 828));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(30) + 840));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 44), R(11));
    st32(base, (f + 48), R(10));
    st32(base, (f + 52), R(9));
    st32(base, (f + 56), R(8));
    st32(base, (f + 60), R(7));
    st32(base, (f + 64), R(6));
    st32(base, (f + 68), R(5));
    st32(base, (f + 72), R(4));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8088D760u, 0x8088CFD0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(29) + 12);
    GM_CALLV(0x8088D770u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 12);
    R(27) = ld32(base, (f + 68));
    R(28) = ld32(base, (f + 72));
    R(6) = (0 + 0x80970000u);
    R(12) = ld32(base, (f + 76));
    R(6) = (R(6) + 30020);
    R(11) = ld32(base, (f + 56));
    R(31) = (0 + 0x80970000u);
    R(10) = ld32(base, (f + 60));
    R(4) = (0 + 0x80890000u);
    R(9) = ld32(base, (f + 64));
    R(31) = (R(31) + 30072);
    R(8) = ld32(base, (f + 44));
    R(4) = (R(4) + -9952);
    R(7) = ld32(base, (f + 48));
    R(5) = (R(29) + 0);
    R(0) = ld32(base, (f + 52));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(28));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(29) + 12), R(6));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8088D7E4u, 0x8076D820u, 0);
    R(3) = (R(30) + 852);
    R(6) = (R(30) + 864);
    R(5) = (R(30) + 876);
    R(28) = ld32(base, (R(30) + 852));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(30) + 924);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(30) + 864));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(30) + 876));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(28));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8088D844u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(30) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 40));
    R(7) = R(28) |R(28);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -10048);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(29) + 64);
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 80), R(31));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088D8A4u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_120CD0 (fn_2_120CD0, 268 bytes) */
static void bs_m_88e480(GM_CTX) {
    GM_FN(0x8088E480); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80970000u);
    R(7) = (R(7) + 30128);
    R(3) = (R(7) + 592);
    R(6) = (R(7) + 604);
    R(5) = (R(7) + 616);
    R(4) = (R(7) + 628);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 592));
    R(10) = ld32(base, (R(7) + 604));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -7952);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 616));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8088E504u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80970000u);
    R(3) = (R(29) + -7952);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 30800);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -6768);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -7968);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -7952), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088E570u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_120F00 (fn_2_120F00, 12 bytes) */
static void bs_m_88e6b0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_1221A0 (fn_2_1221A0, 664 bytes) */
static void bs_m_88f950(GM_CTX) {
    GM_FN(0x8088F950); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 30856);
    R(5) = (R(29) + 872);
    R(11) = ld32(base, (R(29) + 872));
    R(4) = (R(29) + 884);
    R(3) = (R(29) + 896);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + -7896);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 980);
    R(8) = ld32(base, (R(29) + 884));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 896));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 80), R(11));
    st32(base, (f + 84), R(10));
    st32(base, (f + 88), R(9));
    st32(base, (f + 92), R(8));
    st32(base, (f + 96), R(7));
    st32(base, (f + 100), R(6));
    st32(base, (f + 104), R(5));
    st32(base, (f + 108), R(4));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8088F9D0u, 0x8088E6B0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x8088F9E0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(31) = ld32(base, (f + 104));
    R(27) = ld32(base, (f + 108));
    R(6) = (0 + 0x80970000u);
    R(12) = ld32(base, (f + 112));
    R(6) = (R(6) + 31968);
    R(11) = ld32(base, (f + 92));
    R(30) = (0 + 0x80970000u);
    R(10) = ld32(base, (f + 96));
    R(4) = (0 + 0x80890000u);
    R(9) = ld32(base, (f + 100));
    R(30) = (R(30) + 32020);
    R(8) = ld32(base, (f + 80));
    R(4) = (R(4) + -944);
    R(7) = ld32(base, (f + 84));
    R(5) = (R(28) + 0);
    R(0) = ld32(base, (f + 88));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(27));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 12), R(6));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8088FA54u, 0x8076D820u, 0);
    R(3) = (R(29) + 908);
    R(6) = (R(29) + 920);
    R(5) = (R(29) + 932);
    R(27) = ld32(base, (R(29) + 908));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1024);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 920));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 932));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8088FAB4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -1040);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088FB14u, 0x8076D820u, 0);
    R(3) = (R(29) + 944);
    R(6) = (R(29) + 956);
    R(5) = (R(29) + 968);
    R(27) = ld32(base, (R(29) + 944));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1068);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 956));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 968));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8088FB74u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -1040);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8088FBD0u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_122810 (fn_2_122810, 12 bytes) */
static void bs_m_88ffc0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_122820 (fn_2_122820, 12 bytes) */
static void bs_m_88ffd0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_122830 (fn_2_122830, 12 bytes) */
static void bs_m_88ffe0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_122840 (fn_2_122840, 12 bytes) */
static void bs_m_88fff0(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_1233F0 (fn_2_1233F0, 888 bytes) */
static void bs_m_890ba0(GM_CTX) {
    GM_FN(0x80890BA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 192);
    R(29) = (0 + 0x80970000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 32072);
    R(5) = (R(29) + 840);
    R(11) = ld32(base, (R(29) + 840));
    R(4) = (R(29) + 852);
    R(3) = (R(29) + 864);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + -7704);
    R(9) = ld32(base, (R(5) + 8));
    R(25) = (R(29) + 984);
    R(8) = ld32(base, (R(29) + 852));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 864));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 116), R(11));
    st32(base, (f + 120), R(10));
    st32(base, (f + 124), R(9));
    st32(base, (f + 128), R(8));
    st32(base, (f + 132), R(7));
    st32(base, (f + 136), R(6));
    st32(base, (f + 140), R(5));
    st32(base, (f + 144), R(4));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80890C20u, 0x8088FFC0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(25) |R(25);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80890C30u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(25) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(30) = (0 + 0x80980000u);
    R(11) = ld32(base, (f + 148));
    R(30) = (R(30) + -32308);
    R(10) = ld32(base, (f + 128));
    R(31) = (0 + 0x80890000u);
    R(9) = ld32(base, (f + 132));
    R(4) = (R(31) + 3968);
    R(8) = ld32(base, (f + 136));
    R(5) = (R(28) + 0);
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 12), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80890C9Cu, 0x8076D820u, 0);
    R(5) = (R(29) + 876);
    R(4) = (R(29) + 888);
    R(3) = (R(29) + 900);
    R(11) = ld32(base, (R(29) + 876));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1028);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 888));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 900));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 80), R(11));
    st32(base, (f + 84), R(10));
    st32(base, (f + 88), R(9));
    st32(base, (f + 92), R(8));
    st32(base, (f + 96), R(7));
    st32(base, (f + 100), R(6));
    st32(base, (f + 104), R(5));
    st32(base, (f + 108), R(4));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80890CF8u, 0x8088FFD0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80890D08u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 3968);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 76), R(30));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80890D68u, 0x8076D820u, 0);
    R(5) = (R(29) + 912);
    R(4) = (R(29) + 924);
    R(3) = (R(29) + 936);
    R(11) = ld32(base, (R(29) + 912));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1072);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 924));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 936));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 44), R(11));
    st32(base, (f + 48), R(10));
    st32(base, (f + 52), R(9));
    st32(base, (f + 56), R(8));
    st32(base, (f + 60), R(7));
    st32(base, (f + 64), R(6));
    st32(base, (f + 68), R(5));
    st32(base, (f + 72), R(4));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80890DC4u, 0x8088FFE0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 140);
    GM_CALLV(0x80890DD4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 140);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 3968);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 140), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80890E34u, 0x8076D820u, 0);
    R(5) = (R(29) + 948);
    R(4) = (R(29) + 960);
    R(3) = (R(29) + 972);
    R(11) = ld32(base, (R(29) + 948));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1112);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 960));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 972));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 8), R(11));
    st32(base, (f + 12), R(10));
    st32(base, (f + 16), R(9));
    st32(base, (f + 20), R(8));
    st32(base, (f + 24), R(7));
    st32(base, (f + 28), R(6));
    st32(base, (f + 32), R(5));
    st32(base, (f + 36), R(4));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80890E90u, 0x8088FFF0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 204);
    GM_CALLV(0x80890EA0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 204);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 3968);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 20));
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 204), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80890F00u, 0x8076D820u, 0);
    R(11) = (f + 192);
    R(0) = lr;
}

/* fn_2_123B10 (fn_2_123B10, 140 bytes) */
static void bs_m_8912c0(GM_CTX) {
    GM_FN(0x808912C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1464);
    GM_CALLV(0x808912DCu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80891330; }
    GM_CALLV(0x808912ECu, 0x80066FC0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(31) + 976);
    R(4) = (R(4) + -32112);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x80891300u, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1004), R(0));
    R(3) = (R(31) + 1008);
    GM_CALLV(0x80891310u, 0x80169CD0u, 0);
    R(30) = (R(31) + 1072);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8089131Cu, 0x80168D10u, 0);
    R(4) = (0 + 0x80950000u);
    R(3) = (R(31) + 1228);
    R(4) = (R(4) + 5416);
    st32(base, (R(30) + 0), R(4));
    GM_CALLV(0x80891330u, 0x8007F7A0u, 0);
L_80891330:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_123BA0 (fn_2_123BA0, 308 bytes) */
static void bs_m_891350(GM_CTX) {
    GM_FN(0x80891350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80430000u);
    R(6) = (0 + 0x80430000u);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].u = fctiw_bits(ctx->f[4].d, 1);
    { uint32_t ea_ = (R(3) + 1128); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(5) = ld32(base, (f + 20));
    { uint32_t ea_ = (R(3) + 1132); stfs(base, ea_, ctx->f[3].d); }
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    { uint32_t ea_ = (R(3) + 1136); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(7) + -25136));
    R(6) = ld8(base, (R(6) + -25304));
    GM_CALLV(0x808913C0u, 0x80077810u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808913D8; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808913D0u, 0x80162510u, 0);
    R(3) = (0 + 0);
    goto L_8089146C;
L_808913D8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808913E0u, 0x80891490u, 0);
    { uint32_t ea_ = (R(31) + 40); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 44); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    { uint32_t ea_ = (R(30) + 1140); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 1144); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 220); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 228); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 208); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 212); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 216); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8089141Cu, 0x80891850u, 0);
    R(6) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 52); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(31) + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(30) + 916);
    { uint32_t ea_ = (R(6) + -17656); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(4) + -7424);
    { uint32_t ea_ = (R(5) + -17652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 800); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 804); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 792); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 796); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 808); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 812); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80891468u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_8089146C:;
    R(0) = lr;
}

/* fn_2_123CE0 (fn_2_123CE0, 228 bytes) */
static void bs_m_891490(GM_CTX) {
    GM_FN(0x80891490); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(30) = (0 + 0x80980000u);
    R(30) = (R(30) + -32200);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 976);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x808914D0u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(30) + 12);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(30) + 32);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808914E8u, 0x800DF180u, 0);
    st32(base, (R(29) + 1004), R(3));
    R(3) = (R(29) + 1004);
    R(4) = (R(30) + 32);
    GM_CALLV(0x808914F8u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1008);
    R(4) = (f + 16);
    R(5) = (R(29) + 976);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8089151Cu, 0x80169D90u, 0);
    R(3) = (R(29) + 1008);
    GM_CALLV(0x80891524u, 0x80064BF0u, 0);
    R(3) = (R(29) + 1004);
    R(4) = (R(30) + 44);
    GM_CALLV(0x80891530u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 1072);
    R(4) = (f + 12);
    R(5) = (f + 8);
    st32(base, (f + 12), R(31));
    R(6) = (R(29) + 976);
    R(7) = (0 + 0);
    GM_CALLV(0x80891550u, 0x801650D0u, 0);
    R(3) = (R(29) + 976);
    GM_CALLV(0x80891558u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_123DD0 (fn_2_123DD0, 84 bytes) */
static void bs_m_891580(GM_CTX) {
    GM_FN(0x80891580); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x808915A8u, ctx->ctr, 0);
    R(3) = (R(31) + 1228);
    GM_CALLV(0x808915B0u, 0x8007FDA0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808915BCu, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_123E30 (fn_2_123E30, 48 bytes) */
static void bs_m_8915e0(GM_CTX) {
    GM_FN(0x808915E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808915FCu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_123E60 (fn_2_123E60, 4 bytes) */
static void bs_m_891610(GM_CTX) {

}

/* fn_2_123F00 (fn_2_123F00, 324 bytes) */
static void bs_m_8916b0(GM_CTX) {
    GM_FN(0x808916B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 20), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 22), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, (f + 24), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891704u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -7360);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8089171Cu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8089175C; }
    R(4) = R(31) |R(31);
    R(3) = (f + 28);
    GM_CALLV(0x80891738u, 0x80891AF0u, 0);
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
L_8089175C:;
    R(3) = (f + 40);
    R(4) = (f + 20);
    R(5) = (0 + 1);
    GM_CALLV(0x8089176Cu, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 48); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 44); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80891780u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80891794u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x808917A8u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x808917BCu, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (R(31) + 124);
    GM_CALLV(0x808917C8u, 0x8016A170u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (R(31) + 220);
    GM_CALLV(0x808917D4u, 0x8016A150u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (0 + 0);
    GM_CALLV(0x808917E0u, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_124050 (fn_2_124050, 68 bytes) */
static void bs_m_891800(GM_CTX) {
    GM_FN(0x80891800); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(5) = (f + 8);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1008);
    GM_CALLV(0x80891824u, 0x80168180u, 0);
    R(3) = (f + 8);
    R(4) = (R(31) + 1216);
    GM_CALLV(0x80891830u, 0x8016F130u, 0);
    R(0) = lr;
}

/* fn_2_1240A0 (fn_2_1240A0, 256 bytes) */
static void bs_m_891850(GM_CTX) {
    GM_FN(0x80891850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (R(3) + 1140); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (R(31) + 4);
    { uint32_t ea_ = (R(3) + 1144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + 328);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[2].d * ctx->f[0].d);
    GM_CALLV(0x808918A4u, 0x8008C3E0u, 0);
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(30) + 328);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
    { uint32_t ea_ = (R(30) + 356); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 360); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(30) + 364); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(30) + 368); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808918C8u, 0x8008C330u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808918D0u, 0x80891950u, 0);
    ctx->f[3].u = ctx->f[31].u;
    R(5) = (0 + 0x80890000u);
    R(6) = (0 + 0x80890000u);
    R(7) = (0 + 0x80890000u);
    ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(30) + 1144); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 1228);
    R(5) = (R(5) + 7520);
    R(6) = (R(6) + 7296);
    R(7) = (R(7) + 7776);
    R(8) = (0 + 1);
    R(9) = (0 + 0);
    R(10) = (0 + 0);
    GM_CALLV(0x80891910u, 0x8007FA40u, 0);
    R(3) = ld8(base, (R(30) + 911));
    R(0) = (0 + 2368);
    st8(base, (R(30) + 1450), R(3));
    R(3) = (R(30) + 1228);
    st32(base, (R(30) + 1436), R(0));
    GM_CALLV(0x80891928u, 0x8007F900u, 0);
    R(0) = lr;
}

/* fn_2_1241A0 (fn_2_1241A0, 88 bytes) */
static void bs_m_891950(GM_CTX) {
    R(11) = (0 + 0x10000u);
    R(12) = (0 + 0);
    R(10) = (0 + 1);
    R(9) = (0 + 16384);
    R(8) = (R(11) + -16384);
    R(0) = (R(11) + -32768);
    st32(base, (R(3) + 1148), R(12));
    R(4) = R(3) |R(3);
    R(5) = (R(3) + 1148);
    R(6) = (R(3) + 1160);
    st32(base, (R(3) + 1152), R(12));
    R(7) = (R(3) + 1172);
    st32(base, (R(3) + 1156), R(12));
    st32(base, (R(3) + 1160), R(12));
    st32(base, (R(3) + 1164), R(12));
    st32(base, (R(3) + 1168), R(11));
    st32(base, (R(3) + 1172), R(10));
    st32(base, (R(3) + 1176), R(9));
    st32(base, (R(3) + 1180), R(8));
    st32(base, (R(3) + 1184), R(0));
    R(3) = (R(3) + 492);
    GM_TAIL(0x8006D090u, 0); return;
}

/* fn_2_124A00 (fn_2_124A00, 44 bytes) */
static void bs_m_8921b0(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -22504);
    { uint32_t ea_ = (R(4) + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 64); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 276); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 248); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_124A40 (fn_2_124A40, 148 bytes) */
static void bs_m_8921f0(GM_CTX) {
    GM_FN(0x808921F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80892208u, 0x8006CDE0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80892210u, 0x8006CD40u, 0);
    R(3) = (R(31) + 492);
    GM_CALLV(0x80892218u, 0x80072BC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089222C; }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -22452); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8089222C:;
    R(3) = (R(31) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x80892238u, 0x8006FA40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892248; }
    { uint32_t ea_ = (R(31) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_80892248:;
    R(5) = (0 + 0x80430000u);
    R(3) = R(31) |R(31);
    R(4) = (R(5) + -25336);
    { uint32_t ea_ = (R(5) + -25336); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (f + 8);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (0 + 5);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892270u, 0x800651C0u, 0);
    R(0) = lr;
}

/* fn_2_125960 (fn_2_125960, 52 bytes) */
static void bs_m_893110(GM_CTX) {
    GM_FN(0x80893110); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80893128u, 0x808916B0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80893130u, 0x80891800u, 0);
    R(0) = lr;
}

/* fn_2_125A10 (fn_2_125A10, 144 bytes) */
static void bs_m_8931c0(GM_CTX) {
    GM_FN(0x808931C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80893234; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1228);
    GM_CALLV(0x808931F0u, 0x8007F810u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80893200; }
    R(4) = (0 + 0);
    GM_CALLV(0x80893200u, 0x80168D80u, 0);
L_80893200:;
    R(3) = (R(30) + 1008);
    R(4) = (0 + -1);
    GM_CALLV(0x8089320Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 976);
    R(4) = (0 + -1);
    GM_CALLV(0x80893218u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80893224u, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80893234; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80893234u, 0x80162920u, 0);
L_80893234:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_125AA0 (fn_2_125AA0, 1408 bytes) */
static void bs_m_893250(GM_CTX) {
    GM_FN(0x80893250); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 288);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -32200);
    R(3) = (0 + 0x80940000u);
    R(7) = (R(29) + 336);
    R(28) = (R(28) + -7448);
    R(6) = (R(29) + 348);
    { uint32_t ea_ = (R(3) + -22340); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (R(29) + 360);
    R(30) = (R(28) + 0);
    R(27) = ld32(base, (R(29) + 336));
    R(4) = (R(29) + 588);
    R(12) = ld32(base, (R(7) + 4));
    R(3) = (R(28) + 24);
    R(11) = ld32(base, (R(7) + 8));
    R(10) = ld32(base, (R(29) + 348));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 360));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x808932E8u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 24);
    R(27) = ld32(base, (f + 248));
    R(30) = (R(30) + -31412);
    R(12) = ld32(base, (f + 252));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 256));
    R(4) = (R(31) + 14288);
    R(10) = ld32(base, (f + 236));
    R(5) = (R(28) + 8);
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 24), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80893350u, 0x8076D820u, 0);
    R(3) = (R(29) + 372);
    R(6) = (R(29) + 384);
    R(5) = (R(29) + 396);
    R(27) = ld32(base, (R(29) + 372));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 616);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 88);
    R(10) = ld32(base, (R(29) + 384));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 396));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x808933B0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 88);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 14288);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 72);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 88), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089340Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 408);
    R(6) = (R(29) + 420);
    R(5) = (R(29) + 432);
    R(27) = ld32(base, (R(29) + 408));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 644);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 152);
    R(10) = ld32(base, (R(29) + 420));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 432));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x8089346Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 152);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 14288);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 136);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 152), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808934C8u, 0x8076D820u, 0);
    R(3) = (R(29) + 444);
    R(6) = (R(29) + 456);
    R(5) = (R(29) + 468);
    R(27) = ld32(base, (R(29) + 444));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 672);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 216);
    R(10) = ld32(base, (R(29) + 456));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 468));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80893528u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 216);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 14288);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 200);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 216), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80893584u, 0x8076D820u, 0);
    R(3) = (R(29) + 480);
    R(6) = (R(29) + 492);
    R(5) = (R(29) + 504);
    R(27) = ld32(base, (R(29) + 480));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 700);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 280);
    R(10) = ld32(base, (R(29) + 492));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 504));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808935E4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 280);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 14288);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 264);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 280), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80893640u, 0x8076D820u, 0);
    R(3) = (R(29) + 516);
    R(6) = (R(29) + 528);
    R(5) = (R(29) + 540);
    R(27) = ld32(base, (R(29) + 516));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 728);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 344);
    R(10) = ld32(base, (R(29) + 528));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 540));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808936A0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 344);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 14288);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 328);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 344), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808936FCu, 0x8076D820u, 0);
    R(3) = (R(29) + 552);
    R(6) = (R(29) + 564);
    R(5) = (R(29) + 576);
    R(27) = ld32(base, (R(29) + 552));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 756);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 408);
    R(10) = ld32(base, (R(29) + 564));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 576));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8089375Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 408);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 14288);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 392);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 408), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808937B8u, 0x8076D820u, 0);
    R(11) = (f + 288);
    R(0) = lr;
}

/* fn_2_127C40 (fn_2_127C40, 884 bytes) */
static void bs_m_8953f0(GM_CTX) {
    GM_FN(0x808953F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 192);
    R(28) = (0 + 0x80980000u);
    R(27) = (0 + 0x809A0000u);
    R(28) = (R(28) + -31360);
    R(29) = (0 + 0x80940000u);
    R(3) = (R(28) + 792);
    R(26) = ld32(base, (R(28) + 792));
    R(6) = (R(28) + 804);
    R(5) = (R(28) + 816);
    R(12) = ld32(base, (R(3) + 4));
    R(27) = (R(27) + -6992);
    R(11) = ld32(base, (R(3) + 8));
    R(29) = (R(29) + -22320);
    R(10) = ld32(base, (R(28) + 804));
    R(4) = (R(28) + 936);
    R(9) = ld32(base, (R(6) + 4));
    R(3) = (R(27) + 16);
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 816));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 132), R(26));
    st32(base, (f + 136), R(12));
    st32(base, (f + 140), R(11));
    st32(base, (f + 144), R(10));
    st32(base, (f + 148), R(9));
    st32(base, (f + 152), R(8));
    st32(base, (f + 156), R(7));
    st32(base, (f + 160), R(6));
    st32(base, (f + 164), R(0));
    GM_CALLV(0x8089547Cu, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(27) + 16);
    R(26) = ld32(base, (f + 156));
    R(30) = (R(30) + -30304);
    R(12) = ld32(base, (f + 160));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 164));
    R(4) = (R(31) + 22384);
    R(10) = ld32(base, (f + 144));
    R(5) = (R(27) + 0);
    R(9) = ld32(base, (f + 148));
    R(8) = ld32(base, (f + 152));
    R(7) = ld32(base, (f + 132));
    R(6) = ld32(base, (f + 136));
    R(0) = ld32(base, (f + 140));
    st32(base, (R(27) + 16), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808954E4u, 0x8076D820u, 0);
    R(3) = (R(28) + 828);
    R(6) = (R(28) + 840);
    R(5) = (R(28) + 852);
    R(26) = ld32(base, (R(28) + 828));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 964);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 80);
    R(10) = ld32(base, (R(28) + 840));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 852));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 96), R(26));
    st32(base, (f + 100), R(12));
    st32(base, (f + 104), R(11));
    st32(base, (f + 108), R(10));
    st32(base, (f + 112), R(9));
    st32(base, (f + 116), R(8));
    st32(base, (f + 120), R(7));
    st32(base, (f + 124), R(6));
    st32(base, (f + 128), R(0));
    GM_CALLV(0x80895544u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 80);
    R(26) = ld32(base, (f + 120));
    R(12) = ld32(base, (f + 124));
    R(4) = (R(31) + 22384);
    R(11) = ld32(base, (f + 128));
    R(5) = (R(27) + 64);
    R(10) = ld32(base, (f + 108));
    R(9) = ld32(base, (f + 112));
    R(8) = ld32(base, (f + 116));
    R(7) = ld32(base, (f + 96));
    R(6) = ld32(base, (f + 100));
    R(0) = ld32(base, (f + 104));
    st32(base, (R(27) + 80), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808955A0u, 0x8076D820u, 0);
    R(3) = (R(28) + 864);
    R(6) = (R(28) + 876);
    R(5) = (R(28) + 888);
    R(26) = ld32(base, (R(28) + 864));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 996);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 144);
    R(10) = ld32(base, (R(28) + 876));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 888));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 60), R(26));
    st32(base, (f + 64), R(12));
    st32(base, (f + 68), R(11));
    st32(base, (f + 72), R(10));
    st32(base, (f + 76), R(9));
    st32(base, (f + 80), R(8));
    st32(base, (f + 84), R(7));
    st32(base, (f + 88), R(6));
    st32(base, (f + 92), R(0));
    GM_CALLV(0x80895600u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 144);
    R(26) = ld32(base, (f + 84));
    R(12) = ld32(base, (f + 88));
    R(4) = (R(31) + 22384);
    R(11) = ld32(base, (f + 92));
    R(5) = (R(27) + 128);
    R(10) = ld32(base, (f + 72));
    R(9) = ld32(base, (f + 76));
    R(8) = ld32(base, (f + 80));
    R(7) = ld32(base, (f + 60));
    R(6) = ld32(base, (f + 64));
    R(0) = ld32(base, (f + 68));
    st32(base, (R(27) + 144), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089565Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 900);
    R(6) = (R(28) + 912);
    R(5) = (R(28) + 924);
    R(26) = ld32(base, (R(28) + 900));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1028);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 208);
    R(10) = ld32(base, (R(28) + 912));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 924));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 24), R(26));
    st32(base, (f + 28), R(12));
    st32(base, (f + 32), R(11));
    st32(base, (f + 36), R(10));
    st32(base, (f + 40), R(9));
    st32(base, (f + 44), R(8));
    st32(base, (f + 48), R(7));
    st32(base, (f + 52), R(6));
    st32(base, (f + 56), R(0));
    GM_CALLV(0x808956BCu, 0x8015F7C0u, 0);
    R(3) = (R(27) + 208);
    R(26) = ld32(base, (f + 48));
    R(12) = ld32(base, (f + 52));
    R(4) = (R(31) + 22384);
    R(11) = ld32(base, (f + 56));
    R(5) = (R(27) + 192);
    R(10) = ld32(base, (f + 36));
    R(9) = ld32(base, (f + 40));
    R(8) = ld32(base, (f + 44));
    R(7) = ld32(base, (f + 24));
    R(6) = ld32(base, (f + 28));
    R(0) = ld32(base, (f + 32));
    st32(base, (R(27) + 208), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80895718u, 0x8076D820u, 0);
    { uint32_t ea_ = (R(29) + 136); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(28) + 12);
    { uint32_t ea_ = (R(29) + 140); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(11) = (f + 192);
    { uint32_t ea_ = (R(29) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 12); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_1286D0 (fn_2_1286D0, 636 bytes) */
static void bs_m_895e80(GM_CTX) {
    GM_FN(0x80895E80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -30248);
    R(3) = (R(29) + 280);
    R(27) = ld32(base, (R(29) + 280));
    R(6) = (R(29) + 292);
    R(5) = (R(29) + 304);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -6736);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 392);
    R(10) = ld32(base, (R(29) + 292));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 304));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80895F04u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -29768);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 24832);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80895F6Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 316);
    R(6) = (R(29) + 328);
    R(5) = (R(29) + 340);
    R(27) = ld32(base, (R(29) + 316));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 424);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 328));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 340));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80895FCCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 24832);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80896028u, 0x8076D820u, 0);
    R(3) = (R(29) + 352);
    R(6) = (R(29) + 364);
    R(5) = (R(29) + 376);
    R(27) = ld32(base, (R(29) + 352));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 452);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 364));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 376));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80896088u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 24832);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808960E4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_1299D0 (fn_2_1299D0, 824 bytes) */
static void bs_m_897180(GM_CTX) {
    GM_FN(0x80897180); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -29712);
    R(3) = (R(29) + 352);
    R(27) = ld32(base, (R(29) + 352));
    R(6) = (R(29) + 364);
    R(5) = (R(29) + 376);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -6544);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 496);
    R(10) = ld32(base, (R(29) + 364));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 376));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80897204u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 140));
    R(30) = (R(30) + -29080);
    R(12) = ld32(base, (f + 144));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(31) + 29888);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089726Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 388);
    R(6) = (R(29) + 400);
    R(5) = (R(29) + 412);
    R(27) = ld32(base, (R(29) + 388));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 528);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 400));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 412));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808972CCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 29888);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80897328u, 0x8076D820u, 0);
    R(3) = (R(29) + 424);
    R(6) = (R(29) + 436);
    R(5) = (R(29) + 448);
    R(27) = ld32(base, (R(29) + 424));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 568);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 436));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 448));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80897388u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 29888);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808973E4u, 0x8076D820u, 0);
    R(3) = (R(29) + 460);
    R(6) = (R(29) + 472);
    R(5) = (R(29) + 484);
    R(27) = ld32(base, (R(29) + 460));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 600);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 472));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 484));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80897444u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 29888);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 192);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808974A0u, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_12A3C0 (fn_2_12A3C0, 636 bytes) */
static void bs_m_897b70(GM_CTX) {
    GM_FN(0x80897B70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -29024);
    R(3) = (R(29) + 280);
    R(27) = ld32(base, (R(29) + 280));
    R(6) = (R(29) + 292);
    R(5) = (R(29) + 304);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -6288);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 388);
    R(10) = ld32(base, (R(29) + 292));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 304));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80897BF4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -28524);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80890000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 32240);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80897C5Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 316);
    R(6) = (R(29) + 328);
    R(5) = (R(29) + 340);
    R(27) = ld32(base, (R(29) + 316));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 432);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 328));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 340));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80897CBCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 32240);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80897D18u, 0x8076D820u, 0);
    R(3) = (R(29) + 352);
    R(6) = (R(29) + 364);
    R(5) = (R(29) + 376);
    R(27) = ld32(base, (R(29) + 352));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 464);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 364));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 376));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80897D78u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 32240);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80897DD4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_12C550 (fn_2_12C550, 448 bytes) */
static void bs_m_899d00(GM_CTX) {
    GM_FN(0x80899D00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -26088);
    R(3) = (R(29) + 440);
    R(27) = ld32(base, (R(29) + 440));
    R(6) = (R(29) + 452);
    R(5) = (R(29) + 464);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -6096);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 512);
    R(10) = ld32(base, (R(29) + 452));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 464));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x80899D84u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + -25520);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -24896);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80899DECu, 0x8076D820u, 0);
    R(3) = (R(29) + 476);
    R(6) = (R(29) + 488);
    R(5) = (R(29) + 500);
    R(27) = ld32(base, (R(29) + 476));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 540);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 488));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 500));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x80899E4Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -24896);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80899EA8u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_12C890 (fn_2_12C890, 228 bytes) */
static void bs_m_89a040(GM_CTX) {
    GM_FN(0x8089A040); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1392);
    GM_CALLV(0x8089A05Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8089A108; }
    GM_CALLV(0x8089A06Cu, 0x80066FC0u, 0);
    R(3) = (0 + 0x80310000u);
    R(4) = (0 + 0x80080000u);
    R(3) = (R(3) + -26312);
    R(5) = (0 + 0x80080000u);
    st32(base, (R(30) + 96), R(3));
    R(3) = (R(30) + 1004);
    R(4) = (R(4) + -2144);
    R(5) = (R(5) + -2032);
    R(6) = (0 + 228);
    R(7) = (0 + 1);
    GM_CALLV(0x8089A098u, 0x802DC9A0u, 0);
    R(4) = (0 + 0x808A0000u);
    R(5) = (0 + 0x807D0000u);
    R(3) = (R(30) + 1232);
    R(6) = (0 + 16);
    R(4) = (R(4) + -24272);
    R(5) = (R(5) + 25392);
    R(7) = (0 + 1);
    GM_CALLV(0x8089A0B8u, 0x802DC9A0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(30) + 1248);
    R(4) = (R(4) + -25328);
    st32(base, (R(30) + 96), R(4));
    GM_CALLV(0x8089A0CCu, 0x80069020u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 1276), R(31));
    R(3) = (R(30) + 1280);
    GM_CALLV(0x8089A0DCu, 0x80169CD0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27176);
    st32(base, (R(30) + 1344), R(3));
    R(3) = (R(30) + 1356);
    st32(base, (R(30) + 1348), R(31));
    st32(base, (R(30) + 1352), R(31));
    GM_CALLV(0x8089A0F8u, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27272);
    st32(base, (R(30) + 1344), R(3));
    st32(base, (R(30) + 1384), R(31));
L_8089A108:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_12C980 (fn_2_12C980, 4 bytes) */
static void bs_m_89a130(GM_CTX) {

}

/* fn_2_12C990 (fn_2_12C990, 300 bytes) */
static void bs_m_89a140(GM_CTX) {
    GM_FN(0x8089A140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(30) = R(4) |R(4);
    R(4) = (0 + -1);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1248);
    R(5) = ld32(base, (R(5) + 31816));
    GM_CALLV(0x8089A17Cu, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (0 + 0x80980000u);
    R(3) = ld32(base, (R(3) + -24520));
    R(31) = (0 + 0x80980000u);
    R(5) = (R(5) + -25380);
    R(4) = (R(31) + -25348);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8089A19Cu, 0x800DF180u, 0);
    R(4) = (0 + 0x80940000u);
    st32(base, (R(29) + 1276), R(3));
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = (R(29) + 1276);
    R(4) = (R(4) + -21616);
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8089A1B8u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 1280);
    R(4) = (f + 16);
    R(5) = (R(29) + 1248);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8089A1DCu, 0x80169D90u, 0);
    R(3) = (R(29) + 1280);
    GM_CALLV(0x8089A1E4u, 0x80064BF0u, 0);
    R(3) = (R(29) + 1276);
    R(4) = (R(31) + -25348);
    GM_CALLV(0x8089A1F0u, 0x8023A270u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1344);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(29) + 1248);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x8089A218u, 0x80167420u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(29) + 1344);
    R(4) = (R(29) + 1280);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x8089A234u, 0x80167800u, 0);
    R(4) = (0 + 0x80940000u);
    R(3) = (R(29) + 1280);
    { uint32_t ea_ = (R(4) + -21604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1344);
    GM_CALLV(0x8089A248u, 0x80169F80u, 0);
    R(3) = (R(29) + 1248);
    GM_CALLV(0x8089A250u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_12CAC0 (fn_2_12CAC0, 128 bytes) */
static void bs_m_89a270(GM_CTX) {
    GM_FN(0x8089A270); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(3) + 124);
    GM_CALLV(0x8089A298u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (R(31) + 260));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x8089A2ACu, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1280);
    R(4) = (R(31) + 124);
    GM_CALLV(0x8089A2B8u, 0x8016A170u, 0);
    R(3) = (R(31) + 1280);
    R(4) = (R(31) + 220);
    GM_CALLV(0x8089A2C4u, 0x8016A150u, 0);
    R(12) = ld32(base, (R(31) + 1280));
    R(3) = (R(31) + 1280);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8089A2D8u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_12CB40 (fn_2_12CB40, 124 bytes) */
static void bs_m_89a2f0(GM_CTX) {
    GM_FN(0x8089A2F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -21576); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
    R(31) = rotl32(R(0), 24) & 0x3u;
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if ((CR_BIT(ctx, 0))) { goto L_8089A328; }
    R(31) = (0 + 2);
L_8089A328:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8089A334u, 0x8089A140u, 0);
    R(4) = (0 + 0x80940000u);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(4) = (R(4) + -21600);
    { uint32_t ea_ = R(4) + R(0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); R(4) = ea_; }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(4) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8089A350u, 0x800620F0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_12CBC0 (fn_2_12CBC0, 16 bytes) */
static void bs_m_89a370(GM_CTX) {
    { uint32_t ea_ = R(3) + 1344; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_12CBD0 (fn_2_12CBD0, 192 bytes) */
static void bs_m_89a380(GM_CTX) {
    GM_FN(0x8089A380); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8089A424; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1344);
    GM_CALLV(0x8089A3B0u, 0x801676A0u, 0);
    R(3) = (R(30) + 1280);
    R(4) = (0 + -1);
    GM_CALLV(0x8089A3BCu, 0x80169D20u, 0);
    R(3) = (R(30) + 1248);
    R(4) = (0 + -1);
    GM_CALLV(0x8089A3C8u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089A414; }
    R(4) = (0 + 0x807D0000u);
    R(3) = (R(30) + 1232);
    R(4) = (R(4) + 25392);
    R(5) = (0 + 16);
    R(6) = (0 + 1);
    GM_CALLV(0x8089A3E8u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80080000u);
    R(3) = (R(30) + 1004);
    R(4) = (R(4) + -2032);
    R(5) = (0 + 228);
    R(6) = (0 + 1);
    GM_CALLV(0x8089A400u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089A414; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x8089A414u, 0x800671B0u, 0);
L_8089A414:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8089A424; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8089A424u, 0x80162920u, 0);
L_8089A424:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_12D0A0 (fn_2_12D0A0, 176 bytes) */
static void bs_m_89a850(GM_CTX) {
    GM_FN(0x8089A850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1296);
    GM_CALLV(0x8089A868u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8089A8E8; }
    GM_CALLV(0x8089A878u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80310000u);
    R(4) = (0 + 0x80080000u);
    R(3) = (R(3) + -26312);
    R(5) = (0 + 0x80080000u);
    st32(base, (R(31) + 96), R(3));
    R(3) = (R(31) + 1004);
    R(4) = (R(4) + -2144);
    R(5) = (R(5) + -2032);
    R(6) = (0 + 228);
    R(7) = (0 + 1);
    GM_CALLV(0x8089A8A4u, 0x802DC9A0u, 0);
    R(4) = (0 + 0x808A0000u);
    R(5) = (0 + 0x807D0000u);
    R(3) = (R(31) + 1232);
    R(6) = (0 + 16);
    R(4) = (R(4) + -24272);
    R(5) = (R(5) + 25392);
    R(7) = (0 + 1);
    GM_CALLV(0x8089A8C4u, 0x802DC9A0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(31) + 1248);
    R(4) = (R(4) + -24712);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x8089A8D8u, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1276), R(0));
    R(3) = (R(31) + 1280);
    GM_CALLV(0x8089A8E8u, 0x8016A2F0u, 0);
L_8089A8E8:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_12D150 (fn_2_12D150, 188 bytes) */
static void bs_m_89a900(GM_CTX) {
    GM_FN(0x8089A900); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = R(4) |R(4);
    R(4) = (0 + -1);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 1248);
    R(5) = ld32(base, (R(5) + 31816));
    GM_CALLV(0x8089A938u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (0 + 0x80980000u);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (0 + 0x80980000u);
    R(5) = (R(5) + -24748);
    R(4) = (R(4) + -24724);
    R(3) = (R(3) + 4);
    GM_CALLV(0x8089A958u, 0x800DF180u, 0);
    R(4) = (0 + 0x80940000u);
    st32(base, (R(30) + 1276), R(3));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = (R(30) + 1276);
    R(4) = (R(4) + -21536);
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8089A974u, 0x80239E30u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1280);
    R(4) = (f + 8);
    R(5) = (R(30) + 1248);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x8089A994u, 0x8016A3A0u, 0);
    R(3) = (R(30) + 1280);
    GM_CALLV(0x8089A99Cu, 0x80064BF0u, 0);
    R(3) = (R(30) + 1248);
    GM_CALLV(0x8089A9A4u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_12D210 (fn_2_12D210, 128 bytes) */
static void bs_m_89a9c0(GM_CTX) {
    GM_FN(0x8089A9C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(3) + 124);
    GM_CALLV(0x8089A9E8u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (R(31) + 260));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x8089A9FCu, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1280);
    R(4) = (R(31) + 124);
    GM_CALLV(0x8089AA08u, 0x8016A170u, 0);
    R(3) = (R(31) + 1280);
    R(4) = (R(31) + 220);
    GM_CALLV(0x8089AA14u, 0x8016A150u, 0);
    R(12) = ld32(base, (R(31) + 1280));
    R(3) = (R(31) + 1280);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8089AA28u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_12D290 (fn_2_12D290, 160 bytes) */
static void bs_m_89aa40(GM_CTX) {
    GM_FN(0x8089AA40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089AA78; }
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -25272));
    GM_CALLV(0x8089AA70u, 0x80068D70u, 0);
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    goto L_8089AA88;
L_8089AA78:;
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -25272));
    GM_CALLV(0x8089AA84u, 0x80068CE0u, 0);
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
L_8089AA88:;
    R(0) = ld32(base, (R(30) + 4));
    R(31) = rotl32(R(0), 24) & 0x1u;
    cr_cmp_u(ctx, 0, R(31), 0x2u);
    if ((CR_BIT(ctx, 0))) { goto L_8089AA9C; }
    R(31) = (0 + 1);
L_8089AA9C:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8089AAA8u, 0x8089A900u, 0);
    R(4) = (0 + 0x80940000u);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(4) = (R(4) + -21528);
    { uint32_t ea_ = R(4) + R(0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); R(4) = ea_; }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(4) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8089AAC4u, 0x800620F0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_12D330 (fn_2_12D330, 180 bytes) */
static void bs_m_89aae0(GM_CTX) {
    GM_FN(0x8089AAE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8089AB78; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1280);
    GM_CALLV(0x8089AB10u, 0x8016A340u, 0);
    R(3) = (R(30) + 1248);
    R(4) = (0 + -1);
    GM_CALLV(0x8089AB1Cu, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089AB68; }
    R(4) = (0 + 0x807D0000u);
    R(3) = (R(30) + 1232);
    R(4) = (R(4) + 25392);
    R(5) = (0 + 16);
    R(6) = (0 + 1);
    GM_CALLV(0x8089AB3Cu, 0x802DCA98u, 0);
    R(4) = (0 + 0x80080000u);
    R(3) = (R(30) + 1004);
    R(4) = (R(4) + -2032);
    R(5) = (0 + 228);
    R(6) = (0 + 1);
    GM_CALLV(0x8089AB54u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089AB68; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x8089AB68u, 0x800671B0u, 0);
L_8089AB68:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8089AB78; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8089AB78u, 0x80162920u, 0);
L_8089AB78:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_12D850 (fn_2_12D850, 268 bytes) */
static void bs_m_89b000(GM_CTX) {
    GM_FN(0x8089B000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -24448);
    R(3) = (R(7) + 264);
    R(6) = (R(7) + 276);
    R(5) = (R(7) + 288);
    R(4) = (R(7) + 300);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 264));
    R(10) = ld32(base, (R(7) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -5952);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 288));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8089B084u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -5952);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -24116);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -20208);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -5968);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -5952), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089B0F0u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_12ED30 (fn_2_12ED30, 636 bytes) */
static void bs_m_89c4e0(GM_CTX) {
    GM_FN(0x8089C4E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -24064);
    R(3) = (R(29) + 400);
    R(27) = ld32(base, (R(29) + 400));
    R(6) = (R(29) + 412);
    R(5) = (R(29) + 424);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -5904);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 508);
    R(10) = ld32(base, (R(29) + 412));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 424));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8089C564u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -23440);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -14496);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089C5CCu, 0x8076D820u, 0);
    R(3) = (R(29) + 436);
    R(6) = (R(29) + 448);
    R(5) = (R(29) + 460);
    R(27) = ld32(base, (R(29) + 436));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 544);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 448));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 460));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8089C62Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -14496);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089C688u, 0x8076D820u, 0);
    R(3) = (R(29) + 472);
    R(6) = (R(29) + 484);
    R(5) = (R(29) + 496);
    R(27) = ld32(base, (R(29) + 472));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 580);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 484));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 496));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8089C6E8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -14496);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089C744u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_1305D0 (fn_2_1305D0, 636 bytes) */
static void bs_m_89dd80(GM_CTX) {
    GM_FN(0x8089DD80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -23384);
    R(3) = (R(29) + 296);
    R(27) = ld32(base, (R(29) + 296));
    R(6) = (R(29) + 308);
    R(5) = (R(29) + 320);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -5712);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 404);
    R(10) = ld32(base, (R(29) + 308));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 320));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8089DE04u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -22896);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -8192);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089DE6Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 332);
    R(6) = (R(29) + 344);
    R(5) = (R(29) + 356);
    R(27) = ld32(base, (R(29) + 332));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 432);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 344));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 356));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8089DECCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -8192);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089DF28u, 0x8076D820u, 0);
    R(3) = (R(29) + 368);
    R(6) = (R(29) + 380);
    R(5) = (R(29) + 392);
    R(27) = ld32(base, (R(29) + 368));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 460);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 380));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 392));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8089DF88u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -8192);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089DFE4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_1322B0 (fn_2_1322B0, 636 bytes) */
static void bs_m_89fa60(GM_CTX) {
    GM_FN(0x8089FA60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -22840);
    R(3) = (R(29) + 464);
    R(27) = ld32(base, (R(29) + 464));
    R(6) = (R(29) + 476);
    R(5) = (R(29) + 488);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -5256);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 572);
    R(10) = ld32(base, (R(29) + 476));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 488));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8089FAE4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -22132);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -800);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089FB4Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 500);
    R(6) = (R(29) + 512);
    R(5) = (R(29) + 524);
    R(27) = ld32(base, (R(29) + 500));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 616);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 512));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 524));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8089FBACu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -800);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089FC08u, 0x8076D820u, 0);
    R(3) = (R(29) + 536);
    R(6) = (R(29) + 548);
    R(5) = (R(29) + 560);
    R(27) = ld32(base, (R(29) + 536));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 660);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 548));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 560));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x8089FC68u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -800);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8089FCC4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_132DE0 (fn_2_132DE0, 824 bytes) */
static void bs_m_8a0590(GM_CTX) {
    GM_FN(0x808A0590); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -22080);
    R(3) = (R(29) + 240);
    R(27) = ld32(base, (R(29) + 240));
    R(6) = (R(29) + 252);
    R(5) = (R(29) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -5064);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 384);
    R(10) = ld32(base, (R(29) + 252));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808A0614u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 140));
    R(30) = (R(30) + -21488);
    R(12) = ld32(base, (f + 144));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(31) + 2256);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A067Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 276);
    R(6) = (R(29) + 288);
    R(5) = (R(29) + 300);
    R(27) = ld32(base, (R(29) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 436);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808A06DCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 2256);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A0738u, 0x8076D820u, 0);
    R(3) = (R(29) + 312);
    R(6) = (R(29) + 324);
    R(5) = (R(29) + 336);
    R(27) = ld32(base, (R(29) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 488);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 336));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808A0798u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 2256);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A07F4u, 0x8076D820u, 0);
    R(3) = (R(29) + 348);
    R(6) = (R(29) + 360);
    R(5) = (R(29) + 372);
    R(27) = ld32(base, (R(29) + 348));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 540);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 360));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 372));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A0854u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 2256);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 192);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A08B0u, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_1332A0 (fn_2_1332A0, 132 bytes) */
static void bs_m_8a0a50(GM_CTX) {
    GM_FN(0x808A0A50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1632);
    GM_CALLV(0x808A0A68u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808A0ABC; }
    GM_CALLV(0x808A0A78u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80980000u);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(3) + -21320);
    st32(base, (R(31) + 96), R(3));
    R(4) = (R(4) + -21096);
    st32(base, (R(31) + 976), R(4));
    R(3) = (R(31) + 984);
    st32(base, (R(31) + 980), R(31));
    GM_CALLV(0x808A0A9Cu, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1012), R(0));
    R(3) = (R(31) + 1016);
    GM_CALLV(0x808A0AACu, 0x80169CD0u, 0);
    R(3) = (R(31) + 1080);
    GM_CALLV(0x808A0AB4u, 0x8007F7A0u, 0);
    R(3) = (R(31) + 1308);
    GM_CALLV(0x808A0ABCu, 0x8007F7A0u, 0);
L_808A0ABC:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_133370 (fn_2_133370, 596 bytes) */
static void bs_m_8a0b20(GM_CTX) {
    GM_FN(0x808A0B20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -20904);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(9) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 1536); stfs(base, ea_, ctx->f[0].d); }
    R(4) = rotl32(R(9), 16) & 0xFu;
    R(7) = rotl32(R(9), 28) & 0xFu;
    R(0) = (R(4) + 1);
    R(8) = R(9) & 0xFu;
    R(5) = ((int32_t)R(0) * 30);
    R(4) = (R(31) + 32);
    R(0) = rotl32(R(9), 29) & 0x1Eu;
    st32(base, (R(3) + 1588), R(7));
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(6) = rotl32(R(9), 24) & 0xFu;
    R(4) = rotl32(R(9), 20) & 0xFu;
    cr_cmp_u(ctx, 0, R(7), 0x1u);
    st32(base, (R(3) + 1584), R(8));
    st32(base, (R(3) + 1592), R(6));
    st32(base, (R(3) + 1600), R(4));
    st32(base, (R(3) + 1608), R(5));
    st8(base, (R(3) + 840), R(8));
    { uint32_t ea_ = (R(3) + 1540); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1544); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1568); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1572); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1576); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1580); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(3) + 260), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808A0BC4; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[0].d); }
L_808A0BC4:;
    R(5) = ld32(base, (R(3) + 1588));
    R(4) = (R(31) + 24);
    R(0) = ld32(base, (R(3) + 1584));
    R(29) = (0 + 0);
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(31) + 36); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(0) = R(5) + R(0);
    { uint32_t ea_ = (R(31) + 44); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(4) = R(30) |R(30);
    st16(base, (R(3) + 1604), R(0));
    R(5) = (f + 48);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(8) = (f + 8);
    { uint32_t ea_ = (R(31) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (0 + 3);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 64), R(29));
    st32(base, (f + 68), R(29));
    st32(base, (f + 72), R(29));
    R(7) = ld8(base, (R(3) + 911));
    R(3) = (R(3) + 1080);
    GM_CALLV(0x808A0C40u, 0x8007FB10u, 0);
    R(3) = (R(30) + 1080);
    GM_CALLV(0x808A0C48u, 0x8007F900u, 0);
    { uint32_t ea_ = (R(31) + 44); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(30) + 1308);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (f + 20);
    { uint32_t ea_ = (R(31) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(8) = (f + 8);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    R(6) = (0 + 1);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 36), R(29));
    st32(base, (f + 40), R(29));
    st32(base, (f + 44), R(29));
    R(7) = ld8(base, (R(30) + 911));
    GM_CALLV(0x808A0C90u, 0x8007FB10u, 0);
    R(0) = ld32(base, (R(30) + 1588));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_808A0CC8; }
    R(3) = (int16_t)ld16(base, (R(30) + 1604));
    { uint32_t ea_ = (R(31) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 0x10000u);
    { uint32_t ea_ = (R(31) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (R(3) + -32768);
    { uint32_t ea_ = (R(30) + 208); stfs(base, ea_, ctx->f[1].d); }
    R(0) = -(int32_t)R(0);
    { uint32_t ea_ = (R(30) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 216); stfs(base, ea_, ctx->f[1].d); }
    st16(base, (R(30) + 1606), R(0));
    goto L_808A0CE8;
L_808A0CC8:;
    R(0) = (int16_t)ld16(base, (R(30) + 1604));
    { uint32_t ea_ = (R(31) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = -(int32_t)R(0);
    { uint32_t ea_ = (R(30) + 208); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 216); stfs(base, ea_, ctx->f[1].d); }
    st16(base, (R(30) + 1606), R(0));
L_808A0CE8:;
    R(3) = (R(30) + 1308);
    R(4) = (R(30) + 1606);
    GM_CALLV(0x808A0CF4u, 0x8007FD80u, 0);
    R(3) = (R(30) + 1308);
    GM_CALLV(0x808A0CFCu, 0x8007F900u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808A0D04u, 0x808A10D0u, 0);
    R(0) = ld32(base, (R(30) + 1592));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A0D30; }
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -4792);
    ctx->ctr = R(12);
    GM_CALLV(0x808A0D2Cu, ctx->ctr, 0);
    goto L_808A0D54;
L_808A0D30:;
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -4728);
    ctx->ctr = R(12);
    GM_CALLV(0x808A0D4Cu, ctx->ctr, 0);
    R(0) = (0 + 0);
    st32(base, (R(30) + 1596), R(0));
L_808A0D54:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1335D0 (fn_2_1335D0, 108 bytes) */
static void bs_m_8a0d80(GM_CTX) {
    GM_FN(0x808A0D80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x808A0DA8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808A0DB0u, 0x808A0E60u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808A0DB8u, 0x808A1600u, 0);
    R(3) = (R(31) + 1080);
    GM_CALLV(0x808A0DC0u, 0x8007FDA0u, 0);
    R(3) = (R(31) + 1308);
    GM_CALLV(0x808A0DC8u, 0x8007FDA0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808A0DD4u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_133640 (fn_2_133640, 48 bytes) */
static void bs_m_8a0df0(GM_CTX) {
    GM_FN(0x808A0DF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1016; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808A0E0Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_133670 (fn_2_133670, 60 bytes) */
static void bs_m_8a0e20(GM_CTX) {
    GM_FN(0x808A0E20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1080);
    GM_CALLV(0x808A0E3Cu, 0x8007F950u, 0);
    R(3) = (R(31) + 1308);
    GM_CALLV(0x808A0E44u, 0x8007F950u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1336B0 (fn_2_1336B0, 304 bytes) */
static void bs_m_8a0e60(GM_CTX) {
    GM_FN(0x808A0E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 20);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 20), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 22), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 28);
    st16(base, (f + 24), R(0));
    GM_CALLV(0x808A0EB4u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808A0EC8u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x808A0EDCu, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x808A0EF0u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x808A0F04u, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1016);
    R(4) = (R(31) + 124);
    GM_CALLV(0x808A0F10u, 0x8016A170u, 0);
    R(3) = (R(31) + 1016);
    R(4) = (R(31) + 220);
    GM_CALLV(0x808A0F1Cu, 0x8016A150u, 0);
    R(3) = (R(31) + 1016);
    R(4) = (0 + 0);
    GM_CALLV(0x808A0F28u, 0x8016A1A0u, 0);
    R(3) = (R(31) + 1016);
    R(5) = (f + 88);
    R(4) = (0 + 3);
    GM_CALLV(0x808A0F38u, 0x80168180u, 0);
    R(3) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -20836); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 40);
    { uint32_t ea_ = (R(4) + -20852); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x808A0F54u, 0x801C0BD0u, 0);
    R(3) = (f + 88);
    R(4) = (f + 40);
    R(5) = R(3) |R(3);
    GM_CALLV(0x808A0F64u, 0x801C0540u, 0);
    { uint32_t ea_ = (f + 132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 100); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1548); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 1552); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 1556); stfs(base, ea_, ctx->f[2].d); }
    R(0) = lr;
}

/* fn_2_1337E0 (fn_2_1337E0, 312 bytes) */
static void bs_m_8a0f90(GM_CTX) {
    GM_FN(0x808A0F90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(5) |R(5);
    R(28) = R(3) |R(3);
    R(3) = R(6) |R(6);
    GM_CALLV(0x808A0FC4u, 0x8023B300u, 0);
    R(30) = ld32(base, (R(3) + 8));
    R(31) = R(3) |R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A0FDC; }
    R(3) = R(3) + R(30);
    goto L_808A0FE0;
L_808A0FDC:;
    R(3) = (0 + 0);
L_808A0FE0:;
    R(4) = (0 + 0x80980000u);
    R(4) = (R(4) + -21420);
    GM_CALLV(0x808A0FECu, 0x802E1AB4u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A104C; }
    R(3) = ld32(base, (R(28) + 4));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 32), R(0));
    R(4) = (0 + 0x80940000u);
    R(0) = (int16_t)ld16(base, (R(3) + 1604));
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(4) + -20824); ctx->f[1].u = ld64(base, ea_); }
    R(4) = (f + 20);
    R(0) = -(int32_t)R(0);
    R(0) = ((int32_t)R(0) * 90);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x3FFFu) != 0; R(0) = (v_ >> 14); }
    { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = t_; ctx->xer_ca = (t_ >> 32); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 36), R(0));
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d - ctx->f[1].d);
    GM_CALLV(0x808A1038u, 0x80241710u, 0);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(29) |R(29);
    R(4) = (f + 20);
    GM_CALLV(0x808A1048u, 0x80241AA0u, 0);
    goto L_808A10A0;
L_808A104C:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A105C; }
    R(3) = R(31) + R(30);
    goto L_808A1060;
L_808A105C:;
    R(3) = (0 + 0);
L_808A1060:;
    R(4) = (0 + 0x80980000u);
    R(4) = (R(4) + -21400);
    GM_CALLV(0x808A106Cu, 0x802E1AB4u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A10A0; }
    R(5) = ld32(base, (R(28) + 4));
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -20868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(5) + 1540); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(5) + 1536); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808A10A0u, 0x80241A00u, 0);
L_808A10A0:;
    R(0) = lr;
}

/* fn_2_133920 (fn_2_133920, 184 bytes) */
static void bs_m_8a10d0(GM_CTX) {
    GM_FN(0x808A10D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 984);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x808A1104u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (0 + 0x80980000u);
    R(3) = ld32(base, (R(3) + -24520));
    R(31) = (0 + 0x80980000u);
    R(5) = (R(5) + -21376);
    R(4) = (R(31) + -21352);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808A1124u, 0x800DF180u, 0);
    st32(base, (R(30) + 1012), R(3));
    R(3) = (R(30) + 1012);
    R(4) = (R(31) + -21352);
    GM_CALLV(0x808A1134u, 0x80239E30u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1016);
    R(4) = (f + 8);
    R(5) = (R(30) + 984);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x808A1154u, 0x80169D90u, 0);
    R(3) = (R(30) + 1016);
    GM_CALLV(0x808A115Cu, 0x80064BF0u, 0);
    R(3) = (R(30) + 1016);
    R(4) = (R(30) + 976);
    GM_CALLV(0x808A1168u, 0x8016A000u, 0);
    R(3) = (R(30) + 984);
    GM_CALLV(0x808A1170u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_133B10 (fn_2_133B10, 340 bytes) */
static void bs_m_8a12c0(GM_CTX) {
    GM_FN(0x808A12C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -20904);
    R(4) = (R(31) + 104);
    { uint32_t ea_ = (R(31) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (R(31) + 88);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    R(6) = ld32(base, (R(3) + 1588));
    R(0) = ld8(base, (R(3) + 840));
    R(6) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(0) = R(6) + R(0);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(3) + 1600));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1354; }
    R(7) = (0 + 1);
L_808A1354:;
    R(3) = ld32(base, (R(30) + 1588));
    R(5) = rotl32(R(7), 6) & 0xFFFFFFC0u;
    R(0) = ld8(base, (R(30) + 840));
    R(8) = R(5) | 0x30000000u;
    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = (R(31) + 144);
    R(0) = R(3) + R(0);
    R(5) = (f + 28);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (0 + 133);
    R(0) = ld32(base, (R(4) + R(0)));
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(4) = R(8) |R(0);
    GM_CALLV(0x808A1394u, 0x80064610u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 8);
    R(29) = ld32(base, (R(4) + -25248));
    R(4) = (f + 28);
    GM_CALLV(0x808A13A8u, 0x8006A4B0u, 0);
    R(3) = R(29) |R(29);
    R(5) = (f + 8);
    R(4) = (0 + 674);
    R(6) = (0 + 0);
    GM_CALLV(0x808A13BCu, 0x80198C30u, 0);
    { uint32_t ea_ = (R(30) + 1552); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80980000u);
    { uint32_t ea_ = (R(30) + 1548); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(3) + -21336);
    { uint32_t ea_ = (R(31) + 136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (f + 16);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808A13F0u, 0x8016C890u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808A13F8u, 0x808A1550u, 0);
    R(0) = lr;
}

/* fn_2_133C70 (fn_2_133C70, 136 bytes) */
static void bs_m_8a1420(GM_CTX) {
    R(5) = (0 + 0x80430000u);
    R(4) = (0 + 0x80940000u);
    R(5) = ld32(base, (R(5) + -25088));
    R(6) = (0 + 0);
    { uint32_t ea_ = (R(4) + -20864); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 56); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 64); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(5) + 60); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d + ctx->f[4].d);
    { uint32_t ea_ = (R(5) + 68); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[6].d, ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d - ctx->f[3].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A1498; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A1498; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[5].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A1498; }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A1498; }
    R(6) = (0 + 1);
L_808A1498:;
    R(0) = -(int32_t)R(6);
    R(0) = R(0) |R(6);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* fn_2_133D00 (fn_2_133D00, 156 bytes) */
static void bs_m_8a14b0(GM_CTX) {
    GM_FN(0x808A14B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 1596));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A14D8; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 1596), R(0));
L_808A14D8:;
    R(0) = ld32(base, (R(3) + 1596));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1538; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x808A14ECu, 0x808A1420u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A1538; }
    R(0) = ld32(base, (R(31) + 1600));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1514; }
    R(0) = (0 + 180);
    st32(base, (R(31) + 1596), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x808A1510u, 0x808A1190u, 0);
    goto L_808A1538;
L_808A1514:;
    R(0) = ld32(base, (R(31) + 1608));
    R(3) = (0 + 0x80430000u);
    st32(base, (R(31) + 1596), R(0));
    R(3) = ld32(base, (R(3) + -24816));
    R(0) = ld32(base, (R(3) + 332));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if ((!CR_BIT(ctx, 0))) { goto L_808A1538; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x808A1538u, 0x808A12C0u, 0);
L_808A1538:;
    R(0) = lr;
}

/* fn_2_133DA0 (fn_2_133DA0, 68 bytes) */
static void bs_m_8a1550(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + -20868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    st32(base, (R(3) + 1612), R(4));
    st8(base, (R(3) + 1629), R(0));
    st32(base, (R(3) + 1616), R(0));
    st8(base, (R(3) + 1628), R(0));
    { uint32_t ea_ = (R(3) + 1560); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1564); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 1620), R(0));
    st32(base, (R(3) + 1624), R(0));
    { uint32_t ea_ = (R(3) + 1568); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1572); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1576); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1580); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_133DF0 (fn_2_133DF0, 88 bytes) */
static void bs_m_8a15a0(GM_CTX) {
    R(0) = ld8(base, (R(3) + 1628));
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(4) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A15D0; }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A15F0; }
    ctx->f[3].u = ctx->f[1].u;
    R(3) = (0 + 1);
    goto L_808A15F0;
L_808A15D0:;
    R(5) = (0 + 0x80940000u);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[2].d);
    { uint32_t ea_ = (R(5) + -20868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808A15F0; }
    ctx->f[3].u = ctx->f[0].u;
    R(3) = (0 + 1);
L_808A15F0:;
    { uint32_t ea_ = (R(4) + 0); stfs(base, ea_, ctx->f[3].d); }
}

/* fn_2_133E50 (fn_2_133E50, 428 bytes) */
static void bs_m_8a1600(GM_CTX) {
    GM_FN(0x808A1600); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -20904);
    R(0) = ld32(base, (R(3) + 1612));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A1790; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_808A16E4; }
    R(0) = ld32(base, (R(3) + 1624));
    R(29) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1670; }
    { uint32_t ea_ = (R(30) + 160); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(3) + 1564);
    { uint32_t ea_ = (R(30) + 164); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x808A1658u, 0x808A15A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A1674; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 1624), R(0));
    R(29) = (0 + 1);
    goto L_808A1674;
L_808A1670:;
    R(29) = (0 + 1);
L_808A1674:;
    R(0) = ld32(base, (R(31) + 1620));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A16AC; }
    { uint32_t ea_ = (R(30) + 168); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(31) + 1560);
    GM_CALLV(0x808A1694u, 0x808A15A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808A16B0; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 1620), R(0));
    R(29) = (R(29) + 1);
    goto L_808A16B0;
L_808A16AC:;
    R(29) = (R(29) + 1);
L_808A16B0:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1750; }
    R(0) = ld8(base, (R(31) + 1628));
    R(3) = (0 + 0);
    st32(base, (R(31) + 1620), R(3));
    R(0) = R(0) ^ 0x1u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st32(base, (R(31) + 1624), R(3));
    st8(base, (R(31) + 1628), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808A1750; }
    R(0) = (0 + 2);
    st32(base, (R(31) + 1612), R(0));
    goto L_808A1750;
L_808A16E4:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1750; }
    R(0) = ld8(base, (R(3) + 1628));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808A1714; }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = R(0) ^ 0x1u;
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1564); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 1560); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 1628), R(0));
    goto L_808A1750;
L_808A1714:;
    R(4) = ld32(base, (R(3) + 1616));
    R(5) = R(0) ^ 0x1u;
    { uint32_t ea_ = (R(30) + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (R(4) + 1);
    { uint32_t ea_ = (R(3) + 1564); stfs(base, ea_, ctx->f[0].d); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    { uint32_t ea_ = (R(3) + 1560); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 1628), R(5));
    st32(base, (R(3) + 1616), R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808A1750; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 1612), R(0));
    { uint32_t ea_ = (R(3) + 1536); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1540); stfs(base, ea_, ctx->f[0].d); }
    goto L_808A1790;
L_808A1750:;
    R(0) = ld8(base, (R(31) + 1629));
    { uint32_t ea_ = (R(31) + 1560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(31) + 1536); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) + R(0);
    { uint32_t ea_ = (R(31) + 1564); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1568); stfs(base, ea_, ctx->f[0].d); }
    R(4) = ld8(base, (R(31) + 1629));
    R(3) = (R(4) + -2);
    R(0) = (R(4) + 1);
    R(3) = rotl32(R(3), 2) & 0xCu;
    R(3) = R(31) + R(3);
    R(0) = R(0) & 0x3u;
    { uint32_t ea_ = (R(3) + 1568); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1540); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(31) + 1629), R(0));
L_808A1790:;
    R(0) = lr;
}

/* fn_2_134000 (fn_2_134000, 12 bytes) */
static void bs_m_8a17b0(GM_CTX) {
    R(0) = (0 + 4);
    st32(base, (R(3) + 1596), R(0));
}

/* fn_2_134020 (fn_2_134020, 4 bytes) */
static void bs_m_8a17d0(GM_CTX) {
    GM_TAIL(0x808A14B0u, 0); return;
}

/* fn_2_1342E0 (fn_2_1342E0, 140 bytes) */
static void bs_m_8a1a90(GM_CTX) {
    GM_FN(0x808A1A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808A1B00; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1308);
    GM_CALLV(0x808A1AC0u, 0x8007F810u, 0);
    R(3) = (R(30) + 1080);
    R(4) = (0 + -1);
    GM_CALLV(0x808A1ACCu, 0x8007F810u, 0);
    R(3) = (R(30) + 1016);
    R(4) = (0 + -1);
    GM_CALLV(0x808A1AD8u, 0x80169D20u, 0);
    R(3) = (R(30) + 984);
    R(4) = (0 + -1);
    GM_CALLV(0x808A1AE4u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x808A1AF0u, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808A1B00; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808A1B00u, 0x80162920u, 0);
L_808A1B00:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_134370 (fn_2_134370, 824 bytes) */
static void bs_m_8a1b20(GM_CTX) {
    GM_FN(0x808A1B20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -21432);
    R(3) = (R(29) + 384);
    R(27) = ld32(base, (R(29) + 384));
    R(6) = (R(29) + 396);
    R(5) = (R(29) + 408);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -4808);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 528);
    R(10) = ld32(base, (R(29) + 396));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 408));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808A1BA4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 140));
    R(30) = (R(30) + -20748);
    R(12) = ld32(base, (f + 144));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(31) + 7776);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A1C0Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 420);
    R(6) = (R(29) + 432);
    R(5) = (R(29) + 444);
    R(27) = ld32(base, (R(29) + 420));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 560);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 432));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 444));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808A1C6Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 7776);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A1CC8u, 0x8076D820u, 0);
    R(3) = (R(29) + 456);
    R(6) = (R(29) + 468);
    R(5) = (R(29) + 480);
    R(27) = ld32(base, (R(29) + 456));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 600);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 468));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 480));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808A1D28u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 7776);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A1D84u, 0x8076D820u, 0);
    R(3) = (R(29) + 492);
    R(6) = (R(29) + 504);
    R(5) = (R(29) + 516);
    R(27) = ld32(base, (R(29) + 492));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 640);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 504));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 516));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A1DE4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 7776);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 192);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A1E40u, 0x8076D820u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}

/* fn_2_134F10 (fn_2_134F10, 268 bytes) */
static void bs_m_8a26c0(GM_CTX) {
    GM_FN(0x808A26C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -20696);
    R(3) = (R(7) + 320);
    R(6) = (R(7) + 332);
    R(5) = (R(7) + 344);
    R(4) = (R(7) + 356);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 320));
    R(10) = ld32(base, (R(7) + 332));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -4536);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 344));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A2744u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -4536);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -20312);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 10192);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -4552);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -4536), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A27B0u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_139AD0 (fn_2_139AD0, 1408 bytes) */
static void bs_m_8a7280(GM_CTX) {
    GM_FN(0x808A7280); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 288);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -18960);
    R(3) = (0 + 0x80940000u);
    R(7) = (R(29) + 592);
    R(28) = (R(28) + -4488);
    R(6) = (R(29) + 604);
    { uint32_t ea_ = (R(3) + -19740); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (R(29) + 616);
    R(30) = (R(28) + 0);
    R(27) = ld32(base, (R(29) + 592));
    R(4) = (R(29) + 844);
    R(12) = ld32(base, (R(7) + 4));
    R(3) = (R(28) + 24);
    R(11) = ld32(base, (R(7) + 8));
    R(10) = ld32(base, (R(29) + 604));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 616));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x808A7318u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 24);
    R(27) = ld32(base, (f + 248));
    R(30) = (R(30) + -17892);
    R(12) = ld32(base, (f + 252));
    R(31) = (0 + 0x808A0000u);
    R(11) = ld32(base, (f + 256));
    R(4) = (R(31) + 30720);
    R(10) = ld32(base, (f + 236));
    R(5) = (R(28) + 8);
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 24), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A7380u, 0x8076D820u, 0);
    R(3) = (R(29) + 628);
    R(6) = (R(29) + 640);
    R(5) = (R(29) + 652);
    R(27) = ld32(base, (R(29) + 628));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 876);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 88);
    R(10) = ld32(base, (R(29) + 640));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 652));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x808A73E0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 88);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 30720);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 72);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 88), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A743Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 664);
    R(6) = (R(29) + 676);
    R(5) = (R(29) + 688);
    R(27) = ld32(base, (R(29) + 664));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 908);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 152);
    R(10) = ld32(base, (R(29) + 676));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 688));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x808A749Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 152);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 30720);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 136);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 152), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A74F8u, 0x8076D820u, 0);
    R(3) = (R(29) + 700);
    R(6) = (R(29) + 712);
    R(5) = (R(29) + 724);
    R(27) = ld32(base, (R(29) + 700));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 940);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 216);
    R(10) = ld32(base, (R(29) + 712));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 724));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808A7558u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 216);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 30720);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 200);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 216), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A75B4u, 0x8076D820u, 0);
    R(3) = (R(29) + 736);
    R(6) = (R(29) + 748);
    R(5) = (R(29) + 760);
    R(27) = ld32(base, (R(29) + 736));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 972);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 280);
    R(10) = ld32(base, (R(29) + 748));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 760));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808A7614u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 280);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 30720);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 264);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 280), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A7670u, 0x8076D820u, 0);
    R(3) = (R(29) + 772);
    R(6) = (R(29) + 784);
    R(5) = (R(29) + 796);
    R(27) = ld32(base, (R(29) + 772));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1004);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 344);
    R(10) = ld32(base, (R(29) + 784));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 796));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808A76D0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 344);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 30720);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 328);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 344), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A772Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 808);
    R(6) = (R(29) + 820);
    R(5) = (R(29) + 832);
    R(27) = ld32(base, (R(29) + 808));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1036);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 408);
    R(10) = ld32(base, (R(29) + 820));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 832));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A778Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 408);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 30720);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 392);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 408), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A77E8u, 0x8076D820u, 0);
    R(11) = (f + 288);
    R(0) = lr;
}

/* fn_2_13A730 (fn_2_13A730, 448 bytes) */
static void bs_m_8a7ee0(GM_CTX) {
    GM_FN(0x808A7EE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -17696);
    R(3) = (R(29) + 288);
    R(27) = ld32(base, (R(29) + 288));
    R(6) = (R(29) + 300);
    R(5) = (R(29) + 312);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -4032);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 360);
    R(10) = ld32(base, (R(29) + 300));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 312));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808A7F64u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + -17252);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -32608);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A7FCCu, 0x8076D820u, 0);
    R(3) = (R(29) + 324);
    R(6) = (R(29) + 336);
    R(5) = (R(29) + 348);
    R(27) = ld32(base, (R(29) + 324));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 400);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 336));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 348));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A802Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -32608);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A8088u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_13B210 (fn_2_13B210, 268 bytes) */
static void bs_m_8a89c0(GM_CTX) {
    GM_FN(0x808A89C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -16976);
    R(3) = (R(7) + 300);
    R(6) = (R(7) + 312);
    R(5) = (R(7) + 324);
    R(4) = (R(7) + 336);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 300));
    R(10) = ld32(base, (R(7) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -3888);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 324));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A8A44u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -3888);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -16608);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -30000);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -3904);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -3888), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A8AB0u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_13BE40 (fn_2_13BE40, 448 bytes) */
static void bs_m_8a95f0(GM_CTX) {
    GM_FN(0x808A95F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -16552);
    R(3) = (R(29) + 432);
    R(27) = ld32(base, (R(29) + 432));
    R(6) = (R(29) + 444);
    R(5) = (R(29) + 456);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -3840);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 504);
    R(10) = ld32(base, (R(29) + 444));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 456));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808A9674u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + -16000);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -26704);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A96DCu, 0x8076D820u, 0);
    R(3) = (R(29) + 468);
    R(6) = (R(29) + 480);
    R(5) = (R(29) + 492);
    R(27) = ld32(base, (R(29) + 468));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 528);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 480));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 492));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808A973Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -26704);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808A9798u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_13C850 (fn_2_13C850, 336 bytes) */
static void bs_m_8aa000(GM_CTX) {
    GM_FN(0x808AA000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -15632);
    R(3) = (R(7) + 288);
    R(31) = (0 + 0x80940000u);
    R(6) = (R(7) + 300);
    R(5) = (R(7) + 312);
    R(30) = (0 + 0x809A0000u);
    R(4) = (R(7) + 328);
    R(31) = (R(31) + -19480);
    R(30) = (R(30) + -3712);
    R(28) = ld32(base, (R(7) + 288));
    R(10) = ld32(base, (R(7) + 300));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(30) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 312));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 24), R(28));
    st32(base, (f + 28), R(12));
    st32(base, (f + 32), R(11));
    st32(base, (f + 36), R(10));
    st32(base, (f + 40), R(9));
    st32(base, (f + 44), R(8));
    st32(base, (f + 48), R(7));
    st32(base, (f + 52), R(6));
    st32(base, (f + 56), R(0));
    GM_CALLV(0x808AA094u, 0x8015F7C0u, 0);
    R(28) = (0 + 0x80980000u);
    R(3) = (R(30) + 16);
    R(29) = ld32(base, (f + 48));
    R(28) = (R(28) + -15280);
    R(12) = ld32(base, (f + 52));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 56));
    R(4) = (R(4) + -24240);
    R(10) = ld32(base, (f + 36));
    R(5) = (R(30) + 0);
    R(9) = ld32(base, (f + 40));
    R(8) = ld32(base, (f + 44));
    R(7) = ld32(base, (f + 24));
    R(6) = ld32(base, (f + 28));
    R(0) = ld32(base, (f + 32));
    st32(base, (R(30) + 16), R(28));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808AA0FCu, 0x8076D820u, 0);
    { uint32_t ea_ = (R(31) + 16); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 64);
    { uint32_t ea_ = (R(31) + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 64); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_13E440 (fn_2_13E440, 1576 bytes) */
static void bs_m_8abbf0(GM_CTX) {
    GM_FN(0x808ABBF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(28) = (0 + 0x80980000u);
    R(29) = (0 + 0x809A0000u);
    R(28) = (R(28) + -15224);
    R(3) = (R(28) + 728);
    R(27) = ld32(base, (R(28) + 728));
    R(6) = (R(28) + 740);
    R(5) = (R(28) + 752);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + -3616);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 1016);
    R(10) = ld32(base, (R(28) + 740));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 752));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(27));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x808ABC74u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 284));
    R(30) = (R(30) + -13936);
    R(12) = ld32(base, (f + 288));
    R(31) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(31) + -15840);
    R(10) = ld32(base, (f + 272));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808ABCDCu, 0x8076D820u, 0);
    R(3) = (R(28) + 764);
    R(6) = (R(28) + 776);
    R(5) = (R(28) + 788);
    R(27) = ld32(base, (R(28) + 764));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1048);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 776));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 788));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x808ABD3Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808ABD98u, 0x8076D820u, 0);
    R(3) = (R(28) + 800);
    R(6) = (R(28) + 812);
    R(5) = (R(28) + 824);
    R(27) = ld32(base, (R(28) + 800));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1080);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 812));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 824));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x808ABDF8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(29) + 128);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808ABE54u, 0x8076D820u, 0);
    R(3) = (R(28) + 836);
    R(6) = (R(28) + 848);
    R(5) = (R(28) + 860);
    R(27) = ld32(base, (R(28) + 836));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1116);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 848));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 860));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x808ABEB4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(29) + 192);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(29) + 208), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808ABF10u, 0x8076D820u, 0);
    R(3) = (R(28) + 872);
    R(6) = (R(28) + 884);
    R(5) = (R(28) + 896);
    R(27) = ld32(base, (R(28) + 872));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1144);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 884));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 896));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808ABF70u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(29) + 256);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(29) + 272), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808ABFCCu, 0x8076D820u, 0);
    R(3) = (R(28) + 908);
    R(6) = (R(28) + 920);
    R(5) = (R(28) + 932);
    R(27) = ld32(base, (R(28) + 908));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1184);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 920));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 932));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808AC02Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(29) + 320);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 336), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808AC088u, 0x8076D820u, 0);
    R(3) = (R(28) + 944);
    R(6) = (R(28) + 956);
    R(5) = (R(28) + 968);
    R(27) = ld32(base, (R(28) + 944));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1220);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 400);
    R(10) = ld32(base, (R(28) + 956));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 968));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808AC0E8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 400);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -15840);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 384);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 400), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808AC144u, 0x8076D820u, 0);
    R(3) = (R(28) + 980);
    R(6) = (R(28) + 992);
    R(5) = (R(28) + 1004);
    R(27) = ld32(base, (R(28) + 980));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1256);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 464);
    R(10) = ld32(base, (R(28) + 992));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1004));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808AC1A4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 464);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -15840);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 448);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 464), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808AC200u, 0x8076D820u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}

/* fn_2_13EBF0 (fn_2_13EBF0, 84 bytes) */
static void bs_m_8ac3a0(GM_CTX) {
    GM_FN(0x808AC3A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1352);
    GM_CALLV(0x808AC3B8u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808AC3DC; }
    GM_CALLV(0x808AC3C8u, 0x80094E80u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + -13864);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x808AC3DCu, 0x80069020u, 0);
L_808AC3DC:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_13EC50 (fn_2_13EC50, 92 bytes) */
static void bs_m_8ac400(GM_CTX) {
    GM_FN(0x808AC400); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(4) = (0 + -1);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    st32(base, (R(3) + 1344), R(0));
    R(3) = (R(3) + 1316);
    R(5) = ld32(base, (R(5) + 31816));
    GM_CALLV(0x808AC43Cu, 0x800690C0u, 0);
    R(3) = (R(31) + 1316);
    GM_CALLV(0x808AC444u, 0x800690E0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_13ECB0 (fn_2_13ECB0, 316 bytes) */
static void bs_m_8ac460(GM_CTX) {
    GM_FN(0x808AC460); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(4) = ld32(base, (R(4) + -25136));
    R(5) = ld32(base, (R(5) + -25088));
    R(4) = (R(4) + 0x90000u);
    R(0) = ld8(base, (R(4) + 280));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808AC494; }
    R(3) = (0 + 1);
    goto L_808AC58C;
L_808AC494:;
    R(0) = ld32(base, (R(3) + 1344));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808AC4BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808AC4FC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_808AC520; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_808AC544; }
    goto L_808AC568;
L_808AC4BC:;
    { uint32_t ea_ = (R(4) + -400); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(5) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 780);
    R(3) = ld32(base, (R(3) + -25244));
    R(6) = (0 + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    R(12) = ld32(base, (R(12) + 44));
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 12));
    R(5) = (int16_t)R(0);
    ctx->ctr = R(12);
    GM_CALLV(0x808AC4F8u, ctx->ctr, 0);
    goto L_808AC588;
L_808AC4FC:;
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 786);
    R(3) = ld32(base, (R(3) + -25244));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808AC51Cu, ctx->ctr, 0);
    goto L_808AC588;
L_808AC520:;
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 781);
    R(3) = ld32(base, (R(3) + -25244));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808AC540u, ctx->ctr, 0);
    goto L_808AC588;
L_808AC544:;
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 783);
    R(3) = ld32(base, (R(3) + -25244));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808AC564u, ctx->ctr, 0);
    goto L_808AC588;
L_808AC568:;
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 782);
    R(3) = ld32(base, (R(3) + -25244));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808AC588u, ctx->ctr, 0);
L_808AC588:;
    R(3) = (0 + 1);
L_808AC58C:;
    R(0) = lr;
}

/* fn_2_13EDF0 (fn_2_13EDF0, 8 bytes) */
static void bs_m_8ac5a0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_13EE00 (fn_2_13EE00, 8 bytes) */
static void bs_m_8ac5b0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_13EE10 (fn_2_13EE10, 104 bytes) */
static void bs_m_8ac5c0(GM_CTX) {
    GM_FN(0x808AC5C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808AC60C; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1316);
    GM_CALLV(0x808AC5F0u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x808AC5FCu, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808AC60C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808AC60Cu, 0x80162920u, 0);
L_808AC60C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_1425D0 (fn_2_1425D0, 268 bytes) */
static void bs_m_8afd80(GM_CTX) {
    GM_FN(0x808AFD80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -11168);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -3088);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808AFE04u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -3088);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -10856);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -368);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -3104);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -3088), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808AFE70u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_142890 (fn_2_142890, 12 bytes) */
static void bs_m_8b0040(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_142FB0 (fn_2_142FB0, 292 bytes) */
static void bs_m_8b0760(GM_CTX) {
    GM_FN(0x808B0760); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80980000u);
    R(12) = (R(12) + -10800);
    R(5) = (R(12) + 728);
    R(4) = (R(12) + 740);
    R(3) = (R(12) + 752);
    R(30) = (R(12) + 764);
    R(11) = ld32(base, (R(12) + 728));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 740));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 752));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 8), R(11));
    st32(base, (f + 12), R(10));
    st32(base, (f + 16), R(9));
    st32(base, (f + 20), R(8));
    st32(base, (f + 24), R(7));
    st32(base, (f + 28), R(6));
    st32(base, (f + 32), R(5));
    st32(base, (f + 36), R(4));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B07E0u, 0x808B0040u, 0);
    R(29) = (0 + 0x809A0000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + -3028);
    GM_CALLV(0x808B07F4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + -3028);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80980000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + -9992);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x808B0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x809A0000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 2288);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + -3040);
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(31));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(29) + -3028), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x808B0864u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_143BA0 (fn_2_143BA0, 268 bytes) */
static void bs_m_8b1350(GM_CTX) {
    GM_FN(0x808B1350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -9888);
    R(3) = (R(7) + 308);
    R(6) = (R(7) + 320);
    R(5) = (R(7) + 332);
    R(4) = (R(7) + 344);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 308));
    R(10) = ld32(base, (R(7) + 320));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -2960);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 332));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B13D4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -2960);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -9512);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 5216);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -2976);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -2960), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B1440u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_143E30 (fn_2_143E30, 84 bytes) */
static void bs_m_8b15e0(GM_CTX) {
    GM_FN(0x808B15E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1008);
    GM_CALLV(0x808B15F8u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B161C; }
    GM_CALLV(0x808B1608u, 0x80066FC0u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 984), R(0));
    R(3) = (0 + 0x80980000u);
    R(3) = (R(3) + -9404);
    st32(base, (R(31) + 96), R(3));
L_808B161C:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_143E90 (fn_2_143E90, 16 bytes) */
static void bs_m_8b1640(GM_CTX) {
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    st32(base, (R(3) + 992), R(0));
}

/* fn_2_143EA0 (fn_2_143EA0, 8 bytes) */
static void bs_m_8b1650(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_143EB0 (fn_2_143EB0, 28 bytes) */
static void bs_m_8b1660(GM_CTX) {
    R(0) = ld32(base, (R(3) + 992));
    R(3) = (0 + 0x80940000u);
    R(3) = (R(3) + -18008);
    R(4) = (0 + 0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = ld16(base, (R(3) + R(0)));
    GM_TAIL(0x80162D50u, 0); return;
}

/* fn_2_143ED0 (fn_2_143ED0, 16 bytes) */
static void bs_m_8b1680(GM_CTX) {
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 1);
    R(3) = ld32(base, (R(3) + -23384));
    GM_TAIL(0x8019BC50u, 0); return;
}

/* fn_2_143EF0 (fn_2_143EF0, 68 bytes) */
static void bs_m_8b16a0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(5) = (0 + 45);
    R(4) = (0 + 40);
    R(0) = ld32(base, (R(3) + 992));
    R(3) = (0 + 17);
    st16(base, (f + 8), R(3));
    R(3) = (f + 8);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    st16(base, (f + 10), R(5));
    st16(base, (f + 12), R(5));
    st16(base, (f + 14), R(5));
    st16(base, (f + 16), R(5));
    st16(base, (f + 18), R(4));
    st16(base, (f + 20), R(5));
    R(3) = (int16_t)ld16(base, (R(3) + R(0)));
}

/* fn_2_143F40 (fn_2_143F40, 24 bytes) */
static void bs_m_8b16f0(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(0) = (0 + 1);
    R(4) = ld32(base, (R(4) + -24816));
    st32(base, (R(4) + 348), R(0));
    st32(base, (R(3) + 864), R(0));
}

/* fn_2_143F60 (fn_2_143F60, 4 bytes) */
static void bs_m_8b1710(GM_CTX) {

}

/* fn_2_143F70 (fn_2_143F70, 532 bytes) */
static void bs_m_8b1720(GM_CTX) {
    GM_FN(0x808B1720); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 864));
    R(30) = ld32(base, (R(4) + -25452));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_808B1774; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808B1798; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_808B17EC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_808B1854; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_808B18C4; }
    goto L_808B1918;
L_808B1774:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x808B1780u, 0x8005CCD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(3) = ld32(base, (R(31) + 864));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 864), R(0));
    goto L_808B1918;
L_808B1798:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B17A0u, 0x8005CDD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(3) = ld32(base, (R(31) + 984));
    GM_CALLV(0x808B17B0u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B17D0; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0x80360000u);
    R(4) = (R(4) + -30972);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x808B17D0u, ctx->ctr, 0);
L_808B17D0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808B17D8u, 0x808B16A0u, 0);
    R(4) = ld32(base, (R(31) + 864));
    st32(base, (R(31) + 976), R(3));
    R(0) = (R(4) + 1);
    st32(base, (R(31) + 864), R(0));
    goto L_808B1918;
L_808B17EC:;
    R(3) = ld32(base, (R(3) + 984));
    GM_CALLV(0x808B17F4u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(4) = ld32(base, (R(31) + 976));
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(31) + 976), R(0));
    if ((CR_BIT(ctx, 1))) { goto L_808B1918; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808B181Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80360000u);
    R(4) = (R(4) + -30972);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808B1834u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(3) = ld32(base, (R(31) + 864));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 864), R(0));
    goto L_808B1918;
L_808B1854:;
    R(3) = ld32(base, (R(3) + 984));
    GM_CALLV(0x808B185Cu, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    GM_CALLV(0x808B1874u, 0x8005CCD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B1918; }
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80360000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + -30844);
    ctx->ctr = R(12);
    GM_CALLV(0x808B1898u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x808B18ACu, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 864));
    R(0) = (0 + 140);
    st32(base, (R(31) + 976), R(0));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 864), R(0));
    goto L_808B1918;
L_808B18C4:;
    R(4) = ld32(base, (R(3) + 976));
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(3) + 976), R(0));
    if ((CR_BIT(ctx, 1))) { goto L_808B1918; }
    R(0) = ld32(base, (R(3) + 992));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_808B18F0; }
    R(4) = (0 + 0x80430000u);
    R(0) = (0 + 1);
    R(4) = ld32(base, (R(4) + -24816));
    st32(base, (R(4) + 352), R(0));
L_808B18F0:;
    R(5) = (0 + 0x80430000u);
    R(4) = (0 + 0x80350000u);
    R(5) = ld32(base, (R(5) + -24816));
    R(0) = (0 + 0);
    R(4) = (R(4) + 9968);
    st32(base, (R(5) + 348), R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808B1918u, ctx->ctr, 0);
L_808B1918:;
    R(0) = lr;
}

/* fn_2_1443E0 (fn_2_1443E0, 8 bytes) */
static void bs_m_8b1b90(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_1443F0 (fn_2_1443F0, 92 bytes) */
static void bs_m_8b1ba0(GM_CTX) {
    GM_FN(0x808B1BA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B1BE0; }
    if ((CR_BIT(ctx, 2))) { goto L_808B1BD0; }
    R(4) = (0 + 0);
    GM_CALLV(0x808B1BD0u, 0x800671B0u, 0);
L_808B1BD0:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808B1BE0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B1BE0u, 0x80162920u, 0);
L_808B1BE0:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_144450 (fn_2_144450, 480 bytes) */
static void bs_m_8b1c00(GM_CTX) {
    GM_FN(0x808B1C00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -9456);
    R(5) = (R(29) + 368);
    R(11) = ld32(base, (R(29) + 368));
    R(4) = (R(29) + 380);
    R(3) = (R(29) + 392);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + -2912);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 440);
    R(8) = ld32(base, (R(29) + 380));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 392));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 44), R(11));
    st32(base, (f + 48), R(10));
    st32(base, (f + 52), R(9));
    st32(base, (f + 56), R(8));
    st32(base, (f + 60), R(7));
    st32(base, (f + 64), R(6));
    st32(base, (f + 68), R(5));
    st32(base, (f + 72), R(4));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808B1C80u, 0x808B1EB0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x808B1C90u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80980000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -8928);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x808B0000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 7744);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 0);
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 12), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x808B1CFCu, 0x8076D820u, 0);
    R(5) = (R(29) + 404);
    R(4) = (R(29) + 416);
    R(3) = (R(29) + 428);
    R(11) = ld32(base, (R(29) + 404));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 484);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 416));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 428));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 8), R(11));
    st32(base, (f + 12), R(10));
    st32(base, (f + 16), R(9));
    st32(base, (f + 20), R(8));
    st32(base, (f + 24), R(7));
    st32(base, (f + 28), R(6));
    st32(base, (f + 32), R(5));
    st32(base, (f + 36), R(4));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B1D58u, 0x808B1EA0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x808B1D68u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 7744);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 20));
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 76), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x808B1DC8u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_1446F0 (fn_2_1446F0, 12 bytes) */
static void bs_m_8b1ea0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 10032);
}

/* fn_2_144700 (fn_2_144700, 12 bytes) */
static void bs_m_8b1eb0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 9904);
}

/* fn_2_144E90 (fn_2_144E90, 60 bytes) */
static void bs_m_8b2640(GM_CTX) {
    R(6) = (0 + 0x809A0000u);
    R(0) = ld8(base, (R(6) + -2772));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x809A0000u);
    R(3) = (R(4) + -20856);
    R(0) = (0 + 1);
    R(5) = (R(5) + -2784);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + -20856); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(5) + 8); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(6) + -2772), R(0));
}

/* fn_2_144ED0 (fn_2_144ED0, 92 bytes) */
static void bs_m_8b2680(GM_CTX) {
    GM_FN(0x808B2680); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 340);
    GM_CALLV(0x808B2698u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B26C4; }
    GM_CALLV(0x808B26A8u, 0x8006C6D0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(31) + 296);
    R(4) = (R(4) + -7960);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x808B26BCu, 0x80069020u, 0);
    R(3) = (R(31) + 324);
    GM_CALLV(0x808B26C4u, 0x8016A2F0u, 0);
L_808B26C4:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_144F30 (fn_2_144F30, 212 bytes) */
static void bs_m_8b26e0(GM_CTX) {
    GM_FN(0x808B26E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80980000u);
    R(4) = (0 + 0x80430000u);
    R(6) = (R(6) + -8280);
    R(7) = (0 + 32);
    R(8) = (0 + 0);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 296);
    R(5) = ld32(base, (R(4) + -20976));
    R(4) = (0 + 1024);
    GM_CALLV(0x808B2718u, 0x8016A960u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808B2720u, 0x808B2900u, 0);
    R(3) = (R(31) + 296);
    GM_CALLV(0x808B2728u, 0x8016A9B0u, 0);
    R(0) = ld32(base, (R(31) + 4));
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -25052));
    R(0) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808B2744; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 1))) { goto L_808B2750; }
L_808B2744:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808B2778; }
    goto L_808B279C;
L_808B2750:;
    R(4) = (0 + 0);
    GM_CALLV(0x808B2758u, 0x80089DE0u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(3) + 228));
    R(12) = ld32(base, (R(12) + 52));
    R(5) = ld32(base, (R(31) + 328));
    ctx->ctr = R(12);
    GM_CALLV(0x808B2770u, ctx->ctr, 0);
    st8(base, (R(31) + 336), R(3));
    goto L_808B279C;
L_808B2778:;
    R(4) = (0 + 1);
    GM_CALLV(0x808B2780u, 0x80089DE0u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(3) + 228));
    R(12) = ld32(base, (R(12) + 52));
    R(5) = ld32(base, (R(31) + 328));
    ctx->ctr = R(12);
    GM_CALLV(0x808B2798u, ctx->ctr, 0);
    st8(base, (R(31) + 336), R(3));
L_808B279C:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_145010 (fn_2_145010, 8 bytes) */
static void bs_m_8b27c0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_145020 (fn_2_145020, 8 bytes) */
static void bs_m_8b27d0(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_145030 (fn_2_145030, 88 bytes) */
static void bs_m_8b27e0(GM_CTX) {
    GM_FN(0x808B27E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808B27F8u, 0x8016A5D0u, 0);
    R(0) = ld32(base, (R(31) + 316));
    cr_cmp_u(ctx, 0, R(0), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808B2820; }
    R(12) = ld32(base, (R(31) + 324));
    R(3) = (R(31) + 324);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808B2818u, ctx->ctr, 0);
    R(3) = (R(31) + 296);
    GM_CALLV(0x808B2820u, 0x8016A880u, 0);
L_808B2820:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_145090 (fn_2_145090, 188 bytes) */
static void bs_m_8b2840(GM_CTX) {
    GM_FN(0x808B2840); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(4) = ld32(base, (R(4) + -25052));
    R(0) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808B2870; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 1))) { goto L_808B287C; }
L_808B2870:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808B28B4; }
    goto L_808B28E8;
L_808B287C:;
    R(0) = ld8(base, (R(3) + 336));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B28E8; }
    R(3) = R(4) |R(4);
    R(4) = (0 + 0);
    GM_CALLV(0x808B2894u, 0x80089DE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B28E8; }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(31) + 328));
    R(12) = ld32(base, (R(12) + 60));
    ctx->ctr = R(12);
    GM_CALLV(0x808B28B0u, ctx->ctr, 0);
    goto L_808B28E8;
L_808B28B4:;
    R(0) = ld8(base, (R(3) + 336));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B28E8; }
    R(3) = R(4) |R(4);
    R(4) = (0 + 1);
    GM_CALLV(0x808B28CCu, 0x80089DE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B28E8; }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(31) + 328));
    R(12) = ld32(base, (R(12) + 60));
    ctx->ctr = R(12);
    GM_CALLV(0x808B28E8u, ctx->ctr, 0);
L_808B28E8:;
    R(0) = lr;
}

/* fn_2_145150 (fn_2_145150, 36 bytes) */
static void bs_m_8b2900(GM_CTX) {
    GM_FN(0x808B2900); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x808B2910u, 0x808B2BE0u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_145180 (fn_2_145180, 212 bytes) */
static void bs_m_8b2930(GM_CTX) {
    GM_FN(0x808B2930); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80980000u);
    R(4) = (R(4) + -8620);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 3) & 0x7F8u;
    R(6) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = R(4) + R(0);
    R(5) = (int16_t)ld16(base, (R(3) + 258));
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 88); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(4) + 84); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (R(3) + 124);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[3].d); }
    st16(base, (f + 20), R(6));
    st16(base, (f + 22), R(5));
    st16(base, (f + 24), R(0));
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x808B29A0u, 0x801C0BD0u, 0);
    R(6) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    R(7) = ld16(base, (f + 22));
    R(4) = (f + 8);
    R(0) = ld16(base, (f + 20));
    R(5) = (f + 12);
    st16(base, (f + 16), R(6));
    R(6) = (f + 16);
    st16(base, (f + 12), R(7));
    st16(base, (f + 8), R(0));
    GM_CALLV(0x808B29CCu, 0x8016EF50u, 0);
    R(3) = (R(31) + 324);
    R(4) = (R(31) + 124);
    GM_CALLV(0x808B29D8u, 0x8016A170u, 0);
    R(3) = (R(31) + 324);
    R(4) = (R(31) + 220);
    GM_CALLV(0x808B29E4u, 0x8016A150u, 0);
    R(3) = (R(31) + 324);
    R(4) = (0 + 0);
    GM_CALLV(0x808B29F0u, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_145260 (fn_2_145260, 132 bytes) */
static void bs_m_8b2a10(GM_CTX) {
    GM_FN(0x808B2A10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (f + 12);
    R(31) = (0 + 0x80980000u);
    R(31) = (R(31) + -8620);
    R(29) = R(3) |R(3);
    R(4) = ld32(base, (R(4) + -25128));
    R(0) = ld32(base, (R(4) + 64));
    R(4) = (0 + 1);
    R(30) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(31) + R(30);
    R(0) = ld32(base, (R(6) + 4));
    st32(base, (f + 12), R(0));
    GM_CALLV(0x808B2A5Cu, 0x808B2B20u, 0);
    R(3) = R(31) + R(30);
    R(5) = (f + 8);
    R(0) = ld32(base, (R(3) + 24));
    R(3) = R(29) |R(29);
    st32(base, (f + 8), R(0));
    R(4) = (0 + 2);
    GM_CALLV(0x808B2A78u, 0x808B2B20u, 0);
    R(0) = lr;
}

/* fn_2_1452F0 (fn_2_1452F0, 116 bytes) */
static void bs_m_8b2aa0(GM_CTX) {
    GM_FN(0x808B2AA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 324);
    GM_CALLV(0x808B2AB4u, 0x80168400u, 0);
    st32(base, (f + 8), R(3));
    R(4) = (0 + 0x80980000u);
    R(3) = (f + 8);
    R(4) = (R(4) + -8252);
    GM_CALLV(0x808B2AC8u, 0x8023B760u, 0);
    R(5) = (R(3) + 424);
    R(3) = (0 + 0x80980000u);
    R(0) = ld32(base, (R(5) + 0));
    R(4) = (0 + 0x80430000u);
    R(3) = (R(3) + -8620);
    R(0) = R(0) & 0xFFFF7FFFu;
    st32(base, (R(5) + 0), R(0));
    R(4) = ld32(base, (R(4) + -25128));
    R(0) = ld32(base, (R(4) + 64));
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = (R(3) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 80); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 84); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_145370 (fn_2_145370, 180 bytes) */
static void bs_m_8b2b20(GM_CTX) {
    GM_FN(0x808B2B20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 324);
    R(30) = R(5) |R(5);
    R(29) = R(4) |R(4);
    GM_CALLV(0x808B2B48u, 0x80168400u, 0);
    st32(base, (f + 16), R(3));
    R(31) = (0 + 0);
    goto L_808B2BA8;
L_808B2B54:;
    R(4) = R(31) |R(31);
    R(3) = (f + 16);
    GM_CALLV(0x808B2B60u, 0x8023B860u, 0);
    R(0) = ld32(base, (R(3) + 60));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B2B74; }
    R(3) = R(3) + R(0);
    goto L_808B2B78;
L_808B2B74:;
    R(3) = (0 + 0);
L_808B2B78:;
    R(0) = (R(3) + 32);
    st32(base, (f + 12), R(0));
    R(4) = R(29) |R(29);
    R(3) = (f + 12);
    R(0) = ld32(base, (R(30) + 0));
    R(5) = (f + 8);
    st32(base, (f + 8), R(0));
    GM_CALLV(0x808B2B98u, 0x8023D3C0u, 0);
    R(3) = (f + 12);
    R(4) = (0 + 0);
    GM_CALLV(0x808B2BA4u, 0x8023CA80u, 0);
    R(31) = (R(31) + 1);
L_808B2BA8:;
    R(3) = (f + 16);
    GM_CALLV(0x808B2BB0u, 0x8023B8C0u, 0);
    cr_cmp_u(ctx, 0, R(31), R(3));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808B2B54; }
    R(0) = lr;
}

/* fn_2_145430 (fn_2_145430, 192 bytes) */
static void bs_m_8b2be0(GM_CTX) {
    GM_FN(0x808B2BE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = (0 + 0x80980000u);
    R(31) = (R(31) + -8632);
    R(5) = (R(31) + 648);
    R(29) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(4) = ld32(base, (R(4) + -24520));
    R(30) = R(0) & 0xFFu;
    R(3) = (R(4) + 4);
    R(4) = (R(31) + 664);
    GM_CALLV(0x808B2C24u, 0x800DF180u, 0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = (R(31) + 544);
    st32(base, (f + 12), R(3));
    R(3) = (f + 12);
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x808B2C3Cu, 0x80239E30u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 324);
    R(4) = (f + 8);
    R(5) = (R(29) + 296);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x808B2C5Cu, 0x8016A3A0u, 0);
    R(3) = (R(29) + 324);
    R(4) = (0 + 0);
    GM_CALLV(0x808B2C68u, 0x8000F030u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808B2C70u, 0x808B2A10u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808B2C78u, 0x808B2AA0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x808B2C80u, 0x808B2930u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1454F0 (fn_2_1454F0, 116 bytes) */
static void bs_m_8b2ca0(GM_CTX) {
    GM_FN(0x808B2CA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B2CF8; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 324);
    GM_CALLV(0x808B2CD0u, 0x8016A340u, 0);
    R(3) = (R(30) + 296);
    R(4) = (0 + -1);
    GM_CALLV(0x808B2CDCu, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x808B2CE8u, 0x8006C7F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808B2CF8; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B2CF8u, 0x80162920u, 0);
L_808B2CF8:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_145570 (fn_2_145570, 1008 bytes) */
static void bs_m_8b2d20(GM_CTX) {
    GM_FN(0x808B2D20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(4) = (0 + 0x809A0000u);
    R(5) = (0 + 0x80940000u);
    R(0) = ld8(base, (R(4) + -2768));
    R(5) = (R(5) + -17984);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B30F8; }
    R(10) = (0 + 255);
    R(26) = (0 + 0);
    R(31) = (0 + 170);
    R(28) = (0 + 200);
    R(30) = (0 + 150);
    R(29) = (0 + 100);
    R(11) = (0 + 120);
    R(12) = (0 + 160);
    R(9) = (0 + 250);
    R(8) = (0 + 130);
    R(6) = (0 + 240);
    R(7) = (0 + 50);
    R(0) = (0 + 55);
    R(3) = (0 + 0x80980000u);
    st8(base, (f + 44), R(26));
    R(3) = (R(3) + -8620);
    st8(base, (f + 45), R(26));
    st8(base, (f + 46), R(26));
    st8(base, (f + 47), R(26));
    R(27) = ld32(base, (f + 44));
    st8(base, (f + 40), R(28));
    st8(base, (f + 41), R(30));
    st8(base, (f + 42), R(29));
    st8(base, (f + 43), R(30));
    R(30) = ld32(base, (f + 40));
    st8(base, (f + 36), R(12));
    st8(base, (f + 37), R(11));
    st8(base, (f + 38), R(11));
    st8(base, (f + 39), R(31));
    R(12) = ld32(base, (f + 36));
    st8(base, (f + 32), R(9));
    st8(base, (f + 33), R(28));
    st8(base, (f + 34), R(29));
    st8(base, (f + 35), R(8));
    R(11) = ld32(base, (f + 32));
    st8(base, (f + 28), R(6));
    st8(base, (f + 29), R(31));
    st8(base, (f + 30), R(31));
    st8(base, (f + 31), R(10));
    R(9) = ld32(base, (f + 28));
    st8(base, (f + 24), R(26));
    st8(base, (f + 25), R(26));
    st8(base, (f + 26), R(26));
    st8(base, (f + 27), R(26));
    R(8) = ld32(base, (f + 24));
    st8(base, (f + 20), R(10));
    st8(base, (f + 21), R(10));
    st8(base, (f + 22), R(10));
    st8(base, (f + 23), R(7));
    R(6) = ld32(base, (f + 20));
    st8(base, (f + 16), R(10));
    st8(base, (f + 17), R(10));
    st8(base, (f + 18), R(10));
    st8(base, (f + 19), R(0));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 4), R(27));
    st32(base, (R(3) + 8), R(30));
    st32(base, (R(3) + 12), R(12));
    st32(base, (R(3) + 16), R(11));
    st32(base, (R(3) + 20), R(9));
    st32(base, (R(3) + 24), R(8));
    st32(base, (R(3) + 28), R(6));
    st32(base, (R(3) + 32), R(0));
    st8(base, (f + 12), R(10));
    st8(base, (f + 13), R(10));
    st8(base, (f + 14), R(10));
    st8(base, (f + 15), R(7));
    R(0) = (0 + 40);
    { uint32_t ea_ = (R(5) + 32); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 28); ctx->f[9].d = ctx->ps1[9] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 0); ctx->f[11].d = ctx->ps1[11] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 36); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 40); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 4); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 8); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 24); ctx->f[10].d = ctx->ps1[10] = ldfs(base, ea_); }
    R(6) = ld32(base, (f + 12));
    st8(base, (f + 8), R(10));
    st8(base, (f + 9), R(10));
    st8(base, (f + 10), R(10));
    st8(base, (f + 11), R(0));
    R(0) = ld32(base, (f + 8));
    st32(base, (R(3) + 36), R(6));
    st32(base, (R(3) + 40), R(0));
    { uint32_t ea_ = (f + 288); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 292); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 44); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 48); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 280); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 284); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 52); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 56); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 272); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 276); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 60); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 64); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 264); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 268); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 68); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 72); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 256); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 260); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 76); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 80); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 248); stfs(base, ea_, ctx->f[10].d); }
    { uint32_t ea_ = (f + 252); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 84); stfs(base, ea_, ctx->f[10].d); }
    { uint32_t ea_ = (R(3) + 88); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 240); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 244); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 92); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 96); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 232); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 236); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 100); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 104); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 224); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 228); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 108); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 112); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 216); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 220); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 116); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 120); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 208); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 212); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 124); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 128); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 200); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 204); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 132); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 136); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 192); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 196); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 140); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 144); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 184); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 188); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 148); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 152); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 176); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 180); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 156); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 160); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 168); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 172); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 164); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 168); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 160); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 164); stfs(base, ea_, ctx->f[7].d); }
    R(7) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(5) + 52); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(6) = (R(7) + -20856);
    { uint32_t ea_ = (R(7) + -20856); ctx->f[13].d = ctx->ps1[13] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 4); ctx->f[12].d = ctx->ps1[12] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(5) + 44); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 48); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 60); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 152); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 156); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 184); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 144); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 148); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 188); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 192); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 136); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 140); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 196); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 200); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 128); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 132); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 204); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 208); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 120); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 124); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 212); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 216); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 112); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 116); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 108); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(3) + 248); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 80); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 84); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 252); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 256); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 260); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 264); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[10].d); }
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 272); stfs(base, ea_, ctx->f[10].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 276); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(3) + 280); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 284); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 288); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 292); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 296); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(3) + 300); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 304); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(3) + 308); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 312); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(3) + 316); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 320); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(3) + 324); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 328); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(3) + 332); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(3) + 336); stfs(base, ea_, ctx->f[12].d); }
    st8(base, (R(4) + -2768), R(0));
L_808B30F8:;
    R(11) = (f + 320);
    R(0) = lr;
}

/* fn_2_147310 (fn_2_147310, 636 bytes) */
static void bs_m_8b4ac0(GM_CTX) {
    GM_FN(0x808B4AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -7584);
    R(3) = (R(29) + 240);
    R(27) = ld32(base, (R(29) + 240));
    R(6) = (R(29) + 252);
    R(5) = (R(29) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -2760);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 348);
    R(10) = ld32(base, (R(29) + 252));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808B4B44u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -7148);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 19776);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B4BACu, 0x8076D820u, 0);
    R(3) = (R(29) + 276);
    R(6) = (R(29) + 288);
    R(5) = (R(29) + 300);
    R(27) = ld32(base, (R(29) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 380);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808B4C0Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 19776);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B4C68u, 0x8076D820u, 0);
    R(3) = (R(29) + 312);
    R(6) = (R(29) + 324);
    R(5) = (R(29) + 336);
    R(27) = ld32(base, (R(29) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 408);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 336));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B4CC8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 19776);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B4D24u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_147BF0 (fn_2_147BF0, 268 bytes) */
static void bs_m_8b53a0(GM_CTX) {
    GM_FN(0x808B53A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -7096);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -2552);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B5424u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -2552);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -6792);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 21680);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -2568);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -2552), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B5490u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_147FE0 (fn_2_147FE0, 88 bytes) */
static void bs_m_8b5790(GM_CTX) {
    R(6) = (0 + 0x809A0000u);
    R(7) = (0 + 11);
    R(4) = (R(6) + -2504);
    R(5) = (0 + 0);
    R(3) = (0 + 3);
    R(0) = (0 + 12);
    st32(base, (R(6) + -2504), R(7));
    st32(base, (R(4) + 4), R(5));
    st32(base, (R(4) + 8), R(3));
    st32(base, (R(4) + 12), R(0));
    st32(base, (R(4) + 16), R(3));
    st32(base, (R(4) + 20), R(3));
    st32(base, (R(4) + 24), R(5));
    st32(base, (R(4) + 28), R(0));
    st32(base, (R(4) + 32), R(5));
    st32(base, (R(4) + 36), R(5));
    st32(base, (R(4) + 40), R(3));
    st32(base, (R(4) + 44), R(0));
    st32(base, (R(4) + 48), R(3));
    st32(base, (R(4) + 52), R(5));
    st32(base, (R(4) + 56), R(5));
}

/* fn_2_148230 (fn_2_148230, 72 bytes) */
static void bs_m_8b59e0(GM_CTX) {
    R(5) = (0 + 0x809A0000u);
    R(6) = (0 + 1);
    R(3) = (R(5) + -2440);
    R(0) = (0 + 9);
    R(4) = (0 + 8);
    st32(base, (R(5) + -2440), R(6));
    st32(base, (R(3) + 4), R(4));
    st32(base, (R(3) + 8), R(0));
    st32(base, (R(3) + 12), R(4));
    st32(base, (R(3) + 16), R(0));
    st32(base, (R(3) + 20), R(6));
    st32(base, (R(3) + 24), R(0));
    st32(base, (R(3) + 28), R(4));
    st32(base, (R(3) + 32), R(6));
    st32(base, (R(3) + 36), R(0));
    st32(base, (R(3) + 40), R(0));
    st32(base, (R(3) + 44), R(6));
}

/* fn_2_148DD0 (fn_2_148DD0, 268 bytes) */
static void bs_m_8b6580(GM_CTX) {
    GM_FN(0x808B6580); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -6064);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -2376);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B6604u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -2376);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -5756);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 26256);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -2392);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -2376), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B6670u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_149060 (fn_2_149060, 76 bytes) */
static void bs_m_8b6810(GM_CTX) {
    GM_FN(0x808B6810); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1056);
    GM_CALLV(0x808B6828u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808B6844; }
    GM_CALLV(0x808B6838u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80980000u);
    R(3) = (R(3) + -5656);
    st32(base, (R(31) + 96), R(3));
L_808B6844:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_1490B0 (fn_2_1490B0, 128 bytes) */
static void bs_m_8b6860(GM_CTX) {
    GM_FN(0x808B6860); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + -1);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 1004), R(4));
    R(0) = rotl32(R(0), 28) & 0xFu;
    CR0(ctx, R(0));
    st32(base, (R(3) + 1008), R(4));
    st32(base, (R(3) + 1012), R(4));
    st32(base, (R(3) + 1016), R(4));
    st32(base, (R(3) + 1020), R(4));
    st32(base, (R(3) + 1028), R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_808B68A0; }
    GM_CALLV(0x808B68A0u, 0x808B6BA0u, 0);
L_808B68A0:;
    R(0) = ld32(base, (R(31) + 4));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 916);
    R(0) = R(0) & 0x1u;
    st32(base, (R(31) + 1024), R(0));
    R(4) = (R(4) + -2312);
    R(12) = ld32(base, (R(31) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808B68C8u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_149130 (fn_2_149130, 48 bytes) */
static void bs_m_8b68e0(GM_CTX) {
    GM_FN(0x808B68E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808B68FCu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_149190 (fn_2_149190, 84 bytes) */
static void bs_m_8b6940(GM_CTX) {
    GM_FN(0x808B6940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = R(4) |R(4);
    R(31) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x808B6964u, 0x808B69A0u, 0);
    R(0) = ld32(base, (R(31) + 4));
    R(5) = (f + 8);
    R(3) = (0 + 280);
    R(6) = (0 + 0);
    R(4) = rotl32(R(0), 20) & 0x30u;
    R(7) = (0 + 0);
    GM_CALLV(0x808B6980u, 0x80064610u, 0);
    R(0) = lr;
}

/* fn_2_1491F0 (fn_2_1491F0, 56 bytes) */
static void bs_m_8b69a0(GM_CTX) {
    GM_FN(0x808B69A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80940000u);
    R(6) = (R(6) + -17512);
    R(0) = ld32(base, (R(4) + 1024));
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(6) + R(0);
    GM_CALLV(0x808B69C4u, 0x802DCC24u, 0);
    R(0) = R(0) | 0x0u;
    R(0) = lr;
}

/* fn_2_149310 (fn_2_149310, 216 bytes) */
static void bs_m_8b6ac0(GM_CTX) {
    GM_FN(0x808B6AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -17520);
    R(29) = R(5) |R(5);
    R(28) = R(3) |R(3);
    R(3) = (0 + 5);
    GM_CALLV(0x808B6AF4u, 0x800B2EE0u, 0);
    R(30) = (R(3) + -3);
    GM_CALLV(0x808B6AFCu, 0x800B30C0u, 0);
    { uint32_t ea_ = (R(29) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6B1C; }
    { uint32_t ea_ = (R(31) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B6B28;
L_808B6B1C:;
    { uint32_t ea_ = (R(31) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
L_808B6B28:;
    R(3) = R(30) ^ 0x80000000u;
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 12), R(3));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 8), R(0));
    R(3) = ld32(base, (R(3) + -25088));
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 60); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    { uint32_t ea_ = (R(28) + 8); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (R(28) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_1493F0 (fn_2_1493F0, 152 bytes) */
static void bs_m_8b6ba0(GM_CTX) {
    GM_FN(0x808B6BA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(4) + -24120));
    R(3) = ld32(base, (R(5) + -24936));
    R(0) = ld8(base, (R(4) + 4622));
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = ld32(base, (R(3) + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B6BE0; }
    goto L_808B6BE4;
L_808B6BE0:;
    R(3) = (0 + 0);
L_808B6BE4:;
    R(0) = ld32(base, (R(31) + 1028));
    R(5) = (f + 8);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x808B6BF4u, 0x8008E890u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1032); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1036); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1040); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1044); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_149530 (fn_2_149530, 96 bytes) */
static void bs_m_8b6ce0(GM_CTX) {
    { uint32_t ea_ = (R(4) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1032); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_808B6CF8; }
    R(3) = (0 + 0);
    return;
L_808B6CF8:;
    { uint32_t ea_ = (R(3) + 1040); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_808B6D0C; }
    R(3) = (0 + 0);
    return;
L_808B6D0C:;
    { uint32_t ea_ = (R(4) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1036); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_808B6D24; }
    R(3) = (0 + 0);
    return;
L_808B6D24:;
    { uint32_t ea_ = (R(3) + 1044); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* fn_2_149590 (fn_2_149590, 40 bytes) */
static void bs_m_8b6d40(GM_CTX) {
    R(7) = ld32(base, (R(3) + 1016));
    R(6) = ld32(base, (R(3) + 1012));
    R(5) = ld32(base, (R(3) + 1008));
    R(0) = ld32(base, (R(3) + 1004));
    st32(base, (R(3) + 1020), R(7));
    st32(base, (R(3) + 1016), R(6));
    st32(base, (R(3) + 1012), R(5));
    st32(base, (R(3) + 1008), R(0));
    st32(base, (R(3) + 1004), R(4));
}

/* fn_2_1495C0 (fn_2_1495C0, 48 bytes) */
static void bs_m_8b6d70(GM_CTX) {
    R(0) = ld32(base, (R(3) + 4));
    R(0) = rotl32(R(0), 20) & 0xFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_808B6D88; }
    R(0) = ((int32_t)R(0) * 60);
    st32(base, (R(3) + 976), R(0));
    goto L_808B6D90;
L_808B6D88:;
    R(0) = (0 + 140);
    st32(base, (R(3) + 976), R(0));
L_808B6D90:;
    R(0) = ld32(base, (R(3) + 976));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    st32(base, (R(3) + 976), R(0));
}

/* fn_2_1495F0 (fn_2_1495F0, 56 bytes) */
static void bs_m_8b6da0(GM_CTX) {
    R(0) = ld32(base, (R(3) + 4));
    R(0) = rotl32(R(0), 20) & 0xFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_808B6DB8; }
    R(0) = ((int32_t)R(0) * 60);
    st32(base, (R(3) + 976), R(0));
    return;
L_808B6DB8:;
    R(0) = (0 + 140);
    st32(base, (R(3) + 976), R(0));
    R(4) = (0 + 0x80430000u);
    R(0) = ld32(base, (R(4) + -24064));
    R(4) = R(0) & 0x7Fu;
    R(0) = (R(4) + 140);
    st32(base, (R(3) + 976), R(0));
}

/* fn_2_149630 (fn_2_149630, 360 bytes) */
static void bs_m_8b6de0(GM_CTX) {
    GM_FN(0x808B6DE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 80);
    R(4) = (0 + 0x80940000u);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(4) + -17460); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(27) = (f + 8);
    R(26) = (f + 24);
    R(31) = (0 + 0);
    R(25) = (0 + 0);
    R(28) = (0 + 0x80430000u);
    R(29) = (0 + 1);
L_808B6E20:;
    R(3) = R(25) |R(25);
    GM_CALLV(0x808B6E28u, 0x8005F900u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (R(27) + 0); stfs(base, ea_, ctx->f[31].d); }
    st32(base, (R(26) + 0), R(25));
    if ((CR_BIT(ctx, 2))) { goto L_808B6E70; }
    R(0) = R(25) & 0xFFu;
    R(4) = ld8(base, (R(28) + -25432));
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808B6E70; }
    R(0) = ld32(base, (R(30) + 1024));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_808B6E64; }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 0); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B6E6C;
L_808B6E64:;
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 0); stfs(base, ea_, ctx->f[0].d); }
L_808B6E6C:;
    R(31) = (R(31) + 1);
L_808B6E70:;
    R(25) = (R(25) + 1);
    R(26) = (R(26) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
    R(27) = (R(27) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808B6E20; }
    R(3) = (f + 8);
    R(4) = (f + 24);
    R(8) = (0 + 0);
L_808B6E90:;
    R(9) = (R(8) + 1);
    R(5) = (f + 8);
    R(7) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(6) = (f + 24);
    { uint32_t a_ = R(9); R(0) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
    R(5) = R(5) + R(7);
    R(6) = R(6) + R(7);
    ctx->ctr = R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(9), 4);
    if ((!CR_BIT(ctx, 0))) { goto L_808B6EF0; }
L_808B6EB8:;
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_808B6EE0; }
    R(7) = ld32(base, (R(4) + 0));
    R(0) = ld32(base, (R(6) + 0));
    st32(base, (R(4) + 0), R(0));
    { uint32_t ea_ = (R(3) + 0); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(6) + 0), R(7));
    { uint32_t ea_ = (R(5) + 0); stfs(base, ea_, ctx->f[1].d); }
L_808B6EE0:;
    R(5) = (R(5) + 4);
    R(6) = (R(6) + 4);
    R(9) = (R(9) + 1);
    ctx->ctr--;
    if ((ctx->ctr != 0)) { GM_LOOP(); goto L_808B6EB8; }
L_808B6EF0:;
    R(8) = (R(8) + 1);
    R(4) = (R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 3);
    R(3) = (R(3) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808B6E90; }
    R(6) = ld32(base, (f + 24));
    R(3) = R(31) |R(31);
    R(5) = ld32(base, (f + 28));
    R(4) = ld32(base, (f + 32));
    R(0) = ld32(base, (f + 36));
    st32(base, (R(30) + 988), R(6));
    st32(base, (R(30) + 992), R(5));
    st32(base, (R(30) + 996), R(4));
    st32(base, (R(30) + 1000), R(0));
    R(11) = (f + 80);
    R(0) = lr;
}

/* fn_2_1497A0 (fn_2_1497A0, 272 bytes) */
static void bs_m_8b6f50(GM_CTX) {
    GM_FN(0x808B6F50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(8) = (0 + 0);
    R(5) = (0 + 0);
    R(0) = (0 + 8);
    R(6) = (f + 8);
    ctx->ctr = R(0);
    R(7) = (R(3) + 8);
L_808B6F80:;
    R(0) = ld32(base, (R(3) + 1004));
    st32(base, (R(6) + 0), R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6F9C; }
    R(4) = ld32(base, (R(6) + 0));
    R(0) = (R(4) + 1);
    st32(base, (R(6) + 0), R(0));
L_808B6F9C:;
    R(0) = ld32(base, (R(3) + 1008));
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6FB4; }
    R(4) = ld32(base, (R(6) + 0));
    R(0) = (R(4) + 1);
    st32(base, (R(6) + 0), R(0));
L_808B6FB4:;
    R(0) = ld32(base, (R(7) + 1004));
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6FCC; }
    R(4) = ld32(base, (R(6) + 0));
    R(0) = (R(4) + 1);
    st32(base, (R(6) + 0), R(0));
L_808B6FCC:;
    R(0) = ld32(base, (R(7) + 1008));
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6FE4; }
    R(4) = ld32(base, (R(6) + 0));
    R(0) = (R(4) + 1);
    st32(base, (R(6) + 0), R(0));
L_808B6FE4:;
    R(0) = ld32(base, (R(7) + 1012));
    cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808B6FFC; }
    R(4) = ld32(base, (R(6) + 0));
    R(0) = (R(4) + 1);
    st32(base, (R(6) + 0), R(0));
L_808B6FFC:;
    R(6) = (R(6) + 4);
    R(8) = (R(8) + 1);
    ctx->ctr--;
    if ((ctx->ctr != 0)) { GM_LOOP(); goto L_808B6F80; }
    R(30) = (0 + 0x80940000u);
    R(31) = (f + 8);
    R(30) = (R(30) + -17456);
    R(29) = (0 + 0);
L_808B7018:;
    R(3) = (0 + 16);
    GM_CALLV(0x808B7020u, 0x800B2EE0u, 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = ld32(base, (R(30) + R(0)));
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = ld32(base, (R(31) + R(0)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 0))) { goto L_808B7044; }
    R(29) = (R(29) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 30);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_808B7018; }
L_808B7044:;
    R(0) = lr;
}

/* fn_2_1498B0 (fn_2_1498B0, 560 bytes) */
static void bs_m_8b7060(GM_CTX) {
    GM_FN(0x808B7060); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    R(6) = ld32(base, (R(4) + 980));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 1);
    if ((CR_BIT(ctx, 1))) { goto L_808B708C; }
    R(5) = (0 + 0);
L_808B708C:;
    cr_cmp_u(ctx, 0, R(5), 0x7u);
    if ((CR_BIT(ctx, 1))) { goto L_808B7264; }
    R(3) = (0 + 0x80980000u);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + -5692);
    R(3) = ld32(base, (R(3) + R(0)));
    ctx->ctr = R(3);
    { switch (ctx->ctr) { case 0x808B70ACu: goto L_808B70AC; case 0x808B70D8u: goto L_808B70D8; case 0x808B7104u: goto L_808B7104; case 0x808B7144u: goto L_808B7144; case 0x808B7184u: goto L_808B7184; case 0x808B71C0u: goto L_808B71C0; case 0x808B71FCu: goto L_808B71FC; case 0x808B7238u: goto L_808B7238; default: rt_fatal("808B7060: jump table target %08X", ctx->ctr); return; } }
L_808B70AC:;
    R(5) = ld32(base, (R(30) + 988));
    R(4) = R(30) |R(30);
    R(3) = (f + 92);
    GM_CALLV(0x808B70BCu, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 92); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 96); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 100); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B70D8:;
    R(5) = ld32(base, (R(30) + 992));
    R(4) = R(30) |R(30);
    R(3) = (f + 80);
    GM_CALLV(0x808B70E8u, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 84); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 88); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B7104:;
    { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFEu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_808B7110; }
    R(0) = (0 + 0);
L_808B7110:;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(30) |R(30);
    R(5) = R(30) + R(0);
    R(3) = (f + 68);
    R(5) = ld32(base, (R(5) + 988));
    GM_CALLV(0x808B7128u, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B7144:;
    { uint32_t a_ = R(6); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_808B7150; }
    R(0) = (0 + 0);
L_808B7150:;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(30) |R(30);
    R(5) = R(30) + R(0);
    R(3) = (f + 56);
    R(5) = ld32(base, (R(5) + 988));
    GM_CALLV(0x808B7168u, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B7184:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B718Cu, 0x808B7390u, 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(30) |R(30);
    R(5) = R(30) + R(0);
    R(3) = (f + 44);
    R(5) = ld32(base, (R(5) + 988));
    GM_CALLV(0x808B71A4u, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B71C0:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B71C8u, 0x808B7470u, 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(30) |R(30);
    R(5) = R(30) + R(0);
    R(3) = (f + 32);
    R(5) = ld32(base, (R(5) + 988));
    GM_CALLV(0x808B71E0u, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B71FC:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B7204u, 0x808B7520u, 0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(30) |R(30);
    R(5) = R(30) + R(0);
    R(3) = (f + 20);
    R(5) = ld32(base, (R(5) + 988));
    GM_CALLV(0x808B721Cu, 0x808B7290u, 0);
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_808B7264;
L_808B7238:;
    R(5) = ld32(base, (R(30) + 988));
    R(4) = R(30) |R(30);
    R(6) = ld32(base, (R(30) + 992));
    R(3) = (f + 8);
    GM_CALLV(0x808B724Cu, 0x808B72E0u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
L_808B7264:;
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(31) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + -17392); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_149AE0 (fn_2_149AE0, 72 bytes) */
static void bs_m_8b7290(GM_CTX) {
    GM_FN(0x808B7290); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = R(5) |R(5);
    GM_CALLV(0x808B72ACu, 0x8005F900u, 0);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_149E20 (fn_2_149E20, 4 bytes) */
static void bs_m_8b75d0(GM_CTX) {
    GM_TAIL(0x808B6D70u, 0); return;
}

/* fn_2_149E40 (fn_2_149E40, 216 bytes) */
static void bs_m_8b75f0(GM_CTX) {
    GM_FN(0x808B75F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 1028));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808B762C; }
    GM_CALLV(0x808B7618u, 0x808B6C40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808B762C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B7628u, 0x808B6D70u, 0);
    goto L_808B76B0;
L_808B762C:;
    R(3) = ld32(base, (R(30) + 976));
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(30) + 976), R(0));
    if ((CR_BIT(ctx, 1))) { goto L_808B76B0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B7644u, 0x808B6DE0u, 0);
    st32(base, (R(30) + 980), R(3));
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B7650u, 0x808B6F50u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(3) = (f + 20);
    GM_CALLV(0x808B7664u, 0x808B7060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (f + 20);
    GM_CALLV(0x808B7670u, 0x808B6940u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808B769C; }
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1120); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 1124); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1128); stfs(base, ea_, ctx->f[0].d); }
L_808B769C:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x808B76A8u, 0x808B6D40u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808B76B0u, 0x808B6DA0u, 0);
L_808B76B0:;
    R(0) = lr;
}

/* fn_2_149F80 (fn_2_149F80, 268 bytes) */
static void bs_m_8b7730(GM_CTX) {
    GM_FN(0x808B7730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -5704);
    R(3) = (R(7) + 272);
    R(6) = (R(7) + 284);
    R(5) = (R(7) + 296);
    R(4) = (R(7) + 308);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 272));
    R(10) = ld32(base, (R(7) + 284));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -2312);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 296));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B77B4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -2312);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -5360);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808B0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 30784);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -2328);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -2312), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B7820u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_14A260 (fn_2_14A260, 12 bytes) */
static void bs_m_8b7a10(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_14A270 (fn_2_14A270, 12 bytes) */
static void bs_m_8b7a20(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}

/* fn_2_14AEF0 (fn_2_14AEF0, 480 bytes) */
static void bs_m_8b86a0(GM_CTX) {
    GM_FN(0x808B86A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -5304);
    R(5) = (R(29) + 264);
    R(11) = ld32(base, (R(29) + 264));
    R(4) = (R(29) + 276);
    R(3) = (R(29) + 288);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + -2264);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 336);
    R(8) = ld32(base, (R(29) + 276));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 288));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 44), R(11));
    st32(base, (f + 48), R(10));
    st32(base, (f + 52), R(9));
    st32(base, (f + 56), R(8));
    st32(base, (f + 60), R(7));
    st32(base, (f + 64), R(6));
    st32(base, (f + 68), R(5));
    st32(base, (f + 72), R(4));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808B8720u, 0x808B7A10u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x808B8730u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80980000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -4904);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x808C0000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -30496);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 0);
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 12), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x808B879Cu, 0x8076D820u, 0);
    R(5) = (R(29) + 300);
    R(4) = (R(29) + 312);
    R(3) = (R(29) + 324);
    R(11) = ld32(base, (R(29) + 300));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 368);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 312));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 324));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 8), R(11));
    st32(base, (f + 12), R(10));
    st32(base, (f + 16), R(9));
    st32(base, (f + 20), R(8));
    st32(base, (f + 24), R(7));
    st32(base, (f + 28), R(6));
    st32(base, (f + 32), R(5));
    st32(base, (f + 36), R(4));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B87F8u, 0x808B7A20u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x808B8808u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -30496);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 20));
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 76), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x808B8868u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_14BB90 (fn_2_14BB90, 636 bytes) */
static void bs_m_8b9340(GM_CTX) {
    GM_FN(0x808B9340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -4800);
    R(3) = (R(29) + 240);
    R(27) = ld32(base, (R(29) + 240));
    R(6) = (R(29) + 252);
    R(5) = (R(29) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -2136);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 348);
    R(10) = ld32(base, (R(29) + 252));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808B93C4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -4356);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -27200);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B942Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 276);
    R(6) = (R(29) + 288);
    R(5) = (R(29) + 300);
    R(27) = ld32(base, (R(29) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 380);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808B948Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -27200);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B94E8u, 0x8076D820u, 0);
    R(3) = (R(29) + 312);
    R(6) = (R(29) + 324);
    R(5) = (R(29) + 336);
    R(27) = ld32(base, (R(29) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 412);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 336));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808B9548u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -27200);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808B95A4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_14CD60 (fn_2_14CD60, 448 bytes) */
static void bs_m_8ba510(GM_CTX) {
    GM_FN(0x808BA510); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -4304);
    R(3) = (R(29) + 240);
    R(27) = ld32(base, (R(29) + 240));
    R(6) = (R(29) + 252);
    R(5) = (R(29) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -1944);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 312);
    R(10) = ld32(base, (R(29) + 252));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808BA594u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + -3912);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -22832);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BA5FCu, 0x8076D820u, 0);
    R(3) = (R(29) + 276);
    R(6) = (R(29) + 288);
    R(5) = (R(29) + 300);
    R(27) = ld32(base, (R(29) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 352);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BA65Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -22832);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BA6B8u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_14D2F0 (fn_2_14D2F0, 268 bytes) */
static void bs_m_8baaa0(GM_CTX) {
    GM_FN(0x808BAAA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -3856);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -1800);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BAB24u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -1800);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -3540);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -21584);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -1816);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -1800), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BAB90u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_14DD70 (fn_2_14DD70, 268 bytes) */
static void bs_m_8bb520(GM_CTX) {
    GM_FN(0x808BB520); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -3240);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -1728);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BB5A4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -1728);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -2924);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -18896);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -1744);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -1728), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BB610u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_14E9D0 (fn_2_14E9D0, 320 bytes) */
static void bs_m_8bc180(GM_CTX) {
    GM_FN(0x808BC180); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + -2648);
    R(3) = (R(7) + 288);
    R(31) = (0 + 0x809A0000u);
    R(6) = (R(7) + 300);
    R(5) = (R(7) + 312);
    R(4) = (R(7) + 324);
    R(31) = (R(31) + -1680);
    R(29) = ld32(base, (R(7) + 288));
    R(10) = ld32(base, (R(7) + 300));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(31) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 312));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 24), R(29));
    st32(base, (f + 28), R(12));
    st32(base, (f + 32), R(11));
    st32(base, (f + 36), R(10));
    st32(base, (f + 40), R(9));
    st32(base, (f + 44), R(8));
    st32(base, (f + 48), R(7));
    st32(base, (f + 52), R(6));
    st32(base, (f + 56), R(0));
    GM_CALLV(0x808BC208u, 0x8015F7C0u, 0);
    R(29) = (0 + 0x80980000u);
    R(3) = (R(31) + 16);
    R(30) = ld32(base, (f + 48));
    R(29) = (R(29) + -2292);
    R(12) = ld32(base, (f + 52));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 56));
    R(4) = (R(4) + -15680);
    R(10) = ld32(base, (f + 36));
    R(5) = (R(31) + 0);
    R(9) = ld32(base, (f + 40));
    R(8) = ld32(base, (f + 44));
    R(7) = ld32(base, (f + 24));
    R(6) = ld32(base, (f + 28));
    R(0) = ld32(base, (f + 32));
    st32(base, (R(31) + 16), R(29));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BC270u, 0x8076D820u, 0);
    R(3) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -17072); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 64);
    { uint32_t ea_ = (R(4) + -17076); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 64); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[1].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
}

/* fn_2_1501B0 (fn_2_1501B0, 1952 bytes) */
static void bs_m_8bd960(GM_CTX) {
    GM_FN(0x808BD960); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 400);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + -1584);
    R(3) = (R(29) + 456);
    R(27) = ld32(base, (R(29) + 456));
    R(6) = (R(29) + 468);
    R(5) = (R(29) + 480);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -1584);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 816);
    R(10) = ld32(base, (R(29) + 468));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 480));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(27));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x808BD9E4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 356));
    R(30) = (R(30) + -420);
    R(12) = ld32(base, (f + 360));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 364));
    R(4) = (R(31) + -7936);
    R(10) = ld32(base, (f + 344));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDA4Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 492);
    R(6) = (R(29) + 504);
    R(5) = (R(29) + 516);
    R(27) = ld32(base, (R(29) + 492));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 848);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 504));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 516));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(27));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x808BDAACu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDB08u, 0x8076D820u, 0);
    R(3) = (R(29) + 528);
    R(6) = (R(29) + 540);
    R(5) = (R(29) + 552);
    R(27) = ld32(base, (R(29) + 528));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 884);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 540));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 552));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(27));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x808BDB68u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDBC4u, 0x8076D820u, 0);
    R(3) = (R(29) + 564);
    R(6) = (R(29) + 576);
    R(5) = (R(29) + 588);
    R(27) = ld32(base, (R(29) + 564));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 920);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 576));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 588));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x808BDC24u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 208), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDC80u, 0x8076D820u, 0);
    R(3) = (R(29) + 600);
    R(6) = (R(29) + 612);
    R(5) = (R(29) + 624);
    R(27) = ld32(base, (R(29) + 600));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 960);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 612));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 624));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x808BDCE0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 272), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDD3Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 636);
    R(6) = (R(29) + 648);
    R(5) = (R(29) + 660);
    R(27) = ld32(base, (R(29) + 636));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 996);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 648));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 660));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x808BDD9Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 336), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDDF8u, 0x8076D820u, 0);
    R(3) = (R(29) + 672);
    R(6) = (R(29) + 684);
    R(5) = (R(29) + 696);
    R(27) = ld32(base, (R(29) + 672));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1032);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 684));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 696));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808BDE58u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 400), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDEB4u, 0x8076D820u, 0);
    R(3) = (R(29) + 708);
    R(6) = (R(29) + 720);
    R(5) = (R(29) + 732);
    R(27) = ld32(base, (R(29) + 708));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1064);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 464);
    R(10) = ld32(base, (R(29) + 720));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 732));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808BDF14u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 464);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 448);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 464), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BDF70u, 0x8076D820u, 0);
    R(3) = (R(29) + 744);
    R(6) = (R(29) + 756);
    R(5) = (R(29) + 768);
    R(27) = ld32(base, (R(29) + 744));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1100);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 528);
    R(10) = ld32(base, (R(29) + 756));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 768));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808BDFD0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 528);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -7936);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 512);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 528), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BE02Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 780);
    R(6) = (R(29) + 792);
    R(5) = (R(29) + 804);
    R(27) = ld32(base, (R(29) + 780));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1132);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 592);
    R(10) = ld32(base, (R(29) + 792));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 804));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BE08Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 592);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -7936);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 576);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 592), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BE0E8u, 0x8076D820u, 0);
    R(11) = (f + 400);
    R(0) = lr;
}

/* fn_2_150F40 (fn_2_150F40, 636 bytes) */
static void bs_m_8be6f0(GM_CTX) {
    GM_FN(0x808BE6F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(28) = (0 + 0x80980000u);
    R(29) = (0 + 0x809A0000u);
    R(28) = (R(28) + -368);
    R(3) = (R(28) + 240);
    R(27) = ld32(base, (R(28) + 240));
    R(6) = (R(28) + 252);
    R(5) = (R(28) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + -920);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 352);
    R(10) = ld32(base, (R(28) + 252));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808BE774u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 104);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -5776);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BE7DCu, 0x8076D820u, 0);
    R(3) = (R(28) + 276);
    R(6) = (R(28) + 288);
    R(5) = (R(28) + 300);
    R(27) = ld32(base, (R(28) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 392);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808BE83Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -5776);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BE898u, 0x8076D820u, 0);
    R(3) = (R(28) + 312);
    R(6) = (R(28) + 324);
    R(5) = (R(28) + 336);
    R(27) = ld32(base, (R(28) + 312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 436);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 336));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BE8F8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -5776);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BE954u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_151510 (fn_2_151510, 268 bytes) */
static void bs_m_8becc0(GM_CTX) {
    GM_FN(0x808BECC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + 160);
    R(3) = (R(7) + 240);
    R(6) = (R(7) + 252);
    R(5) = (R(7) + 264);
    R(4) = (R(7) + 276);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 240));
    R(10) = ld32(base, (R(7) + 252));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + -712);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BED44u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + -712);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 472);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -4656);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + -728);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + -712), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BEDB0u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_151CA0 (fn_2_151CA0, 448 bytes) */
static void bs_m_8bf450(GM_CTX) {
    GM_FN(0x808BF450); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 528);
    R(3) = (R(29) + 240);
    R(27) = ld32(base, (R(29) + 240));
    R(6) = (R(29) + 252);
    R(5) = (R(29) + 264);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -664);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 312);
    R(10) = ld32(base, (R(29) + 252));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 264));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808BF4D4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 896);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -2544);
    R(10) = ld32(base, (f + 56));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BF53Cu, 0x8076D820u, 0);
    R(3) = (R(29) + 276);
    R(6) = (R(29) + 288);
    R(5) = (R(29) + 300);
    R(27) = ld32(base, (R(29) + 276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 340);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 300));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808BF59Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -2544);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 64);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808BF5F8u, 0x8076D820u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}

/* fn_2_151FE0 (fn_2_151FE0, 156 bytes) */
static void bs_m_8bf790(GM_CTX) {
    GM_FN(0x808BF790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1216);
    GM_CALLV(0x808BF7ACu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808BF810; }
    GM_CALLV(0x808BF7BCu, 0x80066FC0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(30) + 980);
    R(4) = (R(4) + 1104);
    st32(base, (R(30) + 96), R(4));
    GM_CALLV(0x808BF7D0u, 0x80069020u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 1008), R(31));
    R(3) = (R(30) + 1012);
    GM_CALLV(0x808BF7E0u, 0x80169CD0u, 0);
    st32(base, (R(30) + 1076), R(31));
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27176);
    st32(base, (R(30) + 1080), R(3));
    R(3) = (R(30) + 1092);
    st32(base, (R(30) + 1084), R(31));
    st32(base, (R(30) + 1088), R(31));
    GM_CALLV(0x808BF800u, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27272);
    st32(base, (R(30) + 1080), R(3));
    st32(base, (R(30) + 1120), R(31));
L_808BF810:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_152120 (fn_2_152120, 580 bytes) */
static void bs_m_8bf8d0(GM_CTX) {
    GM_FN(0x808BF8D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x43300000u);
    R(31) = (0 + 0x809A0000u);
    R(31) = (R(31) + -536);
    R(30) = R(3) |R(3);
    R(29) = (0 + 0x80940000u);
    R(29) = (R(29) + -16808);
    { uint32_t ea_ = (R(29) + 68); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(8) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(8), 20) & 0x3u;
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    R(6) = rotl32(R(8), 24) & 0xFu;
    R(5) = R(8) & 0xFu;
    R(4) = rotl32(R(8), 8) & 0xFFu;
    st32(base, (f + 40), R(7));
    R(28) = rotl32(R(8), 28) & 0xFu;
    st32(base, (f + 48), R(7));
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1124); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 1128); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 1132); stfs(base, ea_, ctx->f[3].d); }
    st8(base, (R(3) + 840), R(6));
    st32(base, (R(3) + 1200), R(5));
    st32(base, (R(3) + 1196), R(4));
    { uint32_t ea_ = (R(3) + 1184); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 1204), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808BF968; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 1204), R(0));
L_808BF968:;
    { uint32_t ea_ = (R(29) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808BF970u, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(30) + 1160); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808BF97Cu, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(30) + 1164); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808BF988u, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(30) + 1168); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808BF994u, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(30) + 1172); stfs(base, ea_, ctx->f[1].d); }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808BF9A0u, 0x808BFC70u, 0);
    R(0) = ld32(base, (R(30) + 1200));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808BF9F0; }
    st32(base, (f + 44), R(28));
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 52), R(28));
    { uint32_t ea_ = (R(29) + 88); ctx->f[4].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 48); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(29) + 80); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(30) + 1156); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1152); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 1148); stfs(base, ea_, ctx->f[0].d); }
    goto L_808BFA30;
L_808BF9F0:;
    st32(base, (f + 44), R(28));
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 52), R(28));
    { uint32_t ea_ = (R(29) + 88); ctx->f[4].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 48); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(29) + 80); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(30) + 1156); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1152); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 1148); stfs(base, ea_, ctx->f[0].d); }
L_808BFA30:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(6) = (R(29) + 56);
    R(3) = ld32(base, (R(3) + -24320));
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(8) = ld32(base, (R(30) + 1204));
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(0) = (R(8) + 3);
    { uint32_t ea_ = (R(6) + R(7)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (f + 33), R(5));
    st8(base, (f + 32), R(0));
    GM_CALLV(0x808BFA80u, 0x800EB5C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    st32(base, (R(30) + 1188), R(3));
    if ((!CR_BIT(ctx, 2))) { goto L_808BFAB0; }
    R(0) = (0 + 2);
    st32(base, (R(30) + 1200), R(0));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 16);
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFAACu, ctx->ctr, 0);
    goto L_808BFAF0;
L_808BFAB0:;
    R(0) = ld32(base, (R(30) + 1200));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808BFAD8; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 80);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFAD4u, ctx->ctr, 0);
    goto L_808BFAF0;
L_808BFAD8:;
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(4) = (R(31) + 144);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFAF0u, ctx->ctr, 0);
L_808BFAF0:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_152370 (fn_2_152370, 216 bytes) */
static void bs_m_8bfb20(GM_CTX) {
    GM_FN(0x808BFB20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 1192));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808BFB48; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 1192), R(0));
L_808BFB48:;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFB58u, ctx->ctr, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = ld32(base, (R(31) + 1188));
    R(3) = ld32(base, (R(3) + -24320));
    R(4) = (R(31) + 172);
    GM_CALLV(0x808BFB6Cu, 0x800EBB70u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808BFB74u, 0x808C0040u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808BFB7Cu, 0x808BFDC0u, 0);
    R(12) = ld32(base, (R(31) + 1080));
    R(3) = (R(31) + 1080);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFB90u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 1132); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1128); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 1136); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 1140); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 1144); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x808BFBD4u, 0x808C0220u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808BFBE0u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_152450 (fn_2_152450, 48 bytes) */
static void bs_m_8bfc00(GM_CTX) {
    GM_FN(0x808BFC00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1012; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808BFC1Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_152480 (fn_2_152480, 52 bytes) */
static void bs_m_8bfc30(GM_CTX) {
    GM_FN(0x808BFC30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = R(3) |R(3);
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -24320));
    R(4) = ld32(base, (R(4) + 1188));
    GM_CALLV(0x808BFC50u, 0x800EBB30u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_1524C0 (fn_2_1524C0, 328 bytes) */
static void bs_m_8bfc70(GM_CTX) {
    GM_FN(0x808BFC70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(30) = (0 + 0x80980000u);
    R(30) = (R(30) + 952);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 980);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x808BFCB0u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(30) + 108);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(30) + 136);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808BFCC8u, 0x800DF180u, 0);
    R(0) = ld32(base, (R(29) + 1204));
    R(4) = (R(30) + 84);
    st32(base, (R(29) + 1008), R(3));
    R(3) = (R(29) + 1008);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x808BFCE4u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1012);
    R(4) = (f + 16);
    R(5) = (R(29) + 980);
    R(6) = (0 + 548);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x808BFD08u, 0x80169D90u, 0);
    R(3) = (R(29) + 1012);
    GM_CALLV(0x808BFD10u, 0x80064BF0u, 0);
    R(0) = ld32(base, (R(29) + 1204));
    R(4) = (R(30) + 96);
    R(3) = (R(29) + 1008);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x808BFD28u, 0x8023A270u, 0);
    st32(base, (R(29) + 1076), R(3));
    R(4) = (f + 12);
    R(5) = (f + 8);
    R(6) = (R(29) + 980);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 1080);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    st32(base, (f + 12), R(31));
    GM_CALLV(0x808BFD50u, 0x80167420u, 0);
    R(0) = ld32(base, (R(29) + 1076));
    R(3) = (R(29) + 1080);
    st32(base, (f + 20), R(0));
    R(4) = (R(29) + 1012);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x808BFD70u, 0x80167800u, 0);
    R(4) = (0 + 0x80940000u);
    R(3) = (R(29) + 1012);
    { uint32_t ea_ = (R(4) + -16712); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1080);
    GM_CALLV(0x808BFD84u, 0x80169F80u, 0);
    R(3) = (R(29) + 1012);
    R(4) = (0 + -1);
    R(5) = (0 + 133);
    GM_CALLV(0x808BFD94u, 0x8016A2A0u, 0);
    R(3) = (R(29) + 980);
    GM_CALLV(0x808BFD9Cu, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_152610 (fn_2_152610, 628 bytes) */
static void bs_m_8bfdc0(GM_CTX) {
    GM_FN(0x808BFDC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 24);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -16808);
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 24), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 26), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 32);
    st16(base, (f + 28), R(0));
    GM_CALLV(0x808BFE34u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 40); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(29) + 124);
    { uint32_t ea_ = (f + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808BFE48u, 0x801C0BD0u, 0);
    { uint32_t ea_ = (R(29) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 144);
    { uint32_t ea_ = (R(29) + 224); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 228); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x808BFE5Cu, 0x801C0C60u, 0);
    R(3) = (R(29) + 124);
    R(4) = (f + 144);
    R(5) = R(3) |R(3);
    GM_CALLV(0x808BFE6Cu, 0x801C0540u, 0);
    R(0) = ld32(base, (R(29) + 1192));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808BFE94; }
    { uint32_t ea_ = (R(30) + 72); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1184);
    { uint32_t ea_ = (R(30) + 100); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 104); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 108); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x808BFE90u, 0x8015F140u, 0);
    goto L_808BFEAC;
L_808BFE94:;
    { uint32_t ea_ = (R(30) + 96); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1184);
    { uint32_t ea_ = (R(30) + 112); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    { uint32_t ea_ = (R(30) + 116); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x808BFEACu, 0x8015F140u, 0);
L_808BFEAC:;
    { uint32_t ea_ = (R(29) + 1160); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (R(30) + 20);
    { uint32_t ea_ = (R(30) + 20); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(3) = (R(29) + 124);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (R(31) + 16); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(4) = (f + 20);
    { uint32_t ea_ = (f + 192); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 196));
    st16(base, (f + 20), R(0));
    GM_CALLV(0x808BFED8u, 0x8016EEF0u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d - ctx->f[30].d);
    { uint32_t ea_ = (R(29) + 1184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 96); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 96);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d + ctx->f[0].d);
    GM_CALLV(0x808BFEF8u, 0x801C0C60u, 0);
    R(3) = (R(29) + 124);
    R(4) = (f + 96);
    R(5) = R(3) |R(3);
    GM_CALLV(0x808BFF08u, 0x801C0540u, 0);
    { uint32_t ea_ = (R(29) + 1160); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 124);
    R(4) = (f + 16);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 200); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 204));
    st16(base, (f + 16), R(0));
    GM_CALLV(0x808BFF2Cu, 0x8016EEF0u, 0);
    { uint32_t ea_ = (R(31) + 4); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(3) = (R(29) + 124);
    { uint32_t ea_ = (R(31) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 12);
    { uint32_t ea_ = (R(29) + 1164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(29) + 1184); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(29) + 1160); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (R(31) + 24); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 208); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 212));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[2].d);
    { uint32_t ea_ = (R(29) + 1160); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 12), R(0));
    GM_CALLV(0x808BFF7Cu, 0x8016EEF0u, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d - ctx->f[31].d);
    { uint32_t ea_ = (R(29) + 1184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 96); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 48);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d + ctx->f[0].d);
    GM_CALLV(0x808BFF9Cu, 0x801C0C60u, 0);
    R(3) = (R(29) + 124);
    R(4) = (f + 48);
    R(5) = R(3) |R(3);
    GM_CALLV(0x808BFFACu, 0x801C0540u, 0);
    { uint32_t ea_ = (R(29) + 1164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 124);
    R(4) = (f + 8);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 216); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 220));
    st16(base, (f + 8), R(0));
    GM_CALLV(0x808BFFCCu, 0x8016EEF0u, 0);
    { uint32_t ea_ = (R(31) + 12); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(29) + 1012);
    { uint32_t ea_ = (R(31) + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (R(29) + 124);
    { uint32_t ea_ = (R(29) + 1184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(29) + 1164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 1164); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808BFFFCu, 0x8016A170u, 0);
    R(3) = (R(29) + 1012);
    R(4) = (0 + 0);
    GM_CALLV(0x808C0008u, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_152890 (fn_2_152890, 260 bytes) */
static void bs_m_8c0040(GM_CTX) {
    GM_FN(0x808C0040); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(31) = (0 + 0x80940000u);
    R(27) = R(3) |R(3);
    R(31) = (R(31) + -16688);
    R(29) = (0 + 0);
    R(28) = (0 + 0);
    R(30) = (0 + 0x80430000u);
    goto L_808C00FC;
L_808C0070:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C0114; }
    R(0) = ld8(base, (R(3) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_808C008C; }
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_808C00FC; }
L_808C008C:;
    R(3) = R(28) |R(28);
    R(4) = (0 + 126);
    GM_CALLV(0x808C0098u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C00FC; }
    { uint32_t ea_ = (R(28) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (f + 8);
    R(3) = ld32(base, (R(30) + -24320));
    { uint32_t ea_ = (R(28) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    R(6) = ld32(base, (R(27) + 1188));
    R(7) = ld8(base, (R(28) + 911));
    GM_CALLV(0x808C00C8u, 0x800EBAB0u, 0);
    R(0) = (int8_t)R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if ((CR_BIT(ctx, 2))) { goto L_808C00FC; }
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x808C00E8u, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(0);
    R(0) = ld8(base, (R(31) + R(0)));
    R(0) = R(29) |R(0);
    R(29) = R(0) & 0xFFu;
L_808C00FC:;
    R(4) = R(28) |R(28);
    R(3) = (0 + 2);
    GM_CALLV(0x808C0108u, 0x80162DB0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(28) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_808C0070; }
L_808C0114:;
    R(0) = ld8(base, (R(27) + 1208));
    cr_cmp_u(ctx, 0, R(0), R(29));
    if ((CR_BIT(ctx, 2))) { goto L_808C0128; }
    R(0) = (0 + 3);
    st32(base, (R(27) + 1192), R(0));
L_808C0128:;
    st8(base, (R(27) + 1208), R(29));
    R(11) = (f + 48);
    R(0) = lr;
}

/* fn_2_1529A0 (fn_2_1529A0, 200 bytes) */
static void bs_m_8c0150(GM_CTX) {
    { uint32_t ea_ = (R(3) + 1156); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -16808);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_808C017C; }
    { uint32_t ea_ = (R(3) + 1148); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(4) + 124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[0].d);
    goto L_808C0190;
L_808C017C:;
    { uint32_t ea_ = (R(3) + 1152); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(4) + 124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[0].d);
L_808C0190:;
    { uint32_t ea_ = (R(4) + 128); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 112); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808C01AC; }
    ctx->f[3].u = ctx->f[0].u;
L_808C01AC:;
    R(0) = ld8(base, (R(3) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_808C01BC; }
    ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
L_808C01BC:;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
    if ((!CR_BIT(ctx, 2))) { goto L_808C01F0; }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    { uint32_t ea_ = (R(4) + 1148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) return;
    ctx->f[1].u = ctx->f[0].u;
    R(0) = (0 + 1);
    st8(base, (R(3) + 840), R(0));
    return;
L_808C01F0:;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    { uint32_t ea_ = (R(4) + 1148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) return;
    ctx->f[1].u = ctx->f[0].u;
    R(0) = (0 + 0);
    st8(base, (R(3) + 840), R(0));
}

/* fn_2_152A70 (fn_2_152A70, 156 bytes) */
static void bs_m_8c0220(GM_CTX) {
    GM_FN(0x808C0220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 10);
    R(29) = R(3) |R(3);
    R(0) = (int16_t)ld16(base, (R(3) + 1210));
    st16(base, (f + 10), R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(30) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(30) + -16676); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x808C025Cu, 0x80237C40u, 0);
    R(31) = (0 + 0x80940000u);
    R(0) = (int16_t)ld16(base, (R(29) + 1210));
    { uint32_t ea_ = (R(31) + -16672); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 1176); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(30) + -16676); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x808C0288u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(31) + -16672); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (int16_t)ld16(base, (R(29) + 1210));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    R(0) = (R(3) + 1024);
    st16(base, (R(29) + 1210), R(0));
    { uint32_t ea_ = (R(29) + 1180); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_152B50 (fn_2_152B50, 24 bytes) */
static void bs_m_8c0300(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -16736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_152B80 (fn_2_152B80, 52 bytes) */
static void bs_m_8c0330(GM_CTX) {
    GM_FN(0x808C0330); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808C034Cu, 0x808C0150u, 0);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[1].d); }
    R(0) = lr;
}

/* fn_2_152C30 (fn_2_152C30, 128 bytes) */
static void bs_m_8c03e0(GM_CTX) {
    GM_FN(0x808C03E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808C0444; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1080);
    GM_CALLV(0x808C0410u, 0x801676A0u, 0);
    R(3) = (R(30) + 1012);
    R(4) = (0 + -1);
    GM_CALLV(0x808C041Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 980);
    R(4) = (0 + -1);
    GM_CALLV(0x808C0428u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x808C0434u, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808C0444; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808C0444u, 0x80162920u, 0);
L_808C0444:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_152CB0 (fn_2_152CB0, 636 bytes) */
static void bs_m_8c0460(GM_CTX) {
    GM_FN(0x808C0460); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(28) = (0 + 0x80980000u);
    R(29) = (0 + 0x809A0000u);
    R(28) = (R(28) + 952);
    R(3) = (R(28) + 376);
    R(27) = ld32(base, (R(28) + 376));
    R(6) = (R(28) + 388);
    R(5) = (R(28) + 400);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + -536);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 484);
    R(10) = ld32(base, (R(28) + 388));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 400));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808C04E4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 1528);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 1760);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C054Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 412);
    R(6) = (R(28) + 424);
    R(5) = (R(28) + 436);
    R(27) = ld32(base, (R(28) + 412));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 512);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 424));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 436));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808C05ACu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 1760);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C0608u, 0x8076D820u, 0);
    R(3) = (R(28) + 448);
    R(6) = (R(28) + 460);
    R(5) = (R(28) + 472);
    R(27) = ld32(base, (R(28) + 448));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 544);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 460));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 472));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C0668u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 1760);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C06C4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_153BC0 (fn_2_153BC0, 636 bytes) */
static void bs_m_8c1370(GM_CTX) {
    GM_FN(0x808C1370); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(28) = (0 + 0x80980000u);
    R(29) = (0 + 0x809A0000u);
    R(28) = (R(28) + 1584);
    R(3) = (R(28) + 368);
    R(27) = ld32(base, (R(28) + 368));
    R(6) = (R(28) + 380);
    R(5) = (R(28) + 392);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + -344);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 476);
    R(10) = ld32(base, (R(28) + 380));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 392));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808C13F4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 2184);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 5616);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C145Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 404);
    R(6) = (R(28) + 416);
    R(5) = (R(28) + 428);
    R(27) = ld32(base, (R(28) + 404));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 520);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 416));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 428));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808C14BCu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 5616);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C1518u, 0x8076D820u, 0);
    R(3) = (R(28) + 440);
    R(6) = (R(28) + 452);
    R(5) = (R(28) + 464);
    R(27) = ld32(base, (R(28) + 440));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 564);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 452));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 464));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C1578u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 5616);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C15D4u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_153FC0 (fn_2_153FC0, 420 bytes) */
static void bs_m_8c1770(GM_CTX) {
    GM_FN(0x808C1770); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(3) = (0 + 0x20000u);
    R(3) = (R(3) + -23360);
    GM_CALLV(0x808C1790u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(28) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808C18F8; }
    GM_CALLV(0x808C17A0u, 0x80066FC0u, 0);
    R(3) = (0 + 0x80980000u);
    R(27) = (R(28) + 976);
    R(3) = (R(3) + 2256);
    st32(base, (R(28) + 96), R(3));
    R(3) = R(27) |R(27);
    GM_CALLV(0x808C17B8u, 0x80069020u, 0);
    R(29) = (0 + 0);
    st32(base, (R(27) + 28), R(29));
    R(3) = (R(27) + 32);
    GM_CALLV(0x808C17C8u, 0x80169CD0u, 0);
    R(3) = (R(27) + 96);
    GM_CALLV(0x808C17D0u, 0x80169CD0u, 0);
    R(31) = (0 + 0x80330000u);
    R(3) = (R(27) + 172);
    R(31) = (R(31) + -27176);
    st32(base, (R(27) + 160), R(31));
    st32(base, (R(27) + 164), R(29));
    st32(base, (R(27) + 168), R(29));
    GM_CALLV(0x808C17ECu, 0x8016A5E0u, 0);
    R(30) = (0 + 0x80330000u);
    R(3) = (R(27) + 216);
    R(30) = (R(30) + -27272);
    st32(base, (R(27) + 160), R(30));
    st32(base, (R(27) + 200), R(29));
    st32(base, (R(27) + 204), R(31));
    st32(base, (R(27) + 208), R(29));
    st32(base, (R(27) + 212), R(29));
    GM_CALLV(0x808C1810u, 0x8016A5E0u, 0);
    st32(base, (R(27) + 204), R(30));
    R(26) = (R(28) + 1300);
    R(3) = R(26) |R(26);
    st32(base, (R(27) + 244), R(29));
    GM_CALLV(0x808C1824u, 0x80069020u, 0);
    R(3) = (R(26) + 28);
    GM_CALLV(0x808C182Cu, 0x80069020u, 0);
    st32(base, (R(26) + 56), R(29));
    R(27) = (R(26) + 64);
    R(3) = R(27) |R(27);
    st32(base, (R(26) + 60), R(29));
    GM_CALLV(0x808C1840u, 0x8016A010u, 0);
    R(3) = (0 + 0x80950000u);
    R(31) = (0 + 0x80770000u);
    R(3) = (R(3) + 3128);
    R(30) = (0 + 0x80770000u);
    st32(base, (R(27) + 0), R(3));
    R(3) = (R(27) + 72);
    R(4) = (R(31) + -2784);
    R(5) = (R(30) + -3184);
    R(6) = (0 + 12);
    R(7) = (0 + 4400);
    GM_CALLV(0x808C186Cu, 0x802DC9A0u, 0);
    R(3) = (R(27) + 0x10000u);
    R(0) = (0 + -1);
    st32(base, (R(3) + -12664), R(0));
    R(27) = (R(26) + 0x10000u);
    R(0) = (0 + 255);
    st32(base, (R(3) + -12660), R(0));
    R(27) = (R(27) + -12580);
    R(3) = R(27) |R(27);
    GM_CALLV(0x808C1890u, 0x8016A010u, 0);
    R(4) = (0 + 0x80950000u);
    R(3) = (R(27) + 392);
    R(4) = (R(4) + 3160);
    st32(base, (R(27) + 0), R(4));
    R(4) = (R(31) + -2784);
    R(5) = (R(30) + -3184);
    R(6) = (0 + 12);
    R(7) = (0 + 20);
    GM_CALLV(0x808C18B4u, 0x802DC9A0u, 0);
    R(30) = (0 + 0x807B0000u);
    R(31) = (0 + 0x807B0000u);
    R(3) = (R(27) + 752);
    R(6) = (0 + 4);
    R(4) = (R(30) + 17376);
    R(5) = (R(31) + 17184);
    R(7) = (0 + 20);
    GM_CALLV(0x808C18D4u, 0x802DC9A0u, 0);
    R(3) = (R(27) + 832);
    R(4) = (R(30) + 17376);
    R(5) = (R(31) + 17184);
    R(6) = (0 + 4);
    R(7) = (0 + 20);
    GM_CALLV(0x808C18ECu, 0x802DC9A0u, 0);
    R(3) = (R(26) + 0x10000u);
    st32(base, (R(3) + -11520), R(29));
    st32(base, (R(3) + -11516), R(29));
L_808C18F8:;
    R(11) = (f + 32);
    R(3) = R(28) |R(28);
    R(0) = lr;
}

/* fn_2_154170 (fn_2_154170, 224 bytes) */
static void bs_m_8c1920(GM_CTX) {
    GM_FN(0x808C1920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80940000u);
    R(5) = (R(3) + 0x20000u);
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(4) + -16572); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(5) + -23376), R(4));
    R(31) = ld32(base, (R(3) + 4));
    st8(base, (R(5) + -23375), R(0));
    st32(base, (R(5) + -23392), R(4));
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(5) + -23416); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(5) + -23412); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(5) + -23408); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x808C1978u, 0x808C1AC0u, 0);
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x808C1984u, 0x808C1C00u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808C198Cu, 0x808C1D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_808C19B8; }
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -136);
    ctx->ctr = R(12);
    GM_CALLV(0x808C19B4u, ctx->ctr, 0);
    goto L_808C19E4;
L_808C19B8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x808C19C0u, 0x808C1D40u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x808C19C8u, 0x808C1D50u, 0);
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -72);
    ctx->ctr = R(12);
    GM_CALLV(0x808C19E4u, ctx->ctr, 0);
L_808C19E4:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_154250 (fn_2_154250, 80 bytes) */
static void bs_m_8c1a00(GM_CTX) {
    GM_FN(0x808C1A00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x808C1A28u, ctx->ctr, 0);
    R(3) = (R(31) + 976);
    GM_CALLV(0x808C1A30u, 0x800EAA70u, 0);
    R(3) = (R(31) + 1300);
    GM_CALLV(0x808C1A38u, 0x800ECAE0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1542A0 (fn_2_1542A0, 64 bytes) */
static void bs_m_8c1a50(GM_CTX) {
    GM_FN(0x808C1A50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1300);
    GM_CALLV(0x808C1A6Cu, 0x800EDE10u, 0);
    R(3) = (R(31) + 976);
    R(4) = (0 + 90);
    GM_CALLV(0x808C1A78u, 0x800EAB20u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1542E0 (fn_2_1542E0, 40 bytes) */
static void bs_m_8c1a90(GM_CTX) {
    GM_FN(0x808C1A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 1300);
    GM_CALLV(0x808C1AA4u, 0x800EDEB0u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_154310 (fn_2_154310, 308 bytes) */
static void bs_m_8c1ac0(GM_CTX) {
    GM_FN(0x808C1AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80430000u);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -16584);
    R(29) = R(3) |R(3);
    R(3) = ld32(base, (R(31) + -25136));
    GM_CALLV(0x808C1AF8u, 0x800789A0u, 0);
    { uint32_t ea_ = (R(29) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(29) + 0x20000u);
    ctx->f[3].d = frsp(ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[2].u;
    { uint32_t ea_ = (R(4) + -23404); stfs(base, ea_, ctx->f[3].d); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(4) + -23400); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(4) + -23396); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808C1B24u, 0x808C1C30u, 0);
    { uint32_t ea_ = (R(29) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 0x20000u);
    R(4) = ld32(base, (R(31) + -25136));
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(4) + 0x90000u);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(4) + -400); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(3) + -23384); stfs(base, ea_, ctx->f[0].d); }
    R(31) = ld32(base, (R(31) + -25136));
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C1B64u, 0x800789A0u, 0);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C1B70u, 0x80078B40u, 0);
    R(6) = (R(29) + 0x20000u);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
    { uint32_t ea_ = (R(6) + -23384); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 976);
    { uint32_t ea_ = (R(30) + 16); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(6) + -23388); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(30) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 90);
    { uint32_t ea_ = (R(6) + -23384); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[4].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(6) = ld8(base, (R(6) + -23375));
    GM_CALLV(0x808C1BB4u, 0x800EAA00u, 0);
    R(4) = (R(29) + 0x20000u);
    { uint32_t ea_ = (R(30) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = ld32(base, (R(4) + -23392));
    R(3) = (R(29) + 1300);
    R(6) = ld8(base, (R(4) + -23376));
    R(4) = (R(29) + 172);
    GM_CALLV(0x808C1BD0u, 0x800EBBE0u, 0);
    R(0) = lr;
}

/* fn_2_154450 (fn_2_154450, 36 bytes) */
static void bs_m_8c1c00(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(0) = (0 + 1);
    R(4) = ld32(base, (R(4) + -25136));
    R(4) = (R(4) + 0x90000u);
    st8(base, (R(4) + 44), R(0));
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 32));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_154480 (fn_2_154480, 32 bytes) */
static void bs_m_8c1c30(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(4) + -25136));
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(3) + -316); stfs(base, ea_, ctx->f[1].d); }
    R(3) = ld32(base, (R(4) + -25136));
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(3) + -312); stfs(base, ea_, ctx->f[1].d); }
}

/* fn_2_1544A0 (fn_2_1544A0, 88 bytes) */
static void bs_m_8c1c50(GM_CTX) {
    R(5) = (R(3) + 0x20000u);
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -16568); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(6) = (R(3) + 0x10000u);
    { uint32_t ea_ = (R(5) + -23412); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0x80430000u);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(5) + -23384); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    { uint32_t ea_ = (R(6) + -10364); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 1228); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 1284); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(4) + -25136));
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(3) + -316); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + -312); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(4) + -25136));
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(3) + -316); stfs(base, ea_, ctx->f[1].d); }
}

/* fn_2_154500 (fn_2_154500, 80 bytes) */
static void bs_m_8c1cb0(GM_CTX) {
    GM_FN(0x808C1CB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 0x20000u);
    R(4) = (f + 8);
    R(0) = ld16(base, (R(3) + -23368));
    R(0) = rotl32(R(0), 9) & 0xFE00u;
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + -16560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x808C1CE4u, 0x80237BD0u, 0);
    R(3) = (0 + 0x80940000u);
    R(0) = lr;
    { uint32_t ea_ = (R(3) + -16556); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
}

/* fn_2_154550 (fn_2_154550, 56 bytes) */
static void bs_m_8c1d00(GM_CTX) {
    GM_FN(0x808C1D00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 476);
    R(4) = (0 + 0);
    GM_CALLV(0x808C1D18u, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C1D24; }
    goto L_808C1D28;
L_808C1D24:;
    R(3) = (0 + 0);
L_808C1D28:;
    R(0) = lr;
}

/* fn_2_154590 (fn_2_154590, 16 bytes) */
static void bs_m_8c1d40(GM_CTX) {
    R(3) = (R(3) + 0x20000u);
    R(0) = ld32(base, (R(4) + 0));
    st32(base, (R(3) + -23420), R(0));
}

/* fn_2_1545A0 (fn_2_1545A0, 84 bytes) */
static void bs_m_8c1d50(GM_CTX) {
    GM_FN(0x808C1D50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (R(3) + 0x20000u);
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(4) + -23420));
    GM_CALLV(0x808C1D70u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C1D8C; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 0x20000u);
    { uint32_t ea_ = (R(3) + -23380); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (0 + 1);
    goto L_808C1D90;
L_808C1D8C:;
    R(3) = (0 + 0);
L_808C1D90:;
    R(0) = lr;
}

/* fn_2_154600 (fn_2_154600, 4 bytes) */
static void bs_m_8c1db0(GM_CTX) {

}

/* fn_2_154610 (fn_2_154610, 4 bytes) */
static void bs_m_8c1dc0(GM_CTX) {

}

/* fn_2_154620 (fn_2_154620, 100 bytes) */
static void bs_m_8c1dd0(GM_CTX) {
    GM_FN(0x808C1DD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C1DE8u, 0x808C1D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808C1E20; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C1DFCu, 0x808C1D40u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C1E04u, 0x808C1D50u, 0);
    R(12) = ld32(base, (R(31) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -72);
    ctx->ctr = R(12);
    GM_CALLV(0x808C1E20u, ctx->ctr, 0);
L_808C1E20:;
    R(0) = lr;
}

/* fn_2_154690 (fn_2_154690, 4 bytes) */
static void bs_m_8c1e40(GM_CTX) {

}

/* fn_2_1546B0 (fn_2_1546B0, 128 bytes) */
static void bs_m_8c1e60(GM_CTX) {
    GM_FN(0x808C1E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C1E78u, 0x808C1D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C1E9C; }
    R(12) = ld32(base, (R(31) + 916));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + -8);
    ctx->ctr = R(12);
    GM_CALLV(0x808C1E9Cu, ctx->ctr, 0);
L_808C1E9C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C1EA4u, 0x808C1CB0u, 0);
    R(4) = (R(31) + 0x20000u);
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(4) + -23380); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    GM_CALLV(0x808C1EB8u, 0x808C1C50u, 0);
    R(4) = (R(31) + 0x20000u);
    R(3) = ld16(base, (R(4) + -23368));
    R(0) = (R(3) + 1);
    R(0) = R(0) & 0x7Fu;
    st16(base, (R(4) + -23368), R(0));
    R(0) = lr;
}

/* fn_2_1547B0 (fn_2_1547B0, 352 bytes) */
static void bs_m_8c1f60(GM_CTX) {
    GM_FN(0x808C1F60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(27) = R(3) |R(3);
    R(28) = R(4) |R(4);
    if ((CR_BIT(ctx, 2))) { goto L_808C20A4; }
    { uint32_t a_ = R(3); R(30) = a_ + 0x514u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if ((CR_BIT(ctx, 2))) { goto L_808C2044; }
    R(29) = (R(30) + 0x10000u);
    { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFCEDCu; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_808C1FF4; }
    R(31) = (0 + 0x807B0000u);
    R(3) = (R(29) + 832);
    R(4) = (R(31) + 17184);
    R(5) = (0 + 4);
    R(6) = (0 + 20);
    GM_CALLV(0x808C1FB0u, 0x802DCA98u, 0);
    R(3) = (R(29) + 752);
    R(4) = (R(31) + 17184);
    R(5) = (0 + 4);
    R(6) = (0 + 20);
    GM_CALLV(0x808C1FC4u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80770000u);
    R(3) = (R(29) + 392);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 20);
    GM_CALLV(0x808C1FDCu, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C1FF4; }
    if ((CR_BIT(ctx, 2))) { goto L_808C1FF4; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x808C1FF4u, 0x8016A030u, 0);
L_808C1FF4:;
    { uint32_t a_ = R(30); R(31) = a_ + 0x40u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_808C202C; }
    R(4) = (0 + 0x80770000u);
    R(3) = (R(31) + 72);
    R(4) = (R(4) + -3184);
    R(5) = (0 + 12);
    R(6) = (0 + 4400);
    GM_CALLV(0x808C2014u, 0x802DCA98u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C202C; }
    if ((CR_BIT(ctx, 2))) { goto L_808C202C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808C202Cu, 0x8016A030u, 0);
L_808C202C:;
    R(3) = (R(30) + 28);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2038u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2044u, 0x80069060u, 0);
L_808C2044:;
    { uint32_t a_ = R(27); R(29) = a_ + 0x3D0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_808C2088; }
    R(3) = (R(29) + 204);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2058u, 0x801676A0u, 0);
    R(3) = (R(29) + 160);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2064u, 0x801676A0u, 0);
    R(3) = (R(29) + 96);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2070u, 0x80169D20u, 0);
    R(3) = (R(29) + 32);
    R(4) = (0 + -1);
    GM_CALLV(0x808C207Cu, 0x80169D20u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + -1);
    GM_CALLV(0x808C2088u, 0x80069060u, 0);
L_808C2088:;
    R(3) = R(27) |R(27);
    R(4) = (0 + 0);
    GM_CALLV(0x808C2094u, 0x800671B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808C20A4; }
    R(3) = R(27) |R(27);
    GM_CALLV(0x808C20A4u, 0x80162920u, 0);
L_808C20A4:;
    R(11) = (f + 32);
    R(3) = R(27) |R(27);
    R(0) = lr;
}

/* fn_2_154910 (fn_2_154910, 636 bytes) */
static void bs_m_8c20c0(GM_CTX) {
    GM_FN(0x808C20C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(29) = (R(29) + 2240);
    R(3) = (R(29) + 368);
    R(27) = ld32(base, (R(29) + 368));
    R(6) = (R(29) + 380);
    R(5) = (R(29) + 392);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + -152);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 476);
    R(10) = ld32(base, (R(29) + 380));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 392));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808C2144u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 2832);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 9024);
    R(10) = ld32(base, (f + 92));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C21ACu, 0x8076D820u, 0);
    R(3) = (R(29) + 404);
    R(6) = (R(29) + 416);
    R(5) = (R(29) + 428);
    R(27) = ld32(base, (R(29) + 404));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 520);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 416));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 428));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808C220Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 9024);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C2268u, 0x8076D820u, 0);
    R(3) = (R(29) + 440);
    R(6) = (R(29) + 452);
    R(5) = (R(29) + 464);
    R(27) = ld32(base, (R(29) + 440));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 556);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 452));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 464));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C22C8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 9024);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C2324u, 0x8076D820u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}

/* fn_2_155170 (fn_2_155170, 268 bytes) */
static void bs_m_8c2920(GM_CTX) {
    GM_FN(0x808C2920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + 2888);
    R(3) = (R(7) + 280);
    R(6) = (R(7) + 292);
    R(5) = (R(7) + 304);
    R(4) = (R(7) + 316);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 280));
    R(10) = ld32(base, (R(7) + 292));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 56);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 304));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C29A4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 56);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 3236);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 10800);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 40);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 56), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C2A10u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_155830 (fn_2_155830, 108 bytes) */
static void bs_m_8c2fe0(GM_CTX) {
    GM_FN(0x808C2FE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1384);
    GM_CALLV(0x808C2FF8u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808C3034; }
    GM_CALLV(0x808C3008u, 0x80066FC0u, 0);
    R(4) = (0 + 0x80980000u);
    R(3) = (R(31) + 976);
    R(4) = (R(4) + 3688);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x808C301Cu, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1004), R(0));
    R(3) = (R(31) + 1008);
    GM_CALLV(0x808C302Cu, 0x80169CD0u, 0);
    R(3) = (R(31) + 1072);
    GM_CALLV(0x808C3034u, 0x8007F7A0u, 0);
L_808C3034:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_1558A0 (fn_2_1558A0, 636 bytes) */
static void bs_m_8c3050(GM_CTX) {
    GM_FN(0x808C3050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x43300000u);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -16480);
    R(30) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(31) + 16); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(30) = (R(30) + 104);
    R(28) = R(3) |R(3);
    R(8) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = rotl32(R(8), 24) & 0xFu;
    R(5) = R(8) & 0xFu;
    R(4) = rotl32(R(8), 8) & 0xFFu;
    R(0) = rotl32(R(8), 20) & 0x3u;
    st32(base, (f + 8), R(7));
    R(29) = rotl32(R(8), 28) & 0xFu;
    st32(base, (f + 16), R(7));
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 1300); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 1304); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1308); stfs(base, ea_, ctx->f[2].d); }
    st8(base, (R(3) + 840), R(6));
    st32(base, (R(3) + 1372), R(5));
    st32(base, (R(3) + 1368), R(4));
    st32(base, (R(3) + 1376), R(0));
    GM_CALLV(0x808C30D4u, 0x808C33C0u, 0);
    R(0) = ld32(base, (R(28) + 1372));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C3124; }
    st32(base, (f + 12), R(29));
    { uint32_t ea_ = (R(28) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 20), R(29));
    { uint32_t ea_ = (R(31) + 32); ctx->f[4].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(31) + 20); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(28) + 1344); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 1340); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(28) + 1336); stfs(base, ea_, ctx->f[0].d); }
    goto L_808C3164;
L_808C3124:;
    st32(base, (f + 12), R(29));
    { uint32_t ea_ = (R(28) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 20), R(29));
    { uint32_t ea_ = (R(31) + 32); ctx->f[4].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (R(31) + 20); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(28) + 1344); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 1340); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(28) + 1336); stfs(base, ea_, ctx->f[0].d); }
L_808C3164:;
    R(0) = ld32(base, (R(28) + 1376));
    { uint32_t ea_ = (R(31) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(28) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 228); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 1324); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 1328); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 1332); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_808C31AC; }
    R(7) = ld8(base, (R(28) + 911));
    R(4) = R(28) |R(28);
    R(3) = (R(28) + 1072);
    R(5) = (R(30) + 192);
    R(8) = (R(28) + 1324);
    R(6) = (0 + 3);
    GM_CALLV(0x808C31A8u, 0x8007FB10u, 0);
    goto L_808C3218;
L_808C31AC:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_808C31D4; }
    R(7) = ld8(base, (R(28) + 911));
    R(4) = R(28) |R(28);
    R(3) = (R(28) + 1072);
    R(5) = (R(30) + 220);
    R(8) = (R(28) + 1324);
    R(6) = (0 + 3);
    GM_CALLV(0x808C31D0u, 0x8007FB10u, 0);
    goto L_808C3218;
L_808C31D4:;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_808C31FC; }
    R(7) = ld8(base, (R(28) + 911));
    R(4) = R(28) |R(28);
    R(3) = (R(28) + 1072);
    R(5) = (R(30) + 248);
    R(8) = (R(28) + 1324);
    R(6) = (0 + 3);
    GM_CALLV(0x808C31F8u, 0x8007FB10u, 0);
    goto L_808C3218;
L_808C31FC:;
    R(7) = ld8(base, (R(28) + 911));
    R(4) = R(28) |R(28);
    R(3) = (R(28) + 1072);
    R(5) = (R(30) + 276);
    R(8) = (R(28) + 1324);
    R(6) = (0 + 3);
    GM_CALLV(0x808C3218u, 0x8007FB10u, 0);
L_808C3218:;
    R(3) = (0 + 8);
    R(0) = (0 + 0xE0000000u);
    st32(base, (R(28) + 1276), R(3));
    R(3) = (R(28) + 1072);
    st32(base, (R(28) + 1280), R(0));
    GM_CALLV(0x808C3230u, 0x8007F900u, 0);
    { uint32_t ea_ = (R(31) + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    { uint32_t ea_ = (R(28) + 792); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 796); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_808C3268; }
    R(0) = (0 + 2);
    st32(base, (R(28) + 1372), R(0));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 16);
    R(12) = ld32(base, (R(28) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C3264u, ctx->ctr, 0);
    goto L_808C32A8;
L_808C3268:;
    R(0) = ld32(base, (R(28) + 1372));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C3290; }
    R(12) = ld32(base, (R(28) + 916));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 80);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C328Cu, ctx->ctr, 0);
    goto L_808C32A8;
L_808C3290:;
    R(12) = ld32(base, (R(28) + 916));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 144);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C32A8u, ctx->ctr, 0);
L_808C32A8:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_155B20 (fn_2_155B20, 140 bytes) */
static void bs_m_8c32d0(GM_CTX) {
    GM_FN(0x808C32D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x808C32F8u, ctx->ctr, 0);
    R(3) = (R(31) + 1072);
    GM_CALLV(0x808C3300u, 0x8007FDA0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C3308u, 0x808C3480u, 0);
    { uint32_t ea_ = (R(31) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(31) + 1308); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1304); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1300); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1320); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1316); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 1312); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_155BB0 (fn_2_155BB0, 48 bytes) */
static void bs_m_8c3360(GM_CTX) {
    GM_FN(0x808C3360); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1008; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808C337Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_155C10 (fn_2_155C10, 184 bytes) */
static void bs_m_8c33c0(GM_CTX) {
    GM_FN(0x808C33C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80980000u);
    R(31) = (R(31) + 3560);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 976);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x808C33FCu, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 96);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 116);
    R(3) = (R(3) + 4);
    GM_CALLV(0x808C3414u, 0x800DF180u, 0);
    R(0) = ld32(base, (R(30) + 1376));
    R(4) = (R(31) + 80);
    st32(base, (R(30) + 1004), R(3));
    R(3) = (R(30) + 1004);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x808C3430u, 0x80239E30u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(30) + 1008);
    R(4) = (f + 8);
    R(5) = (R(30) + 976);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x808C3450u, 0x80169D90u, 0);
    R(3) = (R(30) + 1008);
    GM_CALLV(0x808C3458u, 0x80064BF0u, 0);
    R(3) = (R(30) + 976);
    GM_CALLV(0x808C3460u, 0x800690E0u, 0);
    R(0) = lr;
}

/* fn_2_155CD0 (fn_2_155CD0, 220 bytes) */
static void bs_m_8c3480(GM_CTX) {
    GM_FN(0x808C3480); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 20);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 20), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 22), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 28);
    st16(base, (f + 24), R(0));
    GM_CALLV(0x808C34D4u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x808C34E8u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x808C34FCu, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x808C3510u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x808C3524u, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (R(31) + 124);
    GM_CALLV(0x808C3530u, 0x8016A170u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (R(31) + 220);
    GM_CALLV(0x808C353Cu, 0x8016A150u, 0);
    R(3) = (R(31) + 1008);
    R(4) = (0 + 0);
    GM_CALLV(0x808C3548u, 0x8016A1A0u, 0);
    R(0) = lr;
}

/* fn_2_155DB0 (fn_2_155DB0, 48 bytes) */
static void bs_m_8c3560(GM_CTX) {
    R(4) = ld32(base, (R(3) + 1352));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C3574; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 1352), R(0));
L_808C3574:;
    R(0) = ld32(base, (R(3) + 1352));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C3588; }
    R(3) = (0 + 1);
    return;
L_808C3588:;
    R(3) = (0 + 0);
}

/* fn_2_155DE0 (fn_2_155DE0, 104 bytes) */
static void bs_m_8c3590(GM_CTX) {
    R(5) = ld32(base, (R(3) + 1364));
    R(4) = (0 + 0x80940000u);
    R(4) = (R(4) + -16480);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    { uint32_t ea_ = (R(4) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    if ((CR_BIT(ctx, 2))) return;
    R(0) = ld32(base, (R(3) + 1356));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C35C8; }
    R(0) = (R(5) + -1);
    R(4) = (R(4) + 40);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_808C35D8;
L_808C35C8:;
    R(0) = (R(5) + -1);
    R(4) = (R(4) + 56);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_808C35D8:;
    R(4) = ld32(base, (R(3) + 1364));
    R(0) = (R(4) + 1);
    st32(base, (R(3) + 1364), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 0))) return;
    R(0) = (0 + 0);
    st32(base, (R(3) + 1364), R(0));
}

/* fn_2_155E50 (fn_2_155E50, 216 bytes) */
static void bs_m_8c3600(GM_CTX) {
    R(5) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(3) + 1348); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (R(5) + -16480);
    { uint32_t ea_ = (R(5) + 72); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 1348); stfs(base, ea_, ctx->f[2].d); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808C362C; }
    { uint32_t ea_ = (R(3) + 1348); stfs(base, ea_, ctx->f[0].d); }
L_808C362C:;
    R(6) = ld8(base, (R(3) + 840));
    { uint32_t ea_ = (R(3) + 1348); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(6), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_808C3648; }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(0) = (0 + 1);
    goto L_808C364C;
L_808C3648:;
    R(0) = (0 + 0);
L_808C364C:;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(8) = (0 + 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C3688; }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = R(3) + R(0);
    { uint32_t ea_ = R(7) + 1336; ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); R(7) = ea_; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808C36B0; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 1356), R(6));
    R(8) = (0 + 1);
    st8(base, (R(3) + 840), R(0));
    goto L_808C36B0;
L_808C3688:;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = R(3) + R(0);
    { uint32_t ea_ = R(7) + 1336; ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); R(7) = ea_; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_808C36B0; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 1356), R(6));
    R(8) = (0 + 1);
    st8(base, (R(3) + 840), R(0));
L_808C36B0:;
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    if ((CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = (R(5) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(0) = (0 + 30);
    st32(base, (R(3) + 1364), R(4));
    { uint32_t ea_ = (R(3) + 1348); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 1352), R(0));
    { uint32_t ea_ = (R(7) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
}

/* fn_2_155F70 (fn_2_155F70, 36 bytes) */
static void bs_m_8c3720(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + -16464); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1348); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 1364), R(0));
}

/* fn_2_155FB0 (fn_2_155FB0, 88 bytes) */
static void bs_m_8c3760(GM_CTX) {
    GM_FN(0x808C3760); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C3778u, 0x808C3560u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C3790; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C378Cu, 0x808C3600u, 0);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[1].d); }
L_808C3790:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C3798u, 0x808C3590u, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_156010 (fn_2_156010, 28 bytes) */
static void bs_m_8c37c0(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -16464); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 240); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1348); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_156040 (fn_2_156040, 88 bytes) */
static void bs_m_8c37f0(GM_CTX) {
    GM_FN(0x808C37F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C3808u, 0x808C3560u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C3820; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C381Cu, 0x808C3600u, 0);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[1].d); }
L_808C3820:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C3828u, 0x808C3590u, 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_156120 (fn_2_156120, 828 bytes) */
static void bs_m_8c38d0(GM_CTX) {
    GM_FN(0x808C38D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 208);
    R(27) = (0 + 0x80980000u);
    R(28) = (0 + 0x809A0000u);
    R(27) = (R(27) + 3560);
    R(29) = (0 + 0x80940000u);
    R(3) = (R(27) + 352);
    R(26) = ld32(base, (R(27) + 352));
    R(6) = (R(27) + 364);
    R(5) = (R(27) + 376);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 104);
    R(11) = ld32(base, (R(3) + 8));
    R(29) = (R(29) + -16480);
    R(10) = ld32(base, (R(27) + 364));
    R(4) = (R(27) + 460);
    R(9) = ld32(base, (R(6) + 4));
    R(3) = (R(28) + 16);
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 376));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 144), R(26));
    st32(base, (f + 148), R(12));
    st32(base, (f + 152), R(11));
    st32(base, (f + 156), R(10));
    st32(base, (f + 160), R(9));
    st32(base, (f + 164), R(8));
    st32(base, (f + 168), R(7));
    st32(base, (f + 172), R(6));
    st32(base, (f + 176), R(0));
    GM_CALLV(0x808C395Cu, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 168));
    R(30) = (R(30) + 4112);
    R(12) = ld32(base, (f + 172));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 176));
    R(4) = (R(31) + 15376);
    R(10) = ld32(base, (f + 156));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 160));
    R(8) = ld32(base, (f + 164));
    R(7) = ld32(base, (f + 144));
    R(6) = ld32(base, (f + 148));
    R(0) = ld32(base, (f + 152));
    st32(base, (R(28) + 16), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C39C4u, 0x8076D820u, 0);
    R(3) = (R(27) + 388);
    R(6) = (R(27) + 400);
    R(5) = (R(27) + 412);
    R(26) = ld32(base, (R(27) + 388));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 488);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(27) + 400));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 412));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 108), R(26));
    st32(base, (f + 112), R(12));
    st32(base, (f + 116), R(11));
    st32(base, (f + 120), R(10));
    st32(base, (f + 124), R(9));
    st32(base, (f + 128), R(8));
    st32(base, (f + 132), R(7));
    st32(base, (f + 136), R(6));
    st32(base, (f + 140), R(0));
    GM_CALLV(0x808C3A24u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 132));
    R(12) = ld32(base, (f + 136));
    R(4) = (R(31) + 15376);
    R(11) = ld32(base, (f + 140));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 120));
    R(9) = ld32(base, (f + 124));
    R(8) = ld32(base, (f + 128));
    R(7) = ld32(base, (f + 108));
    R(6) = ld32(base, (f + 112));
    R(0) = ld32(base, (f + 116));
    st32(base, (R(28) + 80), R(30));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C3A80u, 0x8076D820u, 0);
    R(3) = (R(27) + 424);
    R(6) = (R(27) + 436);
    R(5) = (R(27) + 448);
    R(26) = ld32(base, (R(27) + 424));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 520);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(27) + 436));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 448));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 72), R(26));
    st32(base, (f + 76), R(12));
    st32(base, (f + 80), R(11));
    st32(base, (f + 84), R(10));
    st32(base, (f + 88), R(9));
    st32(base, (f + 92), R(8));
    st32(base, (f + 96), R(7));
    st32(base, (f + 100), R(6));
    st32(base, (f + 104), R(0));
    GM_CALLV(0x808C3AE0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 96));
    R(12) = ld32(base, (f + 100));
    R(7) = R(26) |R(26);
    R(11) = ld32(base, (f + 104));
    R(4) = (R(31) + 15376);
    R(10) = ld32(base, (f + 84));
    R(5) = (R(28) + 128);
    R(9) = ld32(base, (f + 88));
    R(8) = ld32(base, (f + 92));
    R(6) = ld32(base, (f + 76));
    R(0) = ld32(base, (f + 80));
    st32(base, (R(28) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C3B3Cu, 0x8076D820u, 0);
    { uint32_t ea_ = (R(29) + 80); ctx->f[9].d = ctx->ps1[9] = ldfs(base, ea_); }
    R(6) = (R(28) + 192);
    { uint32_t ea_ = (R(29) + 88); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    R(5) = (R(28) + 220);
    { uint32_t ea_ = (R(29) + 84); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    R(4) = (R(28) + 248);
    { uint32_t ea_ = (R(29) + 92); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    R(3) = (R(28) + 276);
    { uint32_t ea_ = (R(29) + 96); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(11) = (f + 208);
    { uint32_t ea_ = (R(29) + 100); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 104); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 108); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 112); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 116); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 192); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(6) + 4); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(6) + 8); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(6) + 12); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(28) + 220); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(5) + 4); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(5) + 8); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(5) + 12); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(28) + 248); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(4) + 4); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(4) + 8); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(4) + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(28) + 276); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[6].d); }
    R(0) = lr;
}

/* fn_2_1576D0 (fn_2_1576D0, 268 bytes) */
static void bs_m_8c4e80(GM_CTX) {
    GM_FN(0x808C4E80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80980000u);
    R(7) = (R(7) + 4168);
    R(3) = (R(7) + 400);
    R(6) = (R(7) + 412);
    R(5) = (R(7) + 424);
    R(4) = (R(7) + 436);
    R(29) = (0 + 0x809A0000u);
    R(30) = ld32(base, (R(7) + 400));
    R(10) = ld32(base, (R(7) + 412));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 424);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 424));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(30));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C4F04u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 424);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 4636);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x809A0000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 20368);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 408);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 424), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C4F70u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_157960 (fn_2_157960, 48 bytes) */
static void bs_m_8c5110(GM_CTX) {
    GM_FN(0x808C5110); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 900);
    GM_CALLV(0x808C5124u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5130; }
    GM_CALLV(0x808C5130u, 0x808C5140u, 0);
L_808C5130:;
    R(0) = lr;
}

/* fn_2_157990 (fn_2_157990, 372 bytes) */
static void bs_m_8c5140(GM_CTX) {
    GM_FN(0x808C5140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C5164u, 0x8006C6D0u, 0);
    R(3) = (0 + 0x80980000u);
    R(10) = (0 + 0x80980000u);
    R(9) = (0 + 0x80940000u);
    R(8) = (0 + 0x80980000u);
    R(7) = (0 + 0x80980000u);
    R(3) = (R(3) + 4848);
    R(10) = (R(10) + 4992);
    R(9) = (R(9) + -6488);
    R(8) = (R(8) + 5040);
    R(7) = (R(7) + 5064);
    R(30) = (0 + 0);
    R(6) = (0 + 0x809A0000u);
    st32(base, (R(31) + 96), R(3));
    R(5) = (R(31) + 308);
    R(4) = (R(31) + 304);
    R(3) = (R(31) + 324);
    st32(base, (R(31) + 300), R(10));
    R(6) = (R(6) + 488);
    st32(base, (R(31) + 304), R(9));
    st32(base, (R(31) + 308), R(8));
    st32(base, (R(31) + 312), R(7));
    st32(base, (R(31) + 316), R(31));
    st32(base, (R(31) + 320), R(30));
    GM_CALLV(0x808C51C4u, 0x8015FC90u, 0);
    R(3) = (0 + 0x80980000u);
    R(29) = (R(31) + 360);
    R(3) = (R(3) + 4944);
    st32(base, (R(31) + 300), R(3));
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 0);
    R(5) = ld32(base, (R(3) + -23416));
    R(3) = R(29) |R(29);
    R(5) = ld32(base, (R(5) + 1468));
    GM_CALLV(0x808C51ECu, 0x80197300u, 0);
    R(4) = (0 + 0x80940000u);
    R(3) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -16152); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(6) = (0 + 0x80960000u);
    { uint32_t ea_ = (R(3) + -16148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (R(6) + 6552);
    R(4) = (0 + 0x80820000u);
    R(5) = (0 + 0x80820000u);
    st32(base, (R(29) + 0), R(6));
    R(3) = (R(29) + 116);
    R(4) = (R(4) + -28848);
    R(5) = (R(5) + -28816);
    { uint32_t ea_ = (R(29) + 100); stfs(base, ea_, ctx->f[1].d); }
    R(6) = (0 + 8);
    R(7) = (0 + 6);
    st32(base, (R(29) + 104), R(30));
    { uint32_t ea_ = (R(29) + 108); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 112); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808C5238u, 0x802DC9A0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 4);
    GM_CALLV(0x808C5248u, 0x80275570u, 0);
    R(4) = (0 + 0x80980000u);
    R(6) = (0 + 6);
    R(4) = (R(4) + 5088);
    R(28) = (R(31) + 620);
    R(5) = (0 + 1);
    R(0) = (0 + 5);
    st32(base, (R(29) + 84), R(6));
    R(3) = R(28) |R(28);
    st32(base, (R(29) + 88), R(5));
    st32(base, (R(29) + 172), R(0));
    st32(base, (R(29) + 176), R(6));
    st8(base, (R(29) + 180), R(30));
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x808C5280u, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80950000u);
    st8(base, (R(31) + 608), R(30));
    R(3) = (R(3) + -560);
    st32(base, (R(28) + 0), R(3));
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* RealWm2dPlayerDtor (RealWm2dPlayerDtor, 204 bytes) */
static void bs_RealWm2dPlayerDtor_8c5510(GM_CTX) {
    GM_FN(0x808C5510); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808C55BC; }
    { uint32_t a_ = R(3); R(3) = a_ + 0x26Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808C554C; }
    if ((CR_BIT(ctx, 2))) { goto L_808C554C; }
    R(4) = (0 + 0);
    GM_CALLV(0x808C554Cu, 0x802D7B20u, 0);
L_808C554C:;
    { uint32_t a_ = R(29); R(31) = a_ + 0x168u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_808C5584; }
    if ((CR_BIT(ctx, 2))) { goto L_808C5584; }
    if ((CR_BIT(ctx, 2))) { goto L_808C5584; }
    if ((CR_BIT(ctx, 2))) { goto L_808C5584; }
    R(4) = (0 + 0x80820000u);
    R(3) = (R(31) + 116);
    R(4) = (R(4) + -28816);
    R(5) = (0 + 8);
    R(6) = (0 + 6);
    GM_CALLV(0x808C5578u, 0x802DCA98u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x808C5584u, 0x80197380u, 0);
L_808C5584:;
    { uint32_t a_ = R(29); R(0) = a_ + 0x12Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C55A0; }
    if ((CR_BIT(ctx, 2))) { goto L_808C55A0; }
    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_808C55A0; }
    R(4) = (0 + 0);
    GM_CALLV(0x808C55A0u, 0x8015F9F0u, 0);
L_808C55A0:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x808C55ACu, 0x8006C7F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808C55BC; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x808C55BCu, 0x80162920u, 0);
L_808C55BC:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}

/* fn_2_157E30 (fn_2_157E30, 184 bytes) */
static void bs_m_8c55e0(GM_CTX) {
    GM_FN(0x808C55E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -16224);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 76); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 544); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 548); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 552); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808C5628u, 0x808C59A0u, 0);
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(0) = (0 + 1);
    st8(base, (R(30) + 609), R(4));
    R(3) = R(30) |R(30);
    st32(base, (R(30) + 576), R(4));
    st8(base, (R(30) + 610), R(4));
    st8(base, (R(30) + 611), R(4));
    st8(base, (R(30) + 608), R(0));
    st8(base, (R(30) + 613), R(4));
    st8(base, (R(30) + 614), R(4));
    st8(base, (R(30) + 615), R(4));
    st8(base, (R(30) + 617), R(4));
    st8(base, (R(30) + 618), R(4));
    { uint32_t ea_ = (R(30) + 604); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808C5668u, 0x808C56A0u, 0);
    R(0) = ld32(base, (R(30) + 4));
    R(3) = ld32(base, (R(30) + 296));
    R(0) = R(0) & 0xFu;
    st32(base, (R(30) + 584), R(0));
    GM_CALLV(0x808C567Cu, 0x800D7020u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_158030 (fn_2_158030, 60 bytes) */
static void bs_m_8c57e0(GM_CTX) {
    GM_FN(0x808C57E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x808C57F0u, 0x8006C5C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5800; }
    R(3) = (0 + 0);
    goto L_808C580C;
L_808C5800:;
    GM_CALLV(0x808C5804u, 0x8076DBD0u, 0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
L_808C580C:;
    R(0) = lr;
}

/* fn_2_158070 (fn_2_158070, 208 bytes) */
static void bs_m_8c5820(GM_CTX) {
    GM_FN(0x808C5820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 612));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5848; }
    R(3) = (0 + 1);
    goto L_808C58DC;
L_808C5848:;
    R(0) = ld8(base, (R(3) + 609));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C58D8; }
    R(0) = ld8(base, (R(3) + 617));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C58B4; }
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5870u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + 488);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5888u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808C58B4; }
    R(12) = ld32(base, (R(31) + 300));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 300);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + 1128);
    ctx->ctr = R(12);
    GM_CALLV(0x808C58B4u, ctx->ctr, 0);
L_808C58B4:;
    R(12) = ld32(base, (R(31) + 300));
    R(3) = (R(31) + 300);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x808C58C8u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 296));
    GM_CALLV(0x808C58D0u, 0x800D6E90u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x808C58D8u, 0x808C56A0u, 0);
L_808C58D8:;
    R(3) = (0 + 1);
L_808C58DC:;
    R(0) = lr;
}

/* fn_2_158140 (fn_2_158140, 16 bytes) */
static void bs_m_8c58f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_158150 (fn_2_158150, 16 bytes) */
static void bs_m_8c5900(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_158160 (fn_2_158160, 16 bytes) */
static void bs_m_8c5910(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_158170 (fn_2_158170, 20 bytes) */
static void bs_m_8c5920(GM_CTX) {
    R(0) = ld8(base, (R(3) + 609));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) return;
    R(3) = ld32(base, (R(3) + 296));
    GM_TAIL(0x800D7020u, 0); return;
}

/* fn_2_158190 (fn_2_158190, 88 bytes) */
static void bs_m_8c5940(GM_CTX) {
    GM_FN(0x808C5940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 296));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5978; }
    R(3) = R(0) |R(0);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 8));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5978u, ctx->ctr, 0);
L_808C5978:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 296), R(0));
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_158560 (fn_2_158560, 4 bytes) */
static void bs_m_8c5d10(GM_CTX) {

}

/* fn_2_158570 (fn_2_158570, 32 bytes) */
static void bs_m_8c5d20(GM_CTX) {
    R(0) = (0 + 0);
    st8(base, (R(3) + 617), R(0));
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(4) + 552);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_158590 (fn_2_158590, 4 bytes) */
static void bs_m_8c5d40(GM_CTX) {
    GM_TAIL(0x808C5C10u, 0); return;
}

/* fn_2_1585A0 (fn_2_1585A0, 12 bytes) */
static void bs_m_8c5d50(GM_CTX) {
    R(0) = (0 + 0);
    st32(base, (R(3) + 580), R(0));
}

/* fn_2_1585B0 (fn_2_1585B0, 400 bytes) */
static void bs_m_8c5d60(GM_CTX) {
    GM_FN(0x808C5D60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x809A0000u);
    R(31) = (R(31) + 472);
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 613));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5DAC; }
    R(0) = (0 + 0);
    st8(base, (R(3) + 613), R(0));
    R(4) = (R(31) + 144);
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5DA8u, ctx->ctr, 0);
    goto L_808C5ED8;
L_808C5DAC:;
    R(0) = ld8(base, (R(3) + 615));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5ED8; }
    R(7) = ld32(base, (R(3) + 584));
    R(4) = (0 + 0x80430000u);
    R(6) = ld32(base, (R(4) + -24752));
    R(5) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(4) = R(6) + R(5);
    R(4) = ld32(base, (R(4) + 4));
    R(0) = ld8(base, (R(4) + 140));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5DF4; }
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(31) + 336);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5DF0u, ctx->ctr, 0);
    goto L_808C5ED8;
L_808C5DF4:;
    R(0) = ld8(base, (R(3) + 614));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5E08; }
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C5ED8; }
L_808C5E08:;
    R(0) = ld8(base, (R(3) + 618));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5E40; }
    R(4) = R(6) + R(5);
    R(4) = ld32(base, (R(4) + 4));
    R(0) = ld32(base, (R(4) + 28));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C5E40; }
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(31) + 528);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5E3Cu, ctx->ctr, 0);
    goto L_808C5ED8;
L_808C5E40:;
    R(4) = R(6) + R(5);
    R(4) = ld32(base, (R(4) + 4));
    R(4) = ld32(base, (R(4) + 20));
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C5E94; }
    R(0) = ld32(base, (R(3) + 580));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_808C5E70; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    R(5) = (0 + 142);
    GM_CALLV(0x808C5E70u, 0x808C5A60u, 0);
L_808C5E70:;
    R(0) = (0 + 1);
    st32(base, (R(30) + 580), R(0));
    R(3) = (R(30) + 300);
    R(4) = (R(31) + 464);
    R(12) = ld32(base, (R(30) + 300));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5E90u, ctx->ctr, 0);
    goto L_808C5ED8;
L_808C5E94:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C5ED8; }
    R(0) = ld32(base, (R(3) + 580));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808C5EB8; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    R(5) = (0 + 142);
    GM_CALLV(0x808C5EB8u, 0x808C5A60u, 0);
L_808C5EB8:;
    R(0) = (0 + 2);
    st32(base, (R(30) + 580), R(0));
    R(3) = (R(30) + 300);
    R(4) = (R(31) + 464);
    R(12) = ld32(base, (R(30) + 300));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C5ED8u, ctx->ctr, 0);
L_808C5ED8:;
    R(0) = lr;
}

/* fn_2_158740 (fn_2_158740, 4 bytes) */
static void bs_m_8c5ef0(GM_CTX) {

}

/* fn_2_158750 (fn_2_158750, 4 bytes) */
static void bs_m_8c5f00(GM_CTX) {

}

/* fn_2_158760 (fn_2_158760, 464 bytes) */
static void bs_m_8c5f10(GM_CTX) {
    GM_FN(0x808C5F10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -16224);
    R(29) = (0 + 12288);
    R(0) = ld32(base, (R(3) + 576));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5F60; }
    R(0) = -(int32_t)R(29);
    R(29) = (int16_t)R(0);
L_808C5F60:;
    { uint32_t ea_ = (R(3) + 560); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 556); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x808C5F8Cu, 0x801611C0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(28) = (int16_t)R(3);
    R(0) = R(0) + R(29);
    st16(base, (R(31) + 258), R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808C5FB8; }
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808C5FC8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(28));
    if ((!CR_BIT(ctx, 0))) { goto L_808C5FC8; }
    goto L_808C60B0;
L_808C5FB8:;
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_808C5FC8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(28));
    if ((CR_BIT(ctx, 1))) { goto L_808C60B0; }
L_808C5FC8:;
    R(0) = ld32(base, (R(31) + 572));
    st16(base, (R(31) + 258), R(28));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5FE4; }
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 592); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_808C5FE4:;
    R(0) = ld32(base, (R(31) + 572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_808C5FFC; }
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 592); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_808C5FFC:;
    R(3) = ld32(base, (R(31) + 296));
    { uint32_t ea_ = (R(30) + 76); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(31) + 592); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(31) + 572));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x808C6024u, ctx->ctr, 0);
    st16(base, (f + 10), R(28));
    R(3) = (f + 10);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(30) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x808C603Cu, 0x80237BD0u, 0);
    st16(base, (f + 8), R(28));
    R(3) = (f + 8);
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(30) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x808C6058u, 0x80237C40u, 0);
    R(0) = ld32(base, (R(31) + 4));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[30].d * ctx->f[1].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d * ctx->f[31].d);
    { uint32_t ea_ = (R(30) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    R(3) = (R(30) + 160);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[2].d); }
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 300);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[3].d); }
    R(4) = (R(4) + 680);
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[1].d); }
    st8(base, (R(31) + 611), R(5));
    st8(base, (R(31) + 610), R(0));
    { uint32_t ea_ = (R(31) + 588); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 300));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808C60B0u, ctx->ctr, 0);
L_808C60B0:;
    R(0) = lr;
}

/* fn_2_158930 (fn_2_158930, 4 bytes) */
static void bs_m_8c60e0(GM_CTX) {

}

/* fn_2_158940 (fn_2_158940, 4 bytes) */
static void bs_m_8c60f0(GM_CTX) {

}

/* fn_2_158950 (fn_2_158950, 192 bytes) */
static void bs_m_8c6100(GM_CTX) {
    GM_FN(0x808C6100); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x808C6118u, 0x8006CD40u, 0);
    R(0) = ld32(base, (R(31) + 576));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_808C6138; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 556); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_808C6148; }
    goto L_808C61AC;
L_808C6138:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 556); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_808C61AC; }
L_808C6148:;
    { uint32_t ea_ = (R(31) + 556); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(0) = (0 + 0);
    st8(base, (R(31) + 611), R(4));
    R(3) = (0 + 0x80940000u);
    R(6) = ld32(base, (R(31) + 296));
    { uint32_t ea_ = (R(3) + -16148); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 0);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + -16096); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    st8(base, (R(31) + 610), R(0));
    R(3) = ld32(base, (R(6) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x808C6190u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 300));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 300);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + 744);
    ctx->ctr = R(12);
    GM_CALLV(0x808C61ACu, ctx->ctr, 0);
L_808C61AC:;
    R(0) = lr;
}

/* fn_2_158A10 (fn_2_158A10, 16 bytes) */
static void bs_m_8c61c0(GM_CTX) {
    R(0) = (0 + 0);
    st8(base, (R(3) + 615), R(0));
    st8(base, (R(3) + 614), R(0));
}

/* fn_2_158A20 (fn_2_158A20, 4 bytes) */
static void bs_m_8c61d0(GM_CTX) {

}

/* fn_2_158A30 (fn_2_158A30, 224 bytes) */
static void bs_m_8c61e0(GM_CTX) {
    R(0) = ld8(base, (R(3) + 615));
    R(4) = (0 + 0x80430000u);
    R(4) = ld32(base, (R(4) + -24752));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = ld32(base, (R(3) + 584));
    if ((CR_BIT(ctx, 2))) { goto L_808C6260; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C6260; }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(4) = ld32(base, (R(4) + 4));
    R(4) = ld32(base, (R(4) + 20));
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C6238; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 580), R(0));
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(4) + 936);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
L_808C6238:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808C6260; }
    R(0) = (0 + 2);
    st32(base, (R(3) + 580), R(0));
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(4) + 936);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
L_808C6260:;
    R(0) = ld32(base, (R(3) + 576));
    R(4) = (0 + 12288);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_808C6278; }
    R(0) = -(int32_t)R(4);
    R(4) = (int16_t)R(0);
L_808C6278:;
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) + R(4);
    st16(base, (R(3) + 258), R(0));
    if ((CR_BIT(ctx, 0))) { goto L_808C6298; }
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_808C62A0; }
    return;
L_808C6298:;
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 1))) return;
L_808C62A0:;
    R(0) = (0 + 0);
    st16(base, (R(3) + 258), R(0));
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = R(3) + 300; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = (R(4) + 552);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_158B20 (fn_2_158B20, 24 bytes) */
static void bs_m_8c62d0(GM_CTX) {
    R(4) = (0 + 0x80940000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + -16148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(3) + 611), R(0));
    { uint32_t ea_ = (R(3) + 588); stfs(base, ea_, ctx->f[0].d); }
}

/* fn_2_159580 (fn_2_159580, 4 bytes) */
static void bs_m_8c6d30(GM_CTX) {

}

/* fn_2_159590 (fn_2_159590, 168 bytes) */
static void bs_m_8c6d40(GM_CTX) {
    GM_FN(0x808C6D40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80940000u);
    R(4) = (0 + 0);
    R(6) = (R(6) + -16224);
    { uint32_t ea_ = (R(6) + 76); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(6) + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    st16(base, (R(3) + 258), R(0));
    R(5) = ld32(base, (R(3) + 296));
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(6) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    st8(base, (R(3) + 609), R(0));
    st8(base, (R(3) + 611), R(0));
    st8(base, (R(3) + 610), R(0));
    st8(base, (R(3) + 616), R(0));
    st8(base, (R(3) + 617), R(0));
    st8(base, (R(3) + 614), R(0));
    st8(base, (R(3) + 615), R(0));
    st32(base, (R(3) + 576), R(0));
    st32(base, (R(3) + 580), R(0));
    R(3) = ld32(base, (R(5) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x808C6DB8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 300));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(31) + 300);
    R(12) = ld32(base, (R(12) + 24));
    R(4) = (R(4) + 488);
    ctx->ctr = R(12);
    GM_CALLV(0x808C6DD4u, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_159640 (fn_2_159640, 4 bytes) */
static void bs_m_8c6df0(GM_CTX) {

}

/* fn_2_159740 (fn_2_159740, 444 bytes) */
static void bs_m_8c6ef0(GM_CTX) {
    GM_FN(0x808C6EF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -16224);
    R(28) = R(4) |R(4);
    R(0) = ld32(base, (R(3) + 568));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_808C6F34; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C6F3C; }
    goto L_808C6F44;
L_808C6F34:;
    R(29) = (0 + 0);
    goto L_808C6F48;
L_808C6F3C:;
    R(29) = (0 + 1);
    goto L_808C6F48;
L_808C6F44:;
    R(29) = (0 + 2);
L_808C6F48:;
    R(3) = ld32(base, (R(3) + 296));
    R(4) = (f + 44);
    R(5) = (0 + 11);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x808C6F5Cu, 0x800D5790u, 0);
    R(3) = ld32(base, (R(31) + 296));
    R(4) = (f + 32);
    R(5) = (0 + 14);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x808C6F70u, 0x800D5790u, 0);
    { uint32_t ea_ = (f + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(30) + 236);
    { uint32_t ea_ = (R(30) + 140); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(31) + 4));
    R(0) = R(0) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 0))) { goto L_808C6FCC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 1))) { goto L_808C6FCC; }
    R(3) = (R(30) + 260);
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    goto L_808C6FD4;
L_808C6FCC:;
    R(3) = (R(30) + 248);
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
L_808C6FD4:;
    { uint32_t ea_ = (R(31) + 228); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
    { uint32_t ea_ = (R(31) + 224); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_808C7050; }
    R(0) = ld32(base, (R(31) + 568));
    R(4) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_808C7014; }
    R(4) = (0 + 1);
L_808C7014:;
    R(5) = (0 + 0x80980000u);
    R(3) = ld32(base, (R(31) + 4));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = (R(31) + 620);
    R(5) = (R(5) + 4840);
    R(3) = R(3) & 0xFu;
    R(5) = ld32(base, (R(5) + R(0)));
    R(7) = (f + 20);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x808C7044u, 0x8008FBF0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 896), R(0));
    goto L_808C708C;
L_808C7050:;
    R(0) = ld32(base, (R(31) + 896));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808C708C; }
    R(12) = ld32(base, (R(31) + 620));
    R(3) = (R(31) + 620);
    R(4) = (f + 20);
    R(6) = (f + 8);
    R(12) = ld32(base, (R(12) + 176));
    R(5) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x808C707Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C708C; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 896), R(0));
L_808C708C:;
    R(0) = lr;
}

/* fn_2_159930 (fn_2_159930, 8 bytes) */
static void bs_m_8c70e0(GM_CTX) {
    R(3) = (0 + 7);
}

/* fn_2_159980 (fn_2_159980, 96 bytes) */
static void bs_m_8c7130(GM_CTX) {
    GM_FN(0x808C7130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 0));
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x808C7160u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_808C7174; }
    st32(base, (R(30) + 12), R(31));
    R(3) = (R(30) + 4);
    goto L_808C7178;
L_808C7174:;
    R(3) = (0 + 0);
L_808C7178:;
    R(0) = lr;
}

/* fn_2_1599E0 (fn_2_1599E0, 12 bytes) */
static void bs_m_8c7190(GM_CTX) {
    R(0) = (0 + 0);
    st32(base, (R(4) + 0), R(0));
}

/* fn_2_1599F0 (fn_2_1599F0, 28 bytes) */
static void bs_m_8c71a0(GM_CTX) {
    R(4) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 8));
    R(4) = ld32(base, (R(4) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_159A10 (fn_2_159A10, 28 bytes) */
static void bs_m_8c71c0(GM_CTX) {
    R(4) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 8));
    R(4) = ld32(base, (R(4) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 44));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_159A30 (fn_2_159A30, 28 bytes) */
static void bs_m_8c71e0(GM_CTX) {
    R(4) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 8));
    R(4) = ld32(base, (R(4) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 48));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* fn_2_159B40 (fn_2_159B40, 2364 bytes) */
static void bs_m_8c72f0(GM_CTX) {
    GM_FN(0x808C72F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 432);
    R(29) = (0 + 0x809A0000u);
    R(28) = (0 + 0x80980000u);
    R(29) = (R(29) + 472);
    R(8) = (0 + 0x80940000u);
    R(0) = ld8(base, (R(29) + 777));
    R(28) = (R(28) + 4688);
    R(8) = (R(8) + -16224);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808C73E4; }
    { uint32_t ea_ = (R(8) + 0); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(7) = (R(28) + 0);
    { uint32_t ea_ = (R(8) + 4); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(6) = (0 + 12288);
    { uint32_t ea_ = (R(8) + 8); ctx->f[13].d = ctx->ps1[13] = ldfs(base, ea_); }
    R(5) = (0 + 32767);
    { uint32_t ea_ = (R(8) + 12); ctx->f[12].d = ctx->ps1[12] = ldfs(base, ea_); }
    R(4) = (0 + 1000);
    { uint32_t ea_ = (R(8) + 16); ctx->f[11].d = ctx->ps1[11] = ldfs(base, ea_); }
    R(3) = (0 + 8192);
    { uint32_t ea_ = (R(8) + 20); ctx->f[10].d = ctx->ps1[10] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(8) + 24); ctx->f[9].d = ctx->ps1[9] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 28); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 32); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 36); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 40); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 44); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 48); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(8) + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (R(7) + 4); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(7) + 8); stfs(base, ea_, ctx->f[13].d); }
    { uint32_t ea_ = (R(7) + 12); stfs(base, ea_, ctx->f[12].d); }
    { uint32_t ea_ = (R(7) + 16); stfs(base, ea_, ctx->f[11].d); }
    { uint32_t ea_ = (R(7) + 20); stfs(base, ea_, ctx->f[10].d); }
    { uint32_t ea_ = (R(7) + 24); stfs(base, ea_, ctx->f[9].d); }
    { uint32_t ea_ = (R(7) + 32); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(7) + 36); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(7) + 40); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(7) + 44); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(7) + 48); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(7) + 52); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(7) + 56); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(7) + 60); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(7) + 64); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(7) + 68), R(6));
    st16(base, (R(7) + 70), R(5));
    st16(base, (R(7) + 72), R(4));
    st16(base, (R(7) + 74), R(3));
    st8(base, (R(29) + 777), R(0));
L_808C73E4:;
    R(3) = (R(28) + 904);
    R(6) = (R(28) + 916);
    R(5) = (R(28) + 928);
    R(27) = ld32(base, (R(28) + 904));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1300);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 16);
    R(10) = ld32(base, (R(28) + 916));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 928));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 368), R(27));
    st32(base, (f + 372), R(12));
    st32(base, (f + 376), R(11));
    st32(base, (f + 380), R(10));
    st32(base, (f + 384), R(9));
    st32(base, (f + 388), R(8));
    st32(base, (f + 392), R(7));
    st32(base, (f + 396), R(6));
    st32(base, (f + 400), R(0));
    GM_CALLV(0x808C7444u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80980000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 392));
    R(30) = (R(30) + 6384);
    R(12) = ld32(base, (f + 396));
    R(31) = (0 + 0x808C0000u);
    R(11) = ld32(base, (f + 400));
    R(4) = (R(31) + 31792);
    R(10) = ld32(base, (f + 380));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(29) + 16), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C74ACu, 0x8076D820u, 0);
    R(3) = (R(28) + 940);
    R(6) = (R(28) + 952);
    R(5) = (R(28) + 964);
    R(27) = ld32(base, (R(28) + 940));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1336);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 952));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 964));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(27));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x808C750Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(29) + 80), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7568u, 0x8076D820u, 0);
    R(3) = (R(28) + 976);
    R(6) = (R(28) + 988);
    R(5) = (R(28) + 1000);
    R(27) = ld32(base, (R(28) + 976));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1372);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 988));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1000));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(27));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x808C75C8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(27) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(29) + 128);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(29) + 144), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7624u, 0x8076D820u, 0);
    R(3) = (R(28) + 1012);
    R(6) = (R(28) + 1024);
    R(5) = (R(28) + 1036);
    R(27) = ld32(base, (R(28) + 1012));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1408);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 1024));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1036));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(27));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x808C7684u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(27) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(29) + 192);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(29) + 208), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C76E0u, 0x8076D820u, 0);
    R(3) = (R(28) + 1048);
    R(6) = (R(28) + 1060);
    R(5) = (R(28) + 1072);
    R(27) = ld32(base, (R(28) + 1048));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1448);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 1060));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1072));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(27));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x808C7740u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(29) + 256);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(29) + 272), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C779Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 1084);
    R(6) = (R(28) + 1096);
    R(5) = (R(28) + 1108);
    R(27) = ld32(base, (R(28) + 1084));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1484);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 1096));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1108));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(27));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x808C77FCu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(29) + 320);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(29) + 336), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7858u, 0x8076D820u, 0);
    R(3) = (R(28) + 1120);
    R(6) = (R(28) + 1132);
    R(5) = (R(28) + 1144);
    R(27) = ld32(base, (R(28) + 1120));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1516);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 400);
    R(10) = ld32(base, (R(28) + 1132));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1144));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(27));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x808C78B8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 400);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(29) + 384);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(29) + 400), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7914u, 0x8076D820u, 0);
    R(3) = (R(28) + 1156);
    R(6) = (R(28) + 1168);
    R(5) = (R(28) + 1180);
    R(27) = ld32(base, (R(28) + 1156));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1560);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 464);
    R(10) = ld32(base, (R(28) + 1168));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1180));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(27));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x808C7974u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 464);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(29) + 448);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(29) + 464), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C79D0u, 0x8076D820u, 0);
    R(3) = (R(28) + 1192);
    R(6) = (R(28) + 1204);
    R(5) = (R(28) + 1216);
    R(27) = ld32(base, (R(28) + 1192));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1600);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 528);
    R(10) = ld32(base, (R(28) + 1204));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1216));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(27));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x808C7A30u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 528);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(29) + 512);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 528), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7A8Cu, 0x8076D820u, 0);
    R(3) = (R(28) + 1228);
    R(6) = (R(28) + 1240);
    R(5) = (R(28) + 1252);
    R(27) = ld32(base, (R(28) + 1228));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1632);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 592);
    R(10) = ld32(base, (R(28) + 1240));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1252));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(27));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x808C7AECu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 592);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 31792);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 576);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 592), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7B48u, 0x8076D820u, 0);
    R(3) = (R(28) + 1264);
    R(6) = (R(28) + 1276);
    R(5) = (R(28) + 1288);
    R(27) = ld32(base, (R(28) + 1264));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1664);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 656);
    R(10) = ld32(base, (R(28) + 1276));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1288));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 8), R(27));
    st32(base, (f + 12), R(12));
    st32(base, (f + 16), R(11));
    st32(base, (f + 20), R(10));
    st32(base, (f + 24), R(9));
    st32(base, (f + 28), R(8));
    st32(base, (f + 32), R(7));
    st32(base, (f + 36), R(6));
    st32(base, (f + 40), R(0));
    GM_CALLV(0x808C7BA8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 656);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 31792);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 640);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 656), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x808C7C04u, 0x8076D820u, 0);
    R(11) = (f + 432);
    R(0) = lr;
}

/* setCutEnd__14dWmDemoActor_cFv (setCutEnd__14dWmDemoActor_cFv, 12 bytes) */
static void bs_setCutEnd__14dWmDemoActor_cFv_8c82e0(GM_CTX) {
    R(0) = (0 + 1);
    st8(base, (R(3) + 313), R(0));
}

/* clearCutEnd__14dWmDemoActor_cFv (clearCutEnd__14dWmDemoActor_cFv, 12 bytes) */
static void bs_clearCutEnd__14dWmDemoActor_cFv_8c82f0(GM_CTX) {
    R(0) = (0 + 0);
    st8(base, (R(3) + 313), R(0));
}

/* checkCutEnd__14dWmDemoActor_cFv (checkCutEnd__14dWmDemoActor_cFv, 8 bytes) */
static void bs_checkCutEnd__14dWmDemoActor_cFv_8c8300(GM_CTX) {
    R(3) = ld8(base, (R(3) + 313));
}

/* GetActorType__13dWmObjActor_cFv (GetActorType__13dWmObjActor_cFv, 8 bytes) */
static void bs_GetActorType__13dWmObjActor_cFv_8c8330(GM_CTX) {
    R(3) = (0 + 2);
}

/* fn_2_15AB90 (fn_2_15AB90, 8 bytes) */
static void bs_m_8c8340(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_15ABA0 (fn_2_15ABA0, 132 bytes) */
static void bs_m_8c8350(GM_CTX) {
    GM_FN(0x808C8350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80940000u);
    R(6) = (0 + 0x80980000u);
    R(5) = (R(5) + -15872);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(5) + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (R(6) + 6476);
    { uint32_t ea_ = (R(5) + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x808D0000u);
    R(0) = ld32(base, (R(3) + -12436));
    R(5) = (0 + 0x809A0000u);
    st32(base, (R(6) + 12), R(0));
    R(4) = (R(4) + -31776);
    R(5) = (R(5) + 1256);
    R(3) = (0 + 0);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(6) + 24); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(6) + 28); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(6) + 32); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808C83B4u, 0x8076D820u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x809A0000u);
    R(0) = ld32(base, (R(4) + -12412));
    st32(base, (R(3) + 1268), R(0));
    R(0) = lr;
}































































































































































































































































/* fn_2_1A7FF0 (fn_2_1A7FF0, 48 bytes) */
static void bs_m_9157a0(GM_CTX) {
    GM_FN(0x809157A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 668);
    GM_CALLV(0x809157B4u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809157C0; }
    GM_CALLV(0x809157C0u, 0x809157D0u, 0);
L_809157C0:;
    R(0) = lr;
}

/* fn_2_1A8020 (fn_2_1A8020, 248 bytes) */
static void bs_m_9157d0(GM_CTX) {
    GM_FN(0x809157D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -8960);
    R(29) = R(3) |R(3);
    GM_CALLV(0x809157F8u, 0x8006C420u, 0);
    R(4) = (0 + 0x80990000u);
    R(3) = (R(29) + 112);
    R(4) = (R(4) + -21912);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x8091580Cu, 0x802D0CC0u, 0);
    { uint32_t ea_ = (R(30) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(31) = (0 + 0x80350000u);
    { uint32_t ea_ = (R(30) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = (R(31) + 120);
    { uint32_t ea_ = (R(30) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 384);
    st32(base, (R(29) + 248), R(31));
    { uint32_t ea_ = (R(29) + 348); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 352); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 356); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 364); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 368); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 372); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 376); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 380); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80915850u, 0x802BF3D0u, 0);
    { uint32_t ea_ = (R(30) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(30) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (R(29) + 480), R(31));
    { uint32_t ea_ = (R(29) + 580); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 584); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 588); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 592); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 596); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 600); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 604); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 608); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 612); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 620); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 624); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 628); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 644); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 648); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 652); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 456); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 460); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_1A8120 (fn_2_1A8120, 244 bytes) */
static void bs_m_9158d0(GM_CTX) {
    GM_FN(0x809158D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x43300000u);
    R(5) = (0 + 0x80350000u);
    R(8) = (0 + 0x80940000u);
    R(8) = (R(8) + -8960);
    R(0) = (0 + 0);
    R(4) = (0 + 0x80430000u);
    R(5) = (R(5) + 1248);
    { uint32_t ea_ = (R(8) + 24); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (R(3) + 112), R(0));
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 116));
    R(4) = ld32(base, (R(4) + -20728));
    st32(base, (f + 8), R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(9) = ((int32_t)R(4) * 12);
    R(4) = ld16(base, (R(3) + 164));
    st32(base, (f + 16), R(6));
    { uint32_t ea_ = (R(8) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = R(4) | 0x1u;
    R(7) = R(5) + R(9);
    R(5) = ld16(base, (R(5) + R(9)));
    R(7) = ld16(base, (R(7) + 2));
    st32(base, (f + 12), R(7));
    st32(base, (f + 20), R(5));
    { uint32_t ea_ = (f + 8); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[2].u = ld64(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(8) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    st16(base, (R(3) + 164), R(0));
    { uint32_t ea_ = (R(3) + 124); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 120); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 136); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 140); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_8091597C; }
    R(4) = R(0) | 0x1u;
    R(0) = (0 + 1);
    st16(base, (R(3) + 164), R(4));
    st32(base, (R(3) + 116), R(0));
L_8091597C:;
    R(0) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 616), R(0));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(8) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80915990u, 0x80915AD0u, 0);
    R(3) = ld32(base, (R(31) + 616));
    R(4) = R(31) |R(31);
    GM_CALLV(0x8091599Cu, 0x80101940u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809159A4u, 0x80915B40u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809159ACu, 0x80915FB0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1A8220 (fn_2_1A8220, 44 bytes) */
static void bs_m_9159d0(GM_CTX) {
    GM_FN(0x809159D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(3) = ld32(base, (R(3) + 616));
    GM_CALLV(0x809159E8u, 0x80101940u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}

/* fn_2_1A8250 (fn_2_1A8250, 100 bytes) */
static void bs_m_915a00(GM_CTX) {
    GM_FN(0x80915A00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(4) + -24136));
    R(0) = ld8(base, (R(4) + 412));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80915A30; }
    R(3) = (0 + 1);
    goto L_80915A50;
L_80915A30:;
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -8944); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80915A3Cu, 0x80915AD0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80915A44u, 0x80915B40u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80915A4Cu, 0x80915FB0u, 0);
    R(3) = (0 + 1);
L_80915A50:;
    R(0) = lr;
}

/* fn_2_1A82C0 (fn_2_1A82C0, 96 bytes) */
static void bs_m_915a70(GM_CTX) {
    GM_FN(0x80915A70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 616));
    GM_CALLV(0x80915A8Cu, 0x80164B20u, 0);
    st32(base, (f + 8), R(3));
    GM_CALLV(0x80915A94u, 0x8024D5D0u, 0);
    R(0) = ld8(base, (R(3) + 24));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80915AB0; }
    GM_CALLV(0x80915AA4u, 0x801BDEE0u, 0);
    R(4) = R(3) |R(3);
    R(3) = (f + 8);
    GM_CALLV(0x80915AB0u, 0x80253E20u, 0);
L_80915AB0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80915AB8u, 0x80915FB0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}

/* fn_2_1A8320 (fn_2_1A8320, 112 bytes) */
static void bs_m_915ad0(GM_CTX) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(6) = ld32(base, (R(4) + -24136));
    R(4) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(4) + -8960); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = ld32(base, (R(5) + -24568));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(6) + 388); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 392); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 632); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 636); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 640); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 620); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 624); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 628); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 656); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 660); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 664); stfs(base, ea_, ctx->f[3].d); }
}

/* fn_2_1A8390 (fn_2_1A8390, 1124 bytes) */
static void bs_m_915b40(GM_CTX) {
    GM_FN(0x80915B40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(0) = (0 + 0x43300000u);
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -8960);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = ld32(base, (R(4) + -24136));
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(5) + -24336); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + -24340); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(6) + 396); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    { uint32_t ea_ = (R(3) + 620); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 624); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[2].d * ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 628); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 632); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 636); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[30].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(3) + 640); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 644); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[29].u = ctx->f[28].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(3) + 648); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 348); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(3) + 352); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 356); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 360); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 364); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 368); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 372); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 376); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 380); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = R(3) + 248; R(12) = ld32(base, ea_); R(3) = ea_; }
    st32(base, (f + 112), R(0));
    R(12) = ld32(base, (R(12) + 20));
    st32(base, (f + 120), R(0));
    ctx->ctr = R(12);
    GM_CALLV(0x80915C1Cu, ctx->ctr, 0);
    ctx->f[1].u = ctx->f[31].u;
    { uint32_t ea_ = (R(31) + 8); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[30].u;
    { uint32_t ea_ = (R(31) + 12); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[29].u;
    R(3) = (R(30) + 112);
    ctx->f[4].u = ctx->f[28].u;
    GM_CALLV(0x80915C3Cu, 0x802C6AE0u, 0);
    R(3) = (0 + 0x80350000u);
    { uint32_t ea_ = (R(31) + 24); ctx->f[2].u = ld64(base, ea_); }
    R(5) = (R(3) + 1248);
    R(0) = ld16(base, (R(3) + 1248));
    R(3) = ld16(base, (R(5) + 14));
    st32(base, (f + 116), R(3));
    R(4) = ld16(base, (R(5) + 12));
    { uint32_t ea_ = (f + 112); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (f + 124), R(4));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[2].d);
    R(3) = ld16(base, (R(5) + 2));
    { uint32_t ea_ = (f + 120); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (f + 116), R(3));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[2].d);
    st32(base, (f + 124), R(0));
    { uint32_t ea_ = (f + 112); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 120); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x80915C9Cu, 0x800B54B0u, 0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80915E68; }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 64); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -23424));
    R(4) = (R(31) + 32);
    ctx->f[0].u = fctiw_bits(ctx->f[5].d, 1);
    { uint32_t ea_ = (R(31) + 24); ctx->f[1].u = ld64(base, ea_); }
    R(3) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (f + 160); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld16(base, (R(3) + 4));
    st32(base, (f + 116), R(0));
    R(0) = ld32(base, (f + 164));
    { uint32_t ea_ = (f + 112); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 72); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = R(0) ^ 0x80000000u;
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d / ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 56); ctx->f[6].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    { uint32_t ea_ = (f + 136); st64(base, ea_, ctx->f[1].u); }
    R(0) = ld32(base, (f + 140));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[2].d);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 116), R(0));
    ctx->f[2].u = fctiw_bits(ctx->f[1].d, 1);
    { uint32_t ea_ = (f + 112); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 128); st64(base, ea_, ctx->f[2].u); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[6].d);
    R(0) = ld32(base, (f + 132));
    ctx->f[1].u = fctiw_bits(ctx->f[4].d, 1);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 124), R(0));
    { uint32_t ea_ = (f + 152); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 120); ctx->f[1].u = ld64(base, ea_); }
    R(0) = ld32(base, (f + 156));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[6].d);
    R(0) = R(0) & 0x1u;
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 116), R(0));
    ctx->f[3].u = fctiw_bits(ctx->f[1].d, 1);
    { uint32_t ea_ = (f + 112); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 144); st64(base, ea_, ctx->f[3].u); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[6].d);
    R(0) = ld32(base, (f + 148));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[2].d);
    R(0) = R(0) & 0x1u;
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 124), R(0));
    ctx->f[2].u = fctiw_bits(ctx->f[4].d, 1);
    { uint32_t ea_ = (f + 120); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[6].d);
    { uint32_t ea_ = (f + 168); st64(base, ea_, ctx->f[2].u); }
    R(0) = ld32(base, (f + 172));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
    st32(base, (f + 124), R(3));
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 116), R(0));
    { uint32_t ea_ = (f + 120); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 112); ctx->f[2].u = ld64(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d - ctx->f[6].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[6].d);
    ctx->f[3].u = fctiw_bits(ctx->f[5].d, 1);
    ctx->f[2].u = fctiw_bits(ctx->f[4].d, 1);
    { uint32_t ea_ = (f + 176); st64(base, ea_, ctx->f[3].u); }
    { uint32_t ea_ = (f + 184); st64(base, ea_, ctx->f[2].u); }
    R(3) = ld32(base, (f + 180));
    R(0) = ld32(base, (f + 188));
    R(3) = rotl32(R(3), 2) & 0xCu;
    R(0) = rotl32(R(0), 2) & 0xCu;
    R(3) = ld32(base, (R(4) + R(3)));
    R(0) = ld32(base, (R(4) + R(0)));
    R(3) = R(3) ^ 0x80000000u;
    st32(base, (f + 124), R(3));
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 116), R(0));
    { uint32_t ea_ = (f + 120); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 112); ctx->f[2].u = ld64(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[6].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[6].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[5].d + ctx->f[3].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[4].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[28].d - ctx->f[29].d);
    { uint32_t ea_ = (R(31) + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[0].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[6].d);
    R(0) = ld16(base, (R(30) + 164));
    ctx->f[4].u = ctx->f[4].u & ~0x8000000000000000ull;
    R(0) = R(0) | 0x1u;
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[31].d - ctx->f[30].d);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[7].d); }
    ctx->f[0].d = frsp(ctx->f[4].d);
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (f + 80); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[6].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[7].d); }
    st16(base, (R(30) + 164), R(0));
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[3].d = frsp(ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d / ctx->f[5].d);
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[0].d); }
    goto L_80915ECC;
L_80915E68:;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[28].d - ctx->f[29].d);
    { uint32_t ea_ = (f + 76); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d - ctx->f[30].d);
    { uint32_t ea_ = (f + 72); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[5].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d * ctx->f[4].d);
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[2].d = frsp(ctx->f[2].d);
    ctx->f[7].d = frsp(ctx->f[5].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d * ctx->f[3].d);
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d / ctx->f[3].d);
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[6].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[7].d / ctx->f[4].d);
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[0].d); }
L_80915ECC:;
    { uint32_t ea_ = (R(31) + 0); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(3) = (R(30) + 480);
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld16(base, (R(30) + 164));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 88); ctx->f[9].d = ctx->ps1[9] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 92); ctx->f[8].d = ctx->ps1[8] = ldfs(base, ea_); }
    R(0) = R(0) | 0x1u;
    { uint32_t ea_ = (f + 96); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 100); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 104); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 644); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 648); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 120); stfs(base, ea_, ctx->f[9].d); }
    st16(base, (R(30) + 164), R(0));
    { uint32_t ea_ = (R(30) + 124); stfs(base, ea_, ctx->f[8].d); }
    { uint32_t ea_ = (R(30) + 152); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(30) + 156); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(30) + 160); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(30) + 580); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 584); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 588); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 592); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 596); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 600); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 604); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 608); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 612); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 480));
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80915F50u, ctx->ctr, 0);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + -24336); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 384);
    ctx->f[3].u = ctx->f[2].u;
    ctx->f[4].u = ctx->f[1].u;
    GM_CALLV(0x80915F6Cu, 0x802BF420u, 0);
    R(0) = lr;
}

/* fn_2_1A8800 (fn_2_1A8800, 144 bytes) */
static void bs_m_915fb0(GM_CTX) {
    GM_FN(0x80915FB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 616));
    GM_CALLV(0x80915FCCu, 0x80164B20u, 0);
    st32(base, (f + 16), R(3));
    R(3) = (R(31) + 248);
    R(4) = (f + 16);
    GM_CALLV(0x80915FDCu, 0x802BE880u, 0);
    R(0) = ld32(base, (f + 16));
    R(3) = (R(31) + 112);
    st32(base, (f + 8), R(0));
    R(4) = (f + 8);
    R(12) = ld32(base, (R(31) + 168));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80915FFCu, ctx->ctr, 0);
    R(3) = (0 + 1);
    GM_CALLV(0x80916004u, 0x80164B20u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (R(31) + 384);
    R(4) = (f + 12);
    R(12) = ld32(base, (R(31) + 384));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80916020u, ctx->ctr, 0);
    R(3) = (R(31) + 480);
    R(4) = (f + 12);
    GM_CALLV(0x8091602Cu, 0x802BE880u, 0);
    R(0) = lr;
}

/* fn_2_1A8890 (fn_2_1A8890, 88 bytes) */
static void bs_m_916040(GM_CTX) {
    GM_FN(0x80916040); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8091607C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8091606Cu, 0x8006C490u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8091607C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8091607Cu, 0x80162920u, 0);
L_8091607C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* fn_2_1A88F0 (fn_2_1A88F0, 72 bytes) */
static void bs_m_9160a0(GM_CTX) {
    GM_FN(0x809160A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x809A0000u);
    R(3) = (R(31) + 4852);
    GM_CALLV(0x809160BCu, 0x80915750u, 0);
    R(4) = (0 + 0x80910000u);
    R(5) = (0 + 0x809A0000u);
    R(3) = (R(31) + 4852);
    R(4) = (R(4) + 22368);
    R(5) = (R(5) + 4840);
    GM_CALLV(0x809160D4u, 0x8076D820u, 0);
    R(0) = lr;
}

/* fn_2_1C5BA0 (fn_2_1C5BA0, 220 bytes) */
static void bs_m_933350(GM_CTX) {
    GM_FRAME(80); gptr f = gm_frame_sp;
    R(4) = (0 + 0x809A0000u);
    R(5) = (0 + 0x80940000u);
    R(0) = ld8(base, (R(4) + 11432));
    R(5) = (R(5) + -7608);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80933424; }
    R(3) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(5) + 12); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(3) = (R(3) + 11352);
    { uint32_t ea_ = (R(5) + 8); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 16); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(5) + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 16); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 20); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 24); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 32); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 36); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 40); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 44); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 48); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 52); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 56); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 60); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 64); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 68); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 72); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 76); stfs(base, ea_, ctx->f[4].d); }
    st8(base, (R(4) + 11432), R(0));
L_80933424:;
}


/* fn_2_124200 (fn_2_124200, 88 bytes) */
static void bs_m_8919b0(GM_CTX) {
    R(11) = (0 + 0x10000u);
    R(12) = (0 + 0);
    R(10) = (0 + 1);
    R(8) = (0 + 16384);
    R(9) = (R(11) + -16384);
    R(0) = (0 + 12288);
    st32(base, (R(3) + 1148), R(12));
    R(4) = R(3) |R(3);
    R(5) = (R(3) + 1148);
    R(6) = (R(3) + 1160);
    st32(base, (R(3) + 1152), R(12));
    R(7) = (R(3) + 1172);
    st32(base, (R(3) + 1156), R(12));
    st32(base, (R(3) + 1160), R(12));
    st32(base, (R(3) + 1164), R(12));
    st32(base, (R(3) + 1168), R(11));
    st32(base, (R(3) + 1172), R(10));
    st32(base, (R(3) + 1176), R(9));
    st32(base, (R(3) + 1180), R(8));
    st32(base, (R(3) + 1184), R(0));
    R(3) = (R(3) + 492);
    GM_TAIL(0x8006D090u, 0); return;
}

/* fn_2_124260 (fn_2_124260, 112 bytes) */
static void bs_m_891a10(GM_CTX) {
    GM_FN(0x80891A10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80891A40u, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    st8(base, (R(30) + 909), R(0));
    R(3) = (R(30) + 916);
    R(4) = (R(4) + -7360);
    st32(base, (R(30) + 1284), R(31));
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80891A68u, ctx->ctr, 0);
    R(0) = lr;
}

/* fn_2_124340 (fn_2_124340, 276 bytes) */
static void bs_m_891af0(GM_CTX) {
    GM_FN(0x80891AF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80940000u);
    { uint32_t ea_ = (R(5) + -22452); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(3) = ld8(base, (R(4) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80891B2Cu, 0x8005F900u, 0);
    R(31) = R(3) |R(3);
    R(4) = (0 + 4);
    GM_CALLV(0x80891B38u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80891B5C; }
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_80891BE0;
L_80891B5C:;
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x80891B68u, 0x8012DE80u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 80);
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x80891B7Cu, 0x801C0BD0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80891B84u, 0x80056E30u, 0);
    R(4) = R(3) |R(3);
    R(3) = (f + 80);
    R(5) = R(3) |R(3);
    R(4) = (R(4) + 264);
    GM_CALLV(0x80891B98u, 0x801C0540u, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (f + 32);
    ctx->f[2].u = ctx->f[31].u;
    ctx->f[3].u = ctx->f[31].u;
    GM_CALLV(0x80891BACu, 0x801C0BD0u, 0);
    R(3) = (f + 80);
    R(4) = (f + 32);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80891BBCu, 0x801C0540u, 0);
    R(3) = (f + 80);
    R(4) = (f + 20);
    GM_CALLV(0x80891BC8u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 8); stfs(base, ea_, ctx->f[0].d); }
L_80891BE0:;
    R(0) = lr;
}

/* fn_2_1245B0 (fn_2_1245B0, 252 bytes) */
static void bs_m_891d60(GM_CTX) {
    GM_FN(0x80891D60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 1);
    R(30) = R(3) |R(3);
    R(29) = R(4) |R(4);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x80891D98u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -7104);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891DB0u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891E00; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891DD4u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -7040);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891DECu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891E00; }
    R(31) = (0 + 0);
L_80891E00:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80891E40; }
    R(0) = ld16(base, (R(29) + 8));
    cr_cmp_u(ctx, 0, R(0), 0x15Au);
    if ((!CR_BIT(ctx, 2))) { goto L_80891E28; }
    R(0) = (0 + 0);
    st32(base, (R(30) + 1444), R(0));
    R(3) = R(29) |R(29);
    GM_CALLV(0x80891E24u, 0x8081F1A0u, 0);
    goto L_80891E40;
L_80891E28:;
    R(0) = ld32(base, (R(30) + 1444));
    R(0) = R(0) & 0xEu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80891E40; }
    R(3) = R(30) |R(30);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80891E40u, 0x80891A80u, 0);
L_80891E40:;
    R(0) = lr;
}

/* fn_2_1246B0 (fn_2_1246B0, 584 bytes) */
static void bs_m_891e60(GM_CTX) {
    GM_FN(0x80891E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(12) = ld32(base, (R(3) + 916));
    R(31) = (0 + 0x809A0000u);
    R(30) = R(3) |R(3);
    R(29) = R(4) |R(4);
    R(12) = ld32(base, (R(12) + 40));
    R(27) = R(5) |R(5);
    R(31) = (R(31) + -7448);
    R(28) = (0 + 1);
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x80891EA0u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 344);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891EB4u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891F00; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891ED8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 408);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891EECu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891F00; }
    R(28) = (0 + 0);
L_80891F00:;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80892090; }
    R(4) = (0 + 0x80940000u);
    R(3) = (0 + 0x80940000u);
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    { uint32_t ea_ = (R(30) + 232); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(4) + -22448);
    { uint32_t ea_ = (R(3) + -22452); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8089203C; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(28) = (0 + 1);
    R(27) = (0 + 1);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891F4Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 280);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891F60u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891FAC; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891F84u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 152);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891F98u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891FAC; }
    R(27) = (0 + 0);
L_80891FAC:;
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80891FF0; }
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80891FC8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 216);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80891FDCu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80891FF0; }
    R(28) = (0 + 0);
L_80891FF0:;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8089203C; }
    { uint32_t ea_ = (R(30) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(30) + 840));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(30) + 840), R(0));
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(29) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80892090; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    R(5) = (0 + 3);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x80892038u, ctx->ctr, 0);
    goto L_80892090;
L_8089203C:;
    R(0) = ld32(base, (R(30) + 1444));
    R(0) = R(0) & 0xEu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80892090; }
    R(0) = ld8(base, (R(29) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80892084; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 60);
    GM_CALLV(0x80892060u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892084; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    R(5) = (0 + 3);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x80892084u, ctx->ctr, 0);
L_80892084:;
    R(3) = R(30) |R(30);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80892090u, 0x80891A80u, 0);
L_80892090:;
    R(11) = (f + 32);
    R(0) = lr;
}

/* fn_2_124900 (fn_2_124900, 244 bytes) */
static void bs_m_8920b0(GM_CTX) {
    GM_FN(0x808920B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(30) = ld32(base, (R(3) + 4));
    R(3) = ld32(base, (R(4) + 4));
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = ld8(base, (R(3) + 908));
    R(0) = rotl32(R(0), 3) & 0x1u;
    cr_cmp_u(ctx, 0, R(3), 0x3u);
    R(0) = cntlzw(R(0));
    R(31) = rotl32(R(0), 27) & 0x7FFFFFFu;
    if ((CR_BIT(ctx, 2))) { goto L_8089210C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80892184; }
L_8089210C:;
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80892120u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -7360);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80892138u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80892184; }
    R(0) = ld32(base, (R(29) + 52));
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80892184; }
    R(0) = R(31) ^ 0x1u;
    st8(base, (R(30) + 840), R(0));
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(30) + 916));
    R(4) = (R(4) + -7232);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892178u, ctx->ctr, 0);
    R(0) = ld8(base, (R(28) + 161));
    R(0) = R(0) | 0x2u;
    st8(base, (R(28) + 161), R(0));
L_80892184:;
    R(0) = lr;
}

/* fn_2_124A30 (fn_2_124A30, 4 bytes) */
static void bs_m_8921e0(GM_CTX) {

}

/* fn_2_124AE0 (fn_2_124AE0, 128 bytes) */
static void bs_m_892290(GM_CTX) {
    GM_FN(0x80892290); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80940000u);
    R(4) = (0 + 0x80940000u);
    R(0) = (0 + 9);
    { uint32_t ea_ = (R(5) + -22456); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 1144); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1140); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[1].d);
    { uint32_t ea_ = (R(4) + -22460); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    st8(base, (R(3) + 373), R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 368); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 364); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808922E0u, 0x808919B0u, 0);
    R(5) = ld8(base, (R(31) + 909));
    R(3) = R(31) |R(31);
    R(4) = (0 + 5);
    R(5) = (int8_t)R(5);
    GM_CALLV(0x808922F4u, 0x80065480u, 0);
    R(0) = ld8(base, (R(31) + 909));
    st8(base, (R(31) + 644), R(0));
    R(0) = lr;
}

/* fn_2_124B60 (fn_2_124B60, 80 bytes) */
static void bs_m_892310(GM_CTX) {
    GM_FN(0x80892310); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80892330u, 0x8005F900u, 0);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80892338u, 0x8012E510u, 0);
    R(0) = ld32(base, (R(31) + 300));
    R(3) = R(31) |R(31);
    R(0) = R(0) & 0xFFFFFFFCu;
    st32(base, (R(31) + 300), R(0));
    GM_CALLV(0x8089234Cu, 0x80891950u, 0);
    R(0) = lr;
}

/* fn_2_124BB0 (fn_2_124BB0, 596 bytes) */
static void bs_m_892360(GM_CTX) {
    GM_FN(0x80892360); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(28) = R(3) |R(3);
    R(3) = ld8(base, (R(3) + 909));
    R(30) = (0 + 0x809A0000u);
    R(31) = (0 + 0x80940000u);
    R(30) = (R(30) + -7448);
    R(3) = (int8_t)R(3);
    R(31) = (R(31) + -22504);
    GM_CALLV(0x8089239Cu, 0x8005F900u, 0);
    R(27) = ld8(base, (R(3) + 840));
    R(29) = R(3) |R(3);
    GM_CALLV(0x808923A8u, 0x80129910u, 0);
    R(0) = rotl32(R(27), 2) & 0x3FCu;
    R(4) = (R(31) + 72);
    R(0) = ld32(base, (R(4) + R(0)));
    R(6) = (int16_t)R(3);
    R(3) = ld32(base, (R(28) + 300));
    R(4) = ((int32_t)R(0) * 14336);
    R(5) = (int16_t)ld16(base, (R(29) + 258));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    R(0) = R(6) + R(5);
    R(0) = R(4) + R(0);
    st16(base, (R(28) + 258), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80892440; }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    R(0) = ld8(base, (R(28) + 304));
    st8(base, (R(28) + 840), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80892404; }
    R(12) = ld32(base, (R(28) + 916));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 280);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892400u, ctx->ctr, 0);
    goto L_80892428;
L_80892404:;
    R(0) = ld8(base, (R(29) + 840));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 216);
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(28) + 840), R(0));
    R(12) = ld32(base, (R(28) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892428u, ctx->ctr, 0);
L_80892428:;
    R(12) = ld32(base, (R(28) + 916));
    R(3) = (R(28) + 916);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x8089243Cu, ctx->ctr, 0);
    goto L_80892594;
L_80892440:;
    { uint32_t ea_ = (R(29) + 196); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 204); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[1].d); }
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(3) = ctx->cr;
    R(0) = (0 + 0);
    R(3) = rotl32(R(3), 3) & 0x1u;
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    R(3) = cntlzw(R(3));
    st32(base, (f + 12), R(0));
    R(27) = rotl32(R(3), 27) & 0xFFu;
    if ((!CR_BIT(ctx, 1))) { goto L_808924C8; }
    R(3) = R(28) |R(28);
    R(4) = (f + 12);
    GM_CALLV(0x80892490u, 0x80891C10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808924C8; }
    R(0) = ld32(base, (f + 12));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808924C8; }
    R(0) = R(27) ^ 0x1u;
    st8(base, (R(28) + 840), R(0));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 152);
    R(12) = ld32(base, (R(28) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x808924C4u, ctx->ctr, 0);
    goto L_80892594;
L_808924C8:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 70);
    GM_CALLV(0x808924D4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80892594; }
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80892560; }
    { uint32_t ea_ = (R(28) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 492);
    { uint32_t ea_ = (R(28) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (R(28) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (f + 8);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 80); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892518u, 0x800728C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892560; }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80892560; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80892560; }
    R(0) = R(27) ^ 0x1u;
    st8(base, (R(28) + 840), R(0));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 152);
    R(12) = ld32(base, (R(28) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8089255Cu, ctx->ctr, 0);
    goto L_80892594;
L_80892560:;
    R(3) = (R(28) + 492);
    R(4) = (f + 28);
    GM_CALLV(0x8089256Cu, 0x8006FA40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892594; }
    R(0) = R(27) ^ 0x1u;
    st8(base, (R(28) + 840), R(0));
    R(3) = (R(28) + 916);
    R(4) = (R(30) + 152);
    R(12) = ld32(base, (R(28) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892594u, ctx->ctr, 0);
L_80892594:;
    R(11) = (f + 64);
    R(0) = lr;
}

/* fn_2_125050 (fn_2_125050, 196 bytes) */
static void bs_m_892800(GM_CTX) {
    GM_FN(0x80892800); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80892834u, 0x8005F900u, 0);
    R(0) = ld8(base, (R(30) + 840));
    R(4) = (R(31) + 128);
    { uint32_t ea_ = (R(3) + 232); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 136); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d + ctx->f[1].d);
    GM_CALLV(0x8089285Cu, 0x80065CB0u, 0);
    R(5) = ld32(base, (R(30) + 1436));
    R(0) = (0 + 0);
    R(4) = ld32(base, (R(30) + 1160));
    R(3) = ld32(base, (R(30) + 1172));
    R(5) = R(5) | 0x1000u;
    { uint32_t ea_ = (R(31) + 120); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = R(4) | 0x900000u;
    { uint32_t ea_ = (R(31) + 140); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(3) | 0x900000u;
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (R(30) + 1436), R(5));
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 240); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(30) + 1160), R(4));
    st32(base, (R(30) + 1172), R(3));
    st32(base, (R(30) + 1212), R(0));
    R(0) = lr;
}

/* fn_2_125120 (fn_2_125120, 44 bytes) */
static void bs_m_8928d0(GM_CTX) {
    R(4) = (0 + 0xFF700000u);
    R(6) = ld32(base, (R(3) + 1160));
    R(5) = (R(4) + -1);
    R(0) = ld32(base, (R(3) + 1172));
    R(4) = R(6) &R(5);
    R(6) = (0 + 0);
    R(0) = R(0) &R(5);
    st16(base, (R(3) + 258), R(6));
    st32(base, (R(3) + 1160), R(4));
    st32(base, (R(3) + 1172), R(0));
}

/* fn_2_125150 (fn_2_125150, 864 bytes) */
static void bs_m_892900(GM_CTX) {
    GM_FN(0x80892900); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80892928u, 0x8006CDE0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80892930u, 0x8006CD40u, 0);
    R(3) = (R(30) + 258);
    R(4) = (0 + 0);
    R(5) = (0 + 512);
    GM_CALLV(0x80892940u, 0x8015F4F0u, 0);
    R(0) = ld32(base, (R(30) + 1212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80892BAC; }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 144); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    R(3) = ld8(base, (R(30) + 911));
    GM_CALLV(0x80892970u, 0x80075270u, 0);
    R(0) = (R(3) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_80892A70; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 112); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 116); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 120); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld8(base, (R(30) + 911));
    R(4) = ld8(base, (R(30) + 721));
    GM_CALLV(0x808929A4u, 0x80076530u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    R(5) = (0 + 0);
    if ((!CR_BIT(ctx, 0))) { goto L_808929B4; }
    R(5) = (0 + 1);
L_808929B4:;
    R(0) = ld8(base, (R(30) + 911));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 112);
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(3) + -24856));
    R(5) = R(5) |R(0);
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[0].d); }
    R(7) = (f + 64);
    R(6) = (0 + -1);
    { uint32_t ea_ = (f + 108); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x808929F4u, 0x800929F0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 32);
    R(29) = ld32(base, (R(4) + -25248));
    R(4) = (f + 112);
    GM_CALLV(0x80892A08u, 0x8006A4B0u, 0);
    R(3) = R(29) |R(29);
    R(5) = (f + 32);
    R(4) = (0 + 642);
    R(6) = (0 + 0);
    GM_CALLV(0x80892A1Cu, 0x80198C30u, 0);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 112); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -25136));
    R(4) = (0 + 4);
    { uint32_t ea_ = (f + 116); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80892A34u, 0x80078410u, 0);
    { uint32_t ea_ = (R(30) + 232); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 156); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 152); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 248); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[1].d); }
    if ((!CR_BIT(ctx, 0))) { goto L_80892A64; }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[3].d); }
L_80892A64:;
    R(0) = (0 + 1);
    st32(base, (R(30) + 1212), R(0));
    goto L_80892BAC;
L_80892A70:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_80892B10; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (f + 88);
    { uint32_t ea_ = (R(31) + 148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(7) = (f + 52);
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[0].d); }
    R(6) = (0 + -1);
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(3) + -24856));
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[1].d); }
    R(0) = ld8(base, (R(30) + 911));
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    R(5) = R(0) | 0x7u;
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892AC4u, 0x800929F0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 24);
    R(29) = ld32(base, (R(4) + -25248));
    R(4) = (f + 88);
    GM_CALLV(0x80892AD8u, 0x8006A4B0u, 0);
    R(3) = R(29) |R(29);
    R(5) = (f + 24);
    R(4) = (0 + 643);
    R(6) = (0 + 0);
    GM_CALLV(0x80892AECu, 0x80198C30u, 0);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 88); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -25136));
    R(4) = (0 + 6);
    { uint32_t ea_ = (f + 92); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80892B04u, 0x80078410u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 1212), R(0));
    goto L_80892BAC;
L_80892B10:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80892BAC; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (f + 76);
    { uint32_t ea_ = (R(31) + 148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(7) = (f + 40);
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[0].d); }
    R(6) = (0 + -1);
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 80); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(3) + -24856));
    { uint32_t ea_ = (f + 84); stfs(base, ea_, ctx->f[1].d); }
    R(0) = ld8(base, (R(30) + 911));
    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    R(5) = R(0) | 0x5u;
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892B64u, 0x800929F0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 16);
    R(29) = ld32(base, (R(4) + -25248));
    R(4) = (f + 76);
    GM_CALLV(0x80892B78u, 0x8006A4B0u, 0);
    R(3) = R(29) |R(29);
    R(5) = (f + 16);
    R(4) = (0 + 644);
    R(6) = (0 + 0);
    GM_CALLV(0x80892B8Cu, 0x80198C30u, 0);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -25136));
    R(4) = (0 + 6);
    { uint32_t ea_ = (f + 80); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80892BA4u, 0x80078410u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 1212), R(0));
L_80892BAC:;
    R(3) = (R(30) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x80892BB8u, 0x8006FA40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892C10; }
    { uint32_t ea_ = (R(30) + 232); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80892BE0; }
    R(0) = (0 + 0);
    st8(base, (R(30) + 840), R(0));
    goto L_80892BE8;
L_80892BE0:;
    R(0) = (0 + 1);
    st8(base, (R(30) + 840), R(0));
L_80892BE8:;
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(30) + 916);
    R(4) = (R(4) + -7040);
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892C0Cu, ctx->ctr, 0);
    goto L_80892C44;
L_80892C10:;
    R(3) = (R(30) + 492);
    GM_CALLV(0x80892C18u, 0x80072BC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892C44; }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x809A0000u);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(30) + 916);
    R(4) = (R(4) + -7104);
    R(12) = ld32(base, (R(30) + 916));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80892C44u, ctx->ctr, 0);
L_80892C44:;
    R(0) = lr;
}

/* fn_2_1254B0 (fn_2_1254B0, 432 bytes) */
static void bs_m_892c60(GM_CTX) {
    GM_FN(0x80892C60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = (0 + 0x80980000u);
    R(30) = (R(30) + -32200);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1004);
    R(4) = (R(30) + 44);
    GM_CALLV(0x80892C98u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 1072);
    R(4) = (R(29) + 1008);
    R(5) = (f + 8);
    R(6) = (0 + 1);
    GM_CALLV(0x80892CB0u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1008);
    R(4) = (R(29) + 1072);
    GM_CALLV(0x80892CC0u, 0x80169F80u, 0);
    { uint32_t ea_ = (R(31) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1072);
    GM_CALLV(0x80892CCCu, 0x801680E0u, 0);
    R(0) = ld32(base, (R(29) + 1436));
    R(3) = (R(30) + 52);
    { uint32_t ea_ = (R(29) + 1220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (f + 24);
    R(0) = R(0) | 0x1000u;
    st32(base, (R(29) + 1436), R(0));
    { uint32_t ea_ = (R(29) + 1216); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 160); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892D08u, 0x8016C890u, 0);
    R(3) = (R(30) + 72);
    R(5) = (R(29) + 1216);
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80892D20u, 0x8016C890u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 16);
    R(30) = ld32(base, (R(4) + -25248));
    R(4) = (R(29) + 172);
    GM_CALLV(0x80892D34u, 0x8006A4B0u, 0);
    R(3) = R(30) |R(30);
    R(5) = (f + 16);
    R(4) = (0 + 637);
    R(6) = (0 + 0);
    GM_CALLV(0x80892D48u, 0x80198C30u, 0);
    R(0) = ld8(base, (R(29) + 909));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((CR_BIT(ctx, 1))) { goto L_80892D78; }
    R(3) = (0 + 0x80430000u);
    R(4) = (int8_t)R(0);
    R(3) = ld32(base, (R(3) + -24568));
    R(5) = (0 + 11);
    R(6) = (0 + 3);
    R(7) = (0 + 12);
    R(8) = (0 + 0);
    GM_CALLV(0x80892D74u, 0x800D8B00u, 0);
    goto L_80892D98;
L_80892D78:;
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + -1);
    R(3) = ld32(base, (R(3) + -24568));
    R(5) = (0 + 11);
    R(6) = (0 + 1);
    R(7) = (0 + 12);
    R(8) = (0 + 0);
    GM_CALLV(0x80892D98u, 0x800D8B00u, 0);
L_80892D98:;
    { uint32_t ea_ = (R(29) + 1132); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(29) + 1128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(3) = ld32(base, (R(3) + -25136));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(6) = ld8(base, (R(29) + 911));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 40); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 48); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 44));
    R(5) = ld32(base, (f + 52));
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x80892DD4u, 0x800777B0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 5);
    R(5) = (0 + -1);
    GM_CALLV(0x80892DE4u, 0x80065480u, 0);
    R(3) = (R(29) + 1228);
    GM_CALLV(0x80892DECu, 0x8007F950u, 0);
    R(0) = (0 + 60);
    st32(base, (R(29) + 1188), R(0));
    R(0) = lr;
}

/* fn_2_125670 (fn_2_125670, 148 bytes) */
static void bs_m_892e20(GM_CTX) {
    GM_FN(0x80892E20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 1008));
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    R(3) = (R(3) + 1008);
    GM_CALLV(0x80892E54u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 100); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1228);
    { uint32_t ea_ = (R(30) + 1140); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    { uint32_t ea_ = (R(30) + 1144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 52); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    GM_CALLV(0x80892E80u, 0x8007FBF0u, 0);
    R(3) = (R(30) + 1072);
    GM_CALLV(0x80892E88u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80892E9C; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    GM_CALLV(0x80892E9Cu, 0x80064D10u, 0);
L_80892E9C:;
    R(0) = lr;
}

/* fn_2_125710 (fn_2_125710, 408 bytes) */
static void bs_m_892ec0(GM_CTX) {
    GM_FN(0x80892EC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = (0 + 0x80980000u);
    R(30) = (R(30) + -32200);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1004);
    R(4) = (R(30) + 44);
    GM_CALLV(0x80892EF8u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(3) = (R(29) + 1072);
    R(4) = (R(29) + 1008);
    R(5) = (f + 8);
    R(6) = (0 + 1);
    GM_CALLV(0x80892F10u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(31) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1008);
    R(4) = (R(29) + 1072);
    GM_CALLV(0x80892F20u, 0x80169F80u, 0);
    { uint32_t ea_ = (R(31) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1072);
    GM_CALLV(0x80892F2Cu, 0x801680E0u, 0);
    R(0) = ld32(base, (R(29) + 1436));
    R(3) = (R(30) + 52);
    { uint32_t ea_ = (R(29) + 1220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (f + 24);
    R(0) = R(0) | 0x1000u;
    st32(base, (R(29) + 1436), R(0));
    { uint32_t ea_ = (R(29) + 1216); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 160); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80892F68u, 0x8016C890u, 0);
    R(3) = (R(30) + 72);
    R(5) = (R(29) + 1216);
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80892F80u, 0x8016C890u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 16);
    R(30) = ld32(base, (R(4) + -25248));
    R(4) = (R(29) + 172);
    GM_CALLV(0x80892F94u, 0x8006A4B0u, 0);
    R(3) = R(30) |R(30);
    R(5) = (f + 16);
    R(4) = (0 + 637);
    R(6) = (0 + 0);
    GM_CALLV(0x80892FA8u, 0x80198C30u, 0);
    R(0) = ld8(base, (R(29) + 909));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((CR_BIT(ctx, 1))) { goto L_80892FD4; }
    R(3) = (0 + 0x80430000u);
    R(4) = (int8_t)R(0);
    R(3) = ld32(base, (R(3) + -24568));
    R(5) = (0 + 11);
    R(6) = (0 + 3);
    R(7) = (0 + 12);
    R(8) = (0 + 0);
    GM_CALLV(0x80892FD4u, 0x800D8B00u, 0);
L_80892FD4:;
    { uint32_t ea_ = (R(29) + 1132); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(29) + 1128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 232); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(6) = ld8(base, (R(29) + 911));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 40); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 48); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 44));
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[2].d); }
    R(5) = ld32(base, (f + 52));
    R(4) = R(4) & 0xFFFFu;
    R(3) = ld32(base, (R(3) + -25136));
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x8089301Cu, 0x800777B0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 5);
    R(5) = (0 + -1);
    GM_CALLV(0x8089302Cu, 0x80065480u, 0);
    R(3) = (R(29) + 1228);
    GM_CALLV(0x80893034u, 0x8007F950u, 0);
    R(0) = (0 + 30);
    st32(base, (R(29) + 1188), R(0));
    R(0) = lr;
}

/* fn_2_1258C0 (fn_2_1258C0, 148 bytes) */
static void bs_m_893070(GM_CTX) {
    GM_FN(0x80893070); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80940000u);
    R(31) = (R(31) + -22504);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 1008));
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    R(3) = (R(3) + 1008);
    GM_CALLV(0x808930A4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 100); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1228);
    { uint32_t ea_ = (R(30) + 1140); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    { uint32_t ea_ = (R(30) + 1144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 52); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    GM_CALLV(0x808930D0u, 0x8007FBF0u, 0);
    R(3) = (R(30) + 1072);
    GM_CALLV(0x808930D8u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808930EC; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    GM_CALLV(0x808930ECu, 0x80064D10u, 0);
L_808930EC:;
    R(0) = lr;
}

/* fn_2_1259A0 (fn_2_1259A0, 4 bytes) */
static void bs_m_893150(GM_CTX) {
    GM_TAIL(0x80891A10u, 0); return;
}

/* fn_2_1259B0 (fn_2_1259B0, 92 bytes) */
static void bs_m_893160(GM_CTX) {
    GM_FN(0x80893160); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8089317Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x809A0000u);
    R(4) = (R(4) + -7424);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80893194u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = lr;
}

/* fn_2_13F200 (fn_2_13F200, 76 bytes) */
static void bs_m_8ac9b0(GM_CTX) {
    GM_FN(0x808AC9B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 952);
    GM_CALLV(0x808AC9C8u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808AC9E4; }
    GM_CALLV(0x808AC9D8u, 0x80064110u, 0);
    R(3) = (0 + 0x80980000u);
    R(3) = (R(3) + -12540);
    st32(base, (R(31) + 96), R(3));
L_808AC9E4:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}

/* fn_2_13F250 (fn_2_13F250, 208 bytes) */
static void bs_m_8aca00(GM_CTX) {
    R(0) = ld32(base, (R(3) + 4));
    R(7) = (0 + 0x80940000u);
    R(7) = (R(7) + -19064);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_808ACA30; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_808ACA3C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808ACA48; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_808ACA54; }
    goto L_808ACA5C;
L_808ACA30:;
    { uint32_t ea_ = (R(7) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 920); stfs(base, ea_, ctx->f[0].d); }
    goto L_808ACA5C;
L_808ACA3C:;
    { uint32_t ea_ = (R(7) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 920); stfs(base, ea_, ctx->f[0].d); }
    goto L_808ACA5C;
L_808ACA48:;
    { uint32_t ea_ = (R(7) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 920); stfs(base, ea_, ctx->f[0].d); }
    goto L_808ACA5C;
L_808ACA54:;
    { uint32_t ea_ = (R(7) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 920); stfs(base, ea_, ctx->f[0].d); }
L_808ACA5C:;
    R(6) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(3) + 920); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(6), 4) & 0xFu;
    R(4) = rotl32(R(6), 8) & 0xFu;
    R(5) = ((int32_t)R(0) * 60);
    { uint32_t ea_ = (R(3) + 916); stfs(base, ea_, ctx->f[0].d); }
    R(0) = rotl32(R(6), 12) & 0x1u;
    CR0(ctx, R(0));
    st32(base, (R(3) + 936), R(5));
    R(0) = ((int32_t)R(4) * 60);
    st32(base, (R(3) + 940), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_808ACA94; }
    { uint32_t ea_ = (R(7) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 928); stfs(base, ea_, ctx->f[0].d); }
    goto L_808ACA9C;
L_808ACA94:;
    { uint32_t ea_ = (R(7) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 928); stfs(base, ea_, ctx->f[0].d); }
L_808ACA9C:;
    R(0) = ld32(base, (R(3) + 936));
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(7) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st32(base, (R(3) + 944), R(5));
    st32(base, (R(3) + 948), R(4));
    { uint32_t ea_ = (R(3) + 924); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 1))) { goto L_808ACAC8; }
    { uint32_t ea_ = (R(7) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 924); stfs(base, ea_, ctx->f[0].d); }
L_808ACAC8:;
    R(3) = (0 + 1);
}

/* fn_2_13F320 (fn_2_13F320, 416 bytes) */
static void bs_m_8acad0(GM_CTX) {
    GM_FN(0x808ACAD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x80940000u);
    R(30) = (R(30) + -19064);
    R(0) = ld32(base, (R(3) + 936));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808ACBF8; }
    R(6) = ld32(base, (R(3) + 940));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808ACBF8; }
    R(5) = ld32(base, (R(3) + 944));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if ((CR_BIT(ctx, 2))) { goto L_808ACB28; }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    if ((CR_BIT(ctx, 2))) { goto L_808ACB78; }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    if ((CR_BIT(ctx, 2))) { goto L_808ACBBC; }
    goto L_808ACBF8;
L_808ACB28:;
    R(4) = ld32(base, (R(3) + 948));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 180);
    if ((!CR_BIT(ctx, 1))) { goto L_808ACB48; }
    R(0) = (R(5) + 1);
    R(4) = (0 + 0);
    st32(base, (R(3) + 948), R(4));
    st32(base, (R(3) + 944), R(0));
    goto L_808ACB50;
L_808ACB48:;
    R(0) = (R(4) + 1);
    st32(base, (R(3) + 948), R(0));
L_808ACB50:;
    { uint32_t ea_ = (R(3) + 920); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + 924);
    { uint32_t ea_ = (R(30) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 0); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 28); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[0].d);
    GM_CALLV(0x808ACB74u, 0x8015F140u, 0);
    goto L_808ACBF8;
L_808ACB78:;
    R(4) = ld32(base, (R(3) + 948));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_808ACB98; }
    R(0) = (R(5) + 1);
    R(4) = (0 + 0);
    st32(base, (R(3) + 948), R(4));
    st32(base, (R(3) + 944), R(0));
    goto L_808ACBA0;
L_808ACB98:;
    R(0) = (R(4) + 1);
    st32(base, (R(3) + 948), R(0));
L_808ACBA0:;
    { uint32_t ea_ = (R(30) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 924);
    { uint32_t ea_ = (R(30) + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 36); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x808ACBB8u, 0x8015F140u, 0);
    goto L_808ACBF8;
L_808ACBBC:;
    R(4) = ld32(base, (R(3) + 948));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(6));
    if ((!CR_BIT(ctx, 1))) { goto L_808ACBD8; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 948), R(0));
    st32(base, (R(3) + 944), R(0));
    goto L_808ACBE0;
L_808ACBD8:;
    R(0) = (R(4) + 1);
    st32(base, (R(3) + 948), R(0));
L_808ACBE0:;
    { uint32_t ea_ = (R(30) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 924);
    { uint32_t ea_ = (R(30) + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 36); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x808ACBF8u, 0x8015F140u, 0);
L_808ACBF8:;
    { uint32_t ea_ = (R(30) + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 920); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 779);
    R(3) = ld32(base, (R(3) + -25244));
    R(6) = (0 + 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 924); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    R(12) = ld32(base, (R(12) + 44));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 12));
    R(5) = (int16_t)R(0);
    ctx->ctr = R(12);
    GM_CALLV(0x808ACC3Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 920); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(31) + 924); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 928); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 916); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* fn_2_13F4C0 (fn_2_13F4C0, 8 bytes) */
static void bs_m_8acc70(GM_CTX) {
    R(3) = (0 + 1);
}

/* fn_2_13F4D0 (fn_2_13F4D0, 88 bytes) */
static void bs_m_8acc80(GM_CTX) {
    GM_FN(0x808ACC80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_808ACCBC; }
    R(4) = (0 + 0);
    GM_CALLV(0x808ACCACu, 0x800642B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_808ACCBC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x808ACCBCu, 0x80162920u, 0);
L_808ACCBC:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
#ifdef GM_BS_VERIFY
#define E(name, len) GM_HLE_INT(name, A(0), len)
#elif defined(GM_BS_COUNT)
#define E(name, len) static void body_##name(GM_CTX); \
    GM_HLE(name) { static int n_; if (!n_++) rt_log("gm", "first call: " #name); body_##name(GM_PASS); } \
    static void body_##name(GM_CTX)
#else
#define E(name, len) GM_HLE(name)
#endif
E(fn_2_FF7E0, 4) { bs_m_86cf90(GM_PASS); }
E(fn_2_1007D0, 4) { bs_m_86df80(GM_PASS); }
E(fn_2_100F20, 4) { bs_m_86e6d0(GM_PASS); }
E(fn_2_1010D0, 4) { bs_m_86e880(GM_PASS); }
E(fn_2_101230, 4) { bs_m_86e9e0(GM_PASS); }
E(fn_2_101470, 4) { bs_m_86ec20(GM_PASS); }
E(fn_2_1018E0, 4) { bs_m_86f090(GM_PASS); }
E(fn_2_101970, 4) { bs_m_86f120(GM_PASS); }
E(fn_2_1019F0, 4) { bs_m_86f1a0(GM_PASS); }
E(fn_2_101A50, 4) { bs_m_86f200(GM_PASS); }
E(fn_2_101AF0, 4) { bs_m_86f2a0(GM_PASS); }
E(fn_2_101B40, 4) { bs_m_86f2f0(GM_PASS); }
E(fn_2_101B70, 4) { bs_m_86f320(GM_PASS); }
E(fn_2_101BB0, 4) { bs_m_86f360(GM_PASS); }
E(fn_2_101CF0, 4) { bs_m_86f4a0(GM_PASS); }
E(fn_2_101D40, 4) { bs_m_86f4f0(GM_PASS); }
E(fn_2_101E60, 4) { bs_m_86f610(GM_PASS); }
E(fn_2_101FA0, 4) { bs_m_86f750(GM_PASS); }
E(fn_2_101FF0, 4) { bs_m_86f7a0(GM_PASS); }
E(fn_2_1021B0, 4) { bs_m_86f960(GM_PASS); }
E(fn_2_102200, 4) { bs_m_86f9b0(GM_PASS); }
E(fn_2_102230, 4) { bs_m_86f9e0(GM_PASS); }
E(fn_2_102260, 4) { bs_m_86fa10(GM_PASS); }
E(fn_2_102350, 4) { bs_m_86fb00(GM_PASS); }
E(fn_2_1023A0, 4) { bs_m_86fb50(GM_PASS); }
E(fn_2_1023F0, 4) { bs_m_86fba0(GM_PASS); }
E(fn_2_102400, 4) { bs_m_86fbb0(GM_PASS); }
E(fn_2_102630, 4) { bs_m_86fde0(GM_PASS); }
E(fn_2_102850, 4) { bs_m_870000(GM_PASS); }
E(fn_2_102910, 4) { bs_m_8700c0(GM_PASS); }
E(fn_2_102980, 4) { bs_m_870130(GM_PASS); }
E(fn_2_102AA0, 4) { bs_m_870250(GM_PASS); }
E(fn_2_102BC0, 4) { bs_m_870370(GM_PASS); }
E(fn_2_102C70, 4) { bs_m_870420(GM_PASS); }
E(fn_2_102CD0, 4) { bs_m_870480(GM_PASS); }
E(fn_2_102D20, 4) { bs_m_8704d0(GM_PASS); }
E(fn_2_102E20, 4) { bs_m_8705d0(GM_PASS); }
E(fn_2_102EB0, 4) { bs_m_870660(GM_PASS); }
E(fn_2_1030C0, 4) { bs_m_870870(GM_PASS); }
E(fn_2_103110, 4) { bs_m_8708c0(GM_PASS); }
E(fn_2_103170, 4) { bs_m_870920(GM_PASS); }
E(fn_2_103270, 4) { bs_m_870a20(GM_PASS); }
E(fn_2_103340, 4) { bs_m_870af0(GM_PASS); }
E(fn_2_103520, 4) { bs_m_870cd0(GM_PASS); }
E(fn_2_103630, 4) { bs_m_870de0(GM_PASS); }
E(fn_2_103A20, 4) { bs_m_8711d0(GM_PASS); }
E(fn_2_103AE0, 4) { bs_m_871290(GM_PASS); }
E(fn_2_103B30, 4) { bs_m_8712e0(GM_PASS); }
E(fn_2_103C50, 4) { bs_m_871400(GM_PASS); }
E(fn_2_103F30, 4) { bs_m_8716e0(GM_PASS); }
E(fn_2_103FA0, 4) { bs_m_871750(GM_PASS); }
E(fn_2_104010, 4) { bs_m_8717c0(GM_PASS); }
E(fn_2_104090, 4) { bs_m_871840(GM_PASS); }
E(fn_2_1042D0, 4) { bs_m_871a80(GM_PASS); }
E(fn_2_104420, 4) { bs_m_871bd0(GM_PASS); }
E(fn_2_104490, 4) { bs_m_871c40(GM_PASS); }
E(fn_2_1045D0, 4) { bs_m_871d80(GM_PASS); }
E(fn_2_1045E0, 4) { bs_m_871d90(GM_PASS); }
E(fn_2_1045F0, 4) { bs_m_871da0(GM_PASS); }
E(fn_2_104650, 4) { bs_m_871e00(GM_PASS); }
E(fn_2_104670, 4) { bs_m_871e20(GM_PASS); }
E(fn_2_104740, 4) { bs_m_871ef0(GM_PASS); }
E(fn_2_104880, 4) { bs_m_872030(GM_PASS); }
E(fn_2_104D40, 4) { bs_m_8724f0(GM_PASS); }
E(fn_2_104D90, 4) { bs_m_872540(GM_PASS); }
E(fn_2_104DE0, 4) { bs_m_872590(GM_PASS); }
E(fn_2_104EF0, 4) { bs_m_8726a0(GM_PASS); }
E(fn_2_104F20, 4) { bs_m_8726d0(GM_PASS); }
E(fn_2_104F30, 4) { bs_m_8726e0(GM_PASS); }
E(fn_2_104F40, 4) { bs_m_8726f0(GM_PASS); }
E(fn_2_104F60, 4) { bs_m_872710(GM_PASS); }
E(fn_2_105080, 4) { bs_m_872830(GM_PASS); }
E(fn_2_1050E0, 4) { bs_m_872890(GM_PASS); }
E(fn_2_1068F0, 4) { bs_m_8740a0(GM_PASS); }
E(fn_2_106C30, 4) { bs_m_8743e0(GM_PASS); }
E(fn_2_106C80, 4) { bs_m_874430(GM_PASS); }
E(fn_2_106D30, 4) { bs_m_8744e0(GM_PASS); }
E(fn_2_106E70, 4) { bs_m_874620(GM_PASS); }
E(fn_2_106ED0, 4) { bs_m_874680(GM_PASS); }
E(fn_2_106F20, 4) { bs_m_8746d0(GM_PASS); }
E(fn_2_106F80, 4) { bs_m_874730(GM_PASS); }
E(fn_2_107190, 4) { bs_m_874940(GM_PASS); }
E(fn_2_1072B0, 4) { bs_m_874a60(GM_PASS); }
E(fn_2_1072E0, 4) { bs_m_874a90(GM_PASS); }
E(fn_2_107330, 4) { bs_m_874ae0(GM_PASS); }
E(fn_2_107390, 4) { bs_m_874b40(GM_PASS); }
E(fn_2_1076A0, 4) { bs_m_874e50(GM_PASS); }
E(fn_2_1076E0, 4) { bs_m_874e90(GM_PASS); }
E(fn_2_1077C0, 4) { bs_m_874f70(GM_PASS); }
E(fn_2_107820, 4) { bs_m_874fd0(GM_PASS); }
E(fn_2_1080A0, 4) { bs_m_875850(GM_PASS); }
E(fn_2_108AE0, 4) { bs_m_876290(GM_PASS); }
E(fn_2_109B20, 4) { bs_m_8772d0(GM_PASS); }
E(fn_2_109BA0, 4) { bs_m_877350(GM_PASS); }
E(fn_2_109C40, 4) { bs_m_8773f0(GM_PASS); }
E(fn_2_109C60, 4) { bs_m_877410(GM_PASS); }
E(fn_2_10AC10, 4) { bs_m_8783c0(GM_PASS); }
E(fn_2_10E980, 4) { bs_m_87c130(GM_PASS); }
E(fn_2_111770, 4) { bs_m_87ef20(GM_PASS); }
E(fn_2_111D70, 4) { bs_m_87f520(GM_PASS); }
E(fn_2_111E40, 4) { bs_m_87f5f0(GM_PASS); }
E(fn_2_111F10, 4) { bs_m_87f6c0(GM_PASS); }
E(fn_2_111F60, 4) { bs_m_87f710(GM_PASS); }
E(fn_2_111FC0, 4) { bs_m_87f770(GM_PASS); }
E(original_onCreate__13daObjKinoko_cFv, 4) { bs_original_onCreate__13daObjKinoko_cFv_87f8e0(GM_PASS); }
E(fn_2_112400, 4) { bs_m_87fbb0(GM_PASS); }
E(fn_2_1124F0, 4) { bs_m_87fca0(GM_PASS); }
E(fn_2_112570, 4) { bs_m_87fd20(GM_PASS); }
E(fn_2_1125A0, 4) { bs_m_87fd50(GM_PASS); }
E(fn_2_112750, 4) { bs_m_87ff00(GM_PASS); }
E(fn_2_112760, 4) { bs_m_87ff10(GM_PASS); }
E(fn_2_112770, 4) { bs_m_87ff20(GM_PASS); }
E(fn_2_112780, 4) { bs_m_87ff30(GM_PASS); }
E(fn_2_113C30, 4) { bs_m_8813e0(GM_PASS); }
E(fn_2_115230, 4) { bs_m_8829e0(GM_PASS); }
E(fn_2_116B70, 4) { bs_m_884320(GM_PASS); }
E(fn_2_119780, 4) { bs_m_886f30(GM_PASS); }
E(fn_2_119BE0, 4) { bs_m_887390(GM_PASS); }
E(fn_2_119C70, 4) { bs_m_887420(GM_PASS); }
E(fn_2_119E30, 4) { bs_m_8875e0(GM_PASS); }
E(fn_2_119F00, 4) { bs_m_8876b0(GM_PASS); }
E(fn_2_11A0C0, 4) { bs_m_887870(GM_PASS); }
E(fn_2_11A110, 4) { bs_m_8878c0(GM_PASS); }
E(fn_2_11A1A0, 4) { bs_m_887950(GM_PASS); }
E(fn_2_11A2E0, 4) { bs_m_887a90(GM_PASS); }
E(fn_2_11A440, 4) { bs_m_887bf0(GM_PASS); }
E(fn_2_11AC40, 4) { bs_m_8883f0(GM_PASS); }
E(fn_2_11AC70, 4) { bs_m_888420(GM_PASS); }
E(fn_2_11ACC0, 4) { bs_m_888470(GM_PASS); }
E(fn_2_11ACE0, 4) { bs_m_888490(GM_PASS); }
E(fn_2_11AD90, 4) { bs_m_888540(GM_PASS); }
E(fn_2_11AED0, 4) { bs_m_888680(GM_PASS); }
E(fn_2_11B010, 4) { bs_m_8887c0(GM_PASS); }
E(fn_2_11B5E0, 4) { bs_m_888d90(GM_PASS); }
E(fn_2_11B610, 4) { bs_m_888dc0(GM_PASS); }
E(fn_2_11B660, 4) { bs_m_888e10(GM_PASS); }
E(fn_2_11B680, 4) { bs_m_888e30(GM_PASS); }
E(fn_2_11E520, 4) { bs_m_88bcd0(GM_PASS); }
E(fn_2_11EB00, 4) { bs_m_88c2b0(GM_PASS); }
E(fn_2_11EC90, 4) { bs_m_88c440(GM_PASS); }
E(fn_2_11EDC0, 4) { bs_m_88c570(GM_PASS); }
E(fn_2_11EE90, 4) { bs_m_88c640(GM_PASS); }
E(fn_2_11EF30, 4) { bs_m_88c6e0(GM_PASS); }
E(fn_2_11EF90, 4) { bs_m_88c740(GM_PASS); }
E(fn_2_11F000, 4) { bs_m_88c7b0(GM_PASS); }
E(fn_2_11F170, 4) { bs_m_88c920(GM_PASS); }
E(fn_2_11F1C0, 4) { bs_m_88c970(GM_PASS); }
E(fn_2_11F220, 4) { bs_m_88c9d0(GM_PASS); }
E(fn_2_11F270, 4) { bs_m_88ca20(GM_PASS); }
E(fn_2_11F410, 4) { bs_m_88cbc0(GM_PASS); }
E(fn_2_11F510, 4) { bs_m_88ccc0(GM_PASS); }
E(fn_2_11F660, 4) { bs_m_88ce10(GM_PASS); }
E(fn_2_11F690, 4) { bs_m_88ce40(GM_PASS); }
E(fn_2_11F6C0, 4) { bs_m_88ce70(GM_PASS); }
E(fn_2_11F820, 4) { bs_m_88cfd0(GM_PASS); }
E(fn_2_11FF30, 4) { bs_m_88d6e0(GM_PASS); }
E(fn_2_120CD0, 4) { bs_m_88e480(GM_PASS); }
E(fn_2_120F00, 4) { bs_m_88e6b0(GM_PASS); }
E(fn_2_1221A0, 4) { bs_m_88f950(GM_PASS); }
E(fn_2_122810, 4) { bs_m_88ffc0(GM_PASS); }
E(fn_2_122820, 4) { bs_m_88ffd0(GM_PASS); }
E(fn_2_122830, 4) { bs_m_88ffe0(GM_PASS); }
E(fn_2_122840, 4) { bs_m_88fff0(GM_PASS); }
E(fn_2_1233F0, 4) { bs_m_890ba0(GM_PASS); }
E(fn_2_123B10, 4) { bs_m_8912c0(GM_PASS); }
E(fn_2_123BA0, 4) { bs_m_891350(GM_PASS); }
E(fn_2_123CE0, 4) { bs_m_891490(GM_PASS); }
E(fn_2_123DD0, 4) { bs_m_891580(GM_PASS); }
E(fn_2_123E30, 4) { bs_m_8915e0(GM_PASS); }
E(fn_2_123E60, 4) { bs_m_891610(GM_PASS); }
E(fn_2_123F00, 4) { bs_m_8916b0(GM_PASS); }
E(fn_2_124050, 4) { bs_m_891800(GM_PASS); }
E(fn_2_1240A0, 4) { bs_m_891850(GM_PASS); }
E(fn_2_1241A0, 4) { bs_m_891950(GM_PASS); }
E(fn_2_124A00, 4) { bs_m_8921b0(GM_PASS); }
E(fn_2_124A40, 4) { bs_m_8921f0(GM_PASS); }
E(fn_2_125960, 4) { bs_m_893110(GM_PASS); }
E(fn_2_125A10, 4) { bs_m_8931c0(GM_PASS); }
E(fn_2_125AA0, 4) { bs_m_893250(GM_PASS); }
E(fn_2_127C40, 4) { bs_m_8953f0(GM_PASS); }
E(fn_2_1286D0, 4) { bs_m_895e80(GM_PASS); }
E(fn_2_1299D0, 4) { bs_m_897180(GM_PASS); }
E(fn_2_12A3C0, 4) { bs_m_897b70(GM_PASS); }
E(fn_2_12C550, 4) { bs_m_899d00(GM_PASS); }
E(fn_2_12C890, 4) { bs_m_89a040(GM_PASS); }
E(fn_2_12C980, 4) { bs_m_89a130(GM_PASS); }
E(fn_2_12C990, 4) { bs_m_89a140(GM_PASS); }
E(fn_2_12CAC0, 4) { bs_m_89a270(GM_PASS); }
E(fn_2_12CB40, 4) { bs_m_89a2f0(GM_PASS); }
E(fn_2_12CBC0, 4) { bs_m_89a370(GM_PASS); }
E(fn_2_12CBD0, 4) { bs_m_89a380(GM_PASS); }
E(fn_2_12D0A0, 4) { bs_m_89a850(GM_PASS); }
E(fn_2_12D150, 4) { bs_m_89a900(GM_PASS); }
E(fn_2_12D210, 4) { bs_m_89a9c0(GM_PASS); }
E(fn_2_12D290, 4) { bs_m_89aa40(GM_PASS); }
E(fn_2_12D330, 4) { bs_m_89aae0(GM_PASS); }
E(fn_2_12D850, 4) { bs_m_89b000(GM_PASS); }
E(fn_2_12ED30, 4) { bs_m_89c4e0(GM_PASS); }
E(fn_2_1305D0, 4) { bs_m_89dd80(GM_PASS); }
E(fn_2_1322B0, 4) { bs_m_89fa60(GM_PASS); }
E(fn_2_132DE0, 4) { bs_m_8a0590(GM_PASS); }
E(fn_2_1332A0, 4) { bs_m_8a0a50(GM_PASS); }
E(fn_2_133370, 4) { bs_m_8a0b20(GM_PASS); }
E(fn_2_1335D0, 4) { bs_m_8a0d80(GM_PASS); }
E(fn_2_133640, 4) { bs_m_8a0df0(GM_PASS); }
E(fn_2_133670, 4) { bs_m_8a0e20(GM_PASS); }
E(fn_2_1336B0, 4) { bs_m_8a0e60(GM_PASS); }
E(fn_2_1337E0, 4) { bs_m_8a0f90(GM_PASS); }
E(fn_2_133920, 4) { bs_m_8a10d0(GM_PASS); }
E(fn_2_133B10, 4) { bs_m_8a12c0(GM_PASS); }
E(fn_2_133C70, 4) { bs_m_8a1420(GM_PASS); }
E(fn_2_133D00, 4) { bs_m_8a14b0(GM_PASS); }
E(fn_2_133DA0, 4) { bs_m_8a1550(GM_PASS); }
E(fn_2_133DF0, 4) { bs_m_8a15a0(GM_PASS); }
E(fn_2_133E50, 4) { bs_m_8a1600(GM_PASS); }
E(fn_2_134000, 4) { bs_m_8a17b0(GM_PASS); }
E(fn_2_134020, 4) { bs_m_8a17d0(GM_PASS); }
E(fn_2_1342E0, 4) { bs_m_8a1a90(GM_PASS); }
E(fn_2_134370, 4) { bs_m_8a1b20(GM_PASS); }
E(fn_2_134F10, 4) { bs_m_8a26c0(GM_PASS); }
E(fn_2_139AD0, 4) { bs_m_8a7280(GM_PASS); }
E(fn_2_13A730, 4) { bs_m_8a7ee0(GM_PASS); }
E(fn_2_13B210, 4) { bs_m_8a89c0(GM_PASS); }
E(fn_2_13BE40, 4) { bs_m_8a95f0(GM_PASS); }
E(fn_2_13C850, 4) { bs_m_8aa000(GM_PASS); }
E(fn_2_13E440, 4) { bs_m_8abbf0(GM_PASS); }
E(fn_2_13EBF0, 4) { bs_m_8ac3a0(GM_PASS); }
E(fn_2_13EC50, 4) { bs_m_8ac400(GM_PASS); }
E(fn_2_13ECB0, 4) { bs_m_8ac460(GM_PASS); }
E(fn_2_13EDF0, 4) { bs_m_8ac5a0(GM_PASS); }
E(fn_2_13EE00, 4) { bs_m_8ac5b0(GM_PASS); }
E(fn_2_13EE10, 4) { bs_m_8ac5c0(GM_PASS); }
E(fn_2_1425D0, 4) { bs_m_8afd80(GM_PASS); }
E(fn_2_142890, 4) { bs_m_8b0040(GM_PASS); }
E(fn_2_142FB0, 4) { bs_m_8b0760(GM_PASS); }
E(fn_2_143BA0, 4) { bs_m_8b1350(GM_PASS); }
E(fn_2_143E30, 4) { bs_m_8b15e0(GM_PASS); }
E(fn_2_143E90, 4) { bs_m_8b1640(GM_PASS); }
E(fn_2_143EA0, 4) { bs_m_8b1650(GM_PASS); }
E(fn_2_143EB0, 4) { bs_m_8b1660(GM_PASS); }
E(fn_2_143ED0, 4) { bs_m_8b1680(GM_PASS); }
E(fn_2_143EF0, 4) { bs_m_8b16a0(GM_PASS); }
E(fn_2_143F40, 4) { bs_m_8b16f0(GM_PASS); }
E(fn_2_143F60, 4) { bs_m_8b1710(GM_PASS); }
E(fn_2_143F70, 4) { bs_m_8b1720(GM_PASS); }
E(fn_2_1443E0, 4) { bs_m_8b1b90(GM_PASS); }
E(fn_2_1443F0, 4) { bs_m_8b1ba0(GM_PASS); }
E(fn_2_144450, 4) { bs_m_8b1c00(GM_PASS); }
E(fn_2_1446F0, 4) { bs_m_8b1ea0(GM_PASS); }
E(fn_2_144700, 4) { bs_m_8b1eb0(GM_PASS); }
E(fn_2_144E90, 4) { bs_m_8b2640(GM_PASS); }
E(fn_2_144ED0, 4) { bs_m_8b2680(GM_PASS); }
E(fn_2_144F30, 4) { bs_m_8b26e0(GM_PASS); }
E(fn_2_145010, 4) { bs_m_8b27c0(GM_PASS); }
E(fn_2_145020, 4) { bs_m_8b27d0(GM_PASS); }
E(fn_2_145030, 4) { bs_m_8b27e0(GM_PASS); }
E(fn_2_145090, 4) { bs_m_8b2840(GM_PASS); }
E(fn_2_145150, 4) { bs_m_8b2900(GM_PASS); }
E(fn_2_145180, 4) { bs_m_8b2930(GM_PASS); }
E(fn_2_145260, 4) { bs_m_8b2a10(GM_PASS); }
E(fn_2_1452F0, 4) { bs_m_8b2aa0(GM_PASS); }
E(fn_2_145370, 4) { bs_m_8b2b20(GM_PASS); }
E(fn_2_145430, 4) { bs_m_8b2be0(GM_PASS); }
E(fn_2_1454F0, 4) { bs_m_8b2ca0(GM_PASS); }
E(fn_2_145570, 4) { bs_m_8b2d20(GM_PASS); }
E(fn_2_147310, 4) { bs_m_8b4ac0(GM_PASS); }
E(fn_2_147BF0, 4) { bs_m_8b53a0(GM_PASS); }
E(fn_2_147FE0, 4) { bs_m_8b5790(GM_PASS); }
E(fn_2_148230, 4) { bs_m_8b59e0(GM_PASS); }
E(fn_2_148DD0, 4) { bs_m_8b6580(GM_PASS); }
E(fn_2_149060, 4) { bs_m_8b6810(GM_PASS); }
E(fn_2_1490B0, 4) { bs_m_8b6860(GM_PASS); }
E(fn_2_149130, 4) { bs_m_8b68e0(GM_PASS); }
E(fn_2_149190, 4) { bs_m_8b6940(GM_PASS); }
E(fn_2_1491F0, 4) { bs_m_8b69a0(GM_PASS); }
E(fn_2_149310, 4) { bs_m_8b6ac0(GM_PASS); }
E(fn_2_1493F0, 4) { bs_m_8b6ba0(GM_PASS); }
E(fn_2_149530, 4) { bs_m_8b6ce0(GM_PASS); }
E(fn_2_149590, 4) { bs_m_8b6d40(GM_PASS); }
E(fn_2_1495C0, 4) { bs_m_8b6d70(GM_PASS); }
E(fn_2_1495F0, 4) { bs_m_8b6da0(GM_PASS); }
E(fn_2_149630, 4) { bs_m_8b6de0(GM_PASS); }
E(fn_2_1497A0, 4) { bs_m_8b6f50(GM_PASS); }
E(fn_2_1498B0, 4) { bs_m_8b7060(GM_PASS); }
E(fn_2_149AE0, 4) { bs_m_8b7290(GM_PASS); }
E(fn_2_149E20, 4) { bs_m_8b75d0(GM_PASS); }
E(fn_2_149E40, 4) { bs_m_8b75f0(GM_PASS); }
E(fn_2_149F80, 4) { bs_m_8b7730(GM_PASS); }
E(fn_2_14A260, 4) { bs_m_8b7a10(GM_PASS); }
E(fn_2_14A270, 4) { bs_m_8b7a20(GM_PASS); }
E(fn_2_14AEF0, 4) { bs_m_8b86a0(GM_PASS); }
E(fn_2_14BB90, 4) { bs_m_8b9340(GM_PASS); }
E(fn_2_14CD60, 4) { bs_m_8ba510(GM_PASS); }
E(fn_2_14D2F0, 4) { bs_m_8baaa0(GM_PASS); }
E(fn_2_14DD70, 4) { bs_m_8bb520(GM_PASS); }
E(fn_2_14E9D0, 4) { bs_m_8bc180(GM_PASS); }
E(fn_2_1501B0, 4) { bs_m_8bd960(GM_PASS); }
E(fn_2_150F40, 4) { bs_m_8be6f0(GM_PASS); }
E(fn_2_151510, 4) { bs_m_8becc0(GM_PASS); }
E(fn_2_151CA0, 4) { bs_m_8bf450(GM_PASS); }
E(fn_2_151FE0, 4) { bs_m_8bf790(GM_PASS); }
E(fn_2_152120, 4) { bs_m_8bf8d0(GM_PASS); }
E(fn_2_152370, 4) { bs_m_8bfb20(GM_PASS); }
E(fn_2_152450, 4) { bs_m_8bfc00(GM_PASS); }
E(fn_2_152480, 4) { bs_m_8bfc30(GM_PASS); }
E(fn_2_1524C0, 4) { bs_m_8bfc70(GM_PASS); }
E(fn_2_152610, 4) { bs_m_8bfdc0(GM_PASS); }
E(fn_2_152890, 4) { bs_m_8c0040(GM_PASS); }
E(fn_2_1529A0, 4) { bs_m_8c0150(GM_PASS); }
E(fn_2_152A70, 4) { bs_m_8c0220(GM_PASS); }
E(fn_2_152B50, 4) { bs_m_8c0300(GM_PASS); }
E(fn_2_152B80, 4) { bs_m_8c0330(GM_PASS); }
E(fn_2_152C30, 4) { bs_m_8c03e0(GM_PASS); }
E(fn_2_152CB0, 4) { bs_m_8c0460(GM_PASS); }
E(fn_2_153BC0, 4) { bs_m_8c1370(GM_PASS); }
E(fn_2_153FC0, 4) { bs_m_8c1770(GM_PASS); }
E(fn_2_154170, 4) { bs_m_8c1920(GM_PASS); }
E(fn_2_154250, 4) { bs_m_8c1a00(GM_PASS); }
E(fn_2_1542A0, 4) { bs_m_8c1a50(GM_PASS); }
E(fn_2_1542E0, 4) { bs_m_8c1a90(GM_PASS); }
E(fn_2_154310, 4) { bs_m_8c1ac0(GM_PASS); }
E(fn_2_154450, 4) { bs_m_8c1c00(GM_PASS); }
E(fn_2_154480, 4) { bs_m_8c1c30(GM_PASS); }
E(fn_2_1544A0, 4) { bs_m_8c1c50(GM_PASS); }
E(fn_2_154500, 4) { bs_m_8c1cb0(GM_PASS); }
E(fn_2_154550, 4) { bs_m_8c1d00(GM_PASS); }
E(fn_2_154590, 4) { bs_m_8c1d40(GM_PASS); }
E(fn_2_1545A0, 4) { bs_m_8c1d50(GM_PASS); }
E(fn_2_154600, 4) { bs_m_8c1db0(GM_PASS); }
E(fn_2_154610, 4) { bs_m_8c1dc0(GM_PASS); }
E(fn_2_154620, 4) { bs_m_8c1dd0(GM_PASS); }
E(fn_2_154690, 4) { bs_m_8c1e40(GM_PASS); }
E(fn_2_1546B0, 4) { bs_m_8c1e60(GM_PASS); }
E(fn_2_1547B0, 4) { bs_m_8c1f60(GM_PASS); }
E(fn_2_154910, 4) { bs_m_8c20c0(GM_PASS); }
E(fn_2_155170, 4) { bs_m_8c2920(GM_PASS); }
E(fn_2_155830, 4) { bs_m_8c2fe0(GM_PASS); }
E(fn_2_1558A0, 4) { bs_m_8c3050(GM_PASS); }
E(fn_2_155B20, 4) { bs_m_8c32d0(GM_PASS); }
E(fn_2_155BB0, 4) { bs_m_8c3360(GM_PASS); }
E(fn_2_155C10, 4) { bs_m_8c33c0(GM_PASS); }
E(fn_2_155CD0, 4) { bs_m_8c3480(GM_PASS); }
E(fn_2_155DB0, 4) { bs_m_8c3560(GM_PASS); }
E(fn_2_155DE0, 4) { bs_m_8c3590(GM_PASS); }
E(fn_2_155E50, 4) { bs_m_8c3600(GM_PASS); }
E(fn_2_155F70, 4) { bs_m_8c3720(GM_PASS); }
E(fn_2_155FB0, 4) { bs_m_8c3760(GM_PASS); }
E(fn_2_156010, 4) { bs_m_8c37c0(GM_PASS); }
E(fn_2_156040, 4) { bs_m_8c37f0(GM_PASS); }
E(fn_2_156120, 4) { bs_m_8c38d0(GM_PASS); }
E(fn_2_1576D0, 4) { bs_m_8c4e80(GM_PASS); }
E(fn_2_157960, 4) { bs_m_8c5110(GM_PASS); }
E(fn_2_157990, 4) { bs_m_8c5140(GM_PASS); }
E(RealWm2dPlayerDtor, 4) { bs_RealWm2dPlayerDtor_8c5510(GM_PASS); }
E(fn_2_157E30, 4) { bs_m_8c55e0(GM_PASS); }
E(fn_2_158030, 4) { bs_m_8c57e0(GM_PASS); }
E(fn_2_158070, 4) { bs_m_8c5820(GM_PASS); }
E(fn_2_158140, 4) { bs_m_8c58f0(GM_PASS); }
E(fn_2_158150, 4) { bs_m_8c5900(GM_PASS); }
E(fn_2_158160, 4) { bs_m_8c5910(GM_PASS); }
E(fn_2_158170, 4) { bs_m_8c5920(GM_PASS); }
E(fn_2_158190, 4) { bs_m_8c5940(GM_PASS); }
E(fn_2_158560, 4) { bs_m_8c5d10(GM_PASS); }
E(fn_2_158570, 4) { bs_m_8c5d20(GM_PASS); }
E(fn_2_158590, 4) { bs_m_8c5d40(GM_PASS); }
E(fn_2_1585A0, 4) { bs_m_8c5d50(GM_PASS); }
E(fn_2_1585B0, 4) { bs_m_8c5d60(GM_PASS); }
E(fn_2_158740, 4) { bs_m_8c5ef0(GM_PASS); }
E(fn_2_158750, 4) { bs_m_8c5f00(GM_PASS); }
E(fn_2_158760, 4) { bs_m_8c5f10(GM_PASS); }
E(fn_2_158930, 4) { bs_m_8c60e0(GM_PASS); }
E(fn_2_158940, 4) { bs_m_8c60f0(GM_PASS); }
E(fn_2_158950, 4) { bs_m_8c6100(GM_PASS); }
E(fn_2_158A10, 4) { bs_m_8c61c0(GM_PASS); }
E(fn_2_158A20, 4) { bs_m_8c61d0(GM_PASS); }
E(fn_2_158A30, 4) { bs_m_8c61e0(GM_PASS); }
E(fn_2_158B20, 4) { bs_m_8c62d0(GM_PASS); }
E(fn_2_159580, 4) { bs_m_8c6d30(GM_PASS); }
E(fn_2_159590, 4) { bs_m_8c6d40(GM_PASS); }
E(fn_2_159640, 4) { bs_m_8c6df0(GM_PASS); }
E(fn_2_159740, 4) { bs_m_8c6ef0(GM_PASS); }
E(fn_2_159930, 4) { bs_m_8c70e0(GM_PASS); }
E(fn_2_159980, 4) { bs_m_8c7130(GM_PASS); }
E(fn_2_1599E0, 4) { bs_m_8c7190(GM_PASS); }
E(fn_2_1599F0, 4) { bs_m_8c71a0(GM_PASS); }
E(fn_2_159A10, 4) { bs_m_8c71c0(GM_PASS); }
E(fn_2_159A30, 4) { bs_m_8c71e0(GM_PASS); }
E(fn_2_159B40, 4) { bs_m_8c72f0(GM_PASS); }
E(setCutEnd__14dWmDemoActor_cFv, 4) { bs_setCutEnd__14dWmDemoActor_cFv_8c82e0(GM_PASS); }
E(clearCutEnd__14dWmDemoActor_cFv, 4) { bs_clearCutEnd__14dWmDemoActor_cFv_8c82f0(GM_PASS); }
E(checkCutEnd__14dWmDemoActor_cFv, 4) { bs_checkCutEnd__14dWmDemoActor_cFv_8c8300(GM_PASS); }
E(GetActorType__13dWmObjActor_cFv, 4) { bs_GetActorType__13dWmObjActor_cFv_8c8330(GM_PASS); }
E(fn_2_15AB90, 4) { bs_m_8c8340(GM_PASS); }
E(fn_2_15ABA0, 4) { bs_m_8c8350(GM_PASS); }
E(fn_2_1A7FF0, 4) { bs_m_9157a0(GM_PASS); }
E(fn_2_1A8020, 4) { bs_m_9157d0(GM_PASS); }
E(fn_2_1A8120, 4) { bs_m_9158d0(GM_PASS); }
E(fn_2_1A8220, 4) { bs_m_9159d0(GM_PASS); }
E(fn_2_1A8250, 4) { bs_m_915a00(GM_PASS); }
E(fn_2_1A82C0, 4) { bs_m_915a70(GM_PASS); }
E(fn_2_1A8320, 4) { bs_m_915ad0(GM_PASS); }
E(fn_2_1A8390, 4) { bs_m_915b40(GM_PASS); }
E(fn_2_1A8800, 4) { bs_m_915fb0(GM_PASS); }
E(fn_2_1A8890, 4) { bs_m_916040(GM_PASS); }
E(fn_2_1A88F0, 4) { bs_m_9160a0(GM_PASS); }
E(fn_2_1C5BA0, 4) { bs_m_933350(GM_PASS); }
E(fn_2_124200, 4) { bs_m_8919b0(GM_PASS); }
E(fn_2_124260, 4) { bs_m_891a10(GM_PASS); }
E(fn_2_124340, 4) { bs_m_891af0(GM_PASS); }
E(fn_2_1245B0, 4) { bs_m_891d60(GM_PASS); }
E(fn_2_1246B0, 4) { bs_m_891e60(GM_PASS); }
E(fn_2_124900, 4) { bs_m_8920b0(GM_PASS); }
E(fn_2_124A30, 4) { bs_m_8921e0(GM_PASS); }
E(fn_2_124AE0, 4) { bs_m_892290(GM_PASS); }
E(fn_2_124B60, 4) { bs_m_892310(GM_PASS); }
E(fn_2_124BB0, 4) { bs_m_892360(GM_PASS); }
E(fn_2_125050, 4) { bs_m_892800(GM_PASS); }
E(fn_2_125120, 4) { bs_m_8928d0(GM_PASS); }
E(fn_2_125150, 4) { bs_m_892900(GM_PASS); }
E(fn_2_1254B0, 4) { bs_m_892c60(GM_PASS); }
E(fn_2_125670, 4) { bs_m_892e20(GM_PASS); }
E(fn_2_125710, 4) { bs_m_892ec0(GM_PASS); }
E(fn_2_1258C0, 4) { bs_m_893070(GM_PASS); }
E(fn_2_1259A0, 4) { bs_m_893150(GM_PASS); }
E(fn_2_1259B0, 4) { bs_m_893160(GM_PASS); }
E(fn_2_13F200, 4) { bs_m_8ac9b0(GM_PASS); }
E(fn_2_13F250, 4) { bs_m_8aca00(GM_PASS); }
E(fn_2_13F320, 4) { bs_m_8acad0(GM_PASS); }
E(fn_2_13F4C0, 4) { bs_m_8acc70(GM_PASS); }
E(fn_2_13F4D0, 4) { bs_m_8acc80(GM_PASS); }
