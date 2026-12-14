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

/* daPlBase_c::daPlBase_c - Constructor: builds effects, sound object, colliders and both state managers; enters DemoNone and None
 * (fn_800460D0, 828 bytes) */
static void pb_daPlBase_c_460d0(GM_CTX) {
    GM_FN(0x800460D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(30) = R(3) |R(3);
    GM_CALLV(0x800460ECu, 0x80064110u, 0);
    R(3) = (0 + 0x80310000u);
    R(23) = (R(30) + 1172);
    R(3) = (R(3) + -31544);
    st32(base, (R(30) + 96), R(3));
    R(3) = R(23) |R(23);
    GM_CALLV(0x80046104u, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80310000u);
    R(24) = (R(30) + 1456);
    R(3) = (R(3) + -30080);
    st32(base, (R(23) + 0), R(3));
    R(3) = R(24) |R(24);
    GM_CALLV(0x8004611Cu, 0x802D7AA0u, 0);
    R(23) = (0 + 0x80330000u);
    R(31) = (0 + 0);
    R(23) = (R(23) + -26280);
    R(25) = (R(30) + 1784);
    st32(base, (R(24) + 0), R(23));
    R(3) = R(25) |R(25);
    st32(base, (R(24) + 276), R(31));
    st32(base, (R(24) + 280), R(31));
    st8(base, (R(24) + 284), R(31));
    st8(base, (R(24) + 285), R(31));
    st32(base, (R(24) + 288), R(31));
    st32(base, (R(24) + 292), R(31));
    GM_CALLV(0x80046150u, 0x802D7AA0u, 0);
    R(24) = (R(30) + 2080);
    st32(base, (R(25) + 0), R(23));
    R(3) = R(24) |R(24);
    st32(base, (R(25) + 276), R(31));
    st32(base, (R(25) + 280), R(31));
    st8(base, (R(25) + 284), R(31));
    st8(base, (R(25) + 285), R(31));
    st32(base, (R(25) + 288), R(31));
    st32(base, (R(25) + 292), R(31));
    GM_CALLV(0x80046178u, 0x802D7AA0u, 0);
    R(25) = (R(30) + 2376);
    st32(base, (R(24) + 0), R(23));
    R(3) = R(25) |R(25);
    st32(base, (R(24) + 276), R(31));
    st32(base, (R(24) + 280), R(31));
    st8(base, (R(24) + 284), R(31));
    st8(base, (R(24) + 285), R(31));
    st32(base, (R(24) + 288), R(31));
    st32(base, (R(24) + 292), R(31));
    GM_CALLV(0x800461A0u, 0x802D7AA0u, 0);
    R(24) = (R(30) + 2672);
    st32(base, (R(25) + 0), R(23));
    R(3) = R(24) |R(24);
    st32(base, (R(25) + 276), R(31));
    st32(base, (R(25) + 280), R(31));
    st8(base, (R(25) + 284), R(31));
    st8(base, (R(25) + 285), R(31));
    st32(base, (R(25) + 288), R(31));
    st32(base, (R(25) + 292), R(31));
    GM_CALLV(0x800461C8u, 0x802D7AA0u, 0);
    R(25) = (R(30) + 2968);
    st32(base, (R(24) + 0), R(23));
    R(3) = R(25) |R(25);
    st32(base, (R(24) + 276), R(31));
    st32(base, (R(24) + 280), R(31));
    st8(base, (R(24) + 284), R(31));
    st8(base, (R(24) + 285), R(31));
    st32(base, (R(24) + 288), R(31));
    st32(base, (R(24) + 292), R(31));
    GM_CALLV(0x800461F0u, 0x802D7AA0u, 0);
    R(24) = (R(30) + 3264);
    st32(base, (R(25) + 0), R(23));
    R(3) = R(24) |R(24);
    st32(base, (R(25) + 276), R(31));
    st32(base, (R(25) + 280), R(31));
    st8(base, (R(25) + 284), R(31));
    st8(base, (R(25) + 285), R(31));
    st32(base, (R(25) + 288), R(31));
    st32(base, (R(25) + 292), R(31));
    GM_CALLV(0x80046218u, 0x802D7AA0u, 0);
    st32(base, (R(24) + 0), R(23));
    R(25) = (R(30) + 3564);
    R(4) = (0 + 0);
    st32(base, (R(24) + 276), R(31));
    R(3) = R(25) |R(25);
    st32(base, (R(24) + 280), R(31));
    st8(base, (R(24) + 284), R(31));
    st8(base, (R(24) + 285), R(31));
    st32(base, (R(24) + 288), R(31));
    st32(base, (R(24) + 292), R(31));
    st32(base, (R(30) + 3560), R(31));
    R(5) = ld32(base, (R(13) + -20984));
    R(5) = ld32(base, (R(5) + 1468));
    GM_CALLV(0x80046250u, 0x80197300u, 0);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80310000u);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + -30144);
    R(4) = (0 + 0x80040000u);
    R(5) = (0 + 0x80040000u);
    st32(base, (R(25) + 0), R(3));
    R(3) = (R(25) + 116);
    R(4) = (R(4) + 25712);
    R(5) = (R(5) + 25744);
    { uint32_t ea_ = (R(25) + 100); stfs(base, ea_, ctx->f[1].d); }
    R(6) = (0 + 8);
    R(7) = (0 + 6);
    st32(base, (R(25) + 104), R(31));
    { uint32_t ea_ = (R(25) + 108); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(25) + 112); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80046294u, 0x802DC9A0u, 0);
    R(3) = R(25) |R(25);
    R(4) = (0 + 0);
    R(5) = (0 + 4);
    GM_CALLV(0x800462A4u, 0x80275570u, 0);
    R(4) = (0 + 0x80310000u);
    R(5) = (0 + 6);
    R(4) = (R(4) + -30272);
    R(23) = (0 + 1);
    R(0) = (0 + 5);
    st32(base, (R(25) + 84), R(5));
    R(3) = (R(30) + 3748);
    st32(base, (R(25) + 88), R(23));
    st32(base, (R(25) + 172), R(0));
    st32(base, (R(25) + 176), R(5));
    st8(base, (R(25) + 180), R(31));
    st32(base, (R(25) + 0), R(4));
    GM_CALLV(0x800462D8u, 0x8005DFD0u, 0);
    R(3) = (R(30) + 4452);
    GM_CALLV(0x800462E0u, 0x8008C200u, 0);
    R(3) = (R(30) + 4616);
    GM_CALLV(0x800462E8u, 0x8008C200u, 0);
    R(3) = (R(30) + 4780);
    GM_CALLV(0x800462F0u, 0x8008C200u, 0);
    R(3) = (R(30) + 4944);
    GM_CALLV(0x800462F8u, 0x8008C200u, 0);
    R(24) = (0 + 0x80310000u);
    R(25) = (0 + 0x80300000u);
    R(26) = (0 + 0x80310000u);
    R(27) = (0 + 0x80310000u);
    R(24) = (R(24) + -30384);
    R(25) = (R(25) + -5384);
    R(26) = (R(26) + -30336);
    R(27) = (R(27) + -30312);
    R(28) = (0 + 0x80370000u);
    st32(base, (R(30) + 5144), R(24));
    R(5) = (R(30) + 5152);
    R(4) = (R(30) + 5148);
    st32(base, (R(30) + 5148), R(25));
    R(3) = (R(30) + 5168);
    R(6) = (R(28) + 31236);
    st32(base, (R(30) + 5152), R(26));
    st32(base, (R(30) + 5156), R(27));
    st32(base, (R(30) + 5160), R(30));
    st32(base, (R(30) + 5164), R(31));
    GM_CALLV(0x80046348u, 0x8015FC90u, 0);
    R(29) = (0 + 0x80310000u);
    st32(base, (R(30) + 5220), R(24));
    R(29) = (R(29) + -30432);
    R(5) = (R(30) + 5228);
    st32(base, (R(30) + 5144), R(29));
    R(4) = (R(30) + 5224);
    R(3) = (R(30) + 5244);
    R(6) = (R(28) + 31236);
    st32(base, (R(30) + 5224), R(25));
    st32(base, (R(30) + 5228), R(26));
    st32(base, (R(30) + 5232), R(27));
    st32(base, (R(30) + 5236), R(30));
    st32(base, (R(30) + 5240), R(31));
    GM_CALLV(0x80046380u, 0x8015FC90u, 0);
    st32(base, (R(30) + 5220), R(29));
    R(4) = (0 + 0x80350000u);
    R(0) = ld8(base, (R(30) + 909));
    R(3) = R(30) |R(30);
    R(6) = ld32(base, (R(13) + -21688));
    R(4) = (R(4) + 18284);
    R(5) = (0 + 0);
    R(6) = ld8(base, (R(6) + 4623));
    st8(base, (R(30) + 841), R(6));
    R(6) = ld32(base, (R(13) + -21688));
    R(6) = ld8(base, (R(6) + 4624));
    st8(base, (R(30) + 911), R(6));
    st8(base, (R(30) + 4149), R(23));
    st8(base, (R(30) + 644), R(0));
    GM_CALLV(0x800463BCu, 0x8004E290u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 16924);
    ctx->ctr = R(12);
    GM_CALLV(0x800463DCu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -30724); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 3);
    st32(base, (R(30) + 896), R(0));
    R(11) = (f + 48);
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 1004); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(30) + 877), R(31));
    R(0) = lr;
}

/* daPlBase_c::~daPlBase_c - Destructor (vtable dtor slot): releaseCcData, tears down state managers, colliders, sound object, effects
 * (fn_800467C0, 652 bytes) */
static void pb_daPlBase_c_467c0(GM_CTX) {
    GM_FN(0x800467C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80046A2C; }
    R(4) = (0 + 0x80310000u);
    R(4) = (R(4) + -31544);
    st32(base, (R(3) + 96), R(4));
    GM_CALLV(0x800467F8u, 0x80053540u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x1464u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    R(0) = (0 + 0);
    st32(base, (R(30) + 3560), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004681C; }
    if ((CR_BIT(ctx, 2))) { goto L_8004681C; }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_8004681C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8004681Cu, 0x8015F9F0u, 0);
L_8004681C:;
    { uint32_t a_ = R(30); R(0) = a_ + 0x1418u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80046838; }
    if ((CR_BIT(ctx, 2))) { goto L_80046838; }
    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80046838; }
    R(4) = (0 + 0);
    GM_CALLV(0x80046838u, 0x8015F9F0u, 0);
L_80046838:;
    R(3) = (R(30) + 4944);
    R(4) = (0 + -1);
    GM_CALLV(0x80046844u, 0x8008C260u, 0);
    R(3) = (R(30) + 4780);
    R(4) = (0 + -1);
    GM_CALLV(0x80046850u, 0x8008C260u, 0);
    R(3) = (R(30) + 4616);
    R(4) = (0 + -1);
    GM_CALLV(0x8004685Cu, 0x8008C260u, 0);
    R(3) = (R(30) + 4452);
    R(4) = (0 + -1);
    GM_CALLV(0x80046868u, 0x8008C260u, 0);
    R(3) = (R(30) + 3748);
    R(4) = (0 + -1);
    GM_CALLV(0x80046874u, 0x8005DFF0u, 0);
    { uint32_t a_ = R(30); R(29) = a_ + 0xDECu; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_800468AC; }
    if ((CR_BIT(ctx, 2))) { goto L_800468AC; }
    if ((CR_BIT(ctx, 2))) { goto L_800468AC; }
    if ((CR_BIT(ctx, 2))) { goto L_800468AC; }
    R(4) = (0 + 0x80040000u);
    R(3) = (R(29) + 116);
    R(4) = (R(4) + 25744);
    R(5) = (0 + 8);
    R(6) = (0 + 6);
    GM_CALLV(0x800468A0u, 0x802DCA98u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x800468ACu, 0x80197380u, 0);
L_800468AC:;
    { uint32_t a_ = R(30); R(29) = a_ + 0xCC0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_800468DC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x800468C8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800468DC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x800468DCu, 0x802D7B20u, 0);
L_800468DC:;
    { uint32_t a_ = R(30); R(29) = a_ + 0xB98u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8004690C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x800468F8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004690C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8004690Cu, 0x802D7B20u, 0);
L_8004690C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0xA70u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8004693C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80046928u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004693C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8004693Cu, 0x802D7B20u, 0);
L_8004693C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x948u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8004696C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80046958u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004696C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8004696Cu, 0x802D7B20u, 0);
L_8004696C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x820u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8004699C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80046988u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004699C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8004699Cu, 0x802D7B20u, 0);
L_8004699C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x6F8u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_800469CC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x800469B8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800469CC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x800469CCu, 0x802D7B20u, 0);
L_800469CC:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x5B0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_800469FC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x800469E8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800469FC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x800469FCu, 0x802D7B20u, 0);
L_800469FC:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x494u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80046A10; }
    if ((CR_BIT(ctx, 2))) { goto L_80046A10; }
    R(4) = (0 + 0);
    GM_CALLV(0x80046A10u, 0x802D7B20u, 0);
L_80046A10:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80046A1Cu, 0x800642B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80046A2C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80046A2Cu, 0x80162920u, 0);
L_80046A2C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* daPlBase_c::preExecute - preExecute: clears/sets per-frame status flags, stops if STOP_EXECUTE, restores lift position
 * (fn_80046AB0, 252 bytes) */
static void pb_preExecute_46ab0(GM_CTX) {
    GM_FN(0x80046AB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 1);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80046ACCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80046AD4u, 0x800643F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80046AE4; }
    R(3) = (0 + 0);
    goto L_80046B98;
L_80046AE4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 125);
    GM_CALLV(0x80046AF0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046B00; }
    R(3) = (0 + 0);
    goto L_80046B98;
L_80046B00:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80046B0Cu, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80046B30; }
    { uint32_t ea_ = (R(31) + 4164); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4168); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 184); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 188); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 192); stfs(base, ea_, ctx->f[0].d); }
L_80046B30:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 948), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 132);
    GM_CALLV(0x80046B44u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 183);
    GM_CALLV(0x80046B50u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 64);
    GM_CALLV(0x80046B5Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 97);
    GM_CALLV(0x80046B68u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 131);
    GM_CALLV(0x80046B74u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046B94; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 130);
    GM_CALLV(0x80046B88u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 131);
    GM_CALLV(0x80046B94u, 0x80056CB0u, 0);
L_80046B94:;
    R(3) = (0 + 1);
L_80046B98:;
    R(0) = lr;
}

/* daPlBase_c::execute - execute: ending dance, key update, setZPosition, releaseCcData, executeMain, then updates 3D sound position
 * (fn_80046BB0, 572 bytes) */
static void pb_execute_46bb0(GM_CTX) {
    GM_FN(0x80046BB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(28) = R(3) |R(3);
    GM_CALLV(0x80046BD4u, 0x80053120u, 0);
    R(3) = R(28) |R(28);
    R(4) = (0 + 111);
    GM_CALLV(0x80046BE0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046BF4; }
    R(3) = (R(28) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80046BF4u, 0x8005E3B0u, 0);
L_80046BF4:;
    R(3) = (R(28) + 3748);
    GM_CALLV(0x80046BFCu, 0x8005E040u, 0);
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 1060));
    ctx->ctr = R(12);
    GM_CALLV(0x80046C10u, ctx->ctr, 0);
    R(3) = R(28) |R(28);
    GM_CALLV(0x80046C18u, 0x80053540u, 0);
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80046C2Cu, ctx->ctr, 0);
    R(3) = (R(28) + 3748);
    GM_CALLV(0x80046C34u, 0x8005E2B0u, 0);
    R(4) = R(28) |R(28);
    R(3) = (f + 16);
    GM_CALLV(0x80046C40u, 0x8006CED0u, 0);
    R(3) = (f + 8);
    R(4) = (f + 16);
    GM_CALLV(0x80046C4Cu, 0x8006A4B0u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    { uint32_t ea_ = (R(28) + 3728); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 3732); stfs(base, ea_, ctx->f[0].d); }
L_80046C60:;
    R(4) = R(31) |R(31);
    R(3) = (R(28) + 3564);
    GM_CALLV(0x80046C6Cu, 0x80275560u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80046DBC; }
    R(3) = ld32(base, (R(28) + 3656));
    R(4) = (R(28) + 3664);
    R(5) = (R(28) + 3728);
    R(6) = (0 + 0);
    GM_CALLV(0x80046C88u, 0x8019ECE0u, 0);
    R(30) = R(28) |R(28);
    R(31) = (0 + 0);
    goto L_80046DAC;
L_80046C94:;
    R(4) = ld32(base, (R(30) + 3680));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046DA4; }
    R(3) = ld32(base, (R(13) + -20984));
    if ((CR_BIT(ctx, 2))) { goto L_80046CB0; }
    R(4) = ld32(base, (R(4) + 156));
    goto L_80046CB4;
L_80046CB0:;
    R(4) = (0 + -1);
L_80046CB4:;
    GM_CALLV(0x80046CB8u, 0x80196660u, 0);
    R(29) = ~(R(3) | R(3));
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80046CE0; }
    R(3) = ld32(base, (R(30) + 3680));
    { uint32_t ea_ = (R(28) + 3664); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046D1C; }
    R(4) = (0 + 0);
    GM_CALLV(0x80046CDCu, 0x80267420u, 0);
    goto L_80046D1C;
L_80046CE0:;
    R(3) = ld32(base, (R(13) + -20952));
    R(0) = ld32(base, (R(3) + 20));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80046D04; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80046D1C; }
    R(0) = ld32(base, (R(3) + 16));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80046D1C; }
L_80046D04:;
    R(3) = ld32(base, (R(30) + 3680));
    { uint32_t ea_ = (R(28) + 3664); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046D1C; }
    R(4) = (0 + 0);
    GM_CALLV(0x80046D1Cu, 0x80267420u, 0);
L_80046D1C:;
    R(0) = R(29) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80046D88; }
    R(4) = ld32(base, (R(30) + 3680));
    R(3) = ld32(base, (R(13) + -20984));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = ld32(base, (R(3) + 256));
    if ((CR_BIT(ctx, 2))) { goto L_80046D40; }
    R(4) = ld32(base, (R(4) + 156));
    goto L_80046D44;
L_80046D40:;
    R(4) = (0 + -1);
L_80046D44:;
    R(5) = (f + 32);
    GM_CALLV(0x80046D4Cu, 0x80275780u, 0);
    R(4) = ld32(base, (R(28) + 3668));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 0))) { goto L_80046D74; }
    R(3) = ld32(base, (R(30) + 3680));
    R(0) = ld32(base, (f + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(0) + R(4);
    if ((CR_BIT(ctx, 2))) { goto L_80046D88; }
    GM_CALLV(0x80046D70u, 0x80267390u, 0);
    goto L_80046D88;
L_80046D74:;
    R(3) = ld32(base, (R(30) + 3680));
    R(4) = ld32(base, (f + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046D88; }
    GM_CALLV(0x80046D88u, 0x80267390u, 0);
L_80046D88:;
    R(0) = R(29) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80046DA4; }
    R(3) = ld32(base, (R(30) + 3680));
    { uint32_t ea_ = (R(28) + 3676); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80046DA4; }
    GM_CALLV(0x80046DA4u, 0x802674C0u, 0);
L_80046DA4:;
    R(30) = (R(30) + 8);
    R(31) = (R(31) + 1);
L_80046DAC:;
    R(0) = ld32(base, (R(28) + 3648));
    cr_cmp_u(ctx, 0, R(31), R(0));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80046C94; }
    goto L_80046DC8;
L_80046DBC:;
    R(31) = (R(31) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80046C60; }
L_80046DC8:;
    R(3) = (0 + 1);
    R(0) = lr;
}

/* daPlBase_c::postExecute - postExecute: stores last-pos delta, clears many per-frame status flags, clears cc data and cc revision
 * (fn_80046FC0, 452 bytes) */
static void pb_postExecute_46fc0(GM_CTX) {
    GM_FN(0x80046FC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_80047160; }
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 26);
    { uint32_t ea_ = (R(3) + 192); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(3) + 188); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d - ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4152); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 4156); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 4160); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 4164); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 4168); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 4172); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x80047034u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 27);
    GM_CALLV(0x80047040u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 190);
    GM_CALLV(0x8004704Cu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 89);
    GM_CALLV(0x80047058u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 98);
    GM_CALLV(0x80047064u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 91);
    GM_CALLV(0x80047070u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 92);
    GM_CALLV(0x8004707Cu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 137);
    GM_CALLV(0x80047088u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 139);
    GM_CALLV(0x80047094u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 140);
    GM_CALLV(0x800470A0u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 65);
    GM_CALLV(0x800470ACu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 66);
    GM_CALLV(0x800470B8u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 130);
    GM_CALLV(0x800470C4u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 141);
    GM_CALLV(0x800470D0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047104; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 141);
    GM_CALLV(0x800470E4u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 185);
    GM_CALLV(0x800470F0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047104; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 125);
    GM_CALLV(0x80047104u, 0x80056C70u, 0);
L_80047104:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 46);
    GM_CALLV(0x80047110u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 45);
    GM_CALLV(0x8004711Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004713C; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 45);
    GM_CALLV(0x80047130u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 46);
    GM_CALLV(0x8004713Cu, 0x80056C70u, 0);
L_8004713C:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 164);
    GM_CALLV(0x80047148u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80047150u, 0x80057C80u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80047158u, 0x80053AA0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80047160u, 0x80053600u, 0);
L_80047160:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8004716Cu, 0x80064490u, 0);
    R(0) = lr;
}

/* daPlBase_c::walkAction_Move - Base walk-move action: drops to Wait when stopped against wall/no input, else sets walk anim and foot effect
 * (fn_80047630, 348 bytes) */
static void pb_walkAction_Move_47630(GM_CTX) {
    GM_FN(0x80047630); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = (0 + 1);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80047740; }
    R(4) = ld32(base, (R(3) + 4308));
    R(0) = R(4) & 0x800u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80047680; }
    R(0) = ld32(base, (R(3) + 1160));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80047680; }
    { uint32_t ea_ = (R(3) + 5312); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_800476B8; }
L_80047680:;
    R(4) = (0 + 0);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8004768Cu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004769C; }
    R(31) = (0 + 0);
    goto L_80047754;
L_8004769C:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 896));
    ctx->ctr = R(12);
    GM_CALLV(0x800476B4u, ctx->ctr, 0);
    goto L_80047774;
L_800476B8:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047704; }
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_800476E8; }
    R(4) = ld8(base, (R(3) + 840));
    R(3) = (R(3) + 492);
    GM_CALLV(0x800476D8u, 0x80070820u, 0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_800476E8; }
    R(31) = (0 + 0);
    goto L_80047704;
L_800476E8:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 896));
    ctx->ctr = R(12);
    GM_CALLV(0x80047700u, ctx->ctr, 0);
    goto L_80047774;
L_80047704:;
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x2000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80047724; }
    R(3) = (R(30) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x8004771Cu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80047754; }
L_80047724:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 896));
    ctx->ctr = R(12);
    GM_CALLV(0x8004773Cu, ctx->ctr, 0);
    goto L_80047774;
L_80047740:;
    R(0) = ld32(base, (R(3) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047754; }
    R(0) = (0 + 3);
    st32(base, (R(3) + 1160), R(0));
L_80047754:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 892));
    ctx->ctr = R(12);
    GM_CALLV(0x8004776Cu, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80047774u, 0x8004D260u, 0);
L_80047774:;
    R(0) = lr;
}

/* daPlBase_c::calcSpeedOnIceLift - On an icy moving lift: scales mSpeedF by direction-dependent factors and clamps it to 0.3..1.5
 * (fn_80047800, 280 bytes) */
static void pb_calcSpeedOnIceLift_47800(GM_CTX) {
    GM_FN(0x80047800); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_80047900; }
    R(0) = ld32(base, (R(3) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047900; }
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047900; }
    { uint32_t ea_ = (R(3) + 712); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80047900; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80047868; }
    R(31) = (0 + 1);
L_80047868:;
    R(4) = (0 + 0);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80047874u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047898; }
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(3) = (R(2) + -30712);
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_800478B0;
L_80047898:;
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(3) = (R(2) + -30704);
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
L_800478B0:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30696); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800478D0; }
    ctx->f[2].u = ctx->f[0].u;
    goto L_800478E0;
L_800478D0:;
    { uint32_t ea_ = (R(2) + -30692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_800478E0; }
    ctx->f[2].u = ctx->f[0].u;
L_800478E0:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800478FC; }
    ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_80047900;
L_800478FC:;
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[2].d); }
L_80047900:;
    R(0) = lr;
}

/* daPlBase_c::finalizeState_Jump - finalizeState_Jump: stops held-jump sound, clears jump/jump-dai status flags and forced-jump key states
 * (fn_80047A00, 188 bytes) */
static void pb_finalizeState_Jump_47a00(GM_CTX) {
    GM_FN(0x80047A00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 165);
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st16(base, (R(3) + 256), R(0));
    GM_CALLV(0x80047A24u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047A34; }
    R(3) = (R(31) + 3564);
    GM_CALLV(0x80047A34u, 0x8019ABB0u, 0);
L_80047A34:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80047A40u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 136);
    GM_CALLV(0x80047A4Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 165);
    GM_CALLV(0x80047A58u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 171);
    GM_CALLV(0x80047A64u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x80047A70u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x80047A7Cu, 0x80056CB0u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1772), R(0));
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80047A90u, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x80047A9Cu, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80047AA8u, 0x8005E460u, 0);
    R(0) = lr;
}

/* daPlBase_c::executeState_Jump - executeState_Jump (base): ends the held-jump sound when A released/head hit or rising slows, sets JUMP
 * (fn_80047AC0, 172 bytes) */
static void pb_executeState_Jump_47ac0(GM_CTX) {
    GM_FN(0x80047AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 1772));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80047AE8; }
    R(4) = (0 + 77);
    GM_CALLV(0x80047AE8u, 0x80056CB0u, 0);
L_80047AE8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 165);
    GM_CALLV(0x80047AF4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047B4C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80047B04u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047B18; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047B2C; }
L_80047B18:;
    R(3) = (R(31) + 3564);
    GM_CALLV(0x80047B20u, 0x8019ABB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 165);
    GM_CALLV(0x80047B2Cu, 0x80056CB0u, 0);
L_80047B2C:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80047B4C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 165);
    GM_CALLV(0x80047B4Cu, 0x80056CB0u, 0);
L_80047B4C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80047B58u, 0x80056C70u, 0);
    R(0) = lr;
}

/* daPlBase_c::initializeState_Fall - initializeState_Fall: sets fall status, jump2 anim unless arg, carries over lift momentum when leaving a lift
 * (fn_80047C40, 196 bytes) */
static void pb_initializeState_Fall_47c40(GM_CTX) {
    GM_FN(0x80047C40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 160);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80047C5Cu, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 1772));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047C74; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x80047C74u, 0x80056C70u, 0);
L_80047C74:;
    R(0) = ld32(base, (R(31) + 5280));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80047CB0; }
    R(3) = ld32(base, (R(31) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30684); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 6);
    { uint32_t ea_ = (R(5) + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80047CB0u, ctx->ctr, 0);
L_80047CB0:;
    R(0) = ld32(base, (R(31) + 4320));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80047CF0; }
    { uint32_t ea_ = (R(31) + 5320); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80047CF0; }
    { uint32_t ea_ = (R(2) + -30684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5324); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d / ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 5320); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 5328); stfs(base, ea_, ctx->f[0].d); }
L_80047CF0:;
    R(0) = lr;
}

/* daPlBase_c::setCancelCrouch - Stand up from a crouch (unless a roof blocks it): reverse stoop anim and change to Walk
 * (fn_80047DC0, 288 bytes) */
static void pb_setCancelCrouch_47dc0(GM_CTX) {
    GM_FN(0x80047DC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80047DD8u, 0x80047EE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047DE8; }
    R(3) = (0 + 0);
    goto L_80047ECC;
L_80047DE8:;
    R(4) = ld32(base, (R(31) + 3560));
    R(3) = ld32(base, (R(4) + 4));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
    if ((CR_BIT(ctx, 2))) { goto L_80047E50; }
    R(3) = ld32(base, (R(4) + 4));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 21);
    { uint32_t ea_ = (R(5) + 296); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 300); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80047E28u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 3560));
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = ld32(base, (R(3) + 4));
    R(3) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(4) + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x80047E50u, ctx->ctr, 0);
L_80047E50:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80047E7C; }
    R(3) = ld32(base, (R(31) + 3560));
    { uint32_t ea_ = (R(2) + -30680); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x80047E78u, ctx->ctr, 0);
    goto L_80047E9C;
L_80047E7C:;
    R(3) = ld32(base, (R(31) + 3560));
    { uint32_t ea_ = (R(2) + -26128); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x80047E9Cu, ctx->ctr, 0);
L_80047E9C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 82);
    GM_CALLV(0x80047EA8u, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 16988);
    ctx->ctr = R(12);
    GM_CALLV(0x80047EC8u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_80047ECC:;
    R(0) = lr;
}

/* daPlBase_c::checkStandUpRoof - Checks ceiling at both head bg points: true if a roof is too low to stand up
 * (fn_80047F10, 360 bytes) */
static void pb_checkStandUpRoof_47f10(GM_CTX) {
    GM_FN(0x80047F10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 236));
    ctx->ctr = R(12);
    GM_CALLV(0x80047F40u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_80047F54; }
    R(3) = (0 + 0);
    goto L_80048058;
L_80047F54:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 248));
    ctx->ctr = R(12);
    GM_CALLV(0x80047F68u, ctx->ctr, 0);
    R(4) = ld32(base, (R(31) + 4));
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(30) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (f + 12);
    R(4) = R(4) ^ 0x80000000u;
    st32(base, (f + 28), R(4));
    { uint32_t ea_ = (R(2) + -30676); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d + ctx->f[1].d);
    st32(base, (f + 24), R(0));
    R(4) = (f + 8);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (R(2) + -30664); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(2) + -30672); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[6].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(30) + 911));
    R(6) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x80047FD4u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80047FF0; }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80047FF0; }
    R(3) = (0 + 1);
    goto L_80048058;
L_80047FF0:;
    R(4) = ld32(base, (R(31) + 8));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 24), R(0));
    R(3) = (f + 12);
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -30664); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 28), R(0));
    R(4) = (f + 8);
    { uint32_t ea_ = (R(2) + -30672); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(30) + 911));
    R(6) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x80048038u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048054; }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80048054; }
    R(3) = (0 + 1);
    goto L_80048058;
L_80048054:;
    R(3) = (0 + 0);
L_80048058:;
    R(0) = lr;
}

/* daPlBase_c::changeActionSlipEnd - End of a slide: turn (Turn state) if pushing against the slide direction, else face input and go to Walk
 * (fn_800488F0, 368 bytes) */
static void pb_changeActionSlipEnd_488f0(GM_CTX) {
    GM_FN(0x800488F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80048914u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048938; }
    R(4) = ld8(base, (R(30) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048938; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 1))) { goto L_80048964; }
L_80048938:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x80048940u, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800489AC; }
    R(4) = ld8(base, (R(30) + 840));
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_800489AC; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800489AC; }
L_80048964:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80048978u, ctx->ctr, 0);
    R(0) = ld8(base, (R(30) + 840));
    R(4) = (0 + 0x80350000u);
    st16(base, (R(30) + 258), R(3));
    R(3) = R(30) |R(30);
    R(0) = R(0) ^ 0x1u;
    R(4) = (R(4) + 17436);
    st8(base, (R(30) + 840), R(0));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x800489A8u, ctx->ctr, 0);
    goto L_80048A48;
L_800489AC:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x800489B4u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800489D8; }
    R(4) = ld8(base, (R(30) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800489D8; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_80048A04; }
L_800489D8:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x800489E0u, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048A28; }
    R(4) = ld8(base, (R(30) + 840));
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80048A28; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80048A28; }
L_80048A04:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80048A18u, ctx->ctr, 0);
    R(0) = ld8(base, (R(30) + 840));
    st16(base, (R(30) + 258), R(3));
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(30) + 840), R(0));
L_80048A28:;
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 16988);
    ctx->ctr = R(12);
    GM_CALLV(0x80048A48u, ctx->ctr, 0);
L_80048A48:;
    R(0) = lr;
}

/* daPlBase_c::checkTurn - Starts a skid Turn when running at >=2.5 (on ice only if pressing opposite); false if carrying
 * (fn_80048A60, 292 bytes) */
static void pb_checkTurn_48a60(GM_CTX) {
    GM_FN(0x80048A60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80048A84u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048B6C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 116);
    GM_CALLV(0x80048A98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048B6C; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30644); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80048B6C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048B44; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80048AF0; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80048ADCu, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048AF0; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048B1C; }
L_80048AF0:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80048B6C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80048B08u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048B6C; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80048B6C; }
L_80048B1C:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17436);
    ctx->ctr = R(12);
    GM_CALLV(0x80048B3Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80048B70;
L_80048B44:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17436);
    ctx->ctr = R(12);
    GM_CALLV(0x80048B64u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80048B70;
L_80048B6C:;
    R(3) = (0 + 0);
L_80048B70:;
    R(0) = lr;
}

/* daPlBase_c::setHipAttackEffect - Ground-pound landing effects: landing smoke and ground-type dependent hip attack sounds (splash/soft/mini)
 * (fn_80048C70, 256 bytes) */
static void pb_setHipAttackEffect_48c70(GM_CTX) {
    GM_FN(0x80048C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4104));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048D5C; }
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80048CBC; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80048CB0u, ctx->ctr, 0);
    R(4) = R(3) & 0xFFu;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80048CBCu, 0x8004CB30u, 0);
L_80048CBC:;
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80048CD8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 339);
    R(5) = (0 + 0);
    GM_CALLV(0x80048CD8u, 0x80057E70u, 0);
L_80048CD8:;
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80048CF8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 263);
    R(5) = (0 + 0);
    GM_CALLV(0x80048CF4u, 0x80057E70u, 0);
    goto L_80048D5C;
