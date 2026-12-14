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

/* dAcPy_c::initializeState_Fall - initializeState_Fall: base init, enables spin/land/air actions, water-walk flag, lift speed, gravity and speeds
 * (fn_80126F40, 264 bytes) */
static void py_initializeState_Fall_26f40(GM_CTX) {
    GM_FN(0x80126F40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80126F58u, 0x80047C40u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x80126F64u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x80126F70u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x80126F7Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x80126F88u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80126F94u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x80126FA0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80126FACu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x80126FB8u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x8000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80126FCC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80126FCCu, 0x80145E40u, 0);
L_80126FCC:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(31) + 244); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 5476), R(4));
    st32(base, (R(31) + 5284), R(0));
    GM_CALLV(0x80126FECu, 0x80057860u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 194);
    GM_CALLV(0x80126FF8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127008; }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80127008:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127010u, 0x8004C4F0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x80127024u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012702Cu, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127034u, 0x8004C450u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_Jump - initializeState_Jump: base init, enables spin/land actions, start-jump effect, _jumpSet with the jump info
 * (fn_80127170, 204 bytes) */
static void py_initializeState_Jump_27170(GM_CTX) {
    GM_FN(0x80127170); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80127188u, 0x800479A0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x80127194u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x801271A0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x801271ACu, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 9520));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801271C4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x801271C4u, 0x80056C70u, 0);
L_801271C4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x801271D0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x801271DCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x801271E8u, 0x80056C70u, 0);
    R(0) = ld8(base, (R(31) + 840));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    st8(base, (R(31) + 10188), R(0));
    { uint32_t ea_ = (R(31) + 244); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80127204u, 0x8004CD80u, 0);
    R(4) = ld32(base, (R(31) + 5280));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127210u, 0x80127FC0u, 0);
    R(0) = ld32(base, (R(31) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80127228; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x80127228u, 0x80056C70u, 0);
L_80127228:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Jump - finalizeState_Jump: base finalize, jump-combo timer 8, counts the jump, clears jump-related status flags
 * (fn_80127240, 256 bytes) */
static void py_finalizeState_Jump_27240(GM_CTX) {
    GM_FN(0x80127240); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80127258u, 0x80047A00u, 0);
    R(3) = (0 + 0);
    R(0) = (0 + 8);
    st32(base, (R(31) + 9520), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 97);
    st8(base, (R(31) + 5480), R(0));
    GM_CALLV(0x80127274u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127290; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 97);
    GM_CALLV(0x80127288u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127290u, 0x80127410u, 0);
L_80127290:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 12);
    GM_CALLV(0x8012729Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 150);
    GM_CALLV(0x801272A8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 72);
    GM_CALLV(0x801272B4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 191);
    GM_CALLV(0x801272C0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x801272CCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x801272D8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x801272E4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x801272F0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x801272FCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80127308u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x80127314u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80127320u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x8012732Cu, 0x80056CB0u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_Jump - executeState_Jump: spin cooldown, gravity/fall/move/air power, cliff hang check, then jump_common
 * (fn_80127340, 196 bytes) */
static void py_executeState_Jump_27340(GM_CTX) {
    GM_FN(0x80127340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80127358u, 0x80047AC0u, 0);
    R(0) = ld32(base, (R(31) + 9520));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012737C; }
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(31) + 9520), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012737C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x8012737Cu, 0x80056C70u, 0);
L_8012737C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x80127388u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801273AC; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801273AC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x801273ACu, 0x80056CB0u, 0);
L_801273AC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801273B4u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x801273C8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801273D0u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801273D8u, 0x8004C310u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801273E0u, 0x80134B10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801273F0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801273F0u, 0x801278E0u, 0);
L_801273F0:;
    R(0) = lr;
}

/* dAcPy_c::getJumpSpeed - Jump launch speed from run speed table (+3.628 base), sinking-sand values, x0.8125 for mini Mario
 * (fn_80127470, 308 bytes) */
static void py_getJumpSpeed_27470(GM_CTX) {
    GM_FN(0x80127470); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x802F0000u);
    R(4) = (R(4) + 21888);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[0].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(4) + 368); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801274BC; }
    { uint32_t ea_ = (R(4) + 380); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_801274E8;
L_801274BC:;
    { uint32_t ea_ = (R(4) + 372); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801274D0; }
    { uint32_t ea_ = (R(4) + 384); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_801274E8;
L_801274D0:;
    { uint32_t ea_ = (R(4) + 376); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801274E4; }
    { uint32_t ea_ = (R(4) + 388); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_801274E8;
L_801274E4:;
    { uint32_t ea_ = (R(4) + 392); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_801274E8:;
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x801274FCu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80127518; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 21888);
    { uint32_t ea_ = (R(3) + 392); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_80127518:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012755C; }
    R(0) = R(3) & 0x10000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80127534; }
    { uint32_t ea_ = (R(2) + -30768); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80127564;
L_80127534:;
    { uint32_t ea_ = (R(31) + 4420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -30772); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80127564; }
    { uint32_t ea_ = (R(2) + -22800); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d + ctx->f[0].d);
    goto L_80127564;
L_8012755C:;
    { uint32_t ea_ = (R(2) + -30776); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d + ctx->f[30].d);
L_80127564:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012756Cu, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012757C; }
    { uint32_t ea_ = (R(2) + -22796); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
L_8012757C:;
    ctx->f[1].u = ctx->f[30].u;
    R(0) = lr;
}

/* dAcPy_c::fn_80127740 - Jump take-off anim: Yoshi dismount, spin, wall-kick, star roll, sit jump, or 1st/2nd/3rd combo jump + voice
 * (fn_80127600, 724 bytes) */
static void py_fn_80127740_27600(GM_CTX) {
    GM_FN(0x80127600); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(30) = R(5) |R(5);
    R(29) = R(3) |R(3);
    st32(base, (R(3) + 5284), R(0));
    GM_CALLV(0x8012762Cu, 0x80145E90u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 16);
    GM_CALLV(0x80127638u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127670; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 121);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 1496); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012766Cu, ctx->ctr, 0);
    goto L_801278B8;
L_80127670:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 43);
    GM_CALLV(0x8012767Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801276B4; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 71);
    { uint32_t ea_ = (R(5) + 896); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 900); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801276B0u, ctx->ctr, 0);
    goto L_801278B8;
L_801276B4:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 13);
    GM_CALLV(0x801276C0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801276F8; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 67);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 848); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x801276F4u, ctx->ctr, 0);
    goto L_801278B8;
L_801276F8:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 12);
    GM_CALLV(0x80127704u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127758; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80127720u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127758; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 117);
    { uint32_t ea_ = (R(5) + 1448); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1452); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127754u, ctx->ctr, 0);
    goto L_801278B8;
L_80127758:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 15);
    GM_CALLV(0x80127764u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012779C; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 118);
    { uint32_t ea_ = (R(5) + 1460); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1464); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127798u, ctx->ctr, 0);
    goto L_801278B8;
L_8012779C:;
    R(0) = ld32(base, (R(29) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801277B4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_801277BC; }
    goto L_801277E0;
L_801277B4:;
    R(31) = (0 + 5);
    goto L_80127800;
L_801277BC:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(4) = (0 + 21);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801277D8u, ctx->ctr, 0);
    R(31) = (0 + 8);
    goto L_80127800;
L_801277E0:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(4) = (0 + 22);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801277FCu, ctx->ctr, 0);
    R(31) = (0 + 11);
L_80127800:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80127814u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127844; }
    R(0) = ld32(base, (R(29) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80127838; }
    R(3) = ld32(base, (R(29) + 10852));
    R(4) = (0 + 1);
    GM_CALLV(0x80127834u, 0x800D5D10u, 0);
    goto L_80127844;
L_80127838:;
    R(3) = ld32(base, (R(29) + 10852));
    R(4) = (0 + 0);
    GM_CALLV(0x80127844u, 0x800D5D10u, 0);
L_80127844:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127884; }
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = ((int32_t)R(31) * 12);
    R(12) = ld32(base, (R(3) + 0));
    R(5) = (R(5) + 3488);
    ctx->f[3].u = ctx->f[2].u;
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127880u, ctx->ctr, 0);
    goto L_801278B8;
L_80127884:;
    R(3) = ld32(base, (R(29) + 10852));
    R(5) = (0 + 0x80370000u);
    R(0) = ((int32_t)R(31) * 12);
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(3) + 0));
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801278B8u, ctx->ctr, 0);
L_801278B8:;
    R(0) = lr;
}

/* dAcPy_c::jump_common - Common jump update: carry throw / hip attack checks, release key locks, run take-off or air sub-action
 * (fn_801278E0, 176 bytes) */
static void py_jump_common_278e0(GM_CTX) {
    GM_FN(0x801278E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x801278F8u, 0x8012E760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127908; }
    R(3) = (0 + 1);
    goto L_8012797C;
L_80127908:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127910u, 0x801266B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127920; }
    R(3) = (0 + 1);
    goto L_8012797C;
L_80127920:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x60u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80127938; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80127938u, 0x8005E460u, 0);
L_80127938:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80127958; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80127958u, 0x8005E460u, 0);
L_80127958:;
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 19256);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x80127974u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(3) = (0 + 0);
L_8012797C:;
    R(0) = lr;
}

/* dAcPy_c::jumpExeTakeOff - Jump take-off sub-action: switches to the falling anim once speed.y < 0, then runs jumpExecAir
 * (fn_80127990, 412 bytes) */
static void py_jumpExeTakeOff_27990(GM_CTX) {
    GM_FN(0x80127990); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 12);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801279ACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801279C0; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    goto L_80127B10;
L_801279C0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 16);
    GM_CALLV(0x801279CCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127A20; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x801279E0u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127B10; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22788); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 6);
    { uint32_t ea_ = (R(5) + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127A14u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    goto L_80127B10;
L_80127A20:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80127B10; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 13);
    GM_CALLV(0x80127A3Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127A74; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 68);
    { uint32_t ea_ = (R(5) + 860); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127A70u, ctx->ctr, 0);
    goto L_80127B08;
L_80127A74:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 15);
    GM_CALLV(0x80127A80u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127AB8; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 119);
    { uint32_t ea_ = (R(5) + 1472); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1476); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127AB4u, ctx->ctr, 0);
    goto L_80127B08;
L_80127AB8:;
    R(0) = ld32(base, (R(31) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80127B08; }
    R(4) = (0 + 0x802F0000u);
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (0 + 0x80370000u);
    R(4) = (R(4) + 19976);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(12) + 92));
    R(0) = R(4) & 0xFFu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = ((int32_t)R(0) * 12);
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127B08u, ctx->ctr, 0);
L_80127B08:;
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
L_80127B10:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127B18u, 0x80127B30u, 0);
    R(0) = lr;
}

/* dAcPy_c::jumpExecAir - Jump airborne: turning, gravity, twirl slow-fall, landing into Crouch/Land/Walk with land effect
 * (fn_80127B30, 992 bytes) */
static void py_jumpExecAir_27b30(GM_CTX) {
    GM_FN(0x80127B30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 12);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80127B4Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127BA8; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 980));
    ctx->ctr = R(12);
    GM_CALLV(0x80127B68u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127BA8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 12);
    GM_CALLV(0x80127B7Cu, 0x80056CB0u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 6);
    { uint32_t ea_ = (R(5) + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127BA8u, ctx->ctr, 0);
L_80127BA8:;
    R(0) = ld32(base, (R(31) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80127C2C; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80127C54; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80127BD4u, ctx->ctr, 0);
    R(3) = ld8(base, (R(31) + 840));
    R(0) = ld8(base, (R(31) + 10188));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80127BF0; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80127C54; }
L_80127BF0:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(4) = ld32(base, (R(31) + 10852));
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(4) + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 11);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(5) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127C28u, ctx->ctr, 0);
    goto L_80127C54;
L_80127C2C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 13);
    GM_CALLV(0x80127C38u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127C54; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80127C54u, ctx->ctr, 0);
L_80127C54:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127C5Cu, 0x8004C4F0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x80127C70u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 45);
    GM_CALLV(0x80127C7Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127CD4; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80127CD4; }
    { uint32_t ea_ = (R(2) + -22776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    { uint32_t ea_ = (R(2) + -22816); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80127CB8; }
    ctx->f[2].u = ctx->f[0].u;
L_80127CB8:;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80127CC8; }
    ctx->f[2].u = ctx->f[0].u;
L_80127CC8:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 236);
    GM_CALLV(0x80127CD4u, 0x8015F470u, 0);
L_80127CD4:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80127EFC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127CE8u, 0x8004B290u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127EFC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127CF8u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127EFC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 912));
    ctx->ctr = R(12);
    GM_CALLV(0x80127D14u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127EFC; }
    R(0) = (0 + 0);
    st16(base, (R(31) + 256), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 15);
    GM_CALLV(0x80127D30u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127D5C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23852);
    ctx->ctr = R(12);
    GM_CALLV(0x80127D58u, ctx->ctr, 0);
    goto L_80127EFC;
L_80127D5C:;
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80127DC8; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80127D7Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127DC8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80127D90u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127DC8; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80127DC8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23788);
    ctx->ctr = R(12);
    GM_CALLV(0x80127DC4u, ctx->ctr, 0);
    goto L_80127EFC;
L_80127DC8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 16);
    GM_CALLV(0x80127DD4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127DE8; }
    R(0) = ld32(base, (R(31) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80127E04; }
L_80127DE8:;
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80127DF4u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127E04; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_80127E04:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80127E10u, 0x8004CE00u, 0);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80127E30; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80127E2Cu, 0x80128190u, 0);
    goto L_80127EFC;
L_80127E30:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 13);
    GM_CALLV(0x80127E3Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127E74; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 69);
    { uint32_t ea_ = (R(5) + 872); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127E70u, ctx->ctr, 0);
    goto L_80127EDC;
L_80127E74:;
    R(0) = ld32(base, (R(31) + 5476));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80127EB0; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 7);
    { uint32_t ea_ = (R(5) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127EACu, ctx->ctr, 0);
    goto L_80127EDC;
L_80127EB0:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 10);
    { uint32_t ea_ = (R(5) + 164); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 168); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80127EDCu, ctx->ctr, 0);
L_80127EDC:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23788);
    ctx->ctr = R(12);
    GM_CALLV(0x80127EFCu, ctx->ctr, 0);
L_80127EFC:;
    R(0) = lr;
}

/* dAcPy_c::setJumpCommonBase - Jump setup tail: slows jump when Goombas cling (mini), leaves ground, lift speed, gravity, max fall speed
 * (fn_80127F10, 164 bytes) */
static void py_setJumpCommonBase_27f10(GM_CTX) {
    GM_FN(0x80127F10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 172);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80127F2Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80127F70; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127F3Cu, 0x80057CC0u, 0);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80127F48; }
    R(0) = (0 + 0);
L_80127F48:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 1))) { goto L_80127F54; }
    R(0) = (0 + 4);
L_80127F54:;
    R(3) = (0 + 0x802F0000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 19988);
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80127F70:;
    R(0) = ld32(base, (R(31) + 4308));
    R(3) = R(31) |R(31);
    R(0) = R(0) & 0xFFFFFFFEu;
    st32(base, (R(31) + 4308), R(0));
    GM_CALLV(0x80127F84u, 0x80057860u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80127F8Cu, 0x8004C4F0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x80127FA0u, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::_jumpSet - Sets up a jump from jmpInf: star/sand flags, combo counter reset rules, jump speed, anim, facing angle
 * (fn_80127FC0, 460 bytes) */
static void py_jumpSet_27fc0(GM_CTX) {
    GM_FN(0x80127FC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80127FE4u, 0x80145E40u, 0);
    R(0) = (0 + 0);
    st16(base, (R(29) + 256), R(0));
    R(3) = R(29) |R(29);
    R(4) = (0 + 136);
    GM_CALLV(0x80127FF8u, 0x80056CB0u, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 980));
    ctx->ctr = R(12);
    GM_CALLV(0x8012800Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128024; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 12);
    GM_CALLV(0x80128020u, 0x80056C70u, 0);
    goto L_80128030;
L_80128024:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 12);
    GM_CALLV(0x80128030u, 0x80056CB0u, 0);
L_80128030:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80128048; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 14);
    GM_CALLV(0x80128048u, 0x80056C70u, 0);
L_80128048:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(31) = (0 + 1);
    if ((CR_BIT(ctx, 2))) { goto L_80128058; }
    R(31) = ld32(base, (R(30) + 8));
L_80128058:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 192);
    GM_CALLV(0x80128064u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128070; }
    R(31) = (0 + 0);
L_80128070:;
    R(0) = ld32(base, (R(29) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801280C4; }
    R(0) = ld8(base, (R(29) + 5480));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801280C4; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012809Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801280C4; }
    { uint32_t ea_ = (R(29) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_801280C4; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801280CC; }
L_801280C4:;
    R(0) = (0 + 0);
    st32(base, (R(29) + 5476), R(0));
L_801280CC:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x801280D4u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801280FC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 71);
    GM_CALLV(0x801280E8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801280FC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 72);
    GM_CALLV(0x801280FCu, 0x80056C70u, 0);
L_801280FC:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128128; }
    { uint32_t ea_ = (R(30) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012811C; }
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[1].d); }
    goto L_80128130;
L_8012811C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80128124u, 0x801275B0u, 0);
    goto L_80128130;
L_80128128:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80128130u, 0x801275B0u, 0);
L_80128130:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(5) = (0 + 1);
    if ((CR_BIT(ctx, 2))) { goto L_80128140; }
    R(5) = ld32(base, (R(30) + 12));
L_80128140:;
    R(3) = R(29) |R(29);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8012814Cu, 0x80127600u, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(4) = ld8(base, (R(29) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80128164u, ctx->ctr, 0);
    st16(base, (R(29) + 258), R(3));
    R(3) = R(29) |R(29);
    GM_CALLV(0x80128170u, 0x80127F10u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_Land - initializeState_Land: hard landing (arg) stops and plays 2JUMPED; enables spin/jump/walk follow-up actions
 * (fn_80128220, 188 bytes) */
static void py_initializeState_Land_28220(GM_CTX) {
    GM_FN(0x80128220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80128268; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 10);
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(3) + 10852));
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80128268u, ctx->ctr, 0);
L_80128268:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x80128274u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x80128280u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x8012828Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80128298u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x801282A4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x801282B0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 162);
    GM_CALLV(0x801282BCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 163);
    GM_CALLV(0x801282C8u, 0x80056C70u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_Land - executeState_Land: air physics, next-action checks, ice slip to Walk, goes to Walk when anim ends or input
 * (fn_80128370, 336 bytes) */
static void py_executeState_Land_28370(GM_CTX) {
    GM_FN(0x80128370); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80128388u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8012839Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801283A4u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801283ACu, 0x8004C310u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 884));
    ctx->ctr = R(12);
    GM_CALLV(0x801283C0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801284AC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x60u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801283E0; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x801283E0u, 0x8005E460u, 0);
L_801283E0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801283E8u, 0x8012C5E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128414; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80128410u, ctx->ctr, 0);
    goto L_801284AC;
L_80128414:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80128454; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80128444; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012843Cu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801284AC; }
L_80128444:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80128450u, 0x80128190u, 0);
    goto L_801284AC;
L_80128454:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 0);
    GM_CALLV(0x80128468u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012848C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012847Cu, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((CR_BIT(ctx, 2))) { goto L_801284A0; }
L_8012848C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80128498u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801284AC; }
L_801284A0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x801284ACu, 0x80128190u, 0);
L_801284AC:;
    R(0) = lr;
}

/* dAcPy_c::checkWallSlideEnable - Wall slide allowed? 0 = touching the wall facing it, 1 = possible but not pushing, 2 = not allowed
 * (fn_801284C0, 268 bytes) */
static void py_checkWallSlideEnable_284c0(GM_CTX) {
    GM_FN(0x801284C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(0) = ld8(base, (R(3) + 5481));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(4) = (0 + 51);
    GM_CALLV(0x801284FCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 168);
    GM_CALLV(0x80128510u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(0) = ld32(base, (R(30) + 4312));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(0) = ld8(base, (R(30) + 4424));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(4) = R(31) |R(31);
    R(3) = (R(30) + 492);
    GM_CALLV(0x80128548u, 0x80070740u, 0);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80128574u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801285B0; }
    R(5) = ld8(base, (R(30) + 840));
    R(3) = (R(2) + -22768);
    R(0) = ld32(base, (R(30) + 4308));
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = ld32(base, (R(3) + R(4)));
    R(0) = R(0) &R(3);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801285A8; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(5));
    if ((!CR_BIT(ctx, 2))) { goto L_801285A8; }
    R(3) = (0 + 0);
    goto L_801285B4;
L_801285A8:;
    R(3) = (0 + 1);
    goto L_801285B4;
L_801285B0:;
    R(3) = (0 + 2);
L_801285B4:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_WallSlide - initializeState_WallSlide: WSLD anim, wall-slide status, slide gravity, face the wall, zero x speed
 * (fn_801286D0, 216 bytes) */
static void py_initializeState_WallSlide_286d0(GM_CTX) {
    GM_FN(0x801286D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 3488);
    ctx->f[3].u = ctx->f[2].u;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(4) + 392); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 29);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80128710u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x8012871Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 19);
    GM_CALLV(0x80128728u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80128734u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80128740u, 0x80056C70u, 0);
    R(0) = ld8(base, (R(31) + 680));
    R(3) = R(31) |R(31);
    R(0) = R(0) | 0x2u;
    st8(base, (R(31) + 680), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x80128760u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80128780u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st16(base, (R(31) + 258), R(3));
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* dAcPy_c::setWallSlideEffect - Wall slide: holds the slip sound and spawns the size/side-specific Wm_mr_wallslip smoke at the hand joint
 * (fn_80128830, 328 bytes) */
static void py_setWallSlideEffect_28830(GM_CTX) {
    GM_FN(0x80128830); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 235);
    R(5) = (0 + 0);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80128854u, 0x80057F60u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8012886Cu, ctx->ctr, 0);
    R(0) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 1))) { goto L_80128960; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80128890u, ctx->ctr, 0);
    R(0) = ld8(base, (R(30) + 840));
    R(3) = rotl32(R(3), 1) & 0x1FEu;
    R(0) = R(0) ^ 0x1u;
    R(0) = R(0) + R(3);
    R(31) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(31), 0x6u);
    if ((!CR_BIT(ctx, 0))) { goto L_80128960; }
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (f + 8);
    R(5) = (0 + 14);
    GM_CALLV(0x801288BCu, 0x800D5790u, 0);
    R(0) = ld8(base, (R(30) + 840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801288FC; }
    R(3) = ld32(base, (R(30) + 4288));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 24), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 28), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    goto L_8012892C;
L_801288FC:;
    R(3) = ld32(base, (R(30) + 4288));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 32), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 36), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
L_8012892C:;
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (0 + 0x80320000u);
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(4) = (R(30) + 1784);
    R(5) = (R(5) + 19400);
    R(3) = ld8(base, (R(30) + 909));
    R(5) = ld32(base, (R(5) + R(0)));
    R(7) = (f + 8);
    R(3) = (int8_t)R(3);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    GM_CALLV(0x80128960u, 0x8008FBA0u, 0);
L_80128960:;
    R(0) = lr;
}

/* dAcPy_c::setSpinJumpEffectSub - Spin jump sparkle (Wm_mr_normalspin, penguin variant) created once then follows the body (not in credits)
 * (fn_80129050, 416 bytes) */
static void py_setSpinJumpEffectSub_29050(GM_CTX) {
    GM_FN(0x80129050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(13) + -21601));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801291D8; }
    R(3) = ld32(base, (R(3) + 10852));
    R(4) = (f + 44);
    R(5) = (0 + 11);
    GM_CALLV(0x80129088u, 0x800D5790u, 0);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (f + 32);
    R(5) = (0 + 14);
    GM_CALLV(0x80129098u, 0x800D5790u, 0);
    { uint32_t ea_ = (f + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(30) + 5332));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 0))) { goto L_80129108; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 1))) { goto L_80129108; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x801290F4u, ctx->ctr, 0);
    R(4) = (0 + 0x802F0000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(4) + 20020);
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    goto L_80129130;
L_80129108:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80129120u, ctx->ctr, 0);
    R(4) = (0 + 0x802F0000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(4) + 20008);
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
L_80129130:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_8012919C; }
    R(0) = ld32(base, (R(30) + 10080));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801291D8; }
    R(0) = ld32(base, (R(30) + 4240));
    R(4) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80129164; }
    R(4) = (0 + 1);
L_80129164:;
    R(3) = ld8(base, (R(30) + 909));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = (R(13) + -25368);
    R(4) = (R(30) + 9528);
    R(5) = ld32(base, (R(5) + R(0)));
    R(3) = (int8_t)R(3);
    R(7) = (f + 20);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x80129190u, 0x8008FBF0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 10080), R(0));
    goto L_801291D8;
L_8012919C:;
    R(0) = ld32(base, (R(30) + 10080));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801291D8; }
    R(12) = ld32(base, (R(30) + 9528));
    R(3) = (R(30) + 9528);
    R(4) = (f + 20);
    R(6) = (f + 8);
    R(12) = ld32(base, (R(12) + 176));
    R(5) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x801291C8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801291D8; }
    R(0) = (0 + 0);
    st32(base, (R(30) + 10080), R(0));
L_801291D8:;
    R(0) = lr;
}

/* dAcPy_c::setMissSpinJumpEffect - Half-spin (shake) effect Wm_mr_halfspin, create or follow; forwarded to the carried player if any
 * (fn_80129220, 272 bytes) */
static void py_setMissSpinJumpEffect_29220(GM_CTX) {
    GM_FN(0x80129220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80129240u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129254; }
    R(4) = R(31) |R(31);
    GM_CALLV(0x80129250u, 0x80129220u, 0);
    goto L_80129318;
L_80129254:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129268; }
    R(0) = ld32(base, (R(30) + 10084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129318; }
L_80129268:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (f + 20);
    R(5) = (0 + 1);
    GM_CALLV(0x80129278u, 0x800D5790u, 0);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 3488);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    R(0) = ld8(base, (R(3) + 338));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(4) + R(0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_801292DC; }
    R(3) = ld8(base, (R(30) + 909));
    R(5) = (0 + 0x80320000u);
    R(4) = (R(30) + 9804);
    R(7) = (f + 20);
    R(3) = (int8_t)R(3);
    R(5) = (R(5) + 19608);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x801292D0u, 0x8008FBF0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 10084), R(0));
    goto L_80129318;
L_801292DC:;
    R(0) = ld32(base, (R(30) + 10084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129318; }
    R(12) = ld32(base, (R(30) + 9804));
    R(3) = (R(30) + 9804);
    R(4) = (f + 20);
    R(6) = (f + 8);
    R(12) = ld32(base, (R(12) + 176));
    R(5) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80129308u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129318; }
    R(0) = (0 + 0);
    st32(base, (R(30) + 10084), R(0));
L_80129318:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_SpinJump - initializeState_SpinJump: spin flags/timer, spin sound and effect, spin-jump speed (sand aware), rider spin
 * (fn_80129330, 456 bytes) */
static void py_initializeState_SpinJump_29330(GM_CTX) {
    GM_FN(0x80129330); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 155);
    R(30) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 840));
    st8(base, (R(3) + 10188), R(0));
    GM_CALLV(0x80129358u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 156);
    GM_CALLV(0x80129364u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 157);
    GM_CALLV(0x80129370u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 146);
    GM_CALLV(0x8012937Cu, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 169);
    GM_CALLV(0x80129388u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 143);
    GM_CALLV(0x80129394u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 161);
    GM_CALLV(0x801293A0u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 43);
    GM_CALLV(0x801293ACu, 0x80056C70u, 0);
    R(3) = (0 + 0);
    R(5) = (0 + 30);
    R(0) = (0 + 8192);
    st32(base, (R(30) + 9516), R(3));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    st32(base, (R(30) + 9500), R(5));
    st16(base, (R(30) + 9504), R(0));
    GM_CALLV(0x801293D0u, 0x80128FC0u, 0);
    R(31) = ld32(base, (R(30) + 5280));
    cr_cmp_u(ctx, 0, R(31), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_801293EC; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 271);
    R(5) = (0 + 1);
    GM_CALLV(0x801293ECu, 0x80057E70u, 0);
L_801293EC:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 44);
    GM_CALLV(0x801293F8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129430; }
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 71);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 896); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012942Cu, ctx->ctr, 0);
    goto L_801294C0;
L_80129430:;
    R(3) = (R(30) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x8012943Cu, 0x8005E3B0u, 0);
    { uint32_t ea_ = (R(30) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80310000u);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = (0 + 0);
    R(4) = (R(4) + -30288);
    R(0) = (0 + 1);
    st32(base, (f + 8), R(4));
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 16), R(3));
    st32(base, (f + 20), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80129478; }
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22724); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_80129478:;
    R(3) = ld32(base, (R(30) + 4308));
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801294B4; }
    R(0) = R(3) & 0x10000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801294A4; }
    { uint32_t ea_ = (R(30) + 4420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801294B4; }
L_801294A4:;
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22720); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_801294B4:;
    R(3) = R(30) |R(30);
    R(4) = (f + 8);
    GM_CALLV(0x801294C0u, 0x80127FC0u, 0);
L_801294C0:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    GM_CALLV(0x801294CCu, 0x8004CD80u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x801294D4u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801294E0; }
    GM_CALLV(0x801294E0u, 0x8013AA40u, 0);
L_801294E0:;
    R(0) = lr;
}

/* dAcPy_c::executeState_SpinJump - executeState_SpinJump: rotates, spin attack cc, spin fireballs, hover on spin-hold, lands into Land
 * (fn_80129500, 652 bytes) */
static void py_executeState_SpinJump_29500(GM_CTX) {
    GM_FN(0x80129500); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 9504));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + 258), R(0));
    GM_CALLV(0x80129528u, 0x80141EE0u, 0);
    R(3) = ld32(base, (R(31) + 9516));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012953C; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 9516), R(0));
L_8012953C:;
    R(3) = ld32(base, (R(31) + 9500));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129594; }
    R(0) = ld32(base, (R(31) + 9516));
    R(3) = (R(3) + -1);
    st32(base, (R(31) + 9500), R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129594; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 21);
    if ((!CR_BIT(ctx, 2))) { goto L_80129570; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012956Cu, 0x8013C1B0u, 0);
    goto L_80129594;
L_80129570:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 15);
    if ((!CR_BIT(ctx, 2))) { goto L_80129594; }
    R(0) = ld8(base, (R(31) + 10188));
    R(3) = R(31) |R(31);
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(31) + 10188), R(0));
    GM_CALLV(0x8012958Cu, 0x8013C1B0u, 0);
    R(0) = (0 + 20);
    st32(base, (R(31) + 9516), R(0));
L_80129594:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 44);
    GM_CALLV(0x801295A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801296C8; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 5);
    GM_CALLV(0x801295B4u, 0x8005E3B0u, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x801295BCu, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801295E0; }
    R(0) = ld32(base, (R(31) + 9500));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if ((!CR_BIT(ctx, 0))) { goto L_801295E0; }
    R(3) = (0 + 30);
    R(0) = (0 + 8192);
    st32(base, (R(31) + 9500), R(3));
    st16(base, (R(31) + 9504), R(0));
L_801295E0:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 172);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 9512); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80129604u, 0x8015F470u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012960Cu, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129778; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80129620u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012966C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80129630u, 0x8005E560u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129648; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80129640u, 0x8005E550u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012966C; }
L_80129648:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80129668u, ctx->ctr, 0);
    goto L_80129778;
L_8012966C:;
    R(0) = ld32(base, (R(31) + 9500));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129778; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 72);
    { uint32_t ea_ = (R(5) + 908); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 912); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801296A4u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23788);
    ctx->ctr = R(12);
    GM_CALLV(0x801296C4u, ctx->ctr, 0);
    goto L_80129778;
L_801296C8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801296D0u, 0x8004C4F0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x801296E4u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801296ECu, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801296F4u, 0x8004C310u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80129700u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80129714; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 9500), R(0));
L_80129714:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80129778; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8012972Cu, 0x8004CE00u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 72);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 908); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80129758u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23788);
    ctx->ctr = R(12);
    GM_CALLV(0x80129778u, ctx->ctr, 0);
L_80129778:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_SpinJump - finalizeState_SpinJump: clears spin timers/flags and key locks, faces direction, ends rider spin
 * (fn_80129790, 276 bytes) */
static void py_finalizeState_SpinJump_29790(GM_CTX) {
    GM_FN(0x80129790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 155);
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st32(base, (R(3) + 9500), R(0));
    st32(base, (R(3) + 9516), R(0));
    GM_CALLV(0x801297B8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x801297C4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x801297D0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x801297DCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 43);
    GM_CALLV(0x801297E8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x801297F4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 169);
    GM_CALLV(0x80129800u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012980Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80129818u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x80129824u, 0x80056CB0u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80129830u, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x8012983Cu, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80129848u, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80129854u, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 5);
    GM_CALLV(0x80129860u, 0x8005E460u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80129878u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80129884u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80129890; }
    GM_CALLV(0x80129890u, 0x8013AA90u, 0);
L_80129890:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_RollSlip - initializeState_RollSlip: thrown-player roll (star roll anim), slip max speed, input lockout, drops carried actor
 * (fn_8012AC90, 264 bytes) */
static void py_initializeState_RollSlip_2ac90(GM_CTX) {
    GM_FN(0x8012AC90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 117);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4384); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 5284), R(0));
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(5) + 1448); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1452); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012ACE0u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012ACE8u, 0x8004B460u, 0);
    { uint32_t ea_ = (R(2) + -22700); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 4);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 10);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[1].d); }
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 5484); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(31) + 5288), R(6));
    st16(base, (R(31) + 10884), R(0));
    GM_CALLV(0x8012AD1Cu, 0x801472D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012AD24u, 0x8012E5A0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 50);
    GM_CALLV(0x8012AD30u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x8012AD3Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012AD48u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 49);
    GM_CALLV(0x8012AD54u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 136);
    GM_CALLV(0x8012AD60u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x8012AD6Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x8012AD78u, 0x80056C70u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x8012AD84u, 0x8005E3B0u, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_RollSlip - finalizeState_RollSlip: clears roll flags/timers and forced jump, caps leftover speed
 * (fn_8012ADA0, 192 bytes) */
static void py_finalizeState_RollSlip_2ada0(GM_CTX) {
    GM_FN(0x8012ADA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 50);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012ADBCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x8012ADC8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012ADD4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 49);
    GM_CALLV(0x8012ADE0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 136);
    GM_CALLV(0x8012ADECu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x8012ADF8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x8012AE04u, 0x80056CB0u, 0);
    R(0) = (0 + 0);
    st16(base, (R(31) + 10884), R(0));
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    st32(base, (R(31) + 1084), R(0));
    GM_CALLV(0x8012AE1Cu, 0x8005E460u, 0);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012AE4C; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_8012AE4C:;
    R(0) = lr;
}

/* dAcPy_c::executeState_RollSlip - executeState_RollSlip: rolling after being thrown; bounce off ground/walls, jump-cancel, ends in crouch/slip end
 * (fn_8012AE60, 868 bytes) */
static void py_executeState_RollSlip_2ae60(GM_CTX) {
    GM_FN(0x8012AE60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012AE88; }
    R(4) = (0 + 77);
    GM_CALLV(0x8012AE88u, 0x80056CB0u, 0);
L_8012AE88:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012AE90u, 0x8004C480u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012AE98u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012AEA0u, 0x8004C450u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x8012AEB4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012AF04; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012AEC8u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012AF04; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22696); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1020));
    R(6) = (0 + 1);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012AF00u, ctx->ctr, 0);
    goto L_8012B1B0;
L_8012AF04:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012AF24; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012B144; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012B184; }
    goto L_8012B1B0;
L_8012AF24:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 335);
    R(5) = (0 + 0);
    GM_CALLV(0x8012AF34u, 0x80057F60u, 0);
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012AF54; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012B018; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012B064; }
    goto L_8012B144;
L_8012AF54:;
    { uint32_t ea_ = (R(2) + -22692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(31) + 5484); stfs(base, ea_, ctx->f[1].d); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x8012AF78u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012AFC8; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    R(3) = ld32(base, (R(31) + 10852));
    st32(base, (R(31) + 5292), R(4));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x8012AFC4u, ctx->ctr, 0);
    goto L_8012B144;
L_8012AFC8:;
    R(0) = R(3) & 0x60u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012B144; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    R(4) = R(0) ^ 0x1u;
    R(3) = (R(3) + -18368);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    st32(base, (R(31) + 5292), R(5));
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(31) + 840), R(4));
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[1].d); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x8012B014u, ctx->ctr, 0);
    goto L_8012B144;
L_8012B018:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22812); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x8012B030u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012B144; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012B044u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012B058; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012B054u, 0x800484B0u, 0);
    goto L_8012B144;
L_8012B058:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012B060u, 0x80048410u, 0);
    goto L_8012B144;
L_8012B064:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012B094; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8012B090u, ctx->ctr, 0);
    goto L_8012B1B0;
L_8012B094:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = frsp(ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012B0B8; }
    ctx->f[1].u = ctx->f[0].u;
L_8012B0B8:;
    { uint32_t ea_ = (R(2) + -22816); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012B0C8; }
    ctx->f[1].u = ctx->f[0].u;
L_8012B0C8:;
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(31) + 268); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012B0F4; }
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
L_8012B0F4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x8012B108u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22688); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012B144; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012B128u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012B13C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012B138u, 0x800484B0u, 0);
    goto L_8012B144;
L_8012B13C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012B144u, 0x80048410u, 0);
L_8012B144:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012B158u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012B1B0; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23852);
    ctx->ctr = R(12);
    GM_CALLV(0x8012B180u, ctx->ctr, 0);
    goto L_8012B1B0;
L_8012B184:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(3) + 40);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8012B19Cu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012B1B0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8012B1B0u, 0x800488F0u, 0);
L_8012B1B0:;
    R(0) = lr;
}

/* dAcPy_c::checkWalkNextAction - Walk/Land follow-ups: carry throw, slip, jump, coyote jump or Fall when off ground, skid Turn, crouch
 * (fn_8012BD90, 472 bytes) */
static void py_checkWalkNextAction_2bd90(GM_CTX) {
    GM_FN(0x8012BD90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012BDA8u, 0x8012E760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BDB8; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BDB8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012BDC0u, 0x8004B290u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BDD0; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BDD0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012BDD8u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BDE8; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BDE8:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012BE48; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8012BE04u, 0x800578D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BE14; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BE14:;
    R(0) = ld32(base, (R(31) + 4404));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012BE48; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8012BE40u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BE48:;
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BE5Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 23596);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BE74u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BEC4; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x8012BE88u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BEC4; }
    R(3) = ld8(base, (R(31) + 840));
    R(0) = ld8(base, (R(31) + 4148));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012BEC4; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 6);
    GM_CALLV(0x8012BEACu, 0x8005E3B0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012BEB4u, 0x80048A60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BEC4; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BEC4:;
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BED8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 16988);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BEF0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012BF2C; }
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BF0Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 23788);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BF24u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BF50; }
L_8012BF2C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 912));
    ctx->ctr = R(12);
    GM_CALLV(0x8012BF40u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012BF50; }
    R(3) = (0 + 1);
    goto L_8012BF54;
L_8012BF50:;
    R(3) = (0 + 0);
L_8012BF54:;
    R(0) = lr;
}

/* dAcPy_c::setWalkActionAnm - Walk anim rate from speed (mini, belts, uphill, ice, sinking sand) then setNormalWalkAnm
 * (fn_8012BF70, 680 bytes) */
static void py_setWalkActionAnm_2bf70(GM_CTX) {
    GM_FN(0x8012BF70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld32(base, (R(3) + 4240));
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    ctx->f[31].d = frsp(ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C01C; }
    GM_CALLV(0x8012BFC0u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012BFF4; }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22664); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012BFEC; }
    goto L_8012C068;
L_8012BFEC:;
    ctx->f[30].u = ctx->f[0].u;
    goto L_8012C068;
L_8012BFF4:;
    { uint32_t ea_ = (R(2) + -22692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22664); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[31].d);
    { uint32_t ea_ = (R(2) + -22812); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C014; }
    goto L_8012C068;
L_8012C014:;
    ctx->f[30].u = ctx->f[0].u;
    goto L_8012C068;
L_8012C01C:;
    GM_CALLV(0x8012C020u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012C04C; }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C044; }
    goto L_8012C068;
L_8012C044:;
    ctx->f[30].u = ctx->f[0].u;
    goto L_8012C068;
L_8012C04C:;
    { uint32_t ea_ = (R(2) + -22692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C064; }
    goto L_8012C068;
L_8012C064:;
    ctx->f[30].u = ctx->f[0].u;
L_8012C068:;
    R(0) = ld32(base, (R(30) + 4240));
    { uint32_t ea_ = (R(2) + -22804); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C09C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012C080u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012C098; }
    { uint32_t ea_ = (R(2) + -22660); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    goto L_8012C09C;
L_8012C098:;
    { uint32_t ea_ = (R(2) + -22656); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
L_8012C09C:;
    R(3) = ld32(base, (R(30) + 4308));
    R(0) = R(3) & 0x40000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C0B8; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 1))) { goto L_8012C0D0; }
L_8012C0B8:;
    R(0) = R(3) & 0x80000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C0F8; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C0F8; }
L_8012C0D0:;
    { uint32_t ea_ = (R(2) + -22652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C0E8; }
    goto L_8012C0F8;
L_8012C0E8:;
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[29].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012C0F4; }
    ctx->f[0].u = ctx->f[29].u;
L_8012C0F4:;
    ctx->f[30].u = ctx->f[0].u;
L_8012C0F8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012C100u, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C168; }
    R(4) = ld8(base, (R(30) + 840));
    R(3) = (R(30) + 492);
    GM_CALLV(0x8012C114u, 0x80070820u, 0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C168; }
    { uint32_t ea_ = (R(30) + 272); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012C168; }
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012C168; }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d * ctx->f[30].d);
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[29].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012C168; }
    ctx->f[30].u = ctx->f[29].u;
L_8012C168:;
    R(0) = ld32(base, (R(30) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8012C1B0; }
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C1B0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012C188u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C1B0; }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[30].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[29].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012C1A8; }
    goto L_8012C1AC;
L_8012C1A8:;
    ctx->f[29].u = ctx->f[0].u;
L_8012C1AC:;
    ctx->f[30].u = ctx->f[29].u;
L_8012C1B0:;
    R(3) = ld32(base, (R(30) + 4308));
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C1D8; }
    R(0) = R(3) & 0x10000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C1D0; }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
    goto L_8012C1D8;
L_8012C1D0:;
    { uint32_t ea_ = (R(2) + -22720); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d * ctx->f[0].d);
L_8012C1D8:;
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8012C1E8u, 0x8012C640u, 0);
    R(0) = lr;
}

/* dAcPy_c::setWaitActionAnm - Idle anim: credits dance wait, or slope-wait blended by sampled ground angle, else normal wait
 * (fn_8012C220, 956 bytes) */
static void py_setWaitActionAnm_2c220(GM_CTX) {
    GM_FN(0x8012C220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 80);
    R(0) = ld8(base, (R(13) + -21601));
    R(5) = (0 + 0x43300000u);
    st32(base, (f + 32), R(5));
    R(30) = R(3) |R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(31) = R(4) |R(4);
    st32(base, (f + 40), R(5));
    if ((CR_BIT(ctx, 2))) { goto L_8012C2B4; }
    R(4) = (0 + 117);
    GM_CALLV(0x8012C27Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C2B4; }
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 175);
    { uint32_t ea_ = (R(5) + 2144); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 2148); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C2B0u, ctx->ctr, 0);
    goto L_8012C5A4;
L_8012C2B4:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 99);
    GM_CALLV(0x8012C2C0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C2F8; }
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 172);
    { uint32_t ea_ = (R(5) + 2108); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 2112); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C2F4u, ctx->ctr, 0);
    goto L_8012C5A4;
L_8012C2F8:;
    R(29) = (0 + 0x802F0000u);
    R(28) = (int16_t)ld16(base, (R(30) + 4396));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(29) = (R(29) + 20032);
    { uint32_t ea_ = (R(2) + -22632); ctx->f[28].d = ctx->ps1[28] = ldfs(base, ea_); }
    R(27) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[30].u = ld64(base, ea_); }
    R(26) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22736); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
L_8012C31C:;
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 16);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 12);
    { uint32_t ea_ = (R(29) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[28].d + ctx->f[2].d);
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (f + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[3].d); }
    R(8) = (0 + -1);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(9) = (0 + 0);
    R(10) = (0 + 0);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    R(6) = ld8(base, (R(30) + 911));
    R(7) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x8012C364u, 0x80075820u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C3A4; }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[29].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C3A4; }
    R(0) = (int16_t)ld16(base, (f + 8));
    R(27) = (R(27) + 1);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 36), R(0));
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[30].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[0].d);
L_8012C3A4:;
    R(26) = (R(26) + 1);
    R(29) = (R(29) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(26), 3);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8012C31C; }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C3E0; }
    R(0) = R(27) ^ 0x80000000u;
    st32(base, (f + 44), R(0));
    { uint32_t ea_ = (R(2) + -22752); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d / ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 48); st64(base, ea_, ctx->f[0].u); }
    R(28) = ld32(base, (f + 52));
L_8012C3E0:;
    R(0) = (int16_t)R(28);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012C3F4; }
    R(0) = ld32(base, (R(30) + 5464));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C510; }
L_8012C3F4:;
    R(0) = (int16_t)R(28);
    R(4) = ld8(base, (R(30) + 840));
    R(0) = -(int32_t)R(0);
    R(3) = (0 + 0x80430000u);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 36), R(0));
    { uint32_t ea_ = (R(2) + -22752); ctx->f[5].u = ld64(base, ea_); }
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(3) + R(5)); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[5].d);
    { uint32_t ea_ = (R(2) + -21416); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22628); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
    ctx->f[3].u = fctiw_bits(ctx->f[3].d, 1);
    { uint32_t ea_ = (f + 48); st64(base, ea_, ctx->f[3].u); }
    R(0) = ld32(base, (f + 52));
    R(0) = (int16_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 44), R(0));
    { uint32_t ea_ = (f + 40); ctx->f[3].u = ld64(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[5].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C468; }
    ctx->f[3].u = ctx->f[0].u;
L_8012C468:;
    { uint32_t ea_ = (R(2) + -22624); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012C478; }
    ctx->f[3].u = ctx->f[0].u;
L_8012C478:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C4BC; }
    R(4) = (R(2) + -22648);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = ld32(base, (R(4) + R(5)));
    R(5) = (0 + 0x80370000u);
    R(12) = ld32(base, (R(3) + 0));
    R(5) = (R(5) + 3488);
    R(0) = R(4) & 0xFFu;
    R(0) = ((int32_t)R(0) * 12);
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C4B8u, ctx->ctr, 0);
    goto L_8012C4F4;
L_8012C4BC:;
    R(4) = (R(2) + -22648);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = ld32(base, (R(4) + R(5)));
    R(5) = (0 + 0x80370000u);
    R(12) = ld32(base, (R(3) + 0));
    R(5) = (R(5) + 3488);
    R(0) = R(4) & 0xFFu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = ((int32_t)R(0) * 12);
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C4F4u, ctx->ctr, 0);
L_8012C4F4:;
    R(4) = ld32(base, (R(30) + 10852));
    R(0) = (0 + 1);
    R(3) = ld32(base, (R(4) + 380));
    R(3) = R(3) | 0x40u;
    st32(base, (R(4) + 380), R(3));
    st32(base, (R(30) + 5464), R(0));
    goto L_8012C5A4;
L_8012C510:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C560; }
    R(0) = ld8(base, (R(30) + 840));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (R(2) + -22640);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (R(5) + 3488);
    R(4) = ld32(base, (R(4) + R(0)));
    R(12) = ld32(base, (R(3) + 0));
    R(0) = R(4) & 0xFFu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = ((int32_t)R(0) * 12);
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C55Cu, ctx->ctr, 0);
    goto L_8012C5A4;
L_8012C560:;
    R(0) = ld8(base, (R(30) + 840));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (R(2) + -22640);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[3].u = ctx->f[2].u;
    R(0) = R(4) & 0xFFu;
    R(0) = ((int32_t)R(0) * 12);
    R(12) = ld32(base, (R(12) + 92));
    R(5) = R(5) + R(0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C5A4u, ctx->ctr, 0);
L_8012C5A4:;
    R(11) = (f + 80);
    R(0) = lr;
}

/* dAcPy_c::setNormalWalkAnm - Run/dash/carry walk anim at a rate, or ice-slip anims and sound when sliding on ice
 * (fn_8012C640, 824 bytes) */
static void py_setNormalWalkAnm_2c640(GM_CTX) {
    GM_FN(0x8012C640); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    ctx->f[30].u = ctx->f[1].u;
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    GM_CALLV(0x8012C674u, 0x8012C5E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C80C; }
    R(0) = ld32(base, (R(31) + 1156));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C69C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012C77C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012C7BC; }
    goto L_8012C7DC;
L_8012C69C:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C6C0; }
    { uint32_t ea_ = (R(31) + 712); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 1))) { goto L_8012C6D8; }
L_8012C6C0:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22620); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012C760; }
L_8012C6D8:;
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C72C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 125);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1544); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1548); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C728u, ctx->ctr, 0);
    goto L_8012C754;
L_8012C72C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 124);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1532); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1536); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012C754u, ctx->ctr, 0);
L_8012C754:;
    R(0) = (0 + 1);
    st32(base, (R(31) + 1156), R(0));
    goto L_8012C7DC;
L_8012C760:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 888));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C778u, ctx->ctr, 0);
    goto L_8012C7DC;
L_8012C77C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012C784u, 0x80047920u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012C790u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C7DC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 888));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C7B0u, ctx->ctr, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 1156), R(0));
    goto L_8012C7DC;
L_8012C7BC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012C7C4u, 0x80047920u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 888));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C7DCu, ctx->ctr, 0);
L_8012C7DC:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    R(4) = (0 + 230);
    R(6) = (0 + 0);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(5) = ld32(base, (f + 12));
    R(5) = (int16_t)R(5);
    GM_CALLV(0x8012C808u, 0x80057FD0u, 0);
    goto L_8012C950;
L_8012C80C:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 1156), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 98);
    GM_CALLV(0x8012C820u, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C834u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012C85C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 26);
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C854; }
    R(4) = (0 + 110);
L_8012C854:;
    R(30) = (0 + 0);
    goto L_8012C8E4;
L_8012C85C:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x40000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C878; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 1))) { goto L_8012C890; }
L_8012C878:;
    R(0) = R(3) & 0x80000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012C898; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C898; }
L_8012C890:;
    R(4) = (0 + 2);
    goto L_8012C8E4;
L_8012C898:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[31].d = frsp(ctx->f[0].d);
    GM_CALLV(0x8012C8ACu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012C8C4; }
    R(4) = (0 + 2);
    goto L_8012C8E4;
L_8012C8C4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012C8CCu, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012C8E0; }
    R(4) = (0 + 3);
    goto L_8012C8E4;
L_8012C8E0:;
    R(4) = (0 + 4);
L_8012C8E4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(4));
    if ((CR_BIT(ctx, 2))) { goto L_8012C938; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 2))) { goto L_8012C918; }
    R(0) = R(4) & 0xFFu;
    R(3) = (0 + 0x80370000u);
    R(0) = ((int32_t)R(0) * 12);
    R(3) = (R(3) + 3488);
    R(3) = R(3) + R(0);
    { uint32_t ea_ = (R(3) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
L_8012C918:;
    R(3) = ld32(base, (R(31) + 10852));
    ctx->f[1].u = ctx->f[30].u;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C934u, ctx->ctr, 0);
    goto L_8012C950;
L_8012C938:;
    R(3) = ld32(base, (R(31) + 10852));
    ctx->f[1].u = ctx->f[30].u;
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C950u, ctx->ctr, 0);
L_8012C950:;
    R(0) = lr;
}

/* dAcPy_c::walkAction_Wait - Standing still in Walk: wait-frame count, switch to move when speed != 0, wait anim, turning, water-walk timer
 * (fn_8012C9B0, 280 bytes) */
static void py_walkAction_Wait_2c9b0(GM_CTX) {
    GM_FN(0x8012C9B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 880));
    ctx->ctr = R(12);
    GM_CALLV(0x8012C9D4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012C9E8; }
    R(3) = ld32(base, (R(31) + 5468));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 5468), R(0));
L_8012C9E8:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012CA14; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 904));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CA10u, ctx->ctr, 0);
    goto L_8012CAB4;
L_8012CA14:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 888));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CA2Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 99);
    GM_CALLV(0x8012CA38u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012CA54; }
    R(3) = (R(31) + 258);
    R(4) = (0 + 0);
    R(5) = (0 + 1024);
    GM_CALLV(0x8012CA50u, 0x8015F340u, 0);
    goto L_8012CA68;
L_8012CA54:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CA68u, ctx->ctr, 0);
L_8012CA68:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012CA7C; }
    R(0) = (0 + 8);
    st16(base, (R(31) + 10890), R(0));
L_8012CA7C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x8012CA88u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012CAB4; }
    R(3) = (R(31) + 10892);
    GM_CALLV(0x8012CA98u, 0x8012CAD0u, 0);
    R(0) = (int16_t)R(3);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012CAB4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x8012CAACu, 0x80056CB0u, 0);
    R(0) = (0 + 30);
    st16(base, (R(31) + 10894), R(0));
L_8012CAB4:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Walk - initializeState_Walk: ice-lift speed fix, starts wait or move sub-action, Toad walk demo, enables actions
 * (fn_8012CBA0, 304 bytes) */
static void py_initializeState_Walk_2cba0(GM_CTX) {
    GM_FN(0x8012CBA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(31) = ld32(base, (R(3) + 5280));
    GM_CALLV(0x8012CBC0u, 0x80047800u, 0);
    R(0) = ld32(base, (R(30) + 4316));
    R(3) = (0 + 1);
    st32(base, (R(30) + 5472), R(3));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CBDC; }
    R(0) = (0 + 0);
    st32(base, (R(30) + 5472), R(0));
L_8012CBDC:;
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012CC08; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 904));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CC04u, ctx->ctr, 0);
    goto L_8012CC20;
L_8012CC08:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 896));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CC20u, ctx->ctr, 0);
L_8012CC20:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CC34u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012CC44; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012CC44u, 0x80052300u, 0);
L_8012CC44:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 155);
    GM_CALLV(0x8012CC50u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 157);
    GM_CALLV(0x8012CC5Cu, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 158);
    GM_CALLV(0x8012CC68u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 159);
    GM_CALLV(0x8012CC74u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 146);
    GM_CALLV(0x8012CC80u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 160);
    GM_CALLV(0x8012CC8Cu, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 194);
    GM_CALLV(0x8012CC98u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 162);
    GM_CALLV(0x8012CCA4u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 163);
    GM_CALLV(0x8012CCB0u, 0x80056C70u, 0);
    R(0) = (0 + 0);
    st32(base, (R(30) + 5464), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_Walk - executeState_Walk: ground physics, water-run flag, next-action checks, runs wait/move sub-action
 * (fn_8012CCD0, 356 bytes) */
static void py_executeState_Walk_2ccd0(GM_CTX) {
    GM_FN(0x8012CCD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012CCE8u, 0x800477B0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CCFCu, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CD18u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012CD20u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012CD28u, 0x8004BA50u, 0);
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CD58; }
    R(0) = R(3) & 0x20000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CD4C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 194);
    GM_CALLV(0x8012CD48u, 0x80056C70u, 0);
    goto L_8012CD58;
L_8012CD4C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 194);
    GM_CALLV(0x8012CD58u, 0x80056CB0u, 0);
L_8012CD58:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012CD64u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CD7C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012CD7Cu, 0x80056C70u, 0);
L_8012CD7C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 884));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CD90u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012CE20; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012CDB0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012CDC8; }
    goto L_8012CDDC;
L_8012CDB0:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 900));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CDC4u, ctx->ctr, 0);
    goto L_8012CDDC;
L_8012CDC8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 908));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CDDCu, ctx->ctr, 0);
L_8012CDDC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 352));
    R(0) = R(0) & 0x1000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012CE20; }
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CE20; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0xFFFFFFBFu;
    st32(base, (R(3) + 380), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 104));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CE20u, ctx->ctr, 0);
L_8012CE20:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Walk - finalizeState_Walk: resets wait counter/walk anim state, clears action flags, releases slope body anim
 * (fn_8012CE40, 228 bytes) */
static void py_finalizeState_Walk_2ce40(GM_CTX) {
    GM_FN(0x8012CE40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8012CE5Cu, 0x800477A0u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 5468), R(31));
    R(3) = R(30) |R(30);
    R(4) = (0 + 155);
    GM_CALLV(0x8012CE70u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 157);
    GM_CALLV(0x8012CE7Cu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 158);
    GM_CALLV(0x8012CE88u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 159);
    GM_CALLV(0x8012CE94u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 146);
    GM_CALLV(0x8012CEA0u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 160);
    GM_CALLV(0x8012CEACu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 162);
    GM_CALLV(0x8012CEB8u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 143);
    GM_CALLV(0x8012CEC4u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 163);
    GM_CALLV(0x8012CED0u, 0x80056CB0u, 0);
    st32(base, (R(30) + 1156), R(31));
    R(3) = ld32(base, (R(30) + 10852));
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012CF0C; }
    R(3) = ld32(base, (R(30) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0xFFFFFFBFu;
    st32(base, (R(3) + 380), R(0));
    R(3) = ld32(base, (R(30) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 104));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CF0Cu, ctx->ctr, 0);
L_8012CF0C:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Turn - initializeState_Turn: skid turn anim (ice variant), flips direction, turn deceleration
 * (fn_8012CF80, 320 bytes) */
static void py_initializeState_Turn_2cf80(GM_CTX) {
    GM_FN(0x8012CF80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 159);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012CF9Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 162);
    GM_CALLV(0x8012CFA8u, 0x80056C70u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8012CFBCu, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8012CFF4; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 122);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 1508); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012CFF0u, ctx->ctr, 0);
    goto L_8012D020;
L_8012CFF4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 14);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 212); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D020u, ctx->ctr, 0);
L_8012D020:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012D03C; }
    R(4) = (0 + 1);
    goto L_8012D040;
L_8012D03C:;
    R(4) = (0 + 0);
L_8012D040:;
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D050u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 840));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st16(base, (R(31) + 258), R(3));
    R(0) = R(0) ^ 0x1u;
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 840), R(0));
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D07Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D098u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D0A0u, 0x8012D110u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 6);
    GM_CALLV(0x8012D0ACu, 0x8005E3B0u, 0);
    R(0) = lr;
}

/* dAcPy_c::turnPowerSet - Skid deceleration from turn power data: uphill/downhill/flat on ground, air value in the last phase
 * (fn_8012D110, 240 bytes) */
static void py_turnPowerSet_2d110(GM_CTX) {
    GM_FN(0x8012D110); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012D140; }
    R(31) = (0 + 1);
    goto L_8012D150;
L_8012D140:;
    if ((!CR_BIT(ctx, 1))) { goto L_8012D14C; }
    R(31) = (0 + 0);
    goto L_8012D150;
L_8012D14C:;
    R(31) = ld8(base, (R(3) + 840));
L_8012D150:;
    R(3) = R(30) |R(30);
    R(4) = (f + 8);
    GM_CALLV(0x8012D15Cu, 0x8004C0D0u, 0);
    R(0) = ld32(base, (R(30) + 5284));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_8012D174; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012D1E0; }
    goto L_8012D1E8;
L_8012D174:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012D17Cu, 0x8004B1A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D1B0; }
    R(4) = R(31) |R(31);
    R(3) = (R(30) + 492);
    GM_CALLV(0x8012D190u, 0x80070820u, 0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D1A4; }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8012D1B8;
L_8012D1A4:;
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8012D1B8;
L_8012D1B0:;
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8012D1B8:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 137);
    GM_CALLV(0x8012D1C4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D1E8; }
    { uint32_t ea_ = (R(30) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_8012D1E8;
L_8012D1E0:;
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8012D1E8:;
    R(0) = lr;
}

/* dAcPy_c::executeState_Turn - executeState_Turn: skid with smoke until stopped, turned anim, then accelerate the other way and end
 * (fn_8012D250, 576 bytes) */
static void py_executeState_Turn_2d250(GM_CTX) {
    GM_FN(0x8012D250); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012D270u, 0x8012D110u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 884));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D284u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D474; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D2AC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012D31C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012D3D0; }
    goto L_8012D474;
L_8012D2AC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D2B4u, 0x8012D200u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D2D4; }
    R(3) = (0 + 8);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5288), R(3));
    st32(base, (R(31) + 5284), R(0));
L_8012D2D4:;
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x8012D2E0u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D474; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012D310; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012D308; }
    R(0) = (0 + 1);
    goto L_8012D30C;
L_8012D308:;
    R(0) = (0 + 0);
L_8012D30C:;
    st8(base, (R(31) + 840), R(0));
L_8012D310:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D318u, 0x80048BA0u, 0);
    goto L_8012D474;
L_8012D31C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D324u, 0x8012D200u, 0);
    R(3) = ld8(base, (R(31) + 840));
    R(0) = ld8(base, (R(31) + 4148));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012D340; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D33Cu, 0x80048BA0u, 0);
    goto L_8012D474;
L_8012D340:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D474; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D354u, 0x8004D210u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8012D368u, 0x8004BF00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D3A0; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 123);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 1520); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D39Cu, ctx->ctr, 0);
    goto L_8012D474;
L_8012D3A0:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 15);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 224); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D3CCu, ctx->ctr, 0);
    goto L_8012D474;
L_8012D3D0:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8012D3E0u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D444; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012D3F0u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D420; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D400u, 0x80057650u, 0);
    R(0) = ld32(base, (f + 8));
    R(4) = (0 + 0x80430000u);
    R(4) = (R(4) + -18368);
    { uint32_t ea_ = (R(3) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[1].d);
    goto L_8012D444;
L_8012D420:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D428u, 0x80057650u, 0);
    R(0) = ld32(base, (f + 8));
    R(4) = (0 + 0x80430000u);
    R(4) = (R(4) + -18368);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[1].d);
L_8012D444:;
    R(3) = ld8(base, (R(31) + 840));
    R(0) = ld8(base, (R(31) + 4148));
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[31].d); }
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012D46C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012D464u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D474; }
L_8012D46C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D474u, 0x80048BA0u, 0);
L_8012D474:;
    R(0) = lr;
}

/* dAcPy_c::checkCrouch - Down pressed (not carrying/sitting/in sand): Crouch, or PenguinSlide for penguin suit; true if changed
 * (fn_8012D490, 276 bytes) */
static void py_checkCrouch_2d490(GM_CTX) {
    GM_FN(0x8012D490); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 81);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012D4ACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D58C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 15);
    GM_CALLV(0x8012D4C0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D58C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012D58C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 190);
    GM_CALLV(0x8012D4E0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D58C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D4FCu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D50C; }
    R(3) = (0 + 0);
    goto L_8012D590;
L_8012D50C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012D514u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D58C; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D564; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 11);
    GM_CALLV(0x8012D534u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D564; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25392);
    ctx->ctr = R(12);
    GM_CALLV(0x8012D55Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8012D590;
L_8012D564:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23852);
    ctx->ctr = R(12);
    GM_CALLV(0x8012D584u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8012D590;
L_8012D58C:;
    R(3) = (0 + 0);
L_8012D590:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Crouch - initializeState_Crouch: ground or water crouch, stoop anim by origin (walk/other/sit jump), crouch sound
 * (fn_8012D620, 404 bytes) */
static void py_initializeState_Crouch_2d620(GM_CTX) {
    GM_FN(0x8012D620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012D654; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 5284), R(0));
    R(4) = (0 + 159);
    GM_CALLV(0x8012D650u, 0x80056C70u, 0);
    goto L_8012D664;
L_8012D654:;
    R(0) = (0 + 1);
    st32(base, (R(3) + 5284), R(0));
    R(4) = (0 + 170);
    GM_CALLV(0x8012D664u, 0x80056C70u, 0);
L_8012D664:;
    R(0) = ld32(base, (R(31) + 5280));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012D684; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012D6E8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012D718; }
    goto L_8012D744;
L_8012D684:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012D6C0; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 21);
    { uint32_t ea_ = (R(5) + 296); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 300); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012D6BCu, ctx->ctr, 0);
    goto L_8012D744;
L_8012D6C0:;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 21);
    { uint32_t ea_ = (R(2) + -26128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(2) + -22788); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012D6E4u, ctx->ctr, 0);
    goto L_8012D744;
L_8012D6E8:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22788); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 20);
    { uint32_t ea_ = (R(5) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012D714u, ctx->ctr, 0);
    goto L_8012D744;
L_8012D718:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 120);
    { uint32_t ea_ = (R(5) + 1484); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1488); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012D744u, ctx->ctr, 0);
L_8012D744:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D75Cu, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 195);
    R(5) = (0 + 1);
    GM_CALLV(0x8012D770u, 0x80057E70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x8012D77Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x8012D788u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 162);
    GM_CALLV(0x8012D794u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 163);
    GM_CALLV(0x8012D7A0u, 0x80056C70u, 0);
    R(0) = lr;
}

/* dAcPy_c::CrouchActionGround - Ground crouch: crouch jump, crouch slide, sit-jump when off ground, smoke, stand up when Down released
 * (fn_8012D850, 228 bytes) */
static void py_CrouchActionGround_2d850(GM_CTX) {
    GM_FN(0x8012D850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012D888; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 916));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D880u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D920; }
L_8012D888:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D890u, 0x80047B70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D920; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D8A0u, 0x8004B2F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D920; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8012D8E0; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 23916);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D8DCu, ctx->ctr, 0);
    goto L_8012D920;
L_8012D8E0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012D8E8u, 0x8012D5B0u, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012D8F0u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D914; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 916));
    ctx->ctr = R(12);
    GM_CALLV(0x8012D90Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012D920; }
L_8012D914:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x8012D920u, 0x80056CB0u, 0);
L_8012D920:;
    R(0) = lr;
}

/* dAcPy_c::executeState_Crouch - executeState_Crouch: gravity, air steering, turn, runs ground/water crouch action, settles stoop anim
 * (fn_8012DA60, 296 bytes) */
static void py_executeState_Crouch_2da60(GM_CTX) {
    GM_FN(0x8012DA60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012DA78u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8012DA8Cu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012DAB0; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 143);
    GM_CALLV(0x8012DAACu, 0x80056CB0u, 0);
    goto L_8012DAC4;
L_8012DAB0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012DAB8u, 0x8004B9A0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8012DAC4u, 0x80056C70u, 0);
L_8012DAC4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012DACCu, 0x8004C450u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x8012DAE0u, ctx->ctr, 0);
    R(3) = (R(31) + 6080);
    R(4) = (0 + 0);
    R(5) = (0 + 512);
    GM_CALLV(0x8012DAF0u, 0x8015F340u, 0);
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(6) = (int16_t)ld16(base, (R(31) + 258));
    R(4) = (R(4) + 19904);
    R(0) = ((int32_t)R(0) * 12);
    R(5) = (int16_t)ld16(base, (R(31) + 6080));
    R(3) = R(31) |R(31);
    R(5) = R(6) + R(5);
    st16(base, (R(31) + 258), R(5));
    R(12) = R(4) + R(0);
    GM_CALLV(0x8012DB1Cu, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
    if ((CR_BIT(ctx, 2))) { goto L_8012DB38; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 120);
    if ((!CR_BIT(ctx, 2))) { goto L_8012DB74; }
L_8012DB38:;
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012DB40u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012DB74; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 20);
    { uint32_t ea_ = (R(5) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 288); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012DB74u, ctx->ctr, 0);
L_8012DB74:;
    R(0) = lr;
}

/* dAcPy_c::getCarryPos - Position of a carried object: between the hands (lift-up height if lifting), loop-wrapped x
 * (fn_8012DE80, 296 bytes) */
static void py_getCarryPos_2de80(GM_CTX) {
    GM_FN(0x8012DE80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 11);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = ld32(base, (R(4) + 10852));
    R(4) = (f + 44);
    GM_CALLV(0x8012DEACu, 0x800D5790u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 32);
    R(5) = (0 + 14);
    GM_CALLV(0x8012DEBCu, 0x800D5790u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012DED0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012DF6C; }
    { uint32_t ea_ = (f + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[6].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d * ctx->f[6].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[6].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[5].d); }
    GM_CALLV(0x8012DF28u, 0x80101AA0u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012DF50; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012DF44u, 0x8012DE20u, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
L_8012DF50:;
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    goto L_8012DF90;
L_8012DF6C:;
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8012DF74u, 0x80101AA0u, 0);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[2].d = frsp(ctx->f[1].d);
    { uint32_t ea_ = (f + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
L_8012DF90:;
    R(0) = lr;
}

/* dAcPy_c::getLiftUpPos - Position of a player lifted overhead: offset hand joints averaged, min height above the player
 * (fn_8012DFB0, 356 bytes) */
static void py_getLiftUpPos_2dfb0(GM_CTX) {
    GM_FN(0x8012DFB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012DFD4u, 0x80056E30u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (f + 144);
    R(5) = (0 + 11);
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x8012DFECu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 96);
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    GM_CALLV(0x8012E000u, 0x801C0BD0u, 0);
    R(3) = (f + 144);
    R(4) = (f + 96);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8012E010u, 0x801C0540u, 0);
    R(3) = (f + 144);
    R(4) = (f + 32);
    GM_CALLV(0x8012E01Cu, 0x8016F130u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012E024u, 0x80056E30u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (f + 144);
    R(5) = (0 + 14);
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E03Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 48);
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    GM_CALLV(0x8012E050u, 0x801C0BD0u, 0);
    R(3) = (f + 144);
    R(4) = (f + 48);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8012E060u, 0x801C0540u, 0);
    R(3) = (f + 144);
    R(4) = (f + 20);
    GM_CALLV(0x8012E06Cu, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x8012E0BCu, 0x80101AA0u, 0);
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[1].d); }
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012E0FC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012E0D8u, 0x8012DE20u, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012E0FC; }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[0].d); }
L_8012E0FC:;
    R(0) = lr;
}

/* dAcPy_c::checkSpinLiftUpReserve - Reserves the nearest player that can be spin-lifted (closest x) from a collider contact
 * (fn_8012E140, 176 bytes) */
static void py_checkSpinLiftUpReserve_2e140(GM_CTX) {
    GM_FN(0x8012E140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(31) = ld32(base, (R(4) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012E1D4; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 116));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E180u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012E1D4; }
    R(3) = R(29) |R(29);
    R(4) = R(31) |R(31);
    R(5) = (0 + 0);
    GM_CALLV(0x8012E198u, 0x8012E400u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012E1A4; }
    goto L_8012E1D4;
L_8012E1A4:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8012E1ACu, 0x8008C570u, 0);
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 10200); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012E1D4; }
    R(0) = ld32(base, (R(31) + 0));
    st32(base, (R(29) + 10196), R(0));
    { uint32_t ea_ = (R(29) + 10200); stfs(base, ea_, ctx->f[1].d); }
L_8012E1D4:;
    R(0) = lr;
}

/* dAcPy_c::releaseCarryActor - Drops the carried actor (player falls off, object gets carry-fall) and cancels carrying
 * (fn_8012E5A0, 172 bytes) */
static void py_releaseCarryActor_2e5a0(GM_CTX) {
    GM_FN(0x8012E5A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E5C8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012E634; }
    R(3) = ld32(base, (R(30) + 10872));
    GM_CALLV(0x8012E5D8u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8012E628; }
    R(0) = ld8(base, (R(3) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012E5FC; }
    R(4) = R(30) |R(30);
    GM_CALLV(0x8012E5F8u, 0x8012E650u, 0);
    goto L_8012E628;
L_8012E5FC:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = R(30) |R(30);
    R(5) = (0 + 20);
    R(12) = ld32(base, (R(12) + 124));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E614u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 300));
    R(0) = R(0) | 0x1u;
    st32(base, (R(31) + 300), R(0));
    R(0) = ld8(base, (R(30) + 840));
    st8(base, (R(31) + 304), R(0));
L_8012E628:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8012E634u, 0x8012E510u, 0);
L_8012E634:;
    R(0) = lr;
}

/* dAcPy_c::setCarryOffFall - Being dropped by a carrier: face its direction, small push forward, change to Fall
 * (fn_8012E650, 136 bytes) */
static void py_setCarryOffFall_2e650(GM_CTX) {
    GM_FN(0x8012E650); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(6) = (R(6) + -18368);
    R(5) = (0 + 0x80370000u);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4384); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(7) = ld8(base, (R(4) + 840));
    R(4) = (R(5) + 23724);
    st8(base, (R(3) + 840), R(7));
    R(5) = (0 + 0);
    R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 172); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E6B8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x8012E6C4u, 0x80056C70u, 0);
    R(0) = lr;
}

/* dAcPy_c::checkCarryThrow - If a throw is possible: PropelThrow when propeller flying, else Throw; true if thrown
 * (fn_8012E760, 188 bytes) */
static void py_checkCarryThrow_2e760(GM_CTX) {
    GM_FN(0x8012E760); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012E778u, 0x8012E6E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012E804; }
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E794u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 25136);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E7ACu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012E7DC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24944);
    ctx->ctr = R(12);
    GM_CALLV(0x8012E7D4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8012E808;
L_8012E7DC:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24880);
    ctx->ctr = R(12);
    GM_CALLV(0x8012E7FCu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8012E808;
L_8012E804:;
    R(3) = (0 + 0);
L_8012E808:;
    R(0) = lr;
}

/* dAcPy_c::initializeThrowCommonBase - Throw start: throw voice, swim/carry-player/carry throw anim, face direction, THROW status
 * (fn_8012E820, 276 bytes) */
static void py_initializeThrowCommonBase_2e820(GM_CTX) {
    GM_FN(0x8012E820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 19);
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E84Cu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012E888; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 37);
    { uint32_t ea_ = (R(5) + 488); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 492); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8012E884u, ctx->ctr, 0);
    goto L_8012E8F8;
L_8012E888:;
    R(3) = ld32(base, (R(31) + 10872));
    GM_CALLV(0x8012E890u, 0x80162D00u, 0);
    R(0) = ld8(base, (R(3) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012E8CC; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 111);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 1376); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E8C8u, ctx->ctr, 0);
    goto L_8012E8F8;
L_8012E8CC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 27);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 368); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E8F8u, ctx->ctr, 0);
L_8012E8F8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8012E910u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 24);
    GM_CALLV(0x8012E920u, 0x80056C70u, 0);
    R(0) = lr;
}

/* dAcPy_c::setThrowActor - Releases the thrown actor: a player goes into RollSlip with throw speed and wall/roof-clipped pos
 * (fn_8012EA10, 940 bytes) */
static void py_setThrowActor_2ea10(GM_CTX) {
    GM_FN(0x8012EA10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012EA44u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012ED98; }
    R(3) = ld32(base, (R(30) + 10872));
    GM_CALLV(0x8012EA54u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8012ED8C; }
    R(0) = ld8(base, (R(3) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012ED78; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0x80370000u);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24496);
    ctx->ctr = R(12);
    GM_CALLV(0x8012EA88u, ctx->ctr, 0);
    R(4) = (0 + 0x80320000u);
    R(3) = (0 + 0x80430000u);
    R(4) = (R(4) + 21312);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[1].d); }
    R(0) = ld8(base, (R(30) + 840));
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + 72); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[4].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[4].d * ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012EAE8; }
    { uint32_t ea_ = (R(2) + -22612); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012EAE8; }
    ctx->f[31].u = ctx->f[0].u;
L_8012EAE8:;
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[31].d); }
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(5) = (0 + 10);
    GM_CALLV(0x8012EAFCu, 0x800541E0u, 0);
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(3) = (R(3) + -18368);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(31) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(2) + -22608); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[31].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[2].d); }
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8012EB48; }
    ctx->f[4].u = ctx->f[0].u;
    goto L_8012EB58;
L_8012EB48:;
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012EB58; }
    ctx->f[4].u = ctx->f[0].u;
L_8012EB58:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (f + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[2].d); }
    R(12) = ld32(base, (R(30) + 96));
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(12) + 240));
    ctx->ctr = R(12);
    GM_CALLV(0x8012EB90u, ctx->ctr, 0);
    R(4) = ld32(base, (R(3) + 12));
    R(3) = (0 + 0x43300000u);
    st32(base, (f + 64), R(3));
    R(6) = (0 + 0x80430000u);
    R(4) = R(4) ^ 0x80000000u;
    R(0) = ld8(base, (R(30) + 840));
    st32(base, (f + 68), R(4));
    R(6) = (R(6) + -18368);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[1].u = ld64(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 64); ctx->f[0].u = ld64(base, ea_); }
    R(3) = (f + 40);
    { uint32_t ea_ = (f + 60); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(4) = (f + 28);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(5) = (f + 12);
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(7) = (0 + 1);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
    { uint32_t ea_ = (f + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[4].d); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
    ctx->f[2].d = frsp(ctx->f[2].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(6) = ld8(base, (R(30) + 911));
    GM_CALLV(0x8012EC10u, 0x80075FD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012ECA8; }
    R(0) = ld32(base, (R(30) + 4240));
    R(29) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012EC8C; }
    { uint32_t ea_ = (R(2) + -22604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 16);
    { uint32_t ea_ = (f + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (f + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(7) = (0 + -1);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    R(5) = ld8(base, (R(30) + 911));
    GM_CALLV(0x8012EC60u, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012EC8C; }
    { uint32_t ea_ = (R(2) + -22604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012EC8C; }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    R(29) = (0 + 1);
L_8012EC8C:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012ECA8; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
L_8012ECA8:;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 40);
    { uint32_t ea_ = (f + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 12);
    { uint32_t ea_ = (f + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[2].d); }
    R(5) = ld8(base, (R(30) + 911));
    GM_CALLV(0x8012ECDCu, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012ED48; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 236));
    ctx->ctr = R(12);
    GM_CALLV(0x8012ECF8u, ctx->ctr, 0);
    R(3) = ld32(base, (R(3) + 12));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 64), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 68), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 64); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[3].d);
    { uint32_t ea_ = (f + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d / ctx->f[1].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012ED48; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8012ED48:;
    { uint32_t ea_ = (f + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 184); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 188); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 192); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8012ED74u, 0x80055D00u, 0);
    goto L_8012ED8C;
L_8012ED78:;
    R(0) = ld32(base, (R(3) + 300));
    R(0) = R(0) | 0x3u;
    st32(base, (R(3) + 300), R(0));
    R(0) = ld8(base, (R(30) + 840));
    st8(base, (R(3) + 304), R(0));
L_8012ED8C:;
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x8012ED98u, 0x8012E510u, 0);
L_8012ED98:;
    R(0) = lr;
}

/* dAcPy_c::executeThrowCommon - Throw update: release on the throw frame (jump allowed), then Walk/Fall/Swim when the anim ends
 * (fn_8012EE20, 532 bytes) */
static void py_executeThrowCommon_2ee20(GM_CTX) {
    GM_FN(0x8012EE20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012EE4C; }
    R(4) = (0 + 143);
    GM_CALLV(0x8012EE48u, 0x80056CB0u, 0);
    goto L_8012EE54;
L_8012EE4C:;
    R(4) = (0 + 143);
    GM_CALLV(0x8012EE54u, 0x80056C70u, 0);
L_8012EE54:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012EE74; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8012EF1C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8012EFEC; }
    goto L_8012F020;
L_8012EE74:;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 37);
    if ((!CR_BIT(ctx, 2))) { goto L_8012EEAC; }
    { uint32_t ea_ = (R(2) + -22600); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012EE90u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F020; }
    R(0) = (0 + 2);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012EEA8u, 0x8012EA10u, 0);
    goto L_8012F020;
L_8012EEAC:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012EEE4; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8012EEC0u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012EEE4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8012EED4u, 0x80145E90u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012EEDCu, 0x801275B0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012EEE4u, 0x80127F10u, 0);
L_8012EEE4:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012EEF4u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F020; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012EF0Cu, 0x8012EA10u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x8012EF18u, 0x80056C70u, 0);
    goto L_8012F020;
L_8012EF1C:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012EF38; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012EF30u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F020; }
L_8012EF38:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012EF44u, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22596); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8012EFB4; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012EF94; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_8012EFB4; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x8012EF90u, ctx->ctr, 0);
    goto L_8012F020;
L_8012EF94:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8012EFB4u, ctx->ctr, 0);
L_8012EFB4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012EFC0u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F020; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x8012EFE8u, ctx->ctr, 0);
    goto L_8012F020;
L_8012EFEC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012EFF8u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F020; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24172);
    ctx->ctr = R(12);
    GM_CALLV(0x8012F020u, ctx->ctr, 0);
L_8012F020:;
    R(0) = lr;
}

/* dAcPy_c::isSpinLiftUpEnable - Can this player be spin-lifted by another? (not carrying, riding, in demo, stunned etc.)
 * (fn_8012F1A0, 204 bytes) */
static void py_isSpinLiftUpEnable_2f1a0(GM_CTX) {
    GM_FN(0x8012F1A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 122);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012F1BCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F1CCu, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F1E8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(0) = ld32(base, (R(31) + 4104));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 147);
    GM_CALLV(0x8012F208u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8012F21Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x8012F230u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F24C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 8);
    GM_CALLV(0x8012F244u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F254; }
L_8012F24C:;
    R(3) = (0 + 0);
    goto L_8012F258;
L_8012F254:;
    R(3) = (0 + 1);
L_8012F258:;
    R(0) = lr;
}

/* dAcPy_c::setSpinLiftUpActor - Get picked up by a spinning player: store carrier as ride actor and enter CarryPlayer
 * (fn_8012F270, 200 bytes) */
static void py_setSpinLiftUpActor_2f270(GM_CTX) {
    GM_FN(0x8012F270); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4104));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F320; }
    R(0) = ld32(base, (R(4) + 0));
    st32(base, (R(3) + 4104), R(0));
    { uint32_t ea_ = R(3) + 5220; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F2ACu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(31) = (0 + 0x80370000u);
    R(4) = (R(31) + 25200);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F2C4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012F2E8; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 25200);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F2E8u, ctx->ctr, 0);
L_8012F2E8:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(31) = ld32(base, (R(13) + -22136));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F300u, ctx->ctr, 0);
    R(4) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(0) = ld8(base, (R(4) + 0));
    R(5) = (0 + 7);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8012F320u, 0x800D8BB0u, 0);
L_8012F320:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_LiftUp - initializeState_LiftUp: lifting a player overhead, lift voice and sound, share star, start spin-up anim
 * (fn_8012F340, 284 bytes) */
static void py_initializeState_LiftUp_2f340(GM_CTX) {
    GM_FN(0x8012F340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 138);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8012F360u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 151);
    GM_CALLV(0x8012F36Cu, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 70);
    GM_CALLV(0x8012F378u, 0x80056C70u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 10204); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8012F388u, 0x8012DBE0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(31) = R(3) |R(3);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 992));
    R(4) = R(31) |R(31);
    ctx->ctr = R(12);
    GM_CALLV(0x8012F3A4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F3CC; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 20);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F3C8u, ctx->ctr, 0);
    goto L_8012F3E8;
L_8012F3CC:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 18);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F3E8u, ctx->ctr, 0);
L_8012F3E8:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 331);
    R(5) = (0 + 0);
    GM_CALLV(0x8012F3F8u, 0x80057E70u, 0);
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 108);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 1340); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F424u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 10000);
    { uint32_t ea_ = (R(2) + -22592); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 9504), R(3));
    st32(base, (R(30) + 10212), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_LiftUp - executeState_LiftUp: spin slowdown, spin attack cc, can throw or jump after 18 frames, ends into Walk
 * (fn_8012F4C0, 524 bytes) */
static void py_executeState_LiftUp_2f4c0(GM_CTX) {
    GM_FN(0x8012F4C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(2) + -22588); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = ld32(base, (R(3) + 10212));
    st32(base, (f + 48), R(0));
    R(4) = (R(4) + 1);
    R(0) = R(4) ^ 0x80000000u;
    st32(base, (f + 52), R(0));
    { uint32_t ea_ = (f + 48); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (R(3) + 10212), R(4));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8012F514; }
    ctx->f[1].u = ctx->f[0].u;
L_8012F514:;
    { uint32_t ea_ = (R(3) + 10204); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (0 + 0);
    R(5) = (0 + 250);
    R(3) = (R(3) + 9504);
    GM_CALLV(0x8012F528u, 0x8015F340u, 0);
    R(3) = (int16_t)ld16(base, (R(31) + 9504));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F544; }
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    R(0) = R(0) + R(3);
    st16(base, (R(31) + 258), R(0));
    goto L_8012F558;
L_8012F544:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F558u, ctx->ctr, 0);
L_8012F558:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F560u, 0x80141EE0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F568u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F57Cu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 10212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    if ((CR_BIT(ctx, 1))) { goto L_8012F59C; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8012F598u, 0x8004C450u, 0);
    goto L_8012F684;
L_8012F59C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F5A4u, 0x8004B9A0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F5ACu, 0x8004C450u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F5B4u, 0x8012E760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F5F8; }
    R(3) = (R(31) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x8012F5C8u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F6B8; }
    R(0) = ld32(base, (f + 8));
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 840), R(0));
    R(4) = R(0) & 0xFFu;
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8012F5F0u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    goto L_8012F6B8;
L_8012F5F8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8012F600u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F684; }
    R(7) = ld32(base, (R(31) + 4276));
    R(3) = R(31) |R(31);
    R(0) = ld32(base, (R(31) + 4280));
    R(4) = (f + 32);
    st32(base, (f + 36), R(0));
    R(5) = (f + 16);
    R(6) = (0 + 1);
    st32(base, (f + 32), R(7));
    R(7) = ld32(base, (R(31) + 4284));
    R(0) = ld32(base, (R(31) + 4288));
    st32(base, (f + 44), R(0));
    st32(base, (f + 40), R(7));
    R(7) = ld32(base, (R(31) + 4244));
    R(0) = ld32(base, (R(31) + 4248));
    st32(base, (f + 20), R(0));
    st32(base, (f + 16), R(7));
    R(7) = ld32(base, (R(31) + 4252));
    R(0) = ld32(base, (R(31) + 4256));
    st32(base, (f + 28), R(0));
    st32(base, (f + 24), R(7));
    GM_CALLV(0x8012F65Cu, 0x80142F20u, 0);
    R(3) = R(31) |R(31);
    R(4) = (f + 32);
    R(5) = (f + 16);
    GM_CALLV(0x8012F66Cu, 0x801430E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F6B8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 72);
    GM_CALLV(0x8012F680u, 0x80056C70u, 0);
    goto L_8012F6B8;
L_8012F684:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8012F690u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012F6B8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x8012F6B8u, ctx->ctr, 0);
L_8012F6B8:;
    R(0) = lr;
}

/* dAcPy_c::setSwimAction - Entering water: change to Swim (initial / fireball / entering arg) unless already swimming; true if so
 * (fn_8012FA00, 264 bytes) */
static void py_setSwimAction_2fa00(GM_CTX) {
    GM_FN(0x8012FA00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 69);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012FA1Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FA4C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x8012FA30u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FA4C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 58);
    GM_CALLV(0x8012FA44u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012FA54; }
L_8012FA4C:;
    R(3) = (0 + 0);
    goto L_8012FAF4;
L_8012FA54:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012FAF0; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012FA90; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24172);
    ctx->ctr = R(12);
    GM_CALLV(0x8012FA8Cu, ctx->ctr, 0);
    goto L_8012FAE8;
L_8012FA90:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 166);
    GM_CALLV(0x8012FA9Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012FAC8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24172);
    ctx->ctr = R(12);
    GM_CALLV(0x8012FAC4u, ctx->ctr, 0);
    goto L_8012FAE8;
L_8012FAC8:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24172);
    ctx->ctr = R(12);
    GM_CALLV(0x8012FAE8u, ctx->ctr, 0);
L_8012FAE8:;
    R(3) = (0 + 1);
    goto L_8012FAF4;
L_8012FAF0:;
    R(3) = (0 + 0);
L_8012FAF4:;
    R(0) = lr;
}

/* dAcPy_c::setWaterInEffect - Water entry splash: bubble splash, big splash/wave for deep water (W4 castle), else small splash and sound
 * (fn_8012FB10, 480 bytes) */
static void py_setWaterInEffect_2fb10(GM_CTX) {
    GM_FN(0x8012FB10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4308));
    R(4) = ld32(base, (R(13) + -21688));
    R(0) = R(0) & 0x40000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012FB8C; }
    R(4) = (0 + 324);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FB4Cu, 0x80057E70u, 0);
    R(3) = (int16_t)ld16(base, (R(31) + 4440));
    R(0) = (0 + 0);
    R(4) = (0 + 0x80320000u);
    R(6) = (R(31) + 4428);
    R(3) = -(int32_t)R(3);
    st16(base, (f + 8), R(0));
    R(4) = (R(4) + 19928);
    R(7) = (f + 8);
    st16(base, (f + 10), R(0));
    R(5) = (0 + 0);
    R(8) = (0 + 0);
    st16(base, (f + 12), R(3));
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8012FB88u, 0x8008FB60u, 0);
    goto L_8012FCD4;
L_8012FB8C:;
    R(0) = ld8(base, (R(4) + 4620));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FBB4; }
    R(0) = ld8(base, (R(4) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FBB4; }
    R(0) = ld8(base, (R(4) + 4622));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FBB4; }
    R(5) = (0 + 1);
L_8012FBB4:;
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    { uint32_t ea_ = (R(3) + 4408); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_8012FBE0; }
    R(0) = ld32(base, (R(3) + 4416));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FC58; }
L_8012FBE0:;
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FC08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 330);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FC00u, 0x80057E70u, 0);
    R(4) = (0 + 3);
    goto L_8012FC2C;
L_8012FC08:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 328);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FC18u, 0x80057E70u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    R(4) = (0 + 2);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FC2C; }
    { uint32_t ea_ = (R(2) + -22696); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_8012FC2C:;
    ctx->f[1].u = ctx->f[31].u;
    R(3) = ld32(base, (R(13) + -22160));
    R(6) = ld8(base, (R(31) + 911));
    R(5) = (f + 16);
    GM_CALLV(0x8012FC40u, 0x800D2CF0u, 0);
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 1);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8012FC54u, 0x80078410u, 0);
    goto L_8012FCD4;
L_8012FC58:;
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FC70; }
    { uint32_t ea_ = (R(2) + -22584); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_8012FC7C;
L_8012FC70:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FC7C; }
    { uint32_t ea_ = (R(2) + -22696); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_8012FC7C:;
    R(3) = ld32(base, (R(13) + -22160));
    R(5) = (f + 16);
    R(6) = ld8(base, (R(31) + 911));
    R(4) = (0 + 4);
    GM_CALLV(0x8012FC90u, 0x800D2CF0u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FCB0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 358);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FCACu, 0x80057E70u, 0);
    goto L_8012FCC0;
L_8012FCB0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 356);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FCC0u, 0x80057E70u, 0);
L_8012FCC0:;
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 0);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8012FCD4u, 0x80078410u, 0);
L_8012FCD4:;
    R(0) = lr;
}

/* dAcPy_c::setWaterSurfaceSwimEffect - Swimming at the surface: Wm_mr_waterswim and Wm_en_cmnwater02 ripple effects scaled by size
 * (fn_8012FF40, 252 bytes) */
static void py_setWaterSurfaceSwimEffect_2ff40(GM_CTX) {
    GM_FN(0x8012FF40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8012FF58u, 0x800552D0u, 0);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_80130028; }
    { uint32_t ea_ = (R(31) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[1].d); }
    st16(base, (f + 8), R(0));
    st16(base, (f + 10), R(0));
    st16(base, (f + 12), R(0));
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FFA4; }
    R(0) = (0 + -32768);
    st16(base, (f + 10), R(0));
L_8012FFA4:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8012FFBCu, ctx->ctr, 0);
    R(6) = (0 + 0x802F0000u);
    R(5) = (0 + 0x80320000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(31) + 8900);
    R(6) = (R(6) + 20056);
    R(5) = (R(5) + 19792);
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(7) = (f + 28);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(9) = (f + 16);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80130000u, 0x8008FBA0u, 0);
    R(3) = ld8(base, (R(31) + 909));
    R(5) = (0 + 0x80320000u);
    R(4) = (R(31) + 9196);
    R(7) = (f + 28);
    R(3) = (int8_t)R(3);
    R(5) = (R(5) + 19808);
    R(8) = (f + 8);
    R(9) = (f + 16);
    R(6) = (0 + 0);
    GM_CALLV(0x80130028u, 0x8008FBA0u, 0);
L_80130028:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Swim - initializeState_Swim: swim flags, entry speed caps, choose swim/walk/penguin/fireball sub-action, splash
 * (fn_801300E0, 604 bytes) */
static void py_initializeState_Swim_300e0(GM_CTX) {
    GM_FN(0x801300E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 58);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80130108u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80130114u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x80130120u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x8013012Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x80130138u, 0x80056CB0u, 0);
    R(30) = ld32(base, (R(31) + 5280));
    R(3) = (0 + 0);
    st32(base, (R(31) + 8284), R(3));
    R(0) = (R(30) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    st8(base, (R(31) + 8288), R(3));
    st32(base, (R(31) + 8280), R(3));
    if ((CR_BIT(ctx, 1))) { goto L_8013019C; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(2) + -22580); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 30);
    st32(base, (R(31) + 8280), R(3));
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    st16(base, (R(31) + 10894), R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_8013017C; }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8013017C:;
    R(0) = ld32(base, (R(31) + 8304));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013019C; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22708); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013019C; }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8013019C:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_801301B0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801301ACu, 0x80131700u, 0);
    goto L_801302D8;
L_801301B0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801301B8u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130258; }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(31) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    R(5) = ld8(base, (R(31) + 911));
    R(6) = ld8(base, (R(31) + 4149));
    GM_CALLV(0x801301F4u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130258; }
    { uint32_t ea_ = (R(31) + 4144); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    R(4) = ld32(base, (R(31) + 4240));
    R(5) = (0 + 1);
    GM_CALLV(0x80130210u, 0x80142510u, 0);
    R(3) = ld32(base, (R(3) + 28));
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(3) ^ 0x80000000u;
    st32(base, (f + 28), R(3));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[31].d);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[4].u = ld64(base, ea_); }
    st32(base, (f + 24), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80130258; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130258u, 0x8012E5A0u, 0);
L_80130258:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
    R(30) = (0 + 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80130268; }
    R(30) = (0 + 0);
L_80130268:;
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_801302B0; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80130288u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801302A0; }
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x8013029Cu, 0x80130DA0u, 0);
    goto L_801302D8;
L_801302A0:;
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x801302ACu, 0x80130500u, 0);
    goto L_801302D8;
L_801302B0:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801302CC; }
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x801302C8u, 0x80130B20u, 0);
    goto L_801302D8;
L_801302CC:;
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x801302D8u, 0x80130500u, 0);
L_801302D8:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801302F8; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801302F8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801302F8u, 0x8012FB10u, 0);
L_801302F8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8013030Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013031C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013031Cu, 0x80052390u, 0);
L_8013031C:;
    R(0) = lr;
}

/* dAcPy_c::setWaterSurfaceJump - Leaving water at the surface: Fall when out, or jump out with A (3.5, mini 2.625); true if left water
 * (fn_80130340, 444 bytes) */
static void py_setWaterSurfaceJump_30340(GM_CTX) {
    GM_FN(0x80130340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80130364u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013039C; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80130394; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130380u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013039C; }
    R(0) = (0 + 20);
    st8(base, (R(31) + 8288), R(0));
    goto L_8013039C;
L_80130394:;
    R(0) = (0 + 20);
    st8(base, (R(31) + 8288), R(0));
L_8013039C:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801304DC; }
    R(0) = R(3) & 0x8000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80130424; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x801303C4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801303D8; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80130424; }
L_801303D8:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_801303FC; }
    R(0) = ld8(base, (R(31) + 8289));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801303FC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x801303FCu, 0x8013BB90u, 0);
L_801303FC:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8013041Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_801304E0;
L_80130424:;
    R(0) = ld8(base, (R(31) + 8288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801304DC; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80130454; }
    R(0) = ld8(base, (R(31) + 8289));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80130454; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80130454u, 0x8013BB90u, 0);
L_80130454:;
    { uint32_t ea_ = (R(2) + -22728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130460u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013046C; }
    { uint32_t ea_ = (R(2) + -22576); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_8013046C:;
    R(3) = (0 + 0x80310000u);
    R(0) = (0 + 1);
    R(3) = (R(3) + -30288);
    st32(base, (f + 8), R(3));
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[31].d); }
    st32(base, (f + 16), R(0));
    st32(base, (f + 20), R(0));
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_8013049C; }
    R(0) = (0 + 0);
    st32(base, (f + 20), R(0));
L_8013049C:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (f + 8);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23660);
    ctx->ctr = R(12);
    GM_CALLV(0x801304BCu, ctx->ctr, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x801304C8u, 0x8005E3B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x801304D4u, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_801304E0;
L_801304DC:;
    R(3) = (0 + 0);
L_801304E0:;
    R(0) = lr;
}

/* dAcPy_c::setSwimAction_Swim - Switches to the swimming sub-action with the SWIM_WAIT anim
 * (fn_80130500, 172 bytes) */
static void py_setSwimAction_Swim_30500(GM_CTX) {
    GM_FN(0x80130500); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(4) = (0 + 0);
    R(0) = (0 + 4);
    R(31) = R(3) |R(3);
    st8(base, (R(3) + 8289), R(4));
    st32(base, (R(3) + 5284), R(4));
    st32(base, (R(3) + 8284), R(0));
    st8(base, (R(3) + 8288), R(4));
    if ((!CR_BIT(ctx, 2))) { goto L_80130564; }
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 36);
    { uint32_t ea_ = (R(5) + 476); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 480); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80130560u, ctx->ctr, 0);
    goto L_80130590;
L_80130564:;
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 36);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 476); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80130590u, ctx->ctr, 0);
L_80130590:;
    R(0) = (0 + 0);
    st16(base, (R(31) + 256), R(0));
    R(0) = lr;
}

/* dAcPy_c::SwimAction_Swim - Swimming: water speeds, throw, surface jump, land on floor, paddle with A (capped rise), flutter kick
 * (fn_801305B0, 1104 bytes) */
static void py_SwimAction_Swim_305b0(GM_CTX) {
    GM_FN(0x801305B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_801305F8; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x801305E0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801305F8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x801305F4u, 0x80130DA0u, 0);
    goto L_801309EC;
L_801305F8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130600u, 0x80131990u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80130614u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013061Cu, 0x8012E6E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013064C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 19);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80130640u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130648u, 0x8012EA10u, 0);
    goto L_801309EC;
L_8013064C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130654u, 0x80130340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80130684; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_80130684; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80130680u, 0x80130B20u, 0);
    goto L_801309EC;
L_80130684:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013068Cu, 0x8012FF40u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801306EC; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x801306A0u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801306D8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 318);
    R(5) = (0 + 0);
    GM_CALLV(0x801306B8u, 0x80057E70u, 0);
    { uint32_t ea_ = (R(31) + 236); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22572); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801306D8; }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_801306D8:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x200000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801306EC; }
    { uint32_t ea_ = (R(2) + -22568); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_801306EC:;
    R(0) = ld8(base, (R(31) + 8289));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013071C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_801307B8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_801308A8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80130950; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013099C; }
    goto L_801309EC;
L_8013071C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130724u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130770; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 40);
    { uint32_t ea_ = (R(5) + 524); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 528); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80130760u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 64);
    GM_CALLV(0x8013076Cu, 0x80056C70u, 0);
    goto L_801309EC;
L_80130770:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130778u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(0) = (0 + 3);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 35);
    { uint32_t ea_ = (R(5) + 464); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 468); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801307B4u, ctx->ctr, 0);
    goto L_801309EC;
L_801307B8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801307C0u, 0x8012FE50u, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x801307C8u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130814; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x801307DCu, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22564); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80130814; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x80130800u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130808u, 0x8012FEF0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 64);
    GM_CALLV(0x80130814u, 0x80056C70u, 0);
L_80130814:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80130820u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130830u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130870; }
    R(0) = (0 + 3);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 35);
    { uint32_t ea_ = (R(5) + 464); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 468); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013086Cu, ctx->ctr, 0);
    goto L_801309EC;
L_80130870:;
    R(0) = (0 + 2);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 41);
    { uint32_t ea_ = (R(5) + 536); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 540); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801308A4u, ctx->ctr, 0);
    goto L_801309EC;
L_801308A8:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x801308C0u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x801308D0u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801308F0; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22564); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x801308E8u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130900; }
L_801308F0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 319);
    R(5) = (0 + 0);
    GM_CALLV(0x80130900u, 0x80057E70u, 0);
L_80130900:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130908u, 0x80130040u, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130910u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(0) = (0 + 2);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 41);
    { uint32_t ea_ = (R(5) + 536); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 540); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013094Cu, ctx->ctr, 0);
    goto L_801309EC;
L_80130950:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013095Cu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 36);
    { uint32_t ea_ = (R(5) + 476); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 480); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80130998u, ctx->ctr, 0);
    goto L_801309EC;
L_8013099C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x801309B0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801309EC; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 8289), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 36);
    { uint32_t ea_ = (R(5) + 476); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 480); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801309ECu, ctx->ctr, 0);
L_801309EC:;
    R(0) = lr;
}

/* dAcPy_c::setSwimActionWalkAnm - Underwater walking anim: standing when still, SWIM_WALK with faster rate when reversing
 * (fn_80130A70, 172 bytes) */
static void py_setSwimActionWalkAnm_30a70(GM_CTX) {
    { uint32_t ea_ = (R(3) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80130AA8; }
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 39);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 512); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 516); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
L_80130AA8:;
    { uint32_t ea_ = (R(3) + 272); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((CR_BIT(ctx, 2))) { goto L_80130AFC; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80130AFC; }
    ctx->f[3].u = ctx->f[2].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -30764); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[1].u;
    ctx->f[3].d = frsp(ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80130AEC; }
    ctx->f[1].u = ctx->f[0].u;
    goto L_80130AFC;
L_80130AEC:;
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80130AFC; }
    ctx->f[1].u = ctx->f[0].u;
L_80130AFC:;
    R(3) = ld32(base, (R(3) + 10852));
    R(4) = (0 + 38);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}

/* dAcPy_c::SwimAction_Walk - Walking underwater: water speeds, surface/ground jump on A, swim when leaving floor, crouch
 * (fn_80130C10, 196 bytes) */
static void py_SwimAction_Walk_30c10(GM_CTX) {
    GM_FN(0x80130C10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80130C3C; }
    R(4) = (0 + 1);
    GM_CALLV(0x80130C38u, 0x80130DA0u, 0);
    goto L_80130CC0;
L_80130C3C:;
    GM_CALLV(0x80130C40u, 0x80131990u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80130C54u, ctx->ctr, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80130C5Cu, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80130C80; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130C6Cu, 0x80130340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80130CC0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130C7Cu, 0x80130BC0u, 0);
    goto L_80130CC0;
L_80130C80:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80130C9C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80130C98u, 0x80130500u, 0);
    goto L_80130CC0;
L_80130C9C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 912));
    ctx->ctr = R(12);
    GM_CALLV(0x80130CB0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80130CC0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80130CC0u, 0x80130A70u, 0);
L_80130CC0:;
    R(0) = lr;
}

/* dAcPy_c::setWaterMoveSpeed - Underwater physics: target sink/rise speed (carry buoyancy, A held), walk/swim max speed and accel, currents
 * (fn_80131990, 1096 bytes) */
static void py_setWaterMoveSpeed_31990(GM_CTX) {
    GM_FN(0x80131990); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22580); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x801319C8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    { uint32_t ea_ = (R(3) + 0); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x801319E0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131A80; }
    { uint32_t ea_ = (R(31) + 4144); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131A40; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22816); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131A40; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[31].d); }
    ctx->f[30].u = ctx->f[31].u;
    goto L_80131AF0;
L_80131A40:;
    { uint32_t ea_ = (R(31) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80131A58; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22520); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131AF0;
L_80131A58:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22580); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -22520); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 1))) { goto L_80131AF0; }
    { uint32_t ea_ = (R(2) + -22816); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(31) + 236);
    GM_CALLV(0x80131A7Cu, 0x8015F470u, 0);
    goto L_80131AF0;
L_80131A80:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131AF0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 57);
    GM_CALLV(0x80131A98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131AA8; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80131AC4;
L_80131AA8:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80131AB0u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131AC0; }
    { uint32_t ea_ = (R(2) + -22708); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80131AC4;
L_80131AC0:;
    { uint32_t ea_ = (R(2) + -22580); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80131AC4:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131AEC; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131AE4; }
    { uint32_t ea_ = (R(2) + -22516); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131AF0;
L_80131AE4:;
    { uint32_t ea_ = (R(2) + -22512); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131AF0;
L_80131AEC:;
    { uint32_t ea_ = (R(2) + -22520); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_80131AF0:;
    ctx->f[0].u = ctx->f[30].u & ~0x8000000000000000ull;
    R(3) = (R(31) + 236);
    ctx->f[1].u = ctx->f[31].u;
    ctx->f[2].d = frsp(ctx->f[0].d);
    GM_CALLV(0x80131B04u, 0x8015F470u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    { uint32_t ea_ = (R(2) + -30748); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80131B3C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131B34; }
    { uint32_t ea_ = (R(2) + -22508); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131B8C;
L_80131B34:;
    { uint32_t ea_ = (R(2) + -22504); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131B8C;
L_80131B3C:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131B50; }
    { uint32_t ea_ = (R(2) + -30764); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80131B8C;
L_80131B50:;
    R(0) = ld32(base, (R(31) + 8284));
    { uint32_t ea_ = (R(2) + -30760); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131B8C; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[30].u & ~0x8000000000000000ull;
    ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[1].d);
    ctx->f[1].d = frsp(ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80131B8C; }
    ctx->f[1].u = ctx->f[30].u;
    { uint32_t ea_ = (R(2) + -22812); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(31) + 268);
    GM_CALLV(0x80131B8Cu, 0x8015F470u, 0);
L_80131B8C:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80131B9Cu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131BBC; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[30].d * ctx->f[0].d);
L_80131BBC:;
    R(3) = ld32(base, (R(13) + -21888));
    { uint32_t ea_ = (R(31) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2240); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22592); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u & ~0x8000000000000000ull;
    R(0) = ld32(base, (R(31) + 4240));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    ctx->f[3].d = frsp(ctx->f[3].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[31].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80131C84; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_80131C38; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131C10; }
    { uint32_t ea_ = (R(2) + -22500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131C10:;
    ctx->f[0].u = ctx->f[31].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80131C2C; }
    { uint32_t ea_ = (R(2) + -22500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131C2C:;
    { uint32_t ea_ = (R(2) + -22496); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131C38:;
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80131C4Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 23852);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80131C64u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131C78; }
    { uint32_t ea_ = (R(2) + -22496); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131C78:;
    { uint32_t ea_ = (R(2) + -22492); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131C84:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_80131CE8; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[31].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80131CA8; }
    { uint32_t ea_ = (R(2) + -22488); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131CA8:;
    ctx->f[0].u = ctx->f[31].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80131CDC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131CD0; }
    { uint32_t ea_ = (R(2) + -22484); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131CD0:;
    { uint32_t ea_ = (R(2) + -22488); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131CDC:;
    { uint32_t ea_ = (R(2) + -22480); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131CE8:;
    ctx->f[0].u = ctx->f[31].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80131D1C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131D10; }
    { uint32_t ea_ = (R(2) + -22484); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131D10:;
    { uint32_t ea_ = (R(2) + -22488); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131D1C:;
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80131D30u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 23852);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80131D48u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131D5C; }
    { uint32_t ea_ = (R(2) + -22476); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    goto L_80131D64;
L_80131D5C:;
    { uint32_t ea_ = (R(2) + -22472); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
L_80131D64:;
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x80131D70u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131DB4; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(4) = ld32(base, (R(13) + -21888));
    R(3) = (R(3) + -18368);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(31) + 284); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 2240); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22524); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
L_80131DB4:;
    R(0) = lr;
}

/* dAcPy_c::executeState_Swim - executeState_Swim: timers, Walk when out of water on ground, fireball, runs swim sub-action table
 * (fn_80131DE0, 320 bytes) */
static void py_executeState_Swim_31de0(GM_CTX) {
    GM_FN(0x80131DE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 96);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80131DFCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131E20; }
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131E20; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(3) & 0xFFFFFFFEu;
    st32(base, (R(31) + 4308), R(0));
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80131E20:;
    R(3) = ld32(base, (R(31) + 8284));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131E34; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 8284), R(0));
L_80131E34:;
    R(3) = ld8(base, (R(31) + 8288));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131E48; }
    R(0) = (R(3) + -1);
    st8(base, (R(31) + 8288), R(0));
L_80131E48:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 57);
    GM_CALLV(0x80131E54u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131E7C; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22468); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80131E7C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 57);
    GM_CALLV(0x80131E7Cu, 0x80056CB0u, 0);
L_80131E7C:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80131EB4; }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131EB4; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80131EB0u, ctx->ctr, 0);
    goto L_80131F0C;
L_80131EB4:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80131ED8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80131EC8u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131ED8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80131ED8u, 0x80131790u, 0);
L_80131ED8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x80131EE4u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20064);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x80131F00u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80131F0Cu, 0x80131F20u, 0);
L_80131F0C:;
    R(0) = lr;
}

/* dAcPy_c::calcPenguinSwimGroundRev - Penguin swimming: probes ahead of the body for walls/ground and eases a position correction
 * (fn_80131F20, 780 bytes) */
static void py_calcPenguinSwimGroundRev_31f20(GM_CTX) {
    GM_FN(0x80131F20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 59);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80131F5Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80131F74; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 10860); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 10864); stfs(base, ea_, ctx->f[0].d); }
    goto L_801321F8;
L_80131F74:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = (f + 232);
    { uint32_t ea_ = (R(29) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[30].u = ctx->f[31].u;
    { uint32_t ea_ = (R(29) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x80131F90u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (R(29) + 258));
    R(3) = (f + 232);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80131FA4u, 0x8016EDD0u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 184);
    { uint32_t ea_ = (R(2) + -22736); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80131FB8u, 0x801C0BD0u, 0);
    R(3) = (f + 232);
    R(4) = (f + 184);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80131FC8u, 0x801C0540u, 0);
    R(0) = (int16_t)ld16(base, (R(29) + 256));
    R(3) = (f + 232);
    R(4) = (f + 12);
    R(0) = -(int32_t)R(0);
    st16(base, (f + 12), R(0));
    GM_CALLV(0x80131FE0u, 0x8016ECB0u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 136);
    { uint32_t ea_ = (R(2) + -22736); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80131FF4u, 0x801C0BD0u, 0);
    R(3) = (f + 232);
    R(4) = (f + 136);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80132004u, 0x801C0540u, 0);
    R(0) = ld16(base, (R(29) + 260));
    R(3) = (f + 232);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80132018u, 0x8016EEF0u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 88);
    { uint32_t ea_ = (R(2) + -22596); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    GM_CALLV(0x8013202Cu, 0x801C0BD0u, 0);
    R(3) = (f + 232);
    R(4) = (f + 88);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8013203Cu, 0x801C0540u, 0);
    R(3) = (f + 232);
    R(4) = (f + 76);
    GM_CALLV(0x80132048u, 0x8016F130u, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 240));
    ctx->ctr = R(12);
    GM_CALLV(0x8013205Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132184; }
    R(4) = ld32(base, (R(3) + 4));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 280), R(0));
    R(31) = (f + 32);
    R(4) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 284), R(4));
    R(30) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 280); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (f + 288), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (f + 84); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[29].d = ctx->ps1[29] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[2].d);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    R(0) = ld32(base, (R(3) + 8));
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 292), R(0));
    { uint32_t ea_ = (f + 288); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[2].d);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[5].d); }
L_801320EC:;
    { uint32_t ea_ = (R(29) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 64);
    { uint32_t ea_ = (R(31) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 52);
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (f + 24);
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 64); stfs(base, ea_, ctx->f[2].d); }
    R(7) = (0 + 1);
    { uint32_t ea_ = (f + 84); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 68); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 76); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 72); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[4].d); }
    R(6) = ld8(base, (R(29) + 911));
    GM_CALLV(0x80132144u, 0x80075FD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132174; }
    { uint32_t ea_ = (f + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013216C; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[29].d);
    goto L_80132170;
L_8013216C:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d + ctx->f[2].d);
L_80132170:;
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[0].d); }
L_80132174:;
    R(30) = (R(30) + 1);
    R(31) = (R(31) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_801320EC; }
L_80132184:;
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 40);
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 20);
    { uint32_t ea_ = (f + 84); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    R(7) = (0 + -1);
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[2].d); }
    R(5) = ld8(base, (R(29) + 911));
    GM_CALLV(0x801321BCu, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801321D8; }
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801321D8; }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[1].d - ctx->f[0].d);
L_801321D8:;
    ctx->f[1].u = ctx->f[31].u;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(29) + 10860);
    GM_CALLV(0x801321E8u, 0x8015F470u, 0);
    ctx->f[1].u = ctx->f[30].u;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(29) + 10864);
    GM_CALLV(0x801321F8u, 0x8015F470u, 0);
L_801321F8:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Swim - finalizeState_Swim: reset tilt and swim flags, snap penguin to ground, water-exit effect if out of water
 * (fn_80132230, 268 bytes) */
static void py_finalizeState_Swim_32230(GM_CTX) {
    GM_FN(0x80132230); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 58);
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 10860); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 10864); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 8288), R(0));
    st16(base, (R(3) + 260), R(0));
    st16(base, (R(3) + 256), R(0));
    GM_CALLV(0x80132268u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x80132274u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801322E4; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 172);
    { uint32_t ea_ = (R(2) + -22632); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(31) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (0 + 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    R(7) = (0 + -1);
    R(5) = ld8(base, (R(31) + 911));
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x801322B4u, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801322D8; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_801322D8; }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 188); stfs(base, ea_, ctx->f[0].d); }
L_801322D8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x801322E4u, 0x80056CB0u, 0);
L_801322E4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x801322F0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x801322FCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x80132308u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x80132314u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80132328; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80132328u, 0x8012FCF0u, 0);
L_80132328:;
    R(0) = lr;
}

/* dAcPy_c::setVineAction - Grab a vine/fence when touching it with Up while falling (not carrying); fence type picks the Vine arg
 * (fn_80132440, 232 bytes) */
static void py_setVineAction_32440(GM_CTX) {
    GM_FN(0x80132440); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 155);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013245Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132510; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80132478u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132488; }
    R(3) = (0 + 0);
    goto L_80132514;
L_80132488:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80132510; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x801324A4u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132510; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132510; }
    R(0) = ld32(base, (R(31) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_801324E8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24560);
    ctx->ctr = R(12);
    GM_CALLV(0x801324E4u, ctx->ctr, 0);
    goto L_80132508;
L_801324E8:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24560);
    ctx->ctr = R(12);
    GM_CALLV(0x80132508u, ctx->ctr, 0);
L_80132508:;
    R(3) = (0 + 1);
    goto L_80132514;
L_80132510:;
    R(3) = (0 + 0);
L_80132514:;
    R(0) = lr;
}

/* dAcPy_c::setHangAction - Grab a hanging rope/bar overhead into Hang (or hand a carried player onto it); true if grabbed
 * (fn_80133B60, 324 bytes) */
static void py_setHangAction_33b60(GM_CTX) {
    GM_FN(0x80133B60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4312));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80133C80; }
    GM_CALLV(0x80133B90u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80133C14; }
    R(4) = (0 + 156);
    GM_CALLV(0x80133BA4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80133C14; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80133BC0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80133C14; }
    R(4) = ld32(base, (R(30) + 4256));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 8), R(0));
    R(3) = R(30) |R(30);
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 12), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d + ctx->f[1].d);
    GM_CALLV(0x80133C00u, 0x8012E5A0u, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80133C0Cu, 0x80133AE0u, 0);
    R(3) = (0 + 1);
    goto L_80133C84;
L_80133C14:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 156);
    GM_CALLV(0x80133C20u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80133C80; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80133C3Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80133C80; }
    { uint32_t ea_ = (R(30) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80133C80; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24624);
    ctx->ctr = R(12);
    GM_CALLV(0x80133C78u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80133C84;
L_80133C80:;
    R(3) = (0 + 0);
L_80133C84:;
    R(0) = lr;
}

/* dAcPy_c::setPoleAction - Grab a climbable pole with Up when rising slowly (cooldown/carry block it); enters Pole
 * (fn_801341B0, 196 bytes) */
static void py_setPoleAction_341b0(GM_CTX) {
    GM_FN(0x801341B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 157);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801341CCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013425C; }
    R(0) = ld32(base, (R(31) + 7636));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801341FC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x801341F4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80134204; }
L_801341FC:;
    R(3) = (0 + 0);
    goto L_80134260;
L_80134204:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8013425C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80134220u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013425C; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x800u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013425C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24688);
    ctx->ctr = R(12);
    GM_CALLV(0x80134254u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80134260;
L_8013425C:;
    R(3) = (0 + 0);
L_80134260:;
    R(0) = lr;
}

/* dAcPy_c::setKaniActionInitHangHand - Falling past a cliff edge from above: snap to the ledge height and enter Kani hanging by the hands
 * (fn_80134B10, 176 bytes) */
static void py_setKaniActionInitHangHand_34b10(GM_CTX) {
    GM_FN(0x80134B10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80134B34u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80134B44; }
    R(3) = (0 + 0);
    goto L_80134BAC;
L_80134B44:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80134BA8; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80134BA8; }
    R(0) = ld32(base, (R(31) + 4320));
    R(0) = R(0) & 0x600u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80134BA8; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x600u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80134BA8; }
    { uint32_t ea_ = (R(31) + 4444); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 24236);
    R(5) = (0 + 5);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80134BA0u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80134BAC;
L_80134BA8:;
    R(3) = (0 + 0);
L_80134BAC:;
    R(0) = lr;
}

/* dAcPy_c::setKaniHangAction - On a cliff (kani) edge while not rising: enter Kani as jump-hang or walk depending on state flags
 * (fn_80134BC0, 192 bytes) */
static void py_setKaniHangAction_34bc0(GM_CTX) {
    GM_FN(0x80134BC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4312));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80134C68; }
    { uint32_t ea_ = (R(3) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80134C68; }
    R(4) = (0 + 161);
    GM_CALLV(0x80134BFCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80134C2C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24236);
    ctx->ctr = R(12);
    GM_CALLV(0x80134C24u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80134C6C;
L_80134C2C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 162);
    GM_CALLV(0x80134C38u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80134C68; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24236);
    ctx->ctr = R(12);
    GM_CALLV(0x80134C60u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80134C6C;
L_80134C68:;
    R(3) = (0 + 0);
L_80134C6C:;
    R(0) = lr;
}

/* dAcPy_c::setTarzanRopeAction - Grab a swinging/vertical rope (from the air, or Down onto a rope below) into TarzanRope
 * (fn_80136000, 388 bytes) */
static void py_setTarzanRopeAction_36000(GM_CTX) {
    GM_FN(0x80136000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80136024u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136034; }
    R(3) = (0 + 0);
    goto L_80136170;
L_80136034:;
    R(0) = ld32(base, (R(31) + 7656));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136048; }
    R(3) = (0 + 0);
    goto L_80136170;
L_80136048:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x80136054u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801360F4; }
    R(3) = (R(31) + 5372);
    R(4) = (0 + 0);
    GM_CALLV(0x80136068u, 0x800D1510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801360F4; }
    R(3) = ld32(base, (R(31) + 5384));
    R(0) = ld8(base, (R(3) + 32));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_801360C4; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + 40));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801360EC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25840);
    ctx->ctr = R(12);
    GM_CALLV(0x801360BCu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80136170;
L_801360C4:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25840);
    ctx->ctr = R(12);
    GM_CALLV(0x801360E4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80136170;
L_801360EC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801360F4u, 0x80135FC0u, 0);
L_801360F4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 163);
    GM_CALLV(0x80136100u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013616C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136110u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013616C; }
    R(3) = (R(31) + 5372);
    R(4) = (0 + 0);
    GM_CALLV(0x80136124u, 0x800D1510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013616C; }
    R(3) = ld32(base, (R(31) + 5384));
    R(0) = ld8(base, (R(3) + 32));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80136164; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25840);
    ctx->ctr = R(12);
    GM_CALLV(0x8013615Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80136170;
L_80136164:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013616Cu, 0x80135FC0u, 0);
L_8013616C:;
    R(3) = (0 + 0);
L_80136170:;
    R(0) = lr;
}

/* dAcPy_c::setFlyDamageAction - Knockback from a hit: picks front/back and weak/strong FlyDamage variant from the attacker's side
 * (fn_80137C10, 528 bytes) */
static void py_setFlyDamageAction_37c10(GM_CTX) {
    GM_FN(0x80137C10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(29) = R(5) |R(5);
    R(12) = ld32(base, (R(3) + 5220));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    R(3) = (R(3) + 5220);
    GM_CALLV(0x80137C48u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 25648);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80137C60u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80137C70; }
    R(3) = (0 + 0);
    goto L_80137E04;
L_80137C70:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(4) = (0 + 0);
    if ((CR_BIT(ctx, 2))) { goto L_80137D84; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_80137CC0; }
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(30) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22600); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    goto L_80137D84;
L_80137CC0:;
    R(0) = ld8(base, (R(29) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_80137CD4; }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80137D70; }
L_80137CD4:;
    R(0) = ld16(base, (R(29) + 8));
    cr_cmp_u(ctx, 0, R(0), 0xC6u);
    if ((!CR_BIT(ctx, 2))) { goto L_80137D38; }
    { uint32_t ea_ = (R(29) + 232); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80137CF8; }
    R(3) = (0 + 1);
L_80137CF8:;
    R(0) = ld8(base, (R(30) + 840));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80137D84; }
    { uint32_t ea_ = (R(29) + 184); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(30) + 184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80137D84; }
    R(4) = (0 + 1);
    goto L_80137D84;
L_80137D38:;
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(29) + 184); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(30) + 184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80137D84; }
    R(4) = (0 + 1);
    goto L_80137D84;
L_80137D70:;
    R(3) = ld8(base, (R(30) + 840));
    R(0) = ld8(base, (R(29) + 840));
    cr_cmp_u(ctx, 0, R(3), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80137D84; }
    R(4) = (0 + 1);
L_80137D84:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
    R(3) = (0 + 0);
    R(5) = (0 + 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80137D9C; }
    R(5) = (0 + 2);
    goto L_80137DD0;
L_80137D9C:;
    R(0) = (R(31) + -3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_80137DB0; }
    R(5) = (0 + 4);
    goto L_80137DD0;
L_80137DB0:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80137DC0; }
    R(5) = (0 + 0);
    goto L_80137DD0;
L_80137DC0:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
    if ((!CR_BIT(ctx, 2))) { goto L_80137DD0; }
    R(5) = (0 + 0);
    R(3) = (0 + 1);
L_80137DD0:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    R(0) = R(5) + R(4);
    R(5) = R(0) & 0xFFu;
    if ((!CR_BIT(ctx, 2))) { goto L_80137DE4; }
    R(5) = R(5) | 0x100u;
L_80137DE4:;
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25648);
    ctx->ctr = R(12);
    GM_CALLV(0x80137E00u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_80137E04:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_FlyDamage - initializeState_FlyDamage: damage/down anim, crash voice+sound, knockback speeds by type (mini rolls)
 * (fn_80137E20, 676 bytes) */
static void py_initializeState_FlyDamage_37e20(GM_CTX) {
    GM_FN(0x80137E20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(2) + -22352);
    R(5) = (R(5) + 3488);
    ctx->f[3].u = ctx->f[2].u;
    R(31) = R(3) |R(3);
    R(6) = ld32(base, (R(3) + 5280));
    R(0) = R(6) & 0xFFu;
    st32(base, (R(3) + 9492), R(0));
    R(4) = ld8(base, (R(4) + R(0)));
    R(30) = R(6) & 0x100u;
    R(3) = ld32(base, (R(3) + 10852));
    R(0) = ((int32_t)R(4) * 12);
    R(12) = ld32(base, (R(3) + 0));
    R(5) = R(5) + R(0);
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80137E88u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80137EDC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 53);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80137EACu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 9492));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_80137ECC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 322);
    R(5) = (0 + 0);
    GM_CALLV(0x80137EC8u, 0x80057E70u, 0);
    goto L_80137EDC;
L_80137ECC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 323);
    R(5) = (0 + 0);
    GM_CALLV(0x80137EDCu, 0x80057E70u, 0);
L_80137EDC:;
    R(5) = ld32(base, (R(31) + 9492));
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_80137F34; }
    R(0) = ld8(base, (R(31) + 840));
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x80320000u);
    R(5) = R(5) ^ 0x1u;
    R(3) = (R(3) + 21312);
    R(4) = (R(4) + -18368);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 5);
    R(3) = rotl32(R(5), 2) & 0x4u;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(4) + R(3)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[2].d);
    st32(base, (R(31) + 5284), R(0));
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013805C;
L_80137F34:;
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80137F40u, 0x8005E3B0u, 0);
    R(0) = ld32(base, (R(31) + 9492));
    R(4) = (0 + 0x80430000u);
    R(5) = ld8(base, (R(31) + 840));
    R(30) = (0 + 0);
    R(3) = R(0) ^ 0x1u;
    R(0) = ld32(base, (R(31) + 4240));
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + -18368);
    R(3) = rotl32(R(3), 2) & 0x4u;
    { uint32_t ea_ = (R(4) + R(5)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + R(3)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    st32(base, (R(31) + 5284), R(30));
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d * ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80137FCC; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 117);
    { uint32_t ea_ = (R(5) + 1448); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1452); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80137FA8u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 30);
    st32(base, (R(31) + 5288), R(0));
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80137FC8; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 840), R(0));
    goto L_80137FCC;
L_80137FC8:;
    st8(base, (R(31) + 840), R(30));
L_80137FCC:;
    R(3) = ld32(base, (R(31) + 9492));
    R(0) = (R(3) + -2);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_80137FF4; }
    R(0) = (R(3) + -4);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_80138014; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 6);
    if ((CR_BIT(ctx, 2))) { goto L_80138050; }
    goto L_8013805C;
L_80137FF4:;
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013805C;
L_80138014:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138038; }
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013803C;
L_80138038:;
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[31].d); }
L_8013803C:;
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013805C;
L_80138050:;
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8013805C:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x80138078u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -30748); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[1].d); }
    R(4) = ld8(base, (R(31) + 840));
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x801380A0u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(0) = lr;
}

/* dAcPy_c::executeState_FlyDamage - executeState_FlyDamage: knocked back, freeze pose, slide to stop on ground, recover to Walk/Fall/jump
 * (fn_80138140, 976 bytes) */
static void py_executeState_FlyDamage_38140(GM_CTX) {
    GM_FN(0x80138140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22336); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5284));
    { uint32_t ea_ = (R(3) + 284); stfs(base, ea_, ctx->f[0].d); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_801381AC; }
    R(3) = (R(3) + 3748);
    R(4) = (f + 8);
    GM_CALLV(0x80138174u, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801381AC; }
    R(0) = ld32(base, (f + 8));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(31) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801381AC; }
    { uint32_t ea_ = (R(2) + -22776); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
L_801381AC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x801381B8u, 0x8004C1E0u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_801381D4; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
L_801381D4:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013820C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013823C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80138278; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_801382E0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013837C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_801383F4; }
    goto L_801384FC;
L_8013820C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x80138218u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80138230; }
    R(0) = (0 + 2);
    st32(base, (R(31) + 5284), R(0));
    goto L_801384FC;
L_80138230:;
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    goto L_801384FC;
L_8013823C:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138254; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_801384FC; }
L_80138254:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x80138274u, ctx->ctr, 0);
    goto L_801384FC;
L_80138278:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80138284u, 0x80168080u, 0);
    R(4) = ld32(base, (R(31) + 9492));
    R(0) = (0 + 0x43300000u);
    R(3) = (R(2) + -22344);
    st32(base, (f + 16), R(0));
    R(0) = ld8(base, (R(3) + R(4)));
    st32(base, (f + 20), R(0));
    { uint32_t ea_ = (R(2) + -22440); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x801382CCu, ctx->ctr, 0);
    R(3) = (0 + 3);
    R(0) = (0 + 10);
    st32(base, (R(31) + 5284), R(3));
    st32(base, (R(31) + 5292), R(0));
    goto L_801384FC;
L_801382E0:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(3) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138300; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 5292), R(0));
L_80138300:;
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138340; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x80138318u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x80138324u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x80138330u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80138338u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801384FC; }
L_80138340:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801384FC; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 140));
    ctx->ctr = R(12);
    GM_CALLV(0x80138370u, ctx->ctr, 0);
    R(0) = (0 + 4);
    st32(base, (R(31) + 5284), R(0));
    goto L_801384FC;
L_8013837C:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801383AC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x801383A8u, ctx->ctr, 0);
    goto L_801384FC;
L_801383AC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801383B4u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x801383C8u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x801383F0u, ctx->ctr, 0);
    goto L_801384FC;
L_801383F4:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80138468; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013840Cu, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22332); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801384C8; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 6);
    { uint32_t ea_ = (R(5) + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80138444u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x80138464u, ctx->ctr, 0);
    goto L_801384C8;
L_80138468:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80138474u, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22332); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801384C8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80138488u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x8013849Cu, 0x8005E7A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801384C8; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x801384C4u, ctx->ctr, 0);
    goto L_801384FC;
L_801384C8:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x801384D4u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801384FC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x801384FCu, ctx->ctr, 0);
L_801384FC:;
    R(0) = lr;
}

/* dAcPy_c::setBreakBalloonJump - Popping out of a rescue bubble: revive voice, pop sound, rumble, launch jump (or swim) along the angle
 * (fn_80138510, 416 bytes) */
static void py_setBreakBalloonJump_38510(GM_CTX) {
    GM_FN(0x80138510); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(31) = R(5) |R(5);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013853Cu, 0x80056CB0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 39);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80138558u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 343);
    R(5) = (0 + 0);
    GM_CALLV(0x80138568u, 0x80057E70u, 0);
    R(0) = ld8(base, (R(30) + 909));
    R(5) = (0 + 4);
    R(3) = ld32(base, (R(13) + -22136));
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_CALLV(0x80138584u, 0x800D8BB0u, 0);
    R(0) = ld32(base, (R(30) + 4308));
    R(3) = (0 + 30);
    st32(base, (R(30) + 1772), R(3));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    st32(base, (R(30) + 4220), R(3));
    st32(base, (R(30) + 5128), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_8013861C; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24172);
    ctx->ctr = R(12);
    GM_CALLV(0x801385C0u, ctx->ctr, 0);
    st16(base, (f + 14), R(31));
    R(3) = (f + 14);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x801385D8u, 0x80237C40u, 0);
    st16(base, (f + 12), R(31));
    R(3) = (f + 12);
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x801385F4u, 0x80237BD0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[2].u = ctx->f[1].u;
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1040));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[31].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->ctr = R(12);
    GM_CALLV(0x80138618u, ctx->ctr, 0);
    goto L_80138690;
L_8013861C:;
    st16(base, (f + 10), R(31));
    R(3) = (f + 10);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80138634u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 8);
    st16(base, (f + 8), R(31));
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80138654u, 0x80237C40u, 0);
    { uint32_t ea_ = (R(2) + -30776); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013866C; }
    ctx->f[1].u = ctx->f[0].u;
L_8013866C:;
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[2].u = ctx->f[31].u;
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 1);
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80138690u, ctx->ctr, 0);
L_80138690:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Balloon - initializeState_Balloon: enter the floating bubble (drop items, invisible/out of play), all-bubble check
 * (fn_80138790, 512 bytes) */
static void py_initializeState_Balloon_38790(GM_CTX) {
    GM_FN(0x80138790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 1);
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1036));
    ctx->ctr = R(12);
    GM_CALLV(0x801387B8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801387C0u, 0x8012E5A0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 988));
    ctx->ctr = R(12);
    GM_CALLV(0x801387D4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 288));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (R(5) + 3488);
    R(0) = R(0) | 0x40u;
    st32(base, (R(31) + 288), R(0));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 149);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1832); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1836); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013880Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 126);
    GM_CALLV(0x80138818u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x80138824u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80138830u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x8013883Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80138848u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 42);
    GM_CALLV(0x80138854u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x80138860u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 5280));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30748); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    st32(base, (R(31) + 5284), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138898; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_801388BC; }
    goto L_801388CC;
L_80138898:;
    R(0) = (0 + 150);
    st32(base, (R(31) + 5288), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x801388A8u, 0x80138750u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801388CC; }
    R(0) = (0 + 4);
    st32(base, (R(31) + 5284), R(0));
    goto L_801388CC;
L_801388BC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 340);
    R(5) = (0 + 0);
    GM_CALLV(0x801388CCu, 0x80057E70u, 0);
L_801388CC:;
    R(3) = ld8(base, (R(31) + 909));
    R(0) = (0 + 0);
    st32(base, (R(31) + 10128), R(0));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x801388E0u, 0x8005FE30u, 0);
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138908; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 87);
    GM_CALLV(0x801388F8u, 0x80056C70u, 0);
    R(0) = (0 + 210);
    st32(base, (R(31) + 10132), R(0));
    R(0) = (0 + 1);
    st32(base, (R(13) + -22964), R(0));
L_80138908:;
    R(0) = ld32(base, (R(31) + 5332));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013892C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld8(base, (R(3) + 337));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013892C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8013892Cu, 0x800CAA10u, 0);
L_8013892C:;
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138948; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80138948; }
    { uint32_t ea_ = (R(2) + -22328); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5444); stfs(base, ea_, ctx->f[0].d); }
L_80138948:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80138954u, 0x80147250u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22324); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013896Cu, ctx->ctr, 0);
    R(4) = ld8(base, (R(31) + 909));
    R(3) = (R(31) + 11496);
    R(4) = (int8_t)R(4);
    GM_CALLV(0x8013897Cu, 0x800D70C0u, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Balloon - finalizeState_Balloon: leave the bubble, restore flags/scroll/Z, add back to player count, invulnerability
 * (fn_80138990, 256 bytes) */
static void py_finalizeState_Balloon_38990(GM_CTX) {
    GM_FN(0x80138990); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 83);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 288));
    R(0) = R(0) & 0xFFFFFFBFu;
    st32(base, (R(3) + 288), R(0));
    GM_CALLV(0x801389B8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 84);
    GM_CALLV(0x801389C4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 149);
    GM_CALLV(0x801389D0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 126);
    GM_CALLV(0x801389DCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x801389E8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x801389F4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x80138A00u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80138A0Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 42);
    GM_CALLV(0x80138A18u, 0x80056CB0u, 0);
    R(0) = ld16(base, (R(31) + 384));
    R(3) = ld8(base, (R(31) + 909));
    R(0) = R(0) & 0xFFFBu;
    CR0(ctx, R(0));
    R(3) = (int8_t)R(3);
    st16(base, (R(31) + 384), R(0));
    GM_CALLV(0x80138A30u, 0x8005FDB0u, 0);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 5444); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 0);
    GM_CALLV(0x80138A44u, 0x80147250u, 0);
    R(0) = (0 + 127);
    st32(base, (R(31) + 4212), R(0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1072));
    ctx->ctr = R(12);
    GM_CALLV(0x80138A60u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 909));
    R(3) = (0 + 1);
    R(4) = ld32(base, (R(13) + -22960));
    R(0) = (int8_t)R(0);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) |R(0);
    st32(base, (R(13) + -22960), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_Balloon - executeState_Balloon: wait/respawn timing, spawn the revival bubble actor, all-in-bubble fade-out
 * (fn_80138A90, 680 bytes) */
static void py_executeState_Balloon_38a90(GM_CTX) {
    GM_FN(0x80138A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 87);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80138AB4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138AE8; }
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80138AD0u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138AE8; }
    R(3) = ld32(base, (R(13) + -20952));
    GM_CALLV(0x80138AE8u, 0x8019C370u, 0);
L_80138AE8:;
    R(3) = (R(31) + 10128);
    GM_CALLV(0x80138AF0u, 0x80052ED0u, 0);
    R(0) = ld32(base, (R(31) + 10132));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138B10; }
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(31) + 10132), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80138B10; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80138B10u, 0x80139180u, 0);
L_80138B10:;
    R(0) = ld32(base, (R(31) + 5284));
    R(29) = (0 + 0);
    st16(base, (R(31) + 258), R(29));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80138B48; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138B84; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80138BFC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80138C6C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_80138CA8; }
    goto L_80138D1C;
L_80138B48:;
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80138B5Cu, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138D1C; }
    st32(base, (R(31) + 5284), R(29));
    R(3) = (0 + 5);
    GM_CALLV(0x80138B78u, 0x800B2EE0u, 0);
    R(0) = ((int32_t)R(3) * 30);
    st32(base, (R(31) + 5288), R(0));
    goto L_80138D1C;
L_80138B84:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138D1C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80138B98u, 0x80138750u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138BF0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80138BACu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 149);
    GM_CALLV(0x80138BB8u, 0x80056C70u, 0);
    R(0) = (0 + 600);
    st32(base, (R(31) + 10128), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80138BCCu, 0x80056CB0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    R(6) = ld8(base, (R(31) + 909));
    R(4) = (R(31) + 172);
    R(3) = ld32(base, (R(13) + -22384));
    R(5) = (0 + 0);
    R(6) = (int8_t)R(6);
    GM_CALLV(0x80138BECu, 0x800A74C0u, 0);
    goto L_80138D1C;
L_80138BF0:;
    R(0) = (0 + 4);
    st32(base, (R(31) + 5284), R(0));
    goto L_80138D1C;
L_80138BFC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80138C08u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 149);
    GM_CALLV(0x80138C14u, 0x80056C70u, 0);
    R(0) = (0 + 180);
    st32(base, (R(31) + 10128), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80138C28u, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (R(31) + 172);
    st32(base, (R(31) + 5284), R(0));
    R(5) = (0 + 2);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = ld8(base, (R(31) + 909));
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld32(base, (R(13) + -22384));
    R(6) = (int8_t)R(6);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80138C68u, 0x800A74C0u, 0);
    goto L_80138D1C;
L_80138C6C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x80138C78u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 84);
    GM_CALLV(0x80138C84u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138D1C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x80138C98u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 84);
    GM_CALLV(0x80138CA4u, 0x80056CB0u, 0);
    goto L_80138D1C;
L_80138CA8:;
    R(3) = (R(31) + 11496);
    GM_CALLV(0x80138CB0u, 0x800D70E0u, 0);
    R(0) = ld8(base, (R(31) + 909));
    R(30) = (0 + 1);
    R(4) = ld32(base, (R(13) + -22960));
    R(3) = R(31) |R(31);
    R(0) = (int8_t)R(0);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
    R(0) = R(4) & ~R(0);
    st32(base, (R(13) + -22960), R(0));
    GM_CALLV(0x80138CD4u, 0x80138750u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138D1C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 17);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80138CF8u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 909));
    R(3) = (0 + 60);
    st32(base, (R(31) + 5284), R(29));
    R(0) = (int8_t)R(0);
    st32(base, (R(31) + 5288), R(3));
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
    R(3) = ld32(base, (R(13) + -22960));
    R(0) = R(3) |R(0);
    st32(base, (R(13) + -22960), R(0));
L_80138D1C:;
    R(0) = lr;
}

/* dAcPy_c::setBalloonInDamage - On death in multiplayer: reset demo, drop to small and go into a Balloon (rescue bubble)
 * (fn_80138E60, 224 bytes) */
static void py_setBalloonInDamage_38e60(GM_CTX) {
    GM_FN(0x80138E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138EAC; }
    GM_CALLV(0x80138E88u, 0x8005FFB0u, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80138EAC; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 83);
    GM_CALLV(0x80138EA4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138EB4; }
L_80138EAC:;
    R(3) = (0 + 0);
    goto L_80138F28;
L_80138EB4:;
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 18284);
    R(5) = (0 + 0);
    GM_CALLV(0x80138EC8u, 0x8004E290u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80138ED4u, 0x80141580u, 0);
    R(12) = ld32(base, (R(30) + 5220));
    R(3) = (R(30) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80138EE8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(31) = (0 + 0x80370000u);
    R(4) = (R(31) + 25968);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80138F00u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138F24; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 25968);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80138F24u, ctx->ctr, 0);
L_80138F24:;
    R(3) = (0 + 1);
L_80138F28:;
    R(0) = lr;
}

/* dAcPy_c::setBalloonButtonA - A pressed in multiplayer: voluntarily enter a bubble unless blocked (demo, coin battle, Goomba cling...)
 * (fn_80138F40, 564 bytes) */
static void py_setBalloonButtonA_38f40(GM_CTX) {
    GM_FN(0x80138F40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80138F60u, 0x8005E4C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80138F70; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_80138F70:;
    R(3) = ld32(base, (R(13) + -22208));
    R(0) = ld8(base, (R(3) + 24));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138F88; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_80138F88:;
    R(0) = ld32(base, (R(13) + -22272));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138F9C; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_80138F9C:;
    GM_CALLV(0x80138FA0u, 0x8005FFB0u, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80138FB8; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_80138FB8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80138FC0u, 0x8004DDE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 202);
    GM_CALLV(0x80138FD4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 86);
    GM_CALLV(0x80138FE8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 4);
    GM_CALLV(0x80138FFCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 6);
    GM_CALLV(0x80139010u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 80);
    GM_CALLV(0x80139024u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 8);
    GM_CALLV(0x80139038u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 83);
    GM_CALLV(0x8013904Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013905Cu, 0x80138750u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139078; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 96);
    GM_CALLV(0x80139070u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139080; }
L_80139078:;
    R(3) = (0 + 0);
    goto L_8013915C;
L_80139080:;
    R(3) = ld32(base, (R(13) + -22384));
    R(3) = ld32(base, (R(3) + 348));
    R(0) = (R(3) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013909C; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_8013909C:;
    R(0) = ld32(base, (R(13) + -21600));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801390B0; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_801390B0:;
    R(3) = ld32(base, (R(13) + -21688));
    R(3) = ld8(base, (R(3) + 4621));
    R(0) = (R(3) + -39);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 1))) { goto L_801390CC; }
    R(3) = (0 + 0);
    goto L_8013915C;
L_801390CC:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x801390D4u, 0x80057CC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801390F4; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 509);
    R(5) = (0 + 0);
    GM_CALLV(0x801390ECu, 0x80057E70u, 0);
    R(3) = (0 + 0);
    goto L_8013915C;
L_801390F4:;
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 18284);
    R(5) = (0 + 0);
    GM_CALLV(0x80139108u, 0x8004E290u, 0);
    R(12) = ld32(base, (R(30) + 5220));
    R(3) = (R(30) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8013911Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(31) = (0 + 0x80370000u);
    R(4) = (R(31) + 25968);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80139134u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139158; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 25968);
    R(5) = (0 + 3);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80139158u, ctx->ctr, 0);
L_80139158:;
    R(3) = (0 + 1);
L_8013915C:;
    R(0) = lr;
}

/* dAcPy_c::setRideOffPlayerJump - Jump off the player carrying you with A/shake, clamped under a ceiling
 * (fn_801396C0, 268 bytes) */
static void py_setRideOffPlayerJump_396c0(GM_CTX) {
    GM_FN(0x801396C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x801396F4u, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801397A4; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(31) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(6) = (0 + 1);
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    R(5) = ld8(base, (R(31) + 911));
    GM_CALLV(0x80139730u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139784; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 248));
    ctx->ctr = R(12);
    GM_CALLV(0x8013974Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80139784; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 184); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 188); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 192); stfs(base, ea_, ctx->f[0].d); }
L_80139784:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013978Cu, 0x80055D00u, 0);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(31) |R(31);
    ctx->f[2].u = ctx->f[31].u;
    R(4) = (0 + 0);
    GM_CALLV(0x801397A0u, 0x80146D00u, 0);
    goto L_801397A8;
L_801397A4:;
    R(3) = (0 + 0);
L_801397A8:;
    R(0) = lr;
}

/* dAcPy_c::setRideOffYoshiJump - Dismount Yoshi with A/shake: jump off in the air, or RideOffJump hop when Yoshi is grounded
 * (fn_801397D0, 372 bytes) */
static void py_setRideOffYoshiJump_397d0(GM_CTX) {
    GM_FN(0x801397D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801397F4u, 0x8014E9D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139804; }
    R(3) = (0 + 0);
    goto L_8013992C;
L_80139804:;
    R(3) = (R(30) + 3748);
    GM_CALLV(0x8013980Cu, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139928; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013981Cu, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139838; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 4);
    GM_CALLV(0x80139830u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139840; }
L_80139838:;
    R(3) = (0 + 0);
    goto L_8013992C;
L_80139840:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801398A4; }
    R(0) = (0 + 10);
    st32(base, (R(30) + 9520), R(0));
    { uint32_t ea_ = (R(2) + -22816); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 1);
    { uint32_t ea_ = (R(2) + -30776); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(6) = (0 + 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80139884u, ctx->ctr, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 23);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801398A0u, ctx->ctr, 0);
    goto L_80139918;
L_801398A4:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801398D8; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_801398D4; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    goto L_801398D8;
L_801398D4:;
    { uint32_t ea_ = (R(2) + -22716); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
L_801398D8:;
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[2].d); }
    R(4) = (R(4) + 24368);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8013990Cu, ctx->ctr, 0);
    R(3) = (R(30) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80139918u, 0x8005E3B0u, 0);
L_80139918:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80139920u, 0x80055D00u, 0);
    R(3) = (0 + 1);
    goto L_8013992C;
L_80139928:;
    R(3) = (0 + 0);
L_8013992C:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_RideYoshi - finalizeState_RideYoshi: detach from Yoshi, take its tread count, clear ride flags, stop Yoshi BGM
 * (fn_80139A90, 232 bytes) */
static void py_finalizeState_RideYoshi_39a90(GM_CTX) {
    GM_FN(0x80139A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(30) = R(3) |R(3);
    st16(base, (R(3) + 256), R(0));
    R(3) = ld32(base, (R(3) + 4104));
    GM_CALLV(0x80139AB8u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80139AE8; }
    R(0) = ld32(base, (R(30) + 1780));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80139AD8; }
    R(4) = (0 + 181);
    GM_CALLV(0x80139AD8u, 0x80056C70u, 0);
L_80139AD8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139AE0u, 0x8014EB80u, 0);
    R(0) = ld8(base, (R(31) + 4224));
    st8(base, (R(30) + 4224), R(0));
L_80139AE8:;
    R(0) = (0 + 0);
    st32(base, (R(30) + 4104), R(0));
    R(3) = (R(30) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80139AFCu, 0x8005E460u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 75);
    GM_CALLV(0x80139B08u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 122);
    GM_CALLV(0x80139B14u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 126);
    GM_CALLV(0x80139B20u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 147);
    GM_CALLV(0x80139B2Cu, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 129);
    GM_CALLV(0x80139B38u, 0x80056CB0u, 0);
    R(0) = (0 + 10);
    st16(base, (R(30) + 10884), R(0));
    R(3) = R(30) |R(30);
    R(4) = (0 + 197);
    GM_CALLV(0x80139B4Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139B58; }
    GM_CALLV(0x80139B58u, 0x80060860u, 0);
L_80139B58:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80139B60u, 0x80055D00u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_RideYoshi - executeState_RideYoshi: follow Yoshi facing, Jump if Yoshi vanished, check for dismount jump
 * (fn_80139B80, 196 bytes) */
static void py_executeState_RideYoshi_39b80(GM_CTX) {
    GM_FN(0x80139B80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80139BA0u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80139BA8u, 0x80139950u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_80139BD8; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23660);
    ctx->ctr = R(12);
    GM_CALLV(0x80139BD4u, ctx->ctr, 0);
    goto L_80139C2C;
L_80139BD8:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1096));
    ctx->ctr = R(12);
    GM_CALLV(0x80139BECu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 179);
    GM_CALLV(0x80139BF8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139C10; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 3);
    GM_CALLV(0x80139C0Cu, 0x80056C70u, 0);
    goto L_80139C2C;
L_80139C10:;
    R(0) = ld32(base, (R(30) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139C2C; }
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80139C28u, 0x801397D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
L_80139C2C:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Cloud - initializeState_Cloud: base cloud init plus cloud scroll mode
 * (fn_80139C50, 56 bytes) */
static void py_initializeState_Cloud_39c50(GM_CTX) {
    GM_FN(0x80139C50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80139C68u, 0x8004A830u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80139C74u, 0x80147250u, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Cloud - finalizeState_Cloud: base finalize, normal scroll; finish pending throw or fireball
 * (fn_80139C90, 112 bytes) */
static void py_finalizeState_Cloud_39c90(GM_CTX) {
    GM_FN(0x80139C90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80139CA8u, 0x8004A8C0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80139CB4u, 0x80147250u, 0);
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((!CR_BIT(ctx, 2))) { goto L_80139CCC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139CC8u, 0x8012E5A0u, 0);
    goto L_80139CEC;
L_80139CCC:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_80139CEC; }
    R(0) = ld32(base, (R(31) + 1780));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139CEC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80139CECu, 0x8013BB90u, 0);
L_80139CEC:;
    R(0) = lr;
}

/* dAcPy_c::getCloudOffsetY - Height offset of the player above a ridden cloud, from the model HIO table by character/power-up
 * (fn_80139D00, 128 bytes) */
static void py_getCloudOffsetY_39d00(GM_CTX) {
    GM_FN(0x80139D00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80370000u);
    R(0) = ld32(base, (R(3) + 5332));
    R(30) = ld32(base, (R(3) + 4240));
    R(3) = (R(31) + 3488);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x80139D2Cu, 0x8005DC20u, 0);
    R(0) = R(3) & 0xFFu;
    R(3) = (R(31) + 3488);
    R(0) = ((int32_t)R(0) * 68);
    R(4) = (f + 8);
    R(5) = R(30) & 0xFFu;
    R(9) = R(3) + R(0);
    R(8) = ld32(base, (R(9) + 2216));
    R(7) = ld32(base, (R(9) + 2220));
    R(6) = ld32(base, (R(9) + 2224));
    R(0) = ld32(base, (R(9) + 2228));
    st32(base, (f + 8), R(8));
    st32(base, (f + 12), R(7));
    st32(base, (f + 16), R(6));
    st32(base, (f + 20), R(0));
    GM_CALLV(0x80139D68u, 0x8005DC40u, 0);
    R(0) = lr;
}

/* dAcPy_c::setCloudStateMove - Cloud sub-state: idle on the cloud (WAIT anim)
 * (fn_80139D80, 92 bytes) */
static void py_setCloudStateMove_39d80(GM_CTX) {
    GM_FN(0x80139D80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80139DC0u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    R(0) = lr;
}

/* dAcPy_c::checkCloudStateCrouch - Crouch on the cloud when Down is held (not carrying); true if crouching
 * (fn_80139DE0, 168 bytes) */
static void py_checkCloudStateCrouch_39de0(GM_CTX) {
    GM_FN(0x80139DE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80139DFCu, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139E0C; }
    R(3) = (0 + 0);
    goto L_80139E74;
L_80139E0C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80139E20u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139E30; }
    R(3) = (0 + 0);
    goto L_80139E74;
L_80139E30:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x80139E3Cu, 0x80056C70u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 21);
    { uint32_t ea_ = (R(5) + 296); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 300); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80139E68u, ctx->ctr, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5284), R(0));
    R(3) = (0 + 1);
L_80139E74:;
    R(0) = lr;
}

/* dAcPy_c::executeState_Cloud - executeState_Cloud: ride the cloud; jump off, shoot fireballs, throw, crouch sub-states
 * (fn_80139F30, 532 bytes) */
static void py_executeState_Cloud_39f30(GM_CTX) {
    GM_FN(0x80139F30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80139F48u, 0x8004A920u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if ((CR_BIT(ctx, 1))) { goto L_8013A130; }
    R(3) = (0 + 0x80320000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 20628);
    R(3) = ld32(base, (R(3) + R(0)));
    ctx->ctr = R(3);
    { switch (ctx->ctr) { case 0x80139F74u: goto L_80139F74; case 0x80139F98u: goto L_80139F98; case 0x8013A00Cu: goto L_8013A00C; case 0x8013A0A8u: goto L_8013A0A8; case 0x8013A0D8u: goto L_8013A0D8; case 0x8013A108u: goto L_8013A108; case 0x8013A130u: goto L_8013A130; default: rt_fatal("80139F30: jump table target %08X", ctx->ctr); return; } }
L_80139F74:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80139F80u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139F98; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139F90u, 0x8012E990u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139F98u, 0x80139D80u, 0);
L_80139F98:;
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    GM_CALLV(0x80139FB0u, 0x801396C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139FC0u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139FD4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139FD0u, 0x80139E90u, 0);
    goto L_8013A130;
L_80139FD4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139FDCu, 0x8012E6E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139FF8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80139FECu, 0x8012E820u, 0);
    R(0) = (0 + 7);
    st32(base, (R(31) + 5284), R(0));
    goto L_8013A130;
L_80139FF8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A000u, 0x80139DE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A130; }
    goto L_8013A130;
L_8013A00C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A018u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A04C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 20);
    { uint32_t ea_ = (R(5) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 288); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A04Cu, ctx->ctr, 0);
L_8013A04C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8013A054u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A088u, ctx->ctr, 0);
    R(0) = (0 + 10);
    st32(base, (R(31) + 5288), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x8013A09Cu, 0x80056CB0u, 0);
    R(0) = (0 + 3);
    st32(base, (R(31) + 5284), R(0));
    goto L_8013A130;
L_8013A0A8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A0B0u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A0C0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A0C0u, 0x80139E90u, 0);
L_8013A0C0:;
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A0D4u, 0x80139D80u, 0);
    goto L_8013A130;
L_8013A0D8:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A0E8u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8013A0FCu, 0x8013BB90u, 0);
    R(0) = (0 + 5);
    st32(base, (R(31) + 5284), R(0));
    goto L_8013A130;
L_8013A108:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A118u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A130; }
    R(0) = (0 + 8);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A130u, 0x8012EA10u, 0);
L_8013A130:;
    R(0) = lr;
}

/* dAcPy_c::setDropCarryPlayer - Dropped off a carrying player who hits a low ceiling/wall/slope: small jump off; true if dropped
 * (fn_8013A180, 688 bytes) */
static void py_setDropCarryPlayer_3a180(GM_CTX) {
    GM_FN(0x8013A180); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013A19Cu, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A1B0; }
    R(3) = (0 + 0);
    goto L_8013A418;
L_8013A1B0:;
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A414; }
    R(4) = (0 + 10);
    GM_CALLV(0x8013A1C4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A414; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 70);
    GM_CALLV(0x8013A1D8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A344; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A230; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1020));
    R(6) = (0 + 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A21Cu, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A228u, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_8013A418;
L_8013A230:;
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 24);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 12);
    { uint32_t ea_ = (R(31) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    R(6) = ld8(base, (R(30) + 911));
    R(7) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x8013A288u, 0x80075FD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A344; }
    R(5) = ld8(base, (R(30) + 911));
    R(3) = (f + 12);
    R(6) = ld8(base, (R(30) + 4149));
    R(4) = (f + 8);
    GM_CALLV(0x8013A2A4u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A344; }
    R(4) = ld32(base, (R(30) + 4240));
    R(3) = R(30) |R(30);
    R(5) = (0 + 1);
    GM_CALLV(0x8013A2BCu, 0x80142510u, 0);
    R(3) = ld32(base, (R(3) + 28));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 40), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[1].u = ld64(base, ea_); }
    st32(base, (f + 44), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d / ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8013A344; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1020));
    R(6) = (0 + 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A330u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A33Cu, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_8013A418;
L_8013A344:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 70);
    GM_CALLV(0x8013A350u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A414; }
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A3D8; }
    R(0) = R(3) & 0x2000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013A3D8; }
    R(0) = R(3) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A38C; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22716); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013A3A0;
L_8013A38C:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
L_8013A3A0:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 1);
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 0);
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8013A3C4u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A3D0u, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_8013A418;
L_8013A3D8:;
    R(0) = R(3) & 0x2000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A414; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1020));
    R(5) = (0 + 0);
    ctx->f[2].u = ctx->f[1].u;
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8013A408u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A414u, 0x80056C70u, 0);
L_8013A414:;
    R(3) = (0 + 0);
L_8013A418:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_CarryPlayer - initializeState_CarryPlayer: being carried overhead by another player; no gravity, wait anim, Toad hint count
 * (fn_8013A430, 260 bytes) */
static void py_initializeState_CarryPlayer_3a430(GM_CTX) {
    GM_FN(0x8013A430); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 69);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013A44Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x8013A458u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x8013A464u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 147);
    GM_CALLV(0x8013A470u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A47Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013A488u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 129);
    GM_CALLV(0x8013A494u, 0x80056C70u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[3].d); }
    R(5) = (R(5) + 3488);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[3].d); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A4C8u, ctx->ctr, 0);
    R(3) = (0 + 55);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5288), R(3));
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 5284), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8013A4ECu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A520; }
    R(3) = ld32(base, (R(13) + -22932));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((!CR_BIT(ctx, 0))) { goto L_8013A508; }
    R(3) = (R(3) + 1);
    st32(base, (R(13) + -22932), R(3));
L_8013A508:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 0))) { goto L_8013A520; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 8);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013A520u, 0x800B3780u, 0);
L_8013A520:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_CarryPlayer - finalizeState_CarryPlayer: carrier releases us, clear carried flags/Z, short no-interact, jump anim
 * (fn_8013A540, 292 bytes) */
static void py_finalizeState_CarryPlayer_3a540(GM_CTX) {
    GM_FN(0x8013A540); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st16(base, (R(3) + 256), R(0));
    GM_CALLV(0x8013A560u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A570; }
    R(4) = R(31) |R(31);
    GM_CALLV(0x8013A570u, 0x8012E510u, 0);
L_8013A570:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 69);
    GM_CALLV(0x8013A57Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 151);
    GM_CALLV(0x8013A588u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x8013A594u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 24);
    GM_CALLV(0x8013A5A0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 147);
    GM_CALLV(0x8013A5ACu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x8013A5B8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x8013A5C4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013A5D0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 129);
    GM_CALLV(0x8013A5DCu, 0x80056CB0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1072));
    ctx->ctr = R(12);
    GM_CALLV(0x8013A5F0u, ctx->ctr, 0);
    R(0) = (0 + 20);
    st16(base, (R(31) + 10884), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(0) = ld32(base, (R(3) + 380));
    R(4) = (0 + 6);
    ctx->f[3].u = ctx->f[2].u;
    R(0) = R(0) & 0xFFFFFF7Fu;
    st32(base, (R(3) + 380), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(5) + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013A634u, ctx->ctr, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 4104), R(0));
    R(3) = (R(31) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x8013A648u, 0x8005E460u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013A650u, 0x80055D00u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_CarryPlayer - executeState_CarryPlayer: follow carrier Z, drop/jump off checks, shoot fireballs, crouch with the carrier
 * (fn_8013A670, 524 bytes) */
static void py_executeState_CarryPlayer_3a670(GM_CTX) {
    GM_FN(0x8013A670); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013A68Cu, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8013A6A8; }
    R(3) = ld32(base, (R(3) + 10872));
    GM_CALLV(0x8013A6A0u, 0x80162D00u, 0);
    cr_cmp_u(ctx, 0, R(3), R(30));
    if ((CR_BIT(ctx, 2))) { goto L_8013A6CC; }
L_8013A6A8:;
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8013A6C8u, ctx->ctr, 0);
    goto L_8013A864;
L_8013A6CC:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1068));
    ctx->ctr = R(12);
    GM_CALLV(0x8013A6E4u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A6ECu, 0x8013A180u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A864; }
    R(0) = ld32(base, (R(30) + 4312));
    R(0) = R(0) & 0x2000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013A708; }
    R(0) = ld8(base, (R(31) + 4149));
    st8(base, (R(30) + 4149), R(0));
L_8013A708:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 70);
    GM_CALLV(0x8013A714u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A73C; }
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -22684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    GM_CALLV(0x8013A734u, 0x801396C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A864; }
L_8013A73C:;
    R(0) = ld32(base, (R(30) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013A76C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013A76C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A78C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8013A7C8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013A7F8; }
    goto L_8013A864;
L_8013A76C:;
    R(3) = ld32(base, (R(30) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A778u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A78C; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A78Cu, 0x8013A880u, 0);
L_8013A78C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A794u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A7A8; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A7A4u, 0x8013A920u, 0);
    goto L_8013A864;
L_8013A7A8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 71);
    GM_CALLV(0x8013A7B4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A864; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A7C4u, 0x8013A9D0u, 0);
    goto L_8013A864;
L_8013A7C8:;
    R(3) = ld32(base, (R(30) + 10852));
    { uint32_t ea_ = (R(2) + -26124); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A7D8u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A864; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x8013A7ECu, 0x8013BB90u, 0);
    R(0) = (0 + 4);
    st32(base, (R(30) + 5284), R(0));
    goto L_8013A864;
L_8013A7F8:;
    R(3) = ld32(base, (R(30) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013A804u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013A838; }
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 20);
    { uint32_t ea_ = (R(5) + 284); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 288); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013A838u, ctx->ctr, 0);
L_8013A838:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 71);
    GM_CALLV(0x8013A844u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013A864; }
    { uint32_t ea_ = (R(2) + -22784); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013A858u, 0x8013A880u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 81);
    GM_CALLV(0x8013A864u, 0x80056CB0u, 0);
L_8013A864:;
    R(0) = lr;
}

/* dAcPy_c::setYoshiBackPos - Places the rider on Yoshi's back (saddle joint minus 8) and copies Yoshi's direction
 * (fn_8013AAF0, 172 bytes) */
static void py_setYoshiBackPos_3aaf0(GM_CTX) {
    GM_FN(0x8013AAF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013AB0Cu, 0x80139950u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8013AB84; }
    GM_CALLV(0x8013AB1Cu, 0x80056E30u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (f + 72);
    R(5) = (0 + 8);
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x8013AB34u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 24);
    { uint32_t ea_ = (R(2) + -22320); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x8013AB48u, 0x801C0BD0u, 0);
    R(3) = (f + 72);
    R(4) = (f + 24);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8013AB58u, 0x801C0540u, 0);
    R(3) = (f + 72);
    R(4) = (f + 8);
    GM_CALLV(0x8013AB64u, 0x8016F130u, 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(31) + 840));
    st8(base, (R(30) + 840), R(0));
L_8013AB84:;
    R(0) = lr;
}

/* dAcPy_c::setPlayerHandPos - Places a carried player at the carrier's lift-up position, matching its facing and spin angle
 * (fn_8013ABA0, 172 bytes) */
static void py_setPlayerHandPos_3aba0(GM_CTX) {
    GM_FN(0x8013ABA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013ABBCu, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8013AC34; }
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x8013ABD4u, 0x8012DFB0u, 0);
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 151);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 184); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 188); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 192); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8013AC0Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013AC34; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = R(31) |R(31);
    st8(base, (R(30) + 840), R(0));
    GM_CALLV(0x8013AC24u, 0x80129910u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    R(3) = (int16_t)R(3);
    R(0) = R(0) + R(3);
    st16(base, (R(30) + 258), R(0));
L_8013AC34:;
    R(0) = lr;
}

/* dAcPy_c::setPlayerEatReact - Decides if a Yoshi can eat this player (not in demo/change/invulnerable/out of play)
 * (fn_8013B480, 208 bytes) */
static void py_setPlayerEatReact_3b480(GM_CTX) {
    GM_FN(0x8013B480); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st8(base, (R(3) + 877), R(0));
    GM_CALLV(0x8013B4A0u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 288));
    ctx->ctr = R(12);
    GM_CALLV(0x8013B4BCu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(3) = ld32(base, (R(31) + 4212));
    R(0) = ld32(base, (R(31) + 4216));
    R(0) = R(3) |R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(0) = (int16_t)ld16(base, (R(31) + 10884));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 185);
    GM_CALLV(0x8013B4ECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8013B500u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x8013B514u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013B53C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 8);
    GM_CALLV(0x8013B528u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013B534; }
    goto L_8013B53C;
L_8013B534:;
    R(0) = (0 + 1);
    st8(base, (R(31) + 877), R(0));
L_8013B53C:;
    R(0) = lr;
}

/* dAcPy_c::checkSetFireBall - Fire button pressed with fire/ice/penguin power and a free fireball/iceball slot (not carrying)
 * (fn_8013B9C0, 184 bytes) */
static void py_checkSetFireBall_3b9c0(GM_CTX) {
    GM_FN(0x8013B9C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8013B9DCu, 0x8005E690u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013BA60; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8013B9F8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013BA08; }
    R(3) = (0 + 0);
    goto L_8013BA64;
L_8013BA08:;
    R(3) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_8013BA34; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 0);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013BA24u, 0x8011AF20u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013BA60; }
    R(3) = (0 + 1);
    goto L_8013BA64;
L_8013BA34:;
    R(0) = (R(3) + -5);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013BA60; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 0);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013BA50u, 0x801245C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013BA60; }
    R(3) = (0 + 1);
    goto L_8013BA64;
L_8013BA60:;
    R(3) = (0 + 0);
L_8013BA64:;
    R(0) = lr;
}

/* dAcPy_c::createFireBall - Spawns a fireball (PL_FIREBALL) or iceball (ICEBALL) at the hand with throw sound and packed params
 * (PlayerProjectileShooting, 572 bytes) */
static void py_createFireBall_3bb90(GM_CTX) {
    GM_FN(0x8013BB90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 11);
    R(31) = R(4) |R(4);
    R(4) = (f + 104);
    R(30) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x8013BBD8u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 56);
    { uint32_t ea_ = (R(2) + -22716); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    GM_CALLV(0x8013BBECu, 0x801C0BD0u, 0);
    R(3) = (f + 104);
    R(4) = (f + 56);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8013BBFCu, 0x801C0540u, 0);
    R(3) = (f + 104);
    R(4) = (f + 44);
    GM_CALLV(0x8013BC08u, 0x8016F130u, 0);
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (f + 104);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x8013BC24u, ctx->ctr, 0);
    R(3) = (f + 104);
    R(4) = (f + 20);
    GM_CALLV(0x8013BC30u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 52); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 24); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[4].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x8013BC70u, 0x802BE470u, 0);
    R(0) = ld8(base, (R(30) + 10188));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(30) + 180); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 48); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    GM_CALLV(0x8013BC9Cu, 0x80101AA0u, 0);
    R(3) = ld32(base, (R(30) + 4240));
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[30].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_8013BD28; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 279);
    R(5) = (0 + 0);
    GM_CALLV(0x8013BCC4u, 0x80057E70u, 0);
    ctx->f[1].d = frsp(ctx->f[31].d);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = frsp(ctx->f[30].d);
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[2].d); }
    R(4) = rotl32(R(31), 16) & 0xFFFF0000u;
    R(5) = (f + 44);
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (0 + 105);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(30) + 4149));
    R(10) = ld8(base, (R(30) + 909));
    R(9) = ld8(base, (R(30) + 10188));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(8) = ld8(base, (R(30) + 911));
    R(0) = R(4) |R(0);
    R(10) = (int8_t)R(10);
    R(9) = rotl32(R(9), 4) & 0xFFFFFFF0u;
    R(4) = rotl32(R(8), 8) & 0xFFFFFF00u;
    R(8) = R(10) |R(9);
    R(0) = R(4) |R(0);
    R(4) = R(8) |R(0);
    GM_CALLV(0x8013BD24u, 0x80064610u, 0);
    goto L_8013BDA4;
L_8013BD28:;
    R(0) = (R(3) + -5);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013BDA4; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 287);
    R(5) = (0 + 0);
    GM_CALLV(0x8013BD44u, 0x80057E70u, 0);
    ctx->f[1].d = frsp(ctx->f[31].d);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = frsp(ctx->f[30].d);
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[2].d); }
    R(4) = rotl32(R(31), 16) & 0xFFFF0000u;
    R(5) = (f + 44);
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (0 + 104);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld8(base, (R(30) + 4149));
    R(10) = ld8(base, (R(30) + 909));
    R(9) = ld8(base, (R(30) + 10188));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(8) = ld8(base, (R(30) + 911));
    R(0) = R(4) |R(0);
    R(10) = (int8_t)R(10);
    R(9) = rotl32(R(9), 4) & 0xFFFFFFF0u;
    R(4) = rotl32(R(8), 8) & 0xFFFFFF00u;
    R(8) = R(10) |R(9);
    R(0) = R(4) |R(0);
    R(4) = R(8) |R(0);
    GM_CALLV(0x8013BDA4u, 0x80064610u, 0);
L_8013BDA4:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Fire - initializeState_Fire: FIRE_AT throw anim, face direction, fireball-prepare flag
 * (fn_8013BDD0, 164 bytes) */
static void py_initializeState_Fire_3bdd0(GM_CTX) {
    GM_FN(0x8013BDD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(4) = (0 + 30);
    R(0) = (0 + 0);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    st32(base, (R(3) + 5284), R(0));
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(5) + 404); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013BE18u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013BE30u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 840));
    R(4) = (0 + 160);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 10188), R(0));
    GM_CALLV(0x8013BE48u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 166);
    GM_CALLV(0x8013BE54u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x8013BE60u, 0x80056C70u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_Fire - executeState_Fire: shoot on the shoot frame, chain another throw, then return to Walk/Fall
 * (fn_8013BF10, 668 bytes) */
static void py_executeState_Fire_3bf10(GM_CTX) {
    GM_FN(0x8013BF10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013BF28u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x8013BF3Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013BF44u, 0x8004B9A0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013BF4Cu, 0x8004C450u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013BF98; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8013BF64u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x8013BF70u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013BF7Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x8013BF88u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x8013BF94u, 0x80056CB0u, 0);
    goto L_8013BFD4;
L_8013BF98:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8013BFA4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x8013BFB0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013BFBCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x8013BFC8u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x8013BFD4u, 0x80056C70u, 0);
L_8013BFD4:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013BFEC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013C030; }
    goto L_8013C198;
L_8013BFEC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013BFF4u, 0x8013BB00u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -26124); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C004u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C198; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8013C018u, 0x8013BB90u, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 166);
    GM_CALLV(0x8013C02Cu, 0x80056CB0u, 0);
    goto L_8013C198;
L_8013C030:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C038u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C0B4; }
    R(0) = ld8(base, (R(31) + 840));
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 10188), R(0));
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013C060u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(0) = (0 + 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    st32(base, (R(31) + 5284), R(0));
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (0 + 30);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 404); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013C098u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x8013C0B0u, ctx->ctr, 0);
    goto L_8013C198;
L_8013C0B4:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C134; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C0C8u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C198; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C0DCu, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8013C0FC; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C110; }
L_8013C0FC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C108u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C198; }
L_8013C110:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C130u, ctx->ctr, 0);
    goto L_8013C198;
L_8013C134:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C140u, 0x80168080u, 0);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((CR_BIT(ctx, 2))) { goto L_8013C178; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C15Cu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C198; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8013C198; }
L_8013C178:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C198u, ctx->ctr, 0);
L_8013C198:;
    R(0) = lr;
}

/* dAcPy_c::setSpinFireBall - Spin-jump fireball/iceball (spin create kind); forwarded to the carried player when carrying
 * (fn_8013C1B0, 196 bytes) */
static void py_setSpinFireBall_3c1b0(GM_CTX) {
    GM_FN(0x8013C1B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x8013C1D4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C1FC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C1E4u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C260; }
    R(0) = ld8(base, (R(31) + 10188));
    st8(base, (R(3) + 10188), R(0));
    GM_CALLV(0x8013C1F8u, 0x8013C1B0u, 0);
    goto L_8013C260;
L_8013C1FC:;
    R(3) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C230; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013C218u, 0x8011AF20u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C260; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8013C22Cu, 0x8013BB90u, 0);
    goto L_8013C260;
L_8013C230:;
    R(0) = (R(3) + -5);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013C260; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013C24Cu, 0x801245C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C260; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8013C260u, 0x8013BB90u, 0);
L_8013C260:;
    R(0) = lr;
}

/* dAcPy_c::updatePropelParts - Updates the propeller hat parts (fly/lift/idle mode), attaches to head joint, roll speed and scale
 * (fn_8013CE00, 364 bytes) */
static void py_updatePropelParts_3ce00(GM_CTX) {
    GM_FN(0x8013CE00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 69);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013CE1Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CEA0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 38);
    GM_CALLV(0x8013CE30u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CE44; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CE40u, 0x8013CF70u, 0);
    goto L_8013CEA0;
L_8013CE44:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 972));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CE58u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CE70; }
    R(3) = ld32(base, (R(31) + 904));
    R(0) = (0 + 3);
    st32(base, (R(3) + 8), R(0));
    goto L_8013CEA0;
L_8013CE70:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 112);
    GM_CALLV(0x8013CE7Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CE94; }
    R(3) = ld32(base, (R(31) + 904));
    R(0) = (0 + 5);
    st32(base, (R(3) + 8), R(0));
    goto L_8013CEA0;
L_8013CE94:;
    R(3) = ld32(base, (R(31) + 904));
    R(0) = (0 + 4);
    st32(base, (R(3) + 8), R(0));
L_8013CEA0:;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 8);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 84));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CEB8u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 904));
    R(4) = (f + 8);
    GM_CALLV(0x8013CEC4u, 0x800D82A0u, 0);
    R(3) = ld32(base, (R(31) + 904));
    R(4) = (0 + 3);
    GM_CALLV(0x8013CED0u, 0x800D84F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CF0C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 42);
    GM_CALLV(0x8013CEE4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CF0C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = ld32(base, (R(31) + 904));
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (int16_t)ld16(base, (R(4) + 12));
    R(12) = ld32(base, (R(12) + 148));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CF08u, ctx->ctr, 0);
    goto L_8013CF3C;
L_8013CF0C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 148));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CF24u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 156));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CF3Cu, ctx->ctr, 0);
L_8013CF3C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = ld32(base, (R(31) + 904));
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(4) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 164));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CF58u, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::initDemo_DownPose - Death pose: DEAD_POSE anim, stop all motion, lift slightly, Z 5000, recalc model
 * (fn_8013D400, 216 bytes) */
static void py_initDemo_DownPose_3d400(GM_CTX) {
    GM_FN(0x8013D400); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 10852));
    R(0) = ld32(base, (R(4) + 352));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013D438; }
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x8013D430u, 0x800582F0u, 0);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
L_8013D438:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 84);
    { uint32_t ea_ = (R(5) + 1052); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1056); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013D464u, ctx->ctr, 0);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(2) + -22308); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    st16(base, (R(31) + 256), R(0));
    st16(base, (R(31) + 258), R(0));
    st16(base, (R(31) + 260), R(0));
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D4A4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8013D4C4u, 0x80145650u, 0);
    R(0) = lr;
}

/* dAcPy_c::initDemo_DownFall - Death jump: voice by cause (hit/time up/poison), DEAD anim, launch up 3.25 with gravity
 * (fn_8013D4E0, 276 bytes) */
static void py_initDemo_DownFall_3d4e0(GM_CTX) {
    GM_FN(0x8013D4E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 5204));
    R(0) = (R(4) + -2);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_8013D578; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D518; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013D534; }
    goto L_8013D590;
L_8013D518:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 41);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D530u, ctx->ctr, 0);
    goto L_8013D590;
L_8013D534:;
    R(0) = ld32(base, (R(13) + -22968));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 0))) { goto L_8013D55C; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 43);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D558u, ctx->ctr, 0);
    goto L_8013D590;
L_8013D55C:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 42);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D574u, ctx->ctr, 0);
    goto L_8013D590;
L_8013D578:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 47);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D590u, ctx->ctr, 0);
L_8013D590:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 83);
    { uint32_t ea_ = (R(5) + 1040); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1044); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013D5BCu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22304); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30748); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22300); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* dAcPy_c::initPlayerDownCommon - Common death setup: player count/lives down, state None, drop items, end star, death scroll mode
 * (fn_8013D7E0, 272 bytes) */
static void py_initPlayerDownCommon_3d7e0(GM_CTX) {
    GM_FN(0x8013D7E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st32(base, (R(3) + 5460), R(0));
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013D808u, 0x8005FE30u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D824; }
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D824; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 5460), R(0));
L_8013D824:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 16924);
    ctx->ctr = R(12);
    GM_CALLV(0x8013D844u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013D84Cu, 0x8012E5A0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013D854u, 0x801299B0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 988));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D868u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x8013D874u, 0x80147250u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8013D880u, 0x80056C70u, 0);
    R(4) = (0 + 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 4212), R(4));
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 4208), R(4));
    st8(base, (R(31) + 292), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8013D8A8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D8D4; }
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013D8BCu, 0x80060600u, 0);
    R(0) = ld32(base, (R(31) + 5460));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D8D4; }
    R(3) = ld32(base, (R(13) + -20952));
    R(4) = (0 + 1);
    GM_CALLV(0x8013D8D4u, 0x8019BD20u, 0);
L_8013D8D4:;
    R(0) = (0 + 30);
    st32(base, (R(31) + 5212), R(0));
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoDown - initializeState_DemoDown: death setup and pose, down sound, poison splash, freezes others, rumble
 * (fn_8013DB00, 276 bytes) */
static void py_initializeState_DemoDown_3db00(GM_CTX) {
    GM_FN(0x8013DB00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013DB18u, 0x8013D7E0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DB20u, 0x8013D400u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 315);
    R(5) = (0 + 0);
    GM_CALLV(0x8013DB30u, 0x80057E70u, 0);
    R(0) = ld32(base, (R(31) + 5204));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013DB58; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8013DB58; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013DB64; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013DBD0; }
    goto L_8013DBE4;
L_8013DB58:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DB60u, 0x8013D8F0u, 0);
    goto L_8013DBE4;
L_8013DB64:;
    { uint32_t ea_ = (R(31) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0x80320000u);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(4) + 20864);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (f + 8);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013DBA0u, 0x8008FB60u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 326);
    R(5) = (0 + 0);
    GM_CALLV(0x8013DBB0u, 0x80057E70u, 0);
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 20);
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013DBC4u, 0x80078410u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DBCCu, 0x8013D8F0u, 0);
    goto L_8013DBE4;
L_8013DBD0:;
    R(4) = ld32(base, (R(13) + -22968));
    R(3) = R(31) |R(31);
    R(0) = (R(4) + 1);
    st32(base, (R(13) + -22968), R(0));
    GM_CALLV(0x8013DBE4u, 0x8013D8F0u, 0);
L_8013DBE4:;
    R(0) = ld8(base, (R(31) + 909));
    R(5) = (0 + 4);
    R(3) = ld32(base, (R(13) + -22136));
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_CALLV(0x8013DC00u, 0x800D8BB0u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_DemoDown - executeState_DemoDown: wait, miss BGM and death jump, fall off screen then checkRest
 * (fn_8013DC30, 412 bytes) */
static void py_executeState_DemoDown_3dc30(GM_CTX) {
    GM_FN(0x8013DC30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013DC64; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013DCD4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013DDAC; }
    goto L_8013DDB0;
L_8013DC64:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DDB0; }
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013DC7Cu, 0x800607D0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5208), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DC8Cu, 0x8013D4E0u, 0);
    R(3) = ld32(base, (R(13) + -22704));
    R(3) = (R(3) + 0x90000u);
    R(0) = ld8(base, (R(3) + 121));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DCA8; }
    { uint32_t ea_ = (R(2) + -30740); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
L_8013DCA8:;
    R(0) = ld32(base, (R(31) + 5204));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013DCC8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DCBCu, 0x8013D9F0u, 0);
    R(0) = (0 + 80);
    st32(base, (R(31) + 5212), R(0));
    goto L_8013DDB0;
L_8013DCC8:;
    R(0) = (0 + 150);
    st32(base, (R(31) + 5212), R(0));
    goto L_8013DDB0;
L_8013DCD4:;
    GM_CALLV(0x8013DCD8u, 0x8013D600u, 0);
    R(0) = ld32(base, (R(31) + 5460));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DD8C; }
    R(4) = ld32(base, (R(13) + -22656));
    R(3) = ld32(base, (R(13) + -22704));
    { uint32_t ea_ = (R(31) + 804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(4) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(4) + 60); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 796); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(3) + 121));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d - ctx->f[4].d);
    { uint32_t ea_ = (R(2) + -22444); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DD2C; }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
L_8013DD2C:;
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013DD48; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DD3Cu, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013DDB0;
L_8013DD48:;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DDB0; }
    { uint32_t ea_ = (R(31) + 804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 796); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(4) + 60); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22372); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8013DDB0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DD80u, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013DDB0;
L_8013DD8C:;
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DDB0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DDA0u, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013DDB0;
L_8013DDAC:;
    GM_CALLV(0x8013DDB0u, 0x8013D600u, 0);
L_8013DDB0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DDB8u, 0x80055810u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoFallDown - initializeState_DemoFallDown: pit death; invisible, stop motion, down sound if near screen
 * (fn_8013DE40, 248 bytes) */
static void py_initializeState_DemoFallDown_3de40(GM_CTX) {
    GM_FN(0x8013DE40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013DE58u, 0x8013D7E0u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 6);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013DE7Cu, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22308); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4292); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4296); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4300); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4304); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(31) + 258), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013DEBCu, ctx->ctr, 0);
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x8013DEC8u, 0x80082240u, 0);
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(2) + -22364); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 64); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8013DF08; }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013DF08; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 315);
    R(5) = (0 + 0);
    GM_CALLV(0x8013DF08u, 0x80057E70u, 0);
L_8013DF08:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DF10u, 0x8013D8F0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x8013DF1Cu, 0x80056C70u, 0);
    R(0) = (0 + 0);
    st8(base, (R(31) + 292), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_DemoFallDown - executeState_DemoFallDown: wait, miss BGM, resume others, then checkRest
 * (fn_8013DF50, 172 bytes) */
static void py_executeState_DemoFallDown_3df50(GM_CTX) {
    GM_FN(0x8013DF50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013DF7C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013DFC8; }
    goto L_8013DFE0;
L_8013DF7C:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DFE0; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 5208), R(0));
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013DF9Cu, 0x800607D0u, 0);
    R(0) = ld32(base, (R(31) + 5460));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DFBC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DFB0u, 0x8013D9F0u, 0);
    R(0) = (0 + 50);
    st32(base, (R(31) + 5212), R(0));
    goto L_8013DFE0;
L_8013DFBC:;
    R(0) = (0 + 80);
    st32(base, (R(31) + 5212), R(0));
    goto L_8013DFE0;
L_8013DFC8:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013DFE0; }
    GM_CALLV(0x8013DFD8u, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
L_8013DFE0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013DFE8u, 0x80055810u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoFireDown - initializeState_DemoFireDown: lava death; magma wave effect, death pose, lava splash and down sounds
 * (fn_8013E000, 352 bytes) */
static void py_initializeState_DemoFireDown_3e000(GM_CTX) {
    GM_FN(0x8013E000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(31) = ld32(base, (R(13) + -21688));
    GM_CALLV(0x8013E020u, 0x8013D7E0u, 0);
    R(0) = ld8(base, (R(30) + 4425));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E0E4; }
    { uint32_t ea_ = (R(30) + 4408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_8013E0D0; }
    R(3) = ld8(base, (R(31) + 4620));
    cr_cmp_u(ctx, 0, R(3), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E064; }
    R(0) = ld8(base, (R(31) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 2))) { goto L_8013E084; }
L_8013E064:;
    cr_cmp_u(ctx, 0, R(3), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E0AC; }
    R(0) = ld8(base, (R(31) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x17u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E0AC; }
    R(0) = ld8(base, (R(31) + 4622));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E0AC; }
L_8013E084:;
    R(3) = ld8(base, (R(30) + 909));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20884);
    R(6) = (f + 8);
    R(3) = (int8_t)R(3);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8013E0A8u, 0x8008FB60u, 0);
    goto L_8013E0D0;
L_8013E0AC:;
    R(3) = ld8(base, (R(30) + 909));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20904);
    R(6) = (f + 8);
    R(3) = (int8_t)R(3);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8013E0D0u, 0x8008FB60u, 0);
L_8013E0D0:;
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 13);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 4408); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013E0E4u, 0x80078410u, 0);
L_8013E0E4:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013E0ECu, 0x8013D400u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -22280); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E104u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 327);
    R(5) = (0 + 0);
    GM_CALLV(0x8013E114u, 0x80057E70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 315);
    R(5) = (0 + 0);
    GM_CALLV(0x8013E124u, 0x80057E70u, 0);
    R(0) = ld8(base, (R(30) + 909));
    R(5) = (0 + 4);
    R(3) = ld32(base, (R(13) + -22136));
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_CALLV(0x8013E140u, 0x800D8BB0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013E148u, 0x8013D8F0u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_DemoFireDown - executeState_DemoFireDown: burn-jump out of the lava, fall off screen, checkRest, smoke effect
 * (fn_8013E170, 528 bytes) */
static void py_executeState_DemoFireDown_3e170(GM_CTX) {
    GM_FN(0x8013E170); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013E1A4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013E288; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013E300; }
    goto L_8013E304;
L_8013E1A4:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E304; }
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013E1BCu, 0x800607D0u, 0);
    R(0) = (0 + 80);
    st32(base, (R(31) + 5212), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 45);
    R(12) = ld32(base, (R(31) + 96));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E1E0u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 317);
    R(5) = (0 + 0);
    GM_CALLV(0x8013E1F0u, 0x80057E70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22308); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E208u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 81);
    { uint32_t ea_ = (R(5) + 1016); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1020); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013E234u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22304); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -30748); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22300); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[3].d); }
    R(4) = ld8(base, (R(31) + 840));
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E270u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(0) = (0 + 1);
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 5208), R(0));
    GM_CALLV(0x8013E284u, 0x8013D9F0u, 0);
    goto L_8013E304;
L_8013E288:;
    GM_CALLV(0x8013E28Cu, 0x8013D600u, 0);
    R(0) = ld32(base, (R(31) + 5460));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E2E0; }
    R(3) = ld32(base, (R(13) + -22656));
    { uint32_t ea_ = (R(31) + 804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 68); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 60); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 796); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d - ctx->f[4].d);
    { uint32_t ea_ = (R(2) + -22444); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013E304; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013E2D4u, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013E304;
L_8013E2E0:;
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E304; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013E2F4u, 0x8013D670u, 0);
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013E304;
L_8013E300:;
    GM_CALLV(0x8013E304u, 0x8013D600u, 0);
L_8013E304:;
    R(0) = ld32(base, (R(31) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013E364; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E33C; }
    { uint32_t ea_ = (R(2) + -22584); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_8013E33C:;
    R(3) = ld8(base, (R(31) + 909));
    R(5) = (0 + 0x80320000u);
    R(4) = (R(31) + 1784);
    R(7) = (R(31) + 172);
    R(3) = (int8_t)R(3);
    R(5) = (R(5) + 20920);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8013E364u, 0x8008FBA0u, 0);
L_8013E364:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013E36Cu, 0x80055810u, 0);
    R(0) = lr;
}

/* dAcPy_c::isEnableDokanInStatus - Pipe entry allowed? base check plus not carrying an object, not carried, not changing power-up, not on Yoshi
 * (fn_80140A30, 192 bytes) */
static void py_isEnableDokanInStatus_40a30(GM_CTX) {
    GM_FN(0x80140A30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80140A48u, 0x8004F260u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80140A58; }
    R(3) = (0 + 0);
    goto L_80140ADC;
L_80140A58:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 968));
    ctx->ctr = R(12);
    GM_CALLV(0x80140A6Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140A8C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80140A7Cu, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80140A8C; }
    R(3) = (0 + 0);
    goto L_80140ADC;
L_80140A8C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80140A94u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140AA4; }
    R(3) = (0 + 0);
    goto L_80140ADC;
L_80140AA4:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 288));
    ctx->ctr = R(12);
    GM_CALLV(0x80140AB8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140AC8; }
    R(3) = (0 + 0);
    goto L_80140ADC;
L_80140AC8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 75);
    GM_CALLV(0x80140AD4u, 0x80056CF0u, 0);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
L_80140ADC:;
    R(0) = lr;
}

/* dAcPy_c::setDokanIn - Pipe entry while carrying a player (Down uses ours, Up uses the carried player's input), else base setDokanIn
 * (fn_80140AF0, 312 bytes) */
static void py_setDokanIn_40af0(GM_CTX) {
    GM_FN(0x80140AF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(4) |R(4);
    R(4) = (0 + 126);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80140B18u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140B28; }
    R(3) = (0 + 0);
    goto L_80140C0C;
L_80140B28:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80140B30u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80140C00; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80140B50; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140B98; }
    goto L_80140BF8;
L_80140B50:;
    R(3) = (R(29) + 3748);
    GM_CALLV(0x80140B58u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    R(3) = (R(29) + 492);
    R(4) = (R(29) + 1020);
    R(5) = (f + 8);
    GM_CALLV(0x80140B70u, 0x800714D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    R(4) = ld32(base, (f + 8));
    R(3) = R(29) |R(29);
    R(5) = R(30) |R(30);
    GM_CALLV(0x80140B88u, 0x8004F480u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    R(3) = (0 + 1);
    goto L_80140C0C;
L_80140B98:;
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80140BA0u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    R(3) = (R(29) + 492);
    R(4) = (R(29) + 1020);
    R(5) = (f + 8);
    GM_CALLV(0x80140BB8u, 0x800717A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    { uint32_t ea_ = (R(29) + 1020); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 1020); stfs(base, ea_, ctx->f[0].d); }
    R(5) = R(30) |R(30);
    { uint32_t ea_ = (R(29) + 1024); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1024); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 1028); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1028); stfs(base, ea_, ctx->f[0].d); }
    R(4) = ld32(base, (f + 8));
    GM_CALLV(0x80140BE8u, 0x8004F480u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80140BF8; }
    R(3) = (0 + 1);
    goto L_80140C0C;
L_80140BF8:;
    R(3) = (0 + 0);
    goto L_80140C0C;
L_80140C00:;
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    GM_CALLV(0x80140C0Cu, 0x8004F300u, 0);
L_80140C0C:;
    R(0) = lr;
}

/* dAcPy_c::change_reverse_scale_set - Power-up change squash/stretch: interpolates model scale keyframes over the change timer, returns step
 * (fn_80140FF0, 336 bytes) */
static void py_change_reverse_scale_set_40ff0(GM_CTX) {
    GM_FN(0x80140FF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x2AAB0000u);
    R(4) = (R(4) + -21845);
    R(31) = R(3) |R(3);
    R(5) = ld8(base, (R(3) + 5438));
    R(0) = (int8_t)R(5);
    R(4) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
    R(0) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(4) + R(0);
    { uint32_t a_ = R(0); R(30) = 0x6u - a_; ctx->xer_ca = 0x6u >= a_; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 0))) { goto L_8014103C; }
    R(30) = (0 + 0);
L_8014103C:;
    R(0) = (int8_t)R(5);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141104; }
    R(0) = ld8(base, (R(3) + 5439));
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if ((CR_BIT(ctx, 2))) { goto L_8014111C; }
    R(0) = ((int32_t)R(0) * 20);
    R(4) = (0 + 0x802F0000u);
    R(5) = (0 + 0x802F0000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (R(4) + 20248);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(8) = R(4) + R(0);
    R(4) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(5) = (R(5) + 20216);
    R(0) = ld32(base, (R(8) + 0));
    { uint32_t ea_ = (R(5) + R(4)); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(4) = (0 + 52);
    st32(base, (f + 8), R(0));
    R(7) = ld32(base, (R(8) + 4));
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[5].d);
    R(6) = ld32(base, (R(8) + 8));
    R(5) = ld32(base, (R(8) + 12));
    st32(base, (f + 12), R(7));
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st32(base, (f + 16), R(6));
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[31].d);
    st32(base, (f + 20), R(5));
    { uint32_t ea_ = (f + 16); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 20); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = ld32(base, (R(8) + 16));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d * ctx->f[31].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 10868); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[5].d);
    st32(base, (f + 24), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[3].d);
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801410ECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014111C; }
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
    { uint32_t ea_ = (R(31) + 10868); stfs(base, ea_, ctx->f[0].d); }
    goto L_8014111C;
L_80141104:;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 10868); stfs(base, ea_, ctx->f[0].d); }
L_8014111C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* dAcPy_c::initChangeNormal - Starts a power-up change: 30-frame timer, hang height fix, picks grow/shrink type and change sound
 * (fn_80141140, 476 bytes) */
static void py_initChangeNormal_41140(GM_CTX) {
    GM_FN(0x80141140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 30);
    R(29) = R(3) |R(3);
    st8(base, (R(3) + 5438), R(0));
    R(0) = ld32(base, (R(3) + 5340));
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (int8_t)R(0);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x8014117Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(31) = R(3) & 0xFFu;
    R(3) = R(29) |R(29);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80141198u, ctx->ctr, 0);
    R(30) = R(3) & 0xFFu;
    R(3) = R(29) |R(29);
    R(4) = (0 + 52);
    GM_CALLV(0x801411A8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801411D8; }
    R(3) = (0 + 0x802F0000u);
    R(4) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 20408);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[0].d); }
L_801411D8:;
    R(0) = ((int32_t)R(31) * 12);
    R(4) = (0 + 0x802F0000u);
    R(3) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = (R(4) + 20420);
    R(0) = R(4) + R(0);
    R(0) = ld32(base, (R(3) + R(0)));
    st8(base, (R(29) + 5439), R(0));
    R(0) = R(0) & 0xFFu;
    R(3) = (int8_t)R(0);
    cr_cmp_u(ctx, 0, R(3), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_8014122C; }
    R(0) = (R(3) + -5);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_80141290; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014122C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8014127C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8014127C; }
    goto L_80141300;
L_8014122C:;
    R(0) = ld32(base, (R(29) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_8014124C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 276);
    R(5) = (0 + 0);
    GM_CALLV(0x80141248u, 0x80057E70u, 0);
    goto L_80141300;
L_8014124C:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80141268; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 277);
    R(5) = (0 + 0);
    GM_CALLV(0x80141264u, 0x80057E70u, 0);
    goto L_80141300;
L_80141268:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 274);
    R(5) = (0 + 0);
    GM_CALLV(0x80141278u, 0x80057E70u, 0);
    goto L_80141300;
L_8014127C:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 275);
    R(5) = (0 + 0);
    GM_CALLV(0x8014128Cu, 0x80057E70u, 0);
    goto L_80141300;
L_80141290:;
    R(0) = ld32(base, (R(29) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_801412B0; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 276);
    R(5) = (0 + 0);
    GM_CALLV(0x801412ACu, 0x80057E70u, 0);
    goto L_80141300;
L_801412B0:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_801412CC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 277);
    R(5) = (0 + 0);
    GM_CALLV(0x801412C8u, 0x80057E70u, 0);
    goto L_80141300;
L_801412CC:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_801412DC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if ((!CR_BIT(ctx, 2))) { goto L_801412F0; }
L_801412DC:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 274);
    R(5) = (0 + 0);
    GM_CALLV(0x801412ECu, 0x80057E70u, 0);
    goto L_80141300;
L_801412F0:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 273);
    R(5) = (0 + 0);
    GM_CALLV(0x80141300u, 0x80057E70u, 0);
L_80141300:;
    R(0) = lr;
}

/* dAcPy_c::executeChangeNormal - Power-up change flicker: alternates old/new model mode and color, ends the change; true if game stopped
 * (fn_80141320, 308 bytes) */
static void py_executeChangeNormal_41320(GM_CTX) {
    GM_FN(0x80141320); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x8014133Cu, 0x80140FF0u, 0);
    R(0) = ld8(base, (R(30) + 5438));
    R(31) = ld32(base, (R(30) + 4240));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801413A4; }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141358; }
    R(31) = ld32(base, (R(30) + 5340));
L_80141358:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141368; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_801413B8; }
L_80141368:;
    R(3) = ld32(base, (R(30) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141380; }
    R(0) = ld32(base, (R(30) + 5340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80141394; }
L_80141380:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8014139C; }
    R(0) = ld32(base, (R(30) + 5340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014139C; }
L_80141394:;
    R(31) = (0 + 0);
    goto L_801413B8;
L_8014139C:;
    R(31) = (0 + 1);
    goto L_801413B8;
L_801413A4:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x801413B0u, 0x80141460u, 0);
    R(0) = (0 + 8);
    st32(base, (R(30) + 4216), R(0));
L_801413B8:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = R(31) |R(31);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 48));
    ctx->ctr = R(12);
    GM_CALLV(0x801413D0u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
    if ((CR_BIT(ctx, 2))) { goto L_801413E4; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
    if ((CR_BIT(ctx, 2))) { goto L_80141400; }
    goto L_8014141C;
L_801413E4:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 52));
    ctx->ctr = R(12);
    GM_CALLV(0x801413FCu, ctx->ctr, 0);
    goto L_80141434;
L_80141400:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (0 + 2);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 52));
    ctx->ctr = R(12);
    GM_CALLV(0x80141418u, ctx->ctr, 0);
    goto L_80141434;
L_8014141C:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 52));
    ctx->ctr = R(12);
    GM_CALLV(0x80141434u, ctx->ctr, 0);
L_80141434:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8014143Cu, 0x8004E040u, 0);
    R(0) = lr;
}

/* dAcPy_c::updateChange - Runs the current change action (init/normal); while frozen refreshes bc data and bg check
 * (fn_801414C0, 188 bytes) */
static void py_updateChange_414c0(GM_CTX) {
    GM_FN(0x801414C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 5437));
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 0))) { goto L_801414F4; }
    R(4) = (0 + 0);
    GM_CALLV(0x801414ECu, 0x80141460u, 0);
    R(3) = (0 + 0);
    goto L_80141568;
L_801414F4:;
    R(4) = ld8(base, (R(3) + 5438));
    R(0) = (int8_t)R(4);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141508; }
    R(0) = (R(4) + -1);
    st8(base, (R(3) + 5438), R(0));
L_80141508:;
    R(0) = ld8(base, (R(31) + 5437));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 21064);
    R(3) = R(31) |R(31);
    R(0) = (int8_t)R(0);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x80141528u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141564; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 292), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80141548u, 0x80142660u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80141554u, 0x800543E0u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 944), R(0));
    R(3) = (0 + 1);
    goto L_80141568;
L_80141564:;
    R(3) = (0 + 0);
L_80141568:;
    R(0) = lr;
}

/* dAcPy_c::ccCheckAttack - Player-vs-attack contact: spin lift-up, hip-attack/net-punch damage from players, fireball/Yoshi shot hits
 * (fn_801416F0, 872 bytes) */
static void py_ccCheckAttack_416f0(GM_CTX) {
    GM_FN(0x801416F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(0) = ld8(base, (R(4) + 44));
    R(30) = R(4) |R(4);
    R(31) = ld32(base, (R(3) + 4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(28) = ld32(base, (R(4) + 4));
    if ((CR_BIT(ctx, 1))) { goto L_8014176C; }
    R(0) = (int16_t)ld16(base, (R(31) + 10884));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141730; }
    R(3) = (0 + 0);
    goto L_80141A40;
L_80141730:;
    R(0) = ld8(base, (R(28) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8014176C; }
    R(0) = (int16_t)ld16(base, (R(28) + 10884));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141750; }
    R(3) = (0 + 0);
    goto L_80141A40;
L_80141750:;
    R(3) = R(31) |R(31);
    R(4) = R(28) |R(28);
    GM_CALLV(0x8014175Cu, 0x80047580u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014176C; }
    R(3) = (0 + 0);
    goto L_80141A40;
L_8014176C:;
    R(0) = ld8(base, (R(30) + 45));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_801417B4; }
    R(0) = ld8(base, (R(28) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_801417AC; }
    R(3) = R(28) |R(28);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80141790u, 0x8013A150u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801417A4; }
    R(3) = R(31) |R(31);
    R(4) = R(28) |R(28);
    GM_CALLV(0x801417A4u, 0x8013A150u, 0);
L_801417A4:;
    R(3) = (0 + 1);
    goto L_80141A40;
L_801417AC:;
    R(3) = (0 + 1);
    goto L_80141A40;
L_801417B4:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1008));
    ctx->ctr = R(12);
    GM_CALLV(0x801417C8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801417D8; }
    R(3) = (0 + 0);
    goto L_80141A40;
L_801417D8:;
    R(3) = ld8(base, (R(30) + 45));
    R(0) = (R(3) + -19);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 1))) { goto L_80141964; }
    R(0) = (R(3) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_801418FC; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 7);
    if ((CR_BIT(ctx, 2))) { goto L_80141810; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 13);
    if ((CR_BIT(ctx, 2))) { goto L_80141810; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
    if ((CR_BIT(ctx, 2))) { goto L_801418D8; }
    goto L_80141A3C;
L_80141810:;
    R(3) = R(31) |R(31);
    R(27) = (0 + 3);
    R(29) = (0 + 0);
    R(4) = (0 + 54);
    GM_CALLV(0x80141824u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014187C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 51);
    GM_CALLV(0x80141838u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014187C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 52);
    GM_CALLV(0x8014184Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014187C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 55);
    GM_CALLV(0x80141860u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014187C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 53);
    GM_CALLV(0x80141874u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141880; }
L_8014187C:;
    R(29) = (0 + 1);
L_80141880:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014188C; }
    R(27) = (0 + 5);
L_8014188C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(28) |R(28);
    R(5) = R(27) |R(27);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x801418A8u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801418D0; }
    R(0) = ld8(base, (R(30) + 45));
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_801418C4; }
    R(3) = R(28) |R(28);
    GM_CALLV(0x801418C4u, 0x80048C40u, 0);
L_801418C4:;
    R(3) = R(31) |R(31);
    R(4) = R(28) |R(28);
    GM_CALLV(0x801418D0u, 0x80054230u, 0);
L_801418D0:;
    R(3) = (0 + 1);
    goto L_80141A40;
L_801418D8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld32(base, (R(30) + 4));
    R(5) = (0 + 5);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x801418F4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80141A40;
L_801418FC:;
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80141910u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(0) = ld8(base, (R(3) + 0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 108));
    R(29) = (int8_t)R(0);
    ctx->ctr = R(12);
    GM_CALLV(0x8014192Cu, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014195C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 44);
    GM_CALLV(0x80141948u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014195C; }
    R(4) = ld8(base, (R(30) + 45));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014195Cu, 0x80141640u, 0);
L_8014195C:;
    R(3) = (0 + 1);
    goto L_80141A40;
L_80141964:;
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80141978u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(0) = ld8(base, (R(3) + 0));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 108));
    R(29) = (int8_t)R(0);
    ctx->ctr = R(12);
    GM_CALLV(0x80141994u, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80141A34; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 44);
    GM_CALLV(0x801419B0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141A34; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 81);
    GM_CALLV(0x801419C4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801419F4; }
    R(4) = ld32(base, (R(30) + 4));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    R(0) = (0 + 0);
    R(4) = ld8(base, (R(4) + 840));
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(4)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(31) + 10884), R(0));
    goto L_80141A28;
L_801419F4:;
    R(0) = (0 + 30);
    st16(base, (R(31) + 10884), R(0));
    R(3) = R(31) |R(31);
    R(5) = (0 + 6);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = ld32(base, (R(30) + 4));
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x80141A18u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141A28; }
    R(3) = (0 + 0);
    goto L_80141A40;
L_80141A28:;
    R(4) = ld8(base, (R(30) + 45));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80141A34u, 0x80141640u, 0);
L_80141A34:;
    R(3) = (0 + 1);
    goto L_80141A40;
L_80141A3C:;
    R(3) = (0 + 0);
L_80141A40:;
    R(11) = (f + 32);
    R(0) = lr;
}

/* dAcPy_c::ccCheckStamp - Landing on a player/Yoshi from above: mount Yoshi, stomp-bounce off a jumping player, or head springboard
 * (fn_80141A60, 388 bytes) */
static void py_ccCheckStamp_41a60(GM_CTX) {
    GM_FN(0x80141A60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(31) = ld32(base, (R(3) + 4));
    R(30) = ld32(base, (R(4) + 4));
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x80141AB4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80141AC8u, 0x8004DB40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80141ADCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(0) = ld8(base, (R(30) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80141B40; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80141AF8u, 0x8008C4F0u, 0);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(28) |R(28);
    GM_CALLV(0x80141B04u, 0x8008C510u, 0);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80141B40; }
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141B20; }
    R(0) = R(3) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141B40; }
L_80141B20:;
    R(0) = ld32(base, (R(30) + 5412));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141B40; }
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(5) = (0 + 0);
    GM_CALLV(0x80141B3Cu, 0x8014EA30u, 0);
    goto L_80141BBC;
L_80141B40:;
    R(3) = R(31) |R(31);
    R(4) = R(28) |R(28);
    R(5) = R(29) |R(29);
    GM_CALLV(0x80141B50u, 0x80053C80u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 10);
    GM_CALLV(0x80141B64u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141B9C; }
    { uint32_t ea_ = (R(30) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80141B9C; }
    { uint32_t ea_ = (R(28) + 112); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80141B8Cu, 0x80053E60u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80141B94u, 0x80053DF0u, 0);
    R(3) = (0 + 1);
    goto L_80141BBC;
L_80141B9C:;
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    GM_CALLV(0x80141BA8u, 0x80049C70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141BB8; }
    R(3) = (0 + 1);
    goto L_80141BBC;
L_80141BB8:;
    R(3) = (0 + 0);
L_80141BBC:;
    R(0) = lr;
}

/* dAcPy_c::ccCheckSideHit - Side contact between players: push-apart revision weighted by both players' size classes
 * (fn_80141BF0, 212 bytes) */
static void py_ccCheckSideHit_41bf0(GM_CTX) {
    GM_FN(0x80141BF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(29) = ld32(base, (R(4) + 4));
    R(27) = R(3) |R(3);
    R(30) = ld32(base, (R(3) + 4));
    R(28) = R(4) |R(4);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80141C1Cu, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141C44; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    R(4) = R(27) |R(27);
    R(5) = R(28) |R(28);
    R(6) = (0 + 0);
    GM_CALLV(0x80141C3Cu, 0x80053940u, 0);
    R(3) = (0 + 1);
    goto L_80141CAC;
L_80141C44:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80141C5Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(31) = R(3) |R(3);
    R(3) = R(29) |R(29);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80141C78u, ctx->ctr, 0);
    R(0) = R(31) & 0xFFu;
    R(5) = (0 + 0x802F0000u);
    R(0) = ((int32_t)R(0) * 12);
    R(4) = rotl32(R(3), 2) & 0x3FCu;
    R(5) = (R(5) + 20748);
    R(3) = R(30) |R(30);
    R(0) = R(5) + R(0);
    R(5) = R(28) |R(28);
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = R(27) |R(27);
    R(6) = (0 + 0);
    GM_CALLV(0x80141CA8u, 0x80053940u, 0);
    R(3) = (0 + 1);
L_80141CAC:;
    R(11) = (f + 32);
    R(0) = lr;
}

/* dAcPy_c::ccCallBack - Body collider callback: skips no-hit pairs, then attack, stomp and side-push checks vs players/Yoshi
 * (fn_80141CD0, 352 bytes) */
static void py_ccCallBack_41cd0(GM_CTX) {
    GM_FN(0x80141CD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(0) = ld8(base, (R(4) + 44));
    R(30) = ld32(base, (R(3) + 4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(31) = ld32(base, (R(4) + 4));
    if ((CR_BIT(ctx, 2))) { goto L_80141D10; }
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80141D2C; }
L_80141D10:;
    R(0) = ld32(base, (R(31) + 936));
    cr_cmp_u(ctx, 0, R(30), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(0) = ld32(base, (R(30) + 936));
    cr_cmp_u(ctx, 0, R(31), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80141D2C; }
    goto L_80141E10;
L_80141D2C:;
    R(3) = R(28) |R(28);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80141D38u, 0x801416F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(0) = ld8(base, (R(29) + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141D94; }
    R(0) = ld8(base, (R(31) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80141D94; }
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80141D64u, 0x80047580u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(3) = R(28) |R(28);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80141D78u, 0x80141A60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(3) = R(28) |R(28);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80141D8Cu, 0x80141BF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
L_80141D94:;
    R(0) = ld8(base, (R(29) + 44));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80141DACu, 0x80047580u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(3) = R(28) |R(28);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80141DC0u, 0x80141A60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(0) = ld32(base, (R(31) + 5412));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80141E10; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80141DECu, ctx->ctr, 0);
    R(4) = (0 + 0x802F0000u);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = (R(4) + 20784);
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = R(28) |R(28);
    R(5) = R(29) |R(29);
    R(6) = (0 + 2);
    GM_CALLV(0x80141E10u, 0x80053940u, 0);
L_80141E10:;
    R(0) = lr;
}

/* dAcPy_c::setCcData - Sets the body collider size/offset by power-up and pose (crouch/swim/penguin slide/carried) each frame
 * (fn_80142030, 1012 bytes) */
static void py_setCcData_42030(GM_CTX) {
    GM_FN(0x80142030); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x802F0000u);
    R(5) = (R(5) + 20648);
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 10852));
    R(0) = ld32(base, (R(3) + 4240));
    R(6) = ld32(base, (R(4) + 352));
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    R(30) = ld32(base, (R(5) + R(4)));
    if ((CR_BIT(ctx, 2))) { goto L_80142098; }
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014210C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80142090; }
    R(30) = (0 + 4);
    goto L_8014210C;
L_80142090:;
    R(30) = (0 + 5);
    goto L_8014210C;
L_80142098:;
    R(0) = R(6) & 0x10u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801420C4; }
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014210C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801420BC; }
    R(30) = (0 + 6);
    goto L_8014210C;
L_801420BC:;
    R(30) = (0 + 7);
    goto L_8014210C;
L_801420C4:;
    R(4) = (0 + 60);
    GM_CALLV(0x801420CCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801420DC; }
    R(30) = (0 + 10);
    goto L_8014210C;
L_801420DC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 58);
    GM_CALLV(0x801420E8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014210C; }
    R(3) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014210C; }
    R(0) = -(int32_t)R(3);
    R(0) = ~(R(3) | R(0));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
    R(30) = (R(3) + 9);
L_8014210C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x80142118u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142234; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 120);
    GM_CALLV(0x8014212Cu, 0x80056C70u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 240);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x80142148u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 144);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[2].u;
    GM_CALLV(0x8014215Cu, 0x801C0BD0u, 0);
    R(3) = (f + 240);
    R(4) = (f + 144);
    R(5) = R(3) |R(3);
    GM_CALLV(0x8014216Cu, 0x801C0540u, 0);
    R(3) = (f + 240);
    R(4) = (f + 32);
    GM_CALLV(0x80142178u, 0x8016F130u, 0);
    { uint32_t ea_ = (R(2) + -22224); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 364); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 368); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    R(3) = ld32(base, (R(31) + 10852));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 356); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x801421B8u, ctx->ctr, 0);
    R(5) = R(3) |R(3);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 240);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x801421D4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 96);
    { uint32_t ea_ = (R(2) + -22680); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x801421E8u, 0x801C0BD0u, 0);
    R(3) = (f + 240);
    R(4) = (f + 96);
    R(5) = R(3) |R(3);
    GM_CALLV(0x801421F8u, 0x801C0540u, 0);
    R(3) = (f + 240);
    R(4) = (f + 32);
    GM_CALLV(0x80142204u, 0x8016F130u, 0);
    { uint32_t ea_ = (R(2) + -22224); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4488); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 4492); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 4484); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 4480); stfs(base, ea_, ctx->f[0].d); }
    goto L_80142404;
L_80142234:;
    R(3) = (0 + 0x80320000u);
    R(0) = ld8(base, (R(31) + 840));
    R(4) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 21088);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(3) = ld32(base, (R(3) + R(4)));
    { uint32_t ea_ = (R(3) + 0); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 2))) { goto L_80142258; }
    ctx->f[4].u = ctx->f[4].u ^ 0x8000000000000000ull;
L_80142258:;
    { uint32_t ea_ = (R(3) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = frsp(ctx->f[4].d);
    { uint32_t ea_ = (R(31) + 10864); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 10868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 12); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 368); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(31) + 5348); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(31) + 5352); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 364); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 356); stfs(base, ea_, ctx->f[3].d); }
    R(0) = ld32(base, (R(3) + 352));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014235C; }
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x801422A8u, 0x800582F0u, 0);
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801422C4; }
    ctx->f[31].u = ctx->f[0].u;
L_801422C4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 12));
    ctx->ctr = R(12);
    GM_CALLV(0x801422D8u, ctx->ctr, 0);
    R(5) = R(3) |R(3);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 192);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x801422F4u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 48);
    { uint32_t ea_ = (R(2) + -22680); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].u = ctx->f[1].u;
    GM_CALLV(0x80142308u, 0x801C0BD0u, 0);
    R(3) = (f + 192);
    R(4) = (f + 48);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80142318u, 0x801C0540u, 0);
    R(3) = (f + 192);
    R(4) = (f + 20);
    GM_CALLV(0x80142324u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[31].d);
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 360); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 368); stfs(base, ea_, ctx->f[0].d); }
    goto L_80142360;
L_8014235C:;
    { uint32_t ea_ = (R(31) + 360); stfs(base, ea_, ctx->f[0].d); }
L_80142360:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80142368u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801423C0; }
    R(0) = ld32(base, (R(3) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801423C0; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_801423A0; }
    { uint32_t ea_ = (R(2) + -22604); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 368); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 364); stfs(base, ea_, ctx->f[0].d); }
    goto L_801423C0;
L_801423A0:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_801423C0; }
    { uint32_t ea_ = (R(2) + -22564); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 368); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 364); stfs(base, ea_, ctx->f[0].d); }
L_801423C0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 142);
    GM_CALLV(0x801423CCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801423E8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 79);
    GM_CALLV(0x801423E0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801423F8; }
L_801423E8:;
    R(0) = ld32(base, (R(31) + 376));
    R(0) = R(0) & 0xFFFFFFF8u;
    st32(base, (R(31) + 376), R(0));
    goto L_80142404;
L_801423F8:;
    R(0) = ld32(base, (R(31) + 376));
    R(0) = R(0) | 0x7u;
    st32(base, (R(31) + 376), R(0));
L_80142404:;
    R(0) = lr;
}

/* dAcPy_c::atCcCallBack - Attack collider callback: spin lift-up reservation, penguin-slide vs penguin-slide damage
 * (fn_80142430, 220 bytes) */
static void py_atCcCallBack_42430(GM_CTX) {
    GM_FN(0x80142430); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(4) |R(4);
    R(28) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 45));
    R(30) = ld32(base, (R(3) + 4));
    cr_cmp_u(ctx, 0, R(0), 0x12u);
    R(31) = ld32(base, (R(4) + 4));
    if ((!CR_BIT(ctx, 2))) { goto L_80142474; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80142470u, 0x8012E140u, 0);
    goto L_801424EC;
L_80142474:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 1008));
    ctx->ctr = R(12);
    GM_CALLV(0x80142488u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801424EC; }
    R(0) = ld8(base, (R(29) + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801424B8; }
    R(0) = (int16_t)ld16(base, (R(30) + 10884));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801424EC; }
    R(0) = (int16_t)ld16(base, (R(31) + 10884));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801424B8; }
    goto L_801424EC;
L_801424B8:;
    R(0) = ld8(base, (R(28) + 45));
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((!CR_BIT(ctx, 2))) { goto L_801424EC; }
    R(0) = ld8(base, (R(29) + 45));
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((!CR_BIT(ctx, 2))) { goto L_801424EC; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    R(5) = (0 + 5);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x801424ECu, ctx->ctr, 0);
L_801424EC:;
    R(0) = lr;
}

/* dAcPy_c::getBgPointData - Chooses the bg sensor set: penguin slide/swim or by pose (crouch, swim, roll) for the power-up
 * (fn_80142580, 220 bytes) */
static void py_getBgPointData_42580(GM_CTX) {
    GM_FN(0x80142580); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 60);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8014259Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801425C4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 62);
    GM_CALLV(0x801425B0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801425C4; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 21760);
    goto L_80142648;
L_801425C4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x801425D0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801425E4; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 21824);
    goto L_80142648;
L_801425E4:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0);
    R(4) = ld32(base, (R(3) + 352));
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014260C; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014263C; }
    R(5) = (0 + 1);
    goto L_8014263C;
L_8014260C:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014261C; }
    R(5) = (0 + 2);
    goto L_8014263C;
L_8014261C:;
    R(0) = R(4) & 0x10u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014262C; }
    R(5) = (0 + 3);
    goto L_8014263C;
L_8014262C:;
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 117);
    if ((!CR_BIT(ctx, 2))) { goto L_8014263C; }
    R(5) = (0 + 4);
L_8014263C:;
    R(4) = ld32(base, (R(31) + 4240));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80142648u, 0x80142510u, 0);
L_80142648:;
    R(0) = lr;
}

/* dAcPy_c::setBcData - Builds foot/head/wall/vine bg sensors for pose and situation (carry revisions, special flags) into mBc
 * (fn_80142660, 2236 bytes) */
static void py_setBcData_42660(GM_CTX) {
    GM_FN(0x80142660); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0x43300000u);
    R(31) = R(4) |R(4);
    R(4) = (0 + 184);
    R(30) = R(3) |R(3);
    st32(base, (f + 112), R(0));
    st32(base, (f + 120), R(0));
    GM_CALLV(0x801426A0u, 0x80056CB0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x801426B4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801426C8; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 184);
    GM_CALLV(0x801426C8u, 0x80056C70u, 0);
L_801426C8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x801426D0u, 0x80142580u, 0);
    R(10) = ld32(base, (R(3) + 0));
    R(9) = ld32(base, (R(3) + 4));
    R(8) = ld32(base, (R(3) + 8));
    R(7) = ld32(base, (R(3) + 12));
    R(4) = ld32(base, (R(3) + 16));
    R(0) = ld32(base, (R(3) + 20));
    st32(base, (f + 84), R(0));
    st32(base, (f + 80), R(4));
    R(4) = ld32(base, (R(3) + 24));
    R(0) = ld32(base, (R(3) + 28));
    st32(base, (f + 92), R(0));
    st32(base, (f + 88), R(4));
    R(4) = ld32(base, (R(3) + 32));
    R(0) = ld32(base, (R(3) + 36));
    st32(base, (f + 68), R(0));
    st32(base, (f + 64), R(4));
    R(4) = ld32(base, (R(3) + 40));
    R(0) = ld32(base, (R(3) + 44));
    st32(base, (f + 76), R(0));
    st32(base, (f + 72), R(4));
    R(6) = ld32(base, (R(3) + 48));
    R(5) = ld32(base, (R(3) + 52));
    R(4) = ld32(base, (R(3) + 56));
    R(0) = ld32(base, (R(3) + 60));
    R(3) = R(30) |R(30);
    st32(base, (f + 96), R(10));
    st32(base, (f + 100), R(9));
    st32(base, (f + 104), R(8));
    st32(base, (f + 108), R(7));
    st32(base, (f + 48), R(6));
    st32(base, (f + 52), R(5));
    st32(base, (f + 56), R(4));
    st32(base, (f + 60), R(0));
    GM_CALLV(0x80142758u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80142794; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 78);
    GM_CALLV(0x8014276Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80142794; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 96);
    GM_CALLV(0x80142780u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80142794; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x200000u;
    st32(base, (f + 96), R(0));
L_80142794:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 189);
    GM_CALLV(0x801427A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801427E4; }
    R(4) = ld32(base, (f + 64));
    R(0) = (0 + 5);
    R(3) = ld32(base, (f + 80));
    R(4) = R(4) | 0x10900000u;
    R(5) = ld32(base, (f + 96));
    R(3) = R(3) | 0x10900000u;
    R(4) = R(4) | 0x100u;
    R(5) = R(5) | 0x10900000u;
    R(3) = R(3) | 0x100u;
    st32(base, (f + 64), R(4));
    R(5) = R(5) | 0x100u;
    st32(base, (f + 80), R(3));
    st32(base, (f + 96), R(5));
    st16(base, (R(30) + 10896), R(0));
    goto L_801429F8;
L_801427E4:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 52);
    GM_CALLV(0x801427F0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142808; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x80000000u;
    st32(base, (f + 96), R(0));
    goto L_801429F8;
L_80142808:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 51);
    GM_CALLV(0x80142814u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142838; }
    R(0) = ld32(base, (f + 96));
    R(3) = ld32(base, (f + 92));
    R(0) = R(0) | 0x2000u;
    st32(base, (f + 96), R(0));
    R(0) = (R(3) + -8192);
    st32(base, (f + 72), R(0));
    goto L_801429F8;
L_80142838:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 31);
    GM_CALLV(0x80142844u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014285C; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0xD00000u;
    st32(base, (f + 96), R(0));
    goto L_801429F8;
L_8014285C:;
    R(12) = ld32(base, (R(30) + 5220));
    R(3) = (R(30) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80142870u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 24108);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80142888u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142910; }
    R(3) = ld32(base, (R(30) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
    if ((CR_BIT(ctx, 2))) { goto L_801428AC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    if ((CR_BIT(ctx, 2))) { goto L_801428EC; }
    goto L_801429F8;
L_801428AC:;
    { uint32_t ea_ = (R(30) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801429F8; }
    R(0) = ld32(base, (f + 96));
    R(3) = R(30) |R(30);
    R(4) = (0 + 196);
    R(0) = R(0) | 0x500000u;
    st32(base, (f + 96), R(0));
    GM_CALLV(0x801428D4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801429F8; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x800000u;
    st32(base, (f + 96), R(0));
    goto L_801429F8;
L_801428EC:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 196);
    GM_CALLV(0x801428F8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801429F8; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x900000u;
    st32(base, (f + 96), R(0));
    goto L_801429F8;
L_80142910:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 82);
    GM_CALLV(0x8014291Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801429F8; }
    R(0) = ld32(base, (f + 80));
    R(3) = R(30) |R(30);
    R(5) = (0 + 1);
    R(0) = R(0) | 0x4000000u;
    st32(base, (f + 80), R(0));
    R(4) = ld32(base, (R(30) + 4240));
    GM_CALLV(0x80142940u, 0x80142510u, 0);
    R(0) = ld32(base, (R(3) + 32));
    st32(base, (f + 64), R(0));
    R(0) = ld32(base, (R(3) + 36));
    st32(base, (f + 68), R(0));
    R(0) = ld32(base, (R(3) + 40));
    st32(base, (f + 72), R(0));
    R(0) = ld32(base, (R(3) + 44));
    R(3) = R(30) |R(30);
    st32(base, (f + 76), R(0));
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 248));
    ctx->ctr = R(12);
    GM_CALLV(0x80142974u, ctx->ctr, 0);
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 36);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 20);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[4].d); }
    R(5) = ld8(base, (R(30) + 911));
    R(6) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x801429B4u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801429F8; }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801429F8; }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 16);
    { uint32_t ea_ = (f + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    R(3) = ld8(base, (R(30) + 911));
    R(4) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x801429E4u, 0x800709C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801429F8; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x800000u;
    st32(base, (f + 96), R(0));
L_801429F8:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 288));
    ctx->ctr = R(12);
    GM_CALLV(0x80142A0Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142A20; }
    R(0) = ld32(base, (f + 80));
    R(0) = R(0) | 0x4000000u;
    st32(base, (f + 80), R(0));
L_80142A20:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 48);
    GM_CALLV(0x80142A2Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142A40; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x10000u;
    st32(base, (f + 96), R(0));
L_80142A40:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 164);
    GM_CALLV(0x80142A4Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142A60; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x8u;
    st32(base, (f + 96), R(0));
L_80142A60:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 127);
    GM_CALLV(0x80142A6Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142A98; }
    R(4) = ld32(base, (f + 96));
    R(3) = ld32(base, (f + 64));
    R(0) = ld32(base, (f + 80));
    R(4) = R(4) | 0x80000000u;
    R(3) = R(3) | 0x80000000u;
    st32(base, (f + 96), R(4));
    R(0) = R(0) | 0x80000000u;
    st32(base, (f + 64), R(3));
    st32(base, (f + 80), R(0));
L_80142A98:;
    R(0) = (int16_t)ld16(base, (R(30) + 10896));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142AC8; }
    R(4) = ld32(base, (f + 96));
    R(3) = ld32(base, (f + 64));
    R(0) = ld32(base, (f + 80));
    R(4) = R(4) | 0x100u;
    R(3) = R(3) | 0x100u;
    st32(base, (f + 96), R(4));
    R(0) = R(0) | 0x100u;
    st32(base, (f + 64), R(3));
    st32(base, (f + 80), R(0));
L_80142AC8:;
    R(0) = ld32(base, (R(30) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80142AE0; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x10u;
    st32(base, (f + 96), R(0));
L_80142AE0:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 93);
    GM_CALLV(0x80142AECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142B00; }
    R(0) = ld32(base, (f + 96));
    R(0) = R(0) | 0x20u;
    st32(base, (f + 96), R(0));
L_80142B00:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 980));
    ctx->ctr = R(12);
    GM_CALLV(0x80142B14u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142B34; }
    R(3) = ld32(base, (f + 64));
    R(0) = ld32(base, (f + 80));
    R(3) = R(3) | 0x2000000u;
    st32(base, (f + 64), R(3));
    R(0) = R(0) | 0x2000000u;
    st32(base, (f + 80), R(0));
L_80142B34:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 130);
    GM_CALLV(0x80142B40u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142B54; }
    R(0) = ld32(base, (f + 80));
    R(0) = R(0) | 0x4000000u;
    st32(base, (f + 80), R(0));
L_80142B54:;
    R(3) = R(30) |R(30);
    R(4) = (f + 64);
    R(5) = (f + 80);
    GM_CALLV(0x80142B64u, 0x80143410u, 0);
    R(3) = R(30) |R(30);
    R(4) = (f + 64);
    R(5) = (f + 80);
    GM_CALLV(0x80142B74u, 0x801432F0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 59);
    GM_CALLV(0x80142B80u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142C58; }
    R(0) = (int16_t)ld16(base, (R(30) + 258));
    R(3) = (f + 12);
    st16(base, (f + 12), R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80142BA4u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(2) + -22220); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (int16_t)ld16(base, (R(30) + 256));
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d * ctx->f[1].d);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8192);
    if ((!CR_BIT(ctx, 1))) { goto L_80142C04; }
    R(0) = (R(3) + -8192);
    st16(base, (f + 10), R(0));
    R(3) = (f + 10);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80142BD4u, 0x80237BD0u, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 258));
    R(3) = (f + 8);
    st16(base, (f + 8), R(0));
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80142BF4u, 0x80237BD0u, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -22216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d - ctx->f[0].d);
L_80142C04:;
    R(3) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    R(3) = R(3) ^ 0x80000000u;
    st32(base, (f + 116), R(3));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 124), R(0));
    { uint32_t ea_ = (f + 112); ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 120); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[30].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 128); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 136); st64(base, ea_, ctx->f[0].u); }
    R(3) = ld32(base, (f + 132));
    R(0) = ld32(base, (f + 140));
    st32(base, (f + 84), R(3));
    st32(base, (f + 88), R(0));
L_80142C58:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80142CE4; }
    R(5) = ld32(base, (f + 96));
    R(4) = ld32(base, (f + 100));
    R(3) = ld32(base, (f + 104));
    R(0) = ld32(base, (f + 108));
    st32(base, (R(30) + 4260), R(5));
    R(5) = ld32(base, (f + 48));
    st32(base, (R(30) + 4264), R(4));
    R(4) = ld32(base, (f + 52));
    st32(base, (R(30) + 4268), R(3));
    R(3) = ld32(base, (f + 56));
    st32(base, (R(30) + 4272), R(0));
    R(0) = ld32(base, (f + 60));
    R(6) = ld32(base, (f + 80));
    st32(base, (R(30) + 4244), R(6));
    R(6) = ld32(base, (f + 84));
    st32(base, (R(30) + 4248), R(6));
    R(6) = ld32(base, (f + 88));
    st32(base, (R(30) + 4252), R(6));
    R(6) = ld32(base, (f + 92));
    st32(base, (R(30) + 4256), R(6));
    R(6) = ld32(base, (f + 64));
    st32(base, (R(30) + 4276), R(6));
    R(6) = ld32(base, (f + 68));
    st32(base, (R(30) + 4280), R(6));
    R(6) = ld32(base, (f + 72));
    st32(base, (R(30) + 4284), R(6));
    R(6) = ld32(base, (f + 76));
    st32(base, (R(30) + 4288), R(6));
    st32(base, (R(30) + 5356), R(5));
    st32(base, (R(30) + 5360), R(4));
    st32(base, (R(30) + 5364), R(3));
    st32(base, (R(30) + 5368), R(0));
    goto L_80142E90;
L_80142CE4:;
    R(4) = ld32(base, (f + 100));
    R(3) = (R(30) + 4264);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142CF4u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 104));
    R(3) = (R(30) + 4268);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D04u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 108));
    R(3) = (R(30) + 4272);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D14u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 84));
    R(3) = (R(30) + 4248);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D24u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 88));
    R(3) = (R(30) + 4252);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D34u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 68));
    R(3) = (R(30) + 4280);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D44u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 72));
    R(3) = (R(30) + 4284);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D54u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 76));
    R(3) = (R(30) + 4288);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D64u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 52));
    R(3) = (R(30) + 5360);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D74u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 56));
    R(3) = (R(30) + 5364);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D84u, 0x8015F410u, 0);
    R(4) = ld32(base, (f + 60));
    R(3) = (R(30) + 5368);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142D94u, 0x8015F410u, 0);
    R(3) = ld32(base, (R(30) + 4256));
    R(0) = ld32(base, (f + 92));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80142E60; }
    R(0) = R(3) ^ 0x80000000u;
    st32(base, (f + 116), R(0));
    { uint32_t ea_ = (R(2) + -22752); ctx->f[1].u = ld64(base, ea_); }
    R(3) = (f + 24);
    { uint32_t ea_ = (f + 112); ctx->f[0].u = ld64(base, ea_); }
    R(4) = (f + 16);
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
    { uint32_t ea_ = (R(30) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(30) + 911));
    R(6) = ld8(base, (R(30) + 4149));
    GM_CALLV(0x80142DF8u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142E60; }
    R(0) = ld32(base, (f + 92));
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 124), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 120); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    { uint32_t ea_ = (f + 16); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d / ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80142E60; }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80142E48; }
    ctx->f[1].u = ctx->f[0].u;
L_80142E48:;
    { uint32_t ea_ = (R(2) + -22760); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 136); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 140));
    st32(base, (f + 92), R(0));
L_80142E60:;
    R(4) = ld32(base, (f + 92));
    R(3) = (R(30) + 4256);
    R(5) = (0 + 4096);
    GM_CALLV(0x80142E70u, 0x8015F410u, 0);
    R(0) = ld32(base, (f + 96));
    st32(base, (R(30) + 4260), R(0));
    R(0) = ld32(base, (f + 48));
    R(3) = ld32(base, (f + 80));
    st32(base, (R(30) + 4244), R(3));
    R(3) = ld32(base, (f + 64));
    st32(base, (R(30) + 4276), R(3));
    st32(base, (R(30) + 5356), R(0));
L_80142E90:;
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 492);
    R(5) = (R(30) + 4260);
    R(6) = (R(30) + 4244);
    R(7) = (R(30) + 4276);
    GM_CALLV(0x80142EA8u, 0x8006D090u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80142EB0u, 0x80053490u, 0);
    st8(base, (R(30) + 721), R(3));
    R(3) = R(30) |R(30);
    GM_CALLV(0x80142EBCu, 0x80053490u, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 10890));
    R(4) = ld8(base, (R(30) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st8(base, (R(30) + 778), R(3));
    st8(base, (R(30) + 728), R(4));
    st8(base, (R(30) + 782), R(4));
    if ((CR_BIT(ctx, 2))) { goto L_80142EE8; }
    R(0) = ld8(base, (R(30) + 780));
    R(0) = R(0) | 0x2u;
    st8(base, (R(30) + 780), R(0));
    goto L_80142EF4;
L_80142EE8:;
    R(0) = ld8(base, (R(30) + 780));
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    st8(base, (R(30) + 780), R(0));
L_80142EF4:;
    R(0) = lr;
}

/* dAcPy_c::fn_80143060 - Enlarges head/wall sensors to include a player carried overhead (bounded when crouch-carrying)
 * (fn_80142F20, 436 bytes) */
static void py_fn_80143060_42f20(GM_CTX) {
    GM_FN(0x80142F20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(27) = R(3) |R(3);
    R(28) = R(4) |R(4);
    R(29) = R(5) |R(5);
    R(26) = R(6) |R(6);
    GM_CALLV(0x80142F48u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(25) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_801430BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80142F74; }
    R(4) = ld32(base, (R(25) + 4240));
    R(3) = R(27) |R(27);
    R(5) = (0 + 1);
    GM_CALLV(0x80142F6Cu, 0x80142510u, 0);
    R(31) = R(3) |R(3);
    goto L_80142F88;
L_80142F74:;
    R(4) = ld32(base, (R(25) + 4240));
    R(3) = R(27) |R(27);
    R(5) = (0 + 0);
    GM_CALLV(0x80142F84u, 0x80142510u, 0);
    R(31) = R(3) |R(3);
L_80142F88:;
    R(3) = ld32(base, (R(31) + 44));
    R(0) = ld32(base, (R(28) + 12));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
    if ((!CR_BIT(ctx, 0))) { goto L_80142F9C; }
    st32(base, (R(28) + 12), R(3));
L_80142F9C:;
    R(12) = ld32(base, (R(27) + 96));
    R(3) = R(27) |R(27);
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80142FB4u, ctx->ctr, 0);
    R(12) = ld32(base, (R(27) + 96));
    R(26) = (0 + 0x802F0000u);
    R(4) = rotl32(R(3), 2) & 0x3FCu;
    R(0) = ld32(base, (R(31) + 28));
    R(26) = (R(26) + 20456);
    R(12) = ld32(base, (R(12) + 232));
    R(5) = ld32(base, (R(26) + R(4)));
    R(3) = R(27) |R(27);
    R(4) = (0 + -1);
    R(30) = R(0) + R(5);
    ctx->ctr = R(12);
    GM_CALLV(0x80142FE4u, ctx->ctr, 0);
    R(3) = rotl32(R(3), 2) & 0x3FCu;
    R(0) = ld32(base, (R(31) + 40));
    R(5) = ld32(base, (R(26) + R(3)));
    R(3) = R(27) |R(27);
    R(4) = (0 + 70);
    R(26) = R(0) + R(5);
    GM_CALLV(0x80143000u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143080; }
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(25) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    R(0) = ld32(base, (R(31) + 28));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(3) = ld32(base, (f + 20));
    R(3) = R(3) - R(4);
    R(0) = R(0) + R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_8014304C; }
    R(30) = R(0) |R(0);
L_8014304C:;
    R(0) = ld32(base, (R(29) + 12));
    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_8014305C; }
    R(30) = R(0) |R(0);
L_8014305C:;
    R(0) = ld32(base, (R(31) + 40));
    R(0) = R(0) + R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
    if ((!CR_BIT(ctx, 1))) { goto L_80143070; }
    R(26) = R(0) |R(0);
L_80143070:;
    R(0) = ld32(base, (R(28) + 8));
    cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80143080; }
    R(26) = R(0) |R(0);
L_80143080:;
    R(0) = ld32(base, (R(31) + 16));
    R(3) = R(27) |R(27);
    st32(base, (R(29) + 0), R(0));
    R(0) = ld32(base, (R(31) + 20));
    st32(base, (R(29) + 4), R(0));
    R(0) = ld32(base, (R(31) + 24));
    st32(base, (R(29) + 8), R(0));
    st32(base, (R(29) + 12), R(30));
    st32(base, (R(28) + 8), R(26));
    GM_CALLV(0x801430A8u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801430BC; }
    R(3) = (0 + 0x9C0000u);
    R(0) = (R(3) + 1);
    st32(base, (R(29) + 0), R(0));
L_801430BC:;
    R(11) = (f + 64);
    R(0) = lr;
}

/* dAcPy_c::fn_80143220 - Checks for a ceiling hitting the carried player's head on either side; true if blocked
 * (fn_801430E0, 516 bytes) */
static void py_fn_80143220_430e0(GM_CTX) {
    GM_FN(0x801430E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 24), R(0));
    R(27) = R(3) |R(3);
    R(28) = R(4) |R(4);
    st32(base, (f + 32), R(0));
    R(29) = R(5) |R(5);
    GM_CALLV(0x80143120u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143130; }
    R(3) = (0 + 0);
    goto L_801432BC;
L_80143130:;
    R(0) = ld32(base, (R(29) + 12));
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 28), R(0));
    { uint32_t ea_ = (R(2) + -22760); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(27) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(2) + -22788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 180); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(30) = ld32(base, (R(3) + 4240));
    R(3) = R(27) |R(27);
    R(4) = R(30) |R(30);
    GM_CALLV(0x80143188u, 0x80142510u, 0);
    R(31) = ld32(base, (R(3) + 28));
    R(3) = R(27) |R(27);
    R(4) = R(30) |R(30);
    R(5) = (0 + 1);
    GM_CALLV(0x8014319Cu, 0x80142510u, 0);
    R(5) = ld32(base, (R(3) + 28));
    R(3) = (f + 12);
    R(0) = ld32(base, (R(28) + 12));
    R(4) = (f + 8);
    R(6) = R(31) - R(5);
    R(5) = ld32(base, (R(29) + 12));
    R(6) = R(6) ^ 0x80000000u;
    st32(base, (f + 36), R(6));
    R(5) = R(5) ^ 0x80000000u;
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    R(6) = (0 + 1);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[7].u = ld64(base, ea_); }
    st32(base, (f + 36), R(0));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[7].d);
    { uint32_t ea_ = (R(2) + -22760); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (f + 28), R(5));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[7].d);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); ctx->f[4].u = ld64(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d / ctx->f[6].d);
    { uint32_t ea_ = (R(27) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[7].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d / ctx->f[6].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d / ctx->f[6].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[30].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[5].d + ctx->f[1].d);
    R(5) = ld8(base, (R(27) + 911));
    GM_CALLV(0x80143224u, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143250; }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80143250; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80143250; }
    R(3) = (0 + 1);
    goto L_801432BC;
L_80143250:;
    R(3) = R(27) |R(27);
    R(4) = (0 + 71);
    GM_CALLV(0x8014325Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801432B8; }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (R(27) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[30].d);
    R(6) = (0 + 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(27) + 911));
    GM_CALLV(0x8014328Cu, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801432B8; }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801432B8; }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_801432B8; }
    R(3) = (0 + 1);
    goto L_801432BC;
L_801432B8:;
    R(3) = (0 + 0);
L_801432BC:;
    R(11) = (f + 64);
    R(0) = lr;
}

/* dAcPy_c::reviseBcDataCarryPlayer - Revises bg sensors when carrying a player (or being carried); flags crouch-carry when a roof is low
 * (fn_801432F0, 280 bytes) */
static void py_reviseBcDataCarryPlayer_432f0(GM_CTX) {
    GM_FN(0x801432F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80143318u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143338; }
    GM_CALLV(0x80143324u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143338; }
    R(3) = (0 + 0x9C0000u);
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 0), R(0));
L_80143338:;
    R(0) = (0 + -1);
    st8(base, (R(29) + 645), R(0));
    R(3) = R(29) |R(29);
    R(4) = (0 + 71);
    GM_CALLV(0x8014334Cu, 0x80056CB0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80143354u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801433EC; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x8014336Cu, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(3) = R(29) |R(29);
    st8(base, (R(29) + 645), R(0));
    R(4) = (0 + 10);
    GM_CALLV(0x80143380u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801433B4; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 72);
    GM_CALLV(0x80143394u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801433B4; }
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(6) = (0 + 0);
    GM_CALLV(0x801433B0u, 0x80142F20u, 0);
    goto L_801433EC;
L_801433B4:;
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    R(5) = R(31) |R(31);
    R(6) = (0 + 1);
    GM_CALLV(0x801433C8u, 0x80142F20u, 0);
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    R(5) = R(31) |R(31);
    GM_CALLV(0x801433D8u, 0x801430E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801433EC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 71);
    GM_CALLV(0x801433ECu, 0x80056C70u, 0);
L_801433EC:;
    R(0) = lr;
}

/* dAcPy_c::reviseBcDataCarryHardBlock - Revises bg sensors when carrying a hard block overhead (taller head/wall sensors)
 * (fn_80143410, 172 bytes) */
static void py_reviseBcDataCarryHardBlock_43410(GM_CTX) {
    GM_FN(0x80143410); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80143438u, 0x8012DCC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801434A0; }
    R(4) = ld32(base, (R(29) + 4240));
    R(3) = R(29) |R(29);
    R(5) = (0 + 0);
    GM_CALLV(0x80143450u, 0x80142510u, 0);
    R(4) = ld32(base, (R(3) + 44));
    R(0) = ld32(base, (R(30) + 12));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(4));
    if ((!CR_BIT(ctx, 0))) { goto L_80143464; }
    st32(base, (R(30) + 12), R(4));
L_80143464:;
    R(0) = ld32(base, (R(3) + 20));
    R(4) = (0 + 0x9C0000u);
    st32(base, (R(31) + 4), R(0));
    R(0) = (R(4) + 1);
    R(4) = ld32(base, (R(31) + 12));
    R(5) = ld32(base, (R(3) + 24));
    R(3) = (R(4) + 0x10000u);
    st32(base, (R(31) + 8), R(5));
    R(3) = (R(3) + -16384);
    st32(base, (R(31) + 12), R(3));
    st32(base, (R(31) + 0), R(0));
    R(3) = ld32(base, (R(30) + 8));
    R(3) = (R(3) + 0x10000u);
    R(0) = (R(3) + -16384);
    st32(base, (R(30) + 8), R(0));
L_801434A0:;
    R(0) = lr;
}

/* dAcPy_c::calcTimerProc - Per-frame timers: base timers, input lockout timer, star/no-interact/jump-combo/cooldown timers, shake reset
 * (fn_80143790, 236 bytes) */
static void py_calcTimerProc_43790(GM_CTX) {
    GM_FN(0x80143790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 4);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801437ACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143868; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801437BCu, 0x80056D50u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801437C4u, 0x801472F0u, 0);
    R(3) = (R(31) + 4208);
    GM_CALLV(0x801437CCu, 0x80052ED0u, 0);
    R(3) = (R(31) + 10884);
    GM_CALLV(0x801437D4u, 0x8012CAD0u, 0);
    R(3) = (R(31) + 5480);
    GM_CALLV(0x801437DCu, 0x80143880u, 0);
    R(3) = (R(31) + 5481);
    GM_CALLV(0x801437E4u, 0x80143880u, 0);
    R(3) = (R(31) + 7636);
    GM_CALLV(0x801437ECu, 0x80052ED0u, 0);
    R(3) = (R(31) + 10890);
    GM_CALLV(0x801437F4u, 0x8012CAD0u, 0);
    R(3) = (R(31) + 10886);
    GM_CALLV(0x801437FCu, 0x8012CAD0u, 0);
    R(3) = (R(31) + 6088);
    GM_CALLV(0x80143804u, 0x80052ED0u, 0);
    R(3) = (R(31) + 10184);
    GM_CALLV(0x8014380Cu, 0x80052ED0u, 0);
    R(3) = (R(31) + 10894);
    GM_CALLV(0x80143814u, 0x8012CAD0u, 0);
    R(3) = (R(31) + 5432);
    GM_CALLV(0x8014381Cu, 0x80052ED0u, 0);
    R(3) = (R(31) + 10896);
    GM_CALLV(0x80143824u, 0x8012CAD0u, 0);
    R(3) = (R(31) + 10898);
    GM_CALLV(0x8014382Cu, 0x8012CAD0u, 0);
    R(3) = (R(31) + 10236);
    GM_CALLV(0x80143834u, 0x80052ED0u, 0);
    R(3) = (R(31) + 8304);
    GM_CALLV(0x8014383Cu, 0x80052ED0u, 0);
    R(3) = (R(31) + 7656);
    GM_CALLV(0x80143844u, 0x80052ED0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 10888));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143868; }
    R(3) = (R(31) + 10888);
    GM_CALLV(0x80143858u, 0x8012CAD0u, 0);
    R(0) = (int16_t)R(3);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143868; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80143868u, 0x8005E790u, 0);
L_80143868:;
    R(0) = lr;
}

/* dAcPy_c::checkBgCrossSub - Extra bg checks (vtable checkBgCrossSub): pole and vine/fence collision, fence roll state
 * (fn_80143A90, 412 bytes) */
static void py_checkBgCrossSub_43a90(GM_CTX) {
    GM_FN(0x80143A90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 492);
    R(4) = (R(31) + 5356);
    GM_CALLV(0x80143AB0u, 0x80072180u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143AC4; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x800u;
    st32(base, (R(31) + 4312), R(0));
L_80143AC4:;
    R(3) = (R(31) + 492);
    R(4) = (R(31) + 5356);
    GM_CALLV(0x80143AD0u, 0x80071DC0u, 0);
    R(0) = R(3) & 0xFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143B08; }
    R(0) = R(3) & 0xCu;
    CR0(ctx, R(0));
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x2000u;
    st32(base, (R(31) + 4312), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143AF4; }
    R(0) = R(0) | 0x8000u;
    st32(base, (R(31) + 4312), R(0));
L_80143AF4:;
    R(0) = R(3) & 0x3u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143B08; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x4000u;
    st32(base, (R(31) + 4312), R(0));
L_80143B08:;
    R(0) = R(3) & 0x30u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143B1C; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x10000u;
    st32(base, (R(31) + 4312), R(0));
L_80143B1C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80143B24u, 0x801337E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143B3C; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x180000u;
    st32(base, (R(31) + 4312), R(0));
    goto L_80143C18;
L_80143B3C:;
    R(4) = ld32(base, (R(31) + 5356));
    R(0) = (0 + 0x43300000u);
    R(3) = ld32(base, (R(31) + 5360));
    st32(base, (f + 12), R(3));
    { uint32_t ea_ = (R(2) + -22752); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 8), R(4));
    { uint32_t ea_ = (R(2) + -22720); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(31) + 5364));
    R(4) = ld32(base, (R(31) + 5368));
    st32(base, (f + 20), R(4));
    st32(base, (f + 16), R(3));
    R(3) = ld32(base, (R(31) + 4288));
    st32(base, (f + 24), R(0));
    R(0) = R(3) ^ 0x80000000u;
    st32(base, (f + 28), R(0));
    { uint32_t ea_ = (f + 24); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 32); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 36));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_80143B9C; }
    st32(base, (f + 20), R(0));
L_80143B9C:;
    R(3) = (R(31) + 492);
    R(4) = (f + 8);
    GM_CALLV(0x80143BA8u, 0x80071DC0u, 0);
    R(4) = R(3) & 0x1u;
    CR0(ctx, R(4));
    if ((!CR_BIT(ctx, 2))) { goto L_80143BB8; }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143BC4; }
L_80143BB8:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x20000u;
    st32(base, (R(31) + 4312), R(0));
L_80143BC4:;
    R(5) = R(3) & 0x4u;
    CR0(ctx, R(5));
    if ((!CR_BIT(ctx, 2))) { goto L_80143BD4; }
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143BE0; }
L_80143BD4:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x20000u;
    st32(base, (R(31) + 4312), R(0));
L_80143BE0:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143BF0; }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143BFC; }
L_80143BF0:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x80000u;
    st32(base, (R(31) + 4312), R(0));
L_80143BFC:;
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143C0C; }
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143C18; }
L_80143C0C:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) | 0x100000u;
    st32(base, (R(31) + 4312), R(0));
L_80143C18:;
    R(0) = lr;
}

/* dAcPy_c::postBgCross - After bg check: base postBgCross, ride-collider links, landing resets (counts, jump info, propeller), clear demo
 * (fn_80143C30, 1024 bytes) */
static void py_postBgCross_43c30(GM_CTX) {
    GM_FN(0x80143C30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80143C48u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143C5C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x80143C5Cu, 0x80056CB0u, 0);
L_80143C5C:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x8000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143D30; }
    R(0) = R(3) & 0x40000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143D30; }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143C90; }
    R(0) = (0 + 10);
    st16(base, (R(31) + 10894), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x80143C8Cu, 0x80056CB0u, 0);
    goto L_80143D30;
L_80143C90:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 193);
    GM_CALLV(0x80143C9Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143CB8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 195);
    GM_CALLV(0x80143CB0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143D30; }
L_80143CB8:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80143D30; }
    R(0) = (int16_t)ld16(base, (R(31) + 10894));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143D30; }
    R(0) = ld32(base, (R(31) + 4308));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 4408); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 60);
    R(0) = R(0) | 0x20000u;
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = R(0) | 0x1u;
    st32(base, (R(31) + 4308), R(0));
    GM_CALLV(0x80143CF8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143D0C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) | 0x800000u;
    st32(base, (R(31) + 4308), R(0));
L_80143D0C:;
    R(4) = ld32(base, (R(31) + 4308));
    R(0) = (0 + 0);
    st32(base, (R(31) + 4416), R(0));
    R(3) = (R(31) + 732);
    R(4) = R(4) & 0xFFFFBFFFu;
    R(4) = R(4) & 0xFFFEFFFFu;
    st32(base, (R(31) + 4308), R(4));
    st32(base, (R(31) + 580), R(0));
    GM_CALLV(0x80143D30u, 0x800D9AC0u, 0);
L_80143D30:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x8000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143D78; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 60);
    GM_CALLV(0x80143D48u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143D78; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80143D78; }
    R(0) = ld32(base, (R(31) + 4308));
    { uint32_t ea_ = (R(31) + 4420); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(0) | 0x1u;
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = R(0) & 0xC7FFFFFFu;
    st32(base, (R(31) + 4308), R(0));
L_80143D78:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80143D80u, 0x80054F80u, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x20000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 26);
    GM_CALLV(0x80143D98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 27);
    GM_CALLV(0x80143DACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143DD0; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_80143DE8; }
L_80143DD0:;
    R(0) = R(3) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143DFC; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80143DFC; }
L_80143DE8:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 5316); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 5324); stfs(base, ea_, ctx->f[0].d); }
L_80143DFC:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(0) = R(3) & 0x800000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(4) = R(3) & 0x80u;
    CR0(ctx, R(4));
    if ((!CR_BIT(ctx, 2))) { goto L_80143E20; }
    R(0) = R(3) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143E88; }
L_80143E20:;
    R(3) = ld32(base, (R(31) + 588));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143E88; }
    R(3) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80143E4C; }
    ctx->f[1].u = ctx->f[0].u;
L_80143E4C:;
    { uint32_t ea_ = (R(2) + -22716); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80143E5C; }
    ctx->f[1].u = ctx->f[0].u;
L_80143E5C:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143E78; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80143E88; }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    goto L_80143E88;
L_80143E78:;
    { uint32_t ea_ = (R(31) + 268); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80143E88; }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
L_80143E88:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143EB8; }
    R(0) = R(3) & 0x20000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80143EAC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 194);
    GM_CALLV(0x80143EA8u, 0x80056C70u, 0);
    goto L_80143EB8;
L_80143EAC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 194);
    GM_CALLV(0x80143EB8u, 0x80056CB0u, 0);
L_80143EB8:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143F3C; }
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143F3C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 51);
    GM_CALLV(0x80143ED8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143EEC; }
    R(0) = ld32(base, (R(31) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80143F3C; }
L_80143EEC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80143EF8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143F3C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80143F0Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143F3C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80143F20u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143F3C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 75);
    GM_CALLV(0x80143F34u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80143F50; }
L_80143F3C:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x40000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143F50; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80143F50u, 0x800581A0u, 0);
L_80143F50:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 75);
    GM_CALLV(0x80143F70u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 51);
    GM_CALLV(0x80143F84u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 52);
    GM_CALLV(0x80143F98u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 53);
    GM_CALLV(0x80143FACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 55);
    GM_CALLV(0x80143FC0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80143FDC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 54);
    GM_CALLV(0x80143FD4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014401C; }
L_80143FDC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80143FE4u, 0x800533E0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1036));
    ctx->ctr = R(12);
    GM_CALLV(0x80143FFCu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80144004u, 0x8013C380u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80144010u, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x8014401Cu, 0x8005E460u, 0);
L_8014401C:;
    R(0) = lr;
}

/* dAcPy_c::clearJumpActionInfo - On landing: clears jump flags, flags head-bump unless goal pole/special, resets scroll mode and miss spin
 * (fn_80144030, 204 bytes) */
static void py_clearJumpActionInfo_44030(GM_CTX) {
    GM_FN(0x80144030); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 167);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8014404Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 14);
    GM_CALLV(0x80144058u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 77);
    GM_CALLV(0x80144064u, 0x80056CB0u, 0);
    R(3) = ld32(base, (R(31) + 580));
    R(4) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801440A8; }
    R(3) = ld32(base, (R(3) + 0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801440A8; }
    R(0) = ld16(base, (R(3) + 8));
    cr_cmp_u(ctx, 0, R(0), 0x97u);
    if ((!CR_BIT(ctx, 2))) { goto L_80144090; }
    R(4) = (0 + 1);
L_80144090:;
    R(3) = ld32(base, (R(3) + 288));
    R(0) = R(3) & 0x10u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801440A4; }
    R(0) = R(3) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801440A8; }
L_801440A4:;
    R(4) = (0 + 1);
L_801440A8:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801440BC; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 183);
    GM_CALLV(0x801440BCu, 0x80056C70u, 0);
L_801440BC:;
    R(0) = ld8(base, (R(31) + 5436));
    R(0) = (int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_801440D4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_801440E0; }
L_801440D4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x801440E0u, 0x80147250u, 0);
L_801440E0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801440E8u, 0x801299B0u, 0);
    R(0) = lr;
}

/* dAcPy_c::~dAcPy_c - Destructor (vtable dtor slot): unregisters from daPyMng, cleans up all effects and model manager, base dtor
 * (RealAcPyDtor, 956 bytes) */
static void py_dAcPy_c_446e0(GM_CTX) {
    GM_FN(0x801446E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80144A7C; }
    R(5) = (0 + 0x80320000u);
    R(4) = (0 + 0);
    R(5) = (R(5) + 21536);
    st32(base, (R(3) + 96), R(5));
    R(3) = ld8(base, (R(3) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80144724u, 0x8005F8C0u, 0);
    { uint32_t a_ = R(30); R(0) = a_ + 0x2BA8u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014475C; }
    { uint32_t a_ = R(0); R(29) = a_ + 0x14u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014475C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144748u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014475C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014475Cu, 0x802D7B20u, 0);
L_8014475C:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x2A94u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80144770; }
    if ((CR_BIT(ctx, 2))) { goto L_80144770; }
    R(4) = (0 + 0);
    GM_CALLV(0x80144770u, 0x802D7B20u, 0);
L_80144770:;
    R(3) = (R(30) + 10848);
    R(4) = (0 + -1);
    GM_CALLV(0x8014477Cu, 0x800D6E00u, 0);
    { uint32_t a_ = R(30); R(29) = a_ + 0x292Cu; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_801447B0; }
    if ((CR_BIT(ctx, 2))) { goto L_801447B0; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x8014479Cu, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801447B0; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801447B0u, 0x802D7B20u, 0);
L_801447B0:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x2804u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_801447E4; }
    if ((CR_BIT(ctx, 2))) { goto L_801447E4; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x801447D0u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801447E4; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801447E4u, 0x802D7B20u, 0);
L_801447E4:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x264Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_801447F8; }
    if ((CR_BIT(ctx, 2))) { goto L_801447F8; }
    R(4) = (0 + 0);
    GM_CALLV(0x801447F8u, 0x802D7B20u, 0);
L_801447F8:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x2538u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_8014480C; }
    if ((CR_BIT(ctx, 2))) { goto L_8014480C; }
    R(4) = (0 + 0);
    GM_CALLV(0x8014480Cu, 0x802D7B20u, 0);
L_8014480C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x23ECu; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014483C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144828u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014483C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014483Cu, 0x802D7B20u, 0);
L_8014483C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x22C4u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014486C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144858u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014486C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014486Cu, 0x802D7B20u, 0);
L_8014486C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x219Cu; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014489C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144888u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014489C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014489Cu, 0x802D7B20u, 0);
L_8014489C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x2074u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_801448CC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x801448B8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801448CC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801448CCu, 0x802D7B20u, 0);
L_801448CC:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1F20u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_801448FC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x801448E8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801448FC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801448FCu, 0x802D7B20u, 0);
L_801448FC:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1DF8u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014492C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144918u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014492C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014492Cu, 0x802D7B20u, 0);
L_8014492C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1CA0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014495C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144948u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014495C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014495Cu, 0x802D7B20u, 0);
L_8014495C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1B50u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_8014498C; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144978u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014498C; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x8014498Cu, 0x802D7B20u, 0);
L_8014498C:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1A28u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_801449BC; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x801449A8u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801449BC; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801449BCu, 0x802D7B20u, 0);
L_801449BC:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x18FCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_801449D0; }
    if ((CR_BIT(ctx, 2))) { goto L_801449D0; }
    R(4) = (0 + 0);
    GM_CALLV(0x801449D0u, 0x802D7B20u, 0);
L_801449D0:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x17D4u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80144A00; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x801449ECu, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80144A00; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80144A00u, 0x802D7B20u, 0);
L_80144A00:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1698u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80144A30; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144A1Cu, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80144A30; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80144A30u, 0x802D7B20u, 0);
L_80144A30:;
    { uint32_t a_ = R(30); R(29) = a_ + 0x1570u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if ((CR_BIT(ctx, 2))) { goto L_80144A60; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(29) |R(29);
    R(4) = (R(4) + -26280);
    st32(base, (R(29) + 0), R(4));
    GM_CALLV(0x80144A4Cu, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80144A60; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80144A60u, 0x802D7B20u, 0);
L_80144A60:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80144A6Cu, 0x800467C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80144A7C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80144A7Cu, 0x80162920u, 0);
L_80144A7C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}

/* dAcPy_c::postExecute - postExecute: eases the camera-follow point toward the player (rider uses carrier x), scroll mode 5, base
 * (fn_801450A0, 336 bytes) */
static void py_postExecute_450a0(GM_CTX) {
    GM_FN(0x801450A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_801451C8; }
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x801450E4u, 0x8013AAA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801450F4; }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
L_801450F4:;
    R(0) = ld8(base, (R(29) + 5436));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_801451C8; }
    R(0) = ld32(base, (R(29) + 5432));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014515C; }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 5420);
    { uint32_t ea_ = (R(2) + -22788); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    GM_CALLV(0x80145120u, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014512C; }
    R(31) = (0 + 1);
L_8014512C:;
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 5424);
    { uint32_t ea_ = (R(2) + -22788); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8014513Cu, 0x8015F470u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145148; }
    R(31) = (0 + 1);
L_80145148:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014518C; }
    R(0) = (0 + 0);
    st32(base, (R(29) + 5432), R(0));
    goto L_8014518C;
L_8014515C:;
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 5420);
    { uint32_t ea_ = (R(2) + -22208); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22224); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22816); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x80145174u, 0x8015F140u, 0);
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 5424);
    { uint32_t ea_ = (R(2) + -22208); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22224); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22816); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x8014518Cu, 0x8015F140u, 0);
L_8014518C:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 92);
    GM_CALLV(0x80145198u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801451B0; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 5);
    GM_CALLV(0x801451ACu, 0x80147250u, 0);
    goto L_801451C8;
L_801451B0:;
    R(0) = ld8(base, (R(29) + 5436));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_801451C8; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x801451C8u, 0x80147250u, 0);
L_801451C8:;
    R(3) = R(29) |R(29);
    R(4) = R(30) |R(30);
    GM_CALLV(0x801451D4u, 0x80046FC0u, 0);
    R(0) = lr;
}

/* dAcPy_c::selectAction - Per-frame action triggers: spin request, bubble on A, quakes, Yoshi, vine/hang/pole/cliff/wall/swim/fire/rope
 * (fn_801451F0, 584 bytes) */
static void py_selectAction_451f0(GM_CTX) {
    GM_FN(0x801451F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 11);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80145210u, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_8014524C; }
    R(3) = ld32(base, (R(30) + 10876));
    { uint32_t a_ = R(3); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    st32(base, (R(30) + 10876), R(0));
    if ((CR_BIT(ctx, 0))) { goto L_80145254; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 11);
    GM_CALLV(0x80145248u, 0x80056C70u, 0);
    goto L_80145254;
L_8014524C:;
    R(0) = (0 + 0);
    st32(base, (R(30) + 10876), R(0));
L_80145254:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 7);
    GM_CALLV(0x80145260u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145278; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80145270u, 0x80147040u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
L_80145278:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80145280u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 83);
    GM_CALLV(0x80145294u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801452A0; }
    goto L_80145420;
L_801452A0:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x801452A8u, 0x80138F40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 139);
    GM_CALLV(0x801452BCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801452E4; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 139);
    GM_CALLV(0x801452D0u, 0x80056CB0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 60);
    R(5) = (0 + 0);
    GM_CALLV(0x801452E0u, 0x80137550u, 0);
    goto L_80145420;
L_801452E4:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 140);
    GM_CALLV(0x801452F0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014532C; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 140);
    GM_CALLV(0x80145304u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(30) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80145420; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(2) + -22804); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1028));
    ctx->ctr = R(12);
    GM_CALLV(0x80145328u, ctx->ctr, 0);
    goto L_80145420;
L_8014532C:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 75);
    GM_CALLV(0x80145338u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145394; }
    R(12) = ld32(base, (R(30) + 5220));
    R(3) = (R(30) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80145354u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(31) = (0 + 0x80370000u);
    R(4) = (R(31) + 25264);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8014536Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145394; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 25264);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80145390u, ctx->ctr, 0);
    goto L_80145420;
L_80145394:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x8014539Cu, 0x80132440u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453ACu, 0x80133B60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453BCu, 0x801341B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453CCu, 0x80134BC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453DCu, 0x801285D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453ECu, 0x80147040u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x801453FCu, 0x8012FA00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8014540Cu, 0x8013BA80u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145420; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8014541Cu, 0x80136000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
L_80145420:;
    R(0) = lr;
}

/* dAcPy_c::executeLastPlayer - Late update: Yoshi/head-jump/Jr crown positions, calcModel, eat reaction and collider entry
 * (fn_80145440, 216 bytes) */
static void py_executeLastPlayer_45440(GM_CTX) {
    GM_FN(0x80145440); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 1);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8014545Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145504; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014546Cu, 0x80054280u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 75);
    GM_CALLV(0x80145478u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145488; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80145488u, 0x8013AAF0u, 0);
L_80145488:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 22);
    GM_CALLV(0x80145494u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801454A4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801454A4u, 0x80049D70u, 0);
L_801454A4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 79);
    GM_CALLV(0x801454B0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801454C0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801454C0u, 0x8013B6C0u, 0);
L_801454C0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801454C8u, 0x80145650u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 119);
    GM_CALLV(0x801454D4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145504; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801454E4u, 0x8013B480u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801454ECu, 0x800537B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 119);
    GM_CALLV(0x801454F8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 120);
    GM_CALLV(0x80145504u, 0x80056CB0u, 0);
L_80145504:;
    R(0) = lr;
}

/* dAcPy_c::executeLastAll - Final update: spin lift-up/spin action, carried player hand pos and model, head attention, spin effects
 * (fn_80145520, 304 bytes) */
static void py_executeLastAll_45520(GM_CTX) {
    GM_FN(0x80145520); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 1);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8014553Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014563C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014554Cu, 0x8012E1F0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80145554u, 0x80147100u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 138);
    GM_CALLV(0x80145560u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 69);
    GM_CALLV(0x8014556Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801455F8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014557Cu, 0x8013ABA0u, 0);
    R(5) = (int16_t)ld16(base, (R(31) + 256));
    R(3) = R(31) |R(31);
    R(4) = (int16_t)ld16(base, (R(31) + 258));
    R(0) = (int16_t)ld16(base, (R(31) + 260));
    st16(base, (f + 16), R(5));
    st16(base, (f + 18), R(4));
    st16(base, (f + 20), R(0));
    GM_CALLV(0x8014559Cu, 0x80129910u, 0);
    R(0) = (int16_t)ld16(base, (f + 18));
    R(4) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(0) + R(3);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 24);
    st16(base, (f + 18), R(0));
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x801455CCu, 0x801459B0u, 0);
    R(6) = (int16_t)ld16(base, (f + 16));
    R(3) = (R(31) + 10848);
    R(7) = (int16_t)ld16(base, (f + 18));
    R(4) = (f + 36);
    R(0) = (int16_t)ld16(base, (f + 20));
    R(5) = (f + 8);
    st16(base, (f + 8), R(6));
    R(6) = (f + 24);
    st16(base, (f + 10), R(7));
    st16(base, (f + 12), R(0));
    GM_CALLV(0x801455F8u, 0x800D6F40u, 0);
L_801455F8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 288));
    ctx->ctr = R(12);
    GM_CALLV(0x8014560Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014561C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014561Cu, 0x800583A0u, 0);
L_8014561C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80145628u, 0x80128FC0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80145634u, 0x80129220u, 0);
    R(3) = (R(31) + 10848);
    GM_CALLV(0x8014563Cu, 0x800D7000u, 0);
L_8014563C:;
    R(0) = lr;
}

/* dAcPy_c::calcModel - Computes the model matrix: on Yoshi's saddle joint, on Jr's clown car, or pos/angle/scale with offsets
 * (fn_80145650, 816 bytes) */
static void py_calcModel_45650(GM_CTX) {
    GM_FN(0x80145650); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    R(4) = ld32(base, (R(31) + 5452));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 56));
    ctx->ctr = R(12);
    GM_CALLV(0x8014568Cu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801456AC; }
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) | 0x400u;
    st32(base, (R(3) + 380), R(0));
    goto L_801456BC;
L_801456AC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) & 0xFFFFFBFFu;
    st32(base, (R(3) + 380), R(0));
L_801456BC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801456C4u, 0x80139950u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145894; }
    GM_CALLV(0x801456D0u, 0x80056E30u, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (f + 368);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x801456E8u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 5332));
    R(30) = (0 + 0x80370000u);
    R(29) = ld32(base, (R(31) + 4240));
    R(3) = (R(30) + 3488);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x80145700u, 0x8005DC20u, 0);
    R(0) = R(3) & 0xFFu;
    R(30) = (R(30) + 3488);
    R(0) = ((int32_t)R(0) * 68);
    R(4) = (f + 32);
    R(3) = R(30) |R(30);
    R(5) = R(29) & 0xFFu;
    R(9) = R(30) + R(0);
    R(8) = ld32(base, (R(9) + 2200));
    R(7) = ld32(base, (R(9) + 2204));
    R(6) = ld32(base, (R(9) + 2208));
    R(0) = ld32(base, (R(9) + 2212));
    st32(base, (f + 32), R(8));
    st32(base, (f + 36), R(7));
    st32(base, (f + 40), R(6));
    st32(base, (f + 44), R(0));
    GM_CALLV(0x80145740u, 0x8005DC40u, 0);
    R(0) = ld32(base, (R(31) + 5332));
    ctx->f[31].u = ctx->f[1].u;
    R(29) = ld32(base, (R(31) + 4240));
    R(3) = R(30) |R(30);
    R(4) = R(0) & 0xFFu;
    GM_CALLV(0x80145758u, 0x8005DC20u, 0);
    R(0) = R(3) & 0xFFu;
    R(3) = R(30) |R(30);
    R(0) = ((int32_t)R(0) * 68);
    R(4) = (f + 48);
    R(5) = R(29) & 0xFFu;
    R(9) = R(30) + R(0);
    R(8) = ld32(base, (R(9) + 2184));
    R(7) = ld32(base, (R(9) + 2188));
    R(6) = ld32(base, (R(9) + 2192));
    R(0) = ld32(base, (R(9) + 2196));
    st32(base, (f + 48), R(8));
    st32(base, (f + 52), R(7));
    st32(base, (f + 56), R(6));
    st32(base, (f + 60), R(0));
    GM_CALLV(0x80145794u, 0x8005DC40u, 0);
    ctx->f[2].u = ctx->f[31].u;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (f + 320);
    GM_CALLV(0x801457A4u, 0x801C0BD0u, 0);
    R(3) = (f + 368);
    R(4) = (f + 320);
    R(5) = R(3) |R(3);
    GM_CALLV(0x801457B4u, 0x801C0540u, 0);
    R(0) = (0 + -22755);
    st16(base, (f + 12), R(0));
    R(3) = (f + 368);
    R(4) = (f + 12);
    GM_CALLV(0x801457C8u, 0x8016EEF0u, 0);
    R(0) = (0 + -16384);
    st16(base, (f + 8), R(0));
    R(3) = (f + 368);
    R(4) = (f + 8);
    GM_CALLV(0x801457DCu, 0x8016EDD0u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 272);
    { uint32_t ea_ = (R(2) + -22204); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    GM_CALLV(0x801457F0u, 0x801C0BD0u, 0);
    R(3) = (f + 368);
    R(4) = (f + 272);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80145800u, 0x801C0540u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 100);
    GM_CALLV(0x8014580Cu, 0x800541C0u, 0);
    { uint32_t ea_ = (f + 100); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 224);
    { uint32_t ea_ = (f + 104); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 108); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x80145820u, 0x801C0C60u, 0);
    R(3) = (f + 368);
    R(4) = (f + 224);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80145830u, 0x801C0540u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 176);
    { uint32_t ea_ = (R(2) + -22200); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[1].u;
    GM_CALLV(0x80145844u, 0x801C0BD0u, 0);
    R(3) = (f + 368);
    R(4) = (f + 176);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80145854u, 0x801C0540u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 88);
    GM_CALLV(0x80145860u, 0x80145980u, 0);
    { uint32_t ea_ = (f + 88); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 128);
    { uint32_t ea_ = (f + 92); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 96); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    GM_CALLV(0x80145874u, 0x801C0C60u, 0);
    R(3) = (f + 368);
    R(4) = (f + 128);
    R(5) = R(3) |R(3);
    GM_CALLV(0x80145884u, 0x801C0540u, 0);
    R(3) = (R(31) + 10848);
    R(4) = (f + 368);
    GM_CALLV(0x80145890u, 0x800D6EB0u, 0);
    goto L_8014595C;
L_80145894:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 79);
    GM_CALLV(0x801458A0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801458B8; }
    R(3) = (R(31) + 10848);
    R(4) = (R(31) + 10136);
    GM_CALLV(0x801458B4u, 0x800D6EB0u, 0);
    goto L_8014595C;
L_801458B8:;
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 10864); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 10868); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 10860); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (f + 120); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(29) = (int16_t)ld16(base, (R(31) + 260));
    { uint32_t ea_ = (f + 116); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 112); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x801458F4u, 0x80129910u, 0);
    R(5) = (int16_t)ld16(base, (R(31) + 258));
    R(4) = R(31) |R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 256));
    R(5) = R(5) + R(3);
    { uint32_t ea_ = (f + 120); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 64);
    { uint32_t ea_ = (f + 112); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    st16(base, (f + 24), R(0));
    st16(base, (f + 26), R(5));
    st16(base, (f + 28), R(29));
    { uint32_t ea_ = (f + 76); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 80); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 84); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80145930u, 0x801459B0u, 0);
    R(6) = (int16_t)ld16(base, (f + 24));
    R(0) = (int16_t)R(29);
    R(7) = (int16_t)ld16(base, (f + 26));
    R(3) = (R(31) + 10848);
    st16(base, (f + 16), R(6));
    R(4) = (f + 76);
    R(5) = (f + 16);
    R(6) = (f + 64);
    st16(base, (f + 18), R(7));
    st16(base, (f + 20), R(0));
    GM_CALLV(0x8014595Cu, 0x800D6F40u, 0);
L_8014595C:;
    R(0) = lr;
}

/* dAcPy_c::getModelScale - Model scale = base scale times the squish (reduction) scale per axis
 * (fn_801459B0, 168 bytes) */
static void py_getModelScale_459b0(GM_CTX) {
    GM_FN(0x801459B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = (f + 68);
    GM_CALLV(0x801459D4u, 0x80145980u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 56);
    GM_CALLV(0x801459E0u, 0x800541C0u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 44);
    GM_CALLV(0x801459ECu, 0x80145980u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 32);
    GM_CALLV(0x801459F8u, 0x800541C0u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 20);
    GM_CALLV(0x80145A04u, 0x80145980u, 0);
    R(4) = R(31) |R(31);
    R(3) = (f + 8);
    GM_CALLV(0x80145A10u, 0x800541C0u, 0);
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 48); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (f + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[4].d); }
    R(0) = lr;
}

/* dAcPy_c::calcStarTimer - Star power: sparkle effect, ending sounds at 120, stops star BGM under 60, clears star count when over
 * (fn_80145CC0, 300 bytes) */
static void py_calcStarTimer_45cc0(GM_CTX) {
    GM_FN(0x80145CC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 76));
    ctx->ctr = R(12);
    GM_CALLV(0x80145CE8u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145DC4; }
    R(5) = ld32(base, (R(31) + 10852));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 5444); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 187);
    { uint32_t ea_ = (R(5) + 324); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(5) + 328); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(5) + 332); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80145D20u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145D5C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 94);
    GM_CALLV(0x80145D34u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145D5C; }
    R(0) = ld32(base, (R(31) + 4208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
    if ((!CR_BIT(ctx, 1))) { goto L_80145D5C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 72));
    ctx->ctr = R(12);
    GM_CALLV(0x80145D5Cu, ctx->ctr, 0);
L_80145D5C:;
    R(0) = ld32(base, (R(31) + 4208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if ((!CR_BIT(ctx, 0))) { goto L_80145D7C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 68));
    ctx->ctr = R(12);
    GM_CALLV(0x80145D7Cu, ctx->ctr, 0);
L_80145D7C:;
    R(3) = ld32(base, (R(31) + 4208));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 120);
    if ((!CR_BIT(ctx, 2))) { goto L_80145DB0; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 4208), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 173);
    R(5) = (0 + 0);
    GM_CALLV(0x80145DA0u, 0x80057E70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 174);
    R(5) = (0 + 0);
    GM_CALLV(0x80145DB0u, 0x80057E70u, 0);
L_80145DB0:;
    R(0) = ld32(base, (R(31) + 4208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 60);
    if ((!CR_BIT(ctx, 0))) { goto L_80145DD8; }
    GM_CALLV(0x80145DC0u, 0x80060750u, 0);
    goto L_80145DD8;
L_80145DC4:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 996));
    ctx->ctr = R(12);
    GM_CALLV(0x80145DD8u, ctx->ctr, 0);
L_80145DD8:;
    R(0) = lr;
}

/* dAcPy_c::fn_80145fd0 - Plays the jump sound by power-up size and combo count (or the high-jump sound when A held)
 * (fn_80145E90, 460 bytes) */
static void py_fn_80145fd0_45e90(GM_CTX) {
    GM_FN(0x80145E90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80370000u);
    R(31) = (R(31) + 23584);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(0) = ld8(base, (R(13) + -21356));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80145EE8; }
    R(6) = (R(31) + 3696);
    R(8) = (0 + 241);
    R(7) = (0 + 265);
    R(5) = (0 + 268);
    R(0) = (0 + 1);
    st32(base, (R(31) + 3696), R(8));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st8(base, (R(13) + -21356), R(0));
L_80145EE8:;
    R(0) = ld8(base, (R(13) + -21355));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80145F18; }
    R(6) = (R(31) + 3708);
    R(8) = (0 + 242);
    R(7) = (0 + 266);
    R(5) = (0 + 269);
    R(0) = (0 + 1);
    st32(base, (R(31) + 3708), R(8));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st8(base, (R(13) + -21355), R(0));
L_80145F18:;
    R(0) = ld8(base, (R(13) + -21354));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80145F48; }
    R(6) = (R(31) + 3720);
    R(8) = (0 + 243);
    R(7) = (0 + 267);
    R(5) = (0 + 270);
    R(0) = (0 + 1);
    st32(base, (R(31) + 3720), R(8));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st8(base, (R(13) + -21354), R(0));
L_80145F48:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80145F64; }
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80145F58u, 0x8005E740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80145F64; }
    R(30) = (0 + 0);
L_80145F64:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80145F78; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80145FF0; }
    goto L_80146040;
L_80145F78:;
    R(0) = ld32(base, (R(29) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80145F90; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80145FB0; }
    goto L_80145FD0;
L_80145F90:;
    R(0) = ld32(base, (R(29) + 5476));
    R(4) = (R(31) + 3708);
    R(3) = R(29) |R(29);
    R(5) = (0 + 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x80145FACu, 0x80057E70u, 0);
    goto L_80146040;
L_80145FB0:;
    R(0) = ld32(base, (R(29) + 5476));
    R(4) = (R(31) + 3720);
    R(3) = R(29) |R(29);
    R(5) = (0 + 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x80145FCCu, 0x80057E70u, 0);
    goto L_80146040;
L_80145FD0:;
    R(0) = ld32(base, (R(29) + 5476));
    R(4) = (R(31) + 3696);
    R(3) = R(29) |R(29);
    R(5) = (0 + 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x80145FECu, 0x80057E70u, 0);
    goto L_80146040;
L_80145FF0:;
    R(0) = ld32(base, (R(29) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146008; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) { goto L_8014601C; }
    goto L_80146030;
L_80146008:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 246);
    R(5) = (0 + 0);
    GM_CALLV(0x80146018u, 0x80057E70u, 0);
    goto L_80146040;
L_8014601C:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 245);
    R(5) = (0 + 0);
    GM_CALLV(0x8014602Cu, 0x80057E70u, 0);
    goto L_80146040;
L_80146030:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 244);
    R(5) = (0 + 0);
    GM_CALLV(0x80146040u, 0x80057E70u, 0);
L_80146040:;
    R(0) = lr;
}

/* dAcPy_c::setDamage2 - Applies damage: lava/poison/squish deaths, shock, freeze, knockback, or power-down with invulnerability
 * (fn_801462A0, 728 bytes) */
static void py_setDamage2_462a0(GM_CTX) {
    GM_FN(0x801462A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80370000u);
    R(31) = (R(31) + 23584);
    R(30) = R(5) |R(5);
    R(29) = R(4) |R(4);
    R(4) = (0 + 4);
    R(28) = R(3) |R(3);
    GM_CALLV(0x801462D8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80146308; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 6);
    GM_CALLV(0x801462ECu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80146308; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 83);
    GM_CALLV(0x80146300u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146310; }
L_80146308:;
    R(3) = (0 + 0);
    goto L_80146558;
L_80146310:;
    R(3) = R(28) |R(28);
    GM_CALLV(0x80146318u, 0x8012E5A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014637C; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 60);
    GM_CALLV(0x8014632Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014637C; }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014637C; }
    R(0) = ld32(base, (R(29) + 288));
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8014637C; }
    R(3) = R(28) |R(28);
    R(5) = R(29) |R(29);
    R(4) = (0 + 3);
    GM_CALLV(0x80146358u, 0x80137C10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146374; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 63);
    GM_CALLV(0x8014636Cu, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_80146558;
L_80146374:;
    R(3) = (0 + 0);
    goto L_80146558;
L_8014637C:;
    R(0) = (R(30) + -3);
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    if ((CR_BIT(ctx, 1))) { goto L_80146498; }
    R(3) = (0 + 0x80320000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 21440);
    R(3) = ld32(base, (R(3) + R(0)));
    ctx->ctr = R(3);
    { switch (ctx->ctr) { case 0x801463A0u: goto L_801463A0; case 0x801463B4u: goto L_801463B4; case 0x801463F4u: goto L_801463F4; case 0x80146408u: goto L_80146408; case 0x8014641Cu: goto L_8014641C; case 0x80146430u: goto L_80146430; case 0x8014644Cu: goto L_8014644C; case 0x80146460u: goto L_80146460; case 0x80146478u: goto L_80146478; case 0x80146498u: goto L_80146498; default: rt_fatal("801462A0: jump table target %08X", ctx->ctr); return; } }
L_801463A0:;
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2960);
    R(5) = (0 + 0);
    GM_CALLV(0x801463B0u, 0x8004E290u, 0);
    goto L_80146554;
L_801463B4:;
    R(3) = R(28) |R(28);
    R(4) = (0 + 79);
    GM_CALLV(0x801463C0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801463D4; }
    R(3) = R(28) |R(28);
    GM_CALLV(0x801463D0u, 0x8013B980u, 0);
    goto L_80146554;
L_801463D4:;
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2000);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x801463F0u, ctx->ctr, 0);
    goto L_80146554;
L_801463F4:;
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2572);
    R(5) = (0 + 2);
    GM_CALLV(0x80146404u, 0x8004E290u, 0);
    goto L_80146554;
L_80146408:;
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2572);
    R(5) = (0 + 0);
    GM_CALLV(0x80146418u, 0x8004E290u, 0);
    goto L_80146554;
L_8014641C:;
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2572);
    R(5) = (0 + 3);
    GM_CALLV(0x8014642Cu, 0x8004E290u, 0);
    goto L_80146554;
L_80146430:;
    R(3) = R(28) |R(28);
    R(5) = R(30) |R(30);
    R(4) = (R(31) + 3024);
    GM_CALLV(0x80146440u, 0x8004E290u, 0);
    R(0) = ld32(base, (R(29) + 0));
    st32(base, (R(28) + 4108), R(0));
    goto L_80146554;
L_8014644C:;
    R(3) = R(28) |R(28);
    R(4) = R(30) |R(30);
    R(5) = R(29) |R(29);
    GM_CALLV(0x8014645Cu, 0x80137C10u, 0);
    goto L_80146558;
L_80146460:;
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 264));
    ctx->ctr = R(12);
    GM_CALLV(0x80146474u, ctx->ctr, 0);
    goto L_80146554;
L_80146478:;
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2128);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146494u, ctx->ctr, 0);
    goto L_80146554;
L_80146498:;
    R(0) = ld32(base, (R(28) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801464AC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_801464DC; }
L_801464AC:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 8);
    if ((!CR_BIT(ctx, 2))) { goto L_801464C8; }
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2960);
    R(5) = (0 + 0);
    GM_CALLV(0x801464C4u, 0x8004E290u, 0);
    goto L_80146554;
L_801464C8:;
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2572);
    R(5) = (0 + 0);
    GM_CALLV(0x801464D8u, 0x8004E290u, 0);
    goto L_80146554;
L_801464DC:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_801464F4; }
    R(3) = R(28) |R(28);
    R(4) = (0 + 0);
    GM_CALLV(0x801464F0u, 0x80145AC0u, 0);
    goto L_80146500;
L_801464F4:;
    R(3) = R(28) |R(28);
    R(4) = (0 + 1);
    GM_CALLV(0x80146500u, 0x80145AC0u, 0);
L_80146500:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80146524; }
    R(0) = (0 + 127);
    st32(base, (R(28) + 4212), R(0));
    R(3) = R(28) |R(28);
    R(4) = R(30) |R(30);
    R(5) = R(29) |R(29);
    GM_CALLV(0x80146520u, 0x80137C10u, 0);
    goto L_80146558;
L_80146524:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 15);
    if ((!CR_BIT(ctx, 2))) { goto L_8014654C; }
    R(12) = ld32(base, (R(28) + 96));
    R(3) = R(28) |R(28);
    R(4) = (R(31) + 2128);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146548u, ctx->ctr, 0);
    goto L_80146554;
L_8014654C:;
    R(0) = (0 + 127);
    st32(base, (R(28) + 4212), R(0));
L_80146554:;
    R(3) = (0 + 1);
L_80146558:;
    R(0) = lr;
}

/* dAcPy_c::setCenterOffset - Model height and center offset by power-up and pose; eases the screen-edge padding (8 for mini)
 * (fn_801465D0, 252 bytes) */
static void py_setCenterOffset_465d0(GM_CTX) {
    GM_FN(0x801465D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (0 + 0x802F0000u);
    { uint32_t ea_ = R(6) + 22432; R(4) = ld32(base, ea_); R(6) = ea_; }
    R(5) = (f + 20);
    R(11) = ld32(base, (R(6) + 4));
    R(0) = ld32(base, (R(3) + 4240));
    R(10) = ld32(base, (R(6) + 8));
    R(9) = ld32(base, (R(6) + 12));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(8) = ld32(base, (R(6) + 16));
    R(7) = ld32(base, (R(6) + 20));
    R(6) = ld32(base, (R(6) + 24));
    st32(base, (f + 20), R(4));
    R(4) = ld32(base, (R(3) + 10852));
    st32(base, (f + 24), R(11));
    st32(base, (f + 28), R(10));
    st32(base, (f + 32), R(9));
    st32(base, (f + 36), R(8));
    st32(base, (f + 40), R(7));
    st32(base, (f + 44), R(6));
    { uint32_t ea_ = (R(5) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4144); stfs(base, ea_, ctx->f[1].d); }
    R(4) = ld32(base, (R(4) + 352));
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_8014665C; }
    { uint32_t ea_ = (R(2) + -22208); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_80146684;
L_8014665C:;
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80146678; }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_80146684;
L_80146678:;
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_80146684:;
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 208); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(2) + -22604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 212); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 216); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_801466B0; }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_801466B0:;
    { uint32_t ea_ = (R(2) + -22816); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(3) + 1004);
    GM_CALLV(0x801466BCu, 0x8015F470u, 0);
    R(0) = lr;
}

/* dAcPy_c::setPowerup - Sets a new power-up: model mode, player/speed/gravity data, propeller/penguin setup, mini bg flag, sounds
 * (fn_801467B0, 288 bytes) */
static void py_setPowerup_467b0(GM_CTX) {
    GM_FN(0x801467B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4240));
    st32(base, (R(3) + 5340), R(0));
    st32(base, (R(3) + 4240), R(4));
    R(3) = ld32(base, (R(3) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 48));
    ctx->ctr = R(12);
    GM_CALLV(0x801467E4u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801467ECu, 0x801466D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801467F4u, 0x801465D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801467FCu, 0x80146700u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80146804u, 0x80057650u, 0);
    { uint32_t ea_ = (R(3) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80146814u, 0x80146740u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 173);
    GM_CALLV(0x80146820u, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_80146838; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_80146888; }
    goto L_80146894;
L_80146838:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x8014684Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014687C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014685Cu, 0x80147680u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146874; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80146874u, 0x800B37B0u, 0);
L_80146874:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 10840), R(0));
L_8014687C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80146884u, 0x8013C380u, 0);
    goto L_80146894;
L_80146888:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 173);
    GM_CALLV(0x80146894u, 0x80056C70u, 0);
L_80146894:;
    R(3) = ld8(base, (R(31) + 680));
    R(0) = ld32(base, (R(31) + 4240));
    R(3) = R(3) & 0xF7u;
    CR0(ctx, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    st8(base, (R(31) + 680), R(3));
    if ((!CR_BIT(ctx, 2))) { goto L_801468B4; }
    R(0) = R(3) | 0x8u;
    st8(base, (R(31) + 680), R(0));
L_801468B4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801468BCu, 0x8004D5A0u, 0);
    R(0) = lr;
}

/* dAcPy_c::_setJump - Forced jump: swim speed in water, else Jump/Fall/SpinJump/SitJump/KaniJump with steering and key locks
 * (fn_801469D0, 812 bytes) */
static void py_setJump_469d0(GM_CTX) {
    GM_FN(0x801469D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    ctx->f[30].u = ctx->f[1].u;
    R(31) = (0 + 0x80370000u);
    ctx->f[31].u = ctx->f[2].u;
    R(25) = R(3) |R(3);
    R(26) = R(4) |R(4);
    R(27) = R(5) |R(5);
    R(28) = R(6) |R(6);
    R(31) = (R(31) + 23584);
    GM_CALLV(0x80146A18u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80146A34; }
    R(3) = R(25) |R(25);
    R(4) = (0 + 4);
    GM_CALLV(0x80146A2Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146A3C; }
L_80146A34:;
    R(3) = (0 + 0);
    goto L_80146CD4;
L_80146A3C:;
    R(3) = R(25) |R(25);
    R(4) = (0 + 3);
    GM_CALLV(0x80146A48u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146A6C; }
    R(3) = R(25) |R(25);
    R(4) = (0 + 83);
    GM_CALLV(0x80146A5Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146A6C; }
    R(3) = (0 + 0);
    goto L_80146CD4;
L_80146A6C:;
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1040));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[30].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[31].d);
    ctx->ctr = R(12);
    GM_CALLV(0x80146A8Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146A9C; }
    R(3) = (0 + 1);
    goto L_80146CD4;
L_80146A9C:;
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1036));
    ctx->ctr = R(12);
    GM_CALLV(0x80146AB4u, ctx->ctr, 0);
    R(3) = R(25) |R(25);
    R(4) = (0 + 25);
    GM_CALLV(0x80146AC0u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146AE8; }
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    R(4) = (R(31) + 1872);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146AE4u, ctx->ctr, 0);
    goto L_80146C64;
L_80146AE8:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = (0 + 0);
    { uint32_t ea_ = (R(25) + 268); stfs(base, ea_, ctx->f[31].d); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80146B38; }
    R(3) = R(25) |R(25);
    R(4) = (0 + 128);
    GM_CALLV(0x80146B0Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146B28; }
    R(0) = ld32(base, (R(25) + 4316));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80146B38; }
    R(30) = (0 + 1);
    goto L_80146B38;
L_80146B28:;
    R(0) = ld32(base, (R(25) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80146B38; }
    R(30) = (0 + 0);
L_80146B38:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80146C64; }
    R(3) = R(25) |R(25);
    R(30) = (0 + 0);
    R(29) = (0 + 0);
    R(4) = (0 + 43);
    GM_CALLV(0x80146B54u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146B78; }
    R(3) = R(25) |R(25);
    R(4) = (0 + 10);
    GM_CALLV(0x80146B68u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146B78; }
    R(30) = (0 + 1);
    goto L_80146B90;
L_80146B78:;
    R(3) = R(25) |R(25);
    R(4) = (0 + 15);
    GM_CALLV(0x80146B84u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146B90; }
    R(29) = (0 + 1);
L_80146B90:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80146BBC; }
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    R(4) = (R(31) + 140);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146BB8u, ctx->ctr, 0);
    goto L_80146BF4;
L_80146BBC:;
    R(3) = (0 + 0x80310000u);
    R(0) = (0 + 1);
    R(3) = (R(3) + -30288);
    st32(base, (f + 8), R(3));
    R(3) = R(25) |R(25);
    R(4) = (R(31) + 76);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[30].d); }
    R(5) = (f + 8);
    st32(base, (f + 16), R(28));
    st32(base, (f + 20), R(0));
    R(12) = ld32(base, (R(25) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146BF4u, ctx->ctr, 0);
L_80146BF4:;
    R(3) = R(25) |R(25);
    R(4) = (0 + 171);
    GM_CALLV(0x80146C00u, 0x80056C70u, 0);
    R(3) = R(25) |R(25);
    R(4) = (0 + 136);
    GM_CALLV(0x80146C0Cu, 0x80056C70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146C40; }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 1);
    R(5) = (0 + 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80146C24; }
    R(5) = (0 + 1);
L_80146C24:;
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    R(4) = (R(31) + 1744);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146C3Cu, ctx->ctr, 0);
    goto L_80146C64;
L_80146C40:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80146C64; }
    R(12) = ld32(base, (R(25) + 96));
    R(3) = R(25) |R(25);
    R(4) = (R(31) + 332);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80146C64u, ctx->ctr, 0);
L_80146C64:;
    R(3) = R(25) |R(25);
    R(4) = (0 + 167);
    GM_CALLV(0x80146C70u, 0x80056CB0u, 0);
    R(3) = ld32(base, (R(25) + 4308));
    R(0) = (0 + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    st8(base, (R(25) + 5481), R(0));
    R(0) = R(3) & 0xFFFFFFFEu;
    st32(base, (R(25) + 4308), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80146CA4; }
    R(3) = (R(25) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x80146C98u, 0x8005E3B0u, 0);
    R(3) = R(25) |R(25);
    R(4) = (0 + 167);
    GM_CALLV(0x80146CA4u, 0x80056C70u, 0);
L_80146CA4:;
    cr_cmp_s(ctx, 0, (int32_t)R(27), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80146CBC; }
    R(3) = (R(25) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80146CB8u, 0x8005E3B0u, 0);
    goto L_80146CD0;
L_80146CBC:;
    cr_cmp_s(ctx, 0, (int32_t)R(27), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80146CD0; }
    R(3) = (R(25) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x80146CD0u, 0x8005E3B0u, 0);
L_80146CD0:;
    R(3) = (0 + 1);
L_80146CD4:;
    R(11) = (f + 64);
    R(0) = lr;
}

/* dAcPy_c::setSpinActionReq - Shake detected and spinning allowed: request a spin (ground spin also arms spin lift-up)
 * (fn_80147040, 188 bytes) */
static void py_setSpinActionReq_47040(GM_CTX) {
    GM_FN(0x80147040); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 2);
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80147060u, 0x8005E460u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((!CR_BIT(ctx, 2))) { goto L_80147078; }
    R(3) = (R(31) + 3748);
    R(4) = (0 + 2);
    GM_CALLV(0x80147078u, 0x8005E3B0u, 0);
L_80147078:;
    R(0) = ld32(base, (R(31) + 10184));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801470B4; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8014708Cu, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801470B4; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_801470B4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x801470ACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801470BC; }
L_801470B4:;
    R(3) = (0 + 0);
    goto L_801470E8;
L_801470BC:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801470D8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801470D0u, 0x80141FD0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801470D8u, 0x8012E120u, 0);
L_801470D8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 138);
    GM_CALLV(0x801470E4u, 0x80056C70u, 0);
    R(3) = (0 + 1);
L_801470E8:;
    R(0) = lr;
}

/* dAcPy_c::setSpinAction - Executes a requested spin: SpinJump on ground, propeller flight, else a mid-air half spin
 * (fn_80147100, 324 bytes) */
static void py_setSpinAction_47100(GM_CTX) {
    GM_FN(0x80147100); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80147118u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147184; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x8014712Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147184; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x80147140u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147184; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 8);
    GM_CALLV(0x80147154u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147184; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 135);
    GM_CALLV(0x80147168u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147184; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 138);
    GM_CALLV(0x8014717Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014718C; }
L_80147184:;
    R(3) = (0 + 0);
    goto L_80147230;
L_8014718C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80147194u, 0x80047F10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801471A4; }
    R(3) = (0 + 0);
    goto L_80147230;
L_801471A4:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801471B8; }
    R(3) = (0 + 0);
    goto L_80147230;
L_801471B8:;
    R(0) = (0 + 30);
    st32(base, (R(31) + 10184), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x801471C8u, 0x801299B0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801471D0u, 0x80146FA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014720C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80147224; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25328);
    ctx->ctr = R(12);
    GM_CALLV(0x80147204u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80147230;
L_8014720C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80147214u, 0x8013C280u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80147224; }
    R(3) = (0 + 1);
    goto L_80147230;
L_80147224:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8014722Cu, 0x80129950u, 0);
    R(3) = (0 + 1);
L_80147230:;
    R(0) = lr;
}

/* dAcPy_c::calcInvalidKeyTimer - Counts down the two input-lockout timers (cleared early on landing/falling) and re-enables input
 * (fn_801472F0, 244 bytes) */
static void py_calcInvalidKeyTimer_472f0(GM_CTX) {
    GM_FN(0x801472F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(27) = R(3) |R(3);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(30) = R(27) |R(27);
    R(29) = (R(3) + 10224);
    R(28) = (0 + 0);
    R(31) = (0 + 0);
L_80147324:;
    R(0) = ld32(base, (R(30) + 10224));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801473B0; }
    R(0) = ld32(base, (R(30) + 10216));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80147360; }
    { uint32_t ea_ = (R(27) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((CR_BIT(ctx, 2))) { goto L_80147358; }
    R(0) = ld32(base, (R(27) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80147378; }
L_80147358:;
    st32(base, (R(30) + 10224), R(31));
    goto L_80147378;
L_80147360:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80147378; }
    R(0) = ld32(base, (R(27) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80147378; }
    st32(base, (R(30) + 10224), R(31));
L_80147378:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80147380u, 0x80052ED0u, 0);
    R(0) = ld32(base, (R(30) + 10224));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801473B0; }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801473A4; }
    R(3) = (R(27) + 3748);
    R(4) = (0 + 0);
    GM_CALLV(0x801473A0u, 0x8005E460u, 0);
    goto L_801473B0;
L_801473A4:;
    R(3) = (R(27) + 3748);
    R(4) = (0 + 1);
    GM_CALLV(0x801473B0u, 0x8005E460u, 0);
L_801473B0:;
    R(28) = (R(28) + 1);
    R(29) = (R(29) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
    R(30) = (R(30) + 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80147324; }
    R(11) = (f + 32);
    R(0) = lr;
}

/* dAcPy_c::updateItemGetEffect - Power-up sparkle effects (Wm_mr_itemget01/02) at the body center while the effect timer runs
 * (fn_80147560, 276 bytes) */
static void py_updateItemGetEffect_47560(GM_CTX) {
    GM_FN(0x80147560); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 10236));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80147660; }
    R(4) = R(31) |R(31);
    R(3) = (f + 20);
    GM_CALLV(0x8014758Cu, 0x8006CED0u, 0);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_801475B8; }
    { uint32_t ea_ = (R(2) + -22720); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
L_801475B8:;
    R(12) = ld32(base, (R(31) + 10244));
    R(4) = (0 + 0x80320000u);
    R(3) = (R(31) + 10244);
    R(6) = (f + 20);
    R(12) = ld32(base, (R(12) + 160));
    R(4) = (R(4) + 21504);
    R(8) = (f + 8);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x801475E4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 10240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147660; }
    R(0) = ld32(base, (R(31) + 10236));
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 255);
    if ((!CR_BIT(ctx, 1))) { goto L_80147604; }
    R(0) = (0 + 255);
L_80147604:;
    R(12) = ld32(base, (R(31) + 10244));
    R(3) = (R(31) + 10244);
    R(7) = R(0) & 0xFFu;
    R(4) = (0 + 255);
    R(12) = ld32(base, (R(12) + 88));
    R(5) = (0 + 255);
    R(6) = (0 + 255);
    R(8) = (0 + 3);
    ctx->ctr = R(12);
    GM_CALLV(0x8014762Cu, ctx->ctr, 0);
    R(3) = (R(31) + 10244);
    GM_CALLV(0x80147634u, 0x8016CFD0u, 0);
    R(12) = ld32(base, (R(31) + 10540));
    R(4) = (0 + 0x80320000u);
    R(3) = (R(31) + 10540);
    R(6) = (f + 20);
    R(12) = ld32(base, (R(12) + 160));
    R(4) = (R(4) + 21520);
    R(8) = (f + 8);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80147660u, ctx->ctr, 0);
L_80147660:;
    R(0) = lr;
}

/* dAcPy_c::managePropelFukidashi - Shows/hides the "shake to fly / pick up Toad" hint bubble based on propeller or rescue-Toad proximity
 * (fn_80147820, 608 bytes) */
static void py_managePropelFukidashi_47820(GM_CTX) {
    GM_FN(0x80147820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 10836));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014784C; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 10836), R(0));
L_8014784C:;
    R(4) = ld32(base, (R(3) + 10844));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80147860; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 10844), R(0));
L_80147860:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x80147874u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014798C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(30) = (0 + 0);
    R(12) = ld32(base, (R(12) + 116));
    ctx->ctr = R(12);
    GM_CALLV(0x80147894u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801478E8; }
    R(3) = R(31) |R(31);
    R(4) = (f + 8);
    GM_CALLV(0x801478A8u, 0x80147700u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801478E8; }
    R(0) = ld32(base, (R(31) + 10840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801478D4; }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22184); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801478E8; }
    R(30) = (0 + 1);
    goto L_801478E8;
L_801478D4:;
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801478E8; }
    R(30) = (0 + 1);
L_801478E8:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80147904; }
    R(0) = ld32(base, (R(31) + 10836));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8014790C; }
    R(30) = (0 + 0);
    goto L_8014790C;
L_80147904:;
    R(0) = (0 + 3);
    st32(base, (R(31) + 10836), R(0));
L_8014790C:;
    R(0) = ld32(base, (R(31) + 10840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147944; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A68; }
    R(3) = ld8(base, (R(31) + 909));
    R(0) = (0 + 1);
    st32(base, (R(31) + 10840), R(0));
    R(4) = (0 + 8);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80147938u, 0x800B3600u, 0);
    R(0) = (0 + 240);
    st32(base, (R(31) + 10844), R(0));
    goto L_80147A68;
L_80147944:;
    R(0) = ld32(base, (R(31) + 10844));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147964; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 8);
    R(5) = (0 + 0);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80147964u, 0x800B3750u, 0);
L_80147964:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A68; }
    R(3) = ld8(base, (R(31) + 909));
    R(0) = (0 + 0);
    st32(base, (R(31) + 10840), R(0));
    R(4) = (0 + 8);
    R(3) = (int8_t)R(3);
    R(5) = (0 + 0);
    GM_CALLV(0x80147988u, 0x800B3750u, 0);
    goto L_80147A68;
L_8014798C:;
    R(3) = R(31) |R(31);
    R(30) = (0 + 0);
    GM_CALLV(0x80147998u, 0x80147A80u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801479D4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801479A8u, 0x80146F00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801479D4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801479B8u, 0x8012DC20u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801479D4; }
    R(0) = ld32(base, (R(31) + 10836));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801479DC; }
    R(30) = (0 + 1);
    goto L_801479DC;
L_801479D4:;
    R(0) = (0 + 3);
    st32(base, (R(31) + 10836), R(0));
L_801479DC:;
    R(0) = ld32(base, (R(31) + 10840));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A04; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A68; }
    R(3) = (0 + 1);
    R(0) = (0 + 480);
    st32(base, (R(31) + 10840), R(3));
    st32(base, (R(31) + 10844), R(0));
    goto L_80147A68;
L_80147A04:;
    R(0) = ld32(base, (R(31) + 10844));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A38; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80147A18u, 0x80147680u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A38; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(5) = (0 + 0);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80147A34u, 0x800B3750u, 0);
    goto L_80147A68;
L_80147A38:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147A58; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(5) = (0 + 0);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80147A54u, 0x800B3750u, 0);
    goto L_80147A68;
L_80147A58:;
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80147A68u, 0x800B3600u, 0);
L_80147A68:;
    R(0) = lr;
}

/* dAcPy_c::isDrawingFukidashi - Whether the propeller hint bubble may be shown (can spin, no demo, not underwater, not title/credits)
 * (fn_80147A80, 212 bytes) */
static void py_isDrawingFukidashi_47a80(GM_CTX) {
    GM_FN(0x80147A80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x80147AA4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80147AB8u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80147AC8u, 0x8004DDE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(0) = ld32(base, (R(31) + 10184));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 101);
    GM_CALLV(0x80147AF4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 4);
    GM_CALLV(0x80147B08u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80147B1C; }
    R(0) = ld32(base, (R(13) + -21600));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80147B24; }
L_80147B1C:;
    R(3) = (0 + 0);
    goto L_80147B40;
L_80147B24:;
    R(3) = ld32(base, (R(13) + -21688));
    R(3) = ld8(base, (R(3) + 4621));
    R(3) = (R(3) + -39);
    R(0) = R(3) ^ 0x2u;
    R(0) = cntlzw(R(0));
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(3) = rotl32(R(0), 1) & 0x1u;
L_80147B40:;
    R(0) = lr;
}

/* dAcPy_c::__sinit - Static init of d_a_player: constructs the dAcPy_c StateID objects (Walk..DemoCannonWarp) and globals
 * (fn_80147BD0, 9864 bytes) */
static void py_sinit_47bd0(GM_CTX) {
    GM_FN(0x80147BD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 1888);
    R(27) = (0 + 0x80320000u);
    { uint32_t ea_ = (R(2) + -30776); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(27) = (R(27) + 19216);
    R(26) = (0 + 0x80370000u);
    R(5) = (R(27) + 3640);
    R(11) = ld32(base, (R(27) + 3640));
    R(4) = (R(27) + 3652);
    R(3) = (R(27) + 3664);
    R(10) = ld32(base, (R(5) + 4));
    R(26) = (R(26) + 23584);
    R(9) = ld32(base, (R(5) + 8));
    R(24) = (R(27) + 5440);
    R(8) = ld32(base, (R(27) + 3652));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3664));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    { uint32_t ea_ = (R(13) + -21360); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 1808), R(11));
    st32(base, (f + 1812), R(10));
    st32(base, (f + 1816), R(9));
    st32(base, (f + 1820), R(8));
    st32(base, (f + 1824), R(7));
    st32(base, (f + 1828), R(6));
    st32(base, (f + 1832), R(5));
    st32(base, (f + 1836), R(4));
    st32(base, (f + 1840), R(0));
    GM_CALLV(0x80147C58u, 0x8014A400u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(24) |R(24);
    R(3) = (R(26) + 12);
    GM_CALLV(0x80147C68u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 12);
    R(24) = ld32(base, (f + 1832));
    R(12) = ld32(base, (f + 1836));
    R(29) = (0 + 0x80320000u);
    R(11) = ld32(base, (f + 1840));
    R(29) = (R(29) + 26032);
    R(10) = ld32(base, (f + 1820));
    R(28) = (0 + 0x80320000u);
    R(9) = ld32(base, (f + 1824));
    R(30) = (0 + 0x80150000u);
    R(8) = ld32(base, (f + 1828));
    R(28) = (R(28) + 26084);
    R(7) = ld32(base, (f + 1808));
    R(4) = (R(30) + -23872);
    R(6) = ld32(base, (f + 1812));
    R(5) = (R(26) + 0);
    R(0) = ld32(base, (f + 1816));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 12), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80147CDCu, 0x802DC780u, 0);
    R(5) = (R(27) + 3676);
    R(4) = (R(27) + 3688);
    R(3) = (R(27) + 3700);
    R(11) = ld32(base, (R(27) + 3676));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5464);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3688));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3700));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1772), R(11));
    st32(base, (f + 1776), R(10));
    st32(base, (f + 1780), R(9));
    st32(base, (f + 1784), R(8));
    st32(base, (f + 1788), R(7));
    st32(base, (f + 1792), R(6));
    st32(base, (f + 1796), R(5));
    st32(base, (f + 1800), R(4));
    st32(base, (f + 1804), R(0));
    GM_CALLV(0x80147D38u, 0x8014A3F0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 76);
    GM_CALLV(0x80147D48u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 76);
    R(24) = ld32(base, (f + 1796));
    R(12) = ld32(base, (f + 1800));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1804));
    R(5) = (R(26) + 64);
    R(10) = ld32(base, (f + 1784));
    R(9) = ld32(base, (f + 1788));
    R(8) = ld32(base, (f + 1792));
    R(7) = ld32(base, (f + 1772));
    R(6) = ld32(base, (f + 1776));
    R(0) = ld32(base, (f + 1780));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 76), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80147DA8u, 0x802DC780u, 0);
    R(5) = (R(27) + 3712);
    R(4) = (R(27) + 3724);
    R(3) = (R(27) + 3736);
    R(11) = ld32(base, (R(27) + 3712));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5488);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3724));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3736));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1736), R(11));
    st32(base, (f + 1740), R(10));
    st32(base, (f + 1744), R(9));
    st32(base, (f + 1748), R(8));
    st32(base, (f + 1752), R(7));
    st32(base, (f + 1756), R(6));
    st32(base, (f + 1760), R(5));
    st32(base, (f + 1764), R(4));
    st32(base, (f + 1768), R(0));
    GM_CALLV(0x80147E04u, 0x8014A3E0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 140);
    GM_CALLV(0x80147E14u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 140);
    R(24) = ld32(base, (f + 1760));
    R(12) = ld32(base, (f + 1764));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1768));
    R(5) = (R(26) + 128);
    R(10) = ld32(base, (f + 1748));
    R(9) = ld32(base, (f + 1752));
    R(8) = ld32(base, (f + 1756));
    R(7) = ld32(base, (f + 1736));
    R(6) = ld32(base, (f + 1740));
    R(0) = ld32(base, (f + 1744));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 140), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80147E74u, 0x802DC780u, 0);
    R(5) = (R(27) + 3748);
    R(4) = (R(27) + 3760);
    R(3) = (R(27) + 3772);
    R(11) = ld32(base, (R(27) + 3748));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5512);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3760));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3772));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1700), R(11));
    st32(base, (f + 1704), R(10));
    st32(base, (f + 1708), R(9));
    st32(base, (f + 1712), R(8));
    st32(base, (f + 1716), R(7));
    st32(base, (f + 1720), R(6));
    st32(base, (f + 1724), R(5));
    st32(base, (f + 1728), R(4));
    st32(base, (f + 1732), R(0));
    GM_CALLV(0x80147ED0u, 0x8014A3D0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 204);
    GM_CALLV(0x80147EE0u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 204);
    R(24) = ld32(base, (f + 1724));
    R(12) = ld32(base, (f + 1728));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1732));
    R(5) = (R(26) + 192);
    R(10) = ld32(base, (f + 1712));
    R(9) = ld32(base, (f + 1716));
    R(8) = ld32(base, (f + 1720));
    R(7) = ld32(base, (f + 1700));
    R(6) = ld32(base, (f + 1704));
    R(0) = ld32(base, (f + 1708));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 204), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80147F40u, 0x802DC780u, 0);
    R(5) = (R(27) + 3784);
    R(4) = (R(27) + 3796);
    R(3) = (R(27) + 3808);
    R(11) = ld32(base, (R(27) + 3784));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5536);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3796));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3808));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1664), R(11));
    st32(base, (f + 1668), R(10));
    st32(base, (f + 1672), R(9));
    st32(base, (f + 1676), R(8));
    st32(base, (f + 1680), R(7));
    st32(base, (f + 1684), R(6));
    st32(base, (f + 1688), R(5));
    st32(base, (f + 1692), R(4));
    st32(base, (f + 1696), R(0));
    GM_CALLV(0x80147F9Cu, 0x8014A3C0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 268);
    GM_CALLV(0x80147FACu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 268);
    R(24) = ld32(base, (f + 1688));
    R(12) = ld32(base, (f + 1692));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1696));
    R(5) = (R(26) + 256);
    R(10) = ld32(base, (f + 1676));
    R(9) = ld32(base, (f + 1680));
    R(8) = ld32(base, (f + 1684));
    R(7) = ld32(base, (f + 1664));
    R(6) = ld32(base, (f + 1668));
    R(0) = ld32(base, (f + 1672));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 268), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x8014800Cu, 0x802DC780u, 0);
    R(5) = (R(27) + 3820);
    R(4) = (R(27) + 3832);
    R(3) = (R(27) + 3844);
    R(11) = ld32(base, (R(27) + 3820));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5560);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3832));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3844));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1628), R(11));
    st32(base, (f + 1632), R(10));
    st32(base, (f + 1636), R(9));
    st32(base, (f + 1640), R(8));
    st32(base, (f + 1644), R(7));
    st32(base, (f + 1648), R(6));
    st32(base, (f + 1652), R(5));
    st32(base, (f + 1656), R(4));
    st32(base, (f + 1660), R(0));
    GM_CALLV(0x80148068u, 0x8014A3B0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 332);
    GM_CALLV(0x80148078u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 332);
    R(24) = ld32(base, (f + 1652));
    R(12) = ld32(base, (f + 1656));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1660));
    R(5) = (R(26) + 320);
    R(10) = ld32(base, (f + 1640));
    R(9) = ld32(base, (f + 1644));
    R(8) = ld32(base, (f + 1648));
    R(7) = ld32(base, (f + 1628));
    R(6) = ld32(base, (f + 1632));
    R(0) = ld32(base, (f + 1636));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 332), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x801480D8u, 0x802DC780u, 0);
    R(5) = (R(27) + 3856);
    R(4) = (R(27) + 3868);
    R(3) = (R(27) + 3880);
    R(11) = ld32(base, (R(27) + 3856));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5588);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3868));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3880));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1592), R(11));
    st32(base, (f + 1596), R(10));
    st32(base, (f + 1600), R(9));
    st32(base, (f + 1604), R(8));
    st32(base, (f + 1608), R(7));
    st32(base, (f + 1612), R(6));
    st32(base, (f + 1616), R(5));
    st32(base, (f + 1620), R(4));
    st32(base, (f + 1624), R(0));
    GM_CALLV(0x80148134u, 0x8014A3A0u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 396);
    GM_CALLV(0x80148144u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 396);
    R(24) = ld32(base, (f + 1616));
    R(12) = ld32(base, (f + 1620));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1624));
    R(5) = (R(26) + 384);
    R(10) = ld32(base, (f + 1604));
    R(9) = ld32(base, (f + 1608));
    R(8) = ld32(base, (f + 1612));
    R(7) = ld32(base, (f + 1592));
    R(6) = ld32(base, (f + 1596));
    R(0) = ld32(base, (f + 1600));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 396), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x801481A4u, 0x802DC780u, 0);
    R(5) = (R(27) + 3892);
    R(4) = (R(27) + 3904);
    R(3) = (R(27) + 3916);
    R(11) = ld32(base, (R(27) + 3892));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5612);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3904));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3916));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1556), R(11));
    st32(base, (f + 1560), R(10));
    st32(base, (f + 1564), R(9));
    st32(base, (f + 1568), R(8));
    st32(base, (f + 1572), R(7));
    st32(base, (f + 1576), R(6));
    st32(base, (f + 1580), R(5));
    st32(base, (f + 1584), R(4));
    st32(base, (f + 1588), R(0));
    GM_CALLV(0x80148200u, 0x8014A390u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 460);
    GM_CALLV(0x80148210u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 460);
    R(24) = ld32(base, (f + 1580));
    R(12) = ld32(base, (f + 1584));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1588));
    R(5) = (R(26) + 448);
    R(10) = ld32(base, (f + 1568));
    R(9) = ld32(base, (f + 1572));
    R(8) = ld32(base, (f + 1576));
    R(7) = ld32(base, (f + 1556));
    R(6) = ld32(base, (f + 1560));
    R(0) = ld32(base, (f + 1564));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 460), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80148270u, 0x802DC780u, 0);
    R(5) = (R(27) + 3928);
    R(4) = (R(27) + 3940);
    R(3) = (R(27) + 3952);
    R(11) = ld32(base, (R(27) + 3928));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5636);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3940));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3952));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1520), R(11));
    st32(base, (f + 1524), R(10));
    st32(base, (f + 1528), R(9));
    st32(base, (f + 1532), R(8));
    st32(base, (f + 1536), R(7));
    st32(base, (f + 1540), R(6));
    st32(base, (f + 1544), R(5));
    st32(base, (f + 1548), R(4));
    st32(base, (f + 1552), R(0));
    GM_CALLV(0x801482CCu, 0x8014A380u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 524);
    GM_CALLV(0x801482DCu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 524);
    R(24) = ld32(base, (f + 1544));
    R(12) = ld32(base, (f + 1548));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1552));
    R(5) = (R(26) + 512);
    R(10) = ld32(base, (f + 1532));
    R(9) = ld32(base, (f + 1536));
    R(8) = ld32(base, (f + 1540));
    R(7) = ld32(base, (f + 1520));
    R(6) = ld32(base, (f + 1524));
    R(0) = ld32(base, (f + 1528));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 524), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x8014833Cu, 0x802DC780u, 0);
    R(5) = (R(27) + 3964);
    R(4) = (R(27) + 3976);
    R(3) = (R(27) + 3988);
    R(11) = ld32(base, (R(27) + 3964));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5664);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 3976));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 3988));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1484), R(11));
    st32(base, (f + 1488), R(10));
    st32(base, (f + 1492), R(9));
    st32(base, (f + 1496), R(8));
    st32(base, (f + 1500), R(7));
    st32(base, (f + 1504), R(6));
    st32(base, (f + 1508), R(5));
    st32(base, (f + 1512), R(4));
    st32(base, (f + 1516), R(0));
    GM_CALLV(0x80148398u, 0x8014A370u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 588);
    GM_CALLV(0x801483A8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 588);
    R(24) = ld32(base, (f + 1508));
    R(12) = ld32(base, (f + 1512));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1516));
    R(5) = (R(26) + 576);
    R(10) = ld32(base, (f + 1496));
    R(9) = ld32(base, (f + 1500));
    R(8) = ld32(base, (f + 1504));
    R(7) = ld32(base, (f + 1484));
    R(6) = ld32(base, (f + 1488));
    R(0) = ld32(base, (f + 1492));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 588), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x80148408u, 0x802DC780u, 0);
    R(5) = (R(27) + 4000);
    R(4) = (R(27) + 4012);
    R(3) = (R(27) + 4024);
    R(11) = ld32(base, (R(27) + 4000));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5688);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 4012));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 4024));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1448), R(11));
    st32(base, (f + 1452), R(10));
    st32(base, (f + 1456), R(9));
    st32(base, (f + 1460), R(8));
    st32(base, (f + 1464), R(7));
    st32(base, (f + 1468), R(6));
    st32(base, (f + 1472), R(5));
    st32(base, (f + 1476), R(4));
    st32(base, (f + 1480), R(0));
    GM_CALLV(0x80148464u, 0x8014A360u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 652);
    GM_CALLV(0x80148474u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 652);
    R(24) = ld32(base, (f + 1472));
    R(12) = ld32(base, (f + 1476));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1480));
    R(5) = (R(26) + 640);
    R(10) = ld32(base, (f + 1460));
    R(9) = ld32(base, (f + 1464));
    R(8) = ld32(base, (f + 1468));
    R(7) = ld32(base, (f + 1448));
    R(6) = ld32(base, (f + 1452));
    R(0) = ld32(base, (f + 1456));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 652), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x801484D4u, 0x802DC780u, 0);
    R(5) = (R(27) + 4036);
    R(4) = (R(27) + 4048);
    R(3) = (R(27) + 4060);
    R(11) = ld32(base, (R(27) + 4036));
    R(10) = ld32(base, (R(5) + 4));
    R(31) = (R(27) + 5712);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 4048));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 4060));
    R(4) = ld32(base, (R(3) + 4));
    R(0) = ld32(base, (R(3) + 8));
    st32(base, (f + 1412), R(11));
    st32(base, (f + 1416), R(10));
    st32(base, (f + 1420), R(9));
    st32(base, (f + 1424), R(8));
    st32(base, (f + 1428), R(7));
    st32(base, (f + 1432), R(6));
    st32(base, (f + 1436), R(5));
    st32(base, (f + 1440), R(4));
    st32(base, (f + 1444), R(0));
    GM_CALLV(0x80148530u, 0x8014A350u, 0);
    R(25) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(26) + 716);
    GM_CALLV(0x80148540u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 716);
    R(24) = ld32(base, (f + 1436));
    R(12) = ld32(base, (f + 1440));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 1444));
    R(5) = (R(26) + 704);
    R(10) = ld32(base, (f + 1424));
    R(9) = ld32(base, (f + 1428));
    R(8) = ld32(base, (f + 1432));
    R(7) = ld32(base, (f + 1412));
    R(6) = ld32(base, (f + 1416));
    R(0) = ld32(base, (f + 1420));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 716), R(29));
    st32(base, (R(3) + 48), R(25));
    GM_CALLV(0x801485A0u, 0x802DC780u, 0);
    R(3) = (R(27) + 4072);
    R(6) = (R(27) + 4084);
    R(5) = (R(27) + 4096);
    R(24) = ld32(base, (R(27) + 4072));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5736);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 784);
    R(10) = ld32(base, (R(27) + 4084));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4096));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1376), R(24));
    st32(base, (f + 1380), R(12));
    st32(base, (f + 1384), R(11));
    st32(base, (f + 1388), R(10));
    st32(base, (f + 1392), R(9));
    st32(base, (f + 1396), R(8));
    st32(base, (f + 1400), R(7));
    st32(base, (f + 1404), R(6));
    st32(base, (f + 1408), R(0));
    GM_CALLV(0x80148600u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 784);
    R(24) = ld32(base, (f + 1400));
    R(12) = ld32(base, (f + 1404));
    R(31) = (0 + 0x80150000u);
    R(11) = ld32(base, (f + 1408));
    R(4) = (R(31) + -23968);
    R(10) = ld32(base, (f + 1388));
    R(5) = (R(26) + 768);
    R(9) = ld32(base, (f + 1392));
    R(8) = ld32(base, (f + 1396));
    R(7) = ld32(base, (f + 1376));
    R(6) = ld32(base, (f + 1380));
    R(0) = ld32(base, (f + 1384));
    st32(base, (R(26) + 784), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148660u, 0x802DC780u, 0);
    R(3) = (R(27) + 4108);
    R(6) = (R(27) + 4120);
    R(5) = (R(27) + 4132);
    R(24) = ld32(base, (R(27) + 4108));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5768);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 848);
    R(10) = ld32(base, (R(27) + 4120));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4132));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1340), R(24));
    st32(base, (f + 1344), R(12));
    st32(base, (f + 1348), R(11));
    st32(base, (f + 1352), R(10));
    st32(base, (f + 1356), R(9));
    st32(base, (f + 1360), R(8));
    st32(base, (f + 1364), R(7));
    st32(base, (f + 1368), R(6));
    st32(base, (f + 1372), R(0));
    GM_CALLV(0x801486C0u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 848);
    R(24) = ld32(base, (f + 1364));
    R(12) = ld32(base, (f + 1368));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1372));
    R(5) = (R(26) + 832);
    R(10) = ld32(base, (f + 1352));
    R(9) = ld32(base, (f + 1356));
    R(8) = ld32(base, (f + 1360));
    R(7) = ld32(base, (f + 1340));
    R(6) = ld32(base, (f + 1344));
    R(0) = ld32(base, (f + 1348));
    st32(base, (R(26) + 848), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8014871Cu, 0x802DC780u, 0);
    R(3) = (R(27) + 4144);
    R(6) = (R(27) + 4156);
    R(5) = (R(27) + 4168);
    R(24) = ld32(base, (R(27) + 4144));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5800);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 912);
    R(10) = ld32(base, (R(27) + 4156));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4168));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1304), R(24));
    st32(base, (f + 1308), R(12));
    st32(base, (f + 1312), R(11));
    st32(base, (f + 1316), R(10));
    st32(base, (f + 1320), R(9));
    st32(base, (f + 1324), R(8));
    st32(base, (f + 1328), R(7));
    st32(base, (f + 1332), R(6));
    st32(base, (f + 1336), R(0));
    GM_CALLV(0x8014877Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 912);
    R(24) = ld32(base, (f + 1328));
    R(12) = ld32(base, (f + 1332));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1336));
    R(5) = (R(26) + 896);
    R(10) = ld32(base, (f + 1316));
    R(9) = ld32(base, (f + 1320));
    R(8) = ld32(base, (f + 1324));
    R(7) = ld32(base, (f + 1304));
    R(6) = ld32(base, (f + 1308));
    R(0) = ld32(base, (f + 1312));
    st32(base, (R(26) + 912), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x801487D8u, 0x802DC780u, 0);
    R(3) = (R(27) + 4180);
    R(6) = (R(27) + 4192);
    R(5) = (R(27) + 4204);
    R(24) = ld32(base, (R(27) + 4180));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5828);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 976);
    R(10) = ld32(base, (R(27) + 4192));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4204));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1268), R(24));
    st32(base, (f + 1272), R(12));
    st32(base, (f + 1276), R(11));
    st32(base, (f + 1280), R(10));
    st32(base, (f + 1284), R(9));
    st32(base, (f + 1288), R(8));
    st32(base, (f + 1292), R(7));
    st32(base, (f + 1296), R(6));
    st32(base, (f + 1300), R(0));
    GM_CALLV(0x80148838u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 976);
    R(24) = ld32(base, (f + 1292));
    R(12) = ld32(base, (f + 1296));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1300));
    R(5) = (R(26) + 960);
    R(10) = ld32(base, (f + 1280));
    R(9) = ld32(base, (f + 1284));
    R(8) = ld32(base, (f + 1288));
    R(7) = ld32(base, (f + 1268));
    R(6) = ld32(base, (f + 1272));
    R(0) = ld32(base, (f + 1276));
    st32(base, (R(26) + 976), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148894u, 0x802DC780u, 0);
    R(3) = (R(27) + 4216);
    R(6) = (R(27) + 4228);
    R(5) = (R(27) + 4240);
    R(24) = ld32(base, (R(27) + 4216));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5852);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1040);
    R(10) = ld32(base, (R(27) + 4228));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4240));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1232), R(24));
    st32(base, (f + 1236), R(12));
    st32(base, (f + 1240), R(11));
    st32(base, (f + 1244), R(10));
    st32(base, (f + 1248), R(9));
    st32(base, (f + 1252), R(8));
    st32(base, (f + 1256), R(7));
    st32(base, (f + 1260), R(6));
    st32(base, (f + 1264), R(0));
    GM_CALLV(0x801488F4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1040);
    R(24) = ld32(base, (f + 1256));
    R(12) = ld32(base, (f + 1260));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1264));
    R(5) = (R(26) + 1024);
    R(10) = ld32(base, (f + 1244));
    R(9) = ld32(base, (f + 1248));
    R(8) = ld32(base, (f + 1252));
    R(7) = ld32(base, (f + 1232));
    R(6) = ld32(base, (f + 1236));
    R(0) = ld32(base, (f + 1240));
    st32(base, (R(26) + 1040), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148950u, 0x802DC780u, 0);
    R(3) = (R(27) + 4252);
    R(6) = (R(27) + 4264);
    R(5) = (R(27) + 4276);
    R(24) = ld32(base, (R(27) + 4252));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5876);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1104);
    R(10) = ld32(base, (R(27) + 4264));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4276));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1196), R(24));
    st32(base, (f + 1200), R(12));
    st32(base, (f + 1204), R(11));
    st32(base, (f + 1208), R(10));
    st32(base, (f + 1212), R(9));
    st32(base, (f + 1216), R(8));
    st32(base, (f + 1220), R(7));
    st32(base, (f + 1224), R(6));
    st32(base, (f + 1228), R(0));
    GM_CALLV(0x801489B0u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1104);
    R(24) = ld32(base, (f + 1220));
    R(12) = ld32(base, (f + 1224));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1228));
    R(5) = (R(26) + 1088);
    R(10) = ld32(base, (f + 1208));
    R(9) = ld32(base, (f + 1212));
    R(8) = ld32(base, (f + 1216));
    R(7) = ld32(base, (f + 1196));
    R(6) = ld32(base, (f + 1200));
    R(0) = ld32(base, (f + 1204));
    st32(base, (R(26) + 1104), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148A0Cu, 0x802DC780u, 0);
    R(3) = (R(27) + 4288);
    R(6) = (R(27) + 4300);
    R(5) = (R(27) + 4312);
    R(24) = ld32(base, (R(27) + 4288));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5900);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1168);
    R(10) = ld32(base, (R(27) + 4300));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4312));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1160), R(24));
    st32(base, (f + 1164), R(12));
    st32(base, (f + 1168), R(11));
    st32(base, (f + 1172), R(10));
    st32(base, (f + 1176), R(9));
    st32(base, (f + 1180), R(8));
    st32(base, (f + 1184), R(7));
    st32(base, (f + 1188), R(6));
    st32(base, (f + 1192), R(0));
    GM_CALLV(0x80148A6Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1168);
    R(24) = ld32(base, (f + 1184));
    R(12) = ld32(base, (f + 1188));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1192));
    R(5) = (R(26) + 1152);
    R(10) = ld32(base, (f + 1172));
    R(9) = ld32(base, (f + 1176));
    R(8) = ld32(base, (f + 1180));
    R(7) = ld32(base, (f + 1160));
    R(6) = ld32(base, (f + 1164));
    R(0) = ld32(base, (f + 1168));
    st32(base, (R(26) + 1168), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148AC8u, 0x802DC780u, 0);
    R(3) = (R(27) + 4324);
    R(6) = (R(27) + 4336);
    R(5) = (R(27) + 4348);
    R(24) = ld32(base, (R(27) + 4324));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5928);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1232);
    R(10) = ld32(base, (R(27) + 4336));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4348));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1124), R(24));
    st32(base, (f + 1128), R(12));
    st32(base, (f + 1132), R(11));
    st32(base, (f + 1136), R(10));
    st32(base, (f + 1140), R(9));
    st32(base, (f + 1144), R(8));
    st32(base, (f + 1148), R(7));
    st32(base, (f + 1152), R(6));
    st32(base, (f + 1156), R(0));
    GM_CALLV(0x80148B28u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1232);
    R(24) = ld32(base, (f + 1148));
    R(12) = ld32(base, (f + 1152));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1156));
    R(5) = (R(26) + 1216);
    R(10) = ld32(base, (f + 1136));
    R(9) = ld32(base, (f + 1140));
    R(8) = ld32(base, (f + 1144));
    R(7) = ld32(base, (f + 1124));
    R(6) = ld32(base, (f + 1128));
    R(0) = ld32(base, (f + 1132));
    st32(base, (R(26) + 1232), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148B84u, 0x802DC780u, 0);
    R(3) = (R(27) + 4360);
    R(6) = (R(27) + 4372);
    R(5) = (R(27) + 4384);
    R(24) = ld32(base, (R(27) + 4360));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5952);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1296);
    R(10) = ld32(base, (R(27) + 4372));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4384));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1088), R(24));
    st32(base, (f + 1092), R(12));
    st32(base, (f + 1096), R(11));
    st32(base, (f + 1100), R(10));
    st32(base, (f + 1104), R(9));
    st32(base, (f + 1108), R(8));
    st32(base, (f + 1112), R(7));
    st32(base, (f + 1116), R(6));
    st32(base, (f + 1120), R(0));
    GM_CALLV(0x80148BE4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1296);
    R(24) = ld32(base, (f + 1112));
    R(12) = ld32(base, (f + 1116));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1120));
    R(5) = (R(26) + 1280);
    R(10) = ld32(base, (f + 1100));
    R(9) = ld32(base, (f + 1104));
    R(8) = ld32(base, (f + 1108));
    R(7) = ld32(base, (f + 1088));
    R(6) = ld32(base, (f + 1092));
    R(0) = ld32(base, (f + 1096));
    st32(base, (R(26) + 1296), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148C40u, 0x802DC780u, 0);
    R(3) = (R(27) + 4396);
    R(6) = (R(27) + 4408);
    R(5) = (R(27) + 4420);
    R(24) = ld32(base, (R(27) + 4396));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 5976);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1360);
    R(10) = ld32(base, (R(27) + 4408));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4420));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1052), R(24));
    st32(base, (f + 1056), R(12));
    st32(base, (f + 1060), R(11));
    st32(base, (f + 1064), R(10));
    st32(base, (f + 1068), R(9));
    st32(base, (f + 1072), R(8));
    st32(base, (f + 1076), R(7));
    st32(base, (f + 1080), R(6));
    st32(base, (f + 1084), R(0));
    GM_CALLV(0x80148CA0u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1360);
    R(24) = ld32(base, (f + 1076));
    R(12) = ld32(base, (f + 1080));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1084));
    R(5) = (R(26) + 1344);
    R(10) = ld32(base, (f + 1064));
    R(9) = ld32(base, (f + 1068));
    R(8) = ld32(base, (f + 1072));
    R(7) = ld32(base, (f + 1052));
    R(6) = ld32(base, (f + 1056));
    R(0) = ld32(base, (f + 1060));
    st32(base, (R(26) + 1360), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148CFCu, 0x802DC780u, 0);
    R(3) = (R(27) + 4432);
    R(6) = (R(27) + 4444);
    R(5) = (R(27) + 4456);
    R(24) = ld32(base, (R(27) + 4432));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6008);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1424);
    R(10) = ld32(base, (R(27) + 4444));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4456));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 1016), R(24));
    st32(base, (f + 1020), R(12));
    st32(base, (f + 1024), R(11));
    st32(base, (f + 1028), R(10));
    st32(base, (f + 1032), R(9));
    st32(base, (f + 1036), R(8));
    st32(base, (f + 1040), R(7));
    st32(base, (f + 1044), R(6));
    st32(base, (f + 1048), R(0));
    GM_CALLV(0x80148D5Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1424);
    R(24) = ld32(base, (f + 1040));
    R(12) = ld32(base, (f + 1044));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1048));
    R(5) = (R(26) + 1408);
    R(10) = ld32(base, (f + 1028));
    R(9) = ld32(base, (f + 1032));
    R(8) = ld32(base, (f + 1036));
    R(7) = ld32(base, (f + 1016));
    R(6) = ld32(base, (f + 1020));
    R(0) = ld32(base, (f + 1024));
    st32(base, (R(26) + 1424), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148DB8u, 0x802DC780u, 0);
    R(3) = (R(27) + 4468);
    R(6) = (R(27) + 4480);
    R(5) = (R(27) + 4492);
    R(24) = ld32(base, (R(27) + 4468));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6036);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1488);
    R(10) = ld32(base, (R(27) + 4480));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4492));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 980), R(24));
    st32(base, (f + 984), R(12));
    st32(base, (f + 988), R(11));
    st32(base, (f + 992), R(10));
    st32(base, (f + 996), R(9));
    st32(base, (f + 1000), R(8));
    st32(base, (f + 1004), R(7));
    st32(base, (f + 1008), R(6));
    st32(base, (f + 1012), R(0));
    GM_CALLV(0x80148E18u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1488);
    R(24) = ld32(base, (f + 1004));
    R(12) = ld32(base, (f + 1008));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 1012));
    R(5) = (R(26) + 1472);
    R(10) = ld32(base, (f + 992));
    R(9) = ld32(base, (f + 996));
    R(8) = ld32(base, (f + 1000));
    R(7) = ld32(base, (f + 980));
    R(6) = ld32(base, (f + 984));
    R(0) = ld32(base, (f + 988));
    st32(base, (R(26) + 1488), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148E74u, 0x802DC780u, 0);
    R(3) = (R(27) + 4504);
    R(6) = (R(27) + 4516);
    R(5) = (R(27) + 4528);
    R(24) = ld32(base, (R(27) + 4504));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6064);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1552);
    R(10) = ld32(base, (R(27) + 4516));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4528));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 944), R(24));
    st32(base, (f + 948), R(12));
    st32(base, (f + 952), R(11));
    st32(base, (f + 956), R(10));
    st32(base, (f + 960), R(9));
    st32(base, (f + 964), R(8));
    st32(base, (f + 968), R(7));
    st32(base, (f + 972), R(6));
    st32(base, (f + 976), R(0));
    GM_CALLV(0x80148ED4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1552);
    R(24) = ld32(base, (f + 968));
    R(12) = ld32(base, (f + 972));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 976));
    R(5) = (R(26) + 1536);
    R(10) = ld32(base, (f + 956));
    R(9) = ld32(base, (f + 960));
    R(8) = ld32(base, (f + 964));
    R(7) = ld32(base, (f + 944));
    R(6) = ld32(base, (f + 948));
    R(0) = ld32(base, (f + 952));
    st32(base, (R(26) + 1552), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148F30u, 0x802DC780u, 0);
    R(3) = (R(27) + 4540);
    R(6) = (R(27) + 4552);
    R(5) = (R(27) + 4564);
    R(24) = ld32(base, (R(27) + 4540));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6088);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1616);
    R(10) = ld32(base, (R(27) + 4552));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4564));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 908), R(24));
    st32(base, (f + 912), R(12));
    st32(base, (f + 916), R(11));
    st32(base, (f + 920), R(10));
    st32(base, (f + 924), R(9));
    st32(base, (f + 928), R(8));
    st32(base, (f + 932), R(7));
    st32(base, (f + 936), R(6));
    st32(base, (f + 940), R(0));
    GM_CALLV(0x80148F90u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1616);
    R(24) = ld32(base, (f + 932));
    R(12) = ld32(base, (f + 936));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 940));
    R(5) = (R(26) + 1600);
    R(10) = ld32(base, (f + 920));
    R(9) = ld32(base, (f + 924));
    R(8) = ld32(base, (f + 928));
    R(7) = ld32(base, (f + 908));
    R(6) = ld32(base, (f + 912));
    R(0) = ld32(base, (f + 916));
    st32(base, (R(26) + 1616), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80148FECu, 0x802DC780u, 0);
    R(3) = (R(27) + 4576);
    R(6) = (R(27) + 4588);
    R(5) = (R(27) + 4600);
    R(24) = ld32(base, (R(27) + 4576));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6120);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1680);
    R(10) = ld32(base, (R(27) + 4588));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4600));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 872), R(24));
    st32(base, (f + 876), R(12));
    st32(base, (f + 880), R(11));
    st32(base, (f + 884), R(10));
    st32(base, (f + 888), R(9));
    st32(base, (f + 892), R(8));
    st32(base, (f + 896), R(7));
    st32(base, (f + 900), R(6));
    st32(base, (f + 904), R(0));
    GM_CALLV(0x8014904Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1680);
    R(24) = ld32(base, (f + 896));
    R(12) = ld32(base, (f + 900));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 904));
    R(5) = (R(26) + 1664);
    R(10) = ld32(base, (f + 884));
    R(9) = ld32(base, (f + 888));
    R(8) = ld32(base, (f + 892));
    R(7) = ld32(base, (f + 872));
    R(6) = ld32(base, (f + 876));
    R(0) = ld32(base, (f + 880));
    st32(base, (R(26) + 1680), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x801490A8u, 0x802DC780u, 0);
    R(3) = (R(27) + 4612);
    R(6) = (R(27) + 4624);
    R(5) = (R(27) + 4636);
    R(24) = ld32(base, (R(27) + 4612));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6148);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1744);
    R(10) = ld32(base, (R(27) + 4624));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4636));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 836), R(24));
    st32(base, (f + 840), R(12));
    st32(base, (f + 844), R(11));
    st32(base, (f + 848), R(10));
    st32(base, (f + 852), R(9));
    st32(base, (f + 856), R(8));
    st32(base, (f + 860), R(7));
    st32(base, (f + 864), R(6));
    st32(base, (f + 868), R(0));
    GM_CALLV(0x80149108u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1744);
    R(24) = ld32(base, (f + 860));
    R(12) = ld32(base, (f + 864));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 868));
    R(5) = (R(26) + 1728);
    R(10) = ld32(base, (f + 848));
    R(9) = ld32(base, (f + 852));
    R(8) = ld32(base, (f + 856));
    R(7) = ld32(base, (f + 836));
    R(6) = ld32(base, (f + 840));
    R(0) = ld32(base, (f + 844));
    st32(base, (R(26) + 1744), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149164u, 0x802DC780u, 0);
    R(3) = (R(27) + 4648);
    R(6) = (R(27) + 4660);
    R(5) = (R(27) + 4672);
    R(24) = ld32(base, (R(27) + 4648));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6176);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1808);
    R(10) = ld32(base, (R(27) + 4660));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4672));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 800), R(24));
    st32(base, (f + 804), R(12));
    st32(base, (f + 808), R(11));
    st32(base, (f + 812), R(10));
    st32(base, (f + 816), R(9));
    st32(base, (f + 820), R(8));
    st32(base, (f + 824), R(7));
    st32(base, (f + 828), R(6));
    st32(base, (f + 832), R(0));
    GM_CALLV(0x801491C4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1808);
    R(24) = ld32(base, (f + 824));
    R(12) = ld32(base, (f + 828));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 832));
    R(5) = (R(26) + 1792);
    R(10) = ld32(base, (f + 812));
    R(9) = ld32(base, (f + 816));
    R(8) = ld32(base, (f + 820));
    R(7) = ld32(base, (f + 800));
    R(6) = ld32(base, (f + 804));
    R(0) = ld32(base, (f + 808));
    st32(base, (R(26) + 1808), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149220u, 0x802DC780u, 0);
    R(3) = (R(27) + 4684);
    R(6) = (R(27) + 4696);
    R(5) = (R(27) + 4708);
    R(24) = ld32(base, (R(27) + 4684));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6208);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1872);
    R(10) = ld32(base, (R(27) + 4696));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4708));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 764), R(24));
    st32(base, (f + 768), R(12));
    st32(base, (f + 772), R(11));
    st32(base, (f + 776), R(10));
    st32(base, (f + 780), R(9));
    st32(base, (f + 784), R(8));
    st32(base, (f + 788), R(7));
    st32(base, (f + 792), R(6));
    st32(base, (f + 796), R(0));
    GM_CALLV(0x80149280u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1872);
    R(24) = ld32(base, (f + 788));
    R(12) = ld32(base, (f + 792));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 796));
    R(5) = (R(26) + 1856);
    R(10) = ld32(base, (f + 776));
    R(9) = ld32(base, (f + 780));
    R(8) = ld32(base, (f + 784));
    R(7) = ld32(base, (f + 764));
    R(6) = ld32(base, (f + 768));
    R(0) = ld32(base, (f + 772));
    st32(base, (R(26) + 1872), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x801492DCu, 0x802DC780u, 0);
    R(3) = (R(27) + 4720);
    R(6) = (R(27) + 4732);
    R(5) = (R(27) + 4744);
    R(24) = ld32(base, (R(27) + 4720));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6236);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 1936);
    R(10) = ld32(base, (R(27) + 4732));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4744));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 728), R(24));
    st32(base, (f + 732), R(12));
    st32(base, (f + 736), R(11));
    st32(base, (f + 740), R(10));
    st32(base, (f + 744), R(9));
    st32(base, (f + 748), R(8));
    st32(base, (f + 752), R(7));
    st32(base, (f + 756), R(6));
    st32(base, (f + 760), R(0));
    GM_CALLV(0x8014933Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 1936);
    R(24) = ld32(base, (f + 752));
    R(12) = ld32(base, (f + 756));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 760));
    R(5) = (R(26) + 1920);
    R(10) = ld32(base, (f + 740));
    R(9) = ld32(base, (f + 744));
    R(8) = ld32(base, (f + 748));
    R(7) = ld32(base, (f + 728));
    R(6) = ld32(base, (f + 732));
    R(0) = ld32(base, (f + 736));
    st32(base, (R(26) + 1936), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149398u, 0x802DC780u, 0);
    R(3) = (R(27) + 4756);
    R(6) = (R(27) + 4768);
    R(5) = (R(27) + 4780);
    R(24) = ld32(base, (R(27) + 4756));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6260);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2000);
    R(10) = ld32(base, (R(27) + 4768));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4780));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 692), R(24));
    st32(base, (f + 696), R(12));
    st32(base, (f + 700), R(11));
    st32(base, (f + 704), R(10));
    st32(base, (f + 708), R(9));
    st32(base, (f + 712), R(8));
    st32(base, (f + 716), R(7));
    st32(base, (f + 720), R(6));
    st32(base, (f + 724), R(0));
    GM_CALLV(0x801493F8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2000);
    R(24) = ld32(base, (f + 716));
    R(12) = ld32(base, (f + 720));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 724));
    R(5) = (R(26) + 1984);
    R(10) = ld32(base, (f + 704));
    R(9) = ld32(base, (f + 708));
    R(8) = ld32(base, (f + 712));
    R(7) = ld32(base, (f + 692));
    R(6) = ld32(base, (f + 696));
    R(0) = ld32(base, (f + 700));
    st32(base, (R(26) + 2000), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149454u, 0x802DC780u, 0);
    R(3) = (R(27) + 4792);
    R(6) = (R(27) + 4804);
    R(5) = (R(27) + 4816);
    R(24) = ld32(base, (R(27) + 4792));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6288);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2064);
    R(10) = ld32(base, (R(27) + 4804));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4816));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 656), R(24));
    st32(base, (f + 660), R(12));
    st32(base, (f + 664), R(11));
    st32(base, (f + 668), R(10));
    st32(base, (f + 672), R(9));
    st32(base, (f + 676), R(8));
    st32(base, (f + 680), R(7));
    st32(base, (f + 684), R(6));
    st32(base, (f + 688), R(0));
    GM_CALLV(0x801494B4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2064);
    R(24) = ld32(base, (f + 680));
    R(12) = ld32(base, (f + 684));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 688));
    R(5) = (R(26) + 2048);
    R(10) = ld32(base, (f + 668));
    R(9) = ld32(base, (f + 672));
    R(8) = ld32(base, (f + 676));
    R(7) = ld32(base, (f + 656));
    R(6) = ld32(base, (f + 660));
    R(0) = ld32(base, (f + 664));
    st32(base, (R(26) + 2064), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149510u, 0x802DC780u, 0);
    R(3) = (R(27) + 4828);
    R(6) = (R(27) + 4840);
    R(5) = (R(27) + 4852);
    R(24) = ld32(base, (R(27) + 4828));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6316);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2128);
    R(10) = ld32(base, (R(27) + 4840));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4852));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 620), R(24));
    st32(base, (f + 624), R(12));
    st32(base, (f + 628), R(11));
    st32(base, (f + 632), R(10));
    st32(base, (f + 636), R(9));
    st32(base, (f + 640), R(8));
    st32(base, (f + 644), R(7));
    st32(base, (f + 648), R(6));
    st32(base, (f + 652), R(0));
    GM_CALLV(0x80149570u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2128);
    R(24) = ld32(base, (f + 644));
    R(12) = ld32(base, (f + 648));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 652));
    R(5) = (R(26) + 2112);
    R(10) = ld32(base, (f + 632));
    R(9) = ld32(base, (f + 636));
    R(8) = ld32(base, (f + 640));
    R(7) = ld32(base, (f + 620));
    R(6) = ld32(base, (f + 624));
    R(0) = ld32(base, (f + 628));
    st32(base, (R(26) + 2128), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x801495CCu, 0x802DC780u, 0);
    R(3) = (R(27) + 4864);
    R(6) = (R(27) + 4876);
    R(5) = (R(27) + 4888);
    R(24) = ld32(base, (R(27) + 4864));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6344);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2192);
    R(10) = ld32(base, (R(27) + 4876));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4888));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 584), R(24));
    st32(base, (f + 588), R(12));
    st32(base, (f + 592), R(11));
    st32(base, (f + 596), R(10));
    st32(base, (f + 600), R(9));
    st32(base, (f + 604), R(8));
    st32(base, (f + 608), R(7));
    st32(base, (f + 612), R(6));
    st32(base, (f + 616), R(0));
    GM_CALLV(0x8014962Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2192);
    R(24) = ld32(base, (f + 608));
    R(12) = ld32(base, (f + 612));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 616));
    R(5) = (R(26) + 2176);
    R(10) = ld32(base, (f + 596));
    R(9) = ld32(base, (f + 600));
    R(8) = ld32(base, (f + 604));
    R(7) = ld32(base, (f + 584));
    R(6) = ld32(base, (f + 588));
    R(0) = ld32(base, (f + 592));
    st32(base, (R(26) + 2192), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149688u, 0x802DC780u, 0);
    R(3) = (R(27) + 4900);
    R(6) = (R(27) + 4912);
    R(5) = (R(27) + 4924);
    R(24) = ld32(base, (R(27) + 4900));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6372);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2256);
    R(10) = ld32(base, (R(27) + 4912));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4924));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 548), R(24));
    st32(base, (f + 552), R(12));
    st32(base, (f + 556), R(11));
    st32(base, (f + 560), R(10));
    st32(base, (f + 564), R(9));
    st32(base, (f + 568), R(8));
    st32(base, (f + 572), R(7));
    st32(base, (f + 576), R(6));
    st32(base, (f + 580), R(0));
    GM_CALLV(0x801496E8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2256);
    R(24) = ld32(base, (f + 572));
    R(12) = ld32(base, (f + 576));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 580));
    R(5) = (R(26) + 2240);
    R(10) = ld32(base, (f + 560));
    R(9) = ld32(base, (f + 564));
    R(8) = ld32(base, (f + 568));
    R(7) = ld32(base, (f + 548));
    R(6) = ld32(base, (f + 552));
    R(0) = ld32(base, (f + 556));
    st32(base, (R(26) + 2256), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149744u, 0x802DC780u, 0);
    R(3) = (R(27) + 4936);
    R(6) = (R(27) + 4948);
    R(5) = (R(27) + 4960);
    R(24) = ld32(base, (R(27) + 4936));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6400);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2320);
    R(10) = ld32(base, (R(27) + 4948));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4960));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 512), R(24));
    st32(base, (f + 516), R(12));
    st32(base, (f + 520), R(11));
    st32(base, (f + 524), R(10));
    st32(base, (f + 528), R(9));
    st32(base, (f + 532), R(8));
    st32(base, (f + 536), R(7));
    st32(base, (f + 540), R(6));
    st32(base, (f + 544), R(0));
    GM_CALLV(0x801497A4u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2320);
    R(24) = ld32(base, (f + 536));
    R(12) = ld32(base, (f + 540));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 544));
    R(5) = (R(26) + 2304);
    R(10) = ld32(base, (f + 524));
    R(9) = ld32(base, (f + 528));
    R(8) = ld32(base, (f + 532));
    R(7) = ld32(base, (f + 512));
    R(6) = ld32(base, (f + 516));
    R(0) = ld32(base, (f + 520));
    st32(base, (R(26) + 2320), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149800u, 0x802DC780u, 0);
    R(3) = (R(27) + 4972);
    R(6) = (R(27) + 4984);
    R(5) = (R(27) + 4996);
    R(24) = ld32(base, (R(27) + 4972));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6428);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2384);
    R(10) = ld32(base, (R(27) + 4984));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 4996));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 476), R(24));
    st32(base, (f + 480), R(12));
    st32(base, (f + 484), R(11));
    st32(base, (f + 488), R(10));
    st32(base, (f + 492), R(9));
    st32(base, (f + 496), R(8));
    st32(base, (f + 500), R(7));
    st32(base, (f + 504), R(6));
    st32(base, (f + 508), R(0));
    GM_CALLV(0x80149860u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2384);
    R(24) = ld32(base, (f + 500));
    R(12) = ld32(base, (f + 504));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 508));
    R(5) = (R(26) + 2368);
    R(10) = ld32(base, (f + 488));
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
    st32(base, (R(26) + 2384), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x801498BCu, 0x802DC780u, 0);
    R(3) = (R(27) + 5008);
    R(6) = (R(27) + 5020);
    R(5) = (R(27) + 5032);
    R(24) = ld32(base, (R(27) + 5008));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6456);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2448);
    R(10) = ld32(base, (R(27) + 5020));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5032));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 440), R(24));
    st32(base, (f + 444), R(12));
    st32(base, (f + 448), R(11));
    st32(base, (f + 452), R(10));
    st32(base, (f + 456), R(9));
    st32(base, (f + 460), R(8));
    st32(base, (f + 464), R(7));
    st32(base, (f + 468), R(6));
    st32(base, (f + 472), R(0));
    GM_CALLV(0x8014991Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2448);
    R(24) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(26) + 2432);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
    st32(base, (R(26) + 2448), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149978u, 0x802DC780u, 0);
    R(3) = (R(27) + 5044);
    R(6) = (R(27) + 5056);
    R(5) = (R(27) + 5068);
    R(24) = ld32(base, (R(27) + 5044));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6484);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2512);
    R(10) = ld32(base, (R(27) + 5056));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5068));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 404), R(24));
    st32(base, (f + 408), R(12));
    st32(base, (f + 412), R(11));
    st32(base, (f + 416), R(10));
    st32(base, (f + 420), R(9));
    st32(base, (f + 424), R(8));
    st32(base, (f + 428), R(7));
    st32(base, (f + 432), R(6));
    st32(base, (f + 436), R(0));
    GM_CALLV(0x801499D8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2512);
    R(24) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(26) + 2496);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
    st32(base, (R(26) + 2512), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149A34u, 0x802DC780u, 0);
    R(5) = (R(27) + 5080);
    R(4) = (R(27) + 5092);
    R(3) = (R(27) + 5104);
    R(11) = ld32(base, (R(27) + 5080));
    R(10) = ld32(base, (R(5) + 4));
    R(25) = (R(27) + 6512);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 5092));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 5104));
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
    GM_CALLV(0x80149A90u, 0x8014A340u, 0);
    R(24) = R(3) |R(3);
    R(4) = R(25) |R(25);
    R(3) = (R(26) + 2572);
    GM_CALLV(0x80149AA0u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2572);
    R(25) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(30) + -23872);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(26) + 2560);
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
    st32(base, (R(26) + 2572), R(29));
    st32(base, (R(3) + 48), R(24));
    GM_CALLV(0x80149B00u, 0x802DC780u, 0);
    R(3) = (R(27) + 5116);
    R(6) = (R(27) + 5128);
    R(5) = (R(27) + 5140);
    R(25) = ld32(base, (R(27) + 5116));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6540);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2640);
    R(10) = ld32(base, (R(27) + 5128));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5140));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(25));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x80149B60u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2640);
    R(25) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(26) + 2624);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(26) + 2640), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149BBCu, 0x802DC780u, 0);
    R(3) = (R(27) + 5152);
    R(6) = (R(27) + 5164);
    R(5) = (R(27) + 5176);
    R(25) = ld32(base, (R(27) + 5152));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6568);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2704);
    R(10) = ld32(base, (R(27) + 5164));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5176));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(25));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x80149C1Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2704);
    R(25) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(26) + 2688);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(26) + 2704), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149C78u, 0x802DC780u, 0);
    R(3) = (R(27) + 5188);
    R(6) = (R(27) + 5200);
    R(5) = (R(27) + 5212);
    R(25) = ld32(base, (R(27) + 5188));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6596);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2768);
    R(10) = ld32(base, (R(27) + 5200));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5212));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(25));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x80149CD8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2768);
    R(25) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(26) + 2752);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(26) + 2768), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149D34u, 0x802DC780u, 0);
    R(3) = (R(27) + 5224);
    R(6) = (R(27) + 5236);
    R(5) = (R(27) + 5248);
    R(25) = ld32(base, (R(27) + 5224));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6624);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2832);
    R(10) = ld32(base, (R(27) + 5236));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5248));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(25));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x80149D94u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2832);
    R(25) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(26) + 2816);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(26) + 2832), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149DF0u, 0x802DC780u, 0);
    R(3) = (R(27) + 5260);
    R(6) = (R(27) + 5272);
    R(5) = (R(27) + 5284);
    R(25) = ld32(base, (R(27) + 5260));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6656);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2896);
    R(10) = ld32(base, (R(27) + 5272));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5284));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(25));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x80149E50u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2896);
    R(25) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(26) + 2880);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(26) + 2896), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149EACu, 0x802DC780u, 0);
    R(3) = (R(27) + 5296);
    R(6) = (R(27) + 5308);
    R(5) = (R(27) + 5320);
    R(25) = ld32(base, (R(27) + 5296));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6688);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 2960);
    R(10) = ld32(base, (R(27) + 5308));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5320));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(25));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80149F0Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 2960);
    R(25) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(26) + 2944);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(26) + 2960), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80149F68u, 0x802DC780u, 0);
    R(3) = (R(27) + 5332);
    R(6) = (R(27) + 5344);
    R(5) = (R(27) + 5356);
    R(25) = ld32(base, (R(27) + 5332));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6720);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 3024);
    R(10) = ld32(base, (R(27) + 5344));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5356));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(25));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80149FC8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 3024);
    R(25) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(26) + 3008);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(26) + 3024), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8014A024u, 0x802DC780u, 0);
    R(3) = (R(27) + 5368);
    R(6) = (R(27) + 5380);
    R(5) = (R(27) + 5392);
    R(25) = ld32(base, (R(27) + 5368));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6748);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 3088);
    R(10) = ld32(base, (R(27) + 5380));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5392));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(25));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x8014A084u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 3088);
    R(25) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(26) + 3072);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(26) + 3088), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8014A0E0u, 0x802DC780u, 0);
    R(3) = (R(27) + 5404);
    R(6) = (R(27) + 5416);
    R(5) = (R(27) + 5428);
    R(25) = ld32(base, (R(27) + 5404));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 6784);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 3152);
    R(10) = ld32(base, (R(27) + 5416));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 5428));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 44), R(25));
    st32(base, (f + 48), R(12));
    st32(base, (f + 52), R(11));
    st32(base, (f + 56), R(10));
    st32(base, (f + 60), R(9));
    st32(base, (f + 64), R(8));
    st32(base, (f + 68), R(7));
    st32(base, (f + 72), R(6));
    st32(base, (f + 76), R(0));
    GM_CALLV(0x8014A140u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 3152);
    R(25) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -23968);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(26) + 3136);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(26) + 3152), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x8014A19Cu, 0x802DC780u, 0);
    R(0) = ld8(base, (R(13) + -21353));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8014A20C; }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(27) + 2096);
    { uint32_t ea_ = (R(2) + -22784); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(2) + -22604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 32); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 40); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 44); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 48); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 52); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 56); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 60); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 64); stfs(base, ea_, ctx->f[3].d); }
    st8(base, (R(13) + -21353), R(0));
L_8014A20C:;
    R(4) = (0 + 0x80060000u);
    R(5) = (0 + 0x80060000u);
    R(3) = (R(26) + 3216);
    R(6) = (0 + 240);
    R(4) = (R(4) + -10272);
    R(5) = (R(5) + -10192);
    R(7) = (0 + 2);
    GM_CALLV(0x8014A22Cu, 0x802DC9A0u, 0);
    R(4) = (0 + 0x80150000u);
    R(5) = (R(26) + 3200);
    R(4) = (R(4) + -23776);
    R(3) = (0 + 0);
    GM_CALLV(0x8014A240u, 0x802DC780u, 0);
    R(11) = (f + 1888);
    R(0) = lr;
}


/* dAcPy_c::initializeState_WallJump (fn_80128B00, 532 bytes) */
static void py_initializeState_WallJump_28b00(GM_CTX) {
    GM_FN(0x80128B00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 151);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80128B24u, 0x80056C70u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 167);
    GM_CALLV(0x80128B30u, 0x80056CB0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80128B38u, 0x80145E40u, 0);
    R(0) = ld8(base, (R(29) + 840));
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = R(0) ^ 0x1u;
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(29) + 840), R(4));
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80128B64u, ctx->ctr, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + -1);
    st16(base, (R(29) + 258), R(3));
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(29) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 268); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80128B8Cu, ctx->ctr, 0);
    R(0) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 1))) { goto L_80128CE4; }
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(31) = ld8(base, (R(29) + 840));
    R(4) = (0 + -1);
    R(12) = ld32(base, (R(12) + 232));
    ctx->ctr = R(12);
    GM_CALLV(0x80128BB4u, ctx->ctr, 0);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(0) = R(31) + R(0);
    R(30) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(30), 0x6u);
    if ((!CR_BIT(ctx, 0))) { goto L_80128CE4; }
    R(3) = ld32(base, (R(29) + 4288));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 40), R(0));
    R(6) = (0 + 0x80430000u);
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    st32(base, (f + 44), R(0));
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(6) = (R(6) + -18368);
    { uint32_t ea_ = (R(2) + -22760); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[0].u = ld64(base, ea_); }
    R(3) = (R(29) + 172);
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (f + 12);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[3].d);
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 180); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(29) + 176); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(8) = (0 + 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d / ctx->f[1].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    R(0) = ld8(base, (R(29) + 840));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(6) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(6) = ld8(base, (R(29) + 911));
    R(7) = ld8(base, (R(29) + 4149));
    GM_CALLV(0x80128C60u, 0x80075FD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80128CB8; }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(29) + 911));
    R(6) = ld8(base, (R(29) + 4149));
    GM_CALLV(0x80128C8Cu, 0x80075CA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128CB8; }
    { uint32_t ea_ = (R(29) + 4144); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80128CB8; }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
L_80128CB8:;
    R(4) = (0 + 0x80320000u);
    R(3) = ld8(base, (R(29) + 909));
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(6) = (f + 24);
    R(4) = (R(4) + 19544);
    R(3) = (int8_t)R(3);
    R(4) = ld32(base, (R(4) + R(0)));
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x80128CE4u, 0x8008FB60u, 0);
L_80128CE4:;
    R(3) = (R(29) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80128CF0u, 0x8005E460u, 0);
    R(0) = (0 + 35);
    st16(base, (R(29) + 10888), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_WallJump (fn_80128D60, 244 bytes) */
static void py_executeState_WallJump_28d60(GM_CTX) {
    GM_FN(0x80128D60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(2) + -22732); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(4) + -18368);
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 840));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 150);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 272); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80128DA8u, 0x80056C70u, 0);
    { uint32_t ea_ = (R(2) + -22728); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80128DB4u, 0x80056BD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80128DC4; }
    { uint32_t ea_ = (R(2) + -22796); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d * ctx->f[0].d);
L_80128DC4:;
    R(3) = (0 + 0x80310000u);
    R(6) = (0 + 0);
    R(3) = (R(3) + -30288);
    R(0) = (0 + 1);
    st32(base, (f + 8), R(3));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (f + 8);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[31].d); }
    R(4) = (R(4) + 23660);
    st32(base, (f + 16), R(6));
    st32(base, (f + 20), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80128E04u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 25);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80128E20u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 264);
    R(5) = (0 + 0);
    GM_CALLV(0x80128E30u, 0x80057E70u, 0);
    R(0) = (0 + 16);
    st8(base, (R(31) + 5481), R(0));
    R(0) = lr;
}

/* dAcPy_c::setSlipAction (fn_8012AA30, 200 bytes) */
static void py_setSlipAction_2aa30(GM_CTX) {
    GM_FN(0x8012AA30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 492);
    GM_CALLV(0x8012AA50u, 0x80070900u, 0);
    R(0) = ld32(base, (R(31) + 4240));
    st16(base, (R(31) + 4392), R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_8012AAC4; }
    R(12) = ld32(base, (R(31) + 5220));
    R(3) = (R(31) + 5220);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8012AA74u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 24108);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8012AA8Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8012AAA0; }
    R(3) = (R(31) + 492);
    GM_CALLV(0x8012AA9Cu, 0x800707E0u, 0);
    st8(base, (R(31) + 840), R(3));
L_8012AAA0:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25392);
    ctx->ctr = R(12);
    GM_CALLV(0x8012AAC0u, ctx->ctr, 0);
    goto L_8012AAE4;
L_8012AAC4:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17372);
    ctx->ctr = R(12);
    GM_CALLV(0x8012AAE4u, ctx->ctr, 0);
L_8012AAE4:;
    R(0) = lr;
}

/* dAcPy_c::setWaterOutEffect (fn_8012FCF0, 352 bytes) */
static void py_setWaterOutEffect_2fcf0(GM_CTX) {
    GM_FN(0x8012FCF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4316));
    R(0) = R(0) & 0x40000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8012FD5C; }
    R(4) = (0 + 325);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FD1Cu, 0x80057E70u, 0);
    R(3) = (int16_t)ld16(base, (R(31) + 4440));
    R(0) = (0 + 0);
    R(4) = (0 + 0x80320000u);
    R(6) = (R(31) + 4428);
    R(3) = -(int32_t)R(3);
    st16(base, (f + 8), R(0));
    R(4) = (R(4) + 19928);
    R(7) = (f + 8);
    st16(base, (f + 10), R(0));
    R(5) = (0 + 0);
    R(8) = (0 + 0);
    st16(base, (f + 12), R(3));
    R(3) = ld8(base, (R(31) + 909));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8012FD58u, 0x8008FB60u, 0);
    goto L_8012FE3C;
L_8012FD5C:;
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4412); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    R(0) = ld32(base, (R(3) + 4416));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FDE0; }
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FD98; }
    R(4) = (0 + 1);
    goto L_8012FDA8;
L_8012FD98:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = (0 + 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FDA8; }
    { uint32_t ea_ = (R(2) + -22696); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_8012FDA8:;
    R(3) = ld32(base, (R(13) + -22160));
    R(5) = (f + 16);
    R(6) = ld8(base, (R(31) + 911));
    GM_CALLV(0x8012FDB8u, 0x800D2CF0u, 0);
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 3);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8012FDCCu, 0x80078410u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 329);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FDDCu, 0x80057E70u, 0);
    goto L_8012FE3C;
L_8012FDE0:;
    R(0) = ld32(base, (R(3) + 4240));
    { uint32_t ea_ = (R(2) + -22780); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FDF8; }
    { uint32_t ea_ = (R(2) + -22584); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_8012FE04;
L_8012FDF8:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8012FE04; }
    { uint32_t ea_ = (R(2) + -22696); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_8012FE04:;
    R(3) = ld32(base, (R(13) + -22160));
    R(5) = (f + 16);
    R(6) = ld8(base, (R(31) + 911));
    R(4) = (0 + 4);
    GM_CALLV(0x8012FE18u, 0x800D2CF0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 357);
    R(5) = (0 + 0);
    GM_CALLV(0x8012FE28u, 0x80057E70u, 0);
    R(3) = ld32(base, (R(13) + -22704));
    R(4) = (0 + 2);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8012FE3Cu, 0x80078410u, 0);
L_8012FE3C:;
    R(0) = lr;
}

/* dAcPy_c::setSwimAction_FireBall (fn_80131790, 220 bytes) */
static void py_setSwimAction_FireBall_31790(GM_CTX) {
    GM_FN(0x80131790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 3);
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st32(base, (R(3) + 5284), R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6144);
    st8(base, (R(3) + 8289), R(4));
    if ((!CR_BIT(ctx, 1))) { goto L_801317F0; }
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 32);
    { uint32_t ea_ = (R(5) + 428); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 432); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801317ECu, ctx->ctr, 0);
    goto L_8013181C;
L_801317F0:;
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 31);
    { uint32_t ea_ = (R(5) + 416); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 420); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013181Cu, ctx->ctr, 0);
L_8013181C:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x80131834u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013184Cu, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 840));
    st16(base, (R(31) + 258), R(3));
    st8(base, (R(31) + 10188), R(0));
    R(0) = lr;
}

/* dAcPy_c::SwimAction_FireBall (fn_80131870, 288 bytes) */
static void py_SwimAction_FireBall_31870(GM_CTX) {
    GM_FN(0x80131870); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80131888u, 0x80130340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013197C; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_801318A8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801318A4u, 0x80131990u, 0);
    goto L_801318C0;
L_801318A8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 59);
    GM_CALLV(0x801318B4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x801318C0u, 0x80130F40u, 0);
L_801318C0:;
    R(0) = ld8(base, (R(31) + 8289));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801318D8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80131908; }
    goto L_8013197C;
L_801318D8:;
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -26124); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x801318E8u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013197C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x801318FCu, 0x8013BB90u, 0);
    R(0) = (0 + 1);
    st8(base, (R(31) + 8289), R(0));
    goto L_8013197C;
L_80131908:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80131910u, 0x8013B9C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80131924; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80131920u, 0x80131790u, 0);
    goto L_8013197C;
L_80131924:;
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80131930u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013197C; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((!CR_BIT(ctx, 2))) { goto L_80131954; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x80131950u, 0x80130DA0u, 0);
    goto L_8013197C;
L_80131954:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80131970; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8013196Cu, 0x80130B20u, 0);
    goto L_8013197C;
L_80131970:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 1);
    GM_CALLV(0x8013197Cu, 0x80130500u, 0);
L_8013197C:;
    R(0) = lr;
}

/* dAcPy_c::setIvyHangEffect (fn_80132340, 244 bytes) */
static void py_setIvyHangEffect_32340(GM_CTX) {
    GM_FN(0x80132340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 11);
    R(4) = (f + 56);
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x80132370u, ctx->ctr, 0);
    R(3) = (f + 56);
    R(4) = (f + 44);
    GM_CALLV(0x8013237Cu, 0x8016F130u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (f + 56);
    R(5) = (0 + 14);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 80));
    ctx->ctr = R(12);
    GM_CALLV(0x80132398u, ctx->ctr, 0);
    R(3) = (f + 56);
    R(4) = (f + 32);
    GM_CALLV(0x801323A4u, 0x8016F130u, 0);
    { uint32_t ea_ = (f + 52); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0x80320000u);
    { uint32_t ea_ = (f + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(31) + 7328);
    { uint32_t ea_ = (f + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (R(5) + 20112);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    { uint32_t ea_ = (f + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22812); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    R(7) = (f + 20);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[3].d); }
    R(6) = (0 + 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(8) = (0 + 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[4].d); }
    R(9) = (0 + 0);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d * ctx->f[5].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(3) = ld8(base, (R(31) + 909));
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (int8_t)R(3);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80132420u, 0x8008FBA0u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_Vine (fn_801327F0, 644 bytes) */
static void py_initializeState_Vine_327f0(GM_CTX) {
    GM_FN(0x801327F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 2);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013280Cu, 0x80147250u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 51);
    GM_CALLV(0x80132818u, 0x80056C70u, 0);
    R(0) = ld8(base, (R(31) + 4149));
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(31) + 7324), R(3));
    if ((!CR_BIT(ctx, 2))) { goto L_80132858; }
    R(3) = (0 + 0x10000u);
    R(0) = (R(3) + -32768);
    st16(base, (R(31) + 7320), R(0));
    goto L_8013285C;
L_80132858:;
    st16(base, (R(31) + 7320), R(3));
L_8013285C:;
    R(4) = ld32(base, (R(31) + 5280));
    R(0) = ld8(base, (R(31) + 680));
    R(3) = (int16_t)ld16(base, (R(31) + 7320));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) | 0x1u;
    st16(base, (R(31) + 258), R(3));
    st8(base, (R(31) + 680), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132898; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80132898; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    if ((CR_BIT(ctx, 2))) { goto L_801329EC; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    if ((CR_BIT(ctx, 2))) { goto L_80132A2C; }
    goto L_80132A60;
L_80132898:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 28);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801328B4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801328D4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013296C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_801329A4; }
    goto L_80132A60;
L_801328D4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 290);
    R(5) = (0 + 0);
    GM_CALLV(0x801328E4u, 0x80057E70u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013292C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 57);
    { uint32_t ea_ = (R(5) + 728); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013291Cu, ctx->ctr, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5284), R(0));
    st32(base, (R(31) + 5292), R(0));
    goto L_80132A60;
L_8013292C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 58);
    { uint32_t ea_ = (R(5) + 740); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 744); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80132958u, ctx->ctr, 0);
    R(3) = (0 + 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(3));
    st32(base, (R(31) + 5292), R(0));
    goto L_80132A60;
L_8013296C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 52);
    { uint32_t ea_ = (R(5) + 668); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 672); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80132998u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    goto L_80132A60;
L_801329A4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 313);
    R(5) = (0 + 0);
    GM_CALLV(0x801329B4u, 0x80057E70u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 52);
    { uint32_t ea_ = (R(5) + 668); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 672); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801329E0u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    goto L_80132A60;
L_801329EC:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 58);
    { uint32_t ea_ = (R(5) + 740); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 744); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80132A18u, ctx->ctr, 0);
    R(3) = (0 + 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(3));
    st32(base, (R(31) + 5292), R(0));
    goto L_80132A60;
L_80132A2C:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 52);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 668); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80132A58u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
L_80132A60:;
    R(0) = lr;
}

/* dAcPy_c::calcVineSpeed (fn_80132A80, 496 bytes) */
static void py_calcVineSpeed_32a80(GM_CTX) {
    GM_FN(0x80132A80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132ABC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80132ABC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80132ADC; }
    goto L_80132B08;
L_80132ABC:;
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80132AC4u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132AD4; }
    { uint32_t ea_ = (R(2) + -22692); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132B08;
L_80132AD4:;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132B08;
L_80132ADC:;
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80132AE4u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132AFC; }
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 100); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132B08;
L_80132AFC:;
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 96); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80132B08:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80132B18u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132B3C; }
    R(3) = ld32(base, (R(31) + 4312));
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132B54; }
    R(0) = R(3) & 0x10000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132B54; }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[31].d); }
    goto L_80132B54;
L_80132B3C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132B44u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132B54; }
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80132B54:;
    R(0) = ld32(base, (R(31) + 696));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[31].d); }
    if ((CR_BIT(ctx, 2))) { goto L_80132B7C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80132BC0; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80132BF0; }
    goto L_80132C0C;
L_80132B7C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132B84u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132B94; }
    { uint32_t ea_ = (R(2) + -22720); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132B98;
L_80132B94:;
    { uint32_t ea_ = (R(2) + -22812); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80132B98:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132BA0u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132BB8; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132BB0u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132C0C; }
L_80132BB8:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132C0C;
L_80132BC0:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132BC8u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132BE0; }
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 108); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132C0C;
L_80132BE0:;
    R(3) = (0 + 0x80320000u);
    R(3) = (R(3) + 21312);
    { uint32_t ea_ = (R(3) + 104); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132C0C;
L_80132BF0:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132BF8u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132C08; }
    { uint32_t ea_ = (R(2) + -22464); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80132C0C;
L_80132C08:;
    { uint32_t ea_ = (R(2) + -22460); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80132C0C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132C14u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132C34; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80132C54; }
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    goto L_80132C54;
L_80132C34:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132C3Cu, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132C54; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80132C54; }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[31].d); }
L_80132C54:;
    R(0) = lr;
}

/* dAcPy_c::checkVineEnd (fn_80132C70, 204 bytes) */
static void py_checkVineEnd_32c70(GM_CTX) {
    GM_FN(0x80132C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4312));
    R(0) = R(0) & 0x2000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132CAC; }
    R(0) = ld32(base, (R(3) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132D24; }
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80132CA4u, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132D24; }
L_80132CAC:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80132CC4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 4312));
    st16(base, (R(31) + 258), R(3));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80132CFC; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 3);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24236);
    ctx->ctr = R(12);
    GM_CALLV(0x80132CF4u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80132D28;
L_80132CFC:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80132D1Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_80132D28;
L_80132D24:;
    R(3) = (0 + 0);
L_80132D28:;
    R(0) = lr;
}

/* dAcPy_c::setVineWalkSE (fn_80132D40, 176 bytes) */
static void py_setVineWalkSE_32d40(GM_CTX) {
    GM_FN(0x80132D40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22784); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 10852));
    R(3) = (R(4) + 40);
    GM_CALLV(0x80132D64u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132D84; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22588); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x80132D7Cu, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132DDC; }
L_80132D84:;
    R(0) = ld32(base, (R(31) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132DA4; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80132DB8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80132DCC; }
    goto L_80132DDC;
L_80132DA4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 291);
    R(5) = (0 + 0);
    GM_CALLV(0x80132DB4u, 0x80057E70u, 0);
    goto L_80132DDC;
L_80132DB8:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 308);
    R(5) = (0 + 0);
    GM_CALLV(0x80132DC8u, 0x80057E70u, 0);
    goto L_80132DDC;
L_80132DCC:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 201);
    R(5) = (0 + 0);
    GM_CALLV(0x80132DDCu, 0x80057E70u, 0);
L_80132DDC:;
    R(0) = lr;
}

/* dAcPy_c::VineActionIvy (fn_80132DF0, 360 bytes) */
static void py_VineActionIvy_32df0(GM_CTX) {
    GM_FN(0x80132DF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    GM_CALLV(0x80132E10u, 0x801396C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132F44; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    R(5) = (0 + 1);
    GM_CALLV(0x80132E28u, 0x800579C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132E34; }
    goto L_80132F44;
L_80132E34:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80132E3Cu, 0x80132C70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132F44; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80132E4Cu, 0x80132A80u, 0);
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132E7C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80132E64u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132F44; }
    R(3) = ld32(base, (R(31) + 5292));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 5292), R(0));
    goto L_80132F44;
L_80132E7C:;
    { uint32_t ea_ = (R(31) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80132E98; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((CR_BIT(ctx, 2))) { goto L_80132F14; }
L_80132E98:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80132EA0u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132EB0; }
    { uint32_t ea_ = (R(2) + -22456); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    goto L_80132EB4;
L_80132EB0:;
    { uint32_t ea_ = (R(2) + -22692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
L_80132EB4:;
    { uint32_t ea_ = (R(31) + 236); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80132EC8; }
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
L_80132EC8:;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 56);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[3].u = ctx->f[2].u;
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80132EE8u, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 696));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132F44; }
    R(0) = ld32(base, (R(31) + 7324));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80132F44; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80132F08u, 0x80132340u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80132F10u, 0x80132D40u, 0);
    goto L_80132F44;
L_80132F14:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 58);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 740); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 744); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80132F3Cu, ctx->ctr, 0);
    R(0) = (0 + 3);
    st32(base, (R(31) + 7324), R(0));
L_80132F44:;
    R(0) = lr;
}

/* dAcPy_c::executeState_Vine (fn_801335D0, 112 bytes) */
static void py_executeState_Vine_335d0(GM_CTX) {
    GM_FN(0x801335D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 73);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801335ECu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 74);
    GM_CALLV(0x801335F8u, 0x80056CB0u, 0);
    R(3) = ld32(base, (R(31) + 7324));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013360C; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 7324), R(0));
L_8013360C:;
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20144);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x80133628u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Vine (fn_80133A60, 124 bytes) */
static void py_finalizeState_Vine_33a60(GM_CTX) {
    GM_FN(0x80133A60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x80133A84u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 51);
    GM_CALLV(0x80133A98u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x80133AA4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 73);
    GM_CALLV(0x80133AB0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 74);
    GM_CALLV(0x80133ABCu, 0x80056CB0u, 0);
    R(0) = ld8(base, (R(31) + 680));
    R(0) = R(0) & 0xFEu;
    st8(base, (R(31) + 680), R(0));
    R(0) = lr;
}

/* dAcPy_c::setShakeIce (fn_801393D0, 72 bytes) */
static void py_setShakeIce_393d0(GM_CTX) {
    GM_FN(0x801393D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 7);
    ctx->f[31].u = ctx->f[1].u;
    R(31) = R(3) |R(3);
    GM_CALLV(0x801393F4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80139400; }
    { uint32_t ea_ = (R(31) + 10860); stfs(base, ea_, ctx->f[31].d); }
L_80139400:;
    R(0) = lr;
}

/* dAcPy_c::getIceDrawPos (fn_80139420, 52 bytes) */
static void py_getIceDrawPos_39420(GM_CTX) {
    { uint32_t ea_ = (R(4) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 10864); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 10868); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(4) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 10860); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 0); stfs(base, ea_, ctx->f[0].d); }
}

/* dAcPy_c::fn_801395a0 (fn_80139460, 64 bytes) */
static void py_fn_801395a0_39460(GM_CTX) {
    GM_FN(0x80139460); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 3);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013947Cu, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(2) + -30776); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013948Cu, 0x801396C0u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_IceDamage (fn_801394A0, 288 bytes) */
static void py_initializeState_IceDamage_394a0(GM_CTX) {
    GM_FN(0x801394A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 46);
    R(0) = (0 + 300);
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 5288), R(0));
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801394E8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 126);
    GM_CALLV(0x801394F4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x80139500u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x8013950Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 7);
    GM_CALLV(0x80139518u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    GM_CALLV(0x80139524u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x80139530u, 0x80056C70u, 0);
    R(4) = R(31) |R(31);
    R(6) = (R(31) + 172);
    R(3) = (0 + 415);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8013954Cu, 0x80064680u, 0);
    R(0) = ld32(base, (R(3) + 0));
    R(5) = (0 + 4);
    st32(base, (R(31) + 4236), R(0));
    R(6) = (0 + 0);
    R(0) = ld8(base, (R(31) + 909));
    R(7) = (0 + 0);
    R(3) = ld32(base, (R(13) + -22136));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x80139570u, 0x800D8BB0u, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 5);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[2].u = ctx->f[1].u;
    R(12) = ld32(base, (R(12) + 92));
    ctx->f[3].u = ctx->f[1].u;
    ctx->ctr = R(12);
    GM_CALLV(0x80139594u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 132));
    ctx->ctr = R(12);
    GM_CALLV(0x801395ACu, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_IceDamage (fn_801395C0, 124 bytes) */
static void py_finalizeState_IceDamage_395c0(GM_CTX) {
    GM_FN(0x801395C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 126);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 10860); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x801395E4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 122);
    GM_CALLV(0x801395F0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 6);
    GM_CALLV(0x801395FCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 7);
    GM_CALLV(0x80139608u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    GM_CALLV(0x80139614u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x80139620u, 0x80056CB0u, 0);
    R(0) = (0 + 127);
    st32(base, (R(31) + 4212), R(0));
    R(0) = lr;
}

/* dAcPy_c::executeState_IceDamage (fn_80139640, 120 bytes) */
static void py_executeState_IceDamage_39640(GM_CTX) {
    GM_FN(0x80139640); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 4236));
    GM_CALLV(0x8013965Cu, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80139694; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x80139670u, 0x80056CB0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80139690u, ctx->ctr, 0);
    goto L_801396A4;
L_80139694:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x180000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801396A4; }
    GM_CALLV(0x801396A4u, 0x8014AEF0u, 0);
L_801396A4:;
    R(0) = lr;
}

/* dAcPy_c::clearPropelFlyUpTime (fn_8013C3A0, 76 bytes) */
static void py_clearPropelFlyUpTime_3c3a0(GM_CTX) {
    GM_FN(0x8013C3A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 39);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013C3BCu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C3D8; }
    R(0) = ld32(base, (R(31) + 6084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if ((!CR_BIT(ctx, 1))) { goto L_8013C3D8; }
    R(0) = (0 + 10);
    st32(base, (R(31) + 6084), R(0));
L_8013C3D8:;
    R(0) = lr;
}

/* dAcPy_c::searchDoorActor (fn_8013E850, 204 bytes) */
static void py_searchDoorActor_3e850(GM_CTX) {
    GM_FN(0x8013E850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(2) + -22604); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    goto L_8013E8E0;
L_8013E878:;
    R(6) = ld16(base, (R(3) + 8));
    R(5) = (R(6) + 0x10000u);
    R(0) = (R(5) + -230);
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 1))) { goto L_8013E898; }
    cr_cmp_u(ctx, 0, R(6), 0xE4u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E8E0; }
L_8013E898:;
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013E8E0; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013E8E0; }
    R(0) = ld32(base, (R(3) + 0));
    R(3) = (0 + 1);
    st32(base, (R(31) + 4108), R(0));
    goto L_8013E900;
L_8013E8E0:;
    R(3) = (0 + 2);
    GM_CALLV(0x8013E8E8u, 0x80162DB0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_8013E878; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 4108), R(0));
    R(3) = (0 + 0);
L_8013E900:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoInDoor (fn_8013E920, 264 bytes) */
static void py_initializeState_DemoInDoor_3e920(GM_CTX) {
    GM_FN(0x8013E920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 187);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013E93Cu, 0x80056C70u, 0);
    R(0) = (0 + 255);
    st32(base, (R(31) + 5452), R(0));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (R(4) + 23596);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E964u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 133);
    { uint32_t ea_ = (R(5) + 1640); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1644); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013E990u, ctx->ctr, 0);
    R(0) = ld8(base, (R(31) + 911));
    R(3) = (0 + 0);
    st16(base, (R(31) + 258), R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013E9C0; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22276); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E9BCu, ctx->ctr, 0);
    goto L_8013E9D8;
L_8013E9C0:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22272); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->ctr = R(12);
    GM_CALLV(0x8013E9D8u, ctx->ctr, 0);
L_8013E9D8:;
    R(0) = (0 + 35);
    st32(base, (R(31) + 4212), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013E9E8u, 0x8013E850u, 0);
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8013E9F8u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013EA0C; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013EA14;
L_8013EA0C:;
    R(0) = (0 + 2);
    st32(base, (R(31) + 5208), R(0));
L_8013EA14:;
    R(0) = lr;
}

/* dAcPy_c::executeState_DemoInDoor (fn_8013EA90, 636 bytes) */
static void py_executeState_DemoInDoor_3ea90(GM_CTX) {
    GM_FN(0x8013EA90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = (0 + 0);
    R(0) = ld32(base, (R(3) + 4108));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013EAC4; }
    R(3) = R(0) |R(0);
    GM_CALLV(0x8013EAC0u, 0x80162D00u, 0);
    R(30) = R(3) |R(3);
L_8013EAC4:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013EB08; }
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8013EAE0u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013EAFC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013EAF8u, 0x8013E850u, 0);
    goto L_8013ECF4;
L_8013EAFC:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013EB04u, 0x8004E1A0u, 0);
    goto L_8013ECF4;
L_8013EB08:;
    R(0) = ld32(base, (R(31) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013EB40; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013EB90; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013EBA8; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013EBCC; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8013EC4C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if ((CR_BIT(ctx, 2))) { goto L_8013EC90; }
    goto L_8013ECF4;
L_8013EB40:;
    R(3) = ld32(base, (R(13) + -21056));
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8013EB54u, ctx->ctr, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 1492), R(0));
    R(0) = ld32(base, (R(30) + 1484));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013EB80; }
    R(0) = (0 + 2);
    st32(base, (R(30) + 1484), R(0));
L_8013EB80:;
    R(3) = ld32(base, (R(31) + 5208));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013ECF4;
L_8013EB90:;
    R(0) = ld32(base, (R(30) + 1488));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013EBA4u, 0x8013EA50u, 0);
    goto L_8013ECF4;
L_8013EBA8:;
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8013EBB8u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013EBC8u, 0x8013EA50u, 0);
    goto L_8013ECF4;
L_8013EBCC:;
    R(3) = (R(31) + 5452);
    R(4) = (0 + 0);
    R(5) = (0 + 15);
    GM_CALLV(0x8013EBDCu, 0x8015F3B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 121);
    GM_CALLV(0x8013EBE8u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8013EBFCu, 0x8005D0C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if ((!CR_BIT(ctx, 2))) { goto L_8013EC40; }
    R(3) = ld32(base, (R(31) + 4108));
    R(0) = (0 + 5);
    st32(base, (R(31) + 5208), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    GM_CALLV(0x8013EC1Cu, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(4) = ld32(base, (R(3) + 1484));
    R(0) = (R(4) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013ECF4; }
    R(0) = (0 + 3);
    st32(base, (R(3) + 1484), R(0));
    goto L_8013ECF4;
L_8013EC40:;
    R(0) = (0 + 6);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013ECF4;
L_8013EC4C:;
    R(3) = (R(31) + 5452);
    R(4) = (0 + 0);
    R(5) = (0 + 15);
    GM_CALLV(0x8013EC5Cu, 0x8015F3B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 121);
    GM_CALLV(0x8013EC68u, 0x80056C70u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 640));
    ctx->ctr = R(12);
    GM_CALLV(0x8013EC7Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(0) = (0 + 6);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013ECF4;
L_8013EC90:;
    R(3) = (R(31) + 5452);
    R(4) = (0 + 0);
    R(5) = (0 + 15);
    GM_CALLV(0x8013ECA0u, 0x8015F3B0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 121);
    GM_CALLV(0x8013ECACu, 0x80056C70u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013ECC4u, ctx->ctr, 0);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (int16_t)R(30);
    R(5) = (0 + 10);
    GM_CALLV(0x8013ECD8u, 0x800474E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013ECF4; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8013ECE8u, 0x8005D0D0u, 0);
    st16(base, (R(31) + 258), R(30));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013ECF4u, 0x8004E1A0u, 0);
L_8013ECF4:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoInVine (fn_8013EF50, 132 bytes) */
static void py_initializeState_DemoInVine_3ef50(GM_CTX) {
    GM_FN(0x8013EF50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 3488);
    ctx->f[3].u = ctx->f[2].u;
    R(31) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(4) + 716); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 56);
    R(12) = ld32(base, (R(3) + 0));
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013EF90u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 187);
    GM_CALLV(0x8013EF9Cu, 0x80056CB0u, 0);
    R(4) = (0 + 30);
    R(3) = (0 + 0);
    R(0) = (0 + -32768);
    st32(base, (R(31) + 5212), R(4));
    R(4) = (R(31) + 172);
    st8(base, (R(31) + 840), R(3));
    st16(base, (R(31) + 258), R(0));
    R(3) = ld32(base, (R(13) + -22384));
    GM_CALLV(0x8013EFC0u, 0x800A7690u, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_DemoInVine (fn_8013EFE0, 4 bytes) */
static void py_finalizeState_DemoInVine_3efe0(GM_CTX) {

}

/* dAcPy_c::executeState_DemoInVine (fn_8013EFF0, 268 bytes) */
static void py_executeState_DemoInVine_3eff0(GM_CTX) {
    GM_FN(0x8013EFF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F024; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013F060; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013F08C; }
    goto L_8013F0E8;
L_8013F024:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F0E8; }
    R(0) = ld8(base, (R(31) + 909));
    R(3) = ld32(base, (R(13) + -23020));
    R(4) = (int8_t)R(0);
    GM_CALLV(0x8013F040u, 0x8005D090u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F0E8; }
    R(3) = ld32(base, (R(31) + 5208));
    R(0) = (0 + 30);
    st32(base, (R(31) + 5212), R(0));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013F0E8;
L_8013F060:;
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F0E8; }
    R(3) = ld32(base, (R(13) + -23020));
    GM_CALLV(0x8013F074u, 0x8005D0D0u, 0);
    R(3) = ld32(base, (R(31) + 5208));
    R(0) = (0 + 95);
    st32(base, (R(31) + 5212), R(0));
    R(0) = (R(3) + 1);
    st32(base, (R(31) + 5208), R(0));
    goto L_8013F0E8;
L_8013F08C:;
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8013F0A0u, 0x80132340u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F0A8u, 0x80132D40u, 0);
    R(3) = (R(31) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x8013F0B4u, 0x8006EF40u, 0);
    R(0) = ld32(base, (R(31) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F0E8; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F0C8u, 0x8004E1A0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 24560);
    ctx->ctr = R(12);
    GM_CALLV(0x8013F0E8u, ctx->ctr, 0);
L_8013F0E8:;
    R(0) = lr;
}

/* dAcPy_c::isDoorDemoEnable (fn_8013F100, 188 bytes) */
static void py_isDoorDemoEnable_3f100(GM_CTX) {
    GM_FN(0x8013F100); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 296));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F124u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F134; }
    R(3) = (0 + 0);
    goto L_8013F1A8;
L_8013F134:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8013F13Cu, 0x8005E890u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F1A4; }
    R(12) = ld32(base, (R(31) + 5144));
    R(3) = (R(31) + 5144);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F158u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 18284);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F170u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F1A4; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013F1A4; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(0) = ld32(base, (f + 12));
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013F1A4; }
    R(3) = (0 + 1);
    goto L_8013F1A8;
L_8013F1A4:;
    R(3) = (0 + 0);
L_8013F1A8:;
    R(0) = lr;
}

/* dAcPy_c::setDoorDemo (fn_8013F1C0, 388 bytes) */
static void py_setDoorDemo_3f1c0(GM_CTX) {
    GM_FN(0x8013F1C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    GM_CALLV(0x8013F1E0u, 0x8013F100u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F328; }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0x43300000u);
    R(4) = ld32(base, (R(13) + -21688));
    R(5) = (f + 8);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = (R(2) + -22752); ctx->f[3].u = ld64(base, ea_); }
    R(3) = ld32(base, (f + 28));
    st32(base, (f + 32), R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 36), R(0));
    R(3) = ld32(base, (R(13) + -22208));
    { uint32_t ea_ = (f + 32); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[3].d);
    R(4) = ld8(base, (R(4) + 4622));
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x8013F244u, 0x800CFEA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F328; }
    R(0) = ld32(base, (f + 8));
    st32(base, (R(30) + 1016), R(0));
    R(5) = R(0) & 0xFFu;
    R(4) = ld32(base, (R(13) + -21688));
    R(3) = ld32(base, (R(13) + -22208));
    R(4) = ld8(base, (R(4) + 4622));
    GM_CALLV(0x8013F268u, 0x800CFDE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F278; }
    R(3) = (0 + 0);
    goto L_8013F32C;
L_8013F278:;
    R(3) = ld32(base, (R(13) + -23020));
    R(0) = ld32(base, (R(3) + 92));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F290; }
    R(3) = (0 + 0);
    goto L_8013F32C;
L_8013F290:;
    R(4) = ld32(base, (R(13) + -21688));
    R(6) = (0 + 5);
    R(0) = ld32(base, (R(30) + 1016));
    R(3) = ld32(base, (R(13) + -22208));
    R(4) = ld8(base, (R(4) + 4622));
    R(5) = R(0) & 0xFFu;
    GM_CALLV(0x8013F2ACu, 0x800CFCA0u, 0);
    R(3) = ld32(base, (R(31) + 0));
    R(0) = (0 + 0);
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (R(30) + 4108), R(3));
    { uint32_t ea_ = (R(30) + 1020); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 1024); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 1028); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(30) + 5448), R(0));
    R(3) = ld16(base, (R(31) + 8));
    R(0) = (R(3) + -231);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013F2EC; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 5448), R(0));
L_8013F2EC:;
    R(4) = (0 + 0x80370000u);
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 26416);
    R(5) = (0 + 0);
    GM_CALLV(0x8013F300u, 0x8004E290u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(30) |R(30);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 16924);
    ctx->ctr = R(12);
    GM_CALLV(0x8013F320u, ctx->ctr, 0);
    R(3) = (0 + 1);
    goto L_8013F32C;
L_8013F328:;
    R(3) = (0 + 0);
L_8013F32C:;
    R(0) = lr;
}

/* dAcPy_c::initializeDemoControl (fn_80140590, 72 bytes) */
static void py_initializeDemoControl_40590(GM_CTX) {
    GM_FN(0x80140590); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x801405A8u, 0x8012E5A0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 114);
    GM_CALLV(0x801405B4u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801405C4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801405C4u, 0x8013C3A0u, 0);
L_801405C4:;
    R(0) = lr;
}

/* dAcPy_c::initialVine (fn_80140CC0, 16 bytes) */
static void py_initialVine_40cc0(GM_CTX) {
    R(4) = (0 + 0x80370000u);
    R(5) = (0 + 0);
    R(4) = (R(4) + 26352);
    GM_TAIL(0x8004E290u, 0); return;
}

/* dAcPy_c::setFireBallDamage (fn_80141640, 168 bytes) */
static void py_setFireBallDamage_41640(GM_CTX) {
    GM_FN(0x80141640); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80141668; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80141684; }
    goto L_801416A0;
L_80141668:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 45);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80141680u, ctx->ctr, 0);
    goto L_801416B8;
L_80141684:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 46);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8014169Cu, ctx->ctr, 0);
    goto L_801416B8;
L_801416A0:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 53);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801416B8u, ctx->ctr, 0);
L_801416B8:;
    R(0) = ld8(base, (R(31) + 909));
    R(5) = (0 + 7);
    R(3) = ld32(base, (R(13) + -22136));
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_CALLV(0x801416D4u, 0x800D8BB0u, 0);
    R(0) = lr;
}

/* dAcPy_c::setFlagGetEffect (fn_80143590, 76 bytes) */
static void py_setFlagGetEffect_43590(GM_CTX) {
    GM_FN(0x80143590); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 54);
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x801435BCu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    GM_CALLV(0x801435C8u, 0x801435E0u, 0);
    R(0) = lr;
}

/* dAcPy_c::setFollowEffect (fn_801435E0, 272 bytes) */
static void py_setFollowEffect_435e0(GM_CTX) {
    GM_FN(0x801435E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(30) = R(3) |R(3);
    st32(base, (R(3) + 10232), R(4));
    if ((CR_BIT(ctx, 2))) { goto L_801436D8; }
    R(0) = ld32(base, (R(3) + 4240));
    R(31) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8014361C; }
    R(31) = (0 + 1);
    goto L_80143628;
L_8014361C:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80143628; }
    R(31) = (0 + 2);
L_80143628:;
    R(3) = ld32(base, (R(3) + 10852));
    R(4) = (f + 20);
    R(5) = (0 + 0);
    GM_CALLV(0x80143638u, 0x800D5790u, 0);
    R(4) = ld32(base, (R(30) + 10852));
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 3488);
    R(0) = ld8(base, (R(4) + 338));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    { uint32_t ea_ = (R(3) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld32(base, (R(30) + 10232));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_801436A0; }
    R(5) = (0 + 0x80320000u);
    R(3) = ld8(base, (R(30) + 909));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(30) + 10900);
    R(5) = (R(5) + 21212);
    R(3) = (int8_t)R(3);
    R(5) = ld32(base, (R(5) + R(0)));
    R(7) = (f + 20);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x8014369Cu, 0x8008FCD0u, 0);
    goto L_801436D8;
L_801436A0:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_801436D8; }
    R(5) = (0 + 0x80320000u);
    R(3) = ld8(base, (R(30) + 909));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = (R(30) + 10900);
    R(5) = (R(5) + 21288);
    R(3) = (int8_t)R(3);
    R(5) = ld32(base, (R(5) + R(0)));
    R(7) = (f + 20);
    R(9) = (f + 8);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x801436D8u, 0x8008FBF0u, 0);
L_801436D8:;
    R(0) = lr;
}


/* dAcPy_c::initializeState_SpinHipAttack (fn_80126970, 264 bytes) */
static void py_initializeState_SpinHipAttack_26970(GM_CTX) {
    GM_FN(0x80126970); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(4) = (0 + 75);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    R(30) = R(3) |R(3);
    st32(base, (R(3) + 5284), R(31));
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(5) + 944); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 948); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x801269BCu, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 31);
    GM_CALLV(0x801269C8u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 168);
    GM_CALLV(0x801269D4u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 143);
    GM_CALLV(0x801269E0u, 0x80056C70u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 43);
    GM_CALLV(0x801269ECu, 0x80056C70u, 0);
    R(3) = (R(30) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x801269F8u, 0x8005E3B0u, 0);
    R(0) = ld32(base, (R(30) + 5280));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(30) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80126A30; }
    R(3) = (0 + 0x802F0000u);
    st32(base, (R(30) + 5292), R(31));
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 280); stfs(base, ea_, ctx->f[1].d); }
    goto L_80126A44;
L_80126A30:;
    { uint32_t ea_ = (R(2) + -22820); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    st32(base, (R(30) + 5292), R(0));
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 280); stfs(base, ea_, ctx->f[0].d); }
L_80126A44:;
    R(3) = (0 + 4096);
    R(0) = (0 + 10);
    st16(base, (R(30) + 6080), R(3));
    R(3) = R(30) |R(30);
    R(4) = (0 + 2);
    st32(base, (R(30) + 5288), R(0));
    GM_CALLV(0x80126A60u, 0x80147250u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_SpinHipAttack (fn_80126A80, 1032 bytes) */
static void py_executeState_SpinHipAttack_26a80(GM_CTX) {
    GM_FN(0x80126A80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 33);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80126AA0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 31);
    GM_CALLV(0x80126AACu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80126ABC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80126ABCu, 0x80141F40u, 0);
L_80126ABC:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126ADC; }
    R(0) = ld32(base, (R(31) + 4316));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80126ADC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80126ADCu, 0x8012FB10u, 0);
L_80126ADC:;
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_80126B1C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80126AF0u, 0x8012DC60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126B1C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x80126B18u, ctx->ctr, 0);
    goto L_80126E70;
L_80126B1C:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80126B34; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80126DBC; }
    goto L_80126E40;
L_80126B34:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 281);
    R(5) = (0 + 0);
    GM_CALLV(0x80126B44u, 0x80057F60u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126B5C; }
    { uint32_t ea_ = (R(2) + -30752); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    goto L_80126B74;
L_80126B5C:;
    R(4) = (0 + 0x802F0000u);
    { uint32_t ea_ = (R(2) + -22816); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(4) + 22284);
    R(3) = (R(31) + 280);
    { uint32_t ea_ = (R(4) + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80126B74u, 0x8015F470u, 0);
L_80126B74:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 964));
    ctx->ctr = R(12);
    GM_CALLV(0x80126B88u, ctx->ctr, 0);
    { uint32_t ea_ = (R(3) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 170);
    GM_CALLV(0x80126B9Cu, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x10000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126BB4; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80126BB4u, 0x80056CB0u, 0);
L_80126BB4:;
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x40000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126BDC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(3) = (0 + 4096);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = R(0) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(31) + 6080), R(3));
    st32(base, (R(31) + 4308), R(0));
L_80126BDC:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126D0C; }
    R(0) = ld32(base, (R(31) + 4320));
    R(0) = R(0) & 0x40000000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80126D0C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 7);
    R(12) = ld32(base, (R(12) + 1084));
    ctx->ctr = R(12);
    GM_CALLV(0x80126C0Cu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 283);
    R(5) = (0 + 0);
    GM_CALLV(0x80126C1Cu, 0x80057E70u, 0);
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x100u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126C4C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 17820);
    ctx->ctr = R(12);
    GM_CALLV(0x80126C48u, ctx->ctr, 0);
    goto L_80126E70;
L_80126C4C:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(30) = (int16_t)ld16(base, (R(31) + 6080));
    R(12) = ld32(base, (R(12) + 912));
    ctx->ctr = R(12);
    GM_CALLV(0x80126C64u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80126C74; }
    st16(base, (R(31) + 6080), R(30));
    goto L_80126E70;
L_80126C74:;
    R(0) = (0 + 1);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80126C94u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(5) + 956); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 76);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 960); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80126CC4u, ctx->ctr, 0);
    R(0) = (0 + 20);
    st32(base, (R(31) + 5288), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 31);
    GM_CALLV(0x80126CD8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 43);
    GM_CALLV(0x80126CE4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80126CF0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 32);
    GM_CALLV(0x80126CFCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 33);
    GM_CALLV(0x80126D08u, 0x80056C70u, 0);
    goto L_80126E70;
L_80126D0C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80126D14u, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126D68; }
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126D68; }
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126D44; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
L_80126D44:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25136);
    ctx->ctr = R(12);
    GM_CALLV(0x80126D64u, ctx->ctr, 0);
    goto L_80126E70;
L_80126D68:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x8000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80126D88; }
    R(3) = (R(31) + 6080);
    R(4) = (0 + 0);
    R(5) = (0 + 4096);
    GM_CALLV(0x80126D84u, 0x8015F340u, 0);
    goto L_80126D98;
L_80126D88:;
    R(3) = (R(31) + 6080);
    R(4) = (0 + 8192);
    R(5) = (0 + 1024);
    GM_CALLV(0x80126D98u, 0x8015F340u, 0);
L_80126D98:;
    R(4) = (int16_t)ld16(base, (R(31) + 258));
    R(3) = R(31) |R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 6080));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + 258), R(0));
    GM_CALLV(0x80126DB0u, 0x801268F0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80126DB8u, 0x8013D060u, 0);
    goto L_80126E40;
L_80126DBC:;
    R(3) = (R(31) + 6080);
    R(4) = (0 + 0);
    R(5) = (0 + 512);
    GM_CALLV(0x80126DCCu, 0x8015F340u, 0);
    R(4) = (int16_t)ld16(base, (R(31) + 258));
    R(3) = R(31) |R(31);
    R(0) = (int16_t)ld16(base, (R(31) + 6080));
    R(0) = R(4) + R(0);
    st16(base, (R(31) + 258), R(0));
    GM_CALLV(0x80126DE4u, 0x80057AD0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126E70; }
    R(0) = ld32(base, (R(31) + 5288));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80126E1C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x80126E04u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80126E1C; }
    { uint32_t ea_ = (R(31) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80126E40; }
L_80126E1C:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23596);
    ctx->ctr = R(12);
    GM_CALLV(0x80126E3Cu, ctx->ctr, 0);
    goto L_80126E70;
L_80126E40:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x80126E4Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80126E70; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x80126E60u, 0x80056CB0u, 0);
    { uint32_t ea_ = (R(31) + 5296); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5300); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
L_80126E70:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_SpinHipAttack (fn_80126E90, 176 bytes) */
static void py_finalizeState_SpinHipAttack_26e90(GM_CTX) {
    GM_FN(0x80126E90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 43);
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st16(base, (R(3) + 6080), R(0));
    GM_CALLV(0x80126EB4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 31);
    GM_CALLV(0x80126EC0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 32);
    GM_CALLV(0x80126ECCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 33);
    GM_CALLV(0x80126ED8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x80126EE4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80126EF0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80126EFCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    GM_CALLV(0x80126F08u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80126F14u, 0x80056CB0u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x80126F20u, 0x8005E460u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80126F2Cu, 0x80147250u, 0);
    R(0) = lr;
}

/* dAcPy_c::initializeState_SitJump (fn_80129CA0, 256 bytes) */
static void py_initializeState_SitJump_29ca0(GM_CTX) {
    GM_FN(0x80129CA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 155);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80129CBCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x80129CC8u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x80129CD4u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80129CE0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x80129CECu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80129CF8u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 15);
    GM_CALLV(0x80129D04u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x80129D10u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x80129D1Cu, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 5280));
    R(3) = ld8(base, (R(31) + 840));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st8(base, (R(31) + 10188), R(3));
    { uint32_t ea_ = (R(31) + 244); stfs(base, ea_, ctx->f[3].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80129D48; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80129D44u, 0x80127FC0u, 0);
    goto L_80129D8C;
L_80129D48:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    R(4) = (0 + 119);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1472); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1476); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80129D70u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80129D88u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
L_80129D8C:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_SitJump (fn_80129DA0, 252 bytes) */
static void py_finalizeState_SitJump_29da0(GM_CTX) {
    GM_FN(0x80129DA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    st16(base, (R(3) + 256), R(0));
    R(4) = ld8(base, (R(3) + 840));
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x80129DD0u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80129DE0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 72);
    GM_CALLV(0x80129DECu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x80129DF8u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x80129E04u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x80129E10u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 158);
    GM_CALLV(0x80129E1Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 159);
    GM_CALLV(0x80129E28u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 136);
    GM_CALLV(0x80129E34u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x80129E40u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 15);
    GM_CALLV(0x80129E4Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x80129E58u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 161);
    GM_CALLV(0x80129E64u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80129E70u, 0x80056CB0u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 3);
    GM_CALLV(0x80129E7Cu, 0x8005E460u, 0);
    R(3) = (R(31) + 3748);
    R(4) = (0 + 4);
    GM_CALLV(0x80129E88u, 0x8005E460u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_SitJump (fn_80129EA0, 340 bytes) */
static void py_executeState_SitJump_29ea0(GM_CTX) {
    GM_FN(0x80129EA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80129EB8u, 0x8004C480u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1100));
    ctx->ctr = R(12);
    GM_CALLV(0x80129ECCu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80129ED4u, 0x8004B730u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80129EDCu, 0x8004C310u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 10);
    GM_CALLV(0x80129EE8u, 0x80056C70u, 0);
    R(3) = ld32(base, (R(13) + -21688));
    R(0) = ld8(base, (R(3) + 4620));
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if ((!CR_BIT(ctx, 2))) { goto L_80129F58; }
    R(0) = ld8(base, (R(3) + 4621));
    cr_cmp_u(ctx, 0, R(0), 0x14u);
    if ((!CR_BIT(ctx, 2))) { goto L_80129F58; }
    R(0) = ld32(base, (R(31) + 4312));
    R(0) = R(0) & 0x1000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80129F58; }
    R(0) = ld32(base, (R(31) + 4320));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80129F58; }
    { uint32_t ea_ = (R(31) + 4152); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80129F40; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    goto L_80129F50;
L_80129F40:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_80129F50:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
L_80129F58:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80129F60u, 0x801278E0u, 0);
    { uint32_t ea_ = (R(31) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80129FE0; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 170);
    GM_CALLV(0x80129F7Cu, 0x80056CB0u, 0);
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80129F84u, 0x8005E830u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129FE0; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80129F94u, 0x80047F10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80129FE0; }
    { uint32_t ea_ = (R(31) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80310000u);
    R(3) = (R(3) + -30288);
    R(6) = (0 + 0);
    R(0) = (0 + 1);
    st32(base, (f + 8), R(3));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (R(4) + 23660);
    R(5) = (f + 8);
    st32(base, (f + 16), R(6));
    st32(base, (f + 20), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80129FE0u, ctx->ctr, 0);
L_80129FE0:;
    R(0) = lr;
}

/* dAcPy_c::getHangBcOffsetY (fn_80132530, 68 bytes) */
static void py_getHangBcOffsetY_32530(GM_CTX) {
    R(0) = ld32(base, (R(3) + 5332));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80132544; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8013255C; }
L_80132544:;
    R(0) = ld32(base, (R(3) + 4240));
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 20068);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    return;
L_8013255C:;
    R(0) = ld32(base, (R(3) + 4240));
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 20096);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
}

/* dAcPy_c::setCatchRopeSE (fn_80135E70, 120 bytes) */
static void py_setCatchRopeSE_35e70(GM_CTX) {
    GM_FN(0x80135E70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 7660));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80135E98; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80135EAC; }
L_80135E98:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 295);
    R(5) = (0 + 0);
    GM_CALLV(0x80135EA8u, 0x80057E70u, 0);
    goto L_80135EB8;
L_80135EAC:;
    R(4) = (0 + 299);
    R(5) = (0 + 0);
    GM_CALLV(0x80135EB8u, 0x80057E70u, 0);
L_80135EB8:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 28);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80135ED4u, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::setRopeHasigoSE (fn_80135F50, 104 bytes) */
static void py_setRopeHasigoSE_35f50(GM_CTX) {
    GM_FN(0x80135F50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22784); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 10852));
    R(3) = (R(4) + 40);
    GM_CALLV(0x80135F74u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80135F94; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22588); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x80135F8Cu, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80135FA4; }
L_80135F94:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 221);
    R(5) = (0 + 0);
    GM_CALLV(0x80135FA4u, 0x80057E70u, 0);
L_80135FA4:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_TarzanRope (fn_80136190, 428 bytes) */
static void py_initializeState_TarzanRope_36190(GM_CTX) {
    GM_FN(0x80136190); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 151);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801361ACu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x801361B8u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 54);
    GM_CALLV(0x801361C4u, 0x80056C70u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(2) + -22432); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 284); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 7664); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1068));
    ctx->ctr = R(12);
    GM_CALLV(0x801361FCu, ctx->ctr, 0);
    R(0) = ld32(base, (R(31) + 5280));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013621C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80136290; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_801362B4; }
    goto L_80136328;
L_8013621C:;
    R(4) = ld8(base, (R(31) + 840));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80136228u, 0x80047520u, 0);
    st16(base, (R(31) + 258), R(3));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(5) + 560); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 43);
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 564); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80136258u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 5384));
    R(0) = ld8(base, (R(3) + 32));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80136274; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 7660), R(0));
    goto L_8013627C;
L_80136274:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 7660), R(0));
L_8013627C:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 5284), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013628Cu, 0x80135E70u, 0);
    goto L_80136328;
L_80136290:;
    R(3) = (0 + -32768);
    R(0) = (0 + 2);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 7660), R(0));
    GM_CALLV(0x801362A8u, 0x80136EA0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801362B0u, 0x80135E70u, 0);
    goto L_80136328;
L_801362B4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 54);
    GM_CALLV(0x801362C0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x801362C8u, 0x80135FC0u, 0);
    R(0) = (0 + -32768);
    st16(base, (R(31) + 258), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 62);
    { uint32_t ea_ = (R(5) + 788); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 792); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x801362FCu, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 34);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80136318u, ctx->ctr, 0);
    R(3) = (0 + 2);
    R(0) = (0 + 5);
    st32(base, (R(31) + 7660), R(3));
    st32(base, (R(31) + 5284), R(0));
L_80136328:;
    R(0) = lr;
}

/* dAcPy_c::finalizeState_TarzanRope (fn_80136340, 124 bytes) */
static void py_finalizeState_TarzanRope_36340(GM_CTX) {
    GM_FN(0x80136340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 151);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013635Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 127);
    GM_CALLV(0x80136368u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 54);
    GM_CALLV(0x80136374u, 0x80056CB0u, 0);
    R(3) = (R(31) + 5372);
    GM_CALLV(0x8013637Cu, 0x800D2200u, 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(31) + 10860); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 10864); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(31) + 256), R(0));
    st16(base, (R(31) + 260), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1072));
    ctx->ctr = R(12);
    GM_CALLV(0x801363A8u, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::setTarzanRopeJump (fn_801363C0, 644 bytes) */
static void py_setTarzanRopeJump_363c0(GM_CTX) {
    GM_FN(0x801363C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x801363ECu, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013640C; }
    R(3) = (R(31) + 3748);
    GM_CALLV(0x801363FCu, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013640C; }
    R(3) = (0 + 0);
    goto L_80136620;
L_8013640C:;
    R(0) = ld32(base, (R(31) + 4308));
    { uint32_t ea_ = (R(2) + -30776); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    { uint32_t ea_ = (R(2) + -22824); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 2))) { goto L_801364F8; }
    { uint32_t ea_ = (R(31) + 5392); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    R(3) = (R(31) + 3748);
    { uint32_t ea_ = (R(31) + 5396); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[30].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80136438u, 0x8005E510u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013644C; }
    { uint32_t ea_ = (R(2) + -22692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d - ctx->f[0].d);
    goto L_80136464;
L_8013644C:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136454u, 0x8005E520u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136464; }
    { uint32_t ea_ = (R(2) + -22692); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d + ctx->f[0].d);
L_80136464:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80136498; }
    { uint32_t ea_ = (R(2) + -22680); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80136484; }
    ctx->f[30].u = ctx->f[0].u;
    goto L_801364E8;
L_80136484:;
    { uint32_t ea_ = (R(2) + -22708); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801364E8; }
    ctx->f[30].u = ctx->f[0].u;
    goto L_801364E8;
L_80136498:;
    if ((!CR_BIT(ctx, 1))) { goto L_801364C4; }
    { uint32_t ea_ = (R(2) + -22804); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_801364B0; }
    ctx->f[30].u = ctx->f[0].u;
    goto L_801364E8;
L_801364B0:;
    { uint32_t ea_ = (R(2) + -22812); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801364E8; }
    ctx->f[30].u = ctx->f[0].u;
    goto L_801364E8;
L_801364C4:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x801364CCu, 0x80057650u, 0);
    R(0) = ld8(base, (R(31) + 840));
    R(4) = (0 + 0x80430000u);
    R(4) = (R(4) + -18368);
    { uint32_t ea_ = (R(3) + 0); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d * ctx->f[1].d);
L_801364E8:;
    { uint32_t ea_ = (R(31) + 5396); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 5392); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[31].d); }
L_801364F8:;
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) |R(31);
    ctx->f[2].u = ctx->f[30].u;
    GM_CALLV(0x80136508u, 0x801396C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136568; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 29);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013652Cu, ctx->ctr, 0);
    R(4) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80136558; }
    R(0) = R(4) ^ 0x1u;
    st8(base, (R(31) + 840), R(0));
L_80136558:;
    R(0) = (0 + 10);
    st32(base, (R(31) + 4204), R(0));
    R(3) = (0 + 1);
    goto L_80136620;
L_80136568:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136570u, 0x8005E6F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013661C; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 29);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80136594u, ctx->ctr, 0);
    R(4) = ld8(base, (R(31) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801365C0; }
    R(0) = R(4) ^ 0x1u;
    st8(base, (R(31) + 840), R(0));
L_801365C0:;
    R(0) = (0 + 10);
    st32(base, (R(31) + 4204), R(0));
    R(5) = (0 + 0x80310000u);
    R(4) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[30].d); }
    R(0) = (0 + 1);
    R(5) = (R(5) + -30288);
    R(3) = R(31) |R(31);
    st32(base, (f + 24), R(5));
    R(4) = (R(4) + 23660);
    R(5) = (f + 24);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[31].d); }
    st32(base, (f + 32), R(0));
    st32(base, (f + 36), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x80136608u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 136);
    GM_CALLV(0x80136614u, 0x80056C70u, 0);
    R(3) = (0 + 1);
    goto L_80136620;
L_8013661C:;
    R(3) = (0 + 0);
L_80136620:;
    R(0) = lr;
}

/* dAcPy_c::setTarzanRopeActionHasigoMove (fn_80136EA0, 12 bytes) */
static void py_setTarzanRopeActionHasigoMove_36ea0(GM_CTX) {
    R(0) = (0 + 4);
    st32(base, (R(3) + 5284), R(0));
}

/* dAcPy_c::TarzanRopeActionHasigoMove (fn_80136EB0, 380 bytes) */
static void py_TarzanRopeActionHasigoMove_36eb0(GM_CTX) {
    GM_FN(0x80136EB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x80136EDCu, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136EFC; }
    R(0) = ld8(base, (R(31) + 5414));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80136EFC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80136EF8u, 0x80137130u, 0);
    goto L_80137008;
L_80136EFC:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136F04u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136F14; }
    { uint32_t ea_ = (R(2) + -22692); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80136F18;
L_80136F14:;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80136F18:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136F20u, 0x8005E610u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136F30; }
    { uint32_t ea_ = (R(2) + -22456); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    goto L_80136F34;
L_80136F30:;
    { uint32_t ea_ = (R(2) + -22692); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_80136F34:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136F3Cu, 0x8005E4F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136F84; }
    R(0) = ld8(base, (R(31) + 5414));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80136F84; }
    { uint32_t ea_ = (R(31) + 7664); stfs(base, ea_, ctx->f[31].d); }
    ctx->f[1].u = ctx->f[30].u;
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 53);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[3].u = ctx->f[2].u;
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80136F78u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80136F80u, 0x80135F50u, 0);
    goto L_80137008;
L_80136F84:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x80136F8Cu, 0x8005E500u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80136FD8; }
    R(0) = ld8(base, (R(31) + 5414));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80136FD8; }
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(31) + 10852));
    ctx->f[1].u = ctx->f[30].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 7664); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[3].u = ctx->f[2].u;
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 53);
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80136FCCu, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80136FD4u, 0x80135F50u, 0);
    goto L_80137008;
L_80136FD8:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(31) + 7664); stfs(base, ea_, ctx->f[3].d); }
    R(5) = (R(5) + 3488);
    R(3) = ld32(base, (R(31) + 10852));
    R(4) = (0 + 52);
    { uint32_t ea_ = (R(5) + 668); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 672); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x80137008u, ctx->ctr, 0);
L_80137008:;
    R(0) = lr;
}

/* dAcPy_c::setTarzanRopeActionHasigoHangUp (fn_80137130, 256 bytes) */
static void py_setTarzanRopeActionHasigoHangUp_37130(GM_CTX) {
    GM_FN(0x80137130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80137160u, 0x80132530u, 0);
    { uint32_t ea_ = (R(2) + -22736); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    R(6) = (0 + 1);
    R(7) = (0 + -1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld8(base, (R(31) + 911));
    GM_CALLV(0x8013718Cu, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_801371A8; }
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_801371A8; }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
L_801371A8:;
    R(3) = (0 + 10);
    R(4) = (0 + 6);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5432), R(3));
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    st32(base, (R(31) + 5284), R(4));
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 64);
    st32(base, (R(31) + 7668), R(0));
    ctx->f[3].u = ctx->f[2].u;
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 812); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x801371ECu, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = (0 + 33);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x80137208u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 54);
    GM_CALLV(0x80137214u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013721Cu, 0x80135FC0u, 0);
    R(0) = lr;
}

/* dAcPy_c::TarzanRopeActionHasigoHangUp (fn_80137230, 240 bytes) */
static void py_TarzanRopeActionHasigoHangUp_37230(GM_CTX) {
    GM_FN(0x80137230); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 7668));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80137264; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013729C; }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_801372F0; }
    goto L_8013730C;
L_80137264:;
    R(3) = ld32(base, (R(3) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 63);
    { uint32_t ea_ = (R(5) + 800); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 804); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x80137290u, ctx->ctr, 0);
    R(0) = (0 + 1);
    st32(base, (R(31) + 7668), R(0));
    goto L_8013730C;
L_8013729C:;
    R(3) = ld32(base, (R(3) + 10852));
    R(3) = (R(3) + 40);
    GM_CALLV(0x801372A8u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013730C; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(5) = (R(5) + 3488);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 59);
    ctx->f[3].u = ctx->f[2].u;
    { uint32_t ea_ = (R(5) + 752); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x801372DCu, ctx->ctr, 0);
    R(3) = (0 + 0);
    R(0) = (0 + 2);
    st16(base, (R(31) + 258), R(3));
    st32(base, (R(31) + 7668), R(0));
    goto L_8013730C;
L_801372F0:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0x80370000u);
    R(4) = (R(4) + 23596);
    R(5) = (0 + 1);
    R(12) = ld32(base, (R(12) + 660));
    ctx->ctr = R(12);
    GM_CALLV(0x8013730Cu, ctx->ctr, 0);
L_8013730C:;
    R(0) = lr;
}

/* dAcPy_c::executeState_TarzanRope (fn_80137320, 492 bytes) */
static void py_executeState_TarzanRope_37320(GM_CTX) {
    GM_FN(0x80137320); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 54);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80137350u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013737C; }
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20464);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x80137374u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    goto L_801374E4;
L_8013737C:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x180000u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80137394; }
    R(0) = ld32(base, (R(31) + 5384));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801373B8; }
L_80137394:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x801373B4u, ctx->ctr, 0);
    goto L_801374E4;
L_801373B8:;
    R(3) = (R(31) + 5372);
    GM_CALLV(0x801373C0u, 0x800D2270u, 0);
    R(0) = ld32(base, (R(31) + 7660));
    R(30) = R(3) |R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013746C; }
    R(0) = ld8(base, (R(31) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_801373EC; }
    R(3) = (R(31) + 5372);
    GM_CALLV(0x801373E4u, 0x800D2270u, 0);
    R(0) = -(int32_t)R(3);
    R(30) = (int16_t)R(0);
L_801373EC:;
    R(0) = ld32(base, (R(31) + 4240));
    st16(base, (R(31) + 256), R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(2) + -22356); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
    if ((!CR_BIT(ctx, 2))) { goto L_80137404; }
    { uint32_t ea_ = (R(2) + -22580); ctx->f[30].d = ctx->ps1[30] = ldfs(base, ea_); }
L_80137404:;
    st16(base, (f + 12), R(30));
    R(3) = (f + 12);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8013741Cu, 0x80237C40u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    R(3) = (f + 10);
    st16(base, (f + 10), R(0));
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x8013743Cu, 0x80237BD0u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[31].d);
    R(3) = (f + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 10860); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 8), R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(2) + -22560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80137460u, 0x80237BD0u, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 10864); stfs(base, ea_, ctx->f[0].d); }
    goto L_80137474;
L_8013746C:;
    R(0) = -(int32_t)R(3);
    st16(base, (R(31) + 260), R(0));
L_80137474:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013747Cu, 0x801363C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801374E4; }
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20464);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x801374A0u, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    { uint32_t ea_ = (R(31) + 5116); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 5372);
    { uint32_t ea_ = (R(31) + 7664); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    GM_CALLV(0x801374B8u, 0x800D1F10u, 0);
    R(0) = ld8(base, (R(31) + 5414));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_801374E4; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x801374E4u, ctx->ctr, 0);
L_801374E4:;
    R(0) = lr;
}

/* dAcPy_c::setBalloonInNextgoto (fn_80138DD0, 144 bytes) */
static void py_setBalloonInNextgoto_38dd0(GM_CTX) {
    GM_FN(0x80138DD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80138DE8u, 0x8005FFB0u, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80138E0C; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 83);
    GM_CALLV(0x80138E04u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80138E14; }
L_80138E0C:;
    R(3) = (0 + 0);
    goto L_80138E4C;
L_80138E14:;
    R(4) = (0 + 0x80350000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 18284);
    R(5) = (0 + 1);
    GM_CALLV(0x80138E28u, 0x8004E290u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25968);
    ctx->ctr = R(12);
    GM_CALLV(0x80138E48u, ctx->ctr, 0);
    R(3) = (0 + 1);
L_80138E4C:;
    R(0) = lr;
}

/* dAcPy_c::setPropelAction (fn_8013C280, 256 bytes) */
static void py_setPropelAction_3c280(GM_CTX) {
    GM_FN(0x8013C280); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 44);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013C29Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C2B0; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C2D8; }
L_8013C2B0:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25328);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C2D0u, ctx->ctr, 0);
    R(3) = (0 + 0);
    goto L_8013C36C;
L_8013C2D8:;
    R(0) = (int16_t)ld16(base, (R(31) + 6092));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C368; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C2ECu, 0x8012DC20u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C310; }
    R(0) = ld32(base, (R(13) + -21600));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C310; }
    R(3) = ld8(base, (R(31) + 909));
    R(4) = (0 + 1);
    R(3) = (int8_t)R(3);
    GM_CALLV(0x8013C310u, 0x800B3780u, 0);
L_8013C310:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C340; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 2);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25136);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C33Cu, ctx->ctr, 0);
    goto L_8013C360;
L_8013C340:;
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 25136);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C360u, ctx->ctr, 0);
L_8013C360:;
    R(3) = (0 + 1);
    goto L_8013C36C;
L_8013C368:;
    R(3) = (0 + 0);
L_8013C36C:;
    R(0) = lr;
}

/* dAcPy_c::calcPropelMoveSpeedF (fn_8013C3F0, 304 bytes) */
static void py_calcPropelMoveSpeedF_3c3f0(GM_CTX) {
    GM_FN(0x8013C3F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 8);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 3748);
    GM_CALLV(0x8013C414u, 0x8005E7A0u, 0);
    R(31) = R(3) & 0xFFu;
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_8013C424; }
    R(0) = ld32(base, (f + 8));
    st8(base, (R(30) + 840), R(0));
L_8013C424:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 39);
    GM_CALLV(0x8013C430u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C4B4; }
    R(4) = (0 + 0x802F0000u);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(4) = (R(4) + 22284);
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_8013C480; }
    R(0) = ld8(base, (R(30) + 840));
    R(3) = (0 + 0x80430000u);
    R(3) = (R(3) + -18368);
    { uint32_t ea_ = (R(30) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013C480; }
    { uint32_t ea_ = (R(4) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_8013C480:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 41);
    GM_CALLV(0x8013C48Cu, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C4A4; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 32); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    goto L_8013C4C8;
L_8013C4A4:;
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 36); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    goto L_8013C4C8;
L_8013C4B4:;
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
L_8013C4C8:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C4F4; }
    { uint32_t ea_ = (R(30) + 268); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[0].u;
    { uint32_t ea_ = (R(2) + -22484); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8013C4F4; }
    ctx->f[0].u = ctx->f[2].u;
L_8013C4F4:;
    R(0) = ld8(base, (R(30) + 840));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C504; }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
L_8013C504:;
    { uint32_t ea_ = (R(30) + 272); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* dAcPy_c::setPropelActionFlyInit (fn_8013C520, 196 bytes) */
static void py_setPropelActionFlyInit_3c520(GM_CTX) {
    GM_FN(0x8013C520); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 43);
    R(0) = (0 + 25);
    R(31) = (0 + 0);
    R(30) = R(3) |R(3);
    st16(base, (R(3) + 6092), R(31));
    st32(base, (R(3) + 6088), R(0));
    GM_CALLV(0x8013C550u, 0x80056C70u, 0);
    R(0) = (0 + 12000);
    st16(base, (R(30) + 6094), R(0));
    R(3) = R(30) |R(30);
    R(4) = (0 + 26);
    st16(base, (R(30) + 6096), R(31));
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 1076));
    ctx->ctr = R(12);
    GM_CALLV(0x8013C578u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 280);
    R(5) = (0 + 0);
    GM_CALLV(0x8013C588u, 0x80057E70u, 0);
    R(3) = ld32(base, (R(30) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 134);
    { uint32_t ea_ = (R(5) + 1652); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1656); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013C5B4u, ctx->ctr, 0);
    R(3) = (0 + 0x802F0000u);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 280); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}

/* dAcPy_c::PropelActionFly (fn_8013C6C0, 248 bytes) */
static void py_PropelActionFly_3c6c0(GM_CTX) {
    GM_FN(0x8013C6C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013C6D8u, 0x80141EE0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C6E0u, 0x8013D060u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 6094));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3000);
    if ((!CR_BIT(ctx, 0))) { goto L_8013C6F4; }
    R(0) = (0 + 3000);
    st16(base, (R(31) + 6094), R(0));
L_8013C6F4:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C710; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_8013C710:;
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C724; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 6084), R(0));
L_8013C724:;
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C744; }
    { uint32_t ea_ = (R(2) + -22788); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 236);
    { uint32_t ea_ = (R(2) + -22720); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013C740u, 0x8015F470u, 0);
    goto L_8013C75C;
L_8013C744:;
    R(4) = (0 + 0x802F0000u);
    R(3) = (R(31) + 236);
    R(4) = (R(4) + 22284);
    { uint32_t ea_ = (R(4) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013C75Cu, 0x8015F470u, 0);
L_8013C75C:;
    R(3) = ld32(base, (R(31) + 6084));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C770; }
    R(0) = (R(3) + -1);
    st32(base, (R(31) + 6084), R(0));
L_8013C770:;
    R(0) = ld32(base, (R(31) + 6084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C7A4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C784u, 0x8013C7C0u, 0);
    R(0) = ld32(base, (R(31) + 5284));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013C79C; }
    R(0) = (0 + 30);
    st32(base, (R(31) + 5288), R(0));
    goto L_8013C7A4;
L_8013C79C:;
    R(0) = (0 + 10);
    st32(base, (R(31) + 5288), R(0));
L_8013C7A4:;
    R(0) = lr;
}

/* dAcPy_c::PropelActionFall (fn_8013C850, 556 bytes) */
static void py_PropelActionFall_3c850(GM_CTX) {
    GM_FN(0x8013C850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013C87C; }
    R(4) = (0 + 39);
    GM_CALLV(0x8013C87Cu, 0x80056CB0u, 0);
L_8013C87C:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 41);
    GM_CALLV(0x8013C888u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013C8A4; }
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 24); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
    goto L_8013C8B4;
L_8013C8A4:;
    R(3) = (0 + 0x802F0000u);
    R(3) = (R(3) + 22284);
    { uint32_t ea_ = (R(3) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 280); stfs(base, ea_, ctx->f[0].d); }
L_8013C8B4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x8013C8C0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 169);
    GM_CALLV(0x8013C8CCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x8013C8D8u, 0x80056C70u, 0);
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013C948; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 1044));
    ctx->ctr = R(12);
    GM_CALLV(0x8013C8F8u, ctx->ctr, 0);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 7);
    { uint32_t ea_ = (R(5) + 128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013C924u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23788);
    ctx->ctr = R(12);
    GM_CALLV(0x8013C944u, ctx->ctr, 0);
    goto L_8013CA68;
L_8013C948:;
    R(0) = (int16_t)ld16(base, (R(31) + 6094));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2000);
    if ((!CR_BIT(ctx, 0))) { goto L_8013C964; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 41);
    GM_CALLV(0x8013C960u, 0x80056CB0u, 0);
    goto L_8013C970;
L_8013C964:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 41);
    GM_CALLV(0x8013C970u, 0x80056C70u, 0);
L_8013C970:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013C978u, 0x8013D230u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 6094));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1000);
    if ((!CR_BIT(ctx, 0))) { goto L_8013C9C8; }
    R(0) = (0 + 1000);
    st16(base, (R(31) + 6094), R(0));
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 158);
    if ((CR_BIT(ctx, 2))) { goto L_8013C9C8; }
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 158);
    { uint32_t ea_ = (R(5) + 1940); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1944); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013C9C8u, ctx->ctr, 0);
L_8013C9C8:;
    R(3) = ld32(base, (R(31) + 10852));
    R(0) = ld32(base, (R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 158);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CA14; }
    { uint32_t ea_ = (R(2) + -22736); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C9E4u, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CA04; }
    R(3) = ld32(base, (R(31) + 10852));
    { uint32_t ea_ = (R(2) + -22316); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 40);
    GM_CALLV(0x8013C9FCu, 0x801690E0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CA14; }
L_8013CA04:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 284);
    R(5) = (0 + 0);
    GM_CALLV(0x8013CA14u, 0x80057E70u, 0);
L_8013CA14:;
    R(3) = (R(31) + 3748);
    GM_CALLV(0x8013CA1Cu, 0x8005E780u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CA68; }
    R(3) = (0 + 5000);
    R(0) = (0 + 1);
    st16(base, (R(31) + 6094), R(3));
    R(5) = (0 + 0x80370000u);
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (R(5) + 3488);
    st16(base, (R(31) + 6096), R(0));
    R(4) = (0 + 134);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1652); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 1656); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013CA60u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CA68u, 0x8013D1E0u, 0);
L_8013CA68:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_Propel (fn_8013CA80, 260 bytes) */
static void py_initializeState_Propel_3ca80(GM_CTX) {
    GM_FN(0x8013CA80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 5280));
    st32(base, (R(3) + 6084), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CABC; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    if ((CR_BIT(ctx, 2))) { goto L_8013CAC4; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if ((CR_BIT(ctx, 2))) { goto L_8013CACC; }
    goto L_8013CAD0;
L_8013CABC:;
    GM_CALLV(0x8013CAC0u, 0x8013C660u, 0);
    goto L_8013CAD0;
L_8013CAC4:;
    GM_CALLV(0x8013CAC8u, 0x8013C7C0u, 0);
    goto L_8013CAD0;
L_8013CACC:;
    GM_CALLV(0x8013CAD0u, 0x8013C5F0u, 0);
L_8013CAD0:;
    R(3) = ld32(base, (R(31) + 4308));
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013CAE4; }
    R(0) = R(3) & 0xFFFFFFFEu;
    st32(base, (R(31) + 4308), R(0));
L_8013CAE4:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 38);
    GM_CALLV(0x8013CAF0u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 39);
    GM_CALLV(0x8013CAFCu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x8013CB08u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013CB14u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x8013CB20u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x8013CB2Cu, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x8013CB38u, 0x80056C70u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8013CB44u, 0x80056C70u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 5292), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CB54u, 0x8012DC60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CB64; }
    R(0) = (0 + 1);
    st32(base, (R(31) + 5292), R(0));
L_8013CB64:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    GM_CALLV(0x8013CB70u, 0x80147250u, 0);
    R(0) = lr;
}

/* dAcPy_c::finalizeState_Propel (fn_8013CB90, 248 bytes) */
static void py_finalizeState_Propel_3cb90(GM_CTX) {
    GM_FN(0x8013CB90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013CBA8u, 0x8013D010u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CBB0u, 0x8013D3B0u, 0);
    R(0) = (0 + 0);
    st16(base, (R(31) + 6094), R(0));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    st16(base, (R(31) + 256), R(0));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CBD4u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 38);
    GM_CALLV(0x8013CBE4u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 39);
    GM_CALLV(0x8013CBF0u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 43);
    GM_CALLV(0x8013CBFCu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 155);
    GM_CALLV(0x8013CC08u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 156);
    GM_CALLV(0x8013CC14u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 157);
    GM_CALLV(0x8013CC20u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 160);
    GM_CALLV(0x8013CC2Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 168);
    GM_CALLV(0x8013CC38u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 169);
    GM_CALLV(0x8013CC44u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 143);
    GM_CALLV(0x8013CC50u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 41);
    GM_CALLV(0x8013CC5Cu, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 146);
    GM_CALLV(0x8013CC68u, 0x80056CB0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x8013CC74u, 0x80147250u, 0);
    R(0) = lr;
}

/* dAcPy_c::executeState_Propel (fn_8013CC90, 368 bytes) */
static void py_executeState_Propel_3cc90(GM_CTX) {
    GM_FN(0x8013CC90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 146);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013CCACu, 0x80056CB0u, 0);
    R(0) = ld32(base, (R(31) + 5292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CCE8; }
    R(0) = ld32(base, (R(31) + 4240));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013CD1C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8013CCE4u, ctx->ctr, 0);
    goto L_8013CDEC;
L_8013CCE8:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CCF0u, 0x8012DC60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CD1C; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80370000u);
    R(3) = R(31) |R(31);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 660));
    R(4) = (R(4) + 23724);
    ctx->ctr = R(12);
    GM_CALLV(0x8013CD18u, ctx->ctr, 0);
    goto L_8013CDEC;
L_8013CD1C:;
    R(4) = (int16_t)ld16(base, (R(31) + 6094));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013CD54; }
    R(0) = (int16_t)ld16(base, (R(31) + 6096));
    R(3) = (int16_t)ld16(base, (R(31) + 258));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(3) + R(4);
    st16(base, (R(31) + 258), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_8013CD4C; }
    R(0) = (R(4) + -200);
    st16(base, (R(31) + 6094), R(0));
    goto L_8013CD54;
L_8013CD4C:;
    R(0) = (R(4) + -80);
    st16(base, (R(31) + 6094), R(0));
L_8013CD54:;
    R(0) = (int16_t)ld16(base, (R(31) + 6094));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 1))) { goto L_8013CD90; }
    R(0) = (0 + 0);
    st16(base, (R(31) + 6094), R(0));
    R(3) = R(31) |R(31);
    R(4) = ld8(base, (R(31) + 840));
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013CD80u, ctx->ctr, 0);
    st16(base, (R(31) + 258), R(3));
    R(3) = R(31) |R(31);
    R(4) = (0 + 43);
    GM_CALLV(0x8013CD90u, 0x80056CB0u, 0);
L_8013CD90:;
    R(0) = ld32(base, (R(31) + 5284));
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20768);
    R(3) = R(31) |R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    GM_CALLV(0x8013CDACu, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CDB8u, 0x8013C3F0u, 0);
    R(3) = (R(31) + 256);
    R(4) = (0 + 0);
    R(5) = (0 + 256);
    R(6) = (0 + 8192);
    R(7) = (0 + 512);
    GM_CALLV(0x8013CDD0u, 0x8015F200u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CDD8u, 0x8012E760u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013CDEC; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013CDE8u, 0x801266B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
L_8013CDEC:;
    R(0) = lr;
}

/* dAcPy_c::setPropelSpinSmokeEffect (fn_8013D060, 216 bytes) */
static void py_setPropelSpinSmokeEffect_3d060(GM_CTX) {
    GM_FN(0x8013D060); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x8013D098u, 0x800CD2C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D0C0; }
    R(0) = ld8(base, (R(31) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D0C0; }
    R(0) = ld8(base, (R(31) + 4149));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D0C0; }
    { uint32_t ea_ = (R(2) + -22312); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
L_8013D0C0:;
    R(5) = ld8(base, (R(31) + 911));
    R(3) = (f + 12);
    R(4) = (f + 8);
    R(6) = (0 + 1);
    R(7) = (0 + -1);
    GM_CALLV(0x8013D0D8u, 0x800757B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D124; }
    { uint32_t ea_ = (R(2) + -22372); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013D124; }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    R(5) = (0 + 0x80320000u);
    R(4) = (R(31) + 6100);
    R(7) = (f + 12);
    R(3) = ld8(base, (R(31) + 909));
    R(5) = (R(5) + 20808);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(3) = (int8_t)R(3);
    R(9) = (0 + 0);
    GM_CALLV(0x8013D124u, 0x8008FBA0u, 0);
L_8013D124:;
    R(0) = lr;
}

/* dAcPy_c::calcPropelFallSpinEffect (fn_8013D230, 384 bytes) */
static void py_calcPropelFallSpinEffect_3d230(GM_CTX) {
    GM_FN(0x8013D230); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 6676));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D25C; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 6676), R(0));
L_8013D25C:;
    R(4) = ld32(base, (R(3) + 6672));
    R(0) = (R(4) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 1))) { goto L_8013D278; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if ((CR_BIT(ctx, 2))) { goto L_8013D380; }
    goto L_8013D394;
L_8013D278:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 41);
    GM_CALLV(0x8013D284u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D36C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013D294u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_8013D2B4; }
    GM_CALLV(0x8013D2A4u, 0x80056E30u, 0);
    R(4) = (f + 8);
    R(5) = (0 + 1);
    GM_CALLV(0x8013D2B0u, 0x800D5790u, 0);
    goto L_8013D2C4;
L_8013D2B4:;
    R(3) = ld32(base, (R(30) + 10852));
    R(4) = (f + 8);
    R(5) = (0 + 1);
    GM_CALLV(0x8013D2C4u, 0x800D5790u, 0);
L_8013D2C4:;
    R(0) = ld32(base, (R(30) + 6672));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D31C; }
    R(3) = ld8(base, (R(30) + 909));
    R(5) = (0 + 0x80320000u);
    R(4) = (R(30) + 6396);
    R(7) = (f + 8);
    R(3) = (int8_t)R(3);
    R(5) = (R(5) + 20844);
    R(6) = (0 + 0);
    R(8) = (0 + 0);
    R(9) = (0 + 0);
    GM_CALLV(0x8013D2F8u, 0x8008FBF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D30C; }
    R(0) = (0 + 3);
    st32(base, (R(30) + 6672), R(0));
    goto L_8013D314;
L_8013D30C:;
    R(0) = (0 + 2);
    st32(base, (R(30) + 6672), R(0));
L_8013D314:;
    R(3) = (0 + 1);
    goto L_8013D398;
L_8013D31C:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D33C; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D33C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x8013D334u, 0x8013D3B0u, 0);
    R(3) = (0 + 0);
    goto L_8013D398;
L_8013D33C:;
    R(12) = ld32(base, (R(30) + 6396));
    R(3) = (R(30) + 6396);
    R(4) = (f + 8);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 176));
    R(6) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x8013D35Cu, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013D36C; }
    R(3) = (0 + 1);
    goto L_8013D398;
L_8013D36C:;
    R(3) = (0 + 4);
    R(0) = (0 + 20);
    st32(base, (R(30) + 6672), R(3));
    st32(base, (R(30) + 6676), R(0));
    goto L_8013D394;
L_8013D380:;
    R(0) = ld32(base, (R(3) + 6676));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013D394; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 6672), R(0));
L_8013D394:;
    R(3) = (0 + 0);
L_8013D398:;
    R(0) = lr;
}

/* dAcPy_c::initializeState_DemoOutDoor (fn_8013F350, 360 bytes) */
static void py_initializeState_DemoOutDoor_3f350(GM_CTX) {
    GM_FN(0x8013F350); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013F368u, 0x8012DBE0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F378; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F378u, 0x8012E5A0u, 0);
L_8013F378:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    st32(base, (R(31) + 5208), R(0));
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 268); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(2) + -22372); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 272); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[1].d); }
    R(4) = ld32(base, (R(13) + -23020));
    st32(base, (f + 48), R(0));
    R(0) = ld32(base, (R(4) + 136));
    R(3) = ld32(base, (R(4) + 136));
    R(0) = R(0) ^ 0x80000000u;
    st32(base, (f + 52), R(0));
    R(0) = (R(3) + 1);
    { uint32_t ea_ = (f + 48); ctx->f[1].u = ld64(base, ea_); }
    st32(base, (R(4) + 136), R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    R(0) = ld8(base, (R(31) + 911));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F3FC; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22276); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->ctr = R(12);
    GM_CALLV(0x8013F3F8u, ctx->ctr, 0);
    goto L_8013F418;
L_8013F3FC:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(2) + -22272); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 1064));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    ctx->ctr = R(12);
    GM_CALLV(0x8013F418u, ctx->ctr, 0);
L_8013F418:;
    R(3) = ld32(base, (R(31) + 10852));
    R(5) = (0 + 0x80370000u);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(5) + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    { uint32_t ea_ = (R(5) + 48); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->ctr = R(12);
    GM_CALLV(0x8013F444u, ctx->ctr, 0);
    R(0) = (0 + 0);
    st16(base, (R(31) + 256), R(0));
    R(0) = ld32(base, (R(13) + -23008));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F460; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F460u, 0x8004E050u, 0);
L_8013F460:;
    R(3) = ld32(base, (R(31) + 4108));
    { uint32_t ea_ = (R(31) + 1024); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    if ((CR_BIT(ctx, 2))) { goto L_8013F4A4; }
    GM_CALLV(0x8013F488u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F4A4; }
    R(0) = ld32(base, (R(3) + 1484));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F4A4; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 1484), R(0));
L_8013F4A4:;
    R(0) = lr;
}

/* dAcPy_c::exeDemoOutDoor_OpenDoor (fn_8013F4D0, 152 bytes) */
static void py_exeDemoOutDoor_OpenDoor_3f4d0(GM_CTX) {
    GM_FN(0x8013F4D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + -32768);
    R(5) = (0 + 2);
    R(31) = R(3) |R(3);
    GM_CALLV(0x8013F4F0u, 0x800474E0u, 0);
    R(3) = ld32(base, (R(31) + 4108));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F554; }
    GM_CALLV(0x8013F500u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F554; }
    R(0) = ld32(base, (R(3) + 1488));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F554; }
    { uint32_t ea_ = (R(31) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(2) + -22264);
    { uint32_t ea_ = (R(31) + 1020); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld32(base, (R(31) + 5448));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8013F54C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F548u, 0x8013F570u, 0);
    goto L_8013F554;
L_8013F54C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F554u, 0x8013F6E0u, 0);
L_8013F554:;
    R(0) = lr;
}

/* dAcPy_c::initDemoOutDoor_MoveCenter (fn_8013F570, 172 bytes) */
static void py_initDemoOutDoor_MoveCenter_3f570(GM_CTX) {
    GM_FN(0x8013F570); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 10);
    { uint32_t ea_ = (R(2) + -22752); ctx->f[2].u = ld64(base, ea_); }
    R(4) = R(5) ^ 0x80000000u;
    R(0) = (0 + 0x43300000u);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1020); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 12), R(4));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 8), R(0));
    ctx->f[3].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    st32(base, (R(3) + 5212), R(5));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[2].d = frsp(ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d / ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_8013F5C8; }
    ctx->f[2].u = ctx->f[0].u;
L_8013F5C8:;
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(3) + 268); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[2].d);
    st32(base, (R(3) + 5208), R(0));
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013F5E8; }
    goto L_8013F5EC;
L_8013F5E8:;
    ctx->f[1].u = ctx->f[0].u;
L_8013F5EC:;
    R(3) = ld32(base, (R(3) + 10852));
    R(4) = (0 + 2);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    ctx->f[3].u = ctx->f[2].u;
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F60Cu, ctx->ctr, 0);
    R(0) = lr;
}

/* dAcPy_c::exeDemoOutDoor_MoveCenter (fn_8013F620, 188 bytes) */
static void py_exeDemoOutDoor_MoveCenter_3f620(GM_CTX) {
    GM_FN(0x8013F620); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = (R(2) + -22780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
    ctx->f[3].d = frsp(ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013F65C; }
    GM_CALLV(0x8013F658u, 0x8013F6E0u, 0);
    goto L_8013F6C8;
L_8013F65C:;
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_8013F690; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F678u, ctx->ctr, 0);
    R(0) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (int16_t)R(0);
    R(5) = (0 + 2);
    GM_CALLV(0x8013F68Cu, 0x800474E0u, 0);
    goto L_8013F6B8;
L_8013F690:;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 1092));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F6A4u, ctx->ctr, 0);
    R(0) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (int16_t)R(0);
    R(5) = (0 + 2);
    GM_CALLV(0x8013F6B8u, 0x800474E0u, 0);
L_8013F6B8:;
    { uint32_t ea_ = (R(31) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 172);
    { uint32_t ea_ = (R(31) + 268); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013F6C8u, 0x8015F470u, 0);
L_8013F6C8:;
    R(0) = lr;
}

/* dAcPy_c::initDemoOutDoor_MoveInter (fn_8013F6E0, 108 bytes) */
static void py_initDemoOutDoor_MoveInter_3f6e0(GM_CTX) {
    GM_FN(0x8013F6E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80370000u);
    R(4) = (0 + 30);
    R(0) = (0 + 2);
    R(5) = (R(5) + 3488);
    { uint32_t ea_ = (R(2) + -22824); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    st32(base, (R(3) + 5212), R(4));
    R(4) = (0 + 133);
    st32(base, (R(3) + 5208), R(0));
    R(3) = ld32(base, (R(3) + 10852));
    { uint32_t ea_ = (R(5) + 1640); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(3) + 0));
    { uint32_t ea_ = (R(5) + 1644); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 92));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F730u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x8013F738u, 0x801474F0u, 0);
    R(0) = lr;
}

/* dAcPy_c::exeDemoOutDoor_MoveInter (fn_8013F750, 360 bytes) */
static void py_exeDemoOutDoor_MoveInter_3f750(GM_CTX) {
    GM_FN(0x8013F750); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(27) = R(3) |R(3);
    R(4) = (0 + -32768);
    R(5) = (0 + 2);
    GM_CALLV(0x8013F774u, 0x800474E0u, 0);
    { uint32_t ea_ = (R(2) + -22808); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(27) + 10864);
    { uint32_t ea_ = (R(2) + -22684); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013F784u, 0x8015F470u, 0);
    R(3) = (R(27) + 5452);
    R(4) = (0 + 255);
    R(5) = (0 + 15);
    GM_CALLV(0x8013F794u, 0x8015F3B0u, 0);
    R(0) = ld32(base, (R(27) + 5448));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F7B0; }
    { uint32_t ea_ = (R(27) + 1020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(27) + 172);
    { uint32_t ea_ = (R(2) + -22724); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x8013F7B0u, 0x8015F470u, 0);
L_8013F7B0:;
    R(0) = ld32(base, (R(27) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F8A0; }
    R(30) = (0 + 0);
    R(29) = (0 + 0);
    R(28) = (0 + 0);
    R(31) = (0 + 1);
L_8013F7CC:;
    R(3) = R(28) |R(28);
    GM_CALLV(0x8013F7D4u, 0x8005FB90u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F824; }
    cr_cmp_u(ctx, 0, R(3), R(27));
    if ((CR_BIT(ctx, 2))) { goto L_8013F824; }
    R(0) = R(28) & 0xFFu;
    R(4) = ld8(base, (R(13) + -23000));
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_8013F810; }
    R(4) = (0 + 100);
    GM_CALLV(0x8013F800u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F824; }
    R(30) = (0 + 1);
    goto L_8013F824;
L_8013F810:;
    R(4) = (0 + 83);
    GM_CALLV(0x8013F818u, 0x80056CF0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F824; }
    R(29) = (R(29) + 1);
L_8013F824:;
    R(28) = (R(28) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_8013F7CC; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F87C; }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F87C; }
    R(3) = ld32(base, (R(27) + 4108));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F884; }
    GM_CALLV(0x8013F850u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_8013F884; }
    R(4) = ld32(base, (R(3) + 1484));
    R(0) = (R(4) + -1);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) { goto L_8013F870; }
    R(0) = (0 + 3);
    st32(base, (R(3) + 1484), R(0));
L_8013F870:;
    R(0) = (0 + 3);
    st32(base, (R(27) + 5208), R(0));
    goto L_8013F884;
L_8013F87C:;
    R(0) = (0 + 4);
    st32(base, (R(27) + 5208), R(0));
L_8013F884:;
    { uint32_t ea_ = (R(2) + -22824); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(27) |R(27);
    { uint32_t ea_ = (R(27) + 10864); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 187);
    GM_CALLV(0x8013F898u, 0x80056C70u, 0);
    R(0) = (0 + 20);
    st32(base, (R(27) + 5212), R(0));
L_8013F8A0:;
    R(11) = (f + 32);
    R(0) = lr;
}

/* dAcPy_c::exeDemoOutDoor_WaitEnter (fn_8013F950, 80 bytes) */
static void py_exeDemoOutDoor_WaitEnter_3f950(GM_CTX) {
    GM_FN(0x8013F950); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 5212));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_8013F98C; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 1);
    R(12) = ld32(base, (R(12) + 292));
    ctx->ctr = R(12);
    GM_CALLV(0x8013F984u, ctx->ctr, 0);
    R(0) = (0 + 5);
    st32(base, (R(31) + 5208), R(0));
L_8013F98C:;
    R(0) = lr;
}

/* dAcPy_c::executeState_DemoOutDoor (fn_8013F9A0, 64 bytes) */
static void py_executeState_DemoOutDoor_3f9a0(GM_CTX) {
    GM_FN(0x8013F9A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = ld32(base, (R(3) + 5208));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2))) { goto L_8013F9D0; }
    R(0) = ((int32_t)R(0) * 12);
    R(4) = (0 + 0x80320000u);
    R(4) = (R(4) + 20940);
    R(12) = R(4) + R(0);
    GM_CALLV(0x8013F9CCu, 0x802DCBFCu, 0);
    R(0) = R(0) | 0x0u;
L_8013F9D0:;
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
E(fn_80126F40, 4) { py_initializeState_Fall_26f40(GM_PASS); }
E(fn_80127170, 4) { py_initializeState_Jump_27170(GM_PASS); }
E(fn_80127240, 4) { py_finalizeState_Jump_27240(GM_PASS); }
E(fn_80127340, 4) { py_executeState_Jump_27340(GM_PASS); }
E(fn_80127470, 4) { py_getJumpSpeed_27470(GM_PASS); }
E(fn_80127600, 4) { py_fn_80127740_27600(GM_PASS); }
E(fn_801278E0, 4) { py_jump_common_278e0(GM_PASS); }
E(fn_80127990, 4) { py_jumpExeTakeOff_27990(GM_PASS); }
E(fn_80127B30, 4) { py_jumpExecAir_27b30(GM_PASS); }
E(fn_80127F10, 4) { py_setJumpCommonBase_27f10(GM_PASS); }
E(fn_80127FC0, 4) { py_jumpSet_27fc0(GM_PASS); }
E(fn_80128220, 4) { py_initializeState_Land_28220(GM_PASS); }
E(fn_80128370, 4) { py_executeState_Land_28370(GM_PASS); }
E(fn_801284C0, 4) { py_checkWallSlideEnable_284c0(GM_PASS); }
E(fn_801286D0, 4) { py_initializeState_WallSlide_286d0(GM_PASS); }
E(fn_80128830, 4) { py_setWallSlideEffect_28830(GM_PASS); }
E(fn_80129050, 4) { py_setSpinJumpEffectSub_29050(GM_PASS); }
E(fn_80129220, 4) { py_setMissSpinJumpEffect_29220(GM_PASS); }
E(fn_80129330, 4) { py_initializeState_SpinJump_29330(GM_PASS); }
E(fn_80129500, 4) { py_executeState_SpinJump_29500(GM_PASS); }
E(fn_80129790, 4) { py_finalizeState_SpinJump_29790(GM_PASS); }
E(fn_8012AC90, 4) { py_initializeState_RollSlip_2ac90(GM_PASS); }
E(fn_8012ADA0, 4) { py_finalizeState_RollSlip_2ada0(GM_PASS); }
E(fn_8012AE60, 4) { py_executeState_RollSlip_2ae60(GM_PASS); }
E(fn_8012BD90, 4) { py_checkWalkNextAction_2bd90(GM_PASS); }
E(fn_8012BF70, 4) { py_setWalkActionAnm_2bf70(GM_PASS); }
E(fn_8012C220, 4) { py_setWaitActionAnm_2c220(GM_PASS); }
E(fn_8012C640, 4) { py_setNormalWalkAnm_2c640(GM_PASS); }
E(fn_8012C9B0, 4) { py_walkAction_Wait_2c9b0(GM_PASS); }
E(fn_8012CBA0, 4) { py_initializeState_Walk_2cba0(GM_PASS); }
E(fn_8012CCD0, 4) { py_executeState_Walk_2ccd0(GM_PASS); }
E(fn_8012CE40, 4) { py_finalizeState_Walk_2ce40(GM_PASS); }
E(fn_8012CF80, 4) { py_initializeState_Turn_2cf80(GM_PASS); }
E(fn_8012D110, 4) { py_turnPowerSet_2d110(GM_PASS); }
E(fn_8012D250, 4) { py_executeState_Turn_2d250(GM_PASS); }
E(fn_8012D490, 4) { py_checkCrouch_2d490(GM_PASS); }
E(fn_8012D620, 4) { py_initializeState_Crouch_2d620(GM_PASS); }
E(fn_8012D850, 4) { py_CrouchActionGround_2d850(GM_PASS); }
E(fn_8012DA60, 4) { py_executeState_Crouch_2da60(GM_PASS); }
E(fn_8012DE80, 4) { py_getCarryPos_2de80(GM_PASS); }
E(fn_8012DFB0, 4) { py_getLiftUpPos_2dfb0(GM_PASS); }
E(fn_8012E140, 4) { py_checkSpinLiftUpReserve_2e140(GM_PASS); }
E(fn_8012E5A0, 4) { py_releaseCarryActor_2e5a0(GM_PASS); }
E(fn_8012E650, 4) { py_setCarryOffFall_2e650(GM_PASS); }
E(fn_8012E760, 4) { py_checkCarryThrow_2e760(GM_PASS); }
E(fn_8012E820, 4) { py_initializeThrowCommonBase_2e820(GM_PASS); }
E(fn_8012EA10, 4) { py_setThrowActor_2ea10(GM_PASS); }
E(fn_8012EE20, 4) { py_executeThrowCommon_2ee20(GM_PASS); }
E(fn_8012F1A0, 4) { py_isSpinLiftUpEnable_2f1a0(GM_PASS); }
E(fn_8012F270, 4) { py_setSpinLiftUpActor_2f270(GM_PASS); }
E(fn_8012F340, 4) { py_initializeState_LiftUp_2f340(GM_PASS); }
E(fn_8012F4C0, 4) { py_executeState_LiftUp_2f4c0(GM_PASS); }
E(fn_8012FA00, 4) { py_setSwimAction_2fa00(GM_PASS); }
E(fn_8012FB10, 4) { py_setWaterInEffect_2fb10(GM_PASS); }
E(fn_8012FF40, 4) { py_setWaterSurfaceSwimEffect_2ff40(GM_PASS); }
E(fn_801300E0, 4) { py_initializeState_Swim_300e0(GM_PASS); }
E(fn_80130340, 4) { py_setWaterSurfaceJump_30340(GM_PASS); }
E(fn_80130500, 4) { py_setSwimAction_Swim_30500(GM_PASS); }
E(fn_801305B0, 4) { py_SwimAction_Swim_305b0(GM_PASS); }
E(fn_80130A70, 4) { py_setSwimActionWalkAnm_30a70(GM_PASS); }
E(fn_80130C10, 4) { py_SwimAction_Walk_30c10(GM_PASS); }
E(fn_80131990, 4) { py_setWaterMoveSpeed_31990(GM_PASS); }
E(fn_80131DE0, 4) { py_executeState_Swim_31de0(GM_PASS); }
E(fn_80131F20, 4) { py_calcPenguinSwimGroundRev_31f20(GM_PASS); }
E(fn_80132230, 4) { py_finalizeState_Swim_32230(GM_PASS); }
E(fn_80132440, 4) { py_setVineAction_32440(GM_PASS); }
E(fn_80133B60, 4) { py_setHangAction_33b60(GM_PASS); }
E(fn_801341B0, 4) { py_setPoleAction_341b0(GM_PASS); }
E(fn_80134B10, 4) { py_setKaniActionInitHangHand_34b10(GM_PASS); }
E(fn_80134BC0, 4) { py_setKaniHangAction_34bc0(GM_PASS); }
E(fn_80136000, 4) { py_setTarzanRopeAction_36000(GM_PASS); }
E(fn_80137C10, 4) { py_setFlyDamageAction_37c10(GM_PASS); }
E(fn_80137E20, 4) { py_initializeState_FlyDamage_37e20(GM_PASS); }
E(fn_80138140, 4) { py_executeState_FlyDamage_38140(GM_PASS); }
E(fn_80138510, 4) { py_setBreakBalloonJump_38510(GM_PASS); }
E(fn_80138790, 4) { py_initializeState_Balloon_38790(GM_PASS); }
E(fn_80138990, 4) { py_finalizeState_Balloon_38990(GM_PASS); }
E(fn_80138A90, 4) { py_executeState_Balloon_38a90(GM_PASS); }
E(fn_80138E60, 4) { py_setBalloonInDamage_38e60(GM_PASS); }
E(fn_80138F40, 4) { py_setBalloonButtonA_38f40(GM_PASS); }
E(fn_801396C0, 4) { py_setRideOffPlayerJump_396c0(GM_PASS); }
E(fn_801397D0, 4) { py_setRideOffYoshiJump_397d0(GM_PASS); }
E(fn_80139A90, 4) { py_finalizeState_RideYoshi_39a90(GM_PASS); }
E(fn_80139B80, 4) { py_executeState_RideYoshi_39b80(GM_PASS); }
E(fn_80139C50, 4) { py_initializeState_Cloud_39c50(GM_PASS); }
E(fn_80139C90, 4) { py_finalizeState_Cloud_39c90(GM_PASS); }
E(fn_80139D00, 4) { py_getCloudOffsetY_39d00(GM_PASS); }
E(fn_80139D80, 4) { py_setCloudStateMove_39d80(GM_PASS); }
E(fn_80139DE0, 4) { py_checkCloudStateCrouch_39de0(GM_PASS); }
E(fn_80139F30, 4) { py_executeState_Cloud_39f30(GM_PASS); }
E(fn_8013A180, 4) { py_setDropCarryPlayer_3a180(GM_PASS); }
E(fn_8013A430, 4) { py_initializeState_CarryPlayer_3a430(GM_PASS); }
E(fn_8013A540, 4) { py_finalizeState_CarryPlayer_3a540(GM_PASS); }
E(fn_8013A670, 4) { py_executeState_CarryPlayer_3a670(GM_PASS); }
E(fn_8013AAF0, 4) { py_setYoshiBackPos_3aaf0(GM_PASS); }
E(fn_8013ABA0, 4) { py_setPlayerHandPos_3aba0(GM_PASS); }
E(fn_8013B480, 4) { py_setPlayerEatReact_3b480(GM_PASS); }
E(fn_8013B9C0, 4) { py_checkSetFireBall_3b9c0(GM_PASS); }
E(PlayerProjectileShooting, 4) { py_createFireBall_3bb90(GM_PASS); }
E(fn_8013BDD0, 4) { py_initializeState_Fire_3bdd0(GM_PASS); }
E(fn_8013BF10, 4) { py_executeState_Fire_3bf10(GM_PASS); }
E(fn_8013C1B0, 4) { py_setSpinFireBall_3c1b0(GM_PASS); }
E(fn_8013CE00, 4) { py_updatePropelParts_3ce00(GM_PASS); }
E(fn_8013D400, 4) { py_initDemo_DownPose_3d400(GM_PASS); }
E(fn_8013D4E0, 4) { py_initDemo_DownFall_3d4e0(GM_PASS); }
E(fn_8013D7E0, 4) { py_initPlayerDownCommon_3d7e0(GM_PASS); }
E(fn_8013DB00, 4) { py_initializeState_DemoDown_3db00(GM_PASS); }
E(fn_8013DC30, 4) { py_executeState_DemoDown_3dc30(GM_PASS); }
E(fn_8013DE40, 4) { py_initializeState_DemoFallDown_3de40(GM_PASS); }
E(fn_8013DF50, 4) { py_executeState_DemoFallDown_3df50(GM_PASS); }
E(fn_8013E000, 4) { py_initializeState_DemoFireDown_3e000(GM_PASS); }
E(fn_8013E170, 4) { py_executeState_DemoFireDown_3e170(GM_PASS); }
E(fn_80140A30, 4) { py_isEnableDokanInStatus_40a30(GM_PASS); }
E(fn_80140AF0, 4) { py_setDokanIn_40af0(GM_PASS); }
E(fn_80140FF0, 4) { py_change_reverse_scale_set_40ff0(GM_PASS); }
E(fn_80141140, 4) { py_initChangeNormal_41140(GM_PASS); }
E(fn_80141320, 4) { py_executeChangeNormal_41320(GM_PASS); }
E(fn_801414C0, 4) { py_updateChange_414c0(GM_PASS); }
E(fn_801416F0, 4) { py_ccCheckAttack_416f0(GM_PASS); }
E(fn_80141A60, 4) { py_ccCheckStamp_41a60(GM_PASS); }
E(fn_80141BF0, 4) { py_ccCheckSideHit_41bf0(GM_PASS); }
E(fn_80141CD0, 4) { py_ccCallBack_41cd0(GM_PASS); }
E(fn_80142030, 4) { py_setCcData_42030(GM_PASS); }
E(fn_80142430, 4) { py_atCcCallBack_42430(GM_PASS); }
E(fn_80142580, 4) { py_getBgPointData_42580(GM_PASS); }
E(fn_80142660, 4) { py_setBcData_42660(GM_PASS); }
E(fn_80142F20, 4) { py_fn_80143060_42f20(GM_PASS); }
E(fn_801430E0, 4) { py_fn_80143220_430e0(GM_PASS); }
E(fn_801432F0, 4) { py_reviseBcDataCarryPlayer_432f0(GM_PASS); }
E(fn_80143410, 4) { py_reviseBcDataCarryHardBlock_43410(GM_PASS); }
E(fn_80143790, 4) { py_calcTimerProc_43790(GM_PASS); }
E(fn_80143A90, 4) { py_checkBgCrossSub_43a90(GM_PASS); }
E(fn_80143C30, 4) { py_postBgCross_43c30(GM_PASS); }
E(fn_80144030, 4) { py_clearJumpActionInfo_44030(GM_PASS); }
E(RealAcPyDtor, 4) { py_dAcPy_c_446e0(GM_PASS); }
E(fn_801450A0, 4) { py_postExecute_450a0(GM_PASS); }
E(fn_801451F0, 4) { py_selectAction_451f0(GM_PASS); }
E(fn_80145440, 4) { py_executeLastPlayer_45440(GM_PASS); }
E(fn_80145520, 4) { py_executeLastAll_45520(GM_PASS); }
E(fn_80145650, 4) { py_calcModel_45650(GM_PASS); }
E(fn_801459B0, 4) { py_getModelScale_459b0(GM_PASS); }
E(fn_80145CC0, 4) { py_calcStarTimer_45cc0(GM_PASS); }
E(fn_80145E90, 4) { py_fn_80145fd0_45e90(GM_PASS); }
E(fn_801462A0, 4) { py_setDamage2_462a0(GM_PASS); }
E(fn_801465D0, 4) { py_setCenterOffset_465d0(GM_PASS); }
E(fn_801467B0, 4) { py_setPowerup_467b0(GM_PASS); }
E(fn_801469D0, 4) { py_setJump_469d0(GM_PASS); }
E(fn_80147040, 4) { py_setSpinActionReq_47040(GM_PASS); }
E(fn_80147100, 4) { py_setSpinAction_47100(GM_PASS); }
E(fn_801472F0, 4) { py_calcInvalidKeyTimer_472f0(GM_PASS); }
E(fn_80147560, 4) { py_updateItemGetEffect_47560(GM_PASS); }
E(fn_80147820, 4) { py_managePropelFukidashi_47820(GM_PASS); }
E(fn_80147A80, 4) { py_isDrawingFukidashi_47a80(GM_PASS); }
E(fn_80147BD0, 4) { py_sinit_47bd0(GM_PASS); }
E(fn_80128B00, 4) { py_initializeState_WallJump_28b00(GM_PASS); }
E(fn_80128D60, 4) { py_executeState_WallJump_28d60(GM_PASS); }
E(fn_8012AA30, 4) { py_setSlipAction_2aa30(GM_PASS); }
E(fn_8012FCF0, 4) { py_setWaterOutEffect_2fcf0(GM_PASS); }
E(fn_80131790, 4) { py_setSwimAction_FireBall_31790(GM_PASS); }
E(fn_80131870, 4) { py_SwimAction_FireBall_31870(GM_PASS); }
E(fn_80132340, 4) { py_setIvyHangEffect_32340(GM_PASS); }
E(fn_801327F0, 4) { py_initializeState_Vine_327f0(GM_PASS); }
E(fn_80132A80, 4) { py_calcVineSpeed_32a80(GM_PASS); }
E(fn_80132C70, 4) { py_checkVineEnd_32c70(GM_PASS); }
E(fn_80132D40, 4) { py_setVineWalkSE_32d40(GM_PASS); }
E(fn_80132DF0, 4) { py_VineActionIvy_32df0(GM_PASS); }
E(fn_801335D0, 4) { py_executeState_Vine_335d0(GM_PASS); }
E(fn_80133A60, 4) { py_finalizeState_Vine_33a60(GM_PASS); }
E(fn_801393D0, 4) { py_setShakeIce_393d0(GM_PASS); }
E(fn_80139420, 4) { py_getIceDrawPos_39420(GM_PASS); }
E(fn_80139460, 4) { py_fn_801395a0_39460(GM_PASS); }
E(fn_801394A0, 4) { py_initializeState_IceDamage_394a0(GM_PASS); }
E(fn_801395C0, 4) { py_finalizeState_IceDamage_395c0(GM_PASS); }
E(fn_80139640, 4) { py_executeState_IceDamage_39640(GM_PASS); }
E(fn_8013C3A0, 4) { py_clearPropelFlyUpTime_3c3a0(GM_PASS); }
E(fn_8013E850, 4) { py_searchDoorActor_3e850(GM_PASS); }
E(fn_8013E920, 4) { py_initializeState_DemoInDoor_3e920(GM_PASS); }
E(fn_8013EA90, 4) { py_executeState_DemoInDoor_3ea90(GM_PASS); }
E(fn_8013EF50, 4) { py_initializeState_DemoInVine_3ef50(GM_PASS); }
E(fn_8013EFE0, 4) { py_finalizeState_DemoInVine_3efe0(GM_PASS); }
E(fn_8013EFF0, 4) { py_executeState_DemoInVine_3eff0(GM_PASS); }
E(fn_8013F100, 4) { py_isDoorDemoEnable_3f100(GM_PASS); }
E(fn_8013F1C0, 4) { py_setDoorDemo_3f1c0(GM_PASS); }
E(fn_80140590, 4) { py_initializeDemoControl_40590(GM_PASS); }
E(fn_80140CC0, 4) { py_initialVine_40cc0(GM_PASS); }
E(fn_80141640, 4) { py_setFireBallDamage_41640(GM_PASS); }
E(fn_80143590, 4) { py_setFlagGetEffect_43590(GM_PASS); }
E(fn_801435E0, 4) { py_setFollowEffect_435e0(GM_PASS); }
E(fn_80126970, 4) { py_initializeState_SpinHipAttack_26970(GM_PASS); }
E(fn_80126A80, 4) { py_executeState_SpinHipAttack_26a80(GM_PASS); }
E(fn_80126E90, 4) { py_finalizeState_SpinHipAttack_26e90(GM_PASS); }
E(fn_80129CA0, 4) { py_initializeState_SitJump_29ca0(GM_PASS); }
E(fn_80129DA0, 4) { py_finalizeState_SitJump_29da0(GM_PASS); }
E(fn_80129EA0, 4) { py_executeState_SitJump_29ea0(GM_PASS); }
E(fn_80132530, 4) { py_getHangBcOffsetY_32530(GM_PASS); }
E(fn_80135E70, 4) { py_setCatchRopeSE_35e70(GM_PASS); }
E(fn_80135F50, 4) { py_setRopeHasigoSE_35f50(GM_PASS); }
E(fn_80136190, 4) { py_initializeState_TarzanRope_36190(GM_PASS); }
E(fn_80136340, 4) { py_finalizeState_TarzanRope_36340(GM_PASS); }
E(fn_801363C0, 4) { py_setTarzanRopeJump_363c0(GM_PASS); }
E(fn_80136EA0, 4) { py_setTarzanRopeActionHasigoMove_36ea0(GM_PASS); }
E(fn_80136EB0, 4) { py_TarzanRopeActionHasigoMove_36eb0(GM_PASS); }
E(fn_80137130, 4) { py_setTarzanRopeActionHasigoHangUp_37130(GM_PASS); }
E(fn_80137230, 4) { py_TarzanRopeActionHasigoHangUp_37230(GM_PASS); }
E(fn_80137320, 4) { py_executeState_TarzanRope_37320(GM_PASS); }
E(fn_80138DD0, 4) { py_setBalloonInNextgoto_38dd0(GM_PASS); }
E(fn_8013C280, 4) { py_setPropelAction_3c280(GM_PASS); }
E(fn_8013C3F0, 4) { py_calcPropelMoveSpeedF_3c3f0(GM_PASS); }
E(fn_8013C520, 4) { py_setPropelActionFlyInit_3c520(GM_PASS); }
E(fn_8013C6C0, 4) { py_PropelActionFly_3c6c0(GM_PASS); }
E(fn_8013C850, 4) { py_PropelActionFall_3c850(GM_PASS); }
E(fn_8013CA80, 4) { py_initializeState_Propel_3ca80(GM_PASS); }
E(fn_8013CB90, 4) { py_finalizeState_Propel_3cb90(GM_PASS); }
E(fn_8013CC90, 4) { py_executeState_Propel_3cc90(GM_PASS); }
E(fn_8013D060, 4) { py_setPropelSpinSmokeEffect_3d060(GM_PASS); }
E(fn_8013D230, 4) { py_calcPropelFallSpinEffect_3d230(GM_PASS); }
E(fn_8013F350, 4) { py_initializeState_DemoOutDoor_3f350(GM_PASS); }
E(fn_8013F4D0, 4) { py_exeDemoOutDoor_OpenDoor_3f4d0(GM_PASS); }
E(fn_8013F570, 4) { py_initDemoOutDoor_MoveCenter_3f570(GM_PASS); }
E(fn_8013F620, 4) { py_exeDemoOutDoor_MoveCenter_3f620(GM_PASS); }
E(fn_8013F6E0, 4) { py_initDemoOutDoor_MoveInter_3f6e0(GM_PASS); }
E(fn_8013F750, 4) { py_exeDemoOutDoor_MoveInter_3f750(GM_PASS); }
E(fn_8013F950, 4) { py_exeDemoOutDoor_WaitEnter_3f950(GM_PASS); }
E(fn_8013F9A0, 4) { py_executeState_DemoOutDoor_3f9a0(GM_PASS); }
