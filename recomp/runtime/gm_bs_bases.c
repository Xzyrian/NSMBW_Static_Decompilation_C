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