L_80048CF8:;
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 0))) { goto L_80048D0C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if ((!CR_BIT(ctx, 1))) { goto L_80048D4C; }
L_80048D0C:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if ((CR_BIT(ctx, 0))) { goto L_80048D1C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if ((!CR_BIT(ctx, 1))) { goto L_80048D4C; }
L_80048D1C:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((CR_BIT(ctx, 2))) { goto L_80048D38; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
    if ((CR_BIT(ctx, 2))) { goto L_80048D38; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
    if ((CR_BIT(ctx, 2))) { goto L_80048D4C; }
    goto L_80048D5C;
L_80048D38:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 262);
    R(5) = (0 + 0);
    GM_CALLV(0x80048D48u, 0x80057E70u, 0);
    goto L_80048D5C;
L_80048D4C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 261);
    R(5) = (0 + 0);
    GM_CALLV(0x80048D5Cu, 0x80057E70u, 0);
L_80048D5C:;
    R(0) = lr;
}

/* daPlBase_c::setHipAttack_StandNormal - Hip attack sub-action: stand up after landing (HIPED anim, 20-frame timer, normal gravity, can spin)
 * (fn_80049050, 184 bytes) */
static void pb_setHipAttack_StandNormal_49050(GM_CTX) {
    GM_FN(0x80049050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(4) = (0 + 20);
    R(0) = (0 + 4);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    st32(base, (R(3) + 5288), R(4));
    R(4) = (0 + 18);
    R(6) = ld32(base, (R(3) + 3560));
    st32(base, (R(3) + 5284), R(0));
    R(3) = ld32(base, (R(6) + 4));
    { uint32_t ea_ = (R(5) + 260); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 264); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x800490A4u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 30);
    GM_CALLV(0x800490B0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 28);
    GM_CALLV(0x800490BCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x800490C8u, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x800490DCu, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30636); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* daPlBase_c::HipAction_AttackFall - Ground pound fall: drop effect, block break, cancel with Up; on landing quake, slide on slopes or Ground
 * (fn_80049270, 600 bytes) */
static void pb_HipAction_AttackFall_49270(GM_CTX) {
    GM_FN(0x80049270); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80049288u, 0x80048D70u, 0);
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800492A0; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800492B8; }
L_800492A0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x800492ACu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x800492B8u, 0x80056CB0u, 0);
L_800492B8:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004939C; }
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800492D8; }
    { uint32_t ea_ = (R(2) + -30628); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    goto L_800492E0;
L_800492D8:;
    { uint32_t ea_ = (R(2) + -30636); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
L_800492E0:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x800492F4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (f + 8);
    GM_CALLV(0x80049308u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004932C; }
    R(0) = ld32(base, (f + 8));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(2) + -30696); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
L_8004932C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80049334u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049354; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80049354; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049354u, 0x80048E10u, 0);
L_80049354:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x80049360u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800494B4; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80049370u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800494B4; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x80049398u, ctx->ctr, 0);
    goto L_800494B4;
L_8004939C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x800493A4u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800493B8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 196);
    GM_CALLV(0x800493B8u, 0x80056CB0u, 0);
L_800493B8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1056));
    ctx->ctr = R(12);
    GM_CALLV(0x800493CCu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4240));
    R(3) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_800493E0; }
    R(3) = (0 + 2);
L_800493E0:;
    R(4) = ld8(base, (R(31) + 909));
    GM_CALLV(0x800493E8u, 0x80060C10u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 29);
    GM_CALLV(0x800493F4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 145);
    GM_CALLV(0x80049400u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80049430; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17820);
    ctx->ctr = R(12);
    GM_CALLV(0x8004942Cu, ctx->ctr, 0);
    goto L_800494B4;
L_80049430:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049438u, 0x8004B1C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049498; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x8000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80049480; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x80049454u, 0x80070760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 0))) { goto L_8004946C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049464u, 0x8004B460u, 0);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    goto L_80049480;
L_8004946C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049474u, 0x8004B460u, 0);
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_80049480:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 920));
    ctx->ctr = R(12);
    GM_CALLV(0x80049494u, ctx->ctr, 0);
    goto L_800494B4;
L_80049498:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 3);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(31) + 5284), R(0));
L_800494B4:;
    R(0) = lr;
}

/* daPlBase_c::HipAction_StandNormal - After a ground pound: stand up when anim ends, or keep breaking blocks/crouch while Down held, slip on slopes
 * (fn_80049540, 400 bytes) */
static void pb_HipAction_StandNormal_49540(GM_CTX) {
    GM_FN(0x80049540); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 3560));
    R(3) = ld32(base, (R(4) + 4));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    if ((CR_BIT(ctx, 2))) { goto L_80049594; }
    R(3) = ld32(base, (R(4) + 4));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 18);
    { uint32_t ea_ = (R(5) + 260); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 264); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80049594u, ctx->ctr, 0);
L_80049594:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800496A4; }
    R(3) = ld32(base, (R(31) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(3) = (R(3) + 40);
    GM_CALLV(0x800495B0u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049658; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x800495C0u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800495E0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 174);
    GM_CALLV(0x800495D4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x800495DCu, 0x80049110u, 0);
    goto L_800496BC;
L_800495E0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x800495E8u, 0x80048E10u, 0);
    R(0) = ld32(base, (R(31) + 1752));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80049634; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x400000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80049608; }
    R(0) = (0 + 15);
    st32(base, (R(31) + 5288), R(0));
L_80049608:;
    R(0) = ld8(base, (R(13) + -21601));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049634; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80049634; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80049634; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 1752), R(0));
L_80049634:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800496BC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 174);
    GM_CALLV(0x8004964Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049654u, 0x80049180u, 0);
    goto L_800496BC;
L_80049658:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049660u, 0x8004B1C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004968C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049670u, 0x8004B460u, 0);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 920));
    ctx->ctr = R(12);
    GM_CALLV(0x80049688u, ctx->ctr, 0);
    goto L_800496BC;
L_8004968C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x800496A0u, ctx->ctr, 0);
    goto L_800496BC;
L_800496A4:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x800496ACu, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800496BC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800496BCu, 0x80048FA0u, 0);
L_800496BC:;
    R(0) = lr;
}

/* daPlBase_c::finalizeState_HipAttack - finalizeState_HipAttack: restores max fall speed and clears all hip-attack status flags
 * (fn_80049880, 184 bytes) */
static void pb_finalizeState_HipAttack_49880(GM_CTX) {
    GM_FN(0x80049880); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30624); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 28);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 280); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x800498A4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x800498B0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x800498BCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 196);
    GM_CALLV(0x800498C8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x800498D4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 29);
    GM_CALLV(0x800498E0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 30);
    GM_CALLV(0x800498ECu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x800498F8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 174);
    GM_CALLV(0x80049904u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x80049910u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x8004991Cu, 0x80056CB0u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1752), R(0));
    R(0) = lr;
}

/* daPlBase_c::executeState_HipAttack - executeState_HipAttack: hip attack collider, runs the HipAction_* sub-action table, applies press-attach pos
 * (fn_80049940, 208 bytes) */
static void pb_executeState_HipAttack_49940(GM_CTX) {
    GM_FN(0x80049940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 29);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004995Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 28);
    GM_CALLV(0x80049968u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049978; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80049978u, 0x80053700u, 0);
L_80049978:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x10000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80049990; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80049990u, 0x80056CB0u, 0);
L_80049990:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 0))) { goto L_800499AC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800499A4u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800499FC; }
L_800499AC:;
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80300000u);
    R(4) = (R(4) + 31828);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x800499C8u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x800499D8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800499FC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x800499ECu, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(31) + 5296); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5300); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
L_800499FC:;
    R(0) = lr;
}

/* daPlBase_c::setPlayerJumpDai - Start using another player's head as a springboard if no roof blocks it: store ride ID, enter PlayerJumpDai
 * (fn_80049C70, 236 bytes) */
static void pb_setPlayerJumpDai_49c70(GM_CTX) {
    GM_FN(0x80049C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4104));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80049D38; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 960));
    ctx->ctr = R(12);
    GM_CALLV(0x80049CB4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 492);
    { uint32_t ea_ = (R(2) + -30676); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 12);
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (f + 8);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x80049CE4u, 0x800728C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049D08; }
    { uint32_t ea_ = (R(30) + 4144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80049D08; }
    R(3) = (0 + 0);
    goto L_80049D3C;
L_80049D08:;
    R(0) = ld32(base, (R(31) + 0));
    R(4) = (0 + 0x80350000u);
    st32(base, (R(30) + 4104), R(0));
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 17692);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80049D30u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80049D3C;
L_80049D38:;
    R(3) = (0 + 0);
L_80049D3C:;
    R(0) = lr;
}

/* daPlBase_c::initializeState_PlayerJumpDai - initializeState_PlayerJumpDai: squash the player below, remember offset/speed, buffered A selects high jump
 * (fn_80049E10, 308 bytes) */
static void pb_initializeState_PlayerJumpDai_49e10(GM_CTX) {
    GM_FN(0x80049E10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 22);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80049E30u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 20);
    GM_CALLV(0x80049E3Cu, 0x80056C70u, 0);
    R(3) = ld32(base, (R(30) + 4104));
    GM_CALLV(0x80049E44u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80049EAC; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 268));
    ctx->ctr = R(12);
    GM_CALLV(0x80049E60u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(5) = (0 + 5);
    GM_CALLV(0x80049E70u, 0x800541E0u, 0);
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 1756); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 1760); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 1764); stfs(base, ea_, ctx->f[3].d); }
L_80049EAC:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1768); stfs(base, ea_, ctx->f[0].d); }
    R(4) = ld32(base, (R(30) + 3560));
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[3].d); }
    R(3) = ld32(base, (R(4) + 4));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
    if ((CR_BIT(ctx, 2))) { goto L_80049EFC; }
    R(3) = ld32(base, (R(4) + 4));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 7);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80049EFCu, ctx->ctr, 0);
L_80049EFC:;
    R(3) = (R(30) + 3748);
    R(4) = (0 + 5);
    GM_CALLV(0x80049F08u, 0x8005E8B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80049F1C; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 5284), R(0));
    goto L_80049F24;
L_80049F1C:;
    R(0) = (0 + 0);
    st32(base, (R(30) + 5284), R(0));
L_80049F24:;
    R(0) = (0 + 0);
    st32(base, (R(30) + 5292), R(0));
    R(0) = lr;
}

/* daPlBase_c::executeState_PlayerJumpDai - executeState_PlayerJumpDai: bounce on another player's head, launching a normal or high jump after 5 frames
 * (fn_80049FA0, 620 bytes) */
static void pb_executeState_PlayerJumpDai_49fa0(GM_CTX) {
    GM_FN(0x80049FA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 4104));
    GM_CALLV(0x80049FC8u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_80049FF8; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x80049FF4u, ctx->ctr, 0);
    goto L_8004A1EC;
L_80049FF8:;
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004A030; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A024u, ctx->ctr, 0);
    R(0) = (0 + 30);
    st32(base, (R(30) + 1772), R(0));
    goto L_8004A1EC;
L_8004A030:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(5) = (0 + 5);
    GM_CALLV(0x8004A040u, 0x800541E0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A054u, ctx->ctr, 0);
    R(3) = ld32(base, (R(30) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((!CR_BIT(ctx, 2))) { goto L_8004A090; }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8004A070u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A090; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 888));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A090u, ctx->ctr, 0);
L_8004A090:;
    R(0) = ld32(base, (R(30) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A0A8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004A174; }
    goto L_8004A1C4;
L_8004A0A8:;
    R(0) = ld32(base, (R(30) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 0))) { goto L_8004A0D0; }
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8004A0BCu, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A1C4; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 5284), R(0));
    goto L_8004A1C4;
L_8004A0D0:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004A0D8u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A10C; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -30620); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 1768); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A108u, ctx->ctr, 0);
    goto L_8004A1EC;
L_8004A10C:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8004A114u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A148; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -30616); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 1768); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 2);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A144u, ctx->ctr, 0);
    goto L_8004A1EC;
L_8004A148:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -30612); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 2);
    { uint32_t ea_ = (R(30) + 1768); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A170u, ctx->ctr, 0);
    goto L_8004A1EC;
L_8004A174:;
    R(0) = ld32(base, (R(30) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 1))) { goto L_8004A1C4; }
    { uint32_t ea_ = (R(2) + -30608); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004A18Cu, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A198; }
    { uint32_t ea_ = (R(2) + -30616); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_8004A198:;
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 2);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A1C0u, ctx->ctr, 0);
    goto L_8004A1EC;
L_8004A1C4:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld32(base, (R(30) + 5292));
    R(5) = (0 + 5);
    R(12) = ld32(base, (R(12) + 272));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A1E0u, ctx->ctr, 0);
    R(3) = ld32(base, (R(30) + 5292));
    R(0) = (R(3) + 1);
    st32(base, (R(30) + 5292), R(0));
L_8004A1EC:;
    R(0) = lr;
}

/* daPlBase_c::setCloudOn - Land on a cloud actor when falling onto it (not grounded/vine): store ride ID and change to Cloud
 * (fn_8004A6A0, 232 bytes) */
static void pb_setCloudOn_4a6a0(GM_CTX) {
    GM_FN(0x8004A6A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004A6EC; }
    R(4) = (0 + 126);
    GM_CALLV(0x8004A6D0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004A6EC; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 51);
    GM_CALLV(0x8004A6E4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A6F4; }
L_8004A6EC:;
    R(3) = (0 + 0);
    goto L_8004A770;
L_8004A6F4:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 940));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A708u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004A76C; }
    { uint32_t ea_ = (R(30) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004A76C; }
    R(0) = ld32(base, (R(30) + 4104));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004A76C; }
    R(0) = ld32(base, (R(31) + 0));
    R(4) = (0 + 0x80350000u);
    st32(base, (R(30) + 4104), R(0));
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 17884);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A764u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8004A770;
L_8004A76C:;
    R(3) = (0 + 0);
L_8004A770:;
    R(0) = lr;
}

/* daPlBase_c::cancelCloudOn - Clears mRideActorID (stop riding the cloud)
 * (fn_8004A790, 12 bytes) */
static void pb_cancelCloudOn_4a790(GM_CTX) {
    R(0) = (0 + 0);
    st32(base, (R(3) + 4104), R(0));
}

/* daPlBase_c::getCloudPos - Returns the cloud position under the player (pos minus getCloudOffsetY)
 * (fn_8004A7B0, 116 bytes) */
static void pb_getCloudPos_4a7b0(GM_CTX) {
    GM_FN(0x8004A7B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    { uint32_t ea_ = (R(4) + 180); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 940));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A7ECu, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[31].d); }
    R(0) = lr;
}

/* daPlBase_c::initializeState_Cloud - initializeState_Cloud: ride-cloud sound, zero speeds and gravity, JUMPED anim, flags the ride collider
 * (fn_8004A830, 144 bytes) */
static void pb_initializeState_Cloud_4a830(GM_CTX) {
    GM_FN(0x8004A830); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 355);
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004A850u, 0x80057E70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 78);
    GM_CALLV(0x8004A85Cu, 0x80056C70u, 0);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -30640); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[3].d); }
    R(4) = (0 + 7);
    R(3) = ld32(base, (R(31) + 3560));
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[3].d); }
    R(3) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(5) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A8A0u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 780));
    R(0) = R(0) | 0x4u;
    st8(base, (R(31) + 780), R(0));
    R(0) = lr;
}

/* daPlBase_c::finalizeState_Cloud - finalizeState_Cloud: reset tilt, cancelCloudOn, clear cloud status and ride-collider flag
 * (fn_8004A8C0, 88 bytes) */
static void pb_finalizeState_Cloud_4a8c0(GM_CTX) {
    GM_FN(0x8004A8C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st16(base, (R(3) + 256), R(0));
    GM_CALLV(0x8004A8E0u, 0x8004A790u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 78);
    GM_CALLV(0x8004A8ECu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x8004A8F8u, 0x80056CB0u, 0);
    R(0) = ld8(base, (R(31) + 780));
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    st8(base, (R(31) + 780), R(0));
    R(0) = lr;
}

/* daPlBase_c::updateCloudMove - Cloud riding: fall if cloud gone, jump on A, else follow the cloud position/angle; true if state changed
 * (fn_8004A920, 296 bytes) */
static void pb_updateCloudMove_4a920(GM_CTX) {
    GM_FN(0x8004A920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 4104));
    GM_CALLV(0x8004A940u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_8004A974; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A96Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8004AA30;
L_8004A974:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8004A97Cu, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004A9AC; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17052);
    ctx->ctr = R(12);
    GM_CALLV(0x8004A9A4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8004AA30;
L_8004A9AC:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 130);
    GM_CALLV(0x8004A9B8u, 0x80056C70u, 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 940));
    ctx->ctr = R(12);
    GM_CALLV(0x8004A9E4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 43);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x8004AA04u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004AA2C; }
    R(0) = (int16_t)ld16(base, (R(31) + 256));
    st16(base, (R(30) + 256), R(0));
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    st16(base, (R(30) + 258), R(0));
    R(0) = (int16_t)ld16(base, (R(31) + 260));
    st16(base, (R(30) + 260), R(0));
    R(0) = ld8(base, (R(31) + 840));
    st8(base, (R(30) + 840), R(0));
L_8004AA2C:;
    R(3) = (0 + 0);
L_8004AA30:;
    R(0) = lr;
}

/* daPlBase_c::setSandMoveSpeed - In sinking sand: caps max walk speed (half unless spinning) and clamps mSpeedF; true if on sink sand
 * (fn_8004B640, 232 bytes) */
static void pb_setSandMoveSpeed_4b640(GM_CTX) {
    GM_FN(0x8004B640); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004B710; }
    R(3) = (R(3) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8004B66Cu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B6C0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 43);
    GM_CALLV(0x8004B680u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B6A0; }
    R(0) = ld32(base, (f + 8));
    R(3) = (R(2) + -30784);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004B6C8;
L_8004B6A0:;
    R(0) = ld32(base, (f + 8));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(2) + -30652); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004B6C8;
L_8004B6C0:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
L_8004B6C8:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004B704; }
    ctx->f[0].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[1].u = ctx->f[3].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004B708; }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[2].d); }
    goto L_8004B708;
L_8004B704:;
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_8004B708:;
    R(3) = (0 + 1);
    goto L_8004B714;
L_8004B710:;
    R(3) = (0 + 0);
L_8004B714:;
    R(0) = lr;
}

/* daPlBase_c::moveSpeedSet - Sets target ground speed from input (walk/dash, star speed data, slopes, ice slip-off) unless in sink sand
 * (fn_8004B730, 624 bytes) */
static void pb_moveSpeedSet_4b730(GM_CTX) {
    GM_FN(0x8004B730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    GM_CALLV(0x8004B770u, 0x8004B640u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B964; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 150);
    GM_CALLV(0x8004B784u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B964; }
    R(3) = (R(29) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8004B798u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B8A8; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004B83C; }
    { uint32_t ea_ = (R(29) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    R(0) = ld32(base, (f + 8));
    R(31) = (R(2) + -30784);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    R(30) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x8004B7CCu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(31) + R(30)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8004B7E0u, 0x80057650u, 0);
    { uint32_t ea_ = (R(31) + R(30)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[31].d * ctx->f[0].d);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = ctx->f[29].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((CR_BIT(ctx, 2))) { goto L_8004B814; }
    R(3) = (R(29) + 3748);
    GM_CALLV(0x8004B80Cu, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B81C; }
L_8004B814:;
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[29].d); }
    goto L_8004B8EC;
L_8004B81C:;
    ctx->f[0].u = ctx->f[30].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004B834; }
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[28].d); }
    goto L_8004B8EC;
L_8004B834:;
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[30].d); }
    goto L_8004B8EC;
L_8004B83C:;
    R(3) = (R(29) + 3748);
    GM_CALLV(0x8004B844u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B870; }
    R(31) = ld32(base, (f + 8));
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004B858u, 0x80057650u, 0);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(2) + -30784);
    { uint32_t ea_ = (R(3) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[0].d * ctx->f[1].d);
    goto L_8004B890;
L_8004B870:;
    R(31) = ld32(base, (f + 8));
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004B87Cu, 0x80057650u, 0);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(2) + -30784);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[0].d * ctx->f[1].d);
L_8004B890:;
    R(3) = R(29) |R(29);
    R(4) = R(31) & 0xFFu;
    GM_CALLV(0x8004B89Cu, 0x8004B4C0u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[28].d * ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004B8EC;
L_8004B8A8:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8004B8B8u, 0x8004B160u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B8CC; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004B8EC;
L_8004B8CC:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8004B8D8u, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B8EC; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004B8E8u, 0x8004B5E0u, 0);
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[1].d); }
L_8004B8EC:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004B964; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 136);
    GM_CALLV(0x8004B904u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B964; }
    { uint32_t ea_ = (R(29) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x8004B920u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004B964; }
    { uint32_t ea_ = (R(29) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004B954; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004B944u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(29) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004B964;
L_8004B954:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004B95Cu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 268); stfs(base, ea_, ctx->f[0].d); }
L_8004B964:;
    R(0) = lr;
}

/* daPlBase_c::simpleMoveSpeedSet - Simple target speed: dash/walk speed from speed data by input direction, 0 with no input (sand handled)
 * (fn_8004B9A0, 176 bytes) */
static void pb_simpleMoveSpeedSet_4b9a0(GM_CTX) {
    GM_FN(0x8004B9A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004B9B8u, 0x8004B640u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BA3C; }
    R(3) = (R(31) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8004B9CCu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BA34; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004B9DCu, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BA0C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004B9ECu, 0x80057650u, 0);
    R(0) = ld32(base, (f + 8));
    R(4) = (R(2) + -30784);
    { uint32_t ea_ = (R(3) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BA3C;
L_8004BA0C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004BA14u, 0x80057650u, 0);
    R(0) = ld32(base, (f + 8));
    R(4) = (R(2) + -30784);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BA3C;
L_8004BA34:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
L_8004BA3C:;
    R(0) = lr;
}

/* daPlBase_c::slipPowerSet - Acceleration while sliding: slope move/stop accel and turn accel, ice adjustment, else normalPowerSet
 * (fn_8004BAC0, 440 bytes) */
static void pb_slipPowerSet_4bac0(GM_CTX) {
    GM_FN(0x8004BAC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8004BAE0u, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BC18; }
    R(4) = (0 + 0);
    st32(base, (f + 12), R(4));
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BB08; }
    R(4) = (0 + 1);
    st32(base, (f + 12), R(4));
L_8004BB08:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BB10u, 0x8004B580u, 0);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (R(30) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8004BB20u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BB54; }
    R(0) = ld32(base, (f + 8));
    R(3) = (R(30) + 492);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x8004BB38u, 0x80070820u, 0);
    R(4) = (0 + 0x802F0000u);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + -5440);
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004BB54:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BC08; }
    R(3) = (R(30) + 3748);
    R(4) = (f + 12);
    GM_CALLV(0x8004BB68u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BBAC; }
    R(0) = ld32(base, (f + 12));
    R(3) = R(30) |R(30);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x8004BB80u, 0x8004B520u, 0);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[1].d); }
    R(3) = R(30) |R(30);
    R(4) = (0 + 137);
    GM_CALLV(0x8004BB90u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BC08; }
    { uint32_t ea_ = (R(30) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BC08;
L_8004BBAC:;
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BC08; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BBD8u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 137);
    GM_CALLV(0x8004BBECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BC60; }
    { uint32_t ea_ = (R(30) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BC60;
L_8004BC08:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8004BC14u, 0x8004C1E0u, 0);
    goto L_8004BC60;
L_8004BC18:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BC58; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 49);
    GM_CALLV(0x8004BC2Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BC40; }
    { uint32_t ea_ = (R(2) + -30588); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BC48;
L_8004BC40:;
    { uint32_t ea_ = (R(2) + -30584); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004BC48:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    GM_CALLV(0x8004BC54u, 0x8004C1E0u, 0);
    goto L_8004BC60;
L_8004BC58:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BC60u, 0x8004BC80u, 0);
L_8004BC60:;
    R(0) = lr;
}

/* daPlBase_c::normalPowerSet - Ground acceleration: picks accel/decel/turn power from power-change data by speed, input and surface
 * (fn_8004BC80, 636 bytes) */
static void pb_normalPowerSet_4bc80(GM_CTX) {
    GM_FN(0x8004BC80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x8004BCB8u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004BCD0; }
    { uint32_t ea_ = (R(2) + -30580); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BCD0:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x8004BCDCu, 0x8004BF00u, 0);
    R(31) = R(3) |R(3);
    R(3) = R(30) |R(30);
    R(4) = (f + 8);
    GM_CALLV(0x8004BCECu, 0x8004BF80u, 0);
    R(3) = (R(30) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x8004BCF8u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BDB0; }
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BD30; }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BD60;
L_8004BD30:;
    ctx->f[0].u = ctx->f[2].u & ~0x8000000000000000ull;
    R(3) = R(30) |R(30);
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x8004BD40u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BD58; }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BD60;
L_8004BD58:;
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004BD60:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004BD88; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BD88; }
    { uint32_t ea_ = (R(2) + -30576); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004BD88:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 137);
    GM_CALLV(0x8004BD94u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BED4; }
    { uint32_t ea_ = (R(30) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BDB0:;
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BE04; }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 137);
    GM_CALLV(0x8004BDE8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BED4; }
    { uint32_t ea_ = (R(30) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BE04:;
    ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(30) + 272); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[30].d = frsp(ctx->f[2].d);
    ctx->f[31].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BE30; }
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BE30:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BE38u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BE6C; }
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8004BE4Cu, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BE60; }
    { uint32_t ea_ = (f + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BE60:;
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BE6C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BE74u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BEAC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BE88u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BEA0; }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BEA0:;
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BEAC:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BEB4u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004BECC; }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004BED4;
L_8004BECC:;
    { uint32_t ea_ = (f + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004BED4:;
    R(0) = lr;
}

/* daPlBase_c::getPowerChangeSpeedData - Copies the normal/ice/low-slip sPowerChangeSpeedData for the current surface type
 * (fn_8004BF80, 336 bytes) */
static void pb_getPowerChangeSpeedData_4bf80(GM_CTX) {
    GM_FN(0x8004BF80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(4) = (0 + 0);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8004BFA4u, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004BFC0; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004C014; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004C068; }
    goto L_8004C0B8;
L_8004BFC0:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004BFC8u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 32); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C0B8;
L_8004C014:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C01Cu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 32); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C0B8;
L_8004C068:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C070u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 84); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 88); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 92); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 96); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 100); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 104); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 108); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 112); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 116); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 32); stfs(base, ea_, ctx->f[0].d); }
L_8004C0B8:;
    R(0) = lr;
}

/* daPlBase_c::getTurnPower - Copies the turn power data for the surface type (star or normal row)
 * (fn_8004C0D0, 264 bytes) */
static void pb_getTurnPower_4c0d0(GM_CTX) {
    GM_FN(0x8004C0D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x802F0000u);
    R(30) = (R(30) + 21888);
    R(29) = R(4) |R(4);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 980));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C108u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(4) = (0 + 0);
    R(0) = R(0) |R(3);
    R(3) = R(31) |R(31);
    R(31) = rotl32(R(0), 1) & 0x1u;
    GM_CALLV(0x8004C120u, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C13C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004C168; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004C194; }
    goto L_8004C1BC;
L_8004C13C:;
    R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
    R(3) = R(30) + R(0);
    { uint32_t ea_ = (R(3) + 56); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 64); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C1BC;
L_8004C168:;
    R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
    R(3) = R(30) + R(0);
    { uint32_t ea_ = (R(3) + 88); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 92); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 96); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 100); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C1BC;
L_8004C194:;
    R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
    R(3) = R(30) + R(0);
    { uint32_t ea_ = (R(3) + 120); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 124); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 132); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 0); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 12); stfs(base, ea_, ctx->f[0].d); }
L_8004C1BC:;
    R(0) = lr;
}

/* daPlBase_c::icePowerChange - Scales mAccelF down on ice / low-slip surfaces (0.375, 0.25, or 0.004 when nearly stopped)
 * (fn_8004C1E0, 292 bytes) */
static void pb_icePowerChange_4c1e0(GM_CTX) {
    GM_FN(0x8004C1E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(4) = (0 + 0);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8004C204u, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004C21C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C2EC; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C2EC; }
L_8004C21C:;
    { uint32_t ea_ = (R(30) + 272); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_8004C2A8; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C250; }
    { uint32_t ea_ = (R(2) + -30572); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C2EC;
L_8004C250:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C2EC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C260u, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C27C; }
    { uint32_t ea_ = (R(2) + -30572); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C2EC;
L_8004C27C:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C2EC; }
    { uint32_t ea_ = (R(2) + -30568); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C2EC;
L_8004C2A8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C2B0u, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C2DC; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C2DC; }
    { uint32_t ea_ = (R(2) + -30576); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C2EC;
L_8004C2DC:;
    { uint32_t ea_ = (R(2) + -30572); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004C2EC:;
    R(0) = lr;
}

/* daPlBase_c::airPowerSet - Air acceleration from air power data: turnaround, stand, slow dash/no dash, medium, fast or no input
 * (fn_8004C310, 320 bytes) */
static void pb_airPowerSet_4c310(GM_CTX) {
    GM_FN(0x8004C310); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x802F0000u);
    R(31) = (R(31) + 21888);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 980));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C348u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(4) = (f + 8);
    R(0) = R(0) |R(3);
    R(3) = (R(30) + 3748);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = ((int32_t)R(0) * 28);
    R(31) = R(31) + R(0);
    GM_CALLV(0x8004C368u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C428; }
    R(0) = ld32(base, (f + 8));
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C3A0; }
    { uint32_t ea_ = (R(31) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C3A0:;
    ctx->f[1].u = ctx->f[2].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C3C0; }
    { uint32_t ea_ = (R(31) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C3C0:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C3C8u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C3FC; }
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8004C3DCu, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C3F0; }
    { uint32_t ea_ = (R(31) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C3F0:;
    { uint32_t ea_ = (R(31) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C3FC:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004C404u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C41C; }
    { uint32_t ea_ = (R(31) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C41C:;
    { uint32_t ea_ = (R(31) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C430;
L_8004C428:;
    { uint32_t ea_ = (R(31) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8004C430:;
    R(0) = lr;
}

/* daPlBase_c::setButtonJumpGravity - Gravity while A is held in a jump: picks mAccelY from the gravity table by current upward speed
 * (fn_8004C560, 184 bytes) */
static void pb_setButtonJumpGravity_4c560(GM_CTX) {
    GM_FN(0x8004C560); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C58Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = (0 + 0);
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(31) = (0 + 0);
L_8004C59C:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C5B0u, ctx->ctr, 0);
    R(3) = R(3) + R(31);
    { uint32_t ea_ = (R(29) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004C5EC; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C5D8u, ctx->ctr, 0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = (R(3) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C5FC;
L_8004C5EC:;
    R(30) = (R(30) + 1);
    R(31) = (R(31) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8004C59C; }
L_8004C5FC:;
    R(0) = lr;
}

/* daPlBase_c::setNormalJumpGravity - Gravity for a released jump: table by speed.y; releases forced-no-jump key below 1.5
 * (fn_8004C620, 220 bytes) */
static void pb_setNormalJumpGravity_4c620(GM_CTX) {
    GM_FN(0x8004C620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004C65C; }
    R(4) = (0 + 4);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8004C65Cu, 0x8005E460u, 0);
L_8004C65C:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C670u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = (0 + 0);
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(31) = (0 + 0);
L_8004C680:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C694u, ctx->ctr, 0);
    R(3) = R(3) + R(31);
    { uint32_t ea_ = (R(29) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004C6D0; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004C6BCu, ctx->ctr, 0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = (R(3) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C6E0;
L_8004C6D0:;
    R(30) = (R(30) + 1);
    R(31) = (R(31) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8004C680; }
L_8004C6E0:;
    R(0) = lr;
}

/* daPlBase_c::calcWindSpeed - Wind (TAG_WIND) push: accumulates mWindSpeed on ground/air, clamps it, cancels against walls
 * (fn_8004C780, 524 bytes) */
static void pb_calcWindSpeed_4c780(GM_CTX) {
    GM_FN(0x8004C780); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(30) = R(3) |R(3);
    R(3) = (0 + 121);
    GM_CALLV(0x8004C7B4u, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C7CC; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C964;
L_8004C7CC:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 160);
    GM_CALLV(0x8004C7D8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C95C; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004C95C; }
    { uint32_t ea_ = (R(31) + 916); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8004C7F4u, 0x8004C700u, 0);
    ctx->f[4].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 5312); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = frsp(ctx->f[4].d);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d * ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004C828; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004C844; }
L_8004C828:;
    { uint32_t ea_ = (R(30) + 5312); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C84C; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004C84C; }
L_8004C844:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
L_8004C84C:;
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004C8D0; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 67);
    GM_CALLV(0x8004C864u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C890; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 67);
    GM_CALLV(0x8004C878u, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5312); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[1].d); }
L_8004C890:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 91);
    GM_CALLV(0x8004C89Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C8B0; }
    { uint32_t ea_ = (R(2) + -30556); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[31].d);
    goto L_8004C8B8;
L_8004C8B0:;
    { uint32_t ea_ = (R(2) + -30552); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[31].d);
L_8004C8B8:;
    { uint32_t ea_ = (R(30) + 5312); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 3);
    st32(base, (R(30) + 5308), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C934;
L_8004C8D0:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 67);
    GM_CALLV(0x8004C8DCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C8F0; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 67);
    GM_CALLV(0x8004C8F0u, 0x80056C70u, 0);
L_8004C8F0:;
    R(3) = ld32(base, (R(30) + 5308));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004C908; }
    R(0) = (R(3) + -1);
    st32(base, (R(30) + 5308), R(0));
    goto L_8004C934;
L_8004C908:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5312); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C92C; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[30].d);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C934;
L_8004C92C:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[30].d);
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
L_8004C934:;
    { uint32_t ea_ = (R(30) + 5312); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004C948; }
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[31].d); }
    goto L_8004C964;
L_8004C948:;
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C964; }
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004C964;
L_8004C95C:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5312); stfs(base, ea_, ctx->f[0].d); }
L_8004C964:;
    R(0) = lr;
}

/* daPlBase_c::setLandSE - Plays the landing foot sound for the current ground type (penguin has its own)
 * (fn_8004C990, 208 bytes) */
static void pb_setLandSE_4c990(GM_CTX) {
    GM_FN(0x8004C990); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C9BC; }
    R(4) = (0 + 258);
    GM_CALLV(0x8004C9B8u, 0x80058110u, 0);
    goto L_8004CA48;
L_8004C9BC:;
    R(0) = ld8(base, (R(13) + -23032));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004CA30; }
    R(31) = (0 + 0x80350000u);
    R(30) = (0 + 248);
    R(11) = (R(31) + 18064);
    R(10) = (0 + 249);
    R(12) = (0 + 252);
    R(9) = (0 + 247);
    R(8) = (0 + 253);
    R(7) = (0 + 256);
    R(6) = (0 + 254);
    R(5) = (0 + 255);
    R(4) = (0 + 250);
    R(0) = (0 + 1);
    st32(base, (R(31) + 18064), R(30));
    st32(base, (R(11) + 4), R(12));
    st32(base, (R(11) + 8), R(10));
    st32(base, (R(11) + 12), R(30));
    st32(base, (R(11) + 16), R(9));
    st32(base, (R(11) + 20), R(8));
    st32(base, (R(11) + 24), R(7));
    st32(base, (R(11) + 28), R(6));
    st32(base, (R(11) + 32), R(5));
    st32(base, (R(11) + 36), R(10));
    st32(base, (R(11) + 40), R(30));
    st32(base, (R(11) + 44), R(4));
    st32(base, (R(11) + 48), R(30));
    st8(base, (R(13) + -23032), R(0));
L_8004CA30:;
    R(0) = ld32(base, (R(3) + 4380));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18064);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8004CA48u, 0x80058110u, 0);
L_8004CA48:;
    R(0) = lr;
}

/* daPlBase_c::setLandSmokeEffect - Landing smoke effect by ground type and size (sand fountain, water splash, normal smoke)
 * (fn_8004CB30, 220 bytes) */
static void pb_setLandSmokeEffect_4cb30(GM_CTX) {
    GM_FN(0x8004CB30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(10) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CB54; }
    GM_CALLV(0x8004CB50u, 0x8004CD20u, 0);
    goto L_8004CBFC;
L_8004CB54:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CBC8; }
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CB74; }
    { uint32_t ea_ = (R(2) + -30548); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    goto L_8004CB80;
L_8004CB74:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CB80; }
    { uint32_t ea_ = (R(2) + -30544); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
L_8004CB80:;
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(9) = (0 + 0x80300000u);
    R(9) = (R(9) + 32140);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(6) = (R(10) + 172);
    R(8) = (f + 8);
    R(5) = (0 + 0);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(7) = (0 + 0);
    R(0) = ld32(base, (R(10) + 4380));
    R(3) = ld8(base, (R(3) + 909));
    R(0) = ((int32_t)R(0) * 12);
    R(3) = (int8_t)R(3);
    R(0) = R(9) + R(0);
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8004CBC4u, 0x8008FB60u, 0);
    goto L_8004CBFC;
L_8004CBC8:;
    R(0) = ((int32_t)R(0) * 12);
    R(5) = (0 + 0x80300000u);
    R(3) = ld8(base, (R(3) + 909));
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = (R(5) + 32140);
    R(0) = R(5) + R(0);
    R(4) = ld32(base, (R(4) + R(0)));
    R(3) = (int8_t)R(3);
    R(6) = (R(10) + 172);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8004CBFCu, 0x8008FC40u, 0);
L_8004CBFC:;
    R(0) = lr;
}

/* daPlBase_c::setLandSmokeEffectLight - Small landing smoke (Wm_mr_cmnlandsmoke / cmnsndlandsmk on sand), cave-mask z fix
 * (fn_8004CC10, 272 bytes) */
static void pb_setLandSmokeEffectLight_4cc10(GM_CTX) {
    GM_FN(0x8004CC10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8004CC40u, 0x800CD2C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004CC68; }
    R(0) = ld8(base, (R(31) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CC68; }
    R(0) = ld8(base, (R(31) + 4149));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CC68; }
    { uint32_t ea_ = (R(2) + -30540); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
L_8004CC68:;
    R(3) = ld32(base, (R(31) + 3560));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 3488);
    R(3) = ld32(base, (R(3) + 4));
    R(0) = ld8(base, (R(3) + 338));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(4) + R(0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x4000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004CCE8; }
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CCB8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004CCB4u, 0x8004CD20u, 0);
    goto L_8004CD0C;
L_8004CCB8:;
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004CD0C; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 0x80300000u);
    R(4) = (R(4) + 32296);
    R(6) = (f + 20);
    R(3) = (int8_t)R(3);
    R(8) = (f + 8);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x8004CCE4u, 0x8008FB60u, 0);
    goto L_8004CD0C;
L_8004CCE8:;
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 0x80300000u);
    R(4) = (R(4) + 32316);
    R(6) = (f + 20);
    R(3) = (int8_t)R(3);
    R(8) = (f + 8);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x8004CD0Cu, 0x8008FB60u, 0);
L_8004CD0C:;
    R(0) = lr;
}

/* daPlBase_c::setSlipOnWaterEffect - Water foot splash effect (Wm_mr_foot_water) scaled by player size
 * (fn_8004CE70, 176 bytes) */
static void pb_setSlipOnWaterEffect_4ce70(GM_CTX) {
    GM_FN(0x8004CE70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(4) = (0 + -1);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8004CEA0u, ctx->ctr, 0);
    R(6) = (0 + 0x802F0000u);
    R(5) = (0 + 0x80300000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    { uint32_t ea_ = (R(2) + -30684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (R(6) + -5428);
    R(4) = R(31) |R(31);
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 32352);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    R(7) = (f + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[2].d);
    R(9) = (f + 20);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    R(3) = ld8(base, (R(30) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004CF08u, 0x8008FBA0u, 0);
    R(0) = lr;
}

/* daPlBase_c::setTurnSmokeEffect - Skid turn: ground-type brake sound and follow-effect turn smoke at the foot (water surface aware)
 * (fn_8004D040, 456 bytes) */
static void pb_setTurnSmokeEffect_4d040(GM_CTX) {
    GM_FN(0x8004D040); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8004D0E8; }
    R(0) = ld8(base, (R(13) + -23030));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004D0C8; }
    R(8) = (0 + 0x80350000u);
    R(9) = (0 + 236);
    R(6) = (R(8) + 18168);
    R(5) = (0 + 239);
    R(7) = (0 + 238);
    R(4) = (0 + 237);
    R(3) = (0 + 240);
    R(0) = (0 + 1);
    st32(base, (R(8) + 18168), R(9));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st32(base, (R(6) + 12), R(4));
    st32(base, (R(6) + 16), R(9));
    st32(base, (R(6) + 20), R(3));
    st32(base, (R(6) + 24), R(9));
    st32(base, (R(6) + 28), R(5));
    st32(base, (R(6) + 32), R(9));
    st32(base, (R(6) + 36), R(5));
    st32(base, (R(6) + 40), R(9));
    st32(base, (R(6) + 44), R(9));
    st32(base, (R(6) + 48), R(9));
    st8(base, (R(13) + -23030), R(0));
L_8004D0C8:;
    R(0) = ld32(base, (R(31) + 4380));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18168);
    R(3) = R(31) |R(31);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (0 + 0);
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8004D0E8u, 0x80057F60u, 0);
L_8004D0E8:;
    R(3) = ld32(base, (R(31) + 3560));
    R(4) = (f + 20);
    R(5) = (0 + 1);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x8004D0FCu, 0x800D5790u, 0);
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D130; }
    { uint32_t ea_ = (R(31) + 4408); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30676); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004D12C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004D128u, 0x8004D210u, 0);
    goto L_8004D1F4;
L_8004D12C:;
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
L_8004D130:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8004D148u, ctx->ctr, 0);
    R(4) = (0 + 0x802F0000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(4) + -5416);
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(31) + 1452));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D1A4; }
    R(3) = ld32(base, (R(31) + 1448));
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004D1A4; }
    R(12) = ld32(base, (R(31) + 1172));
    R(3) = (R(31) + 1172);
    R(4) = (f + 20);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 176));
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8004D1A0u, ctx->ctr, 0);
    goto L_8004D1F4;
L_8004D1A4:;
    R(3) = ld32(base, (R(31) + 4380));
    R(6) = (0 + 0x80310000u);
    R(0) = ld8(base, (R(31) + 840));
    R(6) = (R(6) + -32376);
    R(7) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    R(3) = ld8(base, (R(31) + 909));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = (R(31) + 1172);
    R(0) = R(6) + R(7);
    R(3) = (int8_t)R(3);
    R(5) = ld32(base, (R(5) + R(0)));
    R(7) = (f + 20);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8004D1E4u, 0x8008FBF0u, 0);
    R(3) = ld32(base, (R(31) + 4380));
    R(0) = (0 + 1);
    st32(base, (R(31) + 1448), R(3));
    st8(base, (R(31) + 1452), R(0));
L_8004D1F4:;
    R(0) = lr;
}

/* daPlBase_c::setRunFootEffect - Running foot particles (snow/sand/ice/water) by ground type while moving on the ground
 * (fn_8004D260, 236 bytes) */
static void pb_setRunFootEffect_4d260(GM_CTX) {
    GM_FN(0x8004D260); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004D338; }
    R(4) = (0 + 98);
    GM_CALLV(0x8004D288u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004D338; }
    R(0) = ld32(base, (R(31) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 0))) { goto L_8004D2A4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 1))) { goto L_8004D2BC; }
L_8004D2A4:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8004D2BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((CR_BIT(ctx, 2))) { goto L_8004D2BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D338; }
L_8004D2BC:;
    R(3) = ld32(base, (R(31) + 3560));
    R(4) = (f + 20);
    R(5) = (0 + 1);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x8004D2D0u, 0x800D5790u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8004D2E8u, ctx->ctr, 0);
    R(6) = (0 + 0x802F0000u);
    R(5) = (0 + 0x80310000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(31) + 2672);
    R(6) = (R(6) + -5404);
    R(5) = (R(5) + -32184);
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(7) = (f + 20);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(31) + 4380));
    R(3) = ld8(base, (R(31) + 909));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = ld32(base, (R(5) + R(0)));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004D338u, 0x8008FBA0u, 0);
L_8004D338:;
    R(0) = lr;
}

/* daPlBase_c::setSandEffect - Quicksand effects: sand splash on entering and sinking-sand particles while submerged
 * (fn_8004D350, 444 bytes) */
static void pb_setSandEffect_4d350(GM_CTX) {
    GM_FN(0x8004D350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 78);
    R(31) = (0 + 0x80300000u);
    R(31) = (R(31) + 31800);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8004D378u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D4F4; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 75);
    GM_CALLV(0x8004D38Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004D398; }
    goto L_8004D4F4;
L_8004D398:;
    R(3) = ld32(base, (R(30) + 4308));
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004D3AC; }
    R(0) = R(3) & 0x20000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004D3C0; }
L_8004D3AC:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 14);
    GM_CALLV(0x8004D3B8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004D3F8; }
L_8004D3C0:;
    R(3) = ld32(base, (R(30) + 3560));
    R(4) = (f + 32);
    R(5) = (0 + 8);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x8004D3D4u, 0x800D5790u, 0);
    R(3) = ld8(base, (R(30) + 909));
    R(4) = (R(30) + 2968);
    R(5) = (R(31) + 1672);
    R(7) = (f + 32);
    R(3) = (int8_t)R(3);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    GM_CALLV(0x8004D3F8u, 0x8008FBA0u, 0);
L_8004D3F8:;
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x10000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004D434; }
    R(4) = R(30) |R(30);
    R(3) = (f + 20);
    GM_CALLV(0x8004D410u, 0x8006CED0u, 0);
    R(3) = ld8(base, (R(30) + 909));
    R(4) = (R(30) + 3264);
    R(5) = (R(31) + 1696);
    R(7) = (f + 20);
    R(3) = (int8_t)R(3);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    GM_CALLV(0x8004D434u, 0x8008FBA0u, 0);
L_8004D434:;
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004D4F4; }
    R(0) = ld32(base, (R(30) + 4316));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004D4F4; }
    { uint32_t ea_ = (R(30) + 4420); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004D4F4; }
    { uint32_t ea_ = (R(30) + 4180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004D4F4; }
    { uint32_t ea_ = (R(2) + -30624); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 2);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_8004D498; }
    { uint32_t ea_ = (R(2) + -30532); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 4188); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8004D4B4; }
L_8004D498:;
    R(0) = ld32(base, (R(30) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004D4B4; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = cntlzw(R(0));
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
L_8004D4B4:;
    { uint32_t ea_ = (R(30) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(30) + 4420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 1660);
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (f + 8);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (0 + 0);
    R(4) = ld32(base, (R(3) + R(0)));
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld8(base, (R(30) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004D4F4u, 0x8008FB60u, 0);
L_8004D4F4:;
    R(0) = lr;
}

/* daPlBase_c::setFootSound - Plays the footstep sound for the ground type on the model's foot-step frames (grounded or in a demo)
 * (fn_8004D5C0, 300 bytes) */
static void pb_setFootSound_4d5c0(GM_CTX) {
    GM_FN(0x8004D5C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004D5E4u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D5F8; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004D6CC; }
L_8004D5F8:;
    R(0) = ld32(base, (R(13) + -21628));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004D6CC; }
    R(3) = ld32(base, (R(31) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x8004D610u, 0x800D6AB0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004D6CC; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004D634; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 225);
    GM_CALLV(0x8004D630u, 0x80058110u, 0);
    goto L_8004D6CC;
L_8004D634:;
    R(0) = ld8(base, (R(13) + -23029));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004D6B0; }
    R(29) = (0 + 0x80350000u);
    R(28) = (0 + 199);
    R(12) = (R(29) + 18220);
    R(11) = (0 + 203);
    R(30) = (0 + 207);
    R(10) = (0 + 197);
    R(9) = (0 + 209);
    R(8) = (0 + 215);
    R(7) = (0 + 211);
    R(6) = (0 + 213);
    R(5) = (0 + 217);
    R(4) = (0 + 205);
    R(3) = (0 + 219);
    R(0) = (0 + 1);
    st32(base, (R(29) + 18220), R(28));
    st32(base, (R(12) + 4), R(30));
    st32(base, (R(12) + 8), R(11));
    st32(base, (R(12) + 12), R(28));
    st32(base, (R(12) + 16), R(10));
    st32(base, (R(12) + 20), R(9));
    st32(base, (R(12) + 24), R(8));
    st32(base, (R(12) + 28), R(7));
    st32(base, (R(12) + 32), R(6));
    st32(base, (R(12) + 36), R(11));
    st32(base, (R(12) + 40), R(5));
    st32(base, (R(12) + 44), R(4));
    st32(base, (R(12) + 48), R(3));
    st8(base, (R(13) + -23029), R(0));
L_8004D6B0:;
    R(0) = ld32(base, (R(31) + 4380));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18220);
    R(3) = R(31) |R(31);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8004D6CCu, 0x80058110u, 0);
L_8004D6CC:;
    R(0) = lr;
}

/* daPlBase_c::isDemoType - Tests one DemoType_e: out-of-play demo, power-up change, next-goto/demo mode, control demo (player/Toad/dance)
 * (fn_8004DB40, 432 bytes) */
static void pb_isDemoType_4db40(GM_CTX) {
    GM_FN(0x8004DB40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8004DB88; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004DBB0; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004DBD0; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8004DBF8; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8004DC4C; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 6);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCA0; }
    goto L_8004DCD8;
L_8004DB88:;
    GM_CALLV(0x8004DB8Cu, 0x8004DE30u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8004DBA0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DBB0:;
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 288));
    ctx->ctr = R(12);
    GM_CALLV(0x8004DBC0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DBD0:;
    R(4) = (0 + 118);
    GM_CALLV(0x8004DBD8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DBF0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004DBE8u, 0x8004DE30u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
L_8004DBF0:;
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DBF8:;
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8004DC08u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 114);
    GM_CALLV(0x8004DC1Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DC38; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 113);
    GM_CALLV(0x8004DC30u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
L_8004DC38:;
    R(0) = ld8(base, (R(31) + 1012));
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if ((CR_BIT(ctx, 1))) { goto L_8004DCD8; }
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DC4C:;
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8004DC5Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 114);
    GM_CALLV(0x8004DC70u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DC8C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 113);
    GM_CALLV(0x8004DC84u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
L_8004DC8C:;
    R(0) = ld8(base, (R(31) + 1012));
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((CR_BIT(ctx, 1))) { goto L_8004DCD8; }
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DCA0:;
    R(4) = (0 + 114);
    GM_CALLV(0x8004DCA8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DCC4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 113);
    GM_CALLV(0x8004DCBCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004DCD8; }
L_8004DCC4:;
    R(0) = ld8(base, (R(31) + 1012));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if ((!CR_BIT(ctx, 2))) { goto L_8004DCD8; }
    R(3) = (0 + 1);
    goto L_8004DCDC;
L_8004DCD8:;
    R(3) = (0 + 0);
L_8004DCDC:;
    R(0) = lr;
}

/* daPlBase_c::changeNextScene - Course exit: flags status, registers course-out, triggers scene change; optionally freezes player and Yoshi
 * (fn_8004DF70, 204 bytes) */
static void pb_changeNextScene_4df70(GM_CTX) {
    GM_FN(0x8004DF70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(4) |R(4);
    R(4) = (0 + 100);
    R(29) = R(3) |R(3);
    GM_CALLV(0x8004DF98u, 0x80056C70u, 0);
    R(31) = (0 + 1);
    st32(base, (R(13) + -22956), R(31));
    R(3) = ld32(base, (R(13) + -23020));
    R(0) = ld8(base, (R(29) + 909));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8004DFB0u, 0x8005D050u, 0);
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = ld8(base, (R(29) + 909));
    R(0) = ld32(base, (R(3) + 112));
    R(3) = (int8_t)R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004DFE0; }
    R(3) = ld32(base, (R(13) + -22208));
    st8(base, (R(3) + 25), R(31));
    R(0) = ld8(base, (R(29) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(0) = (int8_t)R(0);
    st32(base, (R(3) + 128), R(0));
L_8004DFE0:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E020; }
    R(3) = ld8(base, (R(29) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004DFF4u, 0x8005F900u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E004; }
    R(4) = (0 + 125);
    GM_CALLV(0x8004E004u, 0x80056C70u, 0);
L_8004E004:;
    R(3) = ld8(base, (R(29) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004E010u, 0x8005FA60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E020; }
    R(4) = (0 + 125);
    GM_CALLV(0x8004E020u, 0x80056C70u, 0);
L_8004E020:;
    R(0) = lr;
}

/* daPlBase_c::stopOther - When the game is player-stopped, requests exec-stop of other actors except this player and its Yoshi
 * (continueFromMpPauseFix1, 164 bytes) */
static void pb_stopOther_4e050(GM_CTX) {
    GM_FN(0x8004E050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004E068u, 0x8004E040u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E0E0; }
    R(0) = ld8(base, (R(13) + -22920));
    R(0) = R(0) | 0xFu;
    st8(base, (R(13) + -22920), R(0));
    R(0) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if ((CR_BIT(ctx, 2))) { goto L_8004E0C8; }
    GM_CALLV(0x8004E090u, 0x8005F900u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E0A4; }
    R(0) = ld8(base, (R(3) + 910));
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    st8(base, (R(3) + 910), R(0));
L_8004E0A4:;
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8004E0B0u, 0x8005FA60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E0E0; }
    R(0) = ld8(base, (R(3) + 910));
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    st8(base, (R(3) + 910), R(0));
    goto L_8004E0E0;
L_8004E0C8:;
    R(0) = ld8(base, (R(31) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E0E0; }
    R(0) = ld8(base, (R(31) + 910));
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    st8(base, (R(31) + 910), R(0));
L_8004E0E0:;
    R(0) = lr;
}

/* daPlBase_c::changeDemoState - Changes the demo state (DemoNone redirects to DemoControl Toad walk for item Toad); turns demo mode on
 * (fn_8004E290, 196 bytes) */
static void pb_changeDemoState_4e290(GM_CTX) {
    GM_FN(0x8004E290); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(4) |R(4);
    R(4) = (0 + 0x80350000u);
    R(29) = R(3) |R(3);
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 18284);
    R(12) = ld32(base, (R(30) + 0));
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E2D0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E30C; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E2ECu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E30C; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + 19436);
    R(5) = (0 + 5);
    GM_CALLV(0x8004E308u, 0x8004E290u, 0);
    goto L_8004E338;
L_8004E30C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x8004E314u, 0x8004DE50u, 0);
    R(0) = (0 + 0);
    st32(base, (R(29) + 5208), R(0));
    R(3) = (R(29) + 5144);
    R(4) = R(30) |R(30);
    st32(base, (R(29) + 5204), R(31));
    R(12) = ld32(base, (R(29) + 5144));
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E338u, ctx->ctr, 0);
L_8004E338:;
    R(0) = lr;
}

/* daPlBase_c::executeDemoState - Runs the demo state manager each frame, ticks demo timer; true while in demo mode
 * (fn_8004E360, 240 bytes) */
static void pb_executeDemoState_4e360(GM_CTX) {
    GM_FN(0x8004E360); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 121);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004E37Cu, 0x80056CB0u, 0);
    R(3) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E390; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 5212), R(0));
L_8004E390:;
    R(12) = ld32(base, (R(31) + 5144));
    R(3) = (R(31) + 5144);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E3A4u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 113);
    GM_CALLV(0x8004E3B0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E400; }
    R(12) = ld32(base, (R(31) + 5144));
    R(3) = (R(31) + 5144);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E3CCu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18284);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E3E4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E400; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 19436);
    R(5) = (0 + 0);
    GM_CALLV(0x8004E400u, 0x8004E290u, 0);
L_8004E400:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004E408u, 0x8004DE30u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E418; }
    R(3) = (0 + 0);
    goto L_8004E43C;
L_8004E418:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 121);
    GM_CALLV(0x8004E424u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E438; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 119);
    GM_CALLV(0x8004E438u, 0x80056C70u, 0);
L_8004E438:;
    R(3) = (0 + 1);
L_8004E43C:;
    R(0) = lr;
}

/* daPlBase_c::executeState_DemoNone - executeState_DemoNone: ends demo after fade, time-out check, counts L/R walking and tries entering pipes
 * (fn_8004E4D0, 560 bytes) */
static void pb_executeState_DemoNone_4e4d0(GM_CTX) {
    GM_FN(0x8004E4D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E4F8u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004E540; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004E510u, 0x8004DE30u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E520; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004E520u, 0x8004DEE0u, 0);
L_8004E520:;
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = ld8(base, (R(31) + 909));
    R(0) = ld32(base, (R(3) + 128));
    R(4) = (int8_t)R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004E540; }
    R(0) = (0 + -1);
    st32(base, (R(3) + 128), R(0));
L_8004E540:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004E548u, 0x8004E220u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004E570; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 58);
    GM_CALLV(0x8004E568u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E5EC; }
L_8004E570:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004E578u, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E5A4; }
    R(3) = ld8(base, (R(31) + 1057));
    R(0) = (R(3) + 1);
    st8(base, (R(31) + 1057), R(0));
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((!CR_BIT(ctx, 1))) { goto L_8004E5AC; }
    R(0) = (0 + 10);
    st8(base, (R(31) + 1057), R(0));
    goto L_8004E5AC;
L_8004E5A4:;
    R(0) = (0 + 0);
    st8(base, (R(31) + 1057), R(0));
L_8004E5AC:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004E5B4u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E5E0; }
    R(3) = ld8(base, (R(31) + 1056));
    R(0) = (R(3) + 1);
    st8(base, (R(31) + 1056), R(0));
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((!CR_BIT(ctx, 1))) { goto L_8004E5F8; }
    R(0) = (0 + 10);
    st8(base, (R(31) + 1056), R(0));
    goto L_8004E5F8;
L_8004E5E0:;
    R(0) = (0 + 0);
    st8(base, (R(31) + 1056), R(0));
    goto L_8004E5F8;
L_8004E5EC:;
    R(0) = (0 + 0);
    st8(base, (R(31) + 1057), R(0));
    st8(base, (R(31) + 1056), R(0));
L_8004E5F8:;
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 296));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E618u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 636));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E638u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 636));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E658u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(0) = ld8(base, (R(31) + 1057));
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((CR_BIT(ctx, 0))) { goto L_8004E698; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E698; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    R(12) = ld32(base, (R(12) + 636));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E690u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
L_8004E698:;
    R(0) = ld8(base, (R(31) + 1056));
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((CR_BIT(ctx, 0))) { goto L_8004E6D0; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6D0; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    R(12) = ld32(base, (R(12) + 636));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E6C8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E6EC; }
L_8004E6D0:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004E6D8u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E6EC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 164);
    GM_CALLV(0x8004E6ECu, 0x80056C70u, 0);
L_8004E6EC:;
    R(0) = lr;
}

/* daPlBase_c::executeDemoInDokan - Exiting a pipe: wait for fade/turn, pipe sound (water variant), slide out of the pipe, turn and resume play
 * (fn_8004EA80, 852 bytes) */
static void pb_executeDemoInDokan_4ea80(GM_CTX) {
    GM_FN(0x8004EA80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EAC4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004EC34; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004EC50; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004ED44; }
    goto L_8004EDBC;
L_8004EAC4:;
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EAD8u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8004EAF8u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x8004EB0Cu, 0x80056CB0u, 0);
    R(3) = (0 + 1);
    R(0) = (0 + 40);
    st32(base, (R(31) + 5208), R(3));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    st32(base, (R(31) + 5212), R(0));
    { uint32_t ea_ = (R(31) + 1024); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld8(base, (R(31) + 911));
    GM_CALLV(0x8004EB30u, 0x80075270u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EB44; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) | 0x4000u;
    st32(base, (R(31) + 4308), R(0));
L_8004EB44:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004EC20; }
    R(12) = ld32(base, (R(31) + 5144));
    R(3) = (R(31) + 5144);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EB64u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18668);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EB7Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004EBB8; }
    R(12) = ld32(base, (R(31) + 5144));
    R(3) = (R(31) + 5144);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EB98u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18604);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EBB0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EC0C; }
L_8004EBB8:;
    R(3) = ld32(base, (R(31) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 132);
    { uint32_t ea_ = (R(5) + 1628); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1632); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004EBE8u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 5204));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004EC0C; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004EC00u, 0x8004E920u, 0);
    ctx->f[0].d = frsp(ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 1024); stfs(base, ea_, ctx->f[0].d); }
L_8004EC0C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 321);
    R(5) = (0 + 0);
    GM_CALLV(0x8004EC1Cu, 0x80057E70u, 0);
    goto L_8004EDBC;
L_8004EC20:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 196);
    R(5) = (0 + 0);
    GM_CALLV(0x8004EC30u, 0x80057E70u, 0);
    goto L_8004EDBC;
L_8004EC34:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004EC50; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8004EC48u, 0x8005D0D0u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
L_8004EC50:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 121);
    GM_CALLV(0x8004EC5Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 42);
    GM_CALLV(0x8004EC68u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004ECB0; }
    R(0) = (R(30) + 254);
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8004ECB0; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30504); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004ECB0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 42);
    GM_CALLV(0x8004ECB0u, 0x80056CB0u, 0);
L_8004ECB0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 94);
    GM_CALLV(0x8004ECBCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004ECF4; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30504); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004ECF4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 94);
    GM_CALLV(0x8004ECF4u, 0x80056CB0u, 0);
L_8004ECF4:;
    { uint32_t ea_ = (R(2) + -30580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004ED04u, 0x8004F1C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
    { uint32_t ea_ = (R(2) + -30580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004ED1Cu, 0x8004F240u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
    R(0) = ld32(base, (R(31) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004ED38; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8004ED38u, 0x8005D0D0u, 0);
L_8004ED38:;
    R(0) = (0 + 3);
    st32(base, (R(31) + 5208), R(0));
    goto L_8004EDBC;
L_8004ED44:;
    R(4) = (0 + 0);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8004ED50u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004ED9C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8004ED70u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -30512); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(3) |R(3);
    R(3) = (R(31) + 258);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    R(4) = (int16_t)R(0);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(5) = ld32(base, (f + 12));
    R(5) = (int16_t)R(5);
    GM_CALLV(0x8004ED94u, 0x8015F340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
L_8004ED9C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004EDA4u, 0x8004E1A0u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004EDBC; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) | 0x4000u;
    st32(base, (R(31) + 4316), R(0));
L_8004EDBC:;
    R(0) = lr;
}

/* daPlBase_c::setDokanIn - Tries to enter a pipe in a direction (Down/Up held, or walking into a side pipe); starts the enter demo
 * (fn_8004F300, 376 bytes) */
static void pb_setDokanIn_4f300(GM_CTX) {
    GM_FN(0x8004F300); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(4) |R(4);
    R(4) = (0 + 126);
    R(29) = R(3) |R(3);
    GM_CALLV(0x8004F338u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F348; }
    R(3) = (0 + 0);
    goto L_8004F44C;
L_8004F348:;
    R(0) = (R(30) + -2);
    R(31) = (0 + 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_8004F3BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004F36C; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F394; }
    goto L_8004F420;
L_8004F36C:;
    R(3) = (R(29) + 3748);
    GM_CALLV(0x8004F374u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F420; }
    R(3) = (R(29) + 492);
    R(4) = (R(29) + 1020);
    R(5) = (f + 8);
    GM_CALLV(0x8004F38Cu, 0x800714D0u, 0);
    R(31) = R(3) |R(3);
    goto L_8004F420;
L_8004F394:;
    R(3) = (R(29) + 3748);
    GM_CALLV(0x8004F39Cu, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F420; }
    R(3) = (R(29) + 492);
    R(4) = (R(29) + 1020);
    R(5) = (f + 8);
    GM_CALLV(0x8004F3B4u, 0x800717A0u, 0);
    R(31) = R(3) |R(3);
    goto L_8004F420;
L_8004F3BC:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    R(4) = (0 + 58);
    ctx->f[30].u = ctx->f[31].u;
    GM_CALLV(0x8004F3D0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F3E4; }
    { uint32_t ea_ = (R(2) + -30488); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30632); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_8004F400;
L_8004F3E4:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 23);
    GM_CALLV(0x8004F3F0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F400; }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    ctx->f[30].u = ctx->f[31].u;
L_8004F400:;
    ctx->f[1].u = ctx->f[31].u;
    R(5) = ld8(base, (R(29) + 840));
    ctx->f[2].u = ctx->f[30].u;
    R(3) = (R(29) + 492);
    R(4) = (R(29) + 1020);
    R(6) = (f + 8);
    GM_CALLV(0x8004F41Cu, 0x80071A60u, 0);
    R(31) = R(3) |R(3);
L_8004F420:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F448; }
    R(4) = ld32(base, (f + 8));
    R(3) = R(29) |R(29);
    R(5) = R(30) |R(30);
    GM_CALLV(0x8004F438u, 0x8004F480u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F448; }
    R(3) = (0 + 1);
    goto L_8004F44C;
L_8004F448:;
    R(3) = (0 + 0);
L_8004F44C:;
    R(0) = lr;
}

/* daPlBase_c::setDemoOutDokanAction - Sets up pipe entry from its next-goto: normal/rail/water-tank mode and the matching DemoOutDokan* state
 * (fn_8004F480, 484 bytes) */
static void pb_setDemoOutDokanAction_4f480(GM_CTX) {
    GM_FN(0x8004F480); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(3) |R(3);
    st32(base, (R(3) + 1016), R(4));
    R(3) = ld32(base, (R(13) + -21688));
    R(4) = ld32(base, (R(13) + -22504));
    R(0) = ld8(base, (R(3) + 4622));
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = ld32(base, (R(3) + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F4C8; }
    goto L_8004F4CC;
L_8004F4C8:;
    R(3) = (0 + 0);
L_8004F4CC:;
    R(0) = ld32(base, (R(30) + 1016));
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x8004F4D8u, 0x8008E3D0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 1044), R(0));
    R(29) = R(3) |R(3);
    R(4) = ld16(base, (R(3) + 16));
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004F4FC; }
    R(0) = (0 + 2);
    st32(base, (R(30) + 1044), R(0));
    goto L_8004F50C;
L_8004F4FC:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004F50C; }
    R(0) = (0 + 3);
    st32(base, (R(30) + 1044), R(0));
L_8004F50C:;
    R(0) = ld32(base, (R(30) + 1044));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004F52C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004F5D0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004F5FC; }
    goto L_8004F644;
L_8004F52C:;
    R(4) = ld32(base, (R(13) + -21688));
    R(0) = ld32(base, (R(30) + 1016));
    R(3) = ld32(base, (R(13) + -22208));
    R(4) = ld8(base, (R(4) + 4622));
    R(5) = R(0) & 0xFFu;
    GM_CALLV(0x8004F544u, 0x800CFDE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F554; }
    R(3) = (0 + 0);
    goto L_8004F648;
L_8004F554:;
    R(3) = ld32(base, (R(13) + -23020));
    R(0) = ld32(base, (R(3) + 92));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F56C; }
    R(3) = (0 + 0);
    goto L_8004F648;
L_8004F56C:;
    R(4) = ld32(base, (R(13) + -21688));
    R(6) = (0 + 5);
    R(0) = ld32(base, (R(30) + 1016));
    R(3) = ld32(base, (R(13) + -22208));
    R(4) = ld8(base, (R(4) + 4622));
    R(5) = R(0) & 0xFFu;
    GM_CALLV(0x8004F588u, 0x800CFCA0u, 0);
    R(0) = ld8(base, (R(29) + 11));
    cr_cmp_u(ctx, 0, R(0), 0x16u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F5AC; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 19116);
    R(5) = (0 + 0);
    GM_CALLV(0x8004F5A8u, 0x8004E290u, 0);
    goto L_8004F5C8;
L_8004F5AC:;
    R(4) = (0 + 0x80310000u);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + -31664);
    R(3) = R(30) |R(30);
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (0 + 0);
    GM_CALLV(0x8004F5C8u, 0x8004E290u, 0);
L_8004F5C8:;
    R(3) = (0 + 1);
    goto L_8004F648;
L_8004F5D0:;
    R(3) = ld8(base, (R(3) + 15));
    GM_CALLV(0x8004F5D8u, 0x800D90C0u, 0);
    R(4) = (0 + 0x80310000u);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + -31664);
    R(3) = R(30) |R(30);
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (0 + 0);
    GM_CALLV(0x8004F5F4u, 0x8004E290u, 0);
    R(3) = (0 + 1);
    goto L_8004F648;
L_8004F5FC:;
    R(0) = ld8(base, (R(3) + 11));
    cr_cmp_u(ctx, 0, R(0), 0x16u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F620; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(4) = (R(4) + 19116);
    GM_CALLV(0x8004F61Cu, 0x8004E290u, 0);
    goto L_8004F63C;
L_8004F620:;
    R(4) = (0 + 0x80310000u);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + -31664);
    R(3) = R(30) |R(30);
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (0 + 0);
    GM_CALLV(0x8004F63Cu, 0x8004E290u, 0);
L_8004F63C:;
    R(3) = (0 + 1);
    goto L_8004F648;
L_8004F644:;
    R(3) = (0 + 0);
L_8004F648:;
    R(0) = lr;
}

/* daPlBase_c::initDemoOutDokanLR - Starts entering a side pipe: low-walk/swim anim, stops others in 1P, adjusts warp x, initDemoOutDokan
 * (fn_8004FA70, 312 bytes) */
static void pb_initDemoOutDokanLR_4fa70(GM_CTX) {
    GM_FN(0x8004FA70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    st8(base, (R(3) + 1048), R(4));
    R(4) = (0 + 58);
    GM_CALLV(0x8004FA98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FAD4; }
    R(3) = ld32(base, (R(30) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 132);
    { uint32_t ea_ = (R(5) + 1628); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1632); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FAD0u, ctx->ctr, 0);
    goto L_8004FB04;
L_8004FAD4:;
    R(3) = ld32(base, (R(30) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 130);
    { uint32_t ea_ = (R(5) + 1604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1608); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FB04u, ctx->ctr, 0);
L_8004FB04:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 42);
    GM_CALLV(0x8004FB10u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(30) + 1044));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FB30; }
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FB30; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004FB30u, 0x8004E050u, 0);
L_8004FB30:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 58);
    GM_CALLV(0x8004FB3Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FB50; }
    R(0) = ld8(base, (R(30) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FB7C; }
L_8004FB50:;
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FB6C; }
    { uint32_t ea_ = (R(30) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1020); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004FB7C;
L_8004FB6C:;
    { uint32_t ea_ = (R(30) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1020); stfs(base, ea_, ctx->f[0].d); }
L_8004FB7C:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 640));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FB90u, ctx->ctr, 0);
    R(0) = lr;
}

/* daPlBase_c::executeDemoOutDokanLR - Walking into a side pipe: align y then x, then rail pipe, water-tank transfer or scene change
 * (fn_8004FBB0, 696 bytes) */
static void pb_executeDemoOutDokanLR_4fbb0(GM_CTX) {
    GM_FN(0x8004FBB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0x80350000u);
    R(30) = (R(30) + 16912);
    R(4) = ld32(base, (R(3) + 3560));
    R(3) = ld32(base, (R(4) + 4));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8004FBECu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FC24; }
    R(3) = ld32(base, (R(31) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 131);
    { uint32_t ea_ = (R(5) + 1616); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1620); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FC24u, ctx->ctr, 0);
L_8004FC24:;
    R(0) = ld32(base, (R(31) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FC4C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004FD84; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004FDB8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE00; }
    goto L_8004FE44;
L_8004FC4C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(29) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FC68u, ctx->ctr, 0);
    R(0) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (int16_t)R(0);
    R(5) = (0 + 10);
    GM_CALLV(0x8004FC7Cu, 0x800474E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FCCC; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    R(4) = (0 + 58);
    GM_CALLV(0x8004FC94u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FCB0; }
    { uint32_t ea_ = (R(31) + 1024); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004FCA8u, 0x8004E920u, 0);
    { uint32_t ea_ = (R(31) + 1024); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
L_8004FCB0:;
    ctx->f[2].u = ctx->f[31].u;
    { uint32_t ea_ = (R(2) + -30580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004FCC0u, 0x8004F240u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FCCC; }
    R(29) = (0 + 1);
L_8004FCCC:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE44; }
    { uint32_t ea_ = (R(2) + -30580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004FCE4u, 0x8004F1C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE44; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 94);
    GM_CALLV(0x8004FCF8u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 1044));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004FD10; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004FD24; }
    goto L_8004FD68;
L_8004FD10:;
    R(3) = R(31) |R(31);
    R(4) = (R(30) + 2268);
    R(5) = (0 + 0);
    GM_CALLV(0x8004FD20u, 0x8004E290u, 0);
    goto L_8004FE44;
L_8004FD24:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x8004FD30u, 0x80056C70u, 0);
    R(4) = ld8(base, (R(31) + 840));
    R(5) = (0 + 0);
    R(0) = (0 + 1);
    R(3) = (R(2) + -30784);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -30464); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    st8(base, (R(31) + 911), R(5));
    st32(base, (R(31) + 5208), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 1020); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004FE44;
L_8004FD68:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 292));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FD80u, ctx->ctr, 0);
    goto L_8004FE44;
L_8004FD84:;
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 172);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004FD94u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE44; }
    { uint32_t ea_ = (R(31) + 1024); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 2);
    { uint32_t ea_ = (R(2) + -30724); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (R(31) + 5208), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 1024); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004FE44;
L_8004FDB8:;
    { uint32_t ea_ = (R(31) + 1024); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 176);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004FDC8u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE44; }
    R(4) = ld8(base, (R(31) + 840));
    R(0) = (0 + 3);
    R(3) = (R(2) + -30784);
    { uint32_t ea_ = (R(2) + -30500); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    st32(base, (R(31) + 5208), R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 1020); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004FE44;
L_8004FE00:;
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 172);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004FE10u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FE44; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (R(30) + 76);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FE34u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (R(30) + 2140);
    R(5) = (0 + 1);
    GM_CALLV(0x8004FE44u, 0x8004E290u, 0);
L_8004FE44:;
    R(0) = lr;
}

/* daPlBase_c::isDispOutCheckOn - False while out of play, stunned, in goal-pole/next-goto demos etc.; else off-screen checks apply
 * (fn_80050D80, 168 bytes) */
static void pb_isDispOutCheckOn_50d80(GM_CTX) {
    GM_FN(0x80050D80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 4);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80050D9Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80050E08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80050DB0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80050E08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80050DC4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80050E08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 111);
    GM_CALLV(0x80050DD8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80050E08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 118);
    GM_CALLV(0x80050DECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80050E08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 141);
    GM_CALLV(0x80050E00u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80050E10; }
L_80050E08:;
    R(3) = (0 + 0);
    goto L_80050E14;
L_80050E10:;
    R(3) = (0 + 1);
L_80050E14:;
    R(0) = lr;
}

/* daPlBase_c::updateEndingDance - Staff-credit dance: idle timeout starts the dance demo, input ends it; drives keys from BGM accent signs
 * (fn_80053120, 700 bytes) */
static void pb_updateEndingDance_53120(GM_CTX) {
    GM_FN(0x80053120); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 117);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80053144u, 0x80056CB0u, 0);
    R(0) = ld8(base, (R(13) + -21601));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800533C0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8005315Cu, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053168; }
    goto L_800533C0;
L_80053168:;
    R(0) = ld8(base, (R(31) + 909));
    R(30) = (0 + 0);
    R(3) = ld32(base, (R(13) + -22320));
    R(0) = (int8_t)R(0);
    R(3) = (R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = ld32(base, (R(3) + R(0)));
    R(0) = ld32(base, (R(3) + 20));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8005319C; }
    R(0) = ld8(base, (R(3) + 140));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800531A0; }
L_8005319C:;
    R(30) = (0 + 1);
L_800531A0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x800531ACu, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800531F0; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_800531C8; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 1152), R(0));
    goto L_800533C0;
L_800531C8:;
    R(3) = ld32(base, (R(31) + 1152));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 1152), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 180);
    if ((CR_BIT(ctx, 0))) { goto L_800533C0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800531E4u, 0x80052420u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1152), R(0));
    goto L_800533C0;
L_800531F0:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80053208; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80053204u, 0x80051EF0u, 0);
    goto L_800533C0;
L_80053208:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 69);
    GM_CALLV(0x80053214u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053238; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 1132), R(0));
    st32(base, (R(31) + 1136), R(0));
    st32(base, (R(31) + 1140), R(0));
    st32(base, (R(31) + 1144), R(0));
    st32(base, (R(31) + 1148), R(0));
    goto L_800533C0;
L_80053238:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 117);
    GM_CALLV(0x80053244u, 0x80056C70u, 0);
    R(3) = (0 + 2);
    GM_CALLV(0x8005324Cu, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053260; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 840), R(0));
    goto L_80053360;
L_80053260:;
    R(3) = (0 + 4);
    GM_CALLV(0x80053268u, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005327C; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 840), R(0));
    goto L_80053360;
L_8005327C:;
    R(3) = (0 + 8);
    GM_CALLV(0x80053284u, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800532A4; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80053298u, 0x8005E910u, 0);
    R(0) = (0 + 6);
    st32(base, (R(31) + 1140), R(0));
    goto L_80053360;
L_800532A4:;
    R(3) = (0 + 16);
    GM_CALLV(0x800532ACu, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800532D8; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 256);
    GM_CALLV(0x800532C0u, 0x8005E960u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 256);
    GM_CALLV(0x800532CCu, 0x8005E910u, 0);
    R(0) = (0 + 5);
    st32(base, (R(31) + 1144), R(0));
    goto L_80053360;
L_800532D8:;
    R(3) = (0 + 32);
    GM_CALLV(0x800532E0u, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005330C; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 256);
    GM_CALLV(0x800532F4u, 0x8005E960u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 256);
    GM_CALLV(0x80053300u, 0x8005E910u, 0);
    R(0) = (0 + 30);
    st32(base, (R(31) + 1148), R(0));
    goto L_80053360;
L_8005330C:;
    R(3) = (0 + 64);
    GM_CALLV(0x80053314u, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053328; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80053324u, 0x8005E980u, 0);
    goto L_80053360;
L_80053328:;
    R(3) = (0 + 128);
    GM_CALLV(0x80053330u, 0x8006A200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053360; }
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 72); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053358; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 840), R(0));
    goto L_80053360;
L_80053358:;
    R(0) = (0 + 1);
    st8(base, (R(31) + 840), R(0));
L_80053360:;
    R(30) = R(31) |R(31);
    R(29) = (0 + 0);
L_80053368:;
    R(0) = ld32(base, (R(30) + 1132));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800533B0; }
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(30) + 1132), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800533B0; }
    R(0) = (R(29) + -3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_800533A4; }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_800533B0; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x800533A0u, 0x8005E930u, 0);
    goto L_800533B0;
L_800533A4:;
    R(3) = (R(31) + 3748);
    R(4) = (0 + 256);
    GM_CALLV(0x800533B0u, 0x8005E930u, 0);
L_800533B0:;
    R(29) = (R(29) + 1);
    R(30) = (R(30) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 5);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80053368; }
L_800533C0:;
    R(0) = lr;
}

/* daPlBase_c::setEnemyStageClearDemo - On boss-stage clear: freeze in DemoControl wait (unless on a chikuwa block) and zero speeds
 * (fn_800533E0, 176 bytes) */
static void pb_setEnemyStageClearDemo_533e0(GM_CTX) {
    GM_FN(0x800533E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 96);
    R(31) = R(3) |R(3);
    GM_CALLV(0x800533FCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053478; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005343C; }
    R(3) = ld32(base, (R(31) + 580));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005343C; }
    R(3) = ld32(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005343C; }
    R(0) = ld16(base, (R(3) + 8));
    cr_cmp_u(ctx, 0, R(0), 0x1D4u);
    if ((!CR_BIT(ctx, 2))) { goto L_8005343C; }
    R(3) = (0 + 0);
    goto L_8005347C;
L_8005343C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80053448u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053464; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 19436);
    R(5) = (0 + 0);
    GM_CALLV(0x80053464u, 0x8004E290u, 0);
L_80053464:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8005347C;
L_80053478:;
    R(3) = (0 + 0);
L_8005347C:;
    R(0) = lr;
}

/* daPlBase_c::releaseCcData - Releases the body and attack colliders and resets their vs-kind/attack/vs-damage masks
 * (fn_80053540, 188 bytes) */
static void pb_releaseCcData_53540(GM_CTX) {
    GM_FN(0x80053540); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(28) = R(3) |R(3);
    R(3) = (R(3) + 328);
    GM_CALLV(0x80053568u, 0x8008C380u, 0);
    R(31) = (0 + 0xFFBF0000u);
    R(29) = (0 + 511);
    R(0) = (R(31) + -2);
    R(30) = (0 + 0);
    st32(base, (R(28) + 376), R(29));
    R(3) = (R(28) + 4452);
    st8(base, (R(28) + 373), R(30));
    st32(base, (R(28) + 380), R(0));
    GM_CALLV(0x8005358Cu, 0x8008C380u, 0);
    R(0) = (R(31) + -2);
    st32(base, (R(28) + 4500), R(29));
    R(3) = (R(28) + 4616);
    st8(base, (R(28) + 4497), R(30));
    st32(base, (R(28) + 4504), R(0));
    GM_CALLV(0x800535A4u, 0x8008C380u, 0);
    R(31) = (0 + 189);
    st32(base, (R(28) + 4664), R(31));
    R(3) = (R(28) + 4780);
    st8(base, (R(28) + 4661), R(30));
    st32(base, (R(28) + 4668), R(30));
    GM_CALLV(0x800535BCu, 0x8008C380u, 0);
    st32(base, (R(28) + 4828), R(31));
    R(3) = (R(28) + 4944);
    st8(base, (R(28) + 4825), R(30));
    st32(base, (R(28) + 4832), R(30));
    GM_CALLV(0x800535D0u, 0x8008C380u, 0);
    st32(base, (R(28) + 4992), R(31));
    st8(base, (R(28) + 4989), R(30));
    st32(base, (R(28) + 4996), R(30));
    R(0) = lr;
}

/* daPlBase_c::entryCollision - Registers body and active attack colliders for this frame with line kind and layer (unless out of play)
 * (fn_800537B0, 296 bytes) */
static void pb_entryCollision_537b0(GM_CTX) {
    GM_FN(0x800537B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 4);
    R(31) = R(3) |R(3);
    GM_CALLV(0x800537CCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800538C4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x800537E0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800538C4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800537F0u, 0x80053490u, 0);
    R(0) = ld8(base, (R(31) + 4661));
    R(5) = R(3) |R(3);
    st8(base, (R(31) + 487), R(3));
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if ((!CR_BIT(ctx, 2))) { goto L_80053808; }
    R(5) = R(3) ^ 0x3u;
L_80053808:;
    R(0) = ld8(base, (R(31) + 911));
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 4775), R(5));
    R(4) = (0 + 116);
    st8(base, (R(31) + 5103), R(5));
    st8(base, (R(31) + 488), R(0));
    st8(base, (R(31) + 4776), R(0));
    st8(base, (R(31) + 5104), R(0));
    GM_CALLV(0x8005382Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053844; }
    R(0) = ld16(base, (R(31) + 384));
    R(0) = R(0) | 0x1u;
    st16(base, (R(31) + 384), R(0));
    goto L_80053850;
L_80053844:;
    R(0) = ld16(base, (R(31) + 384));
    R(0) = R(0) & 0xFFFEu;
    st16(base, (R(31) + 384), R(0));
L_80053850:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x8005385Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053888; }
    R(3) = (R(31) + 328);
    GM_CALLV(0x8005386Cu, 0x8008C330u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 120);
    GM_CALLV(0x80053878u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053888; }
    R(3) = (R(31) + 4452);
    GM_CALLV(0x80053888u, 0x8008C330u, 0);
L_80053888:;
    R(0) = ld8(base, (R(31) + 4661));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005389C; }
    R(3) = (R(31) + 4616);
    GM_CALLV(0x8005389Cu, 0x8008C330u, 0);
L_8005389C:;
    R(0) = ld8(base, (R(31) + 4825));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800538B0; }
    R(3) = (R(31) + 4780);
    GM_CALLV(0x800538B0u, 0x8008C330u, 0);
L_800538B0:;
    R(0) = ld8(base, (R(31) + 4989));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800538C4; }
    R(3) = (R(31) + 4944);
    GM_CALLV(0x800538C4u, 0x8008C330u, 0);
L_800538C4:;
    R(0) = lr;
}

/* daPlBase_c::setCcPlayerRev - Accumulates the push-apart revision (x offset, rate, speed; y for revision-Y actions) from player contact
 * (fn_80053940, 348 bytes) */
static void pb_setCcPlayerRev_53940(GM_CTX) {
    GM_FN(0x80053940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    ctx->f[28].u = ctx->f[1].u;
    R(30) = R(3) |R(3);
    R(31) = ld32(base, (R(5) + 4));
    { uint32_t ea_ = (R(4) + 80); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 112); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    GM_CALLV(0x80053998u, 0x800538E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800539E0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800539A8u, 0x800538E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053A64; }
    R(0) = ld8(base, (R(30) + 5125));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800539CC; }
    { uint32_t ea_ = (R(30) + 5116); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 5116); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053A64;
L_800539CC:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[28].d);
    R(0) = (0 + 1);
    st8(base, (R(30) + 5125), R(0));
    { uint32_t ea_ = (R(30) + 5116); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053A64;
L_800539E0:;
    ctx->f[1].u = ctx->f[29].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_80053A64; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800539FCu, 0x800538E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053A64; }
    R(0) = ld8(base, (R(30) + 5124));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053A50; }
    { uint32_t ea_ = (R(30) + 5120); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[30].d * ctx->f[28].d);
    { uint32_t ea_ = (R(30) + 5112); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].u = ctx->f[3].u & ~0x8000000000000000ull;
    ctx->f[1].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80053A3C; }
    { uint32_t ea_ = (R(30) + 5108); stfs(base, ea_, ctx->f[31].d); }
L_80053A3C:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5120); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 5112); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053A64;
L_80053A50:;
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(30) + 5120); stfs(base, ea_, ctx->f[28].d); }
    { uint32_t ea_ = (R(30) + 5108); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(30) + 5112); stfs(base, ea_, ctx->f[30].d); }
    st8(base, (R(30) + 5124), R(0));
L_80053A64:;
    R(0) = lr;
}

/* daPlBase_c::calcCcPlayerRev - Applies the accumulated player push-apart: clamped x shift (+-3), and slows/stops speed on head-on contact
 * (fn_80053AD0, 432 bytes) */
static void pb_calcCcPlayerRev_53ad0(GM_CTX) {
    GM_FN(0x80053AD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 5124));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053C5C; }
    { uint32_t ea_ = (R(3) + 5120); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(4) = (0 + 44);
    GM_CALLV(0x80053B0Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053B20; }
    R(0) = ld32(base, (R(30) + 5128));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053B24; }
L_80053B20:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80053B24:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 4);
    GM_CALLV(0x80053B30u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053B48; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80053B48; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80053B48:;
    { uint32_t ea_ = (R(30) + 5112); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 5112); stfs(base, ea_, ctx->f[0].d); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80053C5C; }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[31].d);
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053B74; }
    ctx->f[3].u = ctx->f[0].u;
    goto L_80053B84;
L_80053B74:;
    { uint32_t ea_ = (R(2) + -30628); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80053B84; }
    ctx->f[3].u = ctx->f[0].u;
L_80053B84:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80053C5C; }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[3].d); }
    R(3) = R(30) |R(30);
    R(4) = (0 + 4);
    GM_CALLV(0x80053BACu, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053BC8; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 95);
    GM_CALLV(0x80053BC0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053BD0; }
L_80053BC8:;
    R(3) = (0 + 0);
    goto L_80053C60;
L_80053BD0:;
    { uint32_t ea_ = (R(30) + 5108); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80053C20; }
    ctx->f[1].u = ctx->f[3].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30644); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    ctx->f[2].d = frsp(ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053C20; }
    { uint32_t ea_ = (R(2) + -30392); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053C60;
L_80053C20:;
    { uint32_t ea_ = (R(30) + 5108); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[1].d);
    ctx->f[1].d = frsp(ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053C5C; }
    { uint32_t ea_ = (R(2) + -30692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053C5C; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053C60;
L_80053C5C:;
    R(3) = (0 + 0);
L_80053C60:;
    R(0) = lr;
}

/* daPlBase_c::isEnableStampPlayerJump - True if falling onto another player's collider from above (not hip attack, other not lifting/in demo)
 * (fn_80053C80, 352 bytes) */
static void pb_isEnableStampPlayerJump_53c80(GM_CTX) {
    GM_FN(0x80053C80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(5) |R(5);
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(31) = ld32(base, (R(5) + 4));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80053CC8; }
    R(3) = (0 + 0);
    goto L_80053DB8;
L_80053CC8:;
    { uint32_t ea_ = (R(3) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80053CE4; }
    R(3) = (0 + 0);
    goto L_80053DB8;
L_80053CE4:;
    R(4) = (0 + 28);
    GM_CALLV(0x80053CECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053D08; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 31);
    GM_CALLV(0x80053D00u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053D10; }
L_80053D08:;
    R(3) = (0 + 0);
    goto L_80053DB8;
L_80053D10:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 972));
    ctx->ctr = R(12);
    GM_CALLV(0x80053D24u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053D38; }
    R(0) = ld32(base, (R(31) + 932));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053D40; }
L_80053D38:;
    R(3) = (0 + 0);
    goto L_80053DB8;
L_80053D40:;
    R(3) = R(28) |R(28);
    R(4) = (0 + 4);
    GM_CALLV(0x80053D4Cu, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053D68; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80053D60u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053D70; }
L_80053D68:;
    R(3) = (0 + 0);
    goto L_80053DB8;
L_80053D70:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80053D78u, 0x8008C4D0u, 0);
    { uint32_t ea_ = (R(2) + -30724); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
    GM_CALLV(0x80053D88u, 0x8008C510u, 0);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80053D9C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80053D98u, 0x8008C510u, 0);
    ctx->f[31].u = ctx->f[1].u;
L_80053D9C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80053DA4u, 0x8008C4F0u, 0);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80053DB4; }
    R(3) = (0 + 1);
    goto L_80053DB8;
L_80053DB4:;
    R(3) = (0 + 0);
L_80053DB8:;
    R(0) = lr;
}

/* daPlBase_c::setStampPlayerJump - Bounce off another player's head: rumble, higher jump with A (or mini jump), y offset; in water small hop
 * (fn_80053E60, 292 bytes) */
static void pb_setStampPlayerJump_53e60(GM_CTX) {
    GM_FN(0x80053E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    ctx->f[30].u = ctx->f[1].u;
    R(31) = R(4) |R(4);
    R(4) = (0 + 58);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80053E98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053F54; }
    { uint32_t ea_ = (R(2) + -30388); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80053EACu, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053EB8; }
    { uint32_t ea_ = (R(2) + -30620); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80053EB8:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053F1C; }
    R(0) = ld8(base, (R(30) + 909));
    R(5) = (0 + 7);
    R(3) = ld32(base, (R(13) + -22136));
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_CALLV(0x80053EDCu, 0x800D8BB0u, 0);
    R(3) = (R(30) + 3748);
    GM_CALLV(0x80053EE4u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80053EF0; }
    { uint32_t ea_ = (R(2) + -30384); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80053EF0:;
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80053F18u, ctx->ctr, 0);
    goto L_80053F44;
L_80053F1C:;
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80053F44u, ctx->ctr, 0);
L_80053F44:;
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
    goto L_80053F5C;
L_80053F54:;
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80053F5C:;
    R(0) = lr;
}

/* daPlBase_c::calcReductionScale - Advances the squish (stamped-on) state: init, boyon reduction, then chases scale keyframes back to normal
 * (fn_800540F0, 196 bytes) */
static void pb_calcReductionScale_540f0(GM_CTX) {
    GM_FN(0x800540F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 916));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80054124; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80054130; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80054144; }
    goto L_800541A0;
L_80054124:;
    R(0) = (0 + 2);
    st32(base, (R(3) + 916), R(0));
    goto L_800541A0;
L_80054130:;
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 276));
    ctx->ctr = R(12);
    GM_CALLV(0x80054140u, ctx->ctr, 0);
    goto L_800541A0;
L_80054144:;
    R(4) = ld32(base, (R(3) + 920));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005418C; }
    R(0) = (R(4) + -1);
    R(5) = (0 + 0x802F0000u);
    R(4) = (0 + 0x802F0000u);
    R(3) = (R(3) + 924);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (R(5) + -5280);
    R(4) = (R(4) + -5264);
    { uint32_t ea_ = (R(5) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80054178u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005418C; }
    R(3) = ld32(base, (R(31) + 920));
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 920), R(0));
L_8005418C:;
    R(0) = ld32(base, (R(31) + 920));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800541A0; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 916), R(0));
L_800541A0:;
    R(0) = lr;
}

/* daPlBase_c::bgCheck - Per-frame background check: clear info, side view limits, checkBgCross(+Sub), water, damage bg, postBgCross
 * (fn_800543E0, 252 bytes) */
static void pb_bgCheck_543e0(GM_CTX) {
    GM_FN(0x800543E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(4) = (0 + 135);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80054404u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 134);
    GM_CALLV(0x80054410u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 44);
    GM_CALLV(0x8005441Cu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 93);
    GM_CALLV(0x80054428u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005443C; }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 4384); stfs(base, ea_, ctx->f[0].d); }
L_8005443C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80054444u, 0x80054370u, 0);
    R(3) = (R(30) + 4404);
    GM_CALLV(0x8005444Cu, 0x80052ED0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8005445C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8005445Cu, 0x80055810u, 0);
L_8005445C:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 126);
    GM_CALLV(0x80054468u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8005448C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80054478u, 0x800544F0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 252));
    ctx->ctr = R(12);
    GM_CALLV(0x8005448Cu, ctx->ctr, 0);
L_8005448C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80054494u, 0x80055330u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 126);
    GM_CALLV(0x800544A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800544B0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x800544B0u, 0x80055530u, 0);
L_800544B0:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 256));
    ctx->ctr = R(12);
    GM_CALLV(0x800544C4u, ctx->ctr, 0);
    R(0) = lr;
}

/* daPlBase_c::checkBgCross - Main collision with the background: mini wall fix, checkBgPlr, sets head/foot/wall/slope/lift/ground BgCross flags
 * (fn_800544F0, 2540 bytes) */
static void pb_checkBgCross_544f0(GM_CTX) {
    GM_FN(0x800544F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80054614; }
    R(0) = ld32(base, (R(3) + 4316));
    R(0) = R(0) & 0x60u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054614; }
    { uint32_t ea_ = (R(3) + 184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30732); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80054544; }
    { uint32_t ea_ = (R(2) + -30680); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80054544:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 240));
    ctx->ctr = R(12);
    GM_CALLV(0x80054558u, ctx->ctr, 0);
    R(6) = ld32(base, (R(3) + 4));
    R(0) = (0 + 0x43300000u);
    R(5) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 492);
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 64);
    R(5) = R(6) + R(5);
    st32(base, (f + 80), R(0));
    R(0) = R(5) ^ 0x80000000u;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[31].d);
    st32(base, (f + 84), R(0));
    R(5) = (f + 52);
    { uint32_t ea_ = (R(2) + -30664); ctx->f[3].u = ld64(base, ea_); }
    R(6) = (f + 24);
    { uint32_t ea_ = (f + 80); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(29) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d - ctx->f[3].d);
    { uint32_t ea_ = (R(2) + -30672); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (R(2) + -30652); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 188); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d / ctx->f[4].d);
    { uint32_t ea_ = (R(29) + 192); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[6].d); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[4].d);
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x800545ECu, 0x80072440u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054614; }
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80054614; }
    { uint32_t ea_ = (R(2) + -30688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[0].d); }
L_80054614:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 128);
    GM_CALLV(0x80054620u, 0x80056C70u, 0);
    R(4) = R(29) |R(29);
    R(3) = (R(29) + 492);
    GM_CALLV(0x8005462Cu, 0x80071210u, 0);
    R(31) = R(3) |R(3);
    R(3) = R(29) |R(29);
    R(4) = (0 + 128);
    GM_CALLV(0x8005463Cu, 0x80056CB0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 127);
    GM_CALLV(0x80054648u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80054EB8; }
    R(0) = R(31) & 0x3C000000u;
    CR0(ctx, R(0));
    R(5) = (int16_t)ld16(base, (R(29) + 4392));
    R(4) = (int16_t)ld16(base, (R(29) + 4396));
    R(3) = (0 + 0);
    R(0) = ld32(base, (R(29) + 636));
    st16(base, (R(29) + 4394), R(5));
    st16(base, (R(29) + 4398), R(4));
    st16(base, (R(29) + 4396), R(3));
    st16(base, (R(29) + 4392), R(3));
    st32(base, (R(29) + 4364), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005475C; }
    R(0) = R(31) & 0x4000000u;
    CR0(ctx, R(0));
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x2u;
    st32(base, (R(29) + 4308), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005469C; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x800000u;
    st32(base, (R(29) + 4312), R(0));
L_8005469C:;
    R(0) = R(31) & 0x40000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800546B0; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x80000000u;
    st32(base, (R(29) + 4312), R(0));
L_800546B0:;
    R(0) = R(31) & 0x80000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800546C4; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x200000u;
    st32(base, (R(29) + 4312), R(0));
L_800546C4:;
    R(3) = (R(29) + 492);
    GM_CALLV(0x800546CCu, 0x80070730u, 0);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_800546E4; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x4u;
    st32(base, (R(29) + 4312), R(0));
L_800546E4:;
    R(0) = R(31) & 0x20000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005475C; }
    R(3) = ld32(base, (R(29) + 688));
    R(0) = ld32(base, (R(29) + 4312));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    R(0) = R(0) | 0x1000000u;
    st32(base, (R(29) + 4312), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054710; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8005471C; }
    goto L_80054724;
L_80054710:;
    R(0) = R(0) | 0x4000000u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054724;
L_8005471C:;
    R(0) = R(0) | 0x2000000u;
    st32(base, (R(29) + 4312), R(0));
L_80054724:;
    R(3) = ld32(base, (R(29) + 584));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005475C; }
    R(3) = ld32(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005475C; }
    R(0) = ld16(base, (R(3) + 8));
    cr_cmp_u(ctx, 0, R(0), 0x205u);
    if ((CR_BIT(ctx, 2))) { goto L_80054750; }
    cr_cmp_u(ctx, 0, R(0), 0x206u);
    if ((!CR_BIT(ctx, 2))) { goto L_8005475C; }
L_80054750:;
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x8000000u;
    st32(base, (R(29) + 4312), R(0));
L_8005475C:;
    R(30) = R(31) & 0x1FE000u;
    CR0(ctx, R(30));
    if ((CR_BIT(ctx, 2))) { goto L_80054A7C; }
    { uint32_t ea_ = (R(29) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 492);
    GM_CALLV(0x80054770u, 0x80070900u, 0);
    st16(base, (R(29) + 4392), R(3));
    R(3) = (R(29) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x80054780u, 0x800708C0u, 0);
    R(0) = R(31) & 0x4000u;
    CR0(ctx, R(0));
    st16(base, (R(29) + 4396), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80054798; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x80u;
    st32(base, (R(29) + 4312), R(0));
L_80054798:;
    R(0) = R(31) & 0x400000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800547AC; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x40000000u;
    st32(base, (R(29) + 4312), R(0));
L_800547AC:;
    R(0) = R(31) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800547C0; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x400000u;
    st32(base, (R(29) + 4312), R(0));
L_800547C0:;
    R(0) = R(31) & 0x1000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800547D4; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x10u;
    st32(base, (R(29) + 4312), R(0));
L_800547D4:;
    R(0) = (int16_t)ld16(base, (R(29) + 4392));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_800547FC; }
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800547FC; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(3) | 0x2000000u;
    st32(base, (R(29) + 4308), R(0));
    { uint32_t ea_ = (R(29) + 268); stfs(base, ea_, ctx->f[0].d); }
L_800547FC:;
    R(3) = (R(29) + 492);
    GM_CALLV(0x80054804u, 0x80070720u, 0);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8005482C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((CR_BIT(ctx, 2))) { goto L_8005483C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8005484C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8005485C; }
    goto L_80054868;
L_8005482C:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x8000000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054868;
L_8005483C:;
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x8u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054868;
L_8005484C:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x80000000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054868;
L_8005485C:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x40000000u;
    st32(base, (R(29) + 4308), R(0));
L_80054868:;
    { uint32_t ea_ = (R(29) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80054B48; }
    R(0) = R(31) & 0x200000u;
    CR0(ctx, R(0));
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x1u;
    st32(base, (R(29) + 4308), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005489C; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x1u;
    st32(base, (R(29) + 4312), R(0));
L_8005489C:;
    R(0) = R(31) & 0x18000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800548B0; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x2u;
    st32(base, (R(29) + 4312), R(0));
L_800548B0:;
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 188); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_800548D4; }
    R(4) = ld32(base, (R(29) + 4312));
    R(0) = R(4) & 0x80u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800548D4; }
    R(0) = R(4) | 0x20u;
    st32(base, (R(29) + 4312), R(0));
L_800548D4:;
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    if ((CR_BIT(ctx, 1))) { goto L_80054A3C; }
    R(3) = (0 + 0x80310000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + -31608);
    R(3) = ld32(base, (R(3) + R(0)));
    ctx->ctr = R(3);
    { switch (ctx->ctr) { case 0x800548F8u: goto L_800548F8; case 0x80054910u: goto L_80054910; case 0x80054940u: goto L_80054940; case 0x80054958u: goto L_80054958; case 0x80054964u: goto L_80054964; case 0x80054994u: goto L_80054994; case 0x80054A28u: goto L_80054A28; case 0x80054A34u: goto L_80054A34; case 0x80054A3Cu: goto L_80054A3C; default: rt_fatal("800544F0: jump table target %08X", ctx->ctr); return; } }
L_800548F8:;
    R(0) = ld32(base, (R(29) + 4308));
    R(3) = (0 + 1);
    st32(base, (R(29) + 4380), R(3));
    R(0) = R(0) | 0x400000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054A3C;
L_80054910:;
    R(0) = ld32(base, (R(29) + 4312));
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    R(0) = R(3) | 0x4000000u;
    st32(base, (R(29) + 4308), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054934; }
    R(0) = (0 + 7);
    st32(base, (R(29) + 4380), R(0));
    goto L_80054A3C;
L_80054934:;
    R(0) = (0 + 2);
    st32(base, (R(29) + 4380), R(0));
    goto L_80054A3C;
L_80054940:;
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = (0 + 9);
    st32(base, (R(29) + 4380), R(0));
    R(0) = R(3) | 0x4000000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054A3C;
L_80054958:;
    R(0) = (0 + 4);
    st32(base, (R(29) + 4380), R(0));
    goto L_80054A3C;
L_80054964:;
    R(0) = R(31) & 0x2000000u;
    CR0(ctx, R(0));
    R(0) = (0 + 3);
    st32(base, (R(29) + 4380), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054984; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x1000000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054A3C;
L_80054984:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x800000u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054A3C;
L_80054994:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 60);
    GM_CALLV(0x800549A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054A18; }
    { uint32_t ea_ = (R(2) + -30676); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 40);
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 20);
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(7) = (0 + 8);
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[3].d); }
    R(5) = ld8(base, (R(29) + 911));
    R(6) = ld8(base, (R(29) + 4149));
    GM_CALLV(0x800549E0u, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054A3C; }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30488); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80054A3C; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x100u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054A3C;
L_80054A18:;
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x100u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054A3C;
L_80054A28:;
    R(0) = (0 + 6);
    st32(base, (R(29) + 4380), R(0));
    goto L_80054A3C;
L_80054A34:;
    R(0) = (0 + 10);
    st32(base, (R(29) + 4380), R(0));
L_80054A3C:;
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054B48; }
    R(0) = R(31) & 0x40000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054A58; }
    R(0) = (0 + 8);
    st32(base, (R(29) + 4380), R(0));
L_80054A58:;
    R(0) = R(31) & 0x80000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054A68; }
    R(0) = (0 + 11);
    st32(base, (R(29) + 4380), R(0));
L_80054A68:;
    R(0) = R(31) & 0x100000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054B48; }
    R(0) = (0 + 12);
    st32(base, (R(29) + 4380), R(0));
    goto L_80054B48;
L_80054A7C:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 88);
    GM_CALLV(0x80054A88u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054AAC; }
    R(0) = ld32(base, (R(29) + 4308));
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(29) + 4448); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(0) | 0x1u;
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(29) + 4392), R(3));
    st32(base, (R(29) + 4308), R(0));
L_80054AAC:;
    { uint32_t ea_ = (R(29) + 4144); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 28);
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (f + 12);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[2].d);
    { uint32_t ea_ = (R(29) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(8) = (0 + 8);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    R(6) = ld8(base, (R(29) + 911));
    R(7) = ld8(base, (R(29) + 4149));
    GM_CALLV(0x80054AF0u, 0x800757E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054B48; }
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80054B48; }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80054B48; }
    R(0) = ld32(base, (f + 12));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80054B34; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x400u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054B40;
L_80054B34:;
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x200u;
    st32(base, (R(29) + 4312), R(0));
L_80054B40:;
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 4444); stfs(base, ea_, ctx->f[0].d); }
L_80054B48:;
    { uint32_t ea_ = (R(29) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80054B98; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 20);
    GM_CALLV(0x80054B64u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80054B80; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 78);
    GM_CALLV(0x80054B78u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054B98; }
L_80054B80:;
    R(0) = ld32(base, (R(29) + 4312));
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x42u;
    st32(base, (R(29) + 4312), R(0));
    R(0) = R(3) | 0x1u;
    st32(base, (R(29) + 4308), R(0));
L_80054B98:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054BB0; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x40u;
    st32(base, (R(29) + 4312), R(0));
    goto L_80054BF0;
L_80054BB0:;
    R(5) = ld8(base, (R(29) + 911));
    R(3) = (R(29) + 172);
    R(6) = ld8(base, (R(29) + 4149));
    R(4) = (f + 8);
    GM_CALLV(0x80054BC4u, 0x80075800u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054BF0; }
    { uint32_t ea_ = (R(29) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30724); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80054BF0; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x40u;
    st32(base, (R(29) + 4312), R(0));
L_80054BF0:;
    R(0) = R(31) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054C04; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) | 0x20000000u;
    st32(base, (R(29) + 4312), R(0));
L_80054C04:;
    R(0) = R(31) & 0x8u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054C20; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 26);
    GM_CALLV(0x80054C18u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054C2C; }
L_80054C20:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x20u;
    st32(base, (R(29) + 4308), R(0));
L_80054C2C:;
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054C48; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 27);
    GM_CALLV(0x80054C40u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054C54; }
L_80054C48:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x40u;
    st32(base, (R(29) + 4308), R(0));
L_80054C54:;
    R(4) = ld32(base, (R(29) + 4308));
    R(0) = R(4) & 0x60u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054CC4; }
    { uint32_t ea_ = (R(29) + 232); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (int16_t)ld16(base, (R(29) + 692));
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    st16(base, (R(29) + 4400), R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80054C8C; }
    R(0) = R(4) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054CC4; }
    R(0) = R(4) | 0x4u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054CC4;
L_80054C8C:;
    if ((!CR_BIT(ctx, 1))) { goto L_80054CA4; }
    R(0) = R(4) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054CC4; }
    R(0) = R(4) | 0x4u;
    st32(base, (R(29) + 4308), R(0));
    goto L_80054CC4;
L_80054CA4:;
    R(0) = ld8(base, (R(29) + 840));
    R(3) = (R(2) + -30376);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = ld32(base, (R(3) + R(0)));
    R(0) = R(31) &R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054CC4; }
    R(0) = R(4) | 0x4u;
    st32(base, (R(29) + 4308), R(0));
L_80054CC4:;
    R(0) = R(31) & 0xC0u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054D80; }
    R(3) = ld32(base, (R(29) + 588));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054D18; }
    R(0) = ld32(base, (R(3) + 208));
    R(0) = R(0) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054CF0; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x800u;
    st32(base, (R(29) + 4308), R(0));
L_80054CF0:;
    R(0) = ld32(base, (R(3) + 200));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80054D18; }
    R(3) = ld32(base, (R(3) + 188));
    R(0) = (int16_t)ld16(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054D18; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x800u;
    st32(base, (R(29) + 4308), R(0));
L_80054D18:;
    R(0) = R(31) & 0x80u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054D4C; }
    R(0) = ld32(base, (R(29) + 4308));
    R(3) = R(29) |R(29);
    R(4) = (0 + 1);
    R(0) = R(0) | 0x80u;
    st32(base, (R(29) + 4308), R(0));
    GM_CALLV(0x80054D38u, 0x80054EF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054D4C; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x200u;
    st32(base, (R(29) + 4308), R(0));
L_80054D4C:;
    R(0) = R(31) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054D80; }
    R(0) = ld32(base, (R(29) + 4308));
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(0) = R(0) | 0x100u;
    st32(base, (R(29) + 4308), R(0));
    GM_CALLV(0x80054D6Cu, 0x80054EF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80054D80; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x400u;
    st32(base, (R(29) + 4308), R(0));
L_80054D80:;
    R(0) = R(31) & 0x2Au;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054D94; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x8u;
    st32(base, (R(29) + 4308), R(0));
L_80054D94:;
    R(0) = R(31) & 0x15u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054DA8; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x10u;
    st32(base, (R(29) + 4308), R(0));
L_80054DA8:;
    R(0) = R(31) & 0x800u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054DBC; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x1000u;
    st32(base, (R(29) + 4308), R(0));
L_80054DBC:;
    R(0) = R(31) & 0x1000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054DD0; }
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) | 0x2000u;
    st32(base, (R(29) + 4308), R(0));
L_80054DD0:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x8000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054DE4; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80054DE4u, 0x800556F0u, 0);
L_80054DE4:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054E10; }
    { uint32_t ea_ = (R(29) + 4184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80054E04; }
    { uint32_t ea_ = (R(29) + 4184); stfs(base, ea_, ctx->f[0].d); }
L_80054E04:;
    { uint32_t ea_ = (R(29) + 4184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 4188); stfs(base, ea_, ctx->f[0].d); }
    goto L_80054E18;
L_80054E10:;
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 4184); stfs(base, ea_, ctx->f[0].d); }
L_80054E18:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054E48; }
    R(3) = ld32(base, (R(29) + 4312));
    R(0) = R(3) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054E48; }
    R(0) = R(3) & 0x80000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054E48; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 10);
    GM_CALLV(0x80054E48u, 0x80056370u, 0);
L_80054E48:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054E70; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054E70; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 9);
    GM_CALLV(0x80054E70u, 0x80056370u, 0);
L_80054E70:;
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = R(3) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054E94; }
    R(0) = R(3) & 0x80u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054E94; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 12);
    GM_CALLV(0x80054E94u, 0x80056370u, 0);
L_80054E94:;
    R(3) = ld32(base, (R(29) + 4308));
    R(0) = R(3) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80054EB8; }
    R(0) = R(3) & 0x100u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80054EB8; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 11);
    GM_CALLV(0x80054EB8u, 0x80056370u, 0);
L_80054EB8:;
    R(0) = lr;
}

/* daPlBase_c::postBgCross - After bg check: head-bump sounds and stop, ground speed.y (belts, sink sand, slopes), slope head push, lift fling
 * (fn_80054F80, 820 bytes) */
static void pb_postBgCross_54f80(GM_CTX) {
    GM_FN(0x80054F80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055088; }
    { uint32_t ea_ = (R(3) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 1))) { goto L_80054FC0; }
    R(4) = (0 + 78);
    GM_CALLV(0x80054FB8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055060; }
L_80054FC0:;
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055060; }
    R(3) = ld32(base, (R(31) + 4312));
    R(0) = R(3) & 0x2000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055060; }
    R(0) = R(3) & 0x80000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055060; }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055060; }
    R(0) = ld32(base, (R(31) + 4240));
    R(5) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80054FFC; }
    R(5) = (0 + 1);
L_80054FFC:;
    R(0) = R(3) & 0x200000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055018; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 627);
    R(6) = (0 + 0);
    GM_CALLV(0x80055014u, 0x80057EE0u, 0);
    goto L_80055060;
L_80055018:;
    R(0) = R(3) & 0x1000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055050; }
    R(0) = R(3) & 0x4000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8005503C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 626);
    R(6) = (0 + 0);
    GM_CALLV(0x80055038u, 0x80057EE0u, 0);
    goto L_80055060;
L_8005503C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 641);
    R(6) = (0 + 0);
    GM_CALLV(0x8005504Cu, 0x80057EE0u, 0);
    goto L_80055060;
L_80055050:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 626);
    R(6) = (0 + 0);
    GM_CALLV(0x80055060u, 0x80057EE0u, 0);
L_80055060:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055088; }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    R(4) = (0 + 191);
    st32(base, (R(31) + 4204), R(0));
    GM_CALLV(0x80055088u, 0x80056C70u, 0);
L_80055088:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800551FC; }
    R(0) = R(3) & 0xC0000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800550B4; }
    { uint32_t ea_ = (R(31) + 524); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 528); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 532); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4292); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 4296); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 4300); stfs(base, ea_, ctx->f[0].d); }
L_800550B4:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800550CC; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800550D8; }
L_800550CC:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_80055150;
L_800550D8:;
    R(0) = R(3) & 0x8000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055118; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 260));
    ctx->ctr = R(12);
    GM_CALLV(0x800550FCu, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 528); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 4292); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4296); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 4300); stfs(base, ea_, ctx->f[0].d); }
    goto L_80055150;
L_80055118:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055120u, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8005513C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 48);
    GM_CALLV(0x80055134u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055148; }
L_8005513C:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_80055150;
L_80055148:;
    { uint32_t ea_ = (R(2) + -30632); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80055150:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 95);
    GM_CALLV(0x8005515Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005516C; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_8005516C:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x8000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055188; }
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055188; }
    R(0) = (0 + 5);
    st32(base, (R(31) + 4380), R(0));
L_80055188:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800551FC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800551FC; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x800551A8u, 0x80070760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800551FC; }
    R(4) = ld8(base, (R(31) + 840));
    R(3) = (R(31) + 492);
    GM_CALLV(0x800551BCu, 0x80070820u, 0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_800551FC; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800551E0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 27);
    GM_CALLV(0x800551DCu, 0x80056C70u, 0);
    goto L_800551EC;
L_800551E0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 26);
    GM_CALLV(0x800551ECu, 0x80056C70u, 0);
L_800551EC:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_800551FC:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800552A0; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800552A0; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800552A0; }
    R(0) = ld32(base, (R(31) + 4320));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800552A0; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[0].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30368); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5320); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[3].d = frsp(ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_800552A0; }
    { uint32_t ea_ = (R(31) + 784); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_800552A0; }
    ctx->f[0].u = ctx->f[3].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 5320); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[2].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055294; }
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055294; }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055290; }
    ctx->f[3].u = ctx->f[0].u;
    goto L_80055294;
L_80055290:;
    { uint32_t ea_ = (R(2) + -30680); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
L_80055294:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_800552A0:;
    R(0) = lr;
}

/* daPlBase_c::checkWater - Water check at feet/body: water touch/shallow/submerged/bubble flags, depth, lava/poison type
 * (fn_80055330, 512 bytes) */
static void pb_checkWater_55330(GM_CTX) {
    GM_FN(0x80055330); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    R(4) = (R(31) + 4408);
    { uint32_t ea_ = (R(3) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(3) + 4426), R(0));
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4412); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = ld32(base, (R(13) + -22704));
    R(5) = (R(5) + 0x90000u);
    { uint32_t ea_ = (R(5) + -400); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4408); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld8(base, (R(3) + 911));
    GM_CALLV(0x8005537Cu, 0x80075270u, 0);
    R(30) = R(3) & 0xFFu;
    CR0(ctx, R(30));
    if ((CR_BIT(ctx, 2))) { goto L_800553B4; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_800553B4; }
    R(0) = ld32(base, (R(31) + 4308));
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    R(0) = R(0) | 0x8000u;
    st32(base, (R(31) + 4308), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800553B4; }
    R(0) = R(0) | 0x40000u;
    st32(base, (R(31) + 4308), R(0));
L_800553B4:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800553C4; }
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_800553FC; }
L_800553C4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x800553CCu, 0x800552D0u, 0);
    ctx->f[2].u = ctx->f[1].u;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld8(base, (R(31) + 911));
    R(4) = (R(31) + 4408);
    GM_CALLV(0x800553E0u, 0x80075270u, 0);
    R(30) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(30), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80055518; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) | 0x4000u;
    R(0) = R(0) | 0x10000u;
    st32(base, (R(31) + 4308), R(0));
L_800553FC:;
    R(0) = (R(30) + -3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_80055500; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8005541C; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8005545C; }
    goto L_80055518;
L_8005541C:;
    R(0) = ld32(base, (R(31) + 4308));
    R(3) = (f + 16);
    R(0) = R(0) | 0x40000u;
    st32(base, (R(31) + 4308), R(0));
    GM_CALLV(0x80055430u, 0x80075750u, 0);
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 8);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4428); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4432); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 4436); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80055450u, 0x80075780u, 0);
    R(0) = (int16_t)ld16(base, (f + 8));
    st16(base, (R(31) + 4440), R(0));
    goto L_80055518;
L_8005545C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055464u, 0x800552D0u, 0);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80055480; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) | 0x4000u;
    st32(base, (R(31) + 4308), R(0));
L_80055480:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 236));
    ctx->ctr = R(12);
    GM_CALLV(0x80055494u, ctx->ctr, 0);
    R(3) = ld32(base, (R(3) + 12));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 24), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -30664); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 28), R(0));
    { uint32_t ea_ = (R(2) + -30672); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_800554E0; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) | 0x10000u;
    st32(base, (R(31) + 4308), R(0));
L_800554E0:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld8(base, (R(31) + 911));
    R(4) = ld8(base, (R(31) + 4149));
    GM_CALLV(0x800554F8u, 0x80076530u, 0);
    st32(base, (R(31) + 4416), R(3));
    goto L_80055518;
L_80055500:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 126);
    GM_CALLV(0x8005550Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055518; }
    st8(base, (R(31) + 4426), R(30));
L_80055518:;
    R(0) = lr;
}

/* daPlBase_c::checkDamageBg - Reads background damage (spikes etc.) from mBc, overridden by lava/poison water; skipped in most demos
 * (fn_80055530, 232 bytes) */
static void pb_checkDamageBg_55530(GM_CTX) {
    GM_FN(0x80055530); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 4);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8005554Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055604; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80055560u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055604; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80055574u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055604; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 111);
    GM_CALLV(0x80055588u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055594; }
    goto L_80055604;
L_80055594:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8005559Cu, 0x8004DDE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800555B8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 5);
    GM_CALLV(0x800555B0u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055604; }
L_800555B8:;
    R(4) = ld8(base, (R(31) + 4426));
    R(3) = ld8(base, (R(31) + 716));
    R(0) = ld8(base, (R(31) + 717));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    st8(base, (R(31) + 4424), R(3));
    st8(base, (R(31) + 4425), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800555E0; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if ((CR_BIT(ctx, 2))) { goto L_800555F4; }
    goto L_80055604;
L_800555E0:;
    R(3) = (0 + 1);
    R(0) = (0 + 7);
    st8(base, (R(31) + 4424), R(3));
    st8(base, (R(31) + 4425), R(0));
    goto L_80055604;
L_800555F4:;
    R(3) = (0 + 1);
    R(0) = (0 + 8);
    st8(base, (R(31) + 4424), R(3));
    st8(base, (R(31) + 4425), R(0));
L_80055604:;
    R(0) = lr;
}

/* daPlBase_c::setBgDamage - Applies pending background damage (bg/lava/poison/squish) through setDamage2
 * (fn_80055620, 208 bytes) */
static void pb_setBgDamage_55620(GM_CTX) {
    GM_FN(0x80055620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 4424));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800556D4; }
    R(4) = ld8(base, (R(3) + 4425));
    R(0) = (0 + 0);
    st8(base, (R(3) + 4424), R(0));
    R(31) = (0 + 1);
    R(0) = (int8_t)R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((CR_BIT(ctx, 2))) { goto L_80055674; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if ((CR_BIT(ctx, 2))) { goto L_8005567C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
    if ((CR_BIT(ctx, 2))) { goto L_80055684; }
    goto L_80055688;
L_80055674:;
    R(31) = (0 + 7);
    goto L_80055688;
L_8005567C:;
    R(31) = (0 + 10);
    goto L_80055688;
L_80055684:;
    R(31) = (0 + 11);
L_80055688:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_800556B4; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1008));
    ctx->ctr = R(12);
    GM_CALLV(0x800556A4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800556B4; }
    R(3) = (0 + 0);
    goto L_800556D8;
L_800556B4:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1104));
    ctx->ctr = R(12);
    GM_CALLV(0x800556D0u, ctx->ctr, 0);
    goto L_800556D8;
L_800556D4:;
    R(3) = (0 + 0);
L_800556D8:;
    R(0) = lr;
}

/* daPlBase_c::revSideLimitCommon - Snaps x to a side limit, adjusting y along the slope angle; true if moved
 * (fn_80055900, 252 bytes) */
static void pb_revSideLimitCommon_55900(GM_CTX) {
    GM_FN(0x80055900); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    ctx->f[30].u = ctx->f[1].u;
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_800559D0; }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    R(31) = (0 + 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8005594C; }
    R(31) = (0 + 1);
L_8005594C:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 126);
    GM_CALLV(0x80055958u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800559C4; }
    R(4) = R(31) |R(31);
    R(3) = (R(30) + 492);
    GM_CALLV(0x8005596Cu, 0x80070920u, 0);
    R(31) = R(3) & 0xFFFFu;
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_800559C4; }
    st16(base, (f + 10), R(31));
    R(3) = (f + 10);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8005598Cu, 0x80237BD0u, 0);
    st16(base, (f + 8), R(31));
    R(3) = (f + 8);
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x800559A8u, 0x80237C40u, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d / ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
L_800559C4:;
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[30].d); }
    R(3) = (0 + 1);
    goto L_800559D4;
L_800559D0:;
    R(3) = (0 + 0);
L_800559D4:;
    R(0) = lr;
}

/* daPlBase_c::checkDispSideLemit - Keeps the player inside the screen's left/right edges (with wall-squeeze tolerance) in non-loop stages
 * (fn_80055AE0, 532 bytes) */
static void pb_checkDispSideLemit_55ae0(GM_CTX) {
    GM_FN(0x80055AE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 184);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80055AFCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055B18; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 129);
    GM_CALLV(0x80055B10u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055B20; }
L_80055B18:;
    R(3) = (0 + 0);
    goto L_80055CE0;
L_80055B20:;
    R(0) = ld32(base, (R(13) + -21624));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80055B34; }
    R(3) = (0 + 0);
    goto L_80055CE0;
L_80055B34:;
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80055B40u, 0x80082240u, 0);
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(31) + 1004); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[2].d);
    R(0) = ld8(base, (R(31) + 5133));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d + ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_80055B78; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80055BC0; }
    goto L_80055C1C;
L_80055B78:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055C1C; }
    R(3) = ld32(base, (R(31) + 4316));
    R(0) = R(3) & 0x400u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055B98; }
    R(0) = R(3) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055BAC; }
L_80055B98:;
    ctx->f[1].u = ctx->f[3].u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055BA4u, 0x80055A00u, 0);
    R(3) = (0 + 1);
    goto L_80055CE0;
L_80055BAC:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    R(0) = (0 + 1);
    st8(base, (R(31) + 5133), R(0));
    { uint32_t ea_ = (R(31) + 5140); stfs(base, ea_, ctx->f[0].d); }
    goto L_80055C1C;
L_80055BC0:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055BD4; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 5133), R(0));
L_80055BD4:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5140); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 0))) { goto L_80055BF4; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055BF8; }
L_80055BF4:;
    { uint32_t ea_ = (R(31) + 5140); stfs(base, ea_, ctx->f[1].d); }
L_80055BF8:;
    { uint32_t ea_ = (R(31) + 5140); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055C1C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055C14u, 0x80055A00u, 0);
    R(3) = (0 + 1);
    goto L_80055CE0;
L_80055C1C:;
    R(0) = ld8(base, (R(31) + 5132));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055C34; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80055C80; }
    goto L_80055CDC;
L_80055C34:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[4].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055CDC; }
    R(3) = ld32(base, (R(31) + 4316));
    R(0) = R(3) & 0x200u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055C54; }
    R(0) = R(3) & 0x20u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80055C68; }
L_80055C54:;
    ctx->f[1].u = ctx->f[4].u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055C60u, 0x80055A70u, 0);
    R(3) = (0 + 1);
    goto L_80055CE0;
L_80055C68:;
    { uint32_t ea_ = (R(31) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    st8(base, (R(31) + 5132), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(31) + 5136); stfs(base, ea_, ctx->f[0].d); }
    goto L_80055CDC;
L_80055C80:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[4].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055C94; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 5132), R(0));
L_80055C94:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 1))) { goto L_80055CB4; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80055CB8; }
L_80055CB4:;
    { uint32_t ea_ = (R(31) + 5136); stfs(base, ea_, ctx->f[1].d); }
L_80055CB8:;
    { uint32_t ea_ = (R(31) + 5136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055CDC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055CD4u, 0x80055A70u, 0);
    R(3) = (0 + 1);
    goto L_80055CE0;
L_80055CDC:;
    R(3) = (0 + 0);
L_80055CE0:;
    R(0) = lr;
}

/* daPlBase_c::underOverCheck - Below the bottom of the screen (or water level in multi/autoscroll): triggers setFallDownDemo
 * (fn_80055DB0, 296 bytes) */
static void pb_underOverCheck_55db0(GM_CTX) {
    GM_FN(0x80055DB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0);
    R(30) = R(3) |R(3);
    R(4) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(3) + 804); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 96));
    { uint32_t ea_ = (R(4) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (R(4) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 224));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -30404); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 796); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[4].d - ctx->f[1].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d + ctx->f[2].d);
    ctx->ctr = R(12);
    GM_CALLV(0x80055E18u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055E24; }
    R(31) = (0 + 1);
L_80055E24:;
    R(4) = ld32(base, (R(13) + -22704));
    R(3) = (R(4) + 0x90000u);
    R(0) = ld8(base, (R(3) + 198));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055E5C; }
    R(0) = ld8(base, (R(3) + 121));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_80055E58; }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((CR_BIT(ctx, 2))) { goto L_80055E58; }
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 1))) { goto L_80055E5C; }
L_80055E58:;
    R(31) = (0 + 1);
L_80055E5C:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80055E94; }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055EB0; }
    R(3) = (R(4) + 0x90000u);
    { uint32_t ea_ = (R(3) + -400); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055EB0; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 632));
    ctx->ctr = R(12);
    GM_CALLV(0x80055E90u, ctx->ctr, 0);
    goto L_80055EB0;
L_80055E94:;
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80055EB0; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 632));
    ctx->ctr = R(12);
    GM_CALLV(0x80055EB0u, ctx->ctr, 0);
L_80055EB0:;
    R(0) = lr;
}

/* daPlBase_c::checkDispOver - Screen bounds per frame: clamp top, underOverCheck, checkPressBg, setBgDamage, checkDisplayOutDead
 * (fn_80055EF0, 256 bytes) */
static void pb_checkDispOver_55ef0(GM_CTX) {
    GM_FN(0x80055EF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 185);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80055F0Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 186);
    GM_CALLV(0x80055F18u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 182);
    GM_CALLV(0x80055F24u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80055F30u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80055F44u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80055F50; }
    goto L_80055FDC;
L_80055F50:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 126);
    GM_CALLV(0x80055F5Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055FD4; }
    R(3) = ld32(base, (R(13) + -22656));
    R(4) = ld32(base, (R(13) + -21688));
    { uint32_t ea_ = (R(3) + 60); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30348); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(4) + 4620));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055FA4; }
    R(0) = ld8(base, (R(4) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_80055FA4; }
    R(0) = ld8(base, (R(4) + 4622));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80055FA4; }
    { uint32_t ea_ = (R(2) + -30344); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
L_80055FA4:;
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80055FB4; }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[2].d); }
L_80055FB4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055FBCu, 0x80055DB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055FC4u, 0x80056620u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 944), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055FD4u, 0x80055620u, 0);
L_80055FD4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80055FDCu, 0x80055FF0u, 0);
L_80055FDC:;
    R(0) = lr;
}

/* daPlBase_c::checkPressBg - Crush check: squish/bg damage when pressed between blocks up-down or left-right (and W6 castle special)
 * (fn_80056620, 720 bytes) */
static void pb_checkPressBg_56620(GM_CTX) {
    GM_FN(0x80056620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 4308));
    R(0) = R(4) & 0x80000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056648; }
    R(0) = R(4) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80056658; }
L_80056648:;
    R(0) = R(4) & 0x100000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056660; }
    R(0) = R(4) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056660; }
L_80056658:;
    R(3) = (0 + 1);
    goto L_800568DC;
L_80056660:;
    R(4) = ld32(base, (R(13) + -21688));
    R(0) = ld8(base, (R(4) + 4620));
    cr_cmp_u(ctx, 0, R(0), 0x5u);
    if ((!CR_BIT(ctx, 2))) { goto L_800566D4; }
    R(0) = ld8(base, (R(4) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_800566D4; }
    R(0) = ld8(base, (R(4) + 4622));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_800566D4; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30336); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_800566D4; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 11);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x800566B8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800566D4; }
    R(0) = ld32(base, (R(31) + 948));
    R(3) = (0 + 1);
    R(0) = R(0) | 0x8u;
    st32(base, (R(31) + 948), R(0));
    goto L_800568DC;
L_800566D4:;
    R(3) = ld32(base, (R(31) + 944));
    R(0) = R(3) & 0x20Au;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800567C8; }
    R(0) = R(3) & 0x414u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800567C8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800566F0u, 0x800565A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800567C8; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x18u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056760; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 11);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x80056720u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80056760; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056740; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x8u;
    st32(base, (R(31) + 948), R(0));
L_80056740:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056758; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x10u;
    st32(base, (R(31) + 948), R(0));
L_80056758:;
    R(3) = (0 + 1);
    goto L_800568DC;
L_80056760:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x6u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800567C8; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x80056788u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800567C8; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800567A8; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x2u;
    st32(base, (R(31) + 948), R(0));
L_800567A8:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800567C0; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x4u;
    st32(base, (R(31) + 948), R(0));
L_800567C0:;
    R(3) = (0 + 1);
    goto L_800568DC;
L_800567C8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 60);
    GM_CALLV(0x800567D4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800567E4; }
    R(3) = (0 + 0);
    goto L_800568DC;
L_800567E4:;
    R(3) = ld32(base, (R(31) + 944));
    R(0) = R(3) & 0x1140u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800568D8; }
    R(0) = R(3) & 0x8A0u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800568D8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80056800u, 0x800565E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800568D8; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x60u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056870; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 11);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x80056830u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80056870; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056850; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x20u;
    st32(base, (R(31) + 948), R(0));
L_80056850:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056868; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x40u;
    st32(base, (R(31) + 948), R(0));
L_80056868:;
    R(3) = (0 + 1);
    goto L_800568DC;
L_80056870:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x180u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800568D8; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 280));
    ctx->ctr = R(12);
    GM_CALLV(0x80056898u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800568D8; }
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x80u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800568B8; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x80u;
    st32(base, (R(31) + 948), R(0));
L_800568B8:;
    R(0) = ld32(base, (R(31) + 944));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800568D0; }
    R(0) = ld32(base, (R(31) + 948));
    R(0) = R(0) | 0x100u;
    st32(base, (R(31) + 948), R(0));
L_800568D0:;
    R(3) = (0 + 1);
    goto L_800568DC;
L_800568D8:;
    R(3) = (0 + 0);
L_800568DC:;
    R(0) = lr;
}

/* daPlBase_c::calcTimerProc - Ticks all player timers (invulnerability blink, gravity, squish, jump-dai etc.), no-hit player/obj timers
 * (fn_80056D50, 216 bytes) */
static void pb_calcTimerProc_56d50(GM_CTX) {
    GM_FN(0x80056D50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 4212);
    GM_CALLV(0x80056D6Cu, 0x80052ED0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80056DAC; }
    R(0) = ld32(base, (R(31) + 4212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 60);
    if ((!CR_BIT(ctx, 0))) { goto L_80056D98; }
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056DAC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 188);
    GM_CALLV(0x80056D94u, 0x80056C70u, 0);
    goto L_80056DAC;
L_80056D98:;
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80056DAC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 188);
    GM_CALLV(0x80056DACu, 0x80056C70u, 0);
L_80056DAC:;
    R(3) = (R(31) + 4216);
    GM_CALLV(0x80056DB4u, 0x80052ED0u, 0);
    R(3) = (R(31) + 4220);
    GM_CALLV(0x80056DBCu, 0x80052ED0u, 0);
    R(3) = (R(31) + 4204);
    GM_CALLV(0x80056DC4u, 0x80052ED0u, 0);
    R(3) = (R(31) + 1084);
    GM_CALLV(0x80056DCCu, 0x80052ED0u, 0);
    R(3) = (R(31) + 928);
    GM_CALLV(0x80056DD4u, 0x80052ED0u, 0);
    R(3) = (R(31) + 932);
    GM_CALLV(0x80056DDCu, 0x80052ED0u, 0);
    R(3) = (R(31) + 1772);
    GM_CALLV(0x80056DE4u, 0x80052ED0u, 0);
    R(3) = (R(31) + 5128);
    GM_CALLV(0x80056DECu, 0x80052ED0u, 0);
    R(3) = (R(31) + 1128);
    GM_CALLV(0x80056DF4u, 0x80052ED0u, 0);
    R(3) = (R(31) + 1160);
    GM_CALLV(0x80056DFCu, 0x80052ED0u, 0);
    R(3) = (R(31) + 1164);
    GM_CALLV(0x80056E04u, 0x80052ED0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80056E0Cu, 0x800541F0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80056E14u, 0x800542D0u, 0);
    R(0) = lr;
}

/* daPlBase_c::posMoveAnglePlayer - Moves the player by a speed vector rotated along the slope (head slope / wall-slide angle), max 2.5 x
 * (fn_800573F0, 600 bytes) */
static void pb_posMoveAnglePlayer_573f0(GM_CTX) {
    GM_FN(0x800573F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    { uint32_t ea_ = (R(4) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80057458; }
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80057474; }
L_80057458:;
    { uint32_t ea_ = (R(4) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800574A8; }
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800574A8; }
L_80057474:;
    { uint32_t ea_ = (R(4) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30644); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_800574A8; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_800574A0; }
    { uint32_t ea_ = (R(4) + 0); stfs(base, ea_, ctx->f[1].d); }
    goto L_800574A8;
L_800574A0:;
    { uint32_t ea_ = (R(2) + -30324); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 0); stfs(base, ea_, ctx->f[0].d); }
L_800574A8:;
    { uint32_t ea_ = (R(4) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800574C0; }
    R(31) = (0 + 1);
L_800574C0:;
    R(4) = R(31) |R(31);
    R(3) = (R(3) + 492);
    GM_CALLV(0x800574CCu, 0x80070920u, 0);
    R(0) = ld32(base, (R(28) + 4308));
    R(30) = R(3) & 0xFFFFu;
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800574EC; }
    R(4) = R(31) |R(31);
    R(3) = (R(28) + 492);
    GM_CALLV(0x800574E8u, 0x80070980u, 0);
    R(30) = R(3) & 0xFFFFu;
L_800574EC:;
    R(3) = R(28) |R(28);
    R(4) = (0 + 59);
    GM_CALLV(0x800574F8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005752C; }
    { uint32_t ea_ = (R(29) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(28) |R(28);
    { uint32_t ea_ = (R(29) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = R(30) |R(30);
    { uint32_t ea_ = (R(29) + 0); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80057528u, 0x800571C0u, 0);
    goto L_80057600;
L_8005752C:;
    R(3) = R(28) |R(28);
    R(31) = (0 + 0);
    R(4) = (0 + 19);
    GM_CALLV(0x8005753Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057548; }
    R(31) = ld16(base, (R(28) + 4400));
L_80057548:;
    { uint32_t ea_ = (R(29) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 14);
    { uint32_t ea_ = (R(29) + 4); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    st16(base, (f + 14), R(30));
    ctx->f[27].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80057570u, 0x80237C40u, 0);
    st16(base, (f + 12), R(31));
    R(3) = (f + 12);
    ctx->f[28].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8005758Cu, 0x80237BD0u, 0);
    st16(base, (f + 10), R(30));
    R(3) = (f + 10);
    ctx->f[29].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x800575A8u, 0x80237BD0u, 0);
    st16(base, (f + 8), R(31));
    R(3) = (f + 8);
    ctx->f[30].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x800575C4u, 0x80237C40u, 0);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(29) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[27].d * ctx->f[28].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[29].d);
    R(3) = R(28) |R(28);
    ctx->f[1].d = frsp(ctx->f[1].d);
    R(4) = (f + 28);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[27].d * ctx->f[30].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80057600u, 0x8006CD00u, 0);
L_80057600:;
    R(0) = lr;
}

/* daPlBase_c::setZPosition - Sets pos.z by layer (3000 front / -1800 back, minus 32 per player layer) unless a fixed Z is set
 * (fn_800576A0, 180 bytes) */
static void pb_setZPosition_576a0(GM_CTX) {
    GM_FN(0x800576A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 153);
    R(31) = R(3) |R(3);
    GM_CALLV(0x800576BCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80057740; }
    R(0) = ld8(base, (R(31) + 4149));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80057710; }
    R(0) = ld8(base, (R(31) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80057710; }
    R(3) = ld8(base, (R(31) + 4150));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 8), R(0));
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    { uint32_t ea_ = (R(2) + -30664); ctx->f[2].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 12), R(0));
    { uint32_t ea_ = (R(2) + -30456); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 180); stfs(base, ea_, ctx->f[0].d); }
    goto L_80057740;
L_80057710:;
    R(3) = ld8(base, (R(31) + 4150));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 8), R(0));
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    { uint32_t ea_ = (R(2) + -30664); ctx->f[2].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 12), R(0));
    { uint32_t ea_ = (R(2) + -30508); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 180); stfs(base, ea_, ctx->f[0].d); }
L_80057740:;
    R(0) = lr;
}

/* daPlBase_c::setDelayHelpJump - Coyote jump: A pressed just after leaving ground at speed >1.3 still starts a jump
 * (fn_800578D0, 164 bytes) */
static void pb_setDelayHelpJump_578d0(GM_CTX) {
    GM_FN(0x800578D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x800578ECu, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005795C; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30320); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8005795C; }
    R(0) = ld32(base, (R(31) + 4324));
    R(3) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057924; }
    R(3) = (0 + 1);
    goto L_80057934;
L_80057924:;
    R(0) = ld32(base, (R(31) + 4328));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057934; }
    R(3) = (0 + 1);
L_80057934:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005795C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(5) = (0 + 1);
    GM_CALLV(0x8005794Cu, 0x800579C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8005795C; }
    R(3) = (0 + 1);
    goto L_80057960;
L_8005795C:;
    R(3) = (0 + 0);
L_80057960:;
    R(0) = lr;
}

/* daPlBase_c::startJump - Starts a jump (Jump state with jmpInf) on A, or crouch jump under a low roof; not in water/with head blocked
 * (fn_800579C0, 268 bytes) */
static void pb_startJump_579c0(GM_CTX) {
    GM_FN(0x800579C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80057A00; }
    R(4) = (0 + 135);
    GM_CALLV(0x800579F8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057A08; }
L_80057A00:;
    R(3) = (0 + 0);
    goto L_80057AB0;
L_80057A08:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80057A28; }
    R(0) = ld32(base, (R(29) + 4312));
    R(0) = R(0) & 0x8000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80057A28; }
    R(3) = (0 + 0);
    goto L_80057AB0;
L_80057A28:;
    R(3) = ld32(base, (R(29) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 352));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80057A58; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80057A44u, 0x80047EE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057A58; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80057A54u, 0x80047B70u, 0);
    goto L_80057AB0;
L_80057A58:;
    R(3) = (R(29) + 3748);
    GM_CALLV(0x80057A60u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057AAC; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80310000u);
    R(3) = (R(3) + -30288);
    st32(base, (f + 8), R(3));
    R(4) = (0 + 0x80350000u);
    R(5) = (f + 8);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(29) |R(29);
    R(4) = (R(4) + 17052);
    st32(base, (f + 16), R(31));
    st32(base, (f + 20), R(30));
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80057AA4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80057AB0;
L_80057AAC:;
    R(3) = (0 + 0);
L_80057AB0:;
    R(0) = lr;
}

/* daPlBase_c::getAnkleCenterPos - Returns the midpoint between the two ankle joint positions of the model
 * (fn_800582F0, 168 bytes) */
static void pb_getAnkleCenterPos_582f0(GM_CTX) {
    GM_FN(0x800582F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(5) = ld32(base, (R(4) + 3560));
    R(4) = (f + 20);
    R(3) = ld32(base, (R(5) + 4));
    R(5) = (0 + 4);
    GM_CALLV(0x80058320u, 0x800D5790u, 0);
    R(3) = ld32(base, (R(31) + 3560));
    R(4) = (f + 32);
    R(5) = (0 + 7);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x80058334u, 0x800D5790u, 0);
    { uint32_t ea_ = (f + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d * ctx->f[5].d);
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[5].d);
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[2].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
}

/* daPlBase_c::calcHeadAttentionAngle - Turns the head toward the nearest attention target (player/actor) with clamped yaw/pitch angles
 * (fn_800583A0, 1200 bytes) */
static void pb_calcHeadAttentionAngle_583a0(GM_CTX) {
    GM_FN(0x800583A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 208);
    R(26) = R(3) |R(3);
    R(4) = (0 + 2);
    GM_CALLV(0x800583C0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80058838; }
    R(4) = ld32(base, (R(26) + 3560));
    R(0) = (0 + 0);
    R(3) = R(26) |R(26);
    R(4) = ld32(base, (R(4) + 4));
    R(6) = (int16_t)ld16(base, (R(4) + 508));
    R(5) = (int16_t)ld16(base, (R(4) + 510));
    R(4) = (int16_t)ld16(base, (R(4) + 512));
    st16(base, (f + 84), R(4));
    st16(base, (f + 80), R(0));
    st16(base, (f + 82), R(5));
    R(12) = ld32(base, (R(26) + 96));
    st16(base, (f + 64), R(6));
    R(12) = ld32(base, (R(12) + 972));
    st16(base, (f + 66), R(5));
    st16(base, (f + 68), R(4));
    st16(base, (f + 72), R(6));
    st16(base, (f + 74), R(5));
    st16(base, (f + 76), R(4));
    ctx->ctr = R(12);
    GM_CALLV(0x80058418u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800587F0; }
    R(3) = R(26) |R(26);
    R(4) = (0 + 148);
    GM_CALLV(0x8005842Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800587F0; }
    R(3) = R(26) |R(26);
    R(4) = (0 + 46);
    GM_CALLV(0x80058440u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800587F0; }
    R(4) = ld32(base, (R(26) + 3560));
    R(3) = ld32(base, (R(4) + 4));
    R(3) = ld32(base, (R(3) + 352));
    R(0) = R(3) & 0x80u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80058464; }
    R(0) = R(3) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800587F0; }
L_80058464:;
    R(0) = R(3) & 0x100u;
    CR0(ctx, R(0));
    R(31) = (int16_t)ld16(base, (R(26) + 258));
    R(30) = (0 + 0);
    R(29) = (0 + 0);
    R(28) = (0 + 0);
    if ((CR_BIT(ctx, 2))) { goto L_800584C8; }
    R(3) = R(26) |R(26);
    R(4) = (0 + 149);
    GM_CALLV(0x80058488u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800584F4; }
    R(6) = ld32(base, (R(26) + 3560));
    R(4) = R(26) |R(26);
    R(3) = ld32(base, (R(13) + -22832));
    R(5) = (f + 100);
    R(6) = ld32(base, (R(6) + 4));
    { uint32_t ea_ = (R(6) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 208); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 204); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 100); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 104); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 108); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x800584C0u, 0x800693E0u, 0);
    R(28) = R(3) |R(3);
    goto L_800584F4;
L_800584C8:;
    R(5) = ld32(base, (R(4) + 4));
    R(4) = (f + 88);
    R(3) = ld32(base, (R(13) + -22832));
    { uint32_t ea_ = (R(5) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 208); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 204); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 88); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 92); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 96); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x800584F0u, 0x80069270u, 0);
    R(28) = R(3) |R(3);
L_800584F4:;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80058718; }
    R(5) = ld32(base, (R(26) + 3560));
    R(4) = R(28) |R(28);
    R(12) = ld32(base, (R(28) + 96));
    R(3) = (f + 56);
    R(5) = ld32(base, (R(5) + 4));
    R(12) = ld32(base, (R(12) + 112));
    { uint32_t ea_ = (R(5) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 208); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 204); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 124); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 128); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 132); stfs(base, ea_, ctx->f[0].d); }
    ctx->ctr = R(12);
    GM_CALLV(0x80058534u, ctx->ctr, 0);
    R(12) = ld32(base, (R(28) + 96));
    R(4) = R(28) |R(28);
    R(3) = (f + 48);
    R(12) = ld32(base, (R(12) + 112));
    ctx->ctr = R(12);
    GM_CALLV(0x8005854Cu, ctx->ctr, 0);
    { uint32_t ea_ = (f + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 52); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 128); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[2].d);
    { uint32_t ea_ = (f + 112); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
    { uint32_t ea_ = (f + 120); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 116); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x80058584u, 0x802BE470u, 0);
    ctx->f[2].u = ctx->f[1].u;
    { uint32_t ea_ = (f + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80058590u, 0x801611C0u, 0);
    R(0) = ld32(base, (R(28) + 900));
    R(3) = (int16_t)R(3);
    R(3) = -(int32_t)R(3);
    R(4) = (0 + 8192);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    R(27) = (int16_t)R(3);
    if ((CR_BIT(ctx, 2))) { goto L_800585B0; }
    R(4) = (0 + 3072);
L_800585B0:;
    cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(4));
    if ((!CR_BIT(ctx, 1))) { goto L_800585BC; }
    R(27) = R(4) |R(4);
L_800585BC:;
    R(3) = -(int32_t)R(4);
    R(0) = (int16_t)R(27);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
    if ((!CR_BIT(ctx, 0))) { goto L_800585D0; }
    R(27) = (int16_t)R(3);
L_800585D0:;
    { uint32_t ea_ = (f + 112); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 120); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x800585DCu, 0x801611C0u, 0);
    R(0) = ld32(base, (R(28) + 896));
    R(25) = (int16_t)R(3);
    R(3) = (int16_t)ld16(base, (R(26) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    R(0) = R(25) - R(3);
    R(24) = (int16_t)R(0);
    if ((!CR_BIT(ctx, 2))) { goto L_800586F0; }
    R(3) = ld32(base, (R(26) + 3560));
    R(0) = (0 + 2);
    R(30) = (0 + 20480);
    R(3) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 516), R(0));
    R(3) = ld32(base, (R(26) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 352));
    R(29) = R(0) & 0x100u;
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80058624; }
    R(30) = (0 + 8192);
L_80058624:;
    R(3) = R(24) |R(24);
    GM_CALLV(0x8005862Cu, 0x802DE514u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(30));
    if ((!CR_BIT(ctx, 1))) { goto L_80058658; }
    cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_8005864C; }
    R(0) = (int16_t)ld16(base, (R(26) + 258));
    R(0) = R(30) + R(0);
    R(25) = (int16_t)R(0);
    goto L_80058658;
L_8005864C:;
    R(0) = (int16_t)ld16(base, (R(26) + 258));
    R(0) = R(0) - R(30);
    R(25) = (int16_t)R(0);
L_80058658:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(31) = R(25) |R(25);
    if ((CR_BIT(ctx, 2))) { goto L_8005866C; }
    R(30) = R(27) |R(27);
    goto L_800586E8;
L_8005866C:;
    R(0) = R(3) ^ 0x80000000u;
    R(29) = (0 + 0x43300000u);
    st32(base, (f + 140), R(0));
    R(3) = (f + 8);
    { uint32_t ea_ = (R(2) + -30664); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 136), R(29));
    { uint32_t ea_ = (R(2) + -30652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 136); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 144); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 148));
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x800586B4u, 0x80237C40u, 0);
    ctx->f[0].u = ctx->f[1].u & ~0x8000000000000000ull;
    R(0) = (int16_t)R(27);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 156), R(0));
    { uint32_t ea_ = (R(2) + -30664); ctx->f[1].u = ld64(base, ea_); }
    st32(base, (f + 152), R(29));
    ctx->f[2].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (f + 152); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 160); st64(base, ea_, ctx->f[0].u); }
    R(30) = ld32(base, (f + 164));
L_800586E8:;
    R(29) = (0 + 1);
    goto L_80058718;
L_800586F0:;
    R(3) = R(24) |R(24);
    GM_CALLV(0x800586F8u, 0x802DE514u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 16384);
    if ((!CR_BIT(ctx, 0))) { goto L_80058718; }
    R(3) = ld32(base, (R(26) + 3560));
    R(0) = (0 + 1);
    R(30) = R(27) |R(27);
    R(29) = (0 + 1);
    R(3) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 516), R(0));
L_80058718:;
    R(3) = (f + 82);
    R(4) = (int16_t)R(31);
    R(5) = (0 + 8);
    R(6) = (0 + 1024);
    R(7) = (0 + 64);
    GM_CALLV(0x80058730u, 0x8015F200u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80058760; }
    R(0) = ld32(base, (R(28) + 900));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80058760; }
    R(3) = (f + 84);
    R(4) = (int16_t)R(30);
    R(5) = (0 + 8);
    R(6) = (0 + 384);
    R(7) = (0 + 64);
    GM_CALLV(0x8005875Cu, 0x8015F200u, 0);
    goto L_80058778;
L_80058760:;
    R(3) = (f + 84);
    R(4) = (int16_t)R(30);
    R(5) = (0 + 8);
    R(6) = (0 + 1024);
    R(7) = (0 + 64);
    GM_CALLV(0x80058778u, 0x8015F200u, 0);
L_80058778:;
    R(5) = ld32(base, (R(26) + 3560));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(3) = (int16_t)ld16(base, (f + 82));
    R(0) = (int16_t)ld16(base, (f + 84));
    R(4) = (int16_t)ld16(base, (f + 80));
    R(5) = ld32(base, (R(5) + 4));
    st16(base, (f + 36), R(4));
    st16(base, (R(5) + 508), R(4));
    st16(base, (R(5) + 510), R(3));
    st16(base, (f + 38), R(3));
    st16(base, (f + 40), R(0));
    st16(base, (f + 20), R(4));
    st16(base, (f + 22), R(3));
    st16(base, (f + 24), R(0));
    st16(base, (R(5) + 512), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80058838; }
    R(0) = (int16_t)ld16(base, (f + 84));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80058838; }
    R(3) = (int16_t)ld16(base, (R(26) + 258));
    R(0) = (int16_t)ld16(base, (f + 82));
    R(3) = R(0) - R(3);
    GM_CALLV(0x800587D4u, 0x802DE514u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 256);
    if ((!CR_BIT(ctx, 0))) { goto L_80058838; }
    R(3) = ld32(base, (R(26) + 3560));
    R(0) = (0 + 0);
    R(3) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 516), R(0));
    goto L_80058838;
L_800587F0:;
    R(4) = (0 + 0);
    st16(base, (f + 82), R(4));
    R(0) = (int16_t)ld16(base, (f + 80));
    st16(base, (f + 84), R(4));
    R(3) = ld32(base, (R(26) + 3560));
    st16(base, (f + 28), R(0));
    R(3) = ld32(base, (R(3) + 4));
    st16(base, (f + 30), R(4));
    st16(base, (R(3) + 508), R(0));
    st16(base, (R(3) + 510), R(4));
    st16(base, (R(3) + 512), R(4));
    R(3) = ld32(base, (R(26) + 3560));
    st16(base, (f + 32), R(4));
    R(3) = ld32(base, (R(3) + 4));
    st16(base, (f + 12), R(0));
    st16(base, (f + 14), R(4));
    st16(base, (f + 16), R(4));
    st32(base, (R(3) + 516), R(4));
L_80058838:;
    R(11) = (f + 208);
    R(0) = lr;
}

/* daPlBase_c::__sinit - Static init of d_a_player_base: constructs the 37 daPlBase_c StateID objects and their method pointers
 * (fn_800592C0, 7620 bytes) */
static void pb_sinit_592c0(GM_CTX) {
    GM_FN(0x800592C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 1376);
    R(29) = (0 + 0x80300000u);
    R(28) = (0 + 0x80350000u);
    R(29) = (R(29) + 31800);
    R(5) = (R(29) + 3968);
    R(11) = ld32(base, (R(29) + 3968));
    R(4) = (R(29) + 3980);
    R(3) = (R(29) + 3992);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + 16912);
    R(9) = ld32(base, (R(5) + 8));
    R(25) = (R(29) + 5300);
    R(8) = ld32(base, (R(29) + 3980));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 3992));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1304), R(11));
    st32(base, (f + 1308), R(10));
    st32(base, (f + 1312), R(9));
    st32(base, (f + 1316), R(8));
    st32(base, (f + 1320), R(7));
    st32(base, (f + 1324), R(6));
    st32(base, (f + 1328), R(5));
    st32(base, (f + 1332), R(4));
    st32(base, (f + 1336), R(0));
    GM_CALLV(0x80059340u, 0x80047270u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(25) |R(25);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80059350u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(25) = ld32(base, (f + 1328));
    R(12) = ld32(base, (f + 1332));
    R(30) = (0 + 0x80310000u);
    R(11) = ld32(base, (f + 1336));
    R(30) = (R(30) + -27232);
    R(10) = ld32(base, (f + 1316));
    R(31) = (0 + 0x80060000u);
    R(9) = ld32(base, (f + 1320));
    R(4) = (R(31) + -20240);
    R(8) = ld32(base, (f + 1324));
    R(5) = (R(28) + 0);
    R(7) = ld32(base, (f + 1304));
    R(6) = ld32(base, (f + 1308));
    R(0) = ld32(base, (f + 1312));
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
    GM_CALLV(0x800593BCu, 0x802DC780u, 0);
    R(5) = (R(29) + 4004);
    R(4) = (R(29) + 4016);
    R(3) = (R(29) + 4028);
    R(11) = ld32(base, (R(29) + 4004));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5328);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4016));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4028));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1268), R(11));
    st32(base, (f + 1272), R(10));
    st32(base, (f + 1276), R(9));
    st32(base, (f + 1280), R(8));
    st32(base, (f + 1284), R(7));
    st32(base, (f + 1288), R(6));
    st32(base, (f + 1292), R(5));
    st32(base, (f + 1296), R(4));
    st32(base, (f + 1300), R(0));
    GM_CALLV(0x80059418u, 0x80047280u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80059428u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(25) = ld32(base, (f + 1292));
    R(12) = ld32(base, (f + 1296));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1300));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 1280));
    R(9) = ld32(base, (f + 1284));
    R(8) = ld32(base, (f + 1288));
    R(7) = ld32(base, (f + 1268));
    R(6) = ld32(base, (f + 1272));
    R(0) = ld32(base, (f + 1276));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 76), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059488u, 0x802DC780u, 0);
    R(5) = (R(29) + 4040);
    R(4) = (R(29) + 4052);
    R(3) = (R(29) + 4064);
    R(11) = ld32(base, (R(29) + 4040));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5356);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4052));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4064));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1232), R(11));
    st32(base, (f + 1236), R(10));
    st32(base, (f + 1240), R(9));
    st32(base, (f + 1244), R(8));
    st32(base, (f + 1248), R(7));
    st32(base, (f + 1252), R(6));
    st32(base, (f + 1256), R(5));
    st32(base, (f + 1260), R(4));
    st32(base, (f + 1264), R(0));
    GM_CALLV(0x800594E4u, 0x80047290u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 140);
    GM_CALLV(0x800594F4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 140);
    R(25) = ld32(base, (f + 1256));
    R(12) = ld32(base, (f + 1260));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1264));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 1244));
    R(9) = ld32(base, (f + 1248));
    R(8) = ld32(base, (f + 1252));
    R(7) = ld32(base, (f + 1232));
    R(6) = ld32(base, (f + 1236));
    R(0) = ld32(base, (f + 1240));
    st32(base, (R(3) + 12), R(25));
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
    GM_CALLV(0x80059554u, 0x802DC780u, 0);
    R(5) = (R(29) + 4076);
    R(4) = (R(29) + 4088);
    R(3) = (R(29) + 4100);
    R(11) = ld32(base, (R(29) + 4076));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5384);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4088));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4100));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1196), R(11));
    st32(base, (f + 1200), R(10));
    st32(base, (f + 1204), R(9));
    st32(base, (f + 1208), R(8));
    st32(base, (f + 1212), R(7));
    st32(base, (f + 1216), R(6));
    st32(base, (f + 1220), R(5));
    st32(base, (f + 1224), R(4));
    st32(base, (f + 1228), R(0));
    GM_CALLV(0x800595B0u, 0x800472A0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 204);
    GM_CALLV(0x800595C0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 204);
    R(25) = ld32(base, (f + 1220));
    R(12) = ld32(base, (f + 1224));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1228));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 1208));
    R(9) = ld32(base, (f + 1212));
    R(8) = ld32(base, (f + 1216));
    R(7) = ld32(base, (f + 1196));
    R(6) = ld32(base, (f + 1200));
    R(0) = ld32(base, (f + 1204));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 204), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059620u, 0x802DC780u, 0);
    R(5) = (R(29) + 4112);
    R(4) = (R(29) + 4124);
    R(3) = (R(29) + 4136);
    R(11) = ld32(base, (R(29) + 4112));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5412);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4124));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4136));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1160), R(11));
    st32(base, (f + 1164), R(10));
    st32(base, (f + 1168), R(9));
    st32(base, (f + 1172), R(8));
    st32(base, (f + 1176), R(7));
    st32(base, (f + 1180), R(6));
    st32(base, (f + 1184), R(5));
    st32(base, (f + 1188), R(4));
    st32(base, (f + 1192), R(0));
    GM_CALLV(0x8005967Cu, 0x800472B0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 268);
    GM_CALLV(0x8005968Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 268);
    R(25) = ld32(base, (f + 1184));
    R(12) = ld32(base, (f + 1188));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1192));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 1172));
    R(9) = ld32(base, (f + 1176));
    R(8) = ld32(base, (f + 1180));
    R(7) = ld32(base, (f + 1160));
    R(6) = ld32(base, (f + 1164));
    R(0) = ld32(base, (f + 1168));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 268), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x800596ECu, 0x802DC780u, 0);
    R(5) = (R(29) + 4148);
    R(4) = (R(29) + 4160);
    R(3) = (R(29) + 4172);
    R(11) = ld32(base, (R(29) + 4148));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5440);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4160));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4172));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1124), R(11));
    st32(base, (f + 1128), R(10));
    st32(base, (f + 1132), R(9));
    st32(base, (f + 1136), R(8));
    st32(base, (f + 1140), R(7));
    st32(base, (f + 1144), R(6));
    st32(base, (f + 1148), R(5));
    st32(base, (f + 1152), R(4));
    st32(base, (f + 1156), R(0));
    GM_CALLV(0x80059748u, 0x800472C0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 332);
    GM_CALLV(0x80059758u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 332);
    R(25) = ld32(base, (f + 1148));
    R(12) = ld32(base, (f + 1152));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1156));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 1136));
    R(9) = ld32(base, (f + 1140));
    R(8) = ld32(base, (f + 1144));
    R(7) = ld32(base, (f + 1124));
    R(6) = ld32(base, (f + 1128));
    R(0) = ld32(base, (f + 1132));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 332), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x800597B8u, 0x802DC780u, 0);
    R(5) = (R(29) + 4184);
    R(4) = (R(29) + 4196);
    R(3) = (R(29) + 4208);
    R(11) = ld32(base, (R(29) + 4184));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5468);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4196));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4208));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1088), R(11));
    st32(base, (f + 1092), R(10));
    st32(base, (f + 1096), R(9));
    st32(base, (f + 1100), R(8));
    st32(base, (f + 1104), R(7));
    st32(base, (f + 1108), R(6));
    st32(base, (f + 1112), R(5));
    st32(base, (f + 1116), R(4));
    st32(base, (f + 1120), R(0));
    GM_CALLV(0x80059814u, 0x800472D0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 396);
    GM_CALLV(0x80059824u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 396);
    R(25) = ld32(base, (f + 1112));
    R(12) = ld32(base, (f + 1116));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1120));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 1100));
    R(9) = ld32(base, (f + 1104));
    R(8) = ld32(base, (f + 1108));
    R(7) = ld32(base, (f + 1088));
    R(6) = ld32(base, (f + 1092));
    R(0) = ld32(base, (f + 1096));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 396), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059884u, 0x802DC780u, 0);
    R(5) = (R(29) + 4220);
    R(4) = (R(29) + 4232);
    R(3) = (R(29) + 4244);
    R(11) = ld32(base, (R(29) + 4220));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5496);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4232));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4244));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1052), R(11));
    st32(base, (f + 1056), R(10));
    st32(base, (f + 1060), R(9));
    st32(base, (f + 1064), R(8));
    st32(base, (f + 1068), R(7));
    st32(base, (f + 1072), R(6));
    st32(base, (f + 1076), R(5));
    st32(base, (f + 1080), R(4));
    st32(base, (f + 1084), R(0));
    GM_CALLV(0x800598E0u, 0x800472E0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 460);
    GM_CALLV(0x800598F0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 460);
    R(25) = ld32(base, (f + 1076));
    R(12) = ld32(base, (f + 1080));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1084));
    R(5) = (R(28) + 448);
    R(10) = ld32(base, (f + 1064));
    R(9) = ld32(base, (f + 1068));
    R(8) = ld32(base, (f + 1072));
    R(7) = ld32(base, (f + 1052));
    R(6) = ld32(base, (f + 1056));
    R(0) = ld32(base, (f + 1060));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 460), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059950u, 0x802DC780u, 0);
    R(5) = (R(29) + 4256);
    R(4) = (R(29) + 4268);
    R(3) = (R(29) + 4280);
    R(11) = ld32(base, (R(29) + 4256));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5524);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4268));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4280));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1016), R(11));
    st32(base, (f + 1020), R(10));
    st32(base, (f + 1024), R(9));
    st32(base, (f + 1028), R(8));
    st32(base, (f + 1032), R(7));
    st32(base, (f + 1036), R(6));
    st32(base, (f + 1040), R(5));
    st32(base, (f + 1044), R(4));
    st32(base, (f + 1048), R(0));
    GM_CALLV(0x800599ACu, 0x800472F0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 524);
    GM_CALLV(0x800599BCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 524);
    R(25) = ld32(base, (f + 1040));
    R(12) = ld32(base, (f + 1044));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1048));
    R(5) = (R(28) + 512);
    R(10) = ld32(base, (f + 1028));
    R(9) = ld32(base, (f + 1032));
    R(8) = ld32(base, (f + 1036));
    R(7) = ld32(base, (f + 1016));
    R(6) = ld32(base, (f + 1020));
    R(0) = ld32(base, (f + 1024));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 524), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059A1Cu, 0x802DC780u, 0);
    R(5) = (R(29) + 4292);
    R(4) = (R(29) + 4304);
    R(3) = (R(29) + 4316);
    R(11) = ld32(base, (R(29) + 4292));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5552);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4304));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4316));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 980), R(11));
    st32(base, (f + 984), R(10));
    st32(base, (f + 988), R(9));
    st32(base, (f + 992), R(8));
    st32(base, (f + 996), R(7));
    st32(base, (f + 1000), R(6));
    st32(base, (f + 1004), R(5));
    st32(base, (f + 1008), R(4));
    st32(base, (f + 1012), R(0));
    GM_CALLV(0x80059A78u, 0x80047300u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 588);
    GM_CALLV(0x80059A88u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 588);
    R(25) = ld32(base, (f + 1004));
    R(12) = ld32(base, (f + 1008));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 1012));
    R(5) = (R(28) + 576);
    R(10) = ld32(base, (f + 992));
    R(9) = ld32(base, (f + 996));
    R(8) = ld32(base, (f + 1000));
    R(7) = ld32(base, (f + 980));
    R(6) = ld32(base, (f + 984));
    R(0) = ld32(base, (f + 988));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 588), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059AE8u, 0x802DC780u, 0);
    R(5) = (R(29) + 4328);
    R(4) = (R(29) + 4340);
    R(3) = (R(29) + 4352);
    R(11) = ld32(base, (R(29) + 4328));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5584);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4340));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4352));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 944), R(11));
    st32(base, (f + 948), R(10));
    st32(base, (f + 952), R(9));
    st32(base, (f + 956), R(8));
    st32(base, (f + 960), R(7));
    st32(base, (f + 964), R(6));
    st32(base, (f + 968), R(5));
    st32(base, (f + 972), R(4));
    st32(base, (f + 976), R(0));
    GM_CALLV(0x80059B44u, 0x80047310u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 652);
    GM_CALLV(0x80059B54u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 652);
    R(25) = ld32(base, (f + 968));
    R(12) = ld32(base, (f + 972));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 976));
    R(5) = (R(28) + 640);
    R(10) = ld32(base, (f + 956));
    R(9) = ld32(base, (f + 960));
    R(8) = ld32(base, (f + 964));
    R(7) = ld32(base, (f + 944));
    R(6) = ld32(base, (f + 948));
    R(0) = ld32(base, (f + 952));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 652), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059BB4u, 0x802DC780u, 0);
    R(5) = (R(29) + 4364);
    R(4) = (R(29) + 4376);
    R(3) = (R(29) + 4388);
    R(11) = ld32(base, (R(29) + 4364));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5612);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4376));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4388));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 908), R(11));
    st32(base, (f + 912), R(10));
    st32(base, (f + 916), R(9));
    st32(base, (f + 920), R(8));
    st32(base, (f + 924), R(7));
    st32(base, (f + 928), R(6));
    st32(base, (f + 932), R(5));
    st32(base, (f + 936), R(4));
    st32(base, (f + 940), R(0));
    GM_CALLV(0x80059C10u, 0x80047320u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 716);
    GM_CALLV(0x80059C20u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 716);
    R(25) = ld32(base, (f + 932));
    R(12) = ld32(base, (f + 936));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 940));
    R(5) = (R(28) + 704);
    R(10) = ld32(base, (f + 920));
    R(9) = ld32(base, (f + 924));
    R(8) = ld32(base, (f + 928));
    R(7) = ld32(base, (f + 908));
    R(6) = ld32(base, (f + 912));
    R(0) = ld32(base, (f + 916));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 716), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059C80u, 0x802DC780u, 0);
    R(5) = (R(29) + 4400);
    R(4) = (R(29) + 4412);
    R(3) = (R(29) + 4424);
    R(11) = ld32(base, (R(29) + 4400));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5640);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4412));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4424));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 872), R(11));
    st32(base, (f + 876), R(10));
    st32(base, (f + 880), R(9));
    st32(base, (f + 884), R(8));
    st32(base, (f + 888), R(7));
    st32(base, (f + 892), R(6));
    st32(base, (f + 896), R(5));
    st32(base, (f + 900), R(4));
    st32(base, (f + 904), R(0));
    GM_CALLV(0x80059CDCu, 0x80047330u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 780);
    GM_CALLV(0x80059CECu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 780);
    R(25) = ld32(base, (f + 896));
    R(12) = ld32(base, (f + 900));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 904));
    R(5) = (R(28) + 768);
    R(10) = ld32(base, (f + 884));
    R(9) = ld32(base, (f + 888));
    R(8) = ld32(base, (f + 892));
    R(7) = ld32(base, (f + 872));
    R(6) = ld32(base, (f + 876));
    R(0) = ld32(base, (f + 880));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 780), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059D4Cu, 0x802DC780u, 0);
    R(5) = (R(29) + 4436);
    R(4) = (R(29) + 4448);
    R(3) = (R(29) + 4460);
    R(11) = ld32(base, (R(29) + 4436));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5676);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4448));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4460));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 836), R(11));
    st32(base, (f + 840), R(10));
    st32(base, (f + 844), R(9));
    st32(base, (f + 848), R(8));
    st32(base, (f + 852), R(7));
    st32(base, (f + 856), R(6));
    st32(base, (f + 860), R(5));
    st32(base, (f + 864), R(4));
    st32(base, (f + 868), R(0));
    GM_CALLV(0x80059DA8u, 0x80047340u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 844);
    GM_CALLV(0x80059DB8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 844);
    R(25) = ld32(base, (f + 860));
    R(12) = ld32(base, (f + 864));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 868));
    R(5) = (R(28) + 832);
    R(10) = ld32(base, (f + 848));
    R(9) = ld32(base, (f + 852));
    R(8) = ld32(base, (f + 856));
    R(7) = ld32(base, (f + 836));
    R(6) = ld32(base, (f + 840));
    R(0) = ld32(base, (f + 844));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 844), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059E18u, 0x802DC780u, 0);
    R(5) = (R(29) + 4472);
    R(4) = (R(29) + 4484);
    R(3) = (R(29) + 4496);
    R(11) = ld32(base, (R(29) + 4472));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5704);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4484));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4496));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 800), R(11));
    st32(base, (f + 804), R(10));
    st32(base, (f + 808), R(9));
    st32(base, (f + 812), R(8));
    st32(base, (f + 816), R(7));
    st32(base, (f + 820), R(6));
    st32(base, (f + 824), R(5));
    st32(base, (f + 828), R(4));
    st32(base, (f + 832), R(0));
    GM_CALLV(0x80059E74u, 0x80047350u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 908);
    GM_CALLV(0x80059E84u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 908);
    R(25) = ld32(base, (f + 824));
    R(12) = ld32(base, (f + 828));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 832));
    R(5) = (R(28) + 896);
    R(10) = ld32(base, (f + 812));
    R(9) = ld32(base, (f + 816));
    R(8) = ld32(base, (f + 820));
    R(7) = ld32(base, (f + 800));
    R(6) = ld32(base, (f + 804));
    R(0) = ld32(base, (f + 808));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 908), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059EE4u, 0x802DC780u, 0);
    R(5) = (R(29) + 4508);
    R(4) = (R(29) + 4520);
    R(3) = (R(29) + 4532);
    R(11) = ld32(base, (R(29) + 4508));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5732);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4520));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4532));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 764), R(11));
    st32(base, (f + 768), R(10));
    st32(base, (f + 772), R(9));
    st32(base, (f + 776), R(8));
    st32(base, (f + 780), R(7));
    st32(base, (f + 784), R(6));
    st32(base, (f + 788), R(5));
    st32(base, (f + 792), R(4));
    st32(base, (f + 796), R(0));
    GM_CALLV(0x80059F40u, 0x80047360u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 972);
    GM_CALLV(0x80059F50u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 972);
    R(25) = ld32(base, (f + 788));
    R(12) = ld32(base, (f + 792));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 796));
    R(5) = (R(28) + 960);
    R(10) = ld32(base, (f + 776));
    R(9) = ld32(base, (f + 780));
    R(8) = ld32(base, (f + 784));
    R(7) = ld32(base, (f + 764));
    R(6) = ld32(base, (f + 768));
    R(0) = ld32(base, (f + 772));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 972), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80059FB0u, 0x802DC780u, 0);
    R(5) = (R(29) + 4544);
    R(4) = (R(29) + 4556);
    R(3) = (R(29) + 4568);
    R(11) = ld32(base, (R(29) + 4544));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5760);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4556));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4568));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 728), R(11));
    st32(base, (f + 732), R(10));
    st32(base, (f + 736), R(9));
    st32(base, (f + 740), R(8));
    st32(base, (f + 744), R(7));
    st32(base, (f + 748), R(6));
    st32(base, (f + 752), R(5));
    st32(base, (f + 756), R(4));
    st32(base, (f + 760), R(0));
    GM_CALLV(0x8005A00Cu, 0x80047370u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1036);
    GM_CALLV(0x8005A01Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1036);
    R(25) = ld32(base, (f + 752));
    R(12) = ld32(base, (f + 756));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 760));
    R(5) = (R(28) + 1024);
    R(10) = ld32(base, (f + 740));
    R(9) = ld32(base, (f + 744));
    R(8) = ld32(base, (f + 748));
    R(7) = ld32(base, (f + 728));
    R(6) = ld32(base, (f + 732));
    R(0) = ld32(base, (f + 736));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1036), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A07Cu, 0x802DC780u, 0);
    R(5) = (R(29) + 4580);
    R(4) = (R(29) + 4592);
    R(3) = (R(29) + 4604);
    R(11) = ld32(base, (R(29) + 4580));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5792);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4592));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4604));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 692), R(11));
    st32(base, (f + 696), R(10));
    st32(base, (f + 700), R(9));
    st32(base, (f + 704), R(8));
    st32(base, (f + 708), R(7));
    st32(base, (f + 712), R(6));
    st32(base, (f + 716), R(5));
    st32(base, (f + 720), R(4));
    st32(base, (f + 724), R(0));
    GM_CALLV(0x8005A0D8u, 0x80047380u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1100);
    GM_CALLV(0x8005A0E8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1100);
    R(25) = ld32(base, (f + 716));
    R(12) = ld32(base, (f + 720));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 724));
    R(5) = (R(28) + 1088);
    R(10) = ld32(base, (f + 704));
    R(9) = ld32(base, (f + 708));
    R(8) = ld32(base, (f + 712));
    R(7) = ld32(base, (f + 692));
    R(6) = ld32(base, (f + 696));
    R(0) = ld32(base, (f + 700));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1100), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A148u, 0x802DC780u, 0);
    R(5) = (R(29) + 4616);
    R(4) = (R(29) + 4628);
    R(3) = (R(29) + 4640);
    R(11) = ld32(base, (R(29) + 4616));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5824);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4628));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4640));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 656), R(11));
    st32(base, (f + 660), R(10));
    st32(base, (f + 664), R(9));
    st32(base, (f + 668), R(8));
    st32(base, (f + 672), R(7));
    st32(base, (f + 676), R(6));
    st32(base, (f + 680), R(5));
    st32(base, (f + 684), R(4));
    st32(base, (f + 688), R(0));
    GM_CALLV(0x8005A1A4u, 0x8004D6F0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1372);
    GM_CALLV(0x8005A1B4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1372);
    R(25) = ld32(base, (f + 680));
    R(12) = ld32(base, (f + 684));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 688));
    R(5) = (R(28) + 1360);
    R(10) = ld32(base, (f + 668));
    R(9) = ld32(base, (f + 672));
    R(8) = ld32(base, (f + 676));
    R(7) = ld32(base, (f + 656));
    R(6) = ld32(base, (f + 660));
    R(0) = ld32(base, (f + 664));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1372), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A214u, 0x802DC780u, 0);
    R(5) = (R(29) + 4652);
    R(4) = (R(29) + 4664);
    R(3) = (R(29) + 4676);
    R(11) = ld32(base, (R(29) + 4652));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5856);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4664));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4676));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 620), R(11));
    st32(base, (f + 624), R(10));
    st32(base, (f + 628), R(9));
    st32(base, (f + 632), R(8));
    st32(base, (f + 636), R(7));
    st32(base, (f + 640), R(6));
    st32(base, (f + 644), R(5));
    st32(base, (f + 648), R(4));
    st32(base, (f + 652), R(0));
    GM_CALLV(0x8005A270u, 0x8004D700u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1436);
    GM_CALLV(0x8005A280u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1436);
    R(25) = ld32(base, (f + 644));
    R(12) = ld32(base, (f + 648));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 652));
    R(5) = (R(28) + 1424);
    R(10) = ld32(base, (f + 632));
    R(9) = ld32(base, (f + 636));
    R(8) = ld32(base, (f + 640));
    R(7) = ld32(base, (f + 620));
    R(6) = ld32(base, (f + 624));
    R(0) = ld32(base, (f + 628));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1436), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A2E0u, 0x802DC780u, 0);
    R(5) = (R(29) + 4688);
    R(4) = (R(29) + 4700);
    R(3) = (R(29) + 4712);
    R(11) = ld32(base, (R(29) + 4688));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5892);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4700));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4712));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 584), R(11));
    st32(base, (f + 588), R(10));
    st32(base, (f + 592), R(9));
    st32(base, (f + 596), R(8));
    st32(base, (f + 600), R(7));
    st32(base, (f + 604), R(6));
    st32(base, (f + 608), R(5));
    st32(base, (f + 612), R(4));
    st32(base, (f + 616), R(0));
    GM_CALLV(0x8005A33Cu, 0x8004D710u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1500);
    GM_CALLV(0x8005A34Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1500);
    R(25) = ld32(base, (f + 608));
    R(12) = ld32(base, (f + 612));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 616));
    R(5) = (R(28) + 1488);
    R(10) = ld32(base, (f + 596));
    R(9) = ld32(base, (f + 600));
    R(8) = ld32(base, (f + 604));
    R(7) = ld32(base, (f + 584));
    R(6) = ld32(base, (f + 588));
    R(0) = ld32(base, (f + 592));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1500), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A3ACu, 0x802DC780u, 0);
    R(5) = (R(29) + 4724);
    R(4) = (R(29) + 4736);
    R(3) = (R(29) + 4748);
    R(11) = ld32(base, (R(29) + 4724));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5924);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4736));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4748));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 548), R(11));
    st32(base, (f + 552), R(10));
    st32(base, (f + 556), R(9));
    st32(base, (f + 560), R(8));
    st32(base, (f + 564), R(7));
    st32(base, (f + 568), R(6));
    st32(base, (f + 572), R(5));
    st32(base, (f + 576), R(4));
    st32(base, (f + 580), R(0));
    GM_CALLV(0x8005A408u, 0x8004D720u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1564);
    GM_CALLV(0x8005A418u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1564);
    R(25) = ld32(base, (f + 572));
    R(12) = ld32(base, (f + 576));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 580));
    R(5) = (R(28) + 1552);
    R(10) = ld32(base, (f + 560));
    R(9) = ld32(base, (f + 564));
    R(8) = ld32(base, (f + 568));
    R(7) = ld32(base, (f + 548));
    R(6) = ld32(base, (f + 552));
    R(0) = ld32(base, (f + 556));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1564), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A478u, 0x802DC780u, 0);
    R(5) = (R(29) + 4760);
    R(4) = (R(29) + 4772);
    R(3) = (R(29) + 4784);
    R(11) = ld32(base, (R(29) + 4760));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5960);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4772));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4784));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 512), R(11));
    st32(base, (f + 516), R(10));
    st32(base, (f + 520), R(9));
    st32(base, (f + 524), R(8));
    st32(base, (f + 528), R(7));
    st32(base, (f + 532), R(6));
    st32(base, (f + 536), R(5));
    st32(base, (f + 540), R(4));
    st32(base, (f + 544), R(0));
    GM_CALLV(0x8005A4D4u, 0x8004D730u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1628);
    GM_CALLV(0x8005A4E4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1628);
    R(25) = ld32(base, (f + 536));
    R(12) = ld32(base, (f + 540));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 544));
    R(5) = (R(28) + 1616);
    R(10) = ld32(base, (f + 524));
    R(9) = ld32(base, (f + 528));
    R(8) = ld32(base, (f + 532));
    R(7) = ld32(base, (f + 512));
    R(6) = ld32(base, (f + 516));
    R(0) = ld32(base, (f + 520));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1628), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A544u, 0x802DC780u, 0);
    R(5) = (R(29) + 4796);
    R(4) = (R(29) + 4808);
    R(3) = (R(29) + 4820);
    R(11) = ld32(base, (R(29) + 4796));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 5996);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4808));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4820));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 476), R(11));
    st32(base, (f + 480), R(10));
    st32(base, (f + 484), R(9));
    st32(base, (f + 488), R(8));
    st32(base, (f + 492), R(7));
    st32(base, (f + 496), R(6));
    st32(base, (f + 500), R(5));
    st32(base, (f + 504), R(4));
    st32(base, (f + 508), R(0));
    GM_CALLV(0x8005A5A0u, 0x8004D740u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1692);
    GM_CALLV(0x8005A5B0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1692);
    R(25) = ld32(base, (f + 500));
    R(12) = ld32(base, (f + 504));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 508));
    R(5) = (R(28) + 1680);
    R(10) = ld32(base, (f + 488));
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1692), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A610u, 0x802DC780u, 0);
    R(5) = (R(29) + 4832);
    R(4) = (R(29) + 4844);
    R(3) = (R(29) + 4856);
    R(11) = ld32(base, (R(29) + 4832));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6032);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4844));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4856));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 440), R(11));
    st32(base, (f + 444), R(10));
    st32(base, (f + 448), R(9));
    st32(base, (f + 452), R(8));
    st32(base, (f + 456), R(7));
    st32(base, (f + 460), R(6));
    st32(base, (f + 464), R(5));
    st32(base, (f + 468), R(4));
    st32(base, (f + 472), R(0));
    GM_CALLV(0x8005A66Cu, 0x8004D750u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1756);
    GM_CALLV(0x8005A67Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1756);
    R(25) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(28) + 1744);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1756), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A6DCu, 0x802DC780u, 0);
    R(5) = (R(29) + 4868);
    R(4) = (R(29) + 4880);
    R(3) = (R(29) + 4892);
    R(11) = ld32(base, (R(29) + 4868));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6068);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4880));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4892));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 404), R(11));
    st32(base, (f + 408), R(10));
    st32(base, (f + 412), R(9));
    st32(base, (f + 416), R(8));
    st32(base, (f + 420), R(7));
    st32(base, (f + 424), R(6));
    st32(base, (f + 428), R(5));
    st32(base, (f + 432), R(4));
    st32(base, (f + 436), R(0));
    GM_CALLV(0x8005A738u, 0x8004D760u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1820);
    GM_CALLV(0x8005A748u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1820);
    R(25) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(28) + 1808);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1820), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A7A8u, 0x802DC780u, 0);
    R(5) = (R(29) + 4904);
    R(4) = (R(29) + 4916);
    R(3) = (R(29) + 4928);
    R(11) = ld32(base, (R(29) + 4904));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6104);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4916));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4928));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 368), R(11));
    st32(base, (f + 372), R(10));
    st32(base, (f + 376), R(9));
    st32(base, (f + 380), R(8));
    st32(base, (f + 384), R(7));
    st32(base, (f + 388), R(6));
    st32(base, (f + 392), R(5));
    st32(base, (f + 396), R(4));
    st32(base, (f + 400), R(0));
    GM_CALLV(0x8005A804u, 0x8004D770u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1884);
    GM_CALLV(0x8005A814u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1884);
    R(25) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(28) + 1872);
    R(10) = ld32(base, (f + 380));
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1884), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A874u, 0x802DC780u, 0);
    R(5) = (R(29) + 4940);
    R(4) = (R(29) + 4952);
    R(3) = (R(29) + 4964);
    R(11) = ld32(base, (R(29) + 4940));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6140);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4952));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 4964));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 332), R(11));
    st32(base, (f + 336), R(10));
    st32(base, (f + 340), R(9));
    st32(base, (f + 344), R(8));
    st32(base, (f + 348), R(7));
    st32(base, (f + 352), R(6));
    st32(base, (f + 356), R(5));
    st32(base, (f + 360), R(4));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x8005A8D0u, 0x8004D780u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 1948);
    GM_CALLV(0x8005A8E0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 1948);
    R(25) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(28) + 1936);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 1948), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005A940u, 0x802DC780u, 0);
    R(5) = (R(29) + 4976);
    R(4) = (R(29) + 4988);
    R(3) = (R(29) + 5000);
    R(11) = ld32(base, (R(29) + 4976));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6176);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 4988));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5000));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 296), R(11));
    st32(base, (f + 300), R(10));
    st32(base, (f + 304), R(9));
    st32(base, (f + 308), R(8));
    st32(base, (f + 312), R(7));
    st32(base, (f + 316), R(6));
    st32(base, (f + 320), R(5));
    st32(base, (f + 324), R(4));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x8005A99Cu, 0x8004D790u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2012);
    GM_CALLV(0x8005A9ACu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2012);
    R(25) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(28) + 2000);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 2012), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AA0Cu, 0x802DC780u, 0);
    R(5) = (R(29) + 5012);
    R(4) = (R(29) + 5024);
    R(3) = (R(29) + 5036);
    R(11) = ld32(base, (R(29) + 5012));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6212);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5024));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5036));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 260), R(11));
    st32(base, (f + 264), R(10));
    st32(base, (f + 268), R(9));
    st32(base, (f + 272), R(8));
    st32(base, (f + 276), R(7));
    st32(base, (f + 280), R(6));
    st32(base, (f + 284), R(5));
    st32(base, (f + 288), R(4));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x8005AA68u, 0x8004D7A0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2076);
    GM_CALLV(0x8005AA78u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2076);
    R(25) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 2064);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 2076), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AAD8u, 0x802DC780u, 0);
    R(5) = (R(29) + 5048);
    R(4) = (R(29) + 5060);
    R(3) = (R(29) + 5072);
    R(11) = ld32(base, (R(29) + 5048));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6252);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5060));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5072));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 224), R(11));
    st32(base, (f + 228), R(10));
    st32(base, (f + 232), R(9));
    st32(base, (f + 236), R(8));
    st32(base, (f + 240), R(7));
    st32(base, (f + 244), R(6));
    st32(base, (f + 248), R(5));
    st32(base, (f + 252), R(4));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x8005AB34u, 0x8004D7B0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2140);
    GM_CALLV(0x8005AB44u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2140);
    R(25) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 2128);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 2140), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005ABA4u, 0x802DC780u, 0);
    R(5) = (R(29) + 5084);
    R(4) = (R(29) + 5096);
    R(3) = (R(29) + 5108);
    R(11) = ld32(base, (R(29) + 5084));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6288);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5096));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5108));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 188), R(11));
    st32(base, (f + 192), R(10));
    st32(base, (f + 196), R(9));
    st32(base, (f + 200), R(8));
    st32(base, (f + 204), R(7));
    st32(base, (f + 208), R(6));
    st32(base, (f + 212), R(5));
    st32(base, (f + 216), R(4));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x8005AC00u, 0x8004D7C0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2204);
    GM_CALLV(0x8005AC10u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2204);
    R(25) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 2192);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 2204), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AC70u, 0x802DC780u, 0);
    R(5) = (R(29) + 5120);
    R(4) = (R(29) + 5132);
    R(3) = (R(29) + 5144);
    R(11) = ld32(base, (R(29) + 5120));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6328);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5132));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5144));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 152), R(11));
    st32(base, (f + 156), R(10));
    st32(base, (f + 160), R(9));
    st32(base, (f + 164), R(8));
    st32(base, (f + 168), R(7));
    st32(base, (f + 172), R(6));
    st32(base, (f + 176), R(5));
    st32(base, (f + 180), R(4));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x8005ACCCu, 0x8004D7D0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2268);
    GM_CALLV(0x8005ACDCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2268);
    R(25) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 2256);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 2268), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AD3Cu, 0x802DC780u, 0);
    R(5) = (R(29) + 5156);
    R(4) = (R(29) + 5168);
    R(3) = (R(29) + 5180);
    R(11) = ld32(base, (R(29) + 5156));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6364);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5168));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5180));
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
    GM_CALLV(0x8005AD98u, 0x8004D7E0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2332);
    GM_CALLV(0x8005ADA8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2332);
    R(25) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 2320);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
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
    st32(base, (R(28) + 2332), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AE08u, 0x802DC780u, 0);
    R(5) = (R(29) + 5192);
    R(4) = (R(29) + 5204);
    R(3) = (R(29) + 5216);
    R(11) = ld32(base, (R(29) + 5192));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6396);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5204));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5216));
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
    GM_CALLV(0x8005AE64u, 0x8004D7F0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2396);
    GM_CALLV(0x8005AE74u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2396);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 2384);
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
    st32(base, (R(28) + 2396), R(30));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x8005AED4u, 0x802DC780u, 0);
    R(5) = (R(29) + 5228);
    R(4) = (R(29) + 5240);
    R(3) = (R(29) + 5252);
    R(11) = ld32(base, (R(29) + 5228));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6436);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5240));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5252));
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
    GM_CALLV(0x8005AF30u, 0x8004D800u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2460);
    GM_CALLV(0x8005AF40u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2460);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 2448);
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
    st32(base, (R(28) + 2460), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x8005AFA0u, 0x802DC780u, 0);
    R(5) = (R(29) + 5264);
    R(4) = (R(29) + 5276);
    R(3) = (R(29) + 5288);
    R(11) = ld32(base, (R(29) + 5264));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 6472);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 5276));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 5288));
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
    GM_CALLV(0x8005AFFCu, 0x8004D810u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 2524);
    GM_CALLV(0x8005B00Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 2524);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -20240);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 2512);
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
    st32(base, (R(28) + 2524), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x8005B06Cu, 0x802DC780u, 0);
    R(11) = (f + 1376);
    R(0) = lr;
}


/* daPlBase_c::initializeState_Slip (fn_800480D0, 152 bytes) */
static void pb_initializeState_Slip_480d0(GM_CTX) {
    GM_FN(0x800480D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(31) = (0 + 0);
    R(30) = R(3) |R(3);
    st32(base, (R(3) + 5284), R(31));
    R(4) = ld32(base, (R(3) + 3560));
    { uint32_t ea_ = (R(5) + 308); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(4) + 4));
    R(4) = (0 + 22);
    { uint32_t ea_ = (R(5) + 312); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80048120u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048128u, 0x8004B460u, 0);
    R(0) = (0 + 8);
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[1].d); }
    R(3) = R(30) |R(30);
    R(4) = (0 + 48);
    st32(base, (R(30) + 5288), R(0));
    st8(base, (R(30) + 1168), R(31));
    GM_CALLV(0x80048144u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 151);
    GM_CALLV(0x80048150u, 0x80056C70u, 0);
    R(0) = lr;
}

/* daPlBase_c::finalizeState_Slip (fn_80048170, 68 bytes) */
static void pb_finalizeState_Slip_48170(GM_CTX) {
    GM_FN(0x80048170); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 48);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004818Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x80048198u, 0x80056CB0u, 0);
    R(0) = (0 + 0);
    st16(base, (R(31) + 256), R(0));
    R(0) = lr;
}

/* daPlBase_c::executeState_Slip (fn_800481C0, 560 bytes) */
static void pb_executeState_Slip_481c0(GM_CTX) {
    GM_FN(0x800481C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x800481DCu, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x800481F0u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x800481F8u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80048200u, 0x8004C450u, 0);
    R(3) = (R(31) + 1168);
    GM_CALLV(0x80048208u, 0x800483F0u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(4) = (0 + 0);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048258; }
    R(4) = ld8(base, (R(31) + 840));
    R(3) = (R(31) + 492);
    GM_CALLV(0x80048224u, 0x800708C0u, 0);
    R(3) = (int16_t)R(3);
    R(0) = (0 + 0x43300000u);
    R(3) = R(3) ^ 0x80000000u;
    st32(base, (f + 12), R(3));
    { uint32_t ea_ = (R(2) + -30664); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 8), R(0));
    { uint32_t ea_ = (R(2) + -30696); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 20));
L_80048258:;
    R(3) = (R(31) + 256);
    R(4) = (int16_t)R(4);
    R(5) = (0 + 4);
    R(6) = (0 + 8192);
    R(7) = (0 + 256);
    GM_CALLV(0x80048270u, 0x8015F200u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80048284u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(30) = R(3) |R(3);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800482A0; }
    R(0) = (0 + 9);
    st8(base, (R(31) + 1168), R(0));
    goto L_800482E4;
L_800482A0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x800482A8u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800483D8; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800482E4; }
    R(0) = ld8(base, (R(31) + 1168));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800482E4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x800482CCu, 0x8004B380u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800482E4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x800482E0u, 0x800488F0u, 0);
    goto L_800483D8;
L_800482E4:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048304; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80048370; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_800483B4; }
    goto L_800483D8;
L_80048304:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80048354; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80048318u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048330; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80048328u, 0x8005E4E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048354; }
L_80048330:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x80048350u, ctx->ctr, 0);
    goto L_800483D8;
L_80048354:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 924));
    ctx->ctr = R(12);
    GM_CALLV(0x8004836Cu, ctx->ctr, 0);
    goto L_800483D8;
L_80048370:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(31) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80048388u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800483D8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17308);
    ctx->ctr = R(12);
    GM_CALLV(0x800483B0u, ctx->ctr, 0);
    goto L_800483D8;
L_800483B4:;
    R(3) = ld32(base, (R(31) + 3560));
    R(3) = ld32(base, (R(3) + 4));
    R(3) = (R(3) + 40);
    GM_CALLV(0x800483C4u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800483D8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x800483D8u, 0x800488F0u, 0);
L_800483D8:;
    R(0) = lr;
}

/* fn_800483F0 (fn_800483F0, 28 bytes) */
static void pb_m_483f0(GM_CTX) {
    R(4) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(4);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048404; }
    R(0) = (R(4) + -1);
    st8(base, (R(3) + 0), R(0));
L_80048404:;
    R(3) = ld8(base, (R(3) + 0));
}

/* fn_80048630 (fn_80048630, 704 bytes) */
static void pb_m_48630(GM_CTX) {
    GM_FN(0x80048630); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(4) = (0 + 48);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8004865Cu, 0x80056C70u, 0);
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8004868C; }
    R(0) = ld32(base, (R(30) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_80048684; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048680u, 0x800536A0u, 0);
    goto L_8004868C;
L_80048684:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004868Cu, 0x800536B0u, 0);
L_8004868C:;
    R(0) = ld32(base, (R(30) + 4316));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048714; }
    R(4) = (int16_t)ld16(base, (R(30) + 4394));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80048714; }
    R(3) = (int16_t)ld16(base, (R(30) + 4396));
    R(0) = (int16_t)ld16(base, (R(30) + 4398));
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 1))) { goto L_80048714; }
    R(0) = ld32(base, (R(30) + 4308));
    R(3) = (f + 10);
    { uint32_t ea_ = (R(30) + 268); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(0) = R(0) & 0xFFFFFFFEu;
    st32(base, (R(30) + 4308), R(0));
    st16(base, (f + 10), R(4));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x800486DCu, 0x80237C40u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[31].d); }
    R(0) = (int16_t)ld16(base, (R(30) + 4394));
    R(3) = (f + 8);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -30656); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80048704u, 0x80237BD0u, 0);
    ctx->f[0].u = ctx->f[31].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80048714:;
    R(3) = ld32(base, (R(30) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_800488A0; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80048748; }
    R(0) = R(3) & 0x80000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048748; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048744u, 0x800485A0u, 0);
    goto L_800488D0;
L_80048748:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048750u, 0x8004B160u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80048764; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048760u, 0x80048550u, 0);
    goto L_800488D0;
L_80048764:;
    R(0) = ld32(base, (R(30) + 4312));
    R(0) = R(0) & 0x80u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80048844; }
    R(3) = (0 + 3);
    R(0) = (0 + 8);
    st32(base, (R(30) + 1164), R(3));
    R(3) = R(30) |R(30);
    st32(base, (R(30) + 5288), R(0));
    GM_CALLV(0x80048788u, 0x8004B460u, 0);
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (R(30) + 492);
    R(4) = ld8(base, (R(30) + 840));
    GM_CALLV(0x80048798u, 0x80070820u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800488D0; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800487B8; }
    { uint32_t ea_ = (R(2) + -30652); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_800487B8:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80048814; }
    { uint32_t ea_ = (R(30) + 408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800487EC; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((CR_BIT(ctx, 2))) { goto L_8004880C; }
L_800487EC:;
    { uint32_t ea_ = (R(30) + 408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80048814; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80048814; }
L_8004880C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048814u, 0x80048550u, 0);
L_80048814:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_800488D0; }
    R(4) = ld8(base, (R(30) + 840));
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048830u, 0x800557E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800488D0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048840u, 0x80048550u, 0);
    goto L_800488D0;
L_80048844:;
    R(0) = ld32(base, (R(30) + 1164));
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st32(base, (R(30) + 5288), R(3));
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_800488D0; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30648); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_800488D0; }
    R(3) = (R(30) + 3748);
    GM_CALLV(0x80048880u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80048894; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80048890u, 0x800484B0u, 0);
    goto L_800488D0;
L_80048894:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004889Cu, 0x80048410u, 0);
    goto L_800488D0;
L_800488A0:;
    R(0) = ld32(base, (R(30) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800488C4; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 152);
    GM_CALLV(0x800488C0u, 0x80056C70u, 0);
    goto L_800488D0;
L_800488C4:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 152);
    GM_CALLV(0x800488D0u, 0x80056CB0u, 0);
L_800488D0:;
    R(0) = lr;
}

/* daPlBase_c::initializeState_AnimePlay (fn_8004AA60, 28 bytes) */
static void pb_initializeState_AnimePlay_4aa60(GM_CTX) {
    R(0) = ld32(base, (R(3) + 5280));
    st32(base, (R(3) + 1776), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) return;
    R(4) = (0 + 3);
    GM_TAIL(0x80056C70u, 0); return;
}

/* daPlBase_c::finalizeState_AnimePlay (fn_8004AA80, 60 bytes) */
static void pb_finalizeState_AnimePlay_4aa80(GM_CTX) {
    GM_FN(0x8004AA80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004AA9Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 36);
    GM_CALLV(0x8004AAA8u, 0x80056CB0u, 0);
    R(0) = lr;
}

/* daPlBase_c::executeState_AnimePlay (fn_8004AAC0, 180 bytes) */
static void pb_executeState_AnimePlay_4aac0(GM_CTX) {
    GM_FN(0x8004AAC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8004AAE4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8004AB00u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004AB08u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004AB10u, 0x8004C450u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x8004AB1Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004AB40; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 884));
    ctx->ctr = R(12);
    GM_CALLV(0x8004AB38u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004AB60; }
L_8004AB40:;
    R(0) = ld32(base, (R(31) + 1776));
    R(4) = (0 + 0x802F0000u);
    R(4) = (R(4) + -5512);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x8004AB5Cu, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
L_8004AB60:;
    R(0) = lr;
}

/* fn_8004AC10 (fn_8004AC10, 124 bytes) */
static void pb_m_4ac10(GM_CTX) {
    GM_FN(0x8004AC10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004AC78; }
    R(3) = ld32(base, (R(3) + 3560));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    R(4) = (0 + 147);
    { uint32_t ea_ = (R(5) + 1808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1812); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004AC60u, ctx->ctr, 0);
    R(5) = ld32(base, (R(31) + 5284));
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    R(0) = (R(5) + 1);
    st32(base, (R(31) + 5284), R(0));
    GM_CALLV(0x8004AC78u, 0x80056CB0u, 0);
L_8004AC78:;
    R(0) = lr;
}

/* daPlBase_c::checkSlipEndKey (fn_8004B380, 224 bytes) */
static void pb_checkSlipEndKey_4b380(GM_CTX) {
    GM_FN(0x8004B380); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004B448; }
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8004B3A8u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B430; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x8004B3B8u, 0x80070760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B3D8; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004B3C8u, 0x8005E4D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B430; }
    R(3) = (0 + 1);
    goto L_8004B44C;
L_8004B3D8:;
    R(3) = (R(31) + 492);
    GM_CALLV(0x8004B3E0u, 0x80070760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8004B430; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004B3F0u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B408; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x8004B400u, 0x800707E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B428; }
L_8004B408:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004B410u, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B430; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x8004B420u, 0x800707E0u, 0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004B430; }
L_8004B428:;
    R(3) = (0 + 1);
    goto L_8004B44C;
L_8004B430:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8004B438u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004B448; }
    R(3) = (0 + 1);
    goto L_8004B44C;
L_8004B448:;
    R(3) = (0 + 0);
L_8004B44C:;
    R(0) = lr;
}

/* daPlBase_c::setSlipSE (fn_8004CA60, 208 bytes) */
static void pb_setSlipSE_4ca60(GM_CTX) {
    GM_FN(0x8004CA60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = ld32(base, (R(3) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CAA4; }
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 286);
    R(6) = (0 + 0);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(5) = ld32(base, (f + 12));
    R(5) = (int16_t)R(5);
    GM_CALLV(0x8004CAA0u, 0x80057FD0u, 0);
    goto L_8004CB20;
L_8004CAA4:;
    R(0) = ld8(base, (R(13) + -23031));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8004CB04; }
    R(8) = (0 + 0x80350000u);
    R(9) = (0 + 229);
    R(6) = (R(8) + 18116);
    R(5) = (0 + 233);
    R(7) = (0 + 232);
    R(4) = (0 + 231);
    R(0) = (0 + 1);
    st32(base, (R(8) + 18116), R(9));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st32(base, (R(6) + 12), R(4));
    st32(base, (R(6) + 16), R(9));
    st32(base, (R(6) + 20), R(9));
    st32(base, (R(6) + 24), R(9));
    st32(base, (R(6) + 28), R(5));
    st32(base, (R(6) + 32), R(9));
    st32(base, (R(6) + 36), R(5));
    st32(base, (R(6) + 40), R(9));
    st32(base, (R(6) + 44), R(9));
    st32(base, (R(6) + 48), R(9));
    st8(base, (R(13) + -23031), R(0));
L_8004CB04:;
    R(0) = ld32(base, (R(3) + 4380));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18116);
    R(5) = (0 + 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x8004CB20u, 0x80057F60u, 0);
L_8004CB20:;
    R(0) = lr;
}

/* daPlBase_c::setSlipSmokeEffect (fn_8004CF20, 164 bytes) */
static void pb_setSlipSmokeEffect_4cf20(GM_CTX) {
    GM_FN(0x8004CF20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4380));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8004CF4C; }
    R(4) = (R(3) + 2080);
    GM_CALLV(0x8004CF48u, 0x8004CE70u, 0);
    goto L_8004CFB0;
L_8004CF4C:;
    R(3) = ld32(base, (R(3) + 3560));
    R(4) = (f + 8);
    R(5) = (0 + 1);
    R(3) = ld32(base, (R(3) + 4));
    GM_CALLV(0x8004CF60u, 0x800D5790u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    R(4) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004CF74; }
    R(4) = (0 + 1);
L_8004CF74:;
    R(0) = ld32(base, (R(31) + 4380));
    R(5) = (0 + 0x80300000u);
    R(3) = ld8(base, (R(31) + 909));
    R(5) = (R(5) + 32536);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(0);
    R(3) = (int8_t)R(3);
    R(5) = ld32(base, (R(4) + R(0)));
    R(4) = (R(31) + 2080);
    R(7) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    GM_CALLV(0x8004CFB0u, 0x8008FC80u, 0);
L_8004CFB0:;
    R(0) = lr;
}

/* fn_8004D820 (fn_8004D820, 16 bytes) */
static void pb_m_4d820(GM_CTX) {
    R(4) = (0 + 0x80350000u);
    R(5) = (0 + 0);
    R(4) = (R(4) + 18540);
    GM_TAIL(0x8004E290u, 0); return;
}

/* daPlBase_c::initialDokanRight (fn_8004D840, 16 bytes) */
static void pb_initialDokanRight_4d840(GM_CTX) {
    R(4) = (0 + 0x80350000u);
    R(5) = (0 + 0);
    R(4) = (R(4) + 18604);
    GM_TAIL(0x8004E290u, 0); return;
}

/* daPlBase_c::initialSlip (fn_8004D9C0, 88 bytes) */
static void pb_initialSlip_4d9c0(GM_CTX) {
    GM_FN(0x8004D9C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 62);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004D9DCu, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 920));
    ctx->ctr = R(12);
    GM_CALLV(0x8004D9F0u, ctx->ctr, 0);
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 18412);
    R(5) = (0 + 1);
    GM_CALLV(0x8004DA04u, 0x8004E290u, 0);
    R(0) = lr;
}

/* daPlBase_c::initialTorideBoss (fn_8004DA30, 64 bytes) */
static void pb_initialTorideBoss_4da30(GM_CTX) {
    GM_FN(0x8004DA30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 620));
    ctx->ctr = R(12);
    GM_CALLV(0x8004DA54u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004DA5Cu, 0x80051E70u, 0);
    R(0) = lr;
}

/* daPlBase_c::initializeState_DemoWait (fn_8004E7B0, 92 bytes) */
static void pb_initializeState_DemoWait_4e7b0(GM_CTX) {
    GM_FN(0x8004E7B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8004E7D4u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E7F0; }
    R(3) = (0 + 1);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5208), R(3));
    st32(base, (R(31) + 5212), R(0));
    goto L_8004E7F8;
L_8004E7F0:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 5208), R(0));
L_8004E7F8:;
    R(0) = lr;
}

/* daPlBase_c::finalizeState_DemoWait (fn_8004E810, 4 bytes) */
static void pb_finalizeState_DemoWait_4e810(GM_CTX) {

}

/* daPlBase_c::executeState_DemoWait (fn_8004E820, 252 bytes) */
static void pb_executeState_DemoWait_4e820(GM_CTX) {
    GM_FN(0x8004E820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8004E848u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8004E908; }
    R(0) = ld32(base, (R(31) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E870; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004E89C; }
    goto L_8004E908;
L_8004E870:;
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8004E880u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E908; }
    R(3) = (0 + 1);
    R(0) = (0 + 10);
    st32(base, (R(31) + 5208), R(3));
    st32(base, (R(31) + 5212), R(0));
    goto L_8004E908;
L_8004E89C:;
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004E908; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8004E8B0u, 0x8005D0D0u, 0);
    R(0) = ld32(base, (R(31) + 5204));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004E8C8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004E8F4; }
    goto L_8004E908;
L_8004E8C8:;
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 18284);
    R(5) = (0 + 0);
    GM_CALLV(0x8004E8DCu, 0x8004E290u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004E8E4u, 0x8004DE50u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8004E8F0u, 0x800543E0u, 0);
    goto L_8004E908;
L_8004E8F4:;
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 19436);
    R(5) = (0 + 4);
    GM_CALLV(0x8004E908u, 0x8004E290u, 0);
L_8004E908:;
    R(0) = lr;
}

/* daPlBase_c::initDemoInDokanLR (fn_8004EFD0, 300 bytes) */
static void pb_initDemoInDokanLR_4efd0(GM_CTX) {
    GM_FN(0x8004EFD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(31) = R(4) |R(4);
    R(4) = (0 + 131);
    R(30) = R(3) |R(3);
    R(6) = ld32(base, (R(3) + 3560));
    { uint32_t ea_ = (R(5) + 1616); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(6) + 4));
    { uint32_t ea_ = (R(5) + 1620); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F01Cu, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 42);
    GM_CALLV(0x8004F028u, 0x80056C70u, 0);
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F044; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F054;
L_8004F044:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
L_8004F054:;
    R(0) = ld8(base, (R(30) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F068; }
    { uint32_t ea_ = (R(2) + -30500); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_8004F07C;
L_8004F068:;
    R(0) = ld32(base, (R(30) + 5204));
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + -5312);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_8004F07C:;
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F088; }
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
L_8004F088:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    { uint32_t ea_ = (R(30) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1024); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 1020); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 1028); stfs(base, ea_, ctx->f[2].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_8004F0B8; }
    R(0) = (0 + 1);
    st8(base, (R(30) + 840), R(0));
    goto L_8004F0C0;
L_8004F0B8:;
    R(0) = (0 + 0);
    st8(base, (R(30) + 840), R(0));
L_8004F0C0:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = ld8(base, (R(30) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F0D8u, ctx->ctr, 0);
    st16(base, (R(30) + 258), R(3));
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004F0E4u, 0x8004E980u, 0);
    R(0) = lr;
}

/* daPlBase_c::initializeState_DemoInDokanD (fn_8004F130, 8 bytes) */
static void pb_initializeState_DemoInDokanD_4f130(GM_CTX) {
    R(4) = (0 + 1);
    GM_TAIL(0x8004EDE0u, 0); return;
}

/* daPlBase_c::finalizeState_DemoInDokanD (fn_8004F140, 4 bytes) */
static void pb_finalizeState_DemoInDokanD_4f140(GM_CTX) {
    GM_TAIL(0x8004EA20u, 0); return;
}

/* daPlBase_c::executeState_DemoInDokanD (fn_8004F150, 8 bytes) */
static void pb_executeState_DemoInDokanD_4f150(GM_CTX) {
    R(4) = (0 + 1);
    GM_TAIL(0x8004EA80u, 0); return;
}

/* daPlBase_c::initializeState_DemoInDokanR (fn_8004F190, 8 bytes) */
static void pb_initializeState_DemoInDokanR_4f190(GM_CTX) {
    R(4) = (0 + 3);
    GM_TAIL(0x8004EFD0u, 0); return;
}

/* daPlBase_c::finalizeState_DemoInDokanR (fn_8004F1A0, 4 bytes) */
static void pb_finalizeState_DemoInDokanR_4f1a0(GM_CTX) {
    GM_TAIL(0x8004EA20u, 0); return;
}

/* daPlBase_c::executeState_DemoInDokanR (fn_8004F1B0, 8 bytes) */
static void pb_executeState_DemoInDokanR_4f1b0(GM_CTX) {
    R(4) = (0 + 3);
    GM_TAIL(0x8004EA80u, 0); return;
}

/* daPlBase_c::initDemoOutDokanUD (fn_8004F740, 280 bytes) */
static void pb_initDemoOutDokanUD_4f740(GM_CTX) {
    GM_FN(0x8004F740); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80350000u);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    st8(base, (R(3) + 1048), R(4));
    R(4) = (R(5) + 16988);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F77Cu, ctx->ctr, 0);
    R(3) = ld32(base, (R(30) + 3560));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(2) + -30592); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(2) + -30484); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F7A4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(30) + 1044));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F7D0; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F7C4; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1060); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F804;
L_8004F7C4:;
    { uint32_t ea_ = (R(2) + -30480); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1060); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F804;
L_8004F7D0:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F7E4; }
    { uint32_t ea_ = (R(2) + -30488); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1060); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F804;
L_8004F7E4:;
    R(0) = ld8(base, (R(30) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F7FC; }
    { uint32_t ea_ = (R(2) + -30476); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1060); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F804;
L_8004F7FC:;
    { uint32_t ea_ = (R(2) + -30472); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1060); stfs(base, ea_, ctx->f[0].d); }
L_8004F804:;
    R(0) = ld32(base, (R(30) + 1044));
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    { uint32_t ea_ = (R(30) + 1064); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_8004F82C; }
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F82C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8004F82Cu, 0x8004E050u, 0);
L_8004F82C:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 640));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F840u, ctx->ctr, 0);
    R(0) = lr;
}

/* daPlBase_c::executeDemoOutDokanUD (fn_8004F860, 516 bytes) */
static void pb_executeDemoOutDokanUD_4f860(GM_CTX) {
    GM_FN(0x8004F860); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80350000u);
    R(31) = (R(31) + 16912);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F8A0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8004F948; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004FA08; }
    goto L_8004FA4C;
L_8004F8A0:;
    R(0) = ld8(base, (R(3) + 908));
    R(31) = (0 + 0);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F8E0; }
    { uint32_t ea_ = (R(2) + -30512); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(3) = (R(3) + 258);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(5) = ld32(base, (f + 12));
    R(5) = (int16_t)R(5);
    GM_CALLV(0x8004F8D0u, 0x8015F340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F914; }
    R(31) = (0 + 1);
    goto L_8004F914;
L_8004F8E0:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = ld8(base, (R(3) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F8F4u, ctx->ctr, 0);
    R(0) = R(3) |R(3);
    R(3) = (R(30) + 258);
    R(4) = (int16_t)R(0);
    R(5) = (0 + 8192);
    GM_CALLV(0x8004F908u, 0x8015F340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004F914; }
    R(31) = (0 + 1);
L_8004F914:;
    { uint32_t ea_ = (R(2) + -30732); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 1064); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004F924u, 0x8004F1C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FA4C; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8004FA4C; }
    R(3) = (0 + 1);
    R(0) = (0 + 10);
    st32(base, (R(30) + 5208), R(3));
    st32(base, (R(30) + 5212), R(0));
    goto L_8004FA4C;
L_8004F948:;
    { uint32_t ea_ = (R(2) + -30580); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1060); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004F954u, 0x8004F240u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FA4C; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 94);
    GM_CALLV(0x8004F968u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(30) + 1044));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8004F980; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8004F994; }
    goto L_8004F9E4;
L_8004F980:;
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 2268);
    R(5) = (0 + 0);
    GM_CALLV(0x8004F990u, 0x8004E290u, 0);
    goto L_8004FA4C;
L_8004F994:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 187);
    GM_CALLV(0x8004F9A0u, 0x80056C70u, 0);
    R(0) = ld8(base, (R(30) + 1048));
    R(3) = (0 + 0);
    st8(base, (R(30) + 911), R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8004F9C8; }
    { uint32_t ea_ = (R(2) + -30468); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1024); stfs(base, ea_, ctx->f[0].d); }
    goto L_8004F9D8;
L_8004F9C8:;
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30468); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 1024); stfs(base, ea_, ctx->f[0].d); }
L_8004F9D8:;
    R(0) = (0 + 2);
    st32(base, (R(30) + 5208), R(0));
    goto L_8004FA4C;
L_8004F9E4:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 292));
    ctx->ctr = R(12);
    GM_CALLV(0x8004F9FCu, ctx->ctr, 0);
    R(0) = (0 + 3);
    st32(base, (R(30) + 5208), R(0));
    goto L_8004FA4C;
L_8004FA08:;
    { uint32_t ea_ = (R(3) + 1024); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 176);
    { uint32_t ea_ = (R(2) + -30732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8004FA18u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8004FA4C; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 76);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8004FA3Cu, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 2140);
    R(5) = (0 + 1);
    GM_CALLV(0x8004FA4Cu, 0x8004E290u, 0);
L_8004FA4C:;
    R(0) = lr;
}

/* daPlBase_c::initializeState_DemoOutDokanD (fn_8004FEA0, 8 bytes) */
static void pb_initializeState_DemoOutDokanD_4fea0(GM_CTX) {
    R(4) = (0 + 1);
    GM_TAIL(0x8004F740u, 0); return;
}

/* daPlBase_c::executeState_DemoOutDokanD (fn_8004FEC0, 4 bytes) */
static void pb_executeState_DemoOutDokanD_4fec0(GM_CTX) {
    GM_TAIL(0x8004F860u, 0); return;
}

/* daPlBase_c::startControlDemo (fn_80051E70, 128 bytes) */
static void pb_startControlDemo_51e70(GM_CTX) {
    GM_FN(0x80051E70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 4);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80051E8Cu, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80051E9C; }
    R(3) = (0 + 1);
    goto L_80051EDC;
L_80051E9C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80051EA8u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80051ECC; }
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 19436);
    R(5) = (0 + 0);
    GM_CALLV(0x80051EC4u, 0x8004E290u, 0);
    R(3) = (0 + 1);
    goto L_80051EDC;
L_80051ECC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 113);
    GM_CALLV(0x80051ED8u, 0x80056C70u, 0);
    R(3) = (0 + 0);
L_80051EDC:;
    R(0) = lr;
}

/* daPlBase_c::endControlDemo (fn_80051EF0, 64 bytes) */
static void pb_endControlDemo_51ef0(GM_CTX) {
    GM_FN(0x80051EF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 114);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80051F0Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80051F1C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80051F1Cu, 0x8004E1A0u, 0);
L_80051F1C:;
    R(0) = lr;
}

/* daPlBase_c::isBossDemoLand (fn_80052470, 132 bytes) */
static void pb_isBossDemoLand_52470(GM_CTX) {
    GM_FN(0x80052470); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80052498; }
    R(3) = (0 + 0);
    goto L_800524E0;
L_80052498:;
    R(4) = (0 + 20);
    GM_CALLV(0x800524A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800524D4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 78);
    GM_CALLV(0x800524B4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_800524D4; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_800524D4; }
    R(0) = ld32(base, (R(31) + 1128));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_800524DC; }
L_800524D4:;
    R(3) = (0 + 0);
    goto L_800524E0;
L_800524DC:;
    R(3) = (0 + 1);
L_800524E0:;
    R(0) = lr;
}

/* daPlBase_c::initializeState_DemoControl (fn_80052730, 312 bytes) */
static void pb_initializeState_DemoControl_52730(GM_CTX) {
    GM_FN(0x80052730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 95);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80052750u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80052764; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 95);
    GM_CALLV(0x80052764u, 0x80056CB0u, 0);
L_80052764:;
    R(3) = (R(30) + 3748);
    R(4) = (0 + 7);
    GM_CALLV(0x80052770u, 0x8005E3B0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 114);
    GM_CALLV(0x8005277Cu, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 113);
    GM_CALLV(0x80052788u, 0x80056CB0u, 0);
    R(31) = (0 + 0);
    st8(base, (R(30) + 5216), R(31));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 656));
    ctx->ctr = R(12);
    GM_CALLV(0x800527A4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(30) + 5204));
    st8(base, (R(30) + 1012), R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_800527D0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_800527E8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if ((CR_BIT(ctx, 2))) { goto L_80052830; }
    goto L_80052850;
L_800527D0:;
    R(0) = (0 + 60);
    st32(base, (R(30) + 5212), R(0));
    R(3) = R(30) |R(30);
    R(4) = (0 + 122);
    GM_CALLV(0x800527E4u, 0x80056C70u, 0);
    goto L_80052850;
L_800527E8:;
    R(4) = ld8(base, (R(30) + 840));
    R(0) = (0 + 150);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -30564); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(30) + 1104); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(2) + -30536); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1116); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(30) + 1120), R(4));
    st32(base, (R(30) + 1124), R(0));
    GM_CALLV(0x80052818u, 0x80052500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80052850; }
    R(0) = ld32(base, (R(30) + 1120));
    R(0) = R(0) ^ 0x1u;
    st32(base, (R(30) + 1120), R(0));
    goto L_80052850;
L_80052830:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80052848; }
    st32(base, (R(30) + 1120), R(31));
    goto L_80052850;
L_80052848:;
    R(0) = (0 + 1);
    st32(base, (R(30) + 1120), R(0));
L_80052850:;
    R(0) = lr;
}

/* daPlBase_c::finalizeState_DemoControl (fn_80052880, 124 bytes) */
static void pb_finalizeState_DemoControl_52880(GM_CTX) {
    GM_FN(0x80052880); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 7);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x800528A0u, 0x8005E460u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 114);
    GM_CALLV(0x800528ACu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 116);
    GM_CALLV(0x800528B8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 99);
    GM_CALLV(0x800528C4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 115);
    GM_CALLV(0x800528D0u, 0x80056CB0u, 0);
    R(0) = ld8(base, (R(31) + 1012));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_800528E8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x800528E8u, 0x80056CB0u, 0);
L_800528E8:;
    R(0) = lr;
}

/* fn_80052EF0 (fn_80052EF0, 236 bytes) */
static void pb_m_52ef0(GM_CTX) {
    GM_FN(0x80052EF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(12) = ld32(base, (R(3) + 5144));
    R(27) = R(3) |R(3);
    R(28) = R(4) |R(4);
    R(29) = R(5) |R(5);
    R(12) = ld32(base, (R(12) + 40));
    R(30) = R(6) |R(6);
    ctx->ctr = R(12);
    R(3) = (R(3) + 5144);
    GM_CALLV(0x80052F28u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(31) = (0 + 0x80350000u);
    R(4) = (R(31) + 19308);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80052F40u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80052FC4; }
    R(0) = rotl32(R(30), 8) & 0xFF00u;
    R(3) = R(27) |R(27);
    R(4) = (R(31) + 19308);
    R(5) = R(28) |R(0);
    GM_CALLV(0x80052F5Cu, 0x8004E290u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
    st32(base, (R(27) + 5212), R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80052F74; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80052F88; }
    goto L_80052FC4;
L_80052F74:;
    R(3) = R(27) |R(27);
    R(4) = (0 + 196);
    R(5) = (0 + 0);
    GM_CALLV(0x80052F84u, 0x80057E70u, 0);
    goto L_80052FC4;
L_80052F88:;
    R(0) = (0 + 0);
    st8(base, (R(27) + 5216), R(0));
    R(3) = R(27) |R(27);
    R(4) = (0 + 60);
    GM_CALLV(0x80052F9Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80052FC4; }
    R(12) = ld32(base, (R(27) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(27) |R(27);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x80052FC4u, ctx->ctr, 0);
L_80052FC4:;
    R(11) = (f + 32);
    R(0) = lr;
}

/* daPlBase_c::initializeState_DemoNextGotoBlock (fn_80052FE0, 96 bytes) */
static void pb_initializeState_DemoNextGotoBlock_52fe0(GM_CTX) {
    GM_FN(0x80052FE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 7);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80053000u, 0x8005E3B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 118);
    GM_CALLV(0x8005300Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x80053018u, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 656));
    ctx->ctr = R(12);
    GM_CALLV(0x8005302Cu, ctx->ctr, 0);
    R(0) = lr;
}

/* daPlBase_c::executeState_DemoNextGotoBlock (fn_80053090, 140 bytes) */
static void pb_executeState_DemoNextGotoBlock_53090(GM_CTX) {
    GM_FN(0x80053090); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053108; }
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80053108; }
    R(3) = ld32(base, (R(3) + 5204));
    R(6) = (0 + 3);
    R(0) = rotl32(R(3), 24) & 0xFFu;
    R(5) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_800530D8; }
    R(6) = (0 + 5);
L_800530D8:;
    R(4) = ld32(base, (R(13) + -21688));
    R(3) = ld32(base, (R(13) + -22208));
    R(4) = ld8(base, (R(4) + 4622));
    GM_CALLV(0x800530E8u, 0x800CFCA0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 292));
    ctx->ctr = R(12);
    GM_CALLV(0x80053100u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5208), R(0));
L_80053108:;
    R(0) = lr;
}

/* daPlBase_c::setCcAtSlip (fn_800536A0, 8 bytes) */
static void pb_setCcAtSlip_536a0(GM_CTX) {
    R(4) = (0 + 5);
    GM_TAIL(0x80053650u, 0); return;
}

/* fn_800557E0 (fn_800557E0, 36 bytes) */
static void pb_m_557e0(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0x3FCu;
    R(4) = (R(2) + -30360);
    R(4) = ld32(base, (R(4) + R(0)));
    R(0) = ld32(base, (R(3) + 4308));
    R(3) = R(0) &R(4);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}


/* daPlBase_c::initializeState_WaitJump (fn_8004AFE0, 164 bytes) */
static void pb_initializeState_WaitJump_4afe0(GM_CTX) {
    GM_FN(0x8004AFE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 5);
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1084));
    ctx->ctr = R(12);
    GM_CALLV(0x8004B008u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 18);
    GM_CALLV(0x8004B014u, 0x80056C70u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x8004B020u, 0x8005E3B0u, 0);
    { uint32_t ea_ = (R(2) + -30728); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[3].d); }
    R(5) = (R(5) + 3488);
    R(3) = ld32(base, (R(31) + 3560));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 4));
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8004B054u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8004B06Cu, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(0) = lr;
}

/* daPlBase_c::executeState_WaitJump (fn_8004B0D0, 132 bytes) */
static void pb_executeState_WaitJump_4b0d0(GM_CTX) {
    GM_FN(0x8004B0D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8004B0E8u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8004B0FCu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004B104u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8004B10Cu, 0x8004C310u, 0);
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8004B140; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17180);
    ctx->ctr = R(12);
    GM_CALLV(0x8004B140u, ctx->ctr, 0);
L_8004B140:;
    R(0) = lr;
}

/* daPlBase_c::windScale (fn_8004C700, 116 bytes) */
static void pb_windScale_4c700(GM_CTX) {
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C718; }
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    R(0) = (0 + 1);
L_8004C718:;
    { uint32_t ea_ = (R(2) + -30640); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C72C; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_8004C738;
L_8004C72C:;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -30564); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[0].d);
L_8004C738:;
    { uint32_t ea_ = (R(2) + -30640); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8004C74C; }
    { uint32_t ea_ = (R(2) + -30728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_8004C75C;
L_8004C74C:;
    { uint32_t ea_ = (R(2) + -30732); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[0].d);
L_8004C75C:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8004C768; }
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
L_8004C768:;
    { uint32_t ea_ = (R(2) + -30560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
}

/* daPlBase_c::isEnablePressLR (fn_800565E0, 64 bytes) */
static void pb_isEnablePressLR_565e0(GM_CTX) {
    R(4) = ld32(base, (R(3) + 596));
    R(5) = ld32(base, (R(3) + 592));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80056618; }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80056618; }
    cr_cmp_u(ctx, 0, R(4), R(5));
    if ((CR_BIT(ctx, 2))) { goto L_80056610; }
    R(3) = ld32(base, (R(4) + 224));
    R(0) = ld32(base, (R(5) + 224));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80056618; }
L_80056610:;
    R(3) = (0 + 0);
    return;
L_80056618:;
    R(3) = (0 + 1);
}

/* daPlBase_c::setWaitJump (fn_80057B90, 148 bytes) */
static void pb_setWaitJump_57b90(GM_CTX) {
    GM_FN(0x80057B90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    ctx->f[31].u = ctx->f[1].u;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80057BB4u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80057BD0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80057BC8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80057BD8; }
L_80057BD0:;
    R(3) = (0 + 0);
    goto L_80057C08;
L_80057BD8:;
    { uint32_t ea_ = (R(2) + -30728); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80350000u);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 18012);
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[31].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80057C04u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_80057C08:;
    R(0) = lr;
}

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
E(fn_800460D0, 4) { pb_daPlBase_c_460d0(GM_PASS); }
E(fn_800467C0, 4) { pb_daPlBase_c_467c0(GM_PASS); }
E(fn_80046AB0, 4) { pb_preExecute_46ab0(GM_PASS); }
E(fn_80046BB0, 4) { pb_execute_46bb0(GM_PASS); }
E(fn_80046FC0, 4) { pb_postExecute_46fc0(GM_PASS); }
E(fn_80047630, 4) { pb_walkAction_Move_47630(GM_PASS); }
E(fn_80047800, 4) { pb_calcSpeedOnIceLift_47800(GM_PASS); }
E(fn_80047A00, 4) { pb_finalizeState_Jump_47a00(GM_PASS); }
E(fn_80047AC0, 4) { pb_executeState_Jump_47ac0(GM_PASS); }
E(fn_80047C40, 4) { pb_initializeState_Fall_47c40(GM_PASS); }
E(fn_80047DC0, 4) { pb_setCancelCrouch_47dc0(GM_PASS); }
E(fn_80047F10, 4) { pb_checkStandUpRoof_47f10(GM_PASS); }
E(fn_800488F0, 4) { pb_changeActionSlipEnd_488f0(GM_PASS); }
E(fn_80048A60, 4) { pb_checkTurn_48a60(GM_PASS); }
E(fn_80048C70, 4) { pb_setHipAttackEffect_48c70(GM_PASS); }
E(fn_80049050, 4) { pb_setHipAttack_StandNormal_49050(GM_PASS); }
E(fn_80049270, 4) { pb_HipAction_AttackFall_49270(GM_PASS); }
E(fn_80049540, 4) { pb_HipAction_StandNormal_49540(GM_PASS); }
E(fn_80049880, 4) { pb_finalizeState_HipAttack_49880(GM_PASS); }
E(fn_80049940, 4) { pb_executeState_HipAttack_49940(GM_PASS); }
E(fn_80049C70, 4) { pb_setPlayerJumpDai_49c70(GM_PASS); }
E(fn_80049E10, 4) { pb_initializeState_PlayerJumpDai_49e10(GM_PASS); }
E(fn_80049FA0, 4) { pb_executeState_PlayerJumpDai_49fa0(GM_PASS); }
E(fn_8004A6A0, 4) { pb_setCloudOn_4a6a0(GM_PASS); }
E(fn_8004A790, 4) { pb_cancelCloudOn_4a790(GM_PASS); }
E(fn_8004A7B0, 4) { pb_getCloudPos_4a7b0(GM_PASS); }
E(fn_8004A830, 4) { pb_initializeState_Cloud_4a830(GM_PASS); }
E(fn_8004A8C0, 4) { pb_finalizeState_Cloud_4a8c0(GM_PASS); }
E(fn_8004A920, 4) { pb_updateCloudMove_4a920(GM_PASS); }
E(fn_8004B640, 4) { pb_setSandMoveSpeed_4b640(GM_PASS); }
E(fn_8004B730, 4) { pb_moveSpeedSet_4b730(GM_PASS); }
E(fn_8004B9A0, 4) { pb_simpleMoveSpeedSet_4b9a0(GM_PASS); }
E(fn_8004BAC0, 4) { pb_slipPowerSet_4bac0(GM_PASS); }
E(fn_8004BC80, 4) { pb_normalPowerSet_4bc80(GM_PASS); }
E(fn_8004BF80, 4) { pb_getPowerChangeSpeedData_4bf80(GM_PASS); }
E(fn_8004C0D0, 4) { pb_getTurnPower_4c0d0(GM_PASS); }
E(fn_8004C1E0, 4) { pb_icePowerChange_4c1e0(GM_PASS); }
E(fn_8004C310, 4) { pb_airPowerSet_4c310(GM_PASS); }
E(fn_8004C560, 4) { pb_setButtonJumpGravity_4c560(GM_PASS); }
E(fn_8004C620, 4) { pb_setNormalJumpGravity_4c620(GM_PASS); }
E(fn_8004C780, 4) { pb_calcWindSpeed_4c780(GM_PASS); }
E(fn_8004C990, 4) { pb_setLandSE_4c990(GM_PASS); }
E(fn_8004CB30, 4) { pb_setLandSmokeEffect_4cb30(GM_PASS); }
E(fn_8004CC10, 4) { pb_setLandSmokeEffectLight_4cc10(GM_PASS); }
E(fn_8004CE70, 4) { pb_setSlipOnWaterEffect_4ce70(GM_PASS); }
E(fn_8004D040, 4) { pb_setTurnSmokeEffect_4d040(GM_PASS); }
E(fn_8004D260, 4) { pb_setRunFootEffect_4d260(GM_PASS); }
E(fn_8004D350, 4) { pb_setSandEffect_4d350(GM_PASS); }
E(fn_8004D5C0, 4) { pb_setFootSound_4d5c0(GM_PASS); }
E(fn_8004DB40, 4) { pb_isDemoType_4db40(GM_PASS); }
E(fn_8004DF70, 4) { pb_changeNextScene_4df70(GM_PASS); }
E(continueFromMpPauseFix1, 4) { pb_stopOther_4e050(GM_PASS); }
E(fn_8004E290, 4) { pb_changeDemoState_4e290(GM_PASS); }
E(fn_8004E360, 4) { pb_executeDemoState_4e360(GM_PASS); }
E(fn_8004E4D0, 4) { pb_executeState_DemoNone_4e4d0(GM_PASS); }
E(fn_8004EA80, 4) { pb_executeDemoInDokan_4ea80(GM_PASS); }
E(fn_8004F300, 4) { pb_setDokanIn_4f300(GM_PASS); }
E(fn_8004F480, 4) { pb_setDemoOutDokanAction_4f480(GM_PASS); }
E(fn_8004FA70, 4) { pb_initDemoOutDokanLR_4fa70(GM_PASS); }
E(fn_8004FBB0, 4) { pb_executeDemoOutDokanLR_4fbb0(GM_PASS); }
E(fn_80050D80, 4) { pb_isDispOutCheckOn_50d80(GM_PASS); }
E(fn_80053120, 4) { pb_updateEndingDance_53120(GM_PASS); }
E(fn_800533E0, 4) { pb_setEnemyStageClearDemo_533e0(GM_PASS); }
E(fn_80053540, 4) { pb_releaseCcData_53540(GM_PASS); }
E(fn_800537B0, 4) { pb_entryCollision_537b0(GM_PASS); }
E(fn_80053940, 4) { pb_setCcPlayerRev_53940(GM_PASS); }
E(fn_80053AD0, 4) { pb_calcCcPlayerRev_53ad0(GM_PASS); }
E(fn_80053C80, 4) { pb_isEnableStampPlayerJump_53c80(GM_PASS); }
E(fn_80053E60, 4) { pb_setStampPlayerJump_53e60(GM_PASS); }
E(fn_800540F0, 4) { pb_calcReductionScale_540f0(GM_PASS); }
E(fn_800543E0, 4) { pb_bgCheck_543e0(GM_PASS); }
E(fn_800544F0, 4) { pb_checkBgCross_544f0(GM_PASS); }
E(fn_80054F80, 4) { pb_postBgCross_54f80(GM_PASS); }
E(fn_80055330, 4) { pb_checkWater_55330(GM_PASS); }
E(fn_80055530, 4) { pb_checkDamageBg_55530(GM_PASS); }
E(fn_80055620, 4) { pb_setBgDamage_55620(GM_PASS); }
E(fn_80055900, 4) { pb_revSideLimitCommon_55900(GM_PASS); }
E(fn_80055AE0, 4) { pb_checkDispSideLemit_55ae0(GM_PASS); }
E(fn_80055DB0, 4) { pb_underOverCheck_55db0(GM_PASS); }
E(fn_80055EF0, 4) { pb_checkDispOver_55ef0(GM_PASS); }
E(fn_80056620, 4) { pb_checkPressBg_56620(GM_PASS); }
E(fn_80056D50, 4) { pb_calcTimerProc_56d50(GM_PASS); }
E(fn_800573F0, 4) { pb_posMoveAnglePlayer_573f0(GM_PASS); }
E(fn_800576A0, 4) { pb_setZPosition_576a0(GM_PASS); }
E(fn_800578D0, 4) { pb_setDelayHelpJump_578d0(GM_PASS); }
E(fn_800579C0, 4) { pb_startJump_579c0(GM_PASS); }
E(fn_800582F0, 4) { pb_getAnkleCenterPos_582f0(GM_PASS); }
E(fn_800583A0, 4) { pb_calcHeadAttentionAngle_583a0(GM_PASS); }
E(fn_800592C0, 4) { pb_sinit_592c0(GM_PASS); }
E(fn_800480D0, 4) { pb_initializeState_Slip_480d0(GM_PASS); }
E(fn_80048170, 4) { pb_finalizeState_Slip_48170(GM_PASS); }
E(fn_800481C0, 4) { pb_executeState_Slip_481c0(GM_PASS); }
E(fn_800483F0, 4) { pb_m_483f0(GM_PASS); }
E(fn_80048630, 4) { pb_m_48630(GM_PASS); }
E(fn_8004AA60, 4) { pb_initializeState_AnimePlay_4aa60(GM_PASS); }
E(fn_8004AA80, 4) { pb_finalizeState_AnimePlay_4aa80(GM_PASS); }
E(fn_8004AAC0, 4) { pb_executeState_AnimePlay_4aac0(GM_PASS); }
E(fn_8004AC10, 4) { pb_m_4ac10(GM_PASS); }
E(fn_8004B380, 4) { pb_checkSlipEndKey_4b380(GM_PASS); }
E(fn_8004CA60, 4) { pb_setSlipSE_4ca60(GM_PASS); }
E(fn_8004CF20, 4) { pb_setSlipSmokeEffect_4cf20(GM_PASS); }
E(fn_8004D820, 4) { pb_m_4d820(GM_PASS); }
E(fn_8004D840, 4) { pb_initialDokanRight_4d840(GM_PASS); }
E(fn_8004D9C0, 4) { pb_initialSlip_4d9c0(GM_PASS); }
E(fn_8004DA30, 4) { pb_initialTorideBoss_4da30(GM_PASS); }
E(fn_8004E7B0, 4) { pb_initializeState_DemoWait_4e7b0(GM_PASS); }
E(fn_8004E810, 4) { pb_finalizeState_DemoWait_4e810(GM_PASS); }
E(fn_8004E820, 4) { pb_executeState_DemoWait_4e820(GM_PASS); }
E(fn_8004EFD0, 4) { pb_initDemoInDokanLR_4efd0(GM_PASS); }
E(fn_8004F130, 4) { pb_initializeState_DemoInDokanD_4f130(GM_PASS); }
E(fn_8004F140, 4) { pb_finalizeState_DemoInDokanD_4f140(GM_PASS); }
E(fn_8004F150, 4) { pb_executeState_DemoInDokanD_4f150(GM_PASS); }
E(fn_8004F190, 4) { pb_initializeState_DemoInDokanR_4f190(GM_PASS); }
E(fn_8004F1A0, 4) { pb_finalizeState_DemoInDokanR_4f1a0(GM_PASS); }
E(fn_8004F1B0, 4) { pb_executeState_DemoInDokanR_4f1b0(GM_PASS); }
E(fn_8004F740, 4) { pb_initDemoOutDokanUD_4f740(GM_PASS); }
E(fn_8004F860, 4) { pb_executeDemoOutDokanUD_4f860(GM_PASS); }
E(fn_8004FEA0, 4) { pb_initializeState_DemoOutDokanD_4fea0(GM_PASS); }
E(fn_8004FEC0, 4) { pb_executeState_DemoOutDokanD_4fec0(GM_PASS); }
E(fn_80051E70, 4) { pb_startControlDemo_51e70(GM_PASS); }
E(fn_80051EF0, 4) { pb_endControlDemo_51ef0(GM_PASS); }
E(fn_80052470, 4) { pb_isBossDemoLand_52470(GM_PASS); }
E(fn_80052730, 4) { pb_initializeState_DemoControl_52730(GM_PASS); }
E(fn_80052880, 4) { pb_finalizeState_DemoControl_52880(GM_PASS); }
E(fn_80052EF0, 4) { pb_m_52ef0(GM_PASS); }
E(fn_80052FE0, 4) { pb_initializeState_DemoNextGotoBlock_52fe0(GM_PASS); }
E(fn_80053090, 4) { pb_executeState_DemoNextGotoBlock_53090(GM_PASS); }
E(fn_800536A0, 4) { pb_setCcAtSlip_536a0(GM_PASS); }
E(fn_800557E0, 4) { pb_m_557e0(GM_PASS); }
E(fn_8004AFE0, 4) { pb_initializeState_WaitJump_4afe0(GM_PASS); }
E(fn_8004B0D0, 4) { pb_executeState_WaitJump_4b0d0(GM_PASS); }
E(fn_8004C700, 4) { pb_windScale_4c700(GM_PASS); }
E(fn_800565E0, 4) { pb_isEnablePressLR_565e0(GM_PASS); }
E(fn_80057B90, 4) { pb_setWaitJump_57b90(GM_PASS); }
