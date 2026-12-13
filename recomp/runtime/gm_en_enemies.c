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
/* (the build function of profile 530 (the profile at 0x80AE2640): allocates 2808 bytes and
   builds the daEnCoin_c layout (dBg_ctr_c +1332, TileRenderer +1688, the two model sets +1868 /
   +2256), then the vtable 0x80AE264C, +2632..+2640 and +2756 / +2760 cleared; returns the
   object or 0) */
static void coinangle_build_e4e60(GM_CTX) {
    GM_FN(0x809E4E60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(3) = (0 + 2808);
    GM_CALLV(0x809E4E7Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(27) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E4FC4; }
    GM_CALLV(0x809E4E8Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(27) + 1332);
    R(4) = (R(4) + 7848);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E4EA0u, 0x8007F7A0u, 0);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(27) + 1688);
    R(4) = (R(4) + -11000);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E4EB4u, 0x800145B0u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(27) + 1868);
    R(4) = (R(4) + 11640);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E4EC8u, 0x80069020u, 0);
    R(28) = (0 + 0);
    st32(base, (R(27) + 1896), R(28));
    R(3) = (R(27) + 1900);
    GM_CALLV(0x809E4ED8u, 0x80169CD0u, 0);
    R(3) = (R(27) + 1964);
    GM_CALLV(0x809E4EE0u, 0x80169CD0u, 0);
    R(3) = (R(27) + 2028);
    GM_CALLV(0x809E4EE8u, 0x80169CD0u, 0);
    R(31) = (R(27) + 2092);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E4EF4u, 0x80168D10u, 0);
    R(29) = (0 + 0x80AD0000u);
    R(30) = (R(27) + 2148);
    R(29) = (R(29) + 24000);
    st32(base, (R(31) + 0), R(29));
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E4F0Cu, 0x80168D10u, 0);
    st32(base, (R(30) + 0), R(29));
    R(30) = (0 + 0x80330000u);
    R(30) = (R(30) + -27176);
    R(3) = (R(27) + 2216);
    st32(base, (R(27) + 2204), R(30));
    st32(base, (R(27) + 2208), R(28));
    st32(base, (R(27) + 2212), R(28));
    GM_CALLV(0x809E4F2Cu, 0x8016A5E0u, 0);
    R(31) = (0 + 0x80330000u);
    R(4) = (0 + 0x80AE0000u);
    R(31) = (R(31) + -27272);
    st32(base, (R(27) + 2204), R(31));
    R(4) = (R(4) + 7092);
    R(3) = (R(27) + 2256);
    st32(base, (R(27) + 2244), R(28));
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E4F50u, 0x80069020u, 0);
    st32(base, (R(27) + 2284), R(28));
    R(3) = (R(27) + 2288);
    GM_CALLV(0x809E4F5Cu, 0x80169CD0u, 0);
    R(3) = (R(27) + 2352);
    GM_CALLV(0x809E4F64u, 0x80169CD0u, 0);
    R(3) = (R(27) + 2416);
    GM_CALLV(0x809E4F6Cu, 0x80169CD0u, 0);
    R(26) = (R(27) + 2480);
    R(3) = R(26) |R(26);
    GM_CALLV(0x809E4F78u, 0x80168D10u, 0);
    R(25) = (R(27) + 2536);
    st32(base, (R(26) + 0), R(29));
    R(3) = R(25) |R(25);
    GM_CALLV(0x809E4F88u, 0x80168D10u, 0);
    st32(base, (R(25) + 0), R(29));
    R(3) = (R(27) + 2604);
    st32(base, (R(27) + 2592), R(30));
    st32(base, (R(27) + 2596), R(28));
    st32(base, (R(27) + 2600), R(28));
    GM_CALLV(0x809E4FA0u, 0x8016A5E0u, 0);
    st32(base, (R(27) + 2592), R(31));
    R(3) = (0 + 0x80AE0000u);
    R(3) = (R(3) + 9804);
    st32(base, (R(27) + 2632), R(28));
    st32(base, (R(27) + 2636), R(28));
    st32(base, (R(27) + 2640), R(28));
    st32(base, (R(27) + 96), R(3));
    st32(base, (R(27) + 2756), R(28));
    st32(base, (R(27) + 2760), R(28));
L_809E4FC4:;
    R(11) = (f + 48);
    R(3) = R(27) |R(27);
    R(0) = lr;
}
/* (onCreate: z from a constant chosen by the byte 0x80429D28; the start position +1768; returns
   2 with bit 0 of *0x80429D14 set when dBg_c::CoinGetBitCheck says the coin is taken; else the
   position offset by a constant, +1808 = +2788 = 0, the byte +2804 = the settings low byte, the
   scale and +208 / +212, +1680 = 3, fn_800272F0, fn_80027310(this, 3), the dBg_c owner link
   +2756 and the TileRenderer +1688 (tile 30); with no parent found (fn_3_42720)
   StateID_SearchID (0x80B13A48), else fn_3_427C0, fn_3_428D0, fn_3_42600 and the state at
   0x80353930; returns 1) */
static void coinangle_create_e4fe0(GM_CTX) {
    GM_FN(0x809E4FE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(30) = (0 + 0x80AD0000u);
    R(30) = (R(30) + -3160);
    R(29) = R(3) |R(3);
    R(6) = ld8(base, (R(4) + -25304));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5020; }
    { uint32_t ea_ = (R(30) + 0); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
    goto L_809E5028;
L_809E5020:;
    { uint32_t ea_ = (R(30) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
L_809E5028:;
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(3) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].u = fctiw_bits(ctx->f[4].d, 1);
    { uint32_t ea_ = (R(3) + 1768); stfs(base, ea_, ctx->f[4].d); }
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(5) = ld32(base, (f + 20));
    { uint32_t ea_ = (R(3) + 1772); stfs(base, ea_, ctx->f[3].d); }
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    { uint32_t ea_ = (R(3) + 1776); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(31) + -25136));
    GM_CALLV(0x809E5070u, 0x80077810u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5094; }
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 2);
    R(4) = ld32(base, (R(4) + -25324));
    R(0) = ld8(base, (R(4) + 0));
    R(0) = R(0) | 0x1u;
    st8(base, (R(4) + 0), R(0));
    goto L_809E51F8;
L_809E5094:;
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0);
    { uint32_t ea_ = (R(30) + 8); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(0) = (0 + 3);
    { uint32_t ea_ = (R(29) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(30) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[4].d);
    { uint32_t ea_ = (R(30) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    R(4) = ld32(base, (R(29) + 4));
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[2].d); }
    st32(base, (R(29) + 1808), R(5));
    st32(base, (R(29) + 2788), R(5));
    st8(base, (R(29) + 2804), R(4));
    { uint32_t ea_ = (R(29) + 220); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 228); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 208); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 212); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(29) + 1680), R(0));
    GM_CALLV(0x809E50F0u, 0x800272F0u, 0);
    R(4) = ld32(base, (R(29) + 1680));
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E50FCu, 0x80027310u, 0);
    R(31) = ld32(base, (R(31) + -25136));
    R(3) = ld32(base, (R(29) + 2756));
    cr_cmp_u(ctx, 0, R(31), R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E514C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E512C; }
    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E5120; }
    R(5) = (R(5) + -100);
L_809E5120:;
    R(3) = (R(3) + 100);
    R(4) = (R(29) + 2756);
    GM_CALLV(0x809E512Cu, 0x80161800u, 0);
L_809E512C:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E514C; }
    { uint32_t a_ = R(31); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E5140; }
    R(5) = (R(5) + -100);
L_809E5140:;
    R(3) = (R(31) + 100);
    R(4) = (R(29) + 2756);
    GM_CALLV(0x809E514Cu, 0x80161750u, 0);
L_809E514C:;
    R(3) = ld32(base, (R(29) + 2756));
    R(4) = (0 + 0);
    GM_CALLV(0x809E5158u, 0x80078520u, 0);
    R(4) = (R(29) + 1688);
    GM_CALLV(0x809E5160u, 0x80014820u, 0);
    { uint32_t ea_ = (R(30) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 30);
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 1688);
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    st16(base, (R(29) + 1696), R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E518Cu, 0x800146B0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E5194u, 0x809E54F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_809E51C0; }
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 14920);
    ctx->ctr = R(12);
    GM_CALLV(0x809E51BCu, ctx->ctr, 0);
    goto L_809E51F4;
L_809E51C0:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E51C8u, 0x809E5590u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E51D0u, 0x809E56A0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E51D8u, 0x809E53D0u, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80350000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 14640);
    ctx->ctr = R(12);
    GM_CALLV(0x809E51F4u, ctx->ctr, 0);
L_809E51F4:;
    R(3) = (0 + 1);
L_809E51F8:;
    R(0) = lr;
}
/* (onExecute: dBg_ctr_c::release(+1332); in the state at 0x80353930 with a parent id +2788,
   fn_3_428D0 (follow the parent); the state manager +916 executed, dBg_ctr_c::calc, fn_3_42600;
   returns 1) */
static void coinangle_execute_e5220(GM_CTX) {
    GM_FN(0x809E5220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E523Cu, 0x8007F950u, 0);
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x809E5250u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80350000u);
    R(4) = (R(4) + 14640);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x809E5268u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E528C; }
    R(0) = ld32(base, (R(31) + 2788));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E528C; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E528Cu, 0x809E56A0u, 0);
L_809E528C:;
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x809E52A0u, ctx->ctr, 0);
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E52A8u, 0x8007FDA0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E52B0u, 0x809E53D0u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onDraw: returns 1) */
static void coinangle_draw_e52d0(GM_CTX) {
    R(3) = (0 + 1);
}
/* (onDelete: with the dBgGm_c +2756, removes the TileRenderer +1688 from its tile-renderer list
   0; dBg_ctr_c::release(+1332); returns 1) */
static void coinangle_delete_e52e0(GM_CTX) {
    GM_FN(0x809E52E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 2756));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5314; }
    R(3) = R(0) |R(0);
    R(4) = (0 + 0);
    GM_CALLV(0x809E530Cu, 0x80078520u, 0);
    R(4) = (R(31) + 1688);
    GM_CALLV(0x809E5314u, 0x80014860u, 0);
L_809E5314:;
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E531Cu, 0x8007F950u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (places the TileRenderer +1688 at the coin's position (offset by constants of 0x80ACF3A8)
   rotated by -(the s16 +260) (fn_800146F0): in StateID_WaitDown (0x80B13A88) with a scale
   constant chosen by the u16 +1864, otherwise with the scale +220) */
static void coinangle_place_tile_e53d0(GM_CTX) {
    GM_FN(0x809E53D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -3160);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x809E5404u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 14984);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x809E541Cu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E5494; }
    { uint32_t ea_ = (R(31) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1688);
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E5450u, 0x800146A0u, 0);
    R(0) = ld16(base, (R(30) + 1864));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5478; }
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    R(3) = (R(30) + 1688);
    { uint32_t ea_ = (R(31) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = -(int32_t)R(0);
    R(4) = (int16_t)R(0);
    GM_CALLV(0x809E5474u, 0x800146F0u, 0);
    goto L_809E54D0;
L_809E5478:;
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    R(3) = (R(30) + 1688);
    { uint32_t ea_ = (R(31) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = -(int32_t)R(0);
    R(4) = (int16_t)R(0);
    GM_CALLV(0x809E5490u, 0x800146F0u, 0);
    goto L_809E54D0;
L_809E5494:;
    { uint32_t ea_ = (R(31) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1688);
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E54B8u, 0x800146B0u, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    R(3) = (R(30) + 1688);
    { uint32_t ea_ = (R(30) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = -(int32_t)R(0);
    R(4) = (int16_t)R(0);
    GM_CALLV(0x809E54D0u, 0x800146F0u, 0);
L_809E54D0:;
    R(0) = lr;
}
/* (searches the actors of profile 419 whose byte +924 equals the byte +2804 (then +2784 = 0),
   else those of profile 420 whose byte +994 equals it (+2784 = 1); returns the actor found or
   0) */
static void coinangle_find_parent_e54f0(GM_CTX) {
    GM_FN(0x809E54F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (0 + 0);
    goto L_809E5528;
L_809E550C:;
    R(4) = ld8(base, (R(31) + 2804));
    R(0) = ld8(base, (R(3) + 924));
    cr_cmp_u(ctx, 0, R(4), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809E5528; }
    R(0) = (0 + 0);
    st8(base, (R(31) + 2784), R(0));
    goto L_809E5578;
L_809E5528:;
    R(4) = R(3) |R(3);
    R(3) = (0 + 419);
    GM_CALLV(0x809E5534u, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_809E550C; }
    R(3) = (0 + 0);
    goto L_809E5560;
L_809E5544:;
    R(4) = ld8(base, (R(31) + 2804));
    R(0) = ld8(base, (R(3) + 994));
    cr_cmp_u(ctx, 0, R(4), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809E5560; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 2784), R(0));
    goto L_809E5578;
L_809E5560:;
    R(4) = R(3) |R(3);
    R(3) = (0 + 420);
    GM_CALLV(0x809E556Cu, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_809E5544; }
    R(3) = (0 + 0);
L_809E5578:;
    R(0) = lr;
}
/* (attaches to the parent r4: +2788 = its id (word +0); for a profile-420 parent (+2784 = 1)
   the radius +2792 and the angle +2802 from the parent (atan 0x80237ED0, less the parent's
   angle 0x80874A60) and +2800 = this angle +260 less the parent's; otherwise the x / y offset
   from the parent in +2764 / +2768) */
static void coinangle_attach_e5590(GM_CTX) {
    GM_FN(0x809E5590); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(4) + 0));
    st32(base, (R(3) + 2788), R(0));
    R(3) = (f + 16);
    { uint32_t ea_ = (R(4) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809E55D8u, 0x8006CED0u, 0);
    R(0) = ld8(base, (R(30) + 2784));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_809E5660; }
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[2].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    GM_CALLV(0x809E5614u, 0x802BE470u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2792); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E562Cu, 0x80237ED0u, 0);
    st16(base, (R(30) + 2802), R(3));
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E5638u, 0x80874A60u, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 2802));
    R(4) = (int16_t)R(3);
    R(3) = R(31) |R(31);
    R(0) = R(0) - R(4);
    st16(base, (R(30) + 2802), R(0));
    GM_CALLV(0x809E5650u, 0x80874A60u, 0);
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    R(0) = R(0) - R(3);
    st16(base, (R(30) + 2800), R(0));
    goto L_809E5680;
L_809E5660:;
    { uint32_t ea_ = (f + 20); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 2768); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 2764); stfs(base, ea_, ctx->f[0].d); }
L_809E5680:;
    R(0) = lr;
}
/* (follows the parent fBase_c::search(+2788): for kind 1 the angle +260 = +2800 + the parent's
   s16 +260 (+2782 = that angle) and the position = the parent's plus the radius +2792 at the
   angle +2802 (cos / sin), less +208..+216, then 0x80874A90 on the parent; otherwise the angle
   = the parent's + 0x4000 and the position = the parent's plus the offset +2764 / +2768 rotated
   by it, less +208..+216) */
static void coinangle_follow_e56a0(GM_CTX) {
    GM_FN(0x809E56A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(28) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 2788));
    GM_CALLV(0x809E56D0u, 0x80162D00u, 0);
    R(0) = ld8(base, (R(28) + 2784));
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    R(29) = (int16_t)ld16(base, (R(3) + 260));
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_809E57BC; }
    R(3) = (int16_t)ld16(base, (R(28) + 2800));
    R(4) = (f + 14);
    R(0) = (int16_t)ld16(base, (R(28) + 2802));
    R(3) = R(3) + R(29);
    st16(base, (R(28) + 2782), R(29));
    R(0) = R(29) + R(0);
    st16(base, (R(28) + 260), R(3));
    R(29) = (int16_t)R(0);
    st16(base, (f + 14), R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(31) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + -3136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E5734u, 0x80237C40u, 0);
    { uint32_t ea_ = (R(28) + 2792); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 12);
    { uint32_t ea_ = (f + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    st16(base, (f + 12), R(29));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + -3136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E5760u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(28) + 2792); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(28) + 180); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 216); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 212); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 208); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[5].d); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(28) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 176); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(28) + 180); stfs(base, ea_, ctx->f[3].d); }
    GM_CALLV(0x809E57B8u, 0x80874A90u, 0);
    goto L_809E5854;
L_809E57BC:;
    R(29) = (R(29) + 16384);
    st16(base, (R(28) + 260), R(29));
    R(3) = (f + 10);
    st16(base, (f + 10), R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(31) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + -3136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E57E0u, 0x80237C40u, 0);
    st16(base, (f + 8), R(29));
    R(3) = (f + 8);
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + -3136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E57FCu, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(28) + 2764); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 2768); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[2].d * ctx->f[31].d);
    { uint32_t ea_ = (f + 40); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 44); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(28) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d * ctx->f[31].d);
    { uint32_t ea_ = (R(28) + 208); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[8].d - ctx->f[0].d);
    { uint32_t ea_ = (R(28) + 216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 212); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[6].d + ctx->f[5].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[7].d + ctx->f[8].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[5].d);
    { uint32_t ea_ = (R(28) + 180); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[6].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[2].d);
    { uint32_t ea_ = (R(28) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(28) + 176); stfs(base, ea_, ctx->f[0].d); }
L_809E5854:;
    R(0) = lr;
}
/* (the isQuakeDamage slot: returns 1) */
static void coinangle_is_quake_damage_e5ab0(GM_CTX) {
    R(3) = (0 + 1);
}
/* (the destructor: the owner-set nodes +2756 and +2636 removed from their owners (0x80161800),
   then the coin layout destroyed as in daEnCoin_c's (both model sets, the TileRenderer +1688,
   the dBg_ctr_c +1332, dEn_c); FreeFromGameHeap1 when r4 > 0; returns this) */
static void coinangle_dtor_e5ac0(GM_CTX) {
    GM_FN(0x809E5AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E5C48; }
    { uint32_t a_ = R(3); R(0) = a_ + 0xAC4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B10; }
    R(3) = ld32(base, (R(3) + 2756));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5B10; }
    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B04; }
    R(5) = (R(5) + -100);
L_809E5B04:;
    R(3) = (R(3) + 100);
    R(4) = (R(30) + 2756);
    GM_CALLV(0x809E5B10u, 0x80161800u, 0);
L_809E5B10:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5C38; }
    { uint32_t a_ = R(30); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B44; }
    R(3) = ld32(base, (R(30) + 2636));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5B44; }
    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B38; }
    R(5) = (R(5) + -100);
L_809E5B38:;
    R(3) = (R(3) + 100);
    R(4) = (R(30) + 2636);
    GM_CALLV(0x809E5B44u, 0x80161800u, 0);
L_809E5B44:;
    R(3) = (R(30) + 2592);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5B50u, 0x801676A0u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B60; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E5B60u, 0x80168D80u, 0);
L_809E5B60:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E5B70; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E5B70u, 0x80168D80u, 0);
L_809E5B70:;
    R(3) = (R(30) + 2416);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5B7Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 2352);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5B88u, 0x80169D20u, 0);
    R(3) = (R(30) + 2288);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5B94u, 0x80169D20u, 0);
    R(3) = (R(30) + 2256);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5BA0u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5C38; }
    R(3) = (R(30) + 2204);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5BB4u, 0x801676A0u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E5BC4; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E5BC4u, 0x80168D80u, 0);
L_809E5BC4:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E5BD4; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E5BD4u, 0x80168D80u, 0);
L_809E5BD4:;
    R(3) = (R(30) + 2028);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5BE0u, 0x80169D20u, 0);
    R(3) = (R(30) + 1964);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5BECu, 0x80169D20u, 0);
    R(3) = (R(30) + 1900);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5BF8u, 0x80169D20u, 0);
    R(3) = (R(30) + 1868);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5C04u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5C38; }
    R(3) = (R(30) + 1688);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5C18u, 0x800145F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E5C38; }
    R(3) = (R(30) + 1332);
    R(4) = (0 + -1);
    GM_CALLV(0x809E5C2Cu, 0x8007F810u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809E5C38u, 0x80095130u, 0);
L_809E5C38:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809E5C48; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E5C48u, 0x80162920u, 0);
L_809E5C48:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinAngle_c's states SearchID (0x80B13A48) and WaitDown
   (0x80B13A88): sFStateID_c (vtable 0x80AE2CD0), each registered for destruction with
   0x809E5E30) */
static void coinangle_sinit_e5c70(GM_CTX) {
    GM_FN(0x809E5C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 9792);
    R(3) = (R(29) + 1536);
    R(27) = ld32(base, (R(29) + 1536));
    R(6) = (R(29) + 1548);
    R(5) = (R(29) + 1560);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 14904);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1608);
    R(10) = ld32(base, (R(29) + 1548));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1560));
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
    GM_CALLV(0x809E5CF4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 11472);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x809E0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + 24112);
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
    GM_CALLV(0x809E5D5Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1572);
    R(6) = (R(29) + 1584);
    R(5) = (R(29) + 1596);
    R(27) = ld32(base, (R(29) + 1572));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1644);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1584));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1596));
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
    GM_CALLV(0x809E5DBCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 24112);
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
    GM_CALLV(0x809E5E18u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (the build function of profile 404 (the profile at 0x80AE2D08): allocates 2328 bytes and
   builds the first part of the coin layout (dBg_ctr_c +1332, TileRenderer +1688, the model set
   +1868..+2244), then the vtable 0x80AE2D14, a second TileRenderer at +2256, +2292 / +2296
   cleared; returns the object or 0) */
static void coinfloor_build_e5fb0(GM_CTX) {
    GM_FN(0x809E5FB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(3) = (0 + 2328);
    GM_CALLV(0x809E5FCCu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E60A8; }
    GM_CALLV(0x809E5FDCu, 0x80094E80u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(29) + 1332);
    R(4) = (R(4) + 7848);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E5FF0u, 0x8007F7A0u, 0);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(29) + 1688);
    R(4) = (R(4) + -11000);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6004u, 0x800145B0u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(29) + 1868);
    R(4) = (R(4) + 11640);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6018u, 0x80069020u, 0);
    R(30) = (0 + 0);
    st32(base, (R(29) + 1896), R(30));
    R(3) = (R(29) + 1900);
    GM_CALLV(0x809E6028u, 0x80169CD0u, 0);
    R(3) = (R(29) + 1964);
    GM_CALLV(0x809E6030u, 0x80169CD0u, 0);
    R(3) = (R(29) + 2028);
    GM_CALLV(0x809E6038u, 0x80169CD0u, 0);
    R(28) = (R(29) + 2092);
    R(3) = R(28) |R(28);
    GM_CALLV(0x809E6044u, 0x80168D10u, 0);
    R(31) = (0 + 0x80AD0000u);
    R(27) = (R(29) + 2148);
    R(31) = (R(31) + 24000);
    st32(base, (R(28) + 0), R(31));
    R(3) = R(27) |R(27);
    GM_CALLV(0x809E605Cu, 0x80168D10u, 0);
    st32(base, (R(27) + 0), R(31));
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27176);
    st32(base, (R(29) + 2204), R(3));
    R(3) = (R(29) + 2216);
    st32(base, (R(29) + 2208), R(30));
    st32(base, (R(29) + 2212), R(30));
    GM_CALLV(0x809E607Cu, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(3) + -27272);
    st32(base, (R(29) + 2204), R(3));
    R(4) = (R(4) + 11540);
    st32(base, (R(29) + 2244), R(30));
    R(3) = (R(29) + 2256);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E60A0u, 0x800145B0u, 0);
    st32(base, (R(29) + 2292), R(30));
    st32(base, (R(29) + 2296), R(30));
L_809E60A8:;
    R(11) = (f + 32);
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (onCreate: +2304 = 0, the byte +2322 = the settings low byte, the u16 +2320 = settings and
   0xFF00, +2300 = a constant times the settings nibble 4; the scale, fn_800272F0,
   fn_80027310(this, 3), the collider box +792..+804, the dBg_c owner link +2292 and the
   TileRenderer +2256 (tile 30); with no parent (fn_3_43570) the state 0x80B13AC8; else returns
   2 when fn_3_435D0 fails, otherwise fn_3_43720, fn_3_43820 and the state 0x80B13B08; returns
   1) */
static void coinfloor_create_e60d0(GM_CTX) {
    GM_FN(0x809E60D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0);
    R(0) = (0 + 0x43300000u);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -3112);
    { uint32_t ea_ = (R(31) + 24); ctx->f[2].u = ld64(base, ea_); }
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(6) = ld32(base, (R(3) + 4));
    st32(base, (f + 8), R(0));
    R(4) = rotl32(R(6), 16) & 0xFu;
    st32(base, (f + 12), R(4));
    R(4) = R(6) & 0xFF00u;
    { uint32_t ea_ = (f + 8); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (R(3) + 2304), R(5));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(3) + 2322), R(6));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    st16(base, (R(3) + 2320), R(4));
    { uint32_t ea_ = (R(3) + 2300); stfs(base, ea_, ctx->f[1].d); }
    st8(base, (R(3) + 877), R(5));
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809E614Cu, 0x800272F0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 3);
    GM_CALLV(0x809E6158u, 0x80027310u, 0);
    { uint32_t ea_ = (R(31) + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 792); stfs(base, ea_, ctx->f[2].d); }
    R(4) = ld32(base, (R(29) + 2292));
    { uint32_t ea_ = (R(29) + 796); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 800); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 804); stfs(base, ea_, ctx->f[0].d); }
    R(30) = ld32(base, (R(3) + -25136));
    cr_cmp_u(ctx, 0, R(30), R(4));
    if ((CR_BIT(ctx, 2))) { goto L_809E61C8; }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E61A8; }
    { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E619C; }
    R(5) = (R(5) + -100);
L_809E619C:;
    R(3) = (R(4) + 100);
    R(4) = (R(29) + 2292);
    GM_CALLV(0x809E61A8u, 0x80161800u, 0);
L_809E61A8:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E61C8; }
    { uint32_t a_ = R(30); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E61BC; }
    R(5) = (R(5) + -100);
L_809E61BC:;
    R(3) = (R(30) + 100);
    R(4) = (R(29) + 2292);
    GM_CALLV(0x809E61C8u, 0x80161750u, 0);
L_809E61C8:;
    R(3) = ld32(base, (R(29) + 2292));
    R(4) = (0 + 0);
    GM_CALLV(0x809E61D4u, 0x80078520u, 0);
    R(4) = (R(29) + 2256);
    GM_CALLV(0x809E61DCu, 0x80014820u, 0);
    { uint32_t ea_ = (R(31) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 30);
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 2256);
    { uint32_t ea_ = (R(29) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    st16(base, (R(29) + 2264), R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E6208u, 0x800146B0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E6210u, 0x809E6340u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_809E623C; }
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 15048);
    ctx->ctr = R(12);
    GM_CALLV(0x809E6238u, ctx->ctr, 0);
    goto L_809E6280;
L_809E623C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E6244u, 0x809E63A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E6254; }
    R(3) = (0 + 2);
    goto L_809E6284;
L_809E6254:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E625Cu, 0x809E64F0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E6264u, 0x809E65F0u, 0);
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 15112);
    ctx->ctr = R(12);
    GM_CALLV(0x809E6280u, ctx->ctr, 0);
L_809E6280:;
    R(3) = (0 + 1);
L_809E6284:;
    R(0) = lr;
}
/* (onExecute: the state manager +916 executed (vfunc +16); returns 1) */
static void coinfloor_execute_e62a0(GM_CTX) {
    GM_FN(0x809E62A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x809E62BCu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (onDraw: returns 1) */
static void coinfloor_draw_e62d0(GM_CTX) {
    R(3) = (0 + 1);
}
/* (onDelete: with the dBgGm_c +2292, removes the TileRenderer +2256 from its tile-renderer list
   0; dBg_ctr_c::release(+1332); returns 1) */
static void coinfloor_delete_e62e0(GM_CTX) {
    GM_FN(0x809E62E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 2292));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E6314; }
    R(3) = R(0) |R(0);
    R(4) = (0 + 0);
    GM_CALLV(0x809E630Cu, 0x80078520u, 0);
    R(4) = (R(31) + 2256);
    GM_CALLV(0x809E6314u, 0x80014860u, 0);
L_809E6314:;
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E631Cu, 0x8007F950u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (searches the actors of profile 609 for one whose byte +1268 equals the byte +2322; returns
   it or 0) */
static void coinfloor_find_floor_e6340(GM_CTX) {
    GM_FN(0x809E6340); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (0 + 0);
    goto L_809E6370;
L_809E635C:;
    R(4) = ld8(base, (R(31) + 2322));
    R(0) = ld8(base, (R(3) + 1268));
    cr_cmp_u(ctx, 0, R(4), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809E6370; }
    goto L_809E6388;
L_809E6370:;
    R(4) = R(3) |R(3);
    R(3) = (0 + 609);
    GM_CALLV(0x809E637Cu, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_809E635C; }
    R(3) = (0 + 0);
L_809E6388:;
    R(0) = lr;
}
/* (attaches to the floor actor r4: +2304 = its id; the radius +2308 = a constant + +2300 + its
   float +1236; the position +2312 / +2316 = its centre (+1208..+1216) plus the radius at the
   angle 0x4000 - the u16 +2320; returns 0 with bit 0 of *0x80429D14 set when
   dBg_c::CoinGetBitCheck says that coin is taken, else 1) */
static void coinfloor_attach_e63a0(GM_CTX) {
    GM_FN(0x809E63A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AD0000u);
    R(6) = (f + 10);
    { uint32_t ea_ = (R(5) + -3092); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(3) |R(3);
    R(0) = ld32(base, (R(4) + 0));
    st32(base, (R(3) + 2304), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 2320));
    { uint32_t ea_ = (R(4) + 1236); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2300); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t a_ = R(0); R(0) = 0x4000u - a_; ctx->xer_ca = 0x4000u >= a_; }
    R(30) = (int16_t)R(0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 2308); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(4) + 1216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 1212); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 1208); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    st16(base, (f + 10), R(0));
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(31) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + -3080); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E6420u, 0x80237C40u, 0);
    { uint32_t ea_ = (R(29) + 2308); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 8);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    st16(base, (f + 8), R(30));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + -3080); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E644Cu, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(29) + 2308); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0x80430000u);
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].u = fctiw_bits(ctx->f[2].d, 1);
    { uint32_t ea_ = (R(29) + 2312); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
    { uint32_t ea_ = (f + 24); st64(base, ea_, ctx->f[0].u); }
    { uint32_t ea_ = (R(29) + 2316); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
    R(4) = ld32(base, (f + 28));
    R(6) = ld8(base, (R(5) + -25304));
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    R(4) = R(4) & 0xFFFFu;
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    R(3) = ld32(base, (R(3) + -25136));
    { uint32_t ea_ = (f + 32); st64(base, ea_, ctx->f[0].u); }
    R(5) = ld32(base, (f + 36));
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x809E64A4u, 0x80077810u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E64C8; }
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0);
    R(4) = ld32(base, (R(4) + -25324));
    R(0) = ld8(base, (R(4) + 0));
    R(0) = R(0) | 0x1u;
    st8(base, (R(4) + 0), R(0));
    goto L_809E64CC;
L_809E64C8:;
    R(3) = (0 + 1);
L_809E64CC:;
    R(0) = lr;
}
/* (follows the floor fBase_c::search(+2304): the position = its centre (+1208..+1216) plus the
   radius +2308 at the angle (its s16 +260 + 0x4000 - the u16 +2320), and +260 = that angle -
   0x4000; without the floor dStageActor_c::Delete(0)) */
static void coinfloor_follow_e64f0(GM_CTX) {
    GM_FN(0x809E64F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    R(3) = ld32(base, (R(3) + 2304));
    GM_CALLV(0x809E6514u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E65C4; }
    R(4) = (int16_t)ld16(base, (R(3) + 260));
    R(5) = (f + 10);
    { uint32_t ea_ = (R(3) + 1216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1212); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (R(4) + 16384);
    R(4) = (int16_t)ld16(base, (R(29) + 2320));
    { uint32_t ea_ = (R(3) + 1208); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = R(0) - R(4);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    R(30) = (int16_t)R(0);
    st16(base, (f + 10), R(0));
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(31) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + -3080); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E6564u, 0x80237C40u, 0);
    { uint32_t ea_ = (R(29) + 2308); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (f + 8);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    st16(base, (f + 8), R(30));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + -3080); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x809E6590u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(29) + 2308); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (R(30) + -16384);
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
    { uint32_t ea_ = (R(29) + 180); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[1].d); }
    st16(base, (R(29) + 260), R(0));
    goto L_809E65D0;
L_809E65C4:;
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x809E65D0u, 0x80064D10u, 0);
L_809E65D0:;
    R(0) = lr;
}
/* (the TileRenderer +2256 placed at the coin's position offset by a constant
   (TileRenderer::setPosition) and rotated by -(the s16 +260) with the scale +220 (fn_800146F0)) */
static void coinfloor_place_tile_e65f0(GM_CTX) {
    GM_FN(0x809E65F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + -3092); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    R(3) = (R(3) + 2256);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    GM_CALLV(0x809E662Cu, 0x800146B0u, 0);
    R(0) = (int16_t)ld16(base, (R(31) + 260));
    R(3) = (R(31) + 2256);
    { uint32_t ea_ = (R(31) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = -(int32_t)R(0);
    R(4) = (int16_t)R(0);
    GM_CALLV(0x809E6644u, 0x800146F0u, 0);
    R(0) = lr;
}
/* (empty) */
static void empty_e6700(GM_CTX) {

}
/* (dBg_ctr_c::release(+1332), fn_3_43720 (follow the floor); when fn_80036A70(this) is nonzero
   dBg_c::CoinGetBitSet at (+2312, -+2316) on the layer byte +911; dBg_ctr_c::calc, fn_3_43820) */
static void coinfloor_anglemove_exec_e6720(GM_CTX) {
    GM_FN(0x809E6720); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E673Cu, 0x8007F950u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E6744u, 0x809E64F0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E674Cu, 0x80036A70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E6790; }
    { uint32_t ea_ = (R(31) + 2316); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 2312); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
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
    GM_CALLV(0x809E6790u, 0x800777B0u, 0);
L_809E6790:;
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E6798u, 0x8007FDA0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E67A0u, 0x809E65F0u, 0);
    R(0) = lr;
}
/* (the destructor: the owner-set node +2292 removed (0x80161800), the TileRenderer +2256, the
   model set +2204..+1868, the TileRenderer +1688, the dBg_ctr_c +1332 and dEn_c destroyed;
   FreeFromGameHeap1 when r4 > 0; returns this) */
static void coinfloor_dtor_e67c0(GM_CTX) {
    GM_FN(0x809E67C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E68C4; }
    { uint32_t a_ = R(3); R(0) = a_ + 0x8F4u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E6810; }
    R(3) = ld32(base, (R(3) + 2292));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E6810; }
    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E6804; }
    R(5) = (R(5) + -100);
L_809E6804:;
    R(3) = (R(3) + 100);
    R(4) = (R(30) + 2292);
    GM_CALLV(0x809E6810u, 0x80161800u, 0);
L_809E6810:;
    R(3) = (R(30) + 2256);
    R(4) = (0 + -1);
    GM_CALLV(0x809E681Cu, 0x800145F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E68B4; }
    R(3) = (R(30) + 2204);
    R(4) = (0 + -1);
    GM_CALLV(0x809E6830u, 0x801676A0u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E6840; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E6840u, 0x80168D80u, 0);
L_809E6840:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E6850; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E6850u, 0x80168D80u, 0);
L_809E6850:;
    R(3) = (R(30) + 2028);
    R(4) = (0 + -1);
    GM_CALLV(0x809E685Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 1964);
    R(4) = (0 + -1);
    GM_CALLV(0x809E6868u, 0x80169D20u, 0);
    R(3) = (R(30) + 1900);
    R(4) = (0 + -1);
    GM_CALLV(0x809E6874u, 0x80169D20u, 0);
    R(3) = (R(30) + 1868);
    R(4) = (0 + -1);
    GM_CALLV(0x809E6880u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E68B4; }
    R(3) = (R(30) + 1688);
    R(4) = (0 + -1);
    GM_CALLV(0x809E6894u, 0x800145F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E68B4; }
    R(3) = (R(30) + 1332);
    R(4) = (0 + -1);
    GM_CALLV(0x809E68A8u, 0x8007F810u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809E68B4u, 0x80095130u, 0);
L_809E68B4:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809E68C4; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E68C4u, 0x80162920u, 0);
L_809E68C4:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinFloor_c's states FloorSearch (0x80B13AC8) and AngleMove
   (0x80B13B08): sFStateID_c (vtable 0x80AE339C), each registered for destruction with
   0x809E6AA0) */
static void coinfloor_sinit_e68e0(GM_CTX) {
    GM_FN(0x809E68E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 11528);
    R(3) = (R(29) + 1536);
    R(27) = ld32(base, (R(29) + 1536));
    R(6) = (R(29) + 1548);
    R(5) = (R(29) + 1560);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 15032);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1608);
    R(10) = ld32(base, (R(29) + 1548));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1560));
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
    GM_CALLV(0x809E6964u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 13212);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x809E0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + 27296);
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
    GM_CALLV(0x809E69CCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1572);
    R(6) = (R(29) + 1584);
    R(5) = (R(29) + 1596);
    R(27) = ld32(base, (R(29) + 1572));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1648);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1584));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1596));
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
    GM_CALLV(0x809E6A2Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 27296);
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
    GM_CALLV(0x809E6A88u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (the build function of profile 402 (the profile at 0x80AE33D0): allocates 2560 bytes and
   builds the first part of the coin layout (dBg_ctr_c +1332, TileRenderer +1688, the model set
   +1868..+2244), then the vtable 0x80AE33E8 and an mEf::levelEffect_c at +2256 (EGG::Effect,
   vtable 0x80329958, +276..+292 cleared); returns the object or 0) */
static void coinjugem_build_e6c20(GM_CTX) {
    GM_FN(0x809E6C20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(3) = (0 + 2560);
    GM_CALLV(0x809E6C3Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E6D38; }
    GM_CALLV(0x809E6C4Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(29) + 1332);
    R(4) = (R(4) + 7848);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6C60u, 0x8007F7A0u, 0);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(29) + 1688);
    R(4) = (R(4) + -11000);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6C74u, 0x800145B0u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(29) + 1868);
    R(4) = (R(4) + 11640);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6C88u, 0x80069020u, 0);
    R(30) = (0 + 0);
    st32(base, (R(29) + 1896), R(30));
    R(3) = (R(29) + 1900);
    GM_CALLV(0x809E6C98u, 0x80169CD0u, 0);
    R(3) = (R(29) + 1964);
    GM_CALLV(0x809E6CA0u, 0x80169CD0u, 0);
    R(3) = (R(29) + 2028);
    GM_CALLV(0x809E6CA8u, 0x80169CD0u, 0);
    R(28) = (R(29) + 2092);
    R(3) = R(28) |R(28);
    GM_CALLV(0x809E6CB4u, 0x80168D10u, 0);
    R(31) = (0 + 0x80AD0000u);
    R(27) = (R(29) + 2148);
    R(31) = (R(31) + 24000);
    st32(base, (R(28) + 0), R(31));
    R(3) = R(27) |R(27);
    GM_CALLV(0x809E6CCCu, 0x80168D10u, 0);
    st32(base, (R(27) + 0), R(31));
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -27176);
    st32(base, (R(29) + 2204), R(3));
    R(3) = (R(29) + 2216);
    st32(base, (R(29) + 2208), R(30));
    st32(base, (R(29) + 2212), R(30));
    GM_CALLV(0x809E6CECu, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(3) + -27272);
    st32(base, (R(29) + 2204), R(3));
    R(31) = (R(29) + 2256);
    R(4) = (R(4) + 13288);
    st32(base, (R(29) + 2244), R(30));
    R(3) = R(31) |R(31);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x809E6D14u, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -26280);
    st32(base, (R(31) + 0), R(3));
    st32(base, (R(31) + 276), R(30));
    st32(base, (R(31) + 280), R(30));
    st8(base, (R(31) + 284), R(30));
    st8(base, (R(31) + 285), R(30));
    st32(base, (R(31) + 288), R(30));
    st32(base, (R(31) + 292), R(30));
L_809E6D38:;
    R(11) = (f + 32);
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (onCreate: fn_800277A0(this, 0), the byte +877 cleared, the scale constant 0x80ACF400,
   fn_800272F0, fn_80027380(this, 3), fn_800273F0, the state daEnCoinJugem_c::StateID_JugemHold
   (0x80B13B48); returns 1) */
static void coinjugem_create_e6d60(GM_CTX) {
    GM_FN(0x809E6D60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    GM_CALLV(0x809E6D7Cu, 0x800277A0u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -3072); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    st8(base, (R(31) + 877), R(0));
    { uint32_t ea_ = (R(31) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 228); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809E6DA0u, 0x800272F0u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x809E6DACu, 0x80027380u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E6DB4u, 0x800273F0u, 0);
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 15176);
    ctx->ctr = R(12);
    GM_CALLV(0x809E6DD0u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onExecute: the state manager +916 executed, dStageActor_c::checkZoneBoundaries(0); returns
   1) */
static void coinjugem_execute_e6df0(GM_CTX) {
    GM_FN(0x809E6DF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x809E6E18u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x809E6E24u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onDraw: fn_3_440F0 (follow the holder), then fn_80027E00(this, 0, the float 0x8042B350);
   returns 1) */
static void coinjugem_draw_e6e40(GM_CTX) {
    GM_FN(0x809E6E40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x809E6E58u, 0x809E6EC0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(4) + -19632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    GM_CALLV(0x809E6E6Cu, 0x80027E00u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onDelete: dBg_ctr_c::release(+1332); returns 1) */
static void coinjugem_delete_e6e90(GM_CTX) {
    GM_FN(0x809E6E90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E6EA4u, 0x8007F950u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (with the byte +2556 set and the holder fBase_c::search(+2552) found: the position = its
   +2040..+2048 with y lowered by the float 0x8042B354, and its s16 +258 copied) */
static void coinjugem_follow_holder_e6ec0(GM_CTX) {
    GM_FN(0x809E6EC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 2556));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E6F20; }
    R(3) = ld32(base, (R(3) + 2552));
    GM_CALLV(0x809E6EE8u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E6F20; }
    { uint32_t ea_ = (R(3) + 2040); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(4) + -19628); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2044); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 2048); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (R(31) + 258), R(0));
L_809E6F20:;
    R(0) = lr;
}
/* (empty) */
static void empty_e6f40(GM_CTX) {

}
/* (z +180 = the constant 0x80ACF404) */
static void coinjugem_set_z_e6f50(GM_CTX) {
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + -3068); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
}
/* (when the byte +2556 is clear, changes to daEnCoinJugem_c::StateID_Jugemthrow (0x80B13B88)
   through doStateChange (vfunc +212), a tail call) */
static void coinjugem_check_release_e6f60(GM_CTX) {
    R(0) = ld8(base, (R(3) + 2556));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) return;
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 15240);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}
/* (a tail call to fn_80027470(this, 1)) */
static void coinjugem_c_e6f90(GM_CTX) {
    R(4) = (0 + 1);
    GM_TAIL(0x80027470u, 0); return;
}
/* (dBg_ctr_c::release(+1332), HandleYSpeed, doSpriteMovement; unless bit 0 of fn_80027B00(this,
   0, 0, a constant) is set, the effect "Wm_ob_coin" at the position (y raised by a constant)
   through the levelEffect +2256 (vfunc +160); then fn_80027A60, fn_80036A70, fn_80027D70 and
   dBg_ctr_c::calc) */
static void coinjugem_throw_exec_e6fb0(GM_CTX) {
    GM_FN(0x809E6FB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E6FCCu, 0x8007F950u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E6FD4u, 0x8006CDE0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E6FDCu, 0x800955F0u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(4) + -3064); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    R(5) = (0 + 0);
    GM_CALLV(0x809E6FF4u, 0x80027B00u, 0);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809E704C; }
    R(5) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80AE0000u);
    { uint32_t ea_ = (R(5) + -3060); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 2256);
    { uint32_t ea_ = (R(31) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(4) + 13276);
    { uint32_t ea_ = (R(31) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(6) = (f + 8);
    { uint32_t ea_ = (R(31) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[3].d); }
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 2256));
    R(12) = ld32(base, (R(12) + 160));
    ctx->ctr = R(12);
    GM_CALLV(0x809E704Cu, ctx->ctr, 0);
L_809E704C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E7054u, 0x80027A60u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E705Cu, 0x80036A70u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E7064u, 0x80027D70u, 0);
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E706Cu, 0x8007FDA0u, 0);
    R(0) = lr;
}
/* (creates actor 402 with settings 0 at the position r3 (dStageActor_c::create, no rotation,
   layer 0); a tail call) */
static void coinjugem_spawn_e7080(GM_CTX) {
    R(5) = R(3) |R(3);
    R(3) = (0 + 402);
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_TAIL(0x80064610u, 0); return;
}
/* (the destructor: the levelEffect +2256 (EGG::Effect), the model set +2204..+1868, the
   TileRenderer +1688, the dBg_ctr_c +1332 and dEn_c destroyed; FreeFromGameHeap1 when r4 > 0;
   returns this) */
static void coinjugem_dtor_e70b0(GM_CTX) {
    GM_FN(0x809E70B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E71B0; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x8D0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_809E7108; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x809E70F4u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E7108; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x809E7108u, 0x802D7B20u, 0);
L_809E7108:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E71A0; }
    R(3) = (R(29) + 2204);
    R(4) = (0 + -1);
    GM_CALLV(0x809E711Cu, 0x801676A0u, 0);
    { uint32_t a_ = R(29); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E712C; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E712Cu, 0x80168D80u, 0);
L_809E712C:;
    { uint32_t a_ = R(29); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E713C; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E713Cu, 0x80168D80u, 0);
L_809E713C:;
    R(3) = (R(29) + 2028);
    R(4) = (0 + -1);
    GM_CALLV(0x809E7148u, 0x80169D20u, 0);
    R(3) = (R(29) + 1964);
    R(4) = (0 + -1);
    GM_CALLV(0x809E7154u, 0x80169D20u, 0);
    R(3) = (R(29) + 1900);
    R(4) = (0 + -1);
    GM_CALLV(0x809E7160u, 0x80169D20u, 0);
    R(3) = (R(29) + 1868);
    R(4) = (0 + -1);
    GM_CALLV(0x809E716Cu, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E71A0; }
    R(3) = (R(29) + 1688);
    R(4) = (0 + -1);
    GM_CALLV(0x809E7180u, 0x800145F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E71A0; }
    R(3) = (R(29) + 1332);
    R(4) = (0 + -1);
    GM_CALLV(0x809E7194u, 0x8007F810u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x809E71A0u, 0x80095130u, 0);
L_809E71A0:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809E71B0; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x809E71B0u, 0x80162920u, 0);
L_809E71B0:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinJugem_c's states JugemHold (0x80B13B48) and Jugemthrow
   (0x80B13B88): sFStateID_c (vtable 0x80AE3A68), each registered for destruction with
   0x809E7390) */
static void coinjugem_sinit_e71d0(GM_CTX) {
    GM_FN(0x809E71D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 13264);
    R(3) = (R(29) + 1544);
    R(27) = ld32(base, (R(29) + 1544));
    R(6) = (R(29) + 1556);
    R(5) = (R(29) + 1568);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 15160);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1616);
    R(10) = ld32(base, (R(29) + 1556));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1568));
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
    GM_CALLV(0x809E7254u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 14952);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x809E0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + 29584);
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
    GM_CALLV(0x809E72BCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1580);
    R(6) = (R(29) + 1592);
    R(5) = (R(29) + 1604);
    R(27) = ld32(base, (R(29) + 1580));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1652);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1592));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1604));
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
    GM_CALLV(0x809E731Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 29584);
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
    GM_CALLV(0x809E7378u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinJump_c::StateID_Jump at 0x80B13BC8: an sFStateID_c (vtable
   0x80AE40E4) registered for destruction with 0x809E7C60) */
static void coinjump_sinit_e7b50(GM_CTX) {
    GM_FN(0x809E7B50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AE0000u);
    R(7) = (R(7) + 15008);
    R(3) = (R(7) + 1536);
    R(6) = (R(7) + 1548);
    R(5) = (R(7) + 1560);
    R(4) = (R(7) + 1572);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 1536));
    R(10) = ld32(base, (R(7) + 1548));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 15304);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 1560));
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
    GM_CALLV(0x809E7BD4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(29) + 15304);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 16612);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x809E0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 31840);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 15288);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 15304), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809E7C40u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinVolt_c::StateID_SearchID at 0x80B13C08: an sFStateID_c
   (vtable 0x80AE4760) registered for destruction with 0x809E8790) */
static void coinvolt_sinit_e8680(GM_CTX) {
    GM_FN(0x809E8680); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AE0000u);
    R(7) = (R(7) + 16664);
    R(3) = (R(7) + 1536);
    R(6) = (R(7) + 1548);
    R(5) = (R(7) + 1560);
    R(4) = (R(7) + 1572);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 1536));
    R(10) = ld32(base, (R(7) + 1548));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 15368);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 1560));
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
    GM_CALLV(0x809E8704u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(29) + 15368);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + 18272);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -30832);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 15352);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 15368), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809E8770u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinWater_c::StateID_Wait at 0x80B13C48: an sFStateID_c
   (vtable 0x80AE4DDC) registered with 0x809E93D0; then four floats at 0x80B13C78 from the
   constants 0x80ACF480+36, +16, +16, +40) */
static void coinwater_sinit_e9280(GM_CTX) {
    GM_FN(0x809E9280); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AE0000u);
    R(7) = (R(7) + 18328);
    R(3) = (R(7) + 1536);
    R(31) = (0 + 0x80AD0000u);
    R(6) = (R(7) + 1548);
    R(5) = (R(7) + 1560);
    R(30) = (0 + 0x80B10000u);
    R(4) = (R(7) + 1572);
    R(31) = (R(31) + -2944);
    R(30) = (R(30) + 15416);
    R(28) = ld32(base, (R(7) + 1536));
    R(10) = ld32(base, (R(7) + 1548));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(30) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 1560));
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
    GM_CALLV(0x809E9314u, 0x8015F7C0u, 0);
    R(28) = (0 + 0x80AE0000u);
    R(3) = (R(30) + 16);
    R(29) = ld32(base, (f + 48));
    R(28) = (R(28) + 19932);
    R(12) = ld32(base, (f + 52));
    R(4) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 56));
    R(4) = (R(4) + -27696);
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
    GM_CALLV(0x809E937Cu, 0x809A2E40u, 0);
    { uint32_t ea_ = (R(31) + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(30) + 64);
    { uint32_t ea_ = (R(31) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 40); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 64); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
}
/* (the build function of profile 406 (the profile at 0x80AE4E10): allocates 2792 bytes and
   builds the daEnCoin_c layout (dBg_ctr_c +1332, TileRenderer +1688, the two model sets +1868 /
   +2256), then the vtable 0x80AE4E1C, +2632..+2640 cleared; returns the object or 0) */
static void coinwind_build_e9550(GM_CTX) {
    GM_FN(0x809E9550); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(3) = (0 + 2792);
    GM_CALLV(0x809E956Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(27) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E96AC; }
    GM_CALLV(0x809E957Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(27) + 1332);
    R(4) = (R(4) + 7848);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E9590u, 0x8007F7A0u, 0);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(27) + 1688);
    R(4) = (R(4) + -11000);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E95A4u, 0x800145B0u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(27) + 1868);
    R(4) = (R(4) + 11640);
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E95B8u, 0x80069020u, 0);
    R(28) = (0 + 0);
    st32(base, (R(27) + 1896), R(28));
    R(3) = (R(27) + 1900);
    GM_CALLV(0x809E95C8u, 0x80169CD0u, 0);
    R(3) = (R(27) + 1964);
    GM_CALLV(0x809E95D0u, 0x80169CD0u, 0);
    R(3) = (R(27) + 2028);
    GM_CALLV(0x809E95D8u, 0x80169CD0u, 0);
    R(31) = (R(27) + 2092);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E95E4u, 0x80168D10u, 0);
    R(29) = (0 + 0x80AD0000u);
    R(30) = (R(27) + 2148);
    R(29) = (R(29) + 24000);
    st32(base, (R(31) + 0), R(29));
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E95FCu, 0x80168D10u, 0);
    st32(base, (R(30) + 0), R(29));
    R(30) = (0 + 0x80330000u);
    R(30) = (R(30) + -27176);
    R(3) = (R(27) + 2216);
    st32(base, (R(27) + 2204), R(30));
    st32(base, (R(27) + 2208), R(28));
    st32(base, (R(27) + 2212), R(28));
    GM_CALLV(0x809E961Cu, 0x8016A5E0u, 0);
    R(31) = (0 + 0x80330000u);
    R(4) = (0 + 0x80AE0000u);
    R(31) = (R(31) + -27272);
    st32(base, (R(27) + 2204), R(31));
    R(4) = (R(4) + 7092);
    R(3) = (R(27) + 2256);
    st32(base, (R(27) + 2244), R(28));
    st32(base, (R(27) + 96), R(4));
    GM_CALLV(0x809E9640u, 0x80069020u, 0);
    st32(base, (R(27) + 2284), R(28));
    R(3) = (R(27) + 2288);
    GM_CALLV(0x809E964Cu, 0x80169CD0u, 0);
    R(3) = (R(27) + 2352);
    GM_CALLV(0x809E9654u, 0x80169CD0u, 0);
    R(3) = (R(27) + 2416);
    GM_CALLV(0x809E965Cu, 0x80169CD0u, 0);
    R(26) = (R(27) + 2480);
    R(3) = R(26) |R(26);
    GM_CALLV(0x809E9668u, 0x80168D10u, 0);
    R(25) = (R(27) + 2536);
    st32(base, (R(26) + 0), R(29));
    R(3) = R(25) |R(25);
    GM_CALLV(0x809E9678u, 0x80168D10u, 0);
    st32(base, (R(25) + 0), R(29));
    R(3) = (R(27) + 2604);
    st32(base, (R(27) + 2592), R(30));
    st32(base, (R(27) + 2596), R(28));
    st32(base, (R(27) + 2600), R(28));
    GM_CALLV(0x809E9690u, 0x8016A5E0u, 0);
    st32(base, (R(27) + 2592), R(31));
    R(3) = (0 + 0x80AE0000u);
    R(3) = (R(3) + 19996);
    st32(base, (R(27) + 2632), R(28));
    st32(base, (R(27) + 2636), R(28));
    st32(base, (R(27) + 2640), R(28));
    st32(base, (R(27) + 96), R(3));
L_809E96AC:;
    R(11) = (f + 48);
    R(3) = R(27) |R(27);
    R(0) = lr;
}
/* (onCreate: +2784 = one of two constants by whether the settings nibble 0 is zero;
   fn_800277A0(this, 0), the byte +877 cleared, the scale constant, fn_800272F0,
   fn_80027380(this, 3), fn_800273F0, then daEnCoinWind_c::StateID_WindMove (0x80B13CA8);
   returns 1) */
static void coinwind_create_e96d0(GM_CTX) {
    GM_FN(0x809E96D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -2896);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809E9708; }
    { uint32_t ea_ = (R(31) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2784); stfs(base, ea_, ctx->f[0].d); }
    goto L_809E9710;
L_809E9708:;
    { uint32_t ea_ = (R(31) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2784); stfs(base, ea_, ctx->f[0].d); }
L_809E9710:;
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809E971Cu, 0x800277A0u, 0);
    { uint32_t ea_ = (R(31) + 16); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    st8(base, (R(30) + 877), R(0));
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 228); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809E973Cu, 0x800272F0u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 3);
    GM_CALLV(0x809E9748u, 0x80027380u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9750u, 0x800273F0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 15528);
    ctx->ctr = R(12);
    GM_CALLV(0x809E976Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onExecute: the state manager +916 executed, dStageActor_c::checkZoneBoundaries(0); returns
   1) */
static void coinwind_execute_e9790(GM_CTX) {
    GM_FN(0x809E9790); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x809E97B8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x809E97C4u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (onDraw: fn_80027E00(this, 0, the float 0x8042B350); returns 1) */
static void coinwind_draw_e97e0(GM_CTX) {
    GM_FN(0x809E97E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80430000u);
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(5) + -19632); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x809E97FCu, 0x80027E00u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (onDelete: dBg_ctr_c::release(+1332); returns 1) */
static void coinwind_delete_e9810(GM_CTX) {
    GM_FN(0x809E9810); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E9824u, 0x8007F950u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (the POW-block slot (+324): for r4 = 1 while in StateID_WindMove (0x80B13CA8), changes to
   StateID_PowDown (0x80B13CE8)) */
static void coinwind_pow_e9840(GM_CTX) {
    GM_FN(0x809E9840); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(31) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { goto L_809E98B0; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x809E986Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 15528);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x809E9884u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E98B0; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 15592);
    ctx->ctr = R(12);
    GM_CALLV(0x809E98B0u, ctx->ctr, 0);
L_809E98B0:;
    R(0) = lr;
}
/* (the wind push: with the actor of profile 121 (fBase_c::search), the x speed +232 = the
   factor +2784 times its float +920, added to x, and the s16 angle +258 turned by (int)(a
   constant times (a constant + its float +916))) */
static void coinwind_blow_e98d0(GM_CTX) {
    GM_FN(0x809E98D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(31) = R(3) |R(3);
    R(3) = (0 + 121);
    GM_CALLV(0x809E98F0u, 0x80162D50u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9918; }
    { uint32_t ea_ = (R(3) + 920); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 2784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = ctx->f[3].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_809E9924; }
    goto L_809E9924;
L_809E9918:;
    { uint32_t ea_ = (R(3) + 920); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 2784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
L_809E9924:;
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(5) + -2868); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0x80AD0000u);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[3].d);
    { uint32_t ea_ = (R(4) + -2872); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (int16_t)ld16(base, (R(31) + 258));
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 916); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[0].u); }
    R(3) = ld32(base, (f + 12));
    R(0) = R(0) + R(3);
    st16(base, (R(31) + 258), R(0));
    R(0) = lr;
}
/* (empty) */
static void empty_e9980(GM_CTX) {

}
/* (empty) */
static void empty_e9990(GM_CTX) {

}
/* (dBg_ctr_c::release(+1332), fn_80036A70, fn_3_46B00 (the wind push), dBg_ctr_c::calc) */
static void coinwind_windmove_exec_e99a0(GM_CTX) {
    GM_FN(0x809E99A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E99BCu, 0x8007F950u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E99C4u, 0x80036A70u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809E99CCu, 0x809E98D0u, 0);
    R(3) = (R(31) + 1332);
    GM_CALLV(0x809E99D4u, 0x8007FDA0u, 0);
    R(0) = lr;
}
/* (dBg_ctr_c::setOfs(+1332) from constants, the floats +236, +248, +276 set, the dBc_c +492
   given the foot sensor +2756 (0x80000000, 0, 4096) and the head sensor +2768 (0x80000000,
   0x8000, 0x8000) (dBc_c::set), +568 = x, +2780 = 0 and the byte +840 = rndInt(2)) */
static void coinwind_powdown_begin_e99f0(GM_CTX) {
    GM_FN(0x809E99F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(30) = (0 + 0x80AD0000u);
    R(30) = (R(30) + -2896);
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(30) + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(3) + 1332);
    { uint32_t ea_ = (R(30) + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 40); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 16); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    GM_CALLV(0x809E9A30u, 0x8007FBF0u, 0);
    { uint32_t ea_ = (R(30) + 20); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 0x10000u);
    R(0) = (R(3) + -32768);
    R(9) = (0 + 0x80000000u);
    { uint32_t ea_ = (R(30) + 32); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    { uint32_t ea_ = (R(30) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(8) = (0 + 4096);
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[2].d); }
    R(4) = R(29) |R(29);
    R(3) = (R(29) + 492);
    R(5) = (R(29) + 2756);
    { uint32_t ea_ = (R(29) + 248); stfs(base, ea_, ctx->f[1].d); }
    R(7) = (R(29) + 2768);
    R(6) = (0 + 0);
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(29) + 2756), R(9));
    st32(base, (R(29) + 2760), R(31));
    st32(base, (R(29) + 2764), R(8));
    st32(base, (R(29) + 2768), R(9));
    st32(base, (R(29) + 2772), R(0));
    st32(base, (R(29) + 2776), R(0));
    GM_CALLV(0x809E9A8Cu, 0x8006D090u, 0);
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 2);
    { uint32_t ea_ = (R(29) + 568); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(29) + 2780), R(31));
    GM_CALLV(0x809E9AA0u, 0x800B2EE0u, 0);
    st8(base, (R(29) + 840), R(3));
    R(0) = lr;
}
/* (dBg_ctr_c::release, then unless fn_80036A70: the speed +232 slowed by a constant (clamped)
   while +1856 is 0, HandleYSpeed, doSpriteMovement; before landing (+2780 = 0) the foot sensor
   is dropped (+2780 = 1, +2756 = 0) once neither dBc_c::checkFootEnm nor a wall on either side
   is hit; after it, when fn_80027B00 returns 1 and +1856 is 1, a new speed +232 = a constant
   plus a random amount, negated when the byte +840 is set; then fn_80027D70, dBg_ctr_c::calc
   and +258 raised by 1024) */
static void coinwind_powdown_exec_e9ad0(GM_CTX) {
    GM_FN(0x809E9AD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -2896);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 1332);
    GM_CALLV(0x809E9AF8u, 0x8007F950u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9B00u, 0x80036A70u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C24; }
    R(0) = ld32(base, (R(30) + 1856));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9B44; }
    { uint32_t ea_ = (R(30) + 232); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 56); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_809E9B44; }
    { uint32_t ea_ = (R(31) + 60); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_809E9B44; }
    { uint32_t ea_ = (R(31) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[0].d); }
L_809E9B44:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9B4Cu, 0x8006CDE0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9B54u, 0x800955F0u, 0);
    R(0) = ld32(base, (R(30) + 2780));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9BBC; }
    { uint32_t ea_ = (R(31) + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 492);
    { uint32_t ea_ = (R(31) + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809E9B78u, 0x80072BC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C08; }
    R(3) = (R(30) + 492);
    R(4) = (f + 12);
    GM_CALLV(0x809E9B8Cu, 0x8006FA40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C08; }
    R(3) = (R(30) + 492);
    R(4) = (f + 8);
    GM_CALLV(0x809E9BA0u, 0x8006FA40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C08; }
    R(3) = (0 + 1);
    R(0) = (0 + 0);
    st32(base, (R(30) + 2780), R(3));
    st32(base, (R(30) + 2756), R(0));
    goto L_809E9C08;
L_809E9BBC:;
    { uint32_t ea_ = (R(31) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    R(5) = (0 + 1);
    GM_CALLV(0x809E9BD0u, 0x80027B00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C08; }
    R(0) = ld32(base, (R(30) + 1856));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_809E9C08; }
    { uint32_t ea_ = (R(31) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x809E9BECu, 0x800B2F10u, 0);
    { uint32_t ea_ = (R(31) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(30) + 840));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9C04; }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
L_809E9C04:;
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[0].d); }
L_809E9C08:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9C10u, 0x80027D70u, 0);
    R(3) = (R(30) + 1332);
    GM_CALLV(0x809E9C18u, 0x8007FDA0u, 0);
    R(3) = (int16_t)ld16(base, (R(30) + 258));
    R(0) = (R(3) + 1024);
    st16(base, (R(30) + 258), R(0));
L_809E9C24:;
    R(0) = lr;
}
/* (creates actor 406 with the settings r4 at the position r3 (dStageActor_c::create, no
   rotation, layer 0); a tail call) */
static void coinwind_spawn_e9c40(GM_CTX) {
    R(5) = R(3) |R(3);
    R(3) = (0 + 406);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_TAIL(0x80064610u, 0); return;
}
/* (the isQuakeDamage slot of 0x80AE4E1C: returns 1) */
static void coinwind_is_quake_damage_e9c60(GM_CTX) {
    R(3) = (0 + 1);
}
/* (the destructor: the owner-set node +2636 removed (0x80161800), both model sets, the
   TileRenderer +1688, the dBg_ctr_c +1332 and dEn_c destroyed; FreeFromGameHeap1 when r4 > 0;
   returns this) */
static void coinwind_dtor_e9c70(GM_CTX) {
    GM_FN(0x809E9C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809E9DC8; }
    if ((CR_BIT(ctx, 2))) { goto L_809E9DB8; }
    { uint32_t a_ = R(3); R(0) = a_ + 0xA4Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809E9CC4; }
    R(3) = ld32(base, (R(3) + 2636));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9CC4; }
    { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
    CR0(ctx, R(5));
    if ((CR_BIT(ctx, 2))) { goto L_809E9CB8; }
    R(5) = (R(5) + -100);
L_809E9CB8:;
    R(3) = (R(3) + 100);
    R(4) = (R(30) + 2636);
    GM_CALLV(0x809E9CC4u, 0x80161800u, 0);
L_809E9CC4:;
    R(3) = (R(30) + 2592);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9CD0u, 0x801676A0u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x9E8u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E9CE0; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E9CE0u, 0x80168D80u, 0);
L_809E9CE0:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x9B0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E9CF0; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E9CF0u, 0x80168D80u, 0);
L_809E9CF0:;
    R(3) = (R(30) + 2416);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9CFCu, 0x80169D20u, 0);
    R(3) = (R(30) + 2352);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D08u, 0x80169D20u, 0);
    R(3) = (R(30) + 2288);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D14u, 0x80169D20u, 0);
    R(3) = (R(30) + 2256);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D20u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9DB8; }
    R(3) = (R(30) + 2204);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D34u, 0x801676A0u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x864u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E9D44; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E9D44u, 0x80168D80u, 0);
L_809E9D44:;
    { uint32_t a_ = R(30); R(3) = a_ + 0x82Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809E9D54; }
    R(4) = (0 + 0);
    GM_CALLV(0x809E9D54u, 0x80168D80u, 0);
L_809E9D54:;
    R(3) = (R(30) + 2028);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D60u, 0x80169D20u, 0);
    R(3) = (R(30) + 1964);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D6Cu, 0x80169D20u, 0);
    R(3) = (R(30) + 1900);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D78u, 0x80169D20u, 0);
    R(3) = (R(30) + 1868);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D84u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9DB8; }
    R(3) = (R(30) + 1688);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9D98u, 0x800145F0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809E9DB8; }
    R(3) = (R(30) + 1332);
    R(4) = (0 + -1);
    GM_CALLV(0x809E9DACu, 0x8007F810u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809E9DB8u, 0x80095130u, 0);
L_809E9DB8:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809E9DC8; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809E9DC8u, 0x80162920u, 0);
L_809E9DC8:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnCoinWind_c's states WindMove (0x80B13CA8) and PowDown
   (0x80B13CE8): sFStateID_c (vtable 0x80AE54A0), each registered for destruction with
   0x809E9FB0) */
static void coinwind_sinit_e9df0(GM_CTX) {
    GM_FN(0x809E9DF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 19984);
    R(3) = (R(29) + 1536);
    R(27) = ld32(base, (R(29) + 1536));
    R(6) = (R(29) + 1548);
    R(5) = (R(29) + 1560);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 15512);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1608);
    R(10) = ld32(base, (R(29) + 1548));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1560));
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
    GM_CALLV(0x809E9E74u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + 21664);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -24656);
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
    GM_CALLV(0x809E9EDCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1572);
    R(6) = (R(29) + 1584);
    R(5) = (R(29) + 1596);
    R(27) = ld32(base, (R(29) + 1572));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1648);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1584));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1596));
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
    GM_CALLV(0x809E9F3Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -24656);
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
    GM_CALLV(0x809E9F98u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (the static initialiser of daEnCrasher_c's states: Walk, Turn, Wait, AttackJump, AttackWalk,
   ChangeWalkWait, Damege as sFStateID_c (vtable 0x80AE5A7C, destructor 0x809ED050) at
   0x80B13D28 + 64*k, then DieFumi (0x80B13EE4, base fn_3_4A350() = dEn_c::StateID_DieFumi) and
   DieFall (0x80B13F24, base fn_3_4A340() = dEn_c::StateID_DieFall) as sFStateVirtualID_c
   (vtable 0x80AE5A48, destructor 0x809ED0B0)) */
static void crasher_sinit_ec940(GM_CTX) {
    GM_FN(0x809EC940); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 368);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 21720);
    R(3) = (R(29) + 776);
    R(26) = ld32(base, (R(29) + 776));
    R(6) = (R(29) + 788);
    R(5) = (R(29) + 800);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 15640);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1100);
    R(10) = ld32(base, (R(29) + 788));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 800));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(26));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x809EC9C4u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 320));
    R(31) = (R(31) + 23164);
    R(12) = ld32(base, (f + 324));
    R(30) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 328));
    R(4) = (R(30) + -12208);
    R(10) = ld32(base, (f + 308));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECA2Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 812);
    R(6) = (R(29) + 824);
    R(5) = (R(29) + 836);
    R(26) = ld32(base, (R(29) + 812));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1128);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 824));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 836));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(26));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x809ECA8Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECAE8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 848);
    R(6) = (R(29) + 860);
    R(5) = (R(29) + 872);
    R(26) = ld32(base, (R(29) + 848));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1156);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 860));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 872));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(26));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x809ECB48u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECBA4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 884);
    R(6) = (R(29) + 896);
    R(5) = (R(29) + 908);
    R(26) = ld32(base, (R(29) + 884));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1184);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 896));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 908));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x809ECC04u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(26) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECC60u, 0x809A2E40u, 0);
    R(3) = (R(29) + 920);
    R(6) = (R(29) + 932);
    R(5) = (R(29) + 944);
    R(26) = ld32(base, (R(29) + 920));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1220);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 932));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 944));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x809ECCC0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 272), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECD1Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 956);
    R(6) = (R(29) + 968);
    R(5) = (R(29) + 980);
    R(26) = ld32(base, (R(29) + 956));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1256);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 968));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 980));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x809ECD7Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 336), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECDD8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 992);
    R(6) = (R(29) + 1004);
    R(5) = (R(29) + 1016);
    R(26) = ld32(base, (R(29) + 992));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1296);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 1004));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1016));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x809ECE38u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -12208);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 400), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809ECE94u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1028);
    R(4) = (R(29) + 1040);
    R(3) = (R(29) + 1052);
    R(11) = ld32(base, (R(29) + 1028));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1328);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1040));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1052));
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
    GM_CALLV(0x809ECEF0u, 0x809ED120u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 460);
    GM_CALLV(0x809ECF00u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 460);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AE0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + 23112);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x809F0000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -12112);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 448);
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
    st32(base, (R(28) + 460), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x809ECF6Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 1064);
    R(4) = (R(29) + 1076);
    R(3) = (R(29) + 1088);
    R(11) = ld32(base, (R(29) + 1064));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1360);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1076));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1088));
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
    GM_CALLV(0x809ECFC8u, 0x809ED110u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 524);
    GM_CALLV(0x809ECFD8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 524);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -12112);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 512);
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
    st32(base, (R(28) + 524), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x809ED038u, 0x809A2E40u, 0);
    R(11) = (f + 368);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnCrasher_c::StateID_DieFall) */
static void ret_dien_diefall_ed110(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of daEnCrasher_c::StateID_DieFumi) */
static void ret_dien_diefumi_ed120(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (the static initialiser of daEnCrow_c's states: Appear, Loop, Swoop, Escape, Escape2, Escape3
   as sFStateID_c (vtable 0x80AE601C) at 0x80B13F90 + 64*k (destructor 0x809EF4C0), then DieFumi
   (0x80B1410C, base fn_3_4C7C0 = dEn_c::StateID_DieFumi) and DieFall (0x80B1414C, base
   fn_3_4C7B0 = dEn_c::StateID_DieFall) as sFStateVirtualID_c (vtable 0x80AE5FE8, destructor
   0x809EF520)) */
static void crow_sinit_eee60(GM_CTX) {
    GM_FN(0x809EEE60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(29) = (0 + 0x80AE0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 23216);
    R(3) = (R(29) + 824);
    R(26) = ld32(base, (R(29) + 824));
    R(6) = (R(29) + 836);
    R(5) = (R(29) + 848);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 16256);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1112);
    R(10) = ld32(base, (R(29) + 836));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 848));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(26));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x809EEEE4u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 284));
    R(31) = (R(31) + 24604);
    R(12) = ld32(base, (f + 288));
    R(30) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(30) + -2880);
    R(10) = ld32(base, (f + 272));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EEF4Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 860);
    R(6) = (R(29) + 872);
    R(5) = (R(29) + 884);
    R(26) = ld32(base, (R(29) + 860));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1140);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 872));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 884));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(26));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x809EEFACu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(30) + -2880);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EF008u, 0x809A2E40u, 0);
    R(3) = (R(29) + 896);
    R(6) = (R(29) + 908);
    R(5) = (R(29) + 920);
    R(26) = ld32(base, (R(29) + 896));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1168);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 908));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 920));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x809EF068u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(30) + -2880);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EF0C4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 932);
    R(6) = (R(29) + 944);
    R(5) = (R(29) + 956);
    R(26) = ld32(base, (R(29) + 932));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1196);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 944));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 956));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x809EF124u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + -2880);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EF180u, 0x809A2E40u, 0);
    R(3) = (R(29) + 968);
    R(6) = (R(29) + 980);
    R(5) = (R(29) + 992);
    R(26) = ld32(base, (R(29) + 968));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1224);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 980));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 992));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x809EF1E0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + -2880);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 272), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EF23Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1004);
    R(6) = (R(29) + 1016);
    R(5) = (R(29) + 1028);
    R(26) = ld32(base, (R(29) + 1004));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1252);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 1016));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1028));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x809EF29Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -2880);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 336), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809EF2F8u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1040);
    R(4) = (R(29) + 1052);
    R(3) = (R(29) + 1064);
    R(11) = ld32(base, (R(29) + 1040));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1280);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1052));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1064));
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
    GM_CALLV(0x809EF354u, 0x809EF590u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 396);
    GM_CALLV(0x809EF364u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 396);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AE0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + 24552);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x809F0000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -2784);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 384);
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
    st32(base, (R(28) + 396), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x809EF3D0u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1076);
    R(4) = (R(29) + 1088);
    R(3) = (R(29) + 1100);
    R(11) = ld32(base, (R(29) + 1076));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1308);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1088));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1100));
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
    GM_CALLV(0x809EF42Cu, 0x809EF580u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 460);
    GM_CALLV(0x809EF43Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 460);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -2784);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 448);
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
    st32(base, (R(28) + 460), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x809EF49Cu, 0x809A2E40u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnCrow_c::StateID_DieFall) */
static void ret_dien_diefall_ef580(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of daEnCrow_c::StateID_DieFumi) */
static void ret_dien_diefumi_ef590(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (a tail call of 0x8002D0C0, which builds the model matrix from the position +172 and the
   angles +256..+260; shared by the eight daEnDokan(F)Pakkun classes) */
static void dokanpakkun_vf5c_tail_eff30(GM_CTX) {
    GM_TAIL(0x8002D0C0u, 0); return;
}
/* (adds both colliders to the active list: ActivePhysics::addToList on +328 and on +1536;
   shared by the eight daEnDokan(F)Pakkun classes) */
static void dokanpakkun_cc_add_eff40(GM_CTX) {
    GM_FN(0x809EFF40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 328);
    GM_CALLV(0x809EFF5Cu, 0x8008C330u, 0);
    R(3) = (R(31) + 1536);
    GM_CALLV(0x809EFF64u, 0x8008C330u, 0);
    R(0) = lr;
}
/* (removes both colliders from the active list: ActivePhysics::removeFromList on +328 and on
   +1536; shared by the eight daEnDokan(F)Pakkun classes) */
static void dokanpakkun_cc_remove_eff80(GM_CTX) {
    GM_FN(0x809EFF80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 328);
    GM_CALLV(0x809EFF9Cu, 0x8008C380u, 0);
    R(3) = (R(31) + 1536);
    GM_CALLV(0x809EFFA4u, 0x8008C380u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnDokanFPakkunDown_c::StateID_EatIn at 0x80B1418C: an
   sFStateVirtualID_c (vtable 0x80AE63AC) over the base fn_3_4D500() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F0270) */
static void dokanfpakkundown_sinit_f00e0(GM_CTX) {
    GM_FN(0x809F00E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 24672);
    R(5) = (R(12) + 768);
    R(4) = (R(12) + 780);
    R(3) = (R(12) + 792);
    R(30) = (R(12) + 804);
    R(11) = ld32(base, (R(12) + 768));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 780));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 792));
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
    GM_CALLV(0x809F0160u, 0x809F02D0u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 16780);
    GM_CALLV(0x809F0174u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 16780);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 25516);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 624);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 16768);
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
    st32(base, (R(29) + 16780), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F01E4u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanFPakkunDown_c::StateID_EatIn) */
static void ret_dien_eatin_f02d0(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanFPakkunLeft_c::StateID_EatIn at 0x80B141CC: an
   sFStateVirtualID_c (vtable 0x80AE6764) over the base fn_3_4E020() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F0D90) */
static void dokanfpakkunleft_sinit_f0c00(GM_CTX) {
    GM_FN(0x809F0C00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 25624);
    R(5) = (R(12) + 768);
    R(4) = (R(12) + 780);
    R(3) = (R(12) + 792);
    R(30) = (R(12) + 804);
    R(11) = ld32(base, (R(12) + 768));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 780));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 792));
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
    GM_CALLV(0x809F0C80u, 0x809F0DF0u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 16844);
    GM_CALLV(0x809F0C94u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 16844);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 26468);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 3472);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 16832);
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
    st32(base, (R(29) + 16844), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F0D04u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanFPakkunLeft_c::StateID_EatIn) */
static void ret_dien_eatin_f0df0(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanFPakkunRight_c::StateID_EatIn at 0x80B1420C: an
   sFStateVirtualID_c (vtable 0x80AE6B1C) over the base fn_3_4EBA0() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F1910) */
static void dokanfpakkunright_sinit_f1780(GM_CTX) {
    GM_FN(0x809F1780); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 26576);
    R(5) = (R(12) + 768);
    R(4) = (R(12) + 780);
    R(3) = (R(12) + 792);
    R(30) = (R(12) + 804);
    R(11) = ld32(base, (R(12) + 768));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 780));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 792));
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
    GM_CALLV(0x809F1800u, 0x809F1970u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 16908);
    GM_CALLV(0x809F1814u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 16908);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 27420);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 6416);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 16896);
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
    st32(base, (R(29) + 16908), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F1884u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanFPakkunRight_c::StateID_EatIn) */
static void ret_dien_eatin_f1970(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanFPakkunUp_c::StateID_EatIn at 0x80B1424C: an
   sFStateVirtualID_c (vtable 0x80AE6ED0) over the base fn_3_4F850() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F25C0) */
static void dokanfpakkunup_sinit_f2430(GM_CTX) {
    GM_FN(0x809F2430); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 27528);
    R(5) = (R(12) + 768);
    R(4) = (R(12) + 780);
    R(3) = (R(12) + 792);
    R(30) = (R(12) + 804);
    R(11) = ld32(base, (R(12) + 768));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 780));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 792));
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
    GM_CALLV(0x809F24B0u, 0x809F2620u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 16972);
    GM_CALLV(0x809F24C4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 16972);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 28368);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 9664);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 16960);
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
    st32(base, (R(29) + 16972), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F2534u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanFPakkunUp_c::StateID_EatIn) */
static void ret_dien_eatin_f2620(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanPakkunDown_c::StateID_EatIn at 0x80B1428C: an
   sFStateVirtualID_c (vtable 0x80AE72A4) over the base fn_3_503A0() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F3110) */
static void dokanpakkundown_sinit_f2f80(GM_CTX) {
    GM_FN(0x809F2F80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 28472);
    R(5) = (R(12) + 800);
    R(4) = (R(12) + 812);
    R(3) = (R(12) + 824);
    R(30) = (R(12) + 836);
    R(11) = ld32(base, (R(12) + 800));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 812));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 824));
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
    GM_CALLV(0x809F3000u, 0x809F3170u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 17036);
    GM_CALLV(0x809F3014u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 17036);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 29348);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 12560);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 17024);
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
    st32(base, (R(29) + 17036), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F3084u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanPakkunDown_c::StateID_EatIn) */
static void ret_dien_eatin_f3170(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanPakkunLeft_c::StateID_EatIn at 0x80B142CC: an
   sFStateVirtualID_c (vtable 0x80AE767C) over the base fn_3_50EA0() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F3C10) */
static void dokanpakkunleft_sinit_f3a80(GM_CTX) {
    GM_FN(0x809F3A80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 29456);
    R(5) = (R(12) + 800);
    R(4) = (R(12) + 812);
    R(3) = (R(12) + 824);
    R(30) = (R(12) + 836);
    R(11) = ld32(base, (R(12) + 800));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 812));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 824));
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
    GM_CALLV(0x809F3B00u, 0x809F3C70u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 17100);
    GM_CALLV(0x809F3B14u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 17100);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 30332);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 15376);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 17088);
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
    st32(base, (R(29) + 17100), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F3B84u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanPakkunLeft_c::StateID_EatIn) */
static void ret_dien_eatin_f3c70(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the static initialiser of daEnDokanPakkunRight_c::StateID_EatIn at 0x80B1430C: an
   sFStateVirtualID_c (vtable 0x80AE7A54) over the base fn_3_519A0() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F4710) */
static void dokanpakkunright_sinit_f4580(GM_CTX) {
    GM_FN(0x809F4580); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 30440);
    R(5) = (R(12) + 800);
    R(4) = (R(12) + 812);
    R(3) = (R(12) + 824);
    R(30) = (R(12) + 836);
    R(11) = ld32(base, (R(12) + 800));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 812));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 824));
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
    GM_CALLV(0x809F4600u, 0x809F4770u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 17164);
    GM_CALLV(0x809F4614u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 17164);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 31316);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 18192);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 17152);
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
    st32(base, (R(29) + 17164), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F4684u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanPakkunRight_c::StateID_EatIn) */
static void ret_dien_eatin_f4770(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (the build function of profile 91 (the profile at 0x80AE7AC0): allocates 1768 bytes; dEn_c's
   constructor, the intermediate vtable 0x80303F48, a dHeapAllocator_c at +1316, +1344 = 0, an
   m3d::mdl_c at +1348, an m3d::fanm_c at +1412 given the vtable 0x80AD5DC0, an ActivePhysics at
   +1536, +1752 = 0x80304228 and +1756 = this, then the vtable 0x80AE7ACC (daEnDokanPakkunUp_c);
   returns the object or 0) */
static void dokanpakkunup_build_f4a60(GM_CTX) {
    GM_FN(0x809F4A60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1768);
    GM_CALLV(0x809F4A7Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809F4AEC; }
    GM_CALLV(0x809F4A8Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + 16200);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x809F4AA0u, 0x80069020u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 1344), R(0));
    R(3) = (R(31) + 1348);
    GM_CALLV(0x809F4AB0u, 0x80169CD0u, 0);
    R(30) = (R(31) + 1412);
    R(3) = R(30) |R(30);
    GM_CALLV(0x809F4ABCu, 0x80168D10u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = (R(31) + 1536);
    R(4) = (R(4) + 24000);
    st32(base, (R(30) + 0), R(4));
    GM_CALLV(0x809F4AD0u, 0x8008C200u, 0);
    R(4) = (0 + 0x80300000u);
    R(3) = (0 + 0x80AE0000u);
    R(4) = (R(4) + 16936);
    st32(base, (R(31) + 1752), R(4));
    R(3) = (R(3) + 31436);
    st32(base, (R(31) + 1756), R(31));
    st32(base, (R(31) + 96), R(3));
L_809F4AEC:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}
/* (after 0x8002BE40: the floats +208/+212/+216 and +800/+804 from the constants
   0x80ACF930/0x80ACF934, the halfwords +260 and +1760 cleared; both colliders (+328, +1536)
   initialised from the data 0x802EE510 and added to the active list, the second one's +28/+32
   set from that data's first two floats) */
static void dokanpakkunup_init_cc_f4b10(GM_CTX) {
    GM_FN(0x809F4B10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x809F4B2Cu, 0x8002BE40u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + -1744); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(3) + -1740); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0x802F0000u);
    { uint32_t ea_ = (R(30) + 208); stfs(base, ea_, ctx->f[1].d); }
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 328);
    R(5) = (R(31) + -6896);
    { uint32_t ea_ = (R(30) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 216); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 800); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 804); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 260), R(0));
    st16(base, (R(30) + 1760), R(0));
    GM_CALLV(0x809F4B70u, 0x8008C3E0u, 0);
    R(3) = (R(30) + 328);
    GM_CALLV(0x809F4B78u, 0x8008C330u, 0);
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 1536);
    R(5) = (R(31) + -6896);
    GM_CALLV(0x809F4B88u, 0x8008C3E0u, 0);
    R(3) = (R(31) + -6896);
    { uint32_t ea_ = (R(31) + -6896); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1536);
    { uint32_t ea_ = (R(30) + 1564); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 1568); stfs(base, ea_, ctx->f[1].d); }
    GM_CALLV(0x809F4BA4u, 0x8008C330u, 0);
    R(0) = lr;
}
/* (sizes the colliders from the heights +1528 and +1740 with the constants at 0x80ACF928: the
   main one (+328: offsets +356/+360, half sizes +364/+368) about the x +1524; when the range
   had to be clamped the second collider (+1536) gets all sizes = the constant +8 and is removed
   from the list, otherwise it is given a range from the y +176 and added) */
static void dokanpakkunup_set_cc_size_f4bc0(GM_CTX) {
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 1740); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(4) + -1752);
    { uint32_t ea_ = (R(3) + 1528); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + 16); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[7].d);
    if ((!CR_BIT(ctx, 0))) { goto L_809F4BF8; }
    ctx->f[4].u = ctx->f[7].u;
    R(0) = (0 + 1);
L_809F4BF8:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[4].d);
    { uint32_t ea_ = (R(4) + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[4].d);
    { uint32_t ea_ = (R(4) + 24); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    ctx->f[6].u = ctx->f[0].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(3) + 1524); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[4].d);
    { uint32_t ea_ = (R(3) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 364); stfs(base, ea_, ctx->f[1].d); }
    ctx->f[6].d = frsp(ctx->f[6].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d * ctx->f[6].d);
    { uint32_t ea_ = (R(3) + 356); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 360); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 368); stfs(base, ea_, ctx->f[2].d); }
    if ((CR_BIT(ctx, 2))) { goto L_809F4C60; }
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1564); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1568); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1572); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1576); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (R(3) + 1536);
    GM_TAIL(0x8008C380u, 0); return;
L_809F4C60:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[3].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[1].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[7].d);
    if ((!CR_BIT(ctx, 0))) { goto L_809F4C78; }
    ctx->f[3].u = ctx->f[7].u;
L_809F4C78:;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[3].d);
    { uint32_t ea_ = (R(4) + 20); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (R(4) + 24); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[6].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[2].d);
    { uint32_t ea_ = (R(3) + 1524); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[6].d = frsp(ctx->f[6].d);
    { uint32_t ea_ = (R(3) + 1572); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[6].d);
    { uint32_t ea_ = (R(3) + 1564); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1568); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1576); stfs(base, ea_, ctx->f[1].d); }
    R(3) = (R(3) + 1536);
    GM_TAIL(0x8008C330u, 0); return;
}
/* (for the four players: 0 when a present player (getPlayer, bit set in the byte 0x80429CA8) is
   within the constant 0x80ACF94C in x of this; 1 otherwise) */
static void dokanpakkunup_no_player_near_f4e10(GM_CTX) {
    GM_FN(0x809F4E10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + -1716); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    R(31) = (0 + 1);
    R(30) = (0 + 0x80430000u);
    R(29) = (0 + 0);
    R(28) = R(3) |R(3);
L_809F4E4C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x809F4E54u, 0x8005F900u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809F4E98; }
    R(0) = R(29) & 0xFFu;
    R(4) = ld8(base, (R(30) + -25432));
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_809F4E98; }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_809F4E98; }
    R(3) = (0 + 0);
    goto L_809F4EA8;
L_809F4E98:;
    R(29) = (R(29) + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_809F4E4C; }
    R(3) = (0 + 1);
L_809F4EA8:;
    R(0) = lr;
}
/* (moves the actor so that its point +1512/+1516 sits on the tongue tip of the Yoshi r4:
   daYoshi_c::getTongueTipMtx into a local matrix, then x +172 and y +176 from its translation) */
static void dokanpakkunup_follow_tongue_f4ed0(GM_CTX) {
    GM_FN(0x809F4ED0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = R(4) |R(4);
    R(4) = (f + 32);
    GM_CALLV(0x809F4EF0u, 0x80152480u, 0);
    { uint32_t ea_ = (R(31) + 1512); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 44); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (f + 60); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1516); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 44); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[6].d);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[3].d); }
}
/* (the begin of StateID_EatIn: clears the nine halfwords +1716..+1732) */
static void dokanpakkunup_state_eatin_begin_f4f60(GM_CTX) {
    R(0) = (0 + 0);
    st16(base, (R(3) + 1716), R(0));
    st16(base, (R(3) + 1718), R(0));
    st16(base, (R(3) + 1720), R(0));
    st16(base, (R(3) + 1722), R(0));
    st16(base, (R(3) + 1724), R(0));
    st16(base, (R(3) + 1726), R(0));
    st16(base, (R(3) + 1728), R(0));
    st16(base, (R(3) + 1730), R(0));
    st16(base, (R(3) + 1732), R(0));
}
/* (the end of StateID_EatIn: empty) */
static void dokanpakkunup_state_eatin_end_f4f90(GM_CTX) {

}
/* (the execute of StateID_EatIn: when the eat byte +876 is 2, changes state (vfunc +212) to the
   state 0x80358044; otherwise, while the eater (fBase_c::search of +872) exists, turns the
   angle +258 (SmoothRotation) and +1760 (addCalcAngle 0x8015F200) toward the 0x80ACF950 table
   entries for the eater's side, copies +1760 and its halves and quarters (negated) into the
   halfwords +1716..+1728, and shrinks the scale +220..+228 by a constant down to a floor) */
static void dokanpakkunup_state_eatin_exec_f4fa0(GM_CTX) {
    GM_FN(0x809F4FA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -1752);
    R(29) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 876));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_809F4FEC; }
    R(12) = ld32(base, (R(3) + 96));
    R(4) = (0 + 0x80360000u);
    R(4) = (R(4) + -32572);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x809F4FE8u, ctx->ctr, 0);
    goto L_809F50A8;
L_809F4FEC:;
    R(3) = ld32(base, (R(3) + 872));
    GM_CALLV(0x809F4FF4u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809F50A8; }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = (R(31) + 40);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(3) = (R(29) + 258);
    R(0) = cntlzw(R(0));
    R(5) = (0 + 8192);
    R(30) = rotl32(R(0), 28) & 0x1FEu;
    R(4) = (int16_t)ld16(base, (R(4) + R(30)));
    GM_CALLV(0x809F5030u, 0x8015F4F0u, 0);
    R(4) = (R(31) + 44);
    R(3) = (R(29) + 1760);
    R(4) = (int16_t)ld16(base, (R(4) + R(30)));
    R(5) = (0 + 2);
    R(6) = (0 + 4096);
    R(7) = (0 + 256);
    GM_CALLV(0x809F504Cu, 0x8015F200u, 0);
    { uint32_t ea_ = (R(29) + 220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = (int16_t)ld16(base, (R(29) + 1760));
    { uint32_t ea_ = (R(31) + 48); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
    { uint32_t ea_ = (R(31) + 52); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && (v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    R(5) = -(int32_t)R(4);
    R(4) = -(int32_t)R(3);
    R(3) = -(int32_t)R(6);
    R(0) = -(int32_t)R(0);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    st16(base, (R(29) + 1716), R(6));
    st16(base, (R(29) + 1722), R(5));
    st16(base, (R(29) + 1724), R(4));
    st16(base, (R(29) + 1726), R(3));
    st16(base, (R(29) + 1728), R(0));
    if ((!CR_BIT(ctx, 0))) { goto L_809F509C; }
    ctx->f[2].u = ctx->f[0].u;
L_809F509C:;
    { uint32_t ea_ = (R(29) + 220); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(29) + 228); stfs(base, ea_, ctx->f[2].d); }
L_809F50A8:;
    R(0) = lr;
}
/* (the word +1704 = 0) */
static void dokanpakkunup_clear_1704_f50d0(GM_CTX) {
    R(0) = (0 + 0);
    st32(base, (R(3) + 1704), R(0));
}
/* (the destructor of daEnDokanPakkunUp_c: the ActivePhysics +1536, the m3d::fanm_c +1412, the
   m3d::mdl_c +1348, the dHeapAllocator_c +1316, then dEn_c's destructor; freed from the game
   heap when r4 > 0; returns this) */
static void dokanpakkunup_dtor_f50e0(GM_CTX) {
    GM_FN(0x809F50E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809F515C; }
    if ((CR_BIT(ctx, 2))) { goto L_809F514C; }
    if ((CR_BIT(ctx, 2))) { goto L_809F514C; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1536);
    GM_CALLV(0x809F5118u, 0x8008C260u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809F5128; }
    R(4) = (0 + 0);
    GM_CALLV(0x809F5128u, 0x80168D80u, 0);
L_809F5128:;
    R(3) = (R(30) + 1348);
    R(4) = (0 + -1);
    GM_CALLV(0x809F5134u, 0x80169D20u, 0);
    R(3) = (R(30) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x809F5140u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809F514Cu, 0x80095130u, 0);
L_809F514C:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809F515C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809F515Cu, 0x80162920u, 0);
L_809F515C:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnDokanPakkunUp_c::StateID_EatIn at 0x80B1434C: an
   sFStateVirtualID_c (vtable 0x80AE7E28) over the base fn_3_525A0() = dEn_c::StateID_EatIn,
   registered for destruction with 0x809F5310) */
static void dokanpakkunup_sinit_f5180(GM_CTX) {
    GM_FN(0x809F5180); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AE0000u);
    R(12) = (R(12) + 31424);
    R(5) = (R(12) + 800);
    R(4) = (R(12) + 812);
    R(3) = (R(12) + 824);
    R(30) = (R(12) + 836);
    R(11) = ld32(base, (R(12) + 800));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 812));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 824));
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
    GM_CALLV(0x809F5200u, 0x809F5370u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 17228);
    GM_CALLV(0x809F5214u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 17228);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AE0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 32296);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x809F0000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + 21264);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 17216);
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
    st32(base, (R(29) + 17228), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F5284u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns dEn_c::StateID_EatIn 0x80358084: the base state of
   daEnDokanPakkunUp_c::StateID_EatIn) */
static void ret_dien_eatin_f5370(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32636);
}
/* (empty; a vtable slot (+684) shared by the vtables 0x80AE7EC8, 0x80AFE4B8 and 0x80B0A28C) */
static void en_80ae7ec8_empty_f5930(GM_CTX) {

}
/* (ActivePhysics::addToList on the collider +328, a tail call; slot +660 shared by the vtables
   0x80AE7EC8 and 0x80AFE4B8) */
static void en_80ae7ec8_cc_add_f5940(GM_CTX) {
    R(3) = (R(3) + 328);
    GM_TAIL(0x8008C330u, 0); return;
}
/* (the static initialiser of daEnDosun_c's states: UpWait, DownMoveWait, PuruMove,
   DownMove_Kameck, DownMove, DownWait, UpMove as sFStateID_c (vtable 0x80AE8798) at 0x80B14390
   + 64*k (destructor 0x809F78E0), then DieFall (0x80B1454C, base fn_3_54BE0 =
   dEn_c::StateID_DieFall) and Ice (0x80B1458C, base fn_3_54BD0 = dEn_c::StateID_Ice) as
   sFStateVirtualID_c (vtable 0x80AE8764, destructor 0x809F7940)) */
static void dosun_sinit_f71d0(GM_CTX) {
    GM_FN(0x809F71D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 368);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -32360);
    R(3) = (R(29) + 872);
    R(26) = ld32(base, (R(29) + 872));
    R(6) = (R(29) + 884);
    R(5) = (R(29) + 896);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 17280);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1196);
    R(10) = ld32(base, (R(29) + 884));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 896));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(26));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x809F7254u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 320));
    R(31) = (R(31) + -30824);
    R(12) = ld32(base, (f + 324));
    R(30) = (0 + 0x809F0000u);
    R(11) = ld32(base, (f + 328));
    R(4) = (R(30) + 30944);
    R(10) = ld32(base, (f + 308));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F72BCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 908);
    R(6) = (R(29) + 920);
    R(5) = (R(29) + 932);
    R(26) = ld32(base, (R(29) + 908));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1224);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 920));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 932));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(26));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x809F731Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F7378u, 0x809A2E40u, 0);
    R(3) = (R(29) + 944);
    R(6) = (R(29) + 956);
    R(5) = (R(29) + 968);
    R(26) = ld32(base, (R(29) + 944));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1260);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 956));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 968));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(26));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x809F73D8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F7434u, 0x809A2E40u, 0);
    R(3) = (R(29) + 980);
    R(6) = (R(29) + 992);
    R(5) = (R(29) + 1004);
    R(26) = ld32(base, (R(29) + 980));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1292);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 992));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1004));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x809F7494u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(26) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F74F0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1016);
    R(6) = (R(29) + 1028);
    R(5) = (R(29) + 1040);
    R(26) = ld32(base, (R(29) + 1016));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1332);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 1028));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1040));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x809F7550u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 272), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F75ACu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1052);
    R(6) = (R(29) + 1064);
    R(5) = (R(29) + 1076);
    R(26) = ld32(base, (R(29) + 1052));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1364);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 1064));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1076));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x809F760Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 336), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F7668u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1088);
    R(6) = (R(29) + 1100);
    R(5) = (R(29) + 1112);
    R(26) = ld32(base, (R(29) + 1088));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1396);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 1100));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1112));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x809F76C8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + 30944);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 400), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F7724u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1124);
    R(4) = (R(29) + 1136);
    R(3) = (R(29) + 1148);
    R(11) = ld32(base, (R(29) + 1124));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1424);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1136));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1148));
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
    GM_CALLV(0x809F7780u, 0x809F79B0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 460);
    GM_CALLV(0x809F7790u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 460);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -30876);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x809F0000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 31040);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 448);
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
    st32(base, (R(28) + 460), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x809F77FCu, 0x809A2E40u, 0);
    R(5) = (R(29) + 1160);
    R(4) = (R(29) + 1172);
    R(3) = (R(29) + 1184);
    R(11) = ld32(base, (R(29) + 1160));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1456);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1172));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1184));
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
    GM_CALLV(0x809F7858u, 0x809F79A0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 524);
    GM_CALLV(0x809F7868u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 524);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 31040);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 512);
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
    st32(base, (R(28) + 524), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x809F78C8u, 0x809A2E40u, 0);
    R(11) = (f + 368);
    R(0) = lr;
}
/* (returns dEn_c::StateID_Ice 0x80358004: the base state of daEnDosun_c::StateID_Ice) */
static void ret_dien_ice_f79a0(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32764);
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnDosun_c::StateID_DieFall) */
static void ret_dien_diefall_f79b0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the static initialiser of daEnEatJugem_c::StateID_EatOut at 0x80B145CC: an
   sFStateVirtualID_c (vtable 0x80AE8ADC) over the base fn_3_554C0() = the dEn_c state
   0x80358104 (EatOut), registered for destruction with 0x809F8230) */
static void eatjugem_sinit_f80a0(GM_CTX) {
    GM_FN(0x809F80A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(12) = (0 + 0x80AF0000u);
    R(12) = (R(12) + -30768);
    R(5) = (R(12) + 712);
    R(4) = (R(12) + 724);
    R(3) = (R(12) + 736);
    R(30) = (R(12) + 748);
    R(11) = ld32(base, (R(12) + 712));
    R(10) = ld32(base, (R(5) + 4));
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(12) + 724));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(12) + 736));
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
    GM_CALLV(0x809F8120u, 0x809F8290u, 0);
    R(29) = (0 + 0x80B10000u);
    R(28) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 17868);
    GM_CALLV(0x809F8134u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 17868);
    R(30) = ld32(base, (f + 32));
    R(31) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + -29988);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A00000u);
    R(10) = ld32(base, (f + 24));
    R(5) = (0 + 0x80B10000u);
    R(9) = ld32(base, (f + 28));
    R(4) = (R(4) + -32208);
    R(8) = ld32(base, (f + 8));
    R(5) = (R(5) + 17856);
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
    st32(base, (R(29) + 17868), R(6));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x809F81A4u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (returns the dEn_c state 0x80358104 (EatOut): the base state of
   daEnEatJugem_c::StateID_EatOut) */
static void ret_dien_eatout_f8290(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32508);
}
/* (the build function of profile 126 (the profile at 0x80AE8B48): allocates 1352 bytes; dEn_c's
   constructor, the vtable 0x80AE8B68 and a dHeapAllocator_c at +1316; returns the object or 0) */
static void sunlight_build_f8580(GM_CTX) {
    GM_FN(0x809F8580); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1352);
    GM_CALLV(0x809F8598u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809F85BC; }
    GM_CALLV(0x809F85A8u, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(31) + 1316);
    R(4) = (R(4) + -29848);
    st32(base, (R(31) + 96), R(4));
    GM_CALLV(0x809F85BCu, 0x80069020u, 0);
L_809F85BC:;
    R(3) = R(31) |R(31);
    R(0) = lr;
}
/* (the create of the profile-126 actor: when the low four bits of the settings +4 are 0,
   creates the effect "Wm_ob_envsunlight" (mEf::createEffect) at the point (c, c, c2) from the
   constants 0x80ACFB48/0x80ACFB4C; returns 1) */
static void sunlight_create_f85e0(GM_CTX) {
    GM_FN(0x809F85E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = ld32(base, (R(3) + 4));
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809F8630; }
    R(3) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + -1208); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80AF0000u);
    { uint32_t ea_ = (R(4) + -1204); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + -29868);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    R(5) = (f + 8);
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809F8630u, 0x8016C890u, 0);
L_809F8630:;
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (returns 1; the execute slot of the vtable 0x80AE8B68) */
static void sunlight_execute_f8650(GM_CTX) {
    R(3) = (0 + 1);
}
/* (returns 1; the draw slot of the vtable 0x80AE8B68) */
static void sunlight_draw_f8660(GM_CTX) {
    R(3) = (0 + 1);
}
/* (returns 1; the doDelete slot of the vtable 0x80AE8B68) */
static void sunlight_dodelete_f8670(GM_CTX) {
    R(3) = (0 + 1);
}
/* (the destructor of the profile-126 actor: the dHeapAllocator_c +1316, then dEn_c's
   destructor; freed from the game heap when r4 > 0; returns this) */
static void sunlight_dtor_f8680(GM_CTX) {
    GM_FN(0x809F8680); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809F86CC; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 1316);
    GM_CALLV(0x809F86B0u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x809F86BCu, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809F86CC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809F86CCu, 0x80162920u, 0);
L_809F86CC:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnFireBar_c::StateID_Roll at 0x80B14610: an sFStateID_c (vtable
   0x80AE9448) registered for destruction with 0x809F9D80) */
static void firebar_sinit_f9c70(GM_CTX) {
    GM_FN(0x809F9C70); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -28392);
    R(3) = (R(7) + 752);
    R(6) = (R(7) + 764);
    R(5) = (R(7) + 776);
    R(4) = (R(7) + 788);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 752));
    R(10) = ld32(base, (R(7) + 764));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 17936);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 776));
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
    GM_CALLV(0x809F9CF4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 17936);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -27576);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -25216);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 17920);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 17936), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809F9D60u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnFireSnake_c's states: Wait, Move_St, Move, Move_Ed, Shake,
   LargeWait, LargeMove, SmallMove, SmallMove_Ed, Hide, Appear, Vanish, Vanish_Ed as sFStateID_c
   (vtable 0x80AE9D14) at 0x80B14668 + 64*k (destructor 0x809FDB10), then DieFall at 0x80B149A4
   as an sFStateVirtualID_c (vtable 0x80AE9CE0, destructor 0x809FDB70) over the base
   fn_3_5AE00() = dEn_c::StateID_DieFall) */
static void firesnake_sinit_fd030(GM_CTX) {
    GM_FN(0x809FD030); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 544);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -27464);
    R(3) = (0 + 0x80AD0000u);
    R(28) = (R(28) + 17984);
    { uint32_t ea_ = (R(3) + -868); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 1096);
    R(6) = (R(29) + 1108);
    R(31) = (R(28) + 0);
    R(30) = (R(28) + 12);
    R(5) = (R(29) + 1120);
    R(27) = ld32(base, (R(29) + 1096));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1600);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 40);
    R(10) = ld32(base, (R(29) + 1108));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1120));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    { uint32_t ea_ = (R(28) + 0); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(28) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 4); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 8); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (f + 476), R(27));
    st32(base, (f + 480), R(12));
    st32(base, (f + 484), R(11));
    st32(base, (f + 488), R(10));
    st32(base, (f + 492), R(9));
    st32(base, (f + 496), R(8));
    st32(base, (f + 500), R(7));
    st32(base, (f + 504), R(6));
    st32(base, (f + 508), R(0));
    GM_CALLV(0x809FD0DCu, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 40);
    R(27) = ld32(base, (f + 500));
    R(30) = (R(30) + -25324);
    R(12) = ld32(base, (f + 504));
    R(31) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 508));
    R(4) = (R(31) + -9456);
    R(10) = ld32(base, (f + 488));
    R(5) = (R(28) + 24);
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
    st32(base, (R(28) + 40), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD144u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1132);
    R(6) = (R(29) + 1144);
    R(5) = (R(29) + 1156);
    R(27) = ld32(base, (R(29) + 1132));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1632);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 104);
    R(10) = ld32(base, (R(29) + 1144));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1156));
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
    GM_CALLV(0x809FD1A4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 104);
    R(27) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(28) + 88);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
    st32(base, (R(28) + 104), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD200u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1168);
    R(6) = (R(29) + 1180);
    R(5) = (R(29) + 1192);
    R(27) = ld32(base, (R(29) + 1168));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1668);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 168);
    R(10) = ld32(base, (R(29) + 1180));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1192));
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
    GM_CALLV(0x809FD260u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 168);
    R(27) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(28) + 152);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
    st32(base, (R(28) + 168), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD2BCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1204);
    R(6) = (R(29) + 1216);
    R(5) = (R(29) + 1228);
    R(27) = ld32(base, (R(29) + 1204));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1700);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 232);
    R(10) = ld32(base, (R(29) + 1216));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1228));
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
    GM_CALLV(0x809FD31Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 232);
    R(27) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(28) + 216);
    R(10) = ld32(base, (f + 380));
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(28) + 232), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD378u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1240);
    R(6) = (R(29) + 1252);
    R(5) = (R(29) + 1264);
    R(27) = ld32(base, (R(29) + 1240));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1736);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 296);
    R(10) = ld32(base, (R(29) + 1252));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1264));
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
    GM_CALLV(0x809FD3D8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 296);
    R(27) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(28) + 280);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(28) + 296), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD434u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1276);
    R(6) = (R(29) + 1288);
    R(5) = (R(29) + 1300);
    R(27) = ld32(base, (R(29) + 1276));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1768);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 360);
    R(10) = ld32(base, (R(29) + 1288));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1300));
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
    GM_CALLV(0x809FD494u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 360);
    R(27) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(28) + 344);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 360), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD4F0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1312);
    R(6) = (R(29) + 1324);
    R(5) = (R(29) + 1336);
    R(27) = ld32(base, (R(29) + 1312));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1804);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 424);
    R(10) = ld32(base, (R(29) + 1324));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1336));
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
    GM_CALLV(0x809FD550u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 424);
    R(27) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 408);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 424), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD5ACu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1348);
    R(6) = (R(29) + 1360);
    R(5) = (R(29) + 1372);
    R(27) = ld32(base, (R(29) + 1348));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1840);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 488);
    R(10) = ld32(base, (R(29) + 1360));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1372));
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
    GM_CALLV(0x809FD60Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 488);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 472);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 488), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD668u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1384);
    R(6) = (R(29) + 1396);
    R(5) = (R(29) + 1408);
    R(27) = ld32(base, (R(29) + 1384));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1876);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 552);
    R(10) = ld32(base, (R(29) + 1396));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1408));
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
    GM_CALLV(0x809FD6C8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 552);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 536);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 552), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD724u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1420);
    R(6) = (R(29) + 1432);
    R(5) = (R(29) + 1444);
    R(27) = ld32(base, (R(29) + 1420));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1916);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 616);
    R(10) = ld32(base, (R(29) + 1432));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1444));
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
    GM_CALLV(0x809FD784u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 616);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 600);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 616), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD7E0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1456);
    R(6) = (R(29) + 1468);
    R(5) = (R(29) + 1480);
    R(27) = ld32(base, (R(29) + 1456));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1952);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 680);
    R(10) = ld32(base, (R(29) + 1468));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1480));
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
    GM_CALLV(0x809FD840u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 680);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 664);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 680), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD89Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1492);
    R(6) = (R(29) + 1504);
    R(5) = (R(29) + 1516);
    R(27) = ld32(base, (R(29) + 1492));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1984);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 744);
    R(10) = ld32(base, (R(29) + 1504));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1516));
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
    GM_CALLV(0x809FD8FCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 744);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 728);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 744), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FD958u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1528);
    R(6) = (R(29) + 1540);
    R(5) = (R(29) + 1552);
    R(27) = ld32(base, (R(29) + 1528));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 2016);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 808);
    R(10) = ld32(base, (R(29) + 1540));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1552));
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
    GM_CALLV(0x809FD9B8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 808);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -9456);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 792);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(28) + 808), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FDA14u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1564);
    R(4) = (R(29) + 1576);
    R(3) = (R(29) + 1588);
    R(11) = ld32(base, (R(29) + 1564));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 2052);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1576));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1588));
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
    GM_CALLV(0x809FDA70u, 0x809FDBD0u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 868);
    GM_CALLV(0x809FDA80u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 868);
    R(30) = ld32(base, (f + 32));
    R(29) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + -25376);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A00000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + -9360);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(28) + 856);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(29));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 868), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x809FDAECu, 0x809A2E40u, 0);
    R(11) = (f + 544);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnFireSnake_c::StateID_DieFall) */
static void ret_dien_diefall_fdbd0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the static initialiser of daEnFixationIcicle_c::StateID_Wait at 0x80B149E8: an sFStateID_c
   (vtable 0x80AEA0C0) registered for destruction with 0x809FE6F0) */
static void fixationicicle_sinit_fe5e0(GM_CTX) {
    GM_FN(0x809FE5E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -25216);
    R(3) = (R(7) + 760);
    R(6) = (R(7) + 772);
    R(5) = (R(7) + 784);
    R(4) = (R(7) + 796);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 760));
    R(10) = ld32(base, (R(7) + 772));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 18920);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 784));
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
    GM_CALLV(0x809FE664u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 18920);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -24384);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -6416);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 18904);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 18920), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FE6D0u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the build function of profile 380 (the profile at 0x80AEA0F8): allocates 1664 bytes; dEn_c's
   constructor, a dHeapAllocator_c at +1316, +1344 = 0, an m3d::mdl_c at +1348, an m3d::fanm_c
   at +1412 (vtable 0x80AD5DC0), an NMSndObjectBase sound object at +1468 (vtables 0x80AEA440
   then 0x80AEA400, six 8-byte handles at +1584 built with 0x809FE9A0, SetPlayableSoundCount(0,
   4), +84 = 6, +88 = 1); the vtable 0x80AEA180 (daEnFruit_c); returns the object or 0) */
static void fruit_build_fe870(GM_CTX) {
    GM_FN(0x809FE870); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1664);
    GM_CALLV(0x809FE894u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809FE974; }
    GM_CALLV(0x809FE8A4u, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(30) + 1316);
    R(4) = (R(4) + -24192);
    st32(base, (R(30) + 96), R(4));
    GM_CALLV(0x809FE8B8u, 0x80069020u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 1344), R(31));
    R(3) = (R(30) + 1348);
    GM_CALLV(0x809FE8C8u, 0x80169CD0u, 0);
    R(28) = (R(30) + 1412);
    R(3) = R(28) |R(28);
    GM_CALLV(0x809FE8D4u, 0x80168D10u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(29) = (R(30) + 1468);
    R(3) = (R(3) + 24000);
    st32(base, (R(28) + 0), R(3));
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 0);
    R(5) = ld32(base, (R(3) + -23416));
    R(3) = R(29) |R(29);
    R(5) = ld32(base, (R(5) + 1468));
    GM_CALLV(0x809FE8FCu, 0x80197300u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (0 + 0x80AD0000u);
    R(4) = (R(4) + -23488);
    st32(base, (R(29) + 0), R(4));
    { uint32_t ea_ = (R(3) + -604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(29) + 100); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (0 + 0x80A00000u);
    { uint32_t ea_ = (R(3) + -600); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 0x80A00000u);
    st32(base, (R(29) + 104), R(31));
    R(3) = (R(29) + 116);
    R(4) = (R(4) + -5728);
    R(5) = (R(5) + -5696);
    { uint32_t ea_ = (R(29) + 108); stfs(base, ea_, ctx->f[1].d); }
    R(6) = (0 + 8);
    R(7) = (0 + 6);
    { uint32_t ea_ = (R(29) + 112); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809FE948u, 0x802DC9A0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    R(5) = (0 + 4);
    GM_CALLV(0x809FE958u, 0x80275570u, 0);
    R(0) = (0 + 6);
    st32(base, (R(29) + 84), R(0));
    R(0) = (0 + 1);
    R(3) = (0 + 0x80AF0000u);
    st32(base, (R(29) + 88), R(0));
    R(3) = (R(3) + -23552);
    st32(base, (R(29) + 0), R(3));
L_809FE974:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (constructor of an 8-byte sound handle entry: the word +0 = 0, the float +4 = the constant
   0x80ACFDA4; returns this) */
static void sndhandle_ct_fe9a0(GM_CTX) {
    R(4) = (0 + 0x80AD0000u);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(4) + -604); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (R(3) + 0), R(0));
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[0].d); }
}
/* (destructor of an 8-byte sound handle entry: SoundHandle::DetachSound, then operator delete
   (0x802B9280) when r4 > 0; nothing for a null this; returns this) */
static void sndhandle_dtor_fe9c0(GM_CTX) {
    GM_FN(0x809FE9C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809FE9FC; }
    if ((CR_BIT(ctx, 2))) { goto L_809FE9EC; }
    GM_CALLV(0x809FE9ECu, 0x8027A200u, 0);
L_809FE9EC:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809FE9FC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x809FE9FCu, 0x802B9280u, 0);
L_809FE9FC:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the create of daEnFruit_c: +1656 = the low four bits of the settings +4, the position saved
   at +1640..+1648; when dBg_c::CoinGetBitCheck (dBg_c::m_bg_p, x, -y, the byte 0x80429D28) says
   the item was taken, sets bit 0x1 of the byte at *0x80429D14 and returns 2; otherwise scale 1,
   the model set up (fn_3_5BFD0), the collider +328 initialised from 0x80ACFDAC and added, +488
   = the byte 0x80429D28, +877 = 3, state changed (vfunc +212) to StateID_Wait 0x80B14A28;
   returns 1) */
static void fruit_create_feb20(GM_CTX) {
    GM_FN(0x809FEB20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80430000u);
    R(31) = (0 + 0x80430000u);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
    R(0) = ld32(base, (R(3) + 4));
    ctx->f[1].u = fctiw_bits(ctx->f[4].d, 1);
    { uint32_t ea_ = (R(3) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = R(0) & 0xFu;
    st32(base, (R(3) + 1656), R(0));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 8); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 12));
    R(5) = ld32(base, (f + 20));
    { uint32_t ea_ = (R(3) + 1640); stfs(base, ea_, ctx->f[4].d); }
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    { uint32_t ea_ = (R(3) + 1644); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1648); stfs(base, ea_, ctx->f[2].d); }
    R(3) = ld32(base, (R(6) + -25136));
    R(6) = ld8(base, (R(31) + -25304));
    GM_CALLV(0x809FEB94u, 0x80077810u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809FEBB8; }
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 2);
    R(4) = ld32(base, (R(4) + -25324));
    R(0) = ld8(base, (R(4) + 0));
    R(0) = R(0) | 0x1u;
    st8(base, (R(4) + 0), R(0));
    goto L_809FEC20;
L_809FEBB8:;
    R(4) = (0 + 0x80AD0000u);
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(4) + -604); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 228); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x809FEBD4u, 0x809FEDA0u, 0);
    R(5) = (0 + 0x80AD0000u);
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 328);
    R(5) = (R(5) + -596);
    GM_CALLV(0x809FEBE8u, 0x8008C3E0u, 0);
    R(3) = (R(30) + 328);
    GM_CALLV(0x809FEBF0u, 0x8008C330u, 0);
    R(3) = ld8(base, (R(31) + -25304));
    R(0) = (0 + 3);
    st8(base, (R(30) + 488), R(3));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    st8(base, (R(30) + 877), R(0));
    R(4) = (R(4) + 18984);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x809FEC1Cu, ctx->ctr, 0);
    R(3) = (0 + 1);
L_809FEC20:;
    R(0) = lr;
}
/* (the execute of daEnFruit_c: the state manager +916's vfunc +16 (execute), then
   dStageActor_c::checkZoneBoundaries(this, 0); returns 1) */
static void fruit_execute_fec40(GM_CTX) {
    GM_FN(0x809FEC40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x809FEC68u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x809FEC74u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (the draw of daEnFruit_c: a matrix (0x80064AF0, PSMTXTrans) at the position raised by +1652,
   rotated by the angles +258 (Y), +256 (X), +260 (Z), set as the draw matrix of the model +1348
   with the scale +220, calcWorld(0) and the model's vfunc +20; returns 1) */
static void fruit_draw_fec90(GM_CTX) {
    GM_FN(0x809FEC90); GM_NV_KEEP; GM_LR_KEEP;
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
    { uint32_t ea_ = (R(3) + 1652); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 20), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 22), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 28);
    st16(base, (f + 24), R(0));
    GM_CALLV(0x809FECF0u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 36); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 32); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x809FED04u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x809FED18u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x809FED2Cu, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x809FED40u, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1348);
    R(4) = (R(31) + 124);
    GM_CALLV(0x809FED4Cu, 0x8016A170u, 0);
    R(3) = (R(31) + 1348);
    R(4) = (R(31) + 220);
    GM_CALLV(0x809FED58u, 0x8016A150u, 0);
    R(3) = (R(31) + 1348);
    R(4) = (0 + 0);
    GM_CALLV(0x809FED64u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x809FED78u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (returns 1; the doDelete of daEnFruit_c) */
static void fruit_dodelete_fed90(GM_CTX) {
    R(3) = (0 + 1);
}
/* (sets up daEnFruit_c's model by the type +1656: a frame heap on +1316 (gameHeaps 0x80377C48),
   the file "g3d/fruit.brres" or "g3d/fruit_cookie.brres" of the arc "fruit" / "fruit_cookie"
   (RetrieveFileFromArc) at +1344, its model into the m3d::mdl_c +1348, the "wait" anmChr into
   +1412, bound and played at rate 1; then fn_3_5C120 and adjustFrmHeap) */
static void fruit_create_model_feda0(GM_CTX) {
    GM_FN(0x809FEDA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80AF0000u);
    R(31) = (R(31) + -24328);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1316);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x809FEDE0u, 0x800690C0u, 0);
    R(0) = ld32(base, (R(29) + 1656));
    R(3) = (0 + 0x80430000u);
    R(6) = ld32(base, (R(3) + -24520));
    R(3) = (R(31) + 40);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (R(31) + 88);
    R(4) = ld32(base, (R(3) + R(0)));
    R(3) = (R(6) + 4);
    R(5) = ld32(base, (R(5) + R(0)));
    GM_CALLV(0x809FEE08u, 0x800DF180u, 0);
    R(0) = ld32(base, (R(29) + 1656));
    R(4) = (R(31) + 96);
    st32(base, (R(29) + 1344), R(3));
    R(3) = (R(29) + 1344);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x809FEE24u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 1348);
    R(4) = (f + 16);
    R(5) = (R(29) + 1316);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x809FEE48u, 0x80169D90u, 0);
    R(3) = (R(29) + 1348);
    GM_CALLV(0x809FEE50u, 0x80064BF0u, 0);
    R(0) = ld32(base, (R(29) + 1656));
    R(4) = (R(31) + 112);
    R(3) = (R(29) + 1344);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = ld32(base, (R(4) + R(0)));
    GM_CALLV(0x809FEE68u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1412);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(29) + 1316);
    R(7) = (0 + 0);
    GM_CALLV(0x809FEE8Cu, 0x801650D0u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(29) + 1412);
    R(4) = (R(29) + 1348);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    GM_CALLV(0x809FEEA4u, 0x801651F0u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = (R(29) + 1348);
    { uint32_t ea_ = (R(4) + -604); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1412);
    GM_CALLV(0x809FEEB8u, 0x80169F80u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x809FEEC0u, 0x809FEEF0u, 0);
    R(3) = (R(29) + 1316);
    GM_CALLV(0x809FEEC8u, 0x800690E0u, 0);
    R(0) = lr;
}
/* (sets the animation +1412's frame to dScStage_c::m_exeFrame modulo its frame count (+1452, as
   an integer) and its update rate to the u16 at r13-32082 (via 0x8006A230) divided by the
   constant 0x80ACFDD0) */
static void fruit_sync_anim_feef0(GM_CTX) {
    GM_FN(0x809FEEF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 1452); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x809FEF14u, 0x802DCC4Cu, 0);
    R(4) = (0 + 0x80430000u);
    R(31) = (0 + 0x43300000u);
    R(4) = ld32(base, (R(4) + -24064));
    R(30) = (0 + 0x80AD0000u);
    st32(base, (f + 8), R(31));
    R(0) = divwu(R(4), R(3));
    { uint32_t ea_ = (R(30) + -552); ctx->f[1].u = ld64(base, ea_); }
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = (R(29) + 1412);
    R(0) = R(4) - R(0);
    st32(base, (f + 12), R(0));
    { uint32_t ea_ = (f + 8); ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    GM_CALLV(0x809FEF4Cu, 0x80168FE0u, 0);
    GM_CALLV(0x809FEF50u, 0x8006A230u, 0);
    R(0) = R(3) & 0xFFFFu;
    st32(base, (f + 20), R(0));
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(30) + -552); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 16), R(31));
    { uint32_t ea_ = (R(3) + -560); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(29) + 1412);
    { uint32_t ea_ = (f + 16); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[0].d);
    GM_CALLV(0x809FEF7Cu, 0x801680E0u, 0);
    R(0) = lr;
}
/* (vtable slot +128: removes the collider +328 from the list, creates the effect
   "Wm_mr_fruitget" at the position +172, then 0x80150680 on the actor r4, which raises its
   counter +5476 up to 5) */
static void fruit_eaten_fefa0(GM_CTX) {
    GM_FN(0x809FEFA0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 328);
    GM_CALLV(0x809FEFC4u, 0x8008C380u, 0);
    R(3) = (0 + 0x80AF0000u);
    R(5) = (R(30) + 172);
    R(3) = (R(3) + -24208);
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x809FEFE0u, 0x8016C890u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809FEFE8u, 0x80150680u, 0);
    R(0) = lr;
}
/* (empty; vtable slot +136 of daEnFruit_c) */
static void fruit_empty_ff000(GM_CTX) {

}
/* (vtable slot +144, the actor r4 collecting the fruit: dGameCom::CreateSmallScore above that
   actor with the score 0x80ACFDE0[its counter +5476 - 1] and its player number (its vfunc
   +108); a static table 0x80B14A58 of the sounds 607..611 filled once (guard byte 0x80B14A6C);
   dBg_c::CoinGetBitSet for the start point +1640/+1644 and the byte +911; the sound object
   +1468 plays (vfunc +36) the table's sound for that counter; then fBase_c::Delete; returns 1) */
static void fruit_collect_ff010(GM_CTX) {
    GM_FN(0x809FF010); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(5) + -512); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(3) = R(4) |R(4);
    { uint32_t ea_ = (R(4) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(6) = ld32(base, (R(4) + 5476));
    { uint32_t ea_ = (R(4) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(4) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (R(6) + -1);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[3].d); }
    R(30) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(4) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x809FF06Cu, ctx->ctr, 0);
    R(4) = (0 + 0x80AD0000u);
    R(0) = ld8(base, (R(3) + 0));
    R(4) = (R(4) + -544);
    R(3) = (f + 8);
    R(4) = ld32(base, (R(4) + R(30)));
    R(5) = (int8_t)R(0);
    R(6) = (0 + 0);
    GM_CALLV(0x809FF08Cu, 0x800B3540u, 0);
    R(10) = (0 + 0x80B10000u);
    R(0) = ld8(base, (R(10) + 19052));
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_809FF0D4; }
    R(8) = (0 + 0x80B10000u);
    R(9) = (0 + 607);
    R(6) = (R(8) + 19032);
    R(7) = (0 + 608);
    R(5) = (0 + 609);
    R(4) = (0 + 610);
    R(3) = (0 + 611);
    R(0) = (0 + 1);
    st32(base, (R(8) + 19032), R(9));
    st32(base, (R(6) + 4), R(7));
    st32(base, (R(6) + 8), R(5));
    st32(base, (R(6) + 12), R(4));
    st32(base, (R(6) + 16), R(3));
    st8(base, (R(10) + 19052), R(0));
L_809FF0D4:;
    { uint32_t ea_ = (R(31) + 1644); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 1640); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(3) = ld32(base, (R(3) + -25136));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(6) = ld8(base, (R(31) + 911));
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = (f + 24); st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = (f + 32); st64(base, ea_, ctx->f[0].u); }
    R(4) = ld32(base, (f + 28));
    R(5) = ld32(base, (f + 36));
    R(4) = R(4) & 0xFFFFu;
    R(5) = R(5) & 0xFFFFu;
    GM_CALLV(0x809FF110u, 0x800777B0u, 0);
    R(12) = ld32(base, (R(31) + 1468));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 19032);
    R(3) = (R(31) + 1468);
    R(12) = ld32(base, (R(12) + 36));
    R(5) = (0 + 0);
    R(4) = ld32(base, (R(4) + R(30)));
    ctx->ctr = R(12);
    GM_CALLV(0x809FF134u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x809FF13Cu, 0x80162510u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (a tail call of SndObjctEmy::startSound (0x80197650); vtable slot +676 of daEnFruit_c) */
static void fruit_start_sound_ff160(GM_CTX) {
    GM_TAIL(0x80197650u, 0); return;
}
/* (the begin of daEnFruit_c::StateID_Wait: empty) */
static void fruit_state_wait_begin_ff170(GM_CTX) {

}
/* (the execute of daEnFruit_c::StateID_Wait: while dQuake_c::m_instance's byte +56 is set,
   steps the counter +1660 and takes the y offset +1652 from the 4-entry table 0x80ACFE08, else
   clears the counter and the offset = a constant; the animation +1412's update rate = the u16
   at r13-32082 (0x8006A230) over a constant; the model +1348's vfunc +28) */
static void fruit_state_wait_exec_ff190(GM_CTX) {
    GM_FN(0x809FF190); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + -608);
    R(30) = R(3) |R(3);
    R(4) = ld32(base, (R(4) + -24568));
    R(0) = ld8(base, (R(4) + 56));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_809FF1E4; }
    R(5) = ld8(base, (R(3) + 1660));
    R(4) = (R(31) + 104);
    R(0) = (R(5) + 1);
    st8(base, (R(3) + 1660), R(0));
    R(0) = rotl32(R(0), 2) & 0xCu;
    { uint32_t ea_ = (R(4) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1652); stfs(base, ea_, ctx->f[0].d); }
    goto L_809FF1F4;
L_809FF1E4:;
    { uint32_t ea_ = (R(31) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    st8(base, (R(3) + 1660), R(0));
    { uint32_t ea_ = (R(3) + 1652); stfs(base, ea_, ctx->f[0].d); }
L_809FF1F4:;
    GM_CALLV(0x809FF1F8u, 0x8006A230u, 0);
    R(3) = R(3) & 0xFFFFu;
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 12), R(3));
    R(3) = (R(30) + 1412);
    { uint32_t ea_ = (R(31) + 56); ctx->f[2].u = ld64(base, ea_); }
    st32(base, (f + 8), R(0));
    { uint32_t ea_ = (R(31) + 48); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[0].d);
    GM_CALLV(0x809FF224u, 0x801680E0u, 0);
    R(12) = ld32(base, (R(30) + 1348));
    R(3) = (R(30) + 1348);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x809FF238u, ctx->ctr, 0);
    R(0) = lr;
}
/* (returns 0; vtable slot +236 of daEnFruit_c) */
static void fruit_ret0_ff250(GM_CTX) {
    R(3) = (0 + 0);
}
/* (empty; vtable slot +252 of daEnFruit_c) */
static void fruit_empty_ff260(GM_CTX) {

}
/* (the destructor of daEnFruit_c: the sound object +1468 (its six handles destroyed with
   0x809FE9C0, then NMSndObjectBase's destructor), the m3d::fanm_c +1412, the m3d::mdl_c +1348,
   the dHeapAllocator_c +1316, dEn_c's destructor; freed from the game heap when r4 > 0; returns
   this) */
static void fruit_dtor_ff280(GM_CTX) {
    GM_FN(0x809FF280); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_809FF320; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5BCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_809FF2DC; }
    if ((CR_BIT(ctx, 2))) { goto L_809FF2DC; }
    if ((CR_BIT(ctx, 2))) { goto L_809FF2DC; }
    R(4) = (0 + 0x80A00000u);
    R(3) = (R(31) + 116);
    R(4) = (R(4) + -5696);
    R(5) = (0 + 8);
    R(6) = (0 + 6);
    GM_CALLV(0x809FF2D0u, 0x802DCA98u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x809FF2DCu, 0x80197380u, 0);
L_809FF2DC:;
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_809FF2EC; }
    R(4) = (0 + 0);
    GM_CALLV(0x809FF2ECu, 0x80168D80u, 0);
L_809FF2EC:;
    R(3) = (R(29) + 1348);
    R(4) = (0 + -1);
    GM_CALLV(0x809FF2F8u, 0x80169D20u, 0);
    R(3) = (R(29) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x809FF304u, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x809FF310u, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_809FF320; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x809FF320u, 0x80162920u, 0);
L_809FF320:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (the static initialiser of daEnFruit_c::StateID_Wait at 0x80B14A28: an sFStateID_c (vtable
   0x80AEA4D8) registered for destruction with 0x809FFE90) */
static void fruit_sinit_ffd80(GM_CTX) {
    GM_FN(0x809FFD80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -24328);
    R(3) = (R(7) + 928);
    R(6) = (R(7) + 940);
    R(5) = (R(7) + 952);
    R(4) = (R(7) + 964);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 928));
    R(10) = ld32(base, (R(7) + 940));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 18984);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 952));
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
    GM_CALLV(0x809FFE04u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 18984);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -23336);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + -368);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 18968);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 18984), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x809FFE70u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnGabon_c's states: Appear, Move, MoveEd, Attack as sFStateID_c
   (vtable 0x80AEAA04) at 0x80B14A80 + 64*k (destructor 0x80A02130), then DieFumi (0x80B14B7C,
   base fn_3_5F430 = dEn_c::StateID_DieFumi) and DieFall (0x80B14BBC, base fn_3_5F420 =
   dEn_c::StateID_DieFall) as sFStateVirtualID_c (vtable 0x80AEA9D0, destructor 0x80A02190)) */
static void gabon_sinit_01c50(GM_CTX) {
    GM_FN(0x80A01C50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 256);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -23280);
    R(3) = (R(29) + 824);
    R(26) = ld32(base, (R(29) + 824));
    R(6) = (R(29) + 836);
    R(5) = (R(29) + 848);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 19056);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1040);
    R(10) = ld32(base, (R(29) + 836));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 848));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x80A01CD4u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 212));
    R(31) = (R(31) + -22012);
    R(12) = ld32(base, (f + 216));
    R(30) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 220));
    R(4) = (R(30) + 8496);
    R(10) = ld32(base, (f + 200));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A01D3Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 860);
    R(6) = (R(29) + 872);
    R(5) = (R(29) + 884);
    R(26) = ld32(base, (R(29) + 860));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1068);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 872));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 884));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A01D9Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + 8496);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A01DF8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 896);
    R(6) = (R(29) + 908);
    R(5) = (R(29) + 920);
    R(26) = ld32(base, (R(29) + 896));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1096);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 908));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 920));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A01E58u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + 8496);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A01EB4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 932);
    R(6) = (R(29) + 944);
    R(5) = (R(29) + 956);
    R(26) = ld32(base, (R(29) + 932));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1124);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 944));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 956));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A01F14u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + 8496);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A01F70u, 0x809A2E40u, 0);
    R(5) = (R(29) + 968);
    R(4) = (R(29) + 980);
    R(3) = (R(29) + 992);
    R(11) = ld32(base, (R(29) + 968));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1152);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 980));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 992));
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
    GM_CALLV(0x80A01FCCu, 0x80A02200u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 268);
    GM_CALLV(0x80A01FDCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 268);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -22064);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A00000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 8592);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 256);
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
    st32(base, (R(28) + 268), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80A02048u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1004);
    R(4) = (R(29) + 1016);
    R(3) = (R(29) + 1028);
    R(11) = ld32(base, (R(29) + 1004));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1184);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1016));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1028));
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
    GM_CALLV(0x80A020A4u, 0x80A021F0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 332);
    GM_CALLV(0x80A020B4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 332);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 8592);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 320);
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
    st32(base, (R(28) + 332), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80A02114u, 0x809A2E40u, 0);
    R(11) = (f + 256);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnGabon_c::StateID_DieFall) */
static void ret_dien_diefall_021f0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of daEnGabon_c::StateID_DieFumi) */
static void ret_dien_diefumi_02200(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (the static initialiser of daEnGakeNoko_c's states: FoolMove, Move, Air, Awake, Fall, Fall2,
   Hang as sFStateID_c (vtable 0x80AEAF8C) at 0x80B14C00 + 64*k (destructor 0x80A03DA0), then
   DieFumi at 0x80B14DBC as an sFStateVirtualID_c (vtable 0x80AEAF58, destructor 0x80A03E00)
   over the base fn_3_61090() = dEn_c::StateID_DieFumi) */
static void gakenoko_sinit_03750(GM_CTX) {
    GM_FN(0x80A03750); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -21960);
    R(3) = (R(29) + 768);
    R(27) = ld32(base, (R(29) + 768));
    R(6) = (R(29) + 780);
    R(5) = (R(29) + 792);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 19440);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1056);
    R(10) = ld32(base, (R(29) + 780));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 792));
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
    GM_CALLV(0x80A037D4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 284));
    R(30) = (R(30) + -20596);
    R(12) = ld32(base, (f + 288));
    R(31) = (0 + 0x80A00000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(31) + 15776);
    R(10) = ld32(base, (f + 272));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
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
    GM_CALLV(0x80A0383Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 804);
    R(6) = (R(29) + 816);
    R(5) = (R(29) + 828);
    R(27) = ld32(base, (R(29) + 804));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1092);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 816));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 828));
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
    GM_CALLV(0x80A0389Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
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
    GM_CALLV(0x80A038F8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 840);
    R(6) = (R(29) + 852);
    R(5) = (R(29) + 864);
    R(27) = ld32(base, (R(29) + 840));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1124);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 852));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 864));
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
    GM_CALLV(0x80A03958u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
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
    GM_CALLV(0x80A039B4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 876);
    R(6) = (R(29) + 888);
    R(5) = (R(29) + 900);
    R(27) = ld32(base, (R(29) + 876));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1152);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 888));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 900));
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
    GM_CALLV(0x80A03A14u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A03A70u, 0x809A2E40u, 0);
    R(3) = (R(29) + 912);
    R(6) = (R(29) + 924);
    R(5) = (R(29) + 936);
    R(27) = ld32(base, (R(29) + 912));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1184);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 924));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 936));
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
    GM_CALLV(0x80A03AD0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A03B2Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 948);
    R(6) = (R(29) + 960);
    R(5) = (R(29) + 972);
    R(27) = ld32(base, (R(29) + 948));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1216);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 960));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 972));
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
    GM_CALLV(0x80A03B8Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A03BE8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 984);
    R(6) = (R(29) + 996);
    R(5) = (R(29) + 1008);
    R(27) = ld32(base, (R(29) + 984));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1248);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 996));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1008));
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
    GM_CALLV(0x80A03C48u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 15776);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A03CA4u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1020);
    R(4) = (R(29) + 1032);
    R(3) = (R(29) + 1044);
    R(11) = ld32(base, (R(29) + 1020));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1280);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1032));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1044));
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
    GM_CALLV(0x80A03D00u, 0x80A03E60u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 460);
    GM_CALLV(0x80A03D10u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 460);
    R(30) = ld32(base, (f + 32));
    R(29) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + -20648);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A00000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + 15872);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(28) + 448);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(29));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 460), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x80A03D7Cu, 0x809A2E40u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of
   daEnGakeNoko_c::StateID_DieFumi) */
static void ret_dien_diefumi_03e60(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (returns dStateBase_c::mNoState 0x80377A04: the base state of daEnGesso_c::StateID_Attack) */
static void ret_nostate_04220(GM_CTX) {
    R(3) = (0 + 0x80370000u);
    R(3) = (R(3) + 31236);
}
/* (the static initialiser of daEnGesso_c's states: SwimReady, SwimUp, SwimWait, SwimDown,
   SwimDown_Fin, RestReady, Rest, Hide, InDokan, SetUp_Normal, SetUp_Right, SetUp_Left,
   CancelSetUp_Normal, CancelSetUp_Right, CancelSetUp_Left, InDokan_Ready, ShootReady, Shoot,
   ShootEd as sFStateID_c (vtable 0x80AEB8DC) at 0x80B14E30 + 64*k (destructor 0x80A08030), then
   Attack (0x80B152EC, base fn_3_61450 = mNoState) and DieFall (0x80B1532C, base fn_3_65320 =
   dEn_c::StateID_DieFall) as sFStateVirtualID_c (vtable 0x80AEB8A8, destructor 0x80A08090)) */
static void gesso_sinit_07050(GM_CTX) {
    GM_FN(0x80A07050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 800);
    R(28) = (0 + 0x80AF0000u);
    R(29) = (0 + 0x80B10000u);
    R(28) = (R(28) + -20544);
    R(3) = (R(28) + 824);
    R(26) = ld32(base, (R(28) + 824));
    R(6) = (R(28) + 836);
    R(5) = (R(28) + 848);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + 20000);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 1580);
    R(10) = ld32(base, (R(28) + 836));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 848));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 728), R(26));
    st32(base, (f + 732), R(12));
    st32(base, (f + 736), R(11));
    st32(base, (f + 740), R(10));
    st32(base, (f + 744), R(9));
    st32(base, (f + 748), R(8));
    st32(base, (f + 752), R(7));
    st32(base, (f + 756), R(6));
    st32(base, (f + 760), R(0));
    GM_CALLV(0x80A070D4u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 16);
    R(26) = ld32(base, (f + 752));
    R(31) = (R(31) + -18212);
    R(12) = ld32(base, (f + 756));
    R(30) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 760));
    R(4) = (R(30) + -32720);
    R(10) = ld32(base, (f + 740));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 744));
    R(8) = ld32(base, (f + 748));
    R(7) = ld32(base, (f + 728));
    R(6) = ld32(base, (f + 732));
    R(0) = ld32(base, (f + 736));
    st32(base, (R(29) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A0713Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 860);
    R(6) = (R(28) + 872);
    R(5) = (R(28) + 884);
    R(26) = ld32(base, (R(28) + 860));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1612);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 872));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 884));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 692), R(26));
    st32(base, (f + 696), R(12));
    st32(base, (f + 700), R(11));
    st32(base, (f + 704), R(10));
    st32(base, (f + 708), R(9));
    st32(base, (f + 712), R(8));
    st32(base, (f + 716), R(7));
    st32(base, (f + 720), R(6));
    st32(base, (f + 724), R(0));
    GM_CALLV(0x80A0719Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(26) = ld32(base, (f + 716));
    R(12) = ld32(base, (f + 720));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 724));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 704));
    R(9) = ld32(base, (f + 708));
    R(8) = ld32(base, (f + 712));
    R(7) = ld32(base, (f + 692));
    R(6) = ld32(base, (f + 696));
    R(0) = ld32(base, (f + 700));
    st32(base, (R(29) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A071F8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 896);
    R(6) = (R(28) + 908);
    R(5) = (R(28) + 920);
    R(26) = ld32(base, (R(28) + 896));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1640);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 908));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 920));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 656), R(26));
    st32(base, (f + 660), R(12));
    st32(base, (f + 664), R(11));
    st32(base, (f + 668), R(10));
    st32(base, (f + 672), R(9));
    st32(base, (f + 676), R(8));
    st32(base, (f + 680), R(7));
    st32(base, (f + 684), R(6));
    st32(base, (f + 688), R(0));
    GM_CALLV(0x80A07258u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(26) = ld32(base, (f + 680));
    R(12) = ld32(base, (f + 684));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 688));
    R(5) = (R(29) + 128);
    R(10) = ld32(base, (f + 668));
    R(9) = ld32(base, (f + 672));
    R(8) = ld32(base, (f + 676));
    R(7) = ld32(base, (f + 656));
    R(6) = ld32(base, (f + 660));
    R(0) = ld32(base, (f + 664));
    st32(base, (R(29) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A072B4u, 0x809A2E40u, 0);
    R(3) = (R(28) + 932);
    R(6) = (R(28) + 944);
    R(5) = (R(28) + 956);
    R(26) = ld32(base, (R(28) + 932));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1672);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 944));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 956));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 620), R(26));
    st32(base, (f + 624), R(12));
    st32(base, (f + 628), R(11));
    st32(base, (f + 632), R(10));
    st32(base, (f + 636), R(9));
    st32(base, (f + 640), R(8));
    st32(base, (f + 644), R(7));
    st32(base, (f + 648), R(6));
    st32(base, (f + 652), R(0));
    GM_CALLV(0x80A07314u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(26) = ld32(base, (f + 644));
    R(12) = ld32(base, (f + 648));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 652));
    R(5) = (R(29) + 192);
    R(10) = ld32(base, (f + 632));
    R(9) = ld32(base, (f + 636));
    R(8) = ld32(base, (f + 640));
    R(7) = ld32(base, (f + 620));
    R(6) = ld32(base, (f + 624));
    R(0) = ld32(base, (f + 628));
    st32(base, (R(29) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07370u, 0x809A2E40u, 0);
    R(3) = (R(28) + 968);
    R(6) = (R(28) + 980);
    R(5) = (R(28) + 992);
    R(26) = ld32(base, (R(28) + 968));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1704);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 980));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 992));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 584), R(26));
    st32(base, (f + 588), R(12));
    st32(base, (f + 592), R(11));
    st32(base, (f + 596), R(10));
    st32(base, (f + 600), R(9));
    st32(base, (f + 604), R(8));
    st32(base, (f + 608), R(7));
    st32(base, (f + 612), R(6));
    st32(base, (f + 616), R(0));
    GM_CALLV(0x80A073D0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(26) = ld32(base, (f + 608));
    R(12) = ld32(base, (f + 612));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 616));
    R(5) = (R(29) + 256);
    R(10) = ld32(base, (f + 596));
    R(9) = ld32(base, (f + 600));
    R(8) = ld32(base, (f + 604));
    R(7) = ld32(base, (f + 584));
    R(6) = ld32(base, (f + 588));
    R(0) = ld32(base, (f + 592));
    st32(base, (R(29) + 272), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A0742Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1004);
    R(6) = (R(28) + 1016);
    R(5) = (R(28) + 1028);
    R(26) = ld32(base, (R(28) + 1004));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1740);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 1016));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1028));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 548), R(26));
    st32(base, (f + 552), R(12));
    st32(base, (f + 556), R(11));
    st32(base, (f + 560), R(10));
    st32(base, (f + 564), R(9));
    st32(base, (f + 568), R(8));
    st32(base, (f + 572), R(7));
    st32(base, (f + 576), R(6));
    st32(base, (f + 580), R(0));
    GM_CALLV(0x80A0748Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(26) = ld32(base, (f + 572));
    R(12) = ld32(base, (f + 576));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 580));
    R(5) = (R(29) + 320);
    R(10) = ld32(base, (f + 560));
    R(9) = ld32(base, (f + 564));
    R(8) = ld32(base, (f + 568));
    R(7) = ld32(base, (f + 548));
    R(6) = ld32(base, (f + 552));
    R(0) = ld32(base, (f + 556));
    st32(base, (R(29) + 336), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A074E8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1040);
    R(6) = (R(28) + 1052);
    R(5) = (R(28) + 1064);
    R(26) = ld32(base, (R(28) + 1040));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1772);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 400);
    R(10) = ld32(base, (R(28) + 1052));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1064));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 512), R(26));
    st32(base, (f + 516), R(12));
    st32(base, (f + 520), R(11));
    st32(base, (f + 524), R(10));
    st32(base, (f + 528), R(9));
    st32(base, (f + 532), R(8));
    st32(base, (f + 536), R(7));
    st32(base, (f + 540), R(6));
    st32(base, (f + 544), R(0));
    GM_CALLV(0x80A07548u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 400);
    R(26) = ld32(base, (f + 536));
    R(12) = ld32(base, (f + 540));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 544));
    R(5) = (R(29) + 384);
    R(10) = ld32(base, (f + 524));
    R(9) = ld32(base, (f + 528));
    R(8) = ld32(base, (f + 532));
    R(7) = ld32(base, (f + 512));
    R(6) = ld32(base, (f + 516));
    R(0) = ld32(base, (f + 520));
    st32(base, (R(29) + 400), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A075A4u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1076);
    R(6) = (R(28) + 1088);
    R(5) = (R(28) + 1100);
    R(26) = ld32(base, (R(28) + 1076));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1800);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 464);
    R(10) = ld32(base, (R(28) + 1088));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1100));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 476), R(26));
    st32(base, (f + 480), R(12));
    st32(base, (f + 484), R(11));
    st32(base, (f + 488), R(10));
    st32(base, (f + 492), R(9));
    st32(base, (f + 496), R(8));
    st32(base, (f + 500), R(7));
    st32(base, (f + 504), R(6));
    st32(base, (f + 508), R(0));
    GM_CALLV(0x80A07604u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 464);
    R(26) = ld32(base, (f + 500));
    R(12) = ld32(base, (f + 504));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 508));
    R(5) = (R(29) + 448);
    R(10) = ld32(base, (f + 488));
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
    st32(base, (R(29) + 464), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07660u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1112);
    R(6) = (R(28) + 1124);
    R(5) = (R(28) + 1136);
    R(26) = ld32(base, (R(28) + 1112));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1828);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 528);
    R(10) = ld32(base, (R(28) + 1124));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1136));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 440), R(26));
    st32(base, (f + 444), R(12));
    st32(base, (f + 448), R(11));
    st32(base, (f + 452), R(10));
    st32(base, (f + 456), R(9));
    st32(base, (f + 460), R(8));
    st32(base, (f + 464), R(7));
    st32(base, (f + 468), R(6));
    st32(base, (f + 472), R(0));
    GM_CALLV(0x80A076C0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 528);
    R(26) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(29) + 512);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
    st32(base, (R(29) + 528), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A0771Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1148);
    R(6) = (R(28) + 1160);
    R(5) = (R(28) + 1172);
    R(26) = ld32(base, (R(28) + 1148));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1860);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 592);
    R(10) = ld32(base, (R(28) + 1160));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1172));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 404), R(26));
    st32(base, (f + 408), R(12));
    st32(base, (f + 412), R(11));
    st32(base, (f + 416), R(10));
    st32(base, (f + 420), R(9));
    st32(base, (f + 424), R(8));
    st32(base, (f + 428), R(7));
    st32(base, (f + 432), R(6));
    st32(base, (f + 436), R(0));
    GM_CALLV(0x80A0777Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 592);
    R(26) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(29) + 576);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
    st32(base, (R(29) + 592), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A077D8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1184);
    R(6) = (R(28) + 1196);
    R(5) = (R(28) + 1208);
    R(26) = ld32(base, (R(28) + 1184));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1896);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 656);
    R(10) = ld32(base, (R(28) + 1196));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1208));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 368), R(26));
    st32(base, (f + 372), R(12));
    st32(base, (f + 376), R(11));
    st32(base, (f + 380), R(10));
    st32(base, (f + 384), R(9));
    st32(base, (f + 388), R(8));
    st32(base, (f + 392), R(7));
    st32(base, (f + 396), R(6));
    st32(base, (f + 400), R(0));
    GM_CALLV(0x80A07838u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 656);
    R(26) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(29) + 640);
    R(10) = ld32(base, (f + 380));
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(29) + 656), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07894u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1220);
    R(6) = (R(28) + 1232);
    R(5) = (R(28) + 1244);
    R(26) = ld32(base, (R(28) + 1220));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1936);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 720);
    R(10) = ld32(base, (R(28) + 1232));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1244));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(26));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x80A078F4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 720);
    R(26) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(29) + 704);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(29) + 720), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07950u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1256);
    R(6) = (R(28) + 1268);
    R(5) = (R(28) + 1280);
    R(26) = ld32(base, (R(28) + 1256));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1968);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 784);
    R(10) = ld32(base, (R(28) + 1268));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1280));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(26));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x80A079B0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 784);
    R(26) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(29) + 768);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(29) + 784), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07A0Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1292);
    R(6) = (R(28) + 1304);
    R(5) = (R(28) + 1316);
    R(26) = ld32(base, (R(28) + 1292));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2008);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 848);
    R(10) = ld32(base, (R(28) + 1304));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1316));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(26));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x80A07A6Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 848);
    R(26) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(29) + 832);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(29) + 848), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07AC8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1328);
    R(6) = (R(28) + 1340);
    R(5) = (R(28) + 1352);
    R(26) = ld32(base, (R(28) + 1328));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2048);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 912);
    R(10) = ld32(base, (R(28) + 1340));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1352));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(26));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x80A07B28u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 912);
    R(26) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(29) + 896);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(29) + 912), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07B84u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1364);
    R(6) = (R(28) + 1376);
    R(5) = (R(28) + 1388);
    R(26) = ld32(base, (R(28) + 1364));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2088);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 976);
    R(10) = ld32(base, (R(28) + 1376));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1388));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x80A07BE4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 976);
    R(26) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(29) + 960);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(29) + 976), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07C40u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1400);
    R(6) = (R(28) + 1412);
    R(5) = (R(28) + 1424);
    R(26) = ld32(base, (R(28) + 1400));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2128);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1040);
    R(10) = ld32(base, (R(28) + 1412));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1424));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A07CA0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1040);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(29) + 1024);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(29) + 1040), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07CFCu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1436);
    R(6) = (R(28) + 1448);
    R(5) = (R(28) + 1460);
    R(26) = ld32(base, (R(28) + 1436));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2160);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1104);
    R(10) = ld32(base, (R(28) + 1448));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1460));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A07D5Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1104);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(29) + 1088);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(29) + 1104), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07DB8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1472);
    R(6) = (R(28) + 1484);
    R(5) = (R(28) + 1496);
    R(26) = ld32(base, (R(28) + 1472));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2188);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1168);
    R(10) = ld32(base, (R(28) + 1484));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1496));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A07E18u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1168);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -32720);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(29) + 1152);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 1168), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A07E74u, 0x809A2E40u, 0);
    R(5) = (R(28) + 1508);
    R(4) = (R(28) + 1520);
    R(3) = (R(28) + 1532);
    R(11) = ld32(base, (R(28) + 1508));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(28) + 2220);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(28) + 1520));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(28) + 1532));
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
    GM_CALLV(0x80A07ED0u, 0x80A04220u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(29) + 1228);
    GM_CALLV(0x80A07EE0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1228);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -18264);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A10000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -32624);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(29) + 1216);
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
    st32(base, (R(29) + 1228), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80A07F4Cu, 0x809A2E40u, 0);
    R(5) = (R(28) + 1544);
    R(4) = (R(28) + 1556);
    R(3) = (R(28) + 1568);
    R(11) = ld32(base, (R(28) + 1544));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(28) + 2248);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(28) + 1556));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(28) + 1568));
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
    GM_CALLV(0x80A07FA8u, 0x80A080F0u, 0);
    R(28) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(29) + 1292);
    GM_CALLV(0x80A07FB8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1292);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -32624);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(29) + 1280);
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
    st32(base, (R(29) + 1292), R(30));
    st32(base, (R(3) + 48), R(28));
    GM_CALLV(0x80A08018u, 0x809A2E40u, 0);
    R(11) = (f + 800);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnGesso_c::StateID_DieFall) */
static void ret_dien_diefall_080f0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the static initialiser of daEnGessoChild_c's states: Follow, Hide, Attack as sFStateID_c
   (vtable 0x80AEBDA8) at 0x80B15370 + 64*k (destructor 0x80A092A0), then DieFall (0x80B1542C,
   base fn_3_665A0 = dEn_c::StateID_DieFall) and DieSmoke (0x80B1546C, base fn_3_66590 =
   dEn_c::StateID_DieSmoke) as sFStateVirtualID_c (vtable 0x80AEBD74, destructor 0x80A09300)) */
static void gessochild_sinit_08e80(GM_CTX) {
    GM_FN(0x80A08E80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 224);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -18136);
    R(3) = (R(29) + 744);
    R(26) = ld32(base, (R(29) + 744));
    R(6) = (R(29) + 756);
    R(5) = (R(29) + 768);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 21344);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 924);
    R(10) = ld32(base, (R(29) + 756));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 768));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A08F04u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 176));
    R(31) = (R(31) + -16984);
    R(12) = ld32(base, (f + 180));
    R(30) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 184));
    R(4) = (R(30) + -28000);
    R(10) = ld32(base, (f + 164));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A08F6Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 780);
    R(6) = (R(29) + 792);
    R(5) = (R(29) + 804);
    R(26) = ld32(base, (R(29) + 780));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 960);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 792));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 804));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A08FCCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + -28000);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A09028u, 0x809A2E40u, 0);
    R(3) = (R(29) + 816);
    R(6) = (R(29) + 828);
    R(5) = (R(29) + 840);
    R(26) = ld32(base, (R(29) + 816));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 992);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 828));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 840));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A09088u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -28000);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A090E4u, 0x809A2E40u, 0);
    R(5) = (R(29) + 852);
    R(4) = (R(29) + 864);
    R(3) = (R(29) + 876);
    R(11) = ld32(base, (R(29) + 852));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1028);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 864));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 876));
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
    GM_CALLV(0x80A09140u, 0x80A09370u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 204);
    GM_CALLV(0x80A09150u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 204);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -17036);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A10000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -27904);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 192);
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
    st32(base, (R(28) + 204), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80A091BCu, 0x809A2E40u, 0);
    R(5) = (R(29) + 888);
    R(4) = (R(29) + 900);
    R(3) = (R(29) + 912);
    R(11) = ld32(base, (R(29) + 888));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1064);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 900));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 912));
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
    GM_CALLV(0x80A09218u, 0x80A09360u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 268);
    GM_CALLV(0x80A09228u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 268);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -27904);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 256);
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
    st32(base, (R(28) + 268), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80A09288u, 0x809A2E40u, 0);
    R(11) = (f + 224);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieSmoke 0x80357C74: the base state of
   daEnGessoChild_c::StateID_DieSmoke) */
static void ret_dien_diesmoke_09360(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31860);
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnGessoChild_c::StateID_DieFall) */
static void ret_dien_diefall_09370(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the constructor of daEnGlpole_c: dEn_c's constructor, the vtable 0x80AEC0F8; an embedded
   object at +1316 (vtable 0x80AEC278, owner +1320 = this), a dHeapAllocator_c at +1324, +1352 =
   0, three m3d::mdl_c at +1356 (64 bytes each), two 56-byte m3d::fanm_c at +1548 (built with
   0x80A09920); an m3d::banm_c-derived animation at +1660 (vtable 0x80AEC2A8), three
   m3d::anmTexPat_c at +1704/+1748/+1792 and an m3d::anmTexSrt_c at +1836, each with its
   mAllocator_c; +1876 = 0, an m3d::fanm_c at +1880 (vtable 0x80AD8198), a dBg_ctr_c at +2028
   and ActivePhysics at +2256 and +2420; returns this) */
static void glpole_ct_09750(GM_CTX) {
    GM_FN(0x80A09750); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(28) = R(3) |R(3);
    GM_CALLV(0x80A09774u, 0x80094E80u, 0);
    R(3) = (0 + 0x80AF0000u);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(3) + -16136);
    st32(base, (R(28) + 96), R(3));
    R(4) = (R(4) + -15496);
    st32(base, (R(28) + 1316), R(4));
    R(3) = (R(28) + 1324);
    st32(base, (R(28) + 1320), R(28));
    GM_CALLV(0x80A09798u, 0x80069020u, 0);
    R(29) = (0 + 0);
    R(4) = (0 + 0x80170000u);
    R(5) = (0 + 0x80170000u);
    st32(base, (R(28) + 1352), R(29));
    R(3) = (R(28) + 1356);
    R(4) = (R(4) + -25392);
    R(5) = (R(5) + -25312);
    R(6) = (0 + 64);
    R(7) = (0 + 3);
    GM_CALLV(0x80A097C0u, 0x802DC9A0u, 0);
    R(4) = (0 + 0x80A10000u);
    R(5) = (0 + 0x809A0000u);
    R(3) = (R(28) + 1548);
    R(6) = (0 + 56);
    R(4) = (R(4) + -26336);
    R(5) = (R(5) + 12352);
    R(7) = (0 + 2);
    GM_CALLV(0x80A097E0u, 0x802DC9A0u, 0);
    R(30) = (0 + 0x80330000u);
    st32(base, (R(28) + 1664), R(29));
    R(30) = (R(30) + -27176);
    R(3) = (R(28) + 1672);
    st32(base, (R(28) + 1660), R(30));
    st32(base, (R(28) + 1668), R(29));
    GM_CALLV(0x80A097FCu, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80AF0000u);
    st32(base, (R(28) + 1700), R(29));
    R(3) = (R(3) + -15448);
    st32(base, (R(28) + 1660), R(3));
    R(3) = (R(28) + 1716);
    st32(base, (R(28) + 1704), R(30));
    st32(base, (R(28) + 1708), R(29));
    st32(base, (R(28) + 1712), R(29));
    GM_CALLV(0x80A09820u, 0x8016A5E0u, 0);
    R(31) = (0 + 0x80330000u);
    st32(base, (R(28) + 1744), R(29));
    R(31) = (R(31) + -27320);
    R(3) = (R(28) + 1760);
    st32(base, (R(28) + 1704), R(31));
    st32(base, (R(28) + 1748), R(30));
    st32(base, (R(28) + 1752), R(29));
    st32(base, (R(28) + 1756), R(29));
    GM_CALLV(0x80A09844u, 0x8016A5E0u, 0);
    st32(base, (R(28) + 1748), R(31));
    R(3) = (R(28) + 1804);
    st32(base, (R(28) + 1788), R(29));
    st32(base, (R(28) + 1792), R(30));
    st32(base, (R(28) + 1796), R(29));
    st32(base, (R(28) + 1800), R(29));
    GM_CALLV(0x80A09860u, 0x8016A5E0u, 0);
    st32(base, (R(28) + 1792), R(31));
    R(3) = (R(28) + 1848);
    st32(base, (R(28) + 1832), R(29));
    st32(base, (R(28) + 1836), R(30));
    st32(base, (R(28) + 1840), R(29));
    st32(base, (R(28) + 1844), R(29));
    GM_CALLV(0x80A0987Cu, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(30) = (R(28) + 1880);
    R(3) = (R(3) + -27272);
    st32(base, (R(28) + 1836), R(3));
    R(3) = R(30) |R(30);
    st32(base, (R(28) + 1876), R(29));
    GM_CALLV(0x80A09898u, 0x80168D10u, 0);
    R(4) = (0 + 0x80AE0000u);
    R(3) = (R(28) + 2028);
    R(4) = (R(4) + -32360);
    st32(base, (R(30) + 0), R(4));
    GM_CALLV(0x80A098ACu, 0x8007F7A0u, 0);
    R(3) = (R(28) + 2256);
    GM_CALLV(0x80A098B4u, 0x8008C200u, 0);
    R(3) = (R(28) + 2420);
    GM_CALLV(0x80A098BCu, 0x8008C200u, 0);
    R(3) = R(28) |R(28);
    R(0) = lr;
}
/* (constructor of an m3d::fanm_c with the module's derived vtable 0x80AD5DC0; returns this) */
static void fanm_ct_09920(GM_CTX) {
    GM_FN(0x80A09920); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A09938u, 0x80168D10u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + 24000);
    st32(base, (R(31) + 0), R(4));
    R(0) = lr;
}
/* (the execute of daEnGlpole_c: re-adds the collider +2256 to the list, the state manager
   +916's execute, fn_3_67D80 (0x80A0AB50); the collider sizes from the constants
   0x80AEC088..0x80AEC09C: +2588/+2596 and the main collider's +356..+368 (with +2584 and
   +2592), +2600..+2612 also copied to the collider +2256's +28..+40;
   dStageActor_c::checkZoneBoundaries(0) while +2712 is 0; returns 1) */
static void glpole_execute_09cb0(GM_CTX) {
    GM_FN(0x80A09CB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AF0000u);
    R(31) = (R(31) + -16272);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 2256);
    GM_CALLV(0x80A09CD8u, 0x8008C380u, 0);
    R(3) = (R(30) + 2256);
    GM_CALLV(0x80A09CE0u, 0x8008C330u, 0);
    R(12) = ld32(base, (R(30) + 916));
    R(3) = (R(30) + 916);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80A09CF4u, ctx->ctr, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A09CFCu, 0x80A0AB50u, 0);
    { uint32_t ea_ = (R(31) + 24); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2588); stfs(base, ea_, ctx->f[3].d); }
    R(0) = ld32(base, (R(30) + 2712));
    { uint32_t ea_ = (R(31) + 28); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2584); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(30) + 2592); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2596); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 356); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 360); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 364); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 368); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 32); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2600); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(31) + 36); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2604); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(31) + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2608); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 44); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2612); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 2284); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 2288); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 2292); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 2296); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80A09D6C; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80A09D6Cu, 0x80064F50u, 0);
L_80A09D6C:;
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (the draw of daEnGlpole_c: places three models with a matrix (0x80064AF0, PSMTXTrans and the
   X/Y/Z rotations) and the scale +220, calcWorld and their vfunc +20: the base +1356 at the
   position, the model +1484 offset by constants in x and z, and the flag model +1420 at the
   point +1984 with the angles +2008 (rotated Z, X, Y); then the flag model's node 3 matrix
   (getMatrixForNode) gives the point +2016..+2024; returns 1) */
static void glpole_draw_09d90(GM_CTX) {
    GM_FN(0x80A09D90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 44);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 528);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(31) + 144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 44), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 46), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = (f + 52);
    st16(base, (f + 48), R(0));
    GM_CALLV(0x80A09DF0u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 60); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 124);
    { uint32_t ea_ = (f + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A09E04u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 44));
    R(3) = (R(30) + 124);
    st16(base, (f + 40), R(0));
    R(4) = (f + 40);
    GM_CALLV(0x80A09E18u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 46));
    R(3) = (R(30) + 124);
    st16(base, (f + 36), R(0));
    R(4) = (f + 36);
    GM_CALLV(0x80A09E2Cu, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 48));
    R(3) = (R(30) + 124);
    st16(base, (f + 32), R(0));
    R(4) = (f + 32);
    GM_CALLV(0x80A09E40u, 0x8016EEF0u, 0);
    R(3) = (R(30) + 1356);
    R(4) = (R(30) + 124);
    GM_CALLV(0x80A09E4Cu, 0x8016A170u, 0);
    R(3) = (R(30) + 1356);
    R(4) = (R(30) + 220);
    GM_CALLV(0x80A09E58u, 0x8016A150u, 0);
    R(3) = (R(30) + 1356);
    R(4) = (0 + 0);
    GM_CALLV(0x80A09E64u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(30) + 1356));
    R(3) = (R(30) + 1356);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A09E78u, ctx->ctr, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (f + 52);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (f + 44);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A09EACu, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 60); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 124);
    { uint32_t ea_ = (f + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A09EC0u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 44));
    R(3) = (R(30) + 124);
    st16(base, (f + 28), R(0));
    R(4) = (f + 28);
    GM_CALLV(0x80A09ED4u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 46));
    R(3) = (R(30) + 124);
    st16(base, (f + 24), R(0));
    R(4) = (f + 24);
    GM_CALLV(0x80A09EE8u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 48));
    R(3) = (R(30) + 124);
    st16(base, (f + 20), R(0));
    R(4) = (f + 20);
    GM_CALLV(0x80A09EFCu, 0x8016EEF0u, 0);
    R(3) = (R(30) + 1484);
    R(4) = (R(30) + 124);
    GM_CALLV(0x80A09F08u, 0x8016A170u, 0);
    R(3) = (R(30) + 1484);
    R(4) = (R(30) + 220);
    GM_CALLV(0x80A09F14u, 0x8016A150u, 0);
    R(3) = (R(30) + 1484);
    R(4) = (0 + 0);
    GM_CALLV(0x80A09F20u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(30) + 1484));
    R(3) = (R(30) + 1484);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A09F34u, ctx->ctr, 0);
    { uint32_t ea_ = (R(30) + 1984); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 52);
    { uint32_t ea_ = (f + 52); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (f + 44);
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(30) + 1988); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 56); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 1992); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 60); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(30) + 2008));
    st16(base, (f + 44), R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 2010));
    st16(base, (f + 46), R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 2012));
    st16(base, (f + 48), R(0));
    GM_CALLV(0x80A09F74u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 60); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 124);
    { uint32_t ea_ = (f + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 52); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A09F88u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 48));
    R(3) = (R(30) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80A09F9Cu, 0x8016EEF0u, 0);
    R(0) = ld16(base, (f + 44));
    R(3) = (R(30) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x80A09FB0u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 46));
    R(3) = (R(30) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80A09FC4u, 0x8016EDD0u, 0);
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 124);
    GM_CALLV(0x80A09FD0u, 0x8016A170u, 0);
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 220);
    GM_CALLV(0x80A09FDCu, 0x8016A150u, 0);
    R(3) = (R(30) + 1420);
    R(4) = (0 + 0);
    GM_CALLV(0x80A09FE8u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(30) + 1420));
    R(3) = (R(30) + 1420);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A09FFCu, ctx->ctr, 0);
    R(3) = (R(30) + 1420);
    GM_CALLV(0x80A0A004u, 0x80168400u, 0);
    R(3) = (R(30) + 1420);
    R(5) = (f + 64);
    R(4) = (0 + 3);
    GM_CALLV(0x80A0A014u, 0x80168180u, 0);
    { uint32_t ea_ = (f + 108); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (f + 92); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2016); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 2020); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 2024); stfs(base, ea_, ctx->f[2].d); }
    R(0) = lr;
}
/* (the doDelete of daEnGlpole_c: dBg_ctr_c::release of +2028, the collider +2256 removed, and
   the collider +2420 too unless bit 0x10 of dInfo_c::mGameFlag (0x80429F80) is set; returns 1) */
static void glpole_dodelete_0a050(GM_CTX) {
    GM_FN(0x80A0A050); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(3) = (R(3) + 2028);
    GM_CALLV(0x80A0A06Cu, 0x8007F950u, 0);
    R(3) = (R(31) + 2256);
    GM_CALLV(0x80A0A074u, 0x8008C380u, 0);
    R(3) = (0 + 0x80430000u);
    R(0) = ld32(base, (R(3) + -24704));
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A08C; }
    R(3) = (R(31) + 2420);
    GM_CALLV(0x80A0A08Cu, 0x8008C380u, 0);
L_80A0A08C:;
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (loads daEnGlpole_c's models from "g3d/goal_set.brres" of the arc "goal_set" into +1352 with
   a frame heap on +1324: the model "baseA" (+1356) with its texture pattern (+1792),
   "toride_std" (+1484) with texture pattern (+1748) and visibility animation (+1880), and
   "goal_flag" (+1420) with the "wait" anmChr (+1548), a texture pattern (+1704, res kept at
   +1700) and the "wait" texture SRT (+1836); the patterns start at the frame +2724 + 2 * +2720;
   then adjustFrmHeap) */
static void glpole_create_models_0a0b0(GM_CTX) {
    GM_FN(0x80A0A0B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 128);
    R(4) = ld32(base, (R(3) + 2720));
    R(0) = (0 + 0x43300000u);
    R(7) = ld32(base, (R(3) + 2724));
    R(6) = (0 + 0x80AD0000u);
    R(5) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(6) + 712); ctx->f[1].u = ld64(base, ea_); }
    R(5) = R(7) + R(5);
    R(31) = (0 + 0x80AF0000u);
    R(5) = R(5) ^ 0x80000000u;
    st32(base, (f + 100), R(5));
    R(4) = (0 + 0x80370000u);
    R(30) = R(3) |R(3);
    st32(base, (f + 96), R(0));
    R(31) = (R(31) + -16272);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    { uint32_t ea_ = (f + 96); ctx->f[0].u = ld64(base, ea_); }
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(3) = (R(3) + 1324);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d - ctx->f[1].d);
    GM_CALLV(0x80A0A124u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 48);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 68);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80A0A13Cu, 0x800DF180u, 0);
    st32(base, (R(30) + 1352), R(3));
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 80);
    GM_CALLV(0x80A0A14Cu, 0x80239E30u, 0);
    st32(base, (f + 64), R(3));
    R(27) = R(3) |R(3);
    R(3) = (R(30) + 1356);
    R(4) = (f + 64);
    R(5) = (R(30) + 1324);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A0A170u, 0x80169D90u, 0);
    R(3) = (R(30) + 1356);
    GM_CALLV(0x80A0A178u, 0x80064BF0u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 80);
    GM_CALLV(0x80A0A184u, 0x8023A200u, 0);
    st32(base, (f + 56), R(3));
    R(26) = R(3) |R(3);
    R(3) = (R(30) + 1792);
    R(4) = (f + 60);
    st32(base, (f + 60), R(27));
    R(5) = (f + 56);
    R(6) = (R(30) + 1324);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x80A0A1ACu, 0x80166830u, 0);
    st32(base, (f + 88), R(26));
    R(3) = (R(30) + 1792);
    R(4) = (R(30) + 1356);
    R(5) = (f + 88);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80A0A1C8u, 0x80166BD0u, 0);
    R(12) = ld32(base, (R(30) + 1356));
    R(3) = (R(30) + 1356);
    R(4) = (R(30) + 1792);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0A1E0u, ctx->ctr, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(30) + 1792);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A1F0u, 0x80166EF0u, 0);
    R(26) = (0 + 0x80AD0000u);
    R(3) = (R(30) + 1792);
    { uint32_t ea_ = (R(26) + 684); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A204u, 0x80166F10u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 88);
    GM_CALLV(0x80A0A210u, 0x80239E30u, 0);
    st32(base, (f + 52), R(3));
    R(28) = R(3) |R(3);
    R(3) = (R(30) + 1484);
    R(4) = (f + 52);
    R(5) = (R(30) + 1324);
    R(6) = (0 + 99);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A0A234u, 0x80169D90u, 0);
    R(3) = (R(30) + 1484);
    GM_CALLV(0x80A0A23Cu, 0x80064BF0u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 88);
    GM_CALLV(0x80A0A248u, 0x8023A200u, 0);
    st32(base, (f + 44), R(3));
    R(27) = R(3) |R(3);
    R(3) = (R(30) + 1748);
    R(4) = (f + 48);
    st32(base, (f + 48), R(28));
    R(5) = (f + 44);
    R(6) = (R(30) + 1324);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x80A0A270u, 0x80166830u, 0);
    st32(base, (f + 84), R(27));
    R(3) = (R(30) + 1748);
    R(4) = (R(30) + 1484);
    R(5) = (f + 84);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80A0A28Cu, 0x80166BD0u, 0);
    R(12) = ld32(base, (R(30) + 1484));
    R(3) = (R(30) + 1484);
    R(4) = (R(30) + 1748);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0A2A4u, ctx->ctr, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(30) + 1748);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A2B4u, 0x80166EF0u, 0);
    { uint32_t ea_ = (R(26) + 684); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1748);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A2C4u, 0x80166F10u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 88);
    GM_CALLV(0x80A0A2D0u, 0x8023A120u, 0);
    st32(base, (f + 36), R(3));
    R(27) = R(3) |R(3);
    R(3) = (R(30) + 1880);
    R(4) = (f + 40);
    st32(base, (f + 40), R(28));
    R(5) = (f + 36);
    R(6) = (R(30) + 1324);
    R(7) = (0 + 0);
    GM_CALLV(0x80A0A2F4u, 0x80167C40u, 0);
    st32(base, (f + 80), R(27));
    R(3) = (R(30) + 1880);
    R(4) = (R(30) + 1484);
    R(5) = (f + 80);
    R(6) = (0 + 1);
    GM_CALLV(0x80A0A30Cu, 0x80167D60u, 0);
    R(27) = (0 + 0x80AD0000u);
    R(3) = (R(30) + 1484);
    { uint32_t ea_ = (R(27) + 692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(30) + 1880);
    GM_CALLV(0x80A0A320u, 0x80169F80u, 0);
    { uint32_t ea_ = (R(26) + 684); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1880);
    GM_CALLV(0x80A0A32Cu, 0x801680E0u, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(30) + 1880);
    GM_CALLV(0x80A0A338u, 0x80168FE0u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 100);
    GM_CALLV(0x80A0A344u, 0x80239E30u, 0);
    st32(base, (f + 32), R(3));
    R(28) = R(3) |R(3);
    R(3) = (R(30) + 1420);
    R(4) = (f + 32);
    R(5) = (R(30) + 1324);
    R(6) = (0 + 551);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A0A368u, 0x80169D90u, 0);
    R(3) = (R(30) + 1420);
    GM_CALLV(0x80A0A370u, 0x80064BF0u, 0);
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 1316);
    GM_CALLV(0x80A0A37Cu, 0x8016A000u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 112);
    GM_CALLV(0x80A0A388u, 0x8023A0B0u, 0);
    st32(base, (f + 24), R(3));
    R(29) = R(3) |R(3);
    R(3) = (R(30) + 1548);
    R(4) = (f + 28);
    st32(base, (f + 28), R(28));
    R(5) = (f + 24);
    R(6) = (R(30) + 1324);
    R(7) = (0 + 0);
    GM_CALLV(0x80A0A3ACu, 0x801650D0u, 0);
    st32(base, (f + 76), R(29));
    R(3) = (R(30) + 1548);
    R(4) = (R(30) + 1420);
    R(5) = (f + 76);
    R(6) = (0 + 0);
    GM_CALLV(0x80A0A3C4u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(27) + 692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 1548);
    GM_CALLV(0x80A0A3D4u, 0x80169F80u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 100);
    GM_CALLV(0x80A0A3E0u, 0x8023A200u, 0);
    st32(base, (R(30) + 1700), R(3));
    R(4) = (f + 20);
    R(5) = (f + 16);
    R(6) = (R(30) + 1324);
    st32(base, (f + 16), R(3));
    R(3) = (R(30) + 1704);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    st32(base, (f + 20), R(28));
    GM_CALLV(0x80A0A408u, 0x80166830u, 0);
    R(0) = ld32(base, (R(30) + 1700));
    R(3) = (R(30) + 1704);
    st32(base, (f + 72), R(0));
    R(4) = (R(30) + 1420);
    R(5) = (f + 72);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80A0A428u, 0x80166BD0u, 0);
    R(12) = ld32(base, (R(30) + 1420));
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 1704);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0A440u, ctx->ctr, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(30) + 1704);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A450u, 0x80166EF0u, 0);
    { uint32_t ea_ = (R(26) + 684); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1704);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A460u, 0x80166F10u, 0);
    R(3) = (R(30) + 1352);
    R(4) = (R(31) + 112);
    GM_CALLV(0x80A0A46Cu, 0x8023A270u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(30) + 1836);
    R(4) = (f + 12);
    st32(base, (f + 12), R(28));
    R(5) = (f + 8);
    R(6) = (R(30) + 1324);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    GM_CALLV(0x80A0A494u, 0x80167420u, 0);
    st32(base, (f + 68), R(31));
    R(3) = (R(30) + 1836);
    R(4) = (R(30) + 1420);
    R(5) = (f + 68);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80A0A4B0u, 0x80167800u, 0);
    { uint32_t ea_ = (R(27) + 692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1420);
    R(4) = (R(30) + 1836);
    GM_CALLV(0x80A0A4C0u, 0x80169F80u, 0);
    R(3) = (R(30) + 1324);
    GM_CALLV(0x80A0A4C8u, 0x800690E0u, 0);
    R(11) = (f + 128);
    R(0) = lr;
}
/* (a model node callback (slot +12 of the small vtable 0x80AEC378): when the node r6's name
   (ResMdl::GetResNode) is "position_root", reads its translation (0x802418B0), raises its y by
   the float +2680 of the owner *(this+4) and writes it back (0x80241BE0)) */
static void glpole_node_cb_0a4f0(GM_CTX) {
    GM_FN(0x80A0A4F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(3) |R(3);
    R(3) = R(6) |R(6);
    GM_CALLV(0x80A0A514u, 0x8023B300u, 0);
    R(0) = ld32(base, (R(3) + 8));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0A528; }
    R(3) = R(3) + R(0);
    goto L_80A0A52C;
L_80A0A528:;
    R(3) = (0 + 0);
L_80A0A52C:;
    R(4) = (0 + 0x80AF0000u);
    R(4) = (R(4) + -16152);
    GM_CALLV(0x80A0A538u, 0x802E1AB4u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A56C; }
    R(3) = R(31) |R(31);
    R(4) = (f + 8);
    GM_CALLV(0x80A0A54Cu, 0x802418B0u, 0);
    R(5) = ld32(base, (R(30) + 4));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(5) + 2680); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A0A56Cu, 0x80241BE0u, 0);
L_80A0A56C:;
    R(0) = lr;
}
/* (for the player at *(r4+4) whose byte +908 is 1 or 2 and who is not in a demo
   (daPlBase_c::isDemo 0x8004DD00): its x +172 is lowered by the float +88 of r3 when that byte
   is 2, by +80 when it is 1) */
static void glpole_push_player_x_0a6b0(GM_CTX) {
    GM_FN(0x80A0A6B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(31) = ld32(base, (R(4) + 4));
    R(0) = ld8(base, (R(31) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_80A0A6E0; }
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A720; }
L_80A0A6E0:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A0A6E8u, 0x8004DD00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A720; }
    R(0) = ld8(base, (R(31) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A710; }
    { uint32_t ea_ = (R(30) + 88); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A0A720;
L_80A0A710:;
    { uint32_t ea_ = (R(30) + 80); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_80A0A720:;
    R(0) = lr;
}
/* (whether the actor r3 is outside the screen horizontally: its centre (getCenterPos) minus the
   screen left (dBgParameter_c::ms_Instance_p +56) below the constant 0x80AD02AC or beyond the
   width +64; 1 or 0) */
static void glpole_offscreen_x_0a7c0(GM_CTX) {
    GM_FN(0x80A0A7C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (f + 8);
    GM_CALLV(0x80A0A7D4u, 0x8006CED0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x80AD0000u);
    R(4) = ld32(base, (R(4) + -25088));
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 684); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 0))) { goto L_80A0A804; }
    { uint32_t ea_ = (R(4) + 64); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A0A80C; }
L_80A0A804:;
    R(3) = (0 + 1);
    goto L_80A0A810;
L_80A0A80C:;
    R(3) = (0 + 0);
L_80A0A810:;
    R(0) = lr;
}
/* (for each actor of base type 2 (fBase_c::searchByBaseType): with flag 0x40 of +288 clears a
   bit of the byte +910 chosen by +908 (1: 0x2, 3: 0x8, 0: 0x1); with flag 0x10 or 0x20 and not
   being eaten (+876 != 2), unless off screen (fn_3_679F0) or +912 is set, it awards points for
   flag-0x10 actors (a countdown from 4: CreateSmallScore and addScore from the tables
   0x80AD02D0/0x80AD02E4, at 0 a 1-up via 0x800B35B0 and incRest / incRestAll with +2708 = 1),
   plays dEnemyMng_c::breakdownSE by count, then calls its vfunc +176 and fBase_c::Delete) */
static void glpole_clear_enemies_0a820(GM_CTX) {
    GM_FN(0x80A0A820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 64);
    R(5) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80AD0000u);
    R(28) = R(3) |R(3);
    R(31) = (0 + 4);
    R(24) = (R(5) + 720);
    R(25) = (R(4) + 740);
    R(30) = (0 + 0);
    R(29) = (0 + 0);
    R(26) = (0 + 1);
    R(27) = (0 + 0x80430000u);
    goto L_80A0A9F8;
L_80A0A860:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0AA10; }
    R(4) = ld32(base, (R(3) + 288));
    R(0) = R(4) & 0x40u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A0A8C0; }
    R(0) = ld8(base, (R(3) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A890; }
    R(0) = ld8(base, (R(3) + 910));
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    st8(base, (R(3) + 910), R(0));
    goto L_80A0A9F8;
L_80A0A890:;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A8A8; }
    R(0) = ld8(base, (R(3) + 910));
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    st8(base, (R(3) + 910), R(0));
    goto L_80A0A9F8;
L_80A0A8A8:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A9F8; }
    R(0) = ld8(base, (R(3) + 910));
    R(0) = R(0) & 0xFEu;
    st8(base, (R(3) + 910), R(0));
    goto L_80A0A9F8;
L_80A0A8C0:;
    R(0) = R(4) & 0x10u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A8D0; }
    R(0) = R(4) & 0x20u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A0A9F8; }
L_80A0A8D0:;
    R(0) = ld8(base, (R(3) + 876));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((CR_BIT(ctx, 2))) { goto L_80A0A9F8; }
    R(3) = R(28) |R(28);
    R(4) = R(29) |R(29);
    GM_CALLV(0x80A0A8E8u, 0x80A0A7C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A9DC; }
    R(0) = ld8(base, (R(29) + 912));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A9DC; }
    R(4) = R(29) |R(29);
    R(3) = (f + 8);
    GM_CALLV(0x80A0A908u, 0x8006CED0u, 0);
    R(0) = ld32(base, (R(29) + 288));
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A9C8; }
    GM_CALLV(0x80A0A918u, 0x8005FEF0u, 0);
    R(0) = (R(3) + -1);
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A0A978; }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A950; }
    R(3) = (f + 8);
    GM_CALLV(0x80A0A938u, 0x800B35B0u, 0);
    R(3) = (0 + 0);
    R(4) = (0 + 1);
    R(5) = (0 + 1);
    GM_CALLV(0x80A0A948u, 0x80060460u, 0);
    st32(base, (R(28) + 2708), R(26));
    goto L_80A0A9BC;
L_80A0A950:;
    R(23) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = (f + 8);
    R(4) = ld32(base, (R(24) + R(23)));
    R(5) = (0 + -1);
    R(6) = (0 + 0);
    GM_CALLV(0x80A0A968u, 0x800B3540u, 0);
    R(3) = ld32(base, (R(25) + R(23)));
    R(4) = (0 + 0);
    GM_CALLV(0x80A0A974u, 0x80060690u, 0);
    goto L_80A0A9BC;
L_80A0A978:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0A998; }
    st32(base, (R(28) + 2708), R(26));
    R(3) = (f + 8);
    GM_CALLV(0x80A0A98Cu, 0x800B35B0u, 0);
    R(3) = (0 + 1);
    GM_CALLV(0x80A0A994u, 0x80060590u, 0);
    goto L_80A0A9BC;
L_80A0A998:;
    R(23) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = (f + 8);
    R(4) = ld32(base, (R(24) + R(23)));
    R(5) = (0 + -1);
    R(6) = (0 + 0);
    GM_CALLV(0x80A0A9B0u, 0x800B3540u, 0);
    R(3) = ld32(base, (R(25) + R(23)));
    R(4) = (0 + -1);
    GM_CALLV(0x80A0A9BCu, 0x80060690u, 0);
L_80A0A9BC:;
    { uint32_t a_ = R(31); R(31) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((!CR_BIT(ctx, 0))) { goto L_80A0A9C8; }
    R(31) = (0 + 0);
L_80A0A9C8:;
    R(3) = ld32(base, (R(27) + -24816));
    R(4) = R(30) |R(30);
    R(5) = (f + 8);
    GM_CALLV(0x80A0A9D8u, 0x800A7C60u, 0);
    R(30) = (R(30) + 1);
L_80A0A9DC:;
    R(12) = ld32(base, (R(29) + 96));
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 176));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0A9F0u, ctx->ctr, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A0A9F8u, 0x80162510u, 0);
L_80A0A9F8:;
    R(4) = R(29) |R(29);
    R(3) = (0 + 2);
    GM_CALLV(0x80A0AA04u, 0x80162DB0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(29) = R(3) |R(3);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_80A0A860; }
L_80A0AA10:;
    R(11) = (f + 64);
    R(0) = lr;
}
/* (for the player r4 (index r5): calls its vfunc +304 with a point from the heights +176 and
   +2692 and constants, an x from +172 and the byte +2724, which returns a second player index;
   fn_3_67E50 (0x80A0AC20) for this player with 0xFFFF; when the call gave an index, its bit is
   set in +2733 if this player's bit was, fn_3_67E50 runs for that controlled player
   (getCtrlPlayer) with the first result, and its bit is set in +2732) */
static void glpole_player_goal_0ae50(GM_CTX) {
    GM_FN(0x80A0AE50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80AD0000u);
    R(6) = (R(6) + 528);
    { uint32_t ea_ = (R(6) + 340); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    R(4) = (f + 8);
    R(28) = R(5) |R(5);
    { uint32_t ea_ = (R(3) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2692); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(6) + 136); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 156); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[3].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(6) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(30) + 96));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(0) = ld32(base, (R(31) + 2724));
    R(12) = ld32(base, (R(12) + 304));
    R(5) = R(0) & 0xFFu;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->ctr = R(12);
    GM_CALLV(0x80A0AEDCu, ctx->ctr, 0);
    R(4) = (0 + 0x10000u);
    R(29) = R(3) |R(3);
    R(0) = (R(4) + -1);
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(5) = R(28) |R(28);
    R(6) = R(0) & 0xFFFFu;
    GM_CALLV(0x80A0AEFCu, 0x80A0AC20u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), -1);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A0AF60; }
    R(3) = (0 + 1);
    R(4) = ld8(base, (R(31) + 2733));
    { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A0AF2C; }
    { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(0) & 0xFFu;
    R(0) = R(4) |R(0);
    st8(base, (R(31) + 2733), R(0));
L_80A0AF2C:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A0AF34u, 0x8005FB90u, 0);
    R(4) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(5) = R(29) & 0xFFu;
    R(6) = R(30) & 0xFFFFu;
    GM_CALLV(0x80A0AF48u, 0x80A0AC20u, 0);
    R(0) = (0 + 1);
    R(3) = ld8(base, (R(31) + 2732));
    { uint32_t s_ = R(29) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(0) & 0xFFu;
    R(0) = R(3) |R(0);
    st8(base, (R(31) + 2732), R(0));
L_80A0AF60:;
    R(0) = lr;
}
/* (whether the player r4 is in the state its vfunc +224 tests: 1 when it says so, or when the
   player is a Yoshi (+908 == 2) whose rider (daYoshi_c::getPlayerRideOn) says so; else 0) */
static void glpole_player_hanging_0b140(GM_CTX) {
    GM_FN(0x80A0B140); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0B168u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B178; }
    R(3) = (0 + 1);
    goto L_80A0B1B8;
L_80A0B178:;
    R(0) = ld8(base, (R(31) + 908));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0B1B4; }
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A0B18Cu, 0x8014E9B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B1B4; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 224));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0B1A4u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B1B4; }
    R(3) = (0 + 1);
    goto L_80A0B1B8;
L_80A0B1B4:;
    R(3) = (0 + 0);
L_80A0B1B8:;
    R(0) = lr;
}
/* (plays the texture SRT +1836 (vfunc +20) and the flag model +1420 (vfunc +28); when the flag
   anmChr +1548's frame equals one of the constants 0x80AD02AC, 0x80AD0368, 0x80AD036C the SRT
   entry 0 is reset to the frame 0x80AD02AC) */
static void glpole_anim_update_0b530(GM_CTX) {
    GM_FN(0x80A0B530); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 528);
    R(30) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 1836));
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    R(3) = (R(3) + 1836);
    GM_CALLV(0x80A0B564u, ctx->ctr, 0);
    R(12) = ld32(base, (R(30) + 1420));
    R(3) = (R(30) + 1420);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0B578u, ctx->ctr, 0);
    R(3) = (R(30) + 1548);
    GM_CALLV(0x80A0B580u, 0x80168080u, 0);
    { uint32_t ea_ = (R(31) + 156); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B5A4; }
    { uint32_t ea_ = (R(31) + 344); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B5A4; }
    { uint32_t ea_ = (R(31) + 348); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80A0B5B4; }
L_80A0B5A4:;
    { uint32_t ea_ = (R(31) + 156); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 1836);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0B5B4u, 0x80167B20u, 0);
L_80A0B5B4:;
    R(0) = lr;
}
/* (the begin of daEnGlpole_c::StateID_Check: empty) */
static void glpole_state_check_begin_0b5d0(GM_CTX) {

}
/* (the end of daEnGlpole_c::StateID_Check: empty) */
static void glpole_state_check_end_0b5e0(GM_CTX) {

}
/* (the execute of daEnGlpole_c::StateID_Check: fn_3_68400 (0x80A0B1D0), then the animation
   update fn_3_68760) */
static void glpole_state_check_exec_0b5f0(GM_CTX) {
    GM_FN(0x80A0B5F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A0B608u, 0x80A0B1D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A0B610u, 0x80A0B530u, 0);
    R(0) = lr;
}
/* (the begin of daEnGlpole_c::StateID_Flagdown: +2704 = the flag height +2020, the bytes +3018
   and +3019 of dStageActorMgr_c::instance and the word +348 of dEnemyMng_c::m_instance = 1;
   0x800CE8C0 on dMultiMng_c::mspInstance when +2708 is set; 0x80159D20 (dGameDisplay_c
   rest-coin animation setup) on the object *0x8042A328 when there is one) */
static void glpole_state_flagdown_begin_0b6a0(GM_CTX) {
    GM_FN(0x80A0B6A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80430000u);
    R(4) = (0 + 0x80430000u);
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(3) + 2020); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 2704); stfs(base, ea_, ctx->f[0].d); }
    R(5) = ld32(base, (R(6) + -25272));
    st8(base, (R(5) + 3018), R(0));
    R(5) = ld32(base, (R(6) + -25272));
    st8(base, (R(5) + 3019), R(0));
    R(4) = ld32(base, (R(4) + -24816));
    st32(base, (R(4) + 348), R(0));
    R(0) = ld32(base, (R(3) + 2708));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B6F0; }
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -24656));
    GM_CALLV(0x80A0B6F0u, 0x800CE8C0u, 0);
L_80A0B6F0:;
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -23768));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B704; }
    GM_CALLV(0x80A0B704u, 0x80159D20u, 0);
L_80A0B704:;
    R(0) = lr;
}
/* (the end of daEnGlpole_c::StateID_Flagdown: empty) */
static void glpole_state_flagdown_end_0b720(GM_CTX) {

}
/* (the execute of daEnGlpole_c::StateID_Flagdown: the animation update; once bit 0x1 of
   daPyDemoMng_c::mspInstance's +16 is set: 0x801953A0(SndAudioMgr::sInstance, 176, 1), the flag
   offset +2680 lowered by a constant, +2700 = (+2704 - +2020) times the table 0x80AD0380[+2716
   - 1]; at the bottom constant +2680 is clamped, bit 0x2 of the demo manager's +16 set and the
   state changed (vfunc +212) to StateID_Wait 0x80B15570) */
static void glpole_state_flagdown_exec_0b730(GM_CTX) {
    GM_FN(0x80A0B730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = (0 + 0x80AD0000u);
    R(30) = (R(30) + 528);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80A0B758u, 0x80A0B530u, 0);
    R(31) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(31) + -25452));
    R(0) = ld32(base, (R(3) + 16));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A0B7F8; }
    R(3) = (0 + 0x80430000u);
    R(4) = (0 + 176);
    R(3) = ld32(base, (R(3) + -23416));
    R(5) = (0 + 1);
    GM_CALLV(0x80A0B780u, 0x801953A0u, 0);
    R(4) = ld32(base, (R(29) + 2716));
    R(3) = (R(30) + 368);
    { uint32_t ea_ = (R(29) + 2680); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 384); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = (R(4) + -1);
    { uint32_t ea_ = (R(29) + 2704); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 2020); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 388); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 2680); stfs(base, ea_, ctx->f[3].d); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 2700); stfs(base, ea_, ctx->f[1].d); }
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A0B7F8; }
    { uint32_t ea_ = (R(29) + 2680); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (0 + 0x80B10000u);
    R(3) = R(29) |R(29);
    R(5) = ld32(base, (R(31) + -25452));
    R(4) = (R(4) + 21872);
    R(0) = ld32(base, (R(5) + 16));
    R(0) = R(0) | 0x2u;
    st32(base, (R(5) + 16), R(0));
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A0B7F8u, ctx->ctr, 0);
L_80A0B7F8:;
    R(0) = lr;
}
/* (the begin of daEnGlpole_c::StateID_Wait: empty) */
static void glpole_state_wait_begin_0b820(GM_CTX) {

}
/* (the execute of daEnGlpole_c::StateID_Wait: the animation update fn_3_68760, a tail call) */
static void glpole_state_wait_exec_0b840(GM_CTX) {
    GM_TAIL(0x80A0B530u, 0); return;
}
/* (the destructor of daEnGlpole_c: the ActivePhysics +2420 and +2256, the dBg_ctr_c +2028, the
   m3d::fanm_c +1880, the anmTexSrt_c +1836, the three anmTexPat_c +1792/+1748/+1704, the banm_c
   +1660, the two fanm_c at +1548 (0x809A3040) and three mdl_c at +1356 (array destruction), the
   dHeapAllocator_c +1324, then dEn_c's destructor; freed from the game heap when r4 > 0;
   returns this) */
static void glpole_dtor_0b850(GM_CTX) {
    GM_FN(0x80A0B850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A0B940; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 2420);
    GM_CALLV(0x80A0B880u, 0x8008C260u, 0);
    R(3) = (R(30) + 2256);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B88Cu, 0x8008C260u, 0);
    R(3) = (R(30) + 2028);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B898u, 0x8007F810u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x758u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A0B8A8; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A0B8A8u, 0x80168D80u, 0);
L_80A0B8A8:;
    R(3) = (R(30) + 1836);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B8B4u, 0x801676A0u, 0);
    R(3) = (R(30) + 1792);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B8C0u, 0x80166A70u, 0);
    R(3) = (R(30) + 1748);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B8CCu, 0x80166A70u, 0);
    R(3) = (R(30) + 1704);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B8D8u, 0x80166A70u, 0);
    { uint32_t a_ = R(30); R(3) = a_ + 0x67Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A0B8E8; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A0B8E8u, 0x80167EC0u, 0);
L_80A0B8E8:;
    R(4) = (0 + 0x809A0000u);
    R(3) = (R(30) + 1548);
    R(4) = (R(4) + 12352);
    R(5) = (0 + 56);
    R(6) = (0 + 2);
    GM_CALLV(0x80A0B900u, 0x802DCA98u, 0);
    R(4) = (0 + 0x80170000u);
    R(3) = (R(30) + 1356);
    R(4) = (R(4) + -25312);
    R(5) = (0 + 64);
    R(6) = (0 + 3);
    GM_CALLV(0x80A0B918u, 0x802DCA98u, 0);
    R(3) = (R(30) + 1324);
    R(4) = (0 + -1);
    GM_CALLV(0x80A0B924u, 0x80069060u, 0);
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80A0B930u, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80A0B940; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A0B940u, 0x80162920u, 0);
L_80A0B940:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the static initialiser of daEnGlpole_c's states Check, Jump, Flagdown, Wait: sFStateID_c
   (vtable 0x80AEC4F4) at 0x80B154B0 + 64*k, each registered for destruction with 0x80A0BCF0) */
static void glpole_sinit_0b980(GM_CTX) {
    GM_FN(0x80A0B980); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 192);
    R(28) = (0 + 0x80AF0000u);
    R(27) = (0 + 0x80B10000u);
    R(28) = (R(28) + -16272);
    R(29) = (0 + 0x80AD0000u);
    R(3) = (R(28) + 896);
    R(26) = ld32(base, (R(28) + 896));
    R(6) = (R(28) + 908);
    R(5) = (R(28) + 920);
    R(12) = ld32(base, (R(3) + 4));
    R(27) = (R(27) + 21664);
    R(11) = ld32(base, (R(3) + 8));
    R(29) = (R(29) + 528);
    R(10) = ld32(base, (R(28) + 908));
    R(4) = (R(28) + 1040);
    R(9) = ld32(base, (R(6) + 4));
    R(3) = (R(27) + 16);
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 920));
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
    GM_CALLV(0x80A0BA0Cu, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(27) + 16);
    R(26) = ld32(base, (f + 156));
    R(30) = (R(30) + -15116);
    R(12) = ld32(base, (f + 160));
    R(31) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 164));
    R(4) = (R(31) + -17168);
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
    GM_CALLV(0x80A0BA74u, 0x809A2E40u, 0);
    R(3) = (R(28) + 932);
    R(6) = (R(28) + 944);
    R(5) = (R(28) + 956);
    R(26) = ld32(base, (R(28) + 932));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1068);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 80);
    R(10) = ld32(base, (R(28) + 944));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 956));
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
    GM_CALLV(0x80A0BAD4u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 80);
    R(26) = ld32(base, (f + 120));
    R(12) = ld32(base, (f + 124));
    R(4) = (R(31) + -17168);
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
    GM_CALLV(0x80A0BB30u, 0x809A2E40u, 0);
    R(3) = (R(28) + 968);
    R(6) = (R(28) + 980);
    R(5) = (R(28) + 992);
    R(26) = ld32(base, (R(28) + 968));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1096);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 144);
    R(10) = ld32(base, (R(28) + 980));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 992));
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
    GM_CALLV(0x80A0BB90u, 0x8015F7C0u, 0);
    R(3) = (R(27) + 144);
    R(26) = ld32(base, (f + 84));
    R(12) = ld32(base, (f + 88));
    R(4) = (R(31) + -17168);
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
    GM_CALLV(0x80A0BBECu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1004);
    R(6) = (R(28) + 1016);
    R(5) = (R(28) + 1028);
    R(26) = ld32(base, (R(28) + 1004));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1128);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(27) + 208);
    R(10) = ld32(base, (R(28) + 1016));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1028));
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
    GM_CALLV(0x80A0BC4Cu, 0x8015F7C0u, 0);
    R(3) = (R(27) + 208);
    R(28) = ld32(base, (f + 48));
    R(12) = ld32(base, (f + 52));
    R(7) = R(26) |R(26);
    R(11) = ld32(base, (f + 56));
    R(4) = (R(31) + -17168);
    R(10) = ld32(base, (f + 36));
    R(5) = (R(27) + 192);
    R(9) = ld32(base, (f + 40));
    R(8) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 28));
    R(0) = ld32(base, (f + 32));
    st32(base, (R(27) + 208), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A0BCA8u, 0x809A2E40u, 0);
    { uint32_t ea_ = (R(29) + 392); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(27) + 256);
    { uint32_t ea_ = (R(29) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(11) = (f + 192);
    { uint32_t ea_ = (R(29) + 156); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(27) + 256); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 4); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 12); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}
/* (the static initialiser of daEnGokubutoBigPileUnder_c's states GoMove (0x80B155CC, base
   fn_3_6A270 = the state 0x80353BE4) and RetMove (0x80B1560C, base fn_3_6A260 = the state
   0x80353C64): sFStateVirtualID_c (vtable 0x80AEC8F0), registered for destruction with
   0x80A0CFD0) */
static void gokubutobigpileunder_sinit_0cd90(GM_CTX) {
    GM_FN(0x80A0CD90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -15064);
    R(5) = (R(29) + 808);
    R(11) = ld32(base, (R(29) + 808));
    R(4) = (R(29) + 820);
    R(3) = (R(29) + 832);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + 21952);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 880);
    R(8) = ld32(base, (R(29) + 820));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 832));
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
    GM_CALLV(0x80A0CE10u, 0x80A0D040u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80A0CE20u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -14096);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A10000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -12336);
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
    GM_CALLV(0x80A0CE8Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 844);
    R(4) = (R(29) + 856);
    R(3) = (R(29) + 868);
    R(11) = ld32(base, (R(29) + 844));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 924);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 856));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 868));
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
    GM_CALLV(0x80A0CEE8u, 0x80A0D030u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80A0CEF8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -12336);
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
    GM_CALLV(0x80A0CF58u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (returns the main executable's state 0x80353C64: the base state of
   daEnGokubutoBigPileUnder_c::StateID_RetMove) */
static void ret_state_80353c64_0d030(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 15460);
}
/* (returns the main executable's state 0x80353BE4: the base state of
   daEnGokubutoBigPileUnder_c::StateID_GoMove) */
static void ret_state_80353be4_0d040(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 15332);
}
/* (the static initialiser of daEnGokubutoBigPileUpper_c's states GoMove (0x80B1564C, base
   fn_3_6B680 = the state 0x80353BE4) and RetMove (0x80B1568C, base fn_3_6B670 = the state
   0x80353C64): sFStateVirtualID_c (vtable 0x80AECD20), registered for destruction with
   0x80A0E3E0) */
static void gokubutobigpileupper_sinit_0e1a0(GM_CTX) {
    GM_FN(0x80A0E1A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -13992);
    R(5) = (R(29) + 808);
    R(11) = ld32(base, (R(29) + 808));
    R(4) = (R(29) + 820);
    R(3) = (R(29) + 832);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + 22080);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 880);
    R(8) = ld32(base, (R(29) + 820));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 832));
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
    GM_CALLV(0x80A0E220u, 0x80A0E450u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80A0E230u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -13024);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A10000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -7200);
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
    GM_CALLV(0x80A0E29Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 844);
    R(4) = (R(29) + 856);
    R(3) = (R(29) + 868);
    R(11) = ld32(base, (R(29) + 844));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 924);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 856));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 868));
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
    GM_CALLV(0x80A0E2F8u, 0x80A0E440u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80A0E308u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -7200);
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
    GM_CALLV(0x80A0E368u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (returns the main executable's state 0x80353C64: the base state of
   daEnGokubutoBigPileUpper_c::StateID_RetMove) */
static void ret_state_80353c64_0e440(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 15460);
}
/* (returns the main executable's state 0x80353BE4: the base state of
   daEnGokubutoBigPileUpper_c::StateID_GoMove) */
static void ret_state_80353be4_0e450(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 15332);
}
/* (the static initialiser of daEnGreenCoin_c's states Wait (0x80B156D0) and Move (0x80B15710):
   sFStateID_c (vtable 0x80AED110), each registered for destruction with 0x80A0F3A0) */
static void greencoin_sinit_0f1e0(GM_CTX) {
    GM_FN(0x80A0F1E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -12920);
    R(3) = (R(29) + 768);
    R(27) = ld32(base, (R(29) + 768));
    R(6) = (R(29) + 780);
    R(5) = (R(29) + 792);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 22208);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 840);
    R(10) = ld32(base, (R(29) + 780));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 792));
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
    GM_CALLV(0x80A0F264u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 68));
    R(30) = (R(30) + -12016);
    R(12) = ld32(base, (f + 72));
    R(31) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 76));
    R(4) = (R(31) + -3168);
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
    GM_CALLV(0x80A0F2CCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 804);
    R(6) = (R(29) + 816);
    R(5) = (R(29) + 828);
    R(27) = ld32(base, (R(29) + 804));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 872);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 816));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 828));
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
    GM_CALLV(0x80A0F32Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -3168);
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
    GM_CALLV(0x80A0F388u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (the static initialiser of daEnGuraRock_c's states Wait, Fall, Still: sFStateID_c (vtable
   0x80AED33C) at 0x80B15770 + 64*k, each registered for destruction with 0x80A100E0) */
static void gurarock_sinit_0fe60(GM_CTX) {
    GM_FN(0x80A0FE60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -11960);
    R(3) = (R(29) + 296);
    R(27) = ld32(base, (R(29) + 296));
    R(6) = (R(29) + 308);
    R(5) = (R(29) + 320);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 22368);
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
    GM_CALLV(0x80A0FEE4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + -11460);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 224);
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
    GM_CALLV(0x80A0FF4Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 332);
    R(6) = (R(29) + 344);
    R(5) = (R(29) + 356);
    R(27) = ld32(base, (R(29) + 332));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 436);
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
    GM_CALLV(0x80A0FFACu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 224);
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
    GM_CALLV(0x80A10008u, 0x809A2E40u, 0);
    R(3) = (R(29) + 368);
    R(6) = (R(29) + 380);
    R(5) = (R(29) + 392);
    R(27) = ld32(base, (R(29) + 368));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 468);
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
    GM_CALLV(0x80A10068u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 224);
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
    GM_CALLV(0x80A100C4u, 0x809A2E40u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}
/* (the static initialiser of daEnGuraYuka_c::StateID_Wait at 0x80B15830: an sFStateID_c (vtable
   0x80AED4EC) registered for destruction with 0x80A11030) */
static void gurayuka_sinit_10f20(GM_CTX) {
    GM_FN(0x80A10F20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -11408);
    R(3) = (R(7) + 312);
    R(6) = (R(7) + 324);
    R(5) = (R(7) + 336);
    R(4) = (R(7) + 348);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 312));
    R(10) = ld32(base, (R(7) + 324));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 22576);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 336));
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
    GM_CALLV(0x80A10FA4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 22576);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -11028);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 4144);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 22560);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 22576), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A11010u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnGuru_c::StateID_Roll at 0x80B15888: an sFStateID_c (vtable
   0x80AED828) registered for destruction with 0x80A119F0) */
static void guru_sinit_118e0(GM_CTX) {
    GM_FN(0x80A118E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -10976);
    R(3) = (R(7) + 712);
    R(6) = (R(7) + 724);
    R(5) = (R(7) + 736);
    R(4) = (R(7) + 748);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 712));
    R(10) = ld32(base, (R(7) + 724));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 22664);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 736));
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
    GM_CALLV(0x80A11964u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 22664);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -10200);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 6640);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 22648);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 22664), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A119D0u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnHammerBros_c's states JumpSt (0x80B158C4, base fn_3_70120 =
   the state 0x80352C34) and AirAttack (0x80B15904, base fn_3_70110 = the state 0x80352CF4):
   sFStateVirtualID_c (vtable 0x80AEDC68), registered for destruction with 0x80A12E80) */
static void hammerbros_sinit_12c40(GM_CTX) {
    GM_FN(0x80A12C40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -10144);
    R(5) = (R(29) + 888);
    R(11) = ld32(base, (R(29) + 888));
    R(4) = (R(29) + 900);
    R(3) = (R(29) + 912);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + 22712);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 960);
    R(8) = ld32(base, (R(29) + 900));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 912));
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
    GM_CALLV(0x80A12CC0u, 0x80A12EF0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80A12CD0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -9112);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A10000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 11904);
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
    GM_CALLV(0x80A12D3Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 924);
    R(4) = (R(29) + 936);
    R(3) = (R(29) + 948);
    R(11) = ld32(base, (R(29) + 924));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 996);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 936));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 948));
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
    GM_CALLV(0x80A12D98u, 0x80A12EE0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80A12DA8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 11904);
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
    GM_CALLV(0x80A12E08u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (returns the main executable's state 0x80352CF4: the base state of
   daEnHammerBros_c::StateID_AirAttack) */
static void ret_state_80352cf4_12ee0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 11508);
}
/* (returns the main executable's state 0x80352C34: the base state of
   daEnHammerBros_c::StateID_JumpSt) */
static void ret_state_80352c34_12ef0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 11316);
}
/* (the static initialiser of daEnHanachan_c's states: Walk, Angry, Dush, Down, Recover as
   sFStateID_c (vtable 0x80AEE15C) at 0x80B15948 + 64*k (destructor 0x80A15B90), then DieFall at
   0x80B15A84 as an sFStateVirtualID_c (vtable 0x80AEE128, destructor 0x80A15BF0) over the base
   fn_3_72E80() = dEn_c::StateID_DieFall) */
static void hanachan_sinit_156c0(GM_CTX) {
    GM_FN(0x80A156C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 256);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -9008);
    R(3) = (R(29) + 704);
    R(27) = ld32(base, (R(29) + 704));
    R(6) = (R(29) + 716);
    R(5) = (R(29) + 728);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 22840);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 920);
    R(10) = ld32(base, (R(29) + 716));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 728));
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
    GM_CALLV(0x80A15744u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 212));
    R(30) = (R(30) + -7844);
    R(12) = ld32(base, (f + 216));
    R(31) = (0 + 0x80A10000u);
    R(11) = ld32(base, (f + 220));
    R(4) = (R(31) + 23440);
    R(10) = ld32(base, (f + 200));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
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
    GM_CALLV(0x80A157ACu, 0x809A2E40u, 0);
    R(3) = (R(29) + 740);
    R(6) = (R(29) + 752);
    R(5) = (R(29) + 764);
    R(27) = ld32(base, (R(29) + 740));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 952);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 752));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 764));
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
    GM_CALLV(0x80A1580Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 23440);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A15868u, 0x809A2E40u, 0);
    R(3) = (R(29) + 776);
    R(6) = (R(29) + 788);
    R(5) = (R(29) + 800);
    R(27) = ld32(base, (R(29) + 776));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 984);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 788));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 800));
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
    GM_CALLV(0x80A158C8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 23440);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A15924u, 0x809A2E40u, 0);
    R(3) = (R(29) + 812);
    R(6) = (R(29) + 824);
    R(5) = (R(29) + 836);
    R(27) = ld32(base, (R(29) + 812));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1016);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 824));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 836));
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
    GM_CALLV(0x80A15984u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 23440);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A159E0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 848);
    R(6) = (R(29) + 860);
    R(5) = (R(29) + 872);
    R(27) = ld32(base, (R(29) + 848));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1048);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 860));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 872));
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
    GM_CALLV(0x80A15A40u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 23440);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A15A9Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 884);
    R(4) = (R(29) + 896);
    R(3) = (R(29) + 908);
    R(11) = ld32(base, (R(29) + 884));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1080);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 896));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 908));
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
    GM_CALLV(0x80A15AF8u, 0x80A15C50u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 332);
    GM_CALLV(0x80A15B08u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 332);
    R(30) = ld32(base, (f + 32));
    R(29) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + -7896);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A10000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + 23536);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(28) + 320);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(29));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 332), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x80A15B74u, 0x809A2E40u, 0);
    R(11) = (f + 256);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnHanachan_c::StateID_DieFall) */
static void ret_dien_diefall_15c50(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the static initialiser of daEnHimanBros_c's states: Attack, AttackEd, Jump_St, JumpAttack,
   JumpAttack_Ed, Quake, Quake_Ed, Walk, Turn as sFStateID_c (vtable 0x80AEEB34) at 0x80B15AC8 +
   64*k (destructor 0x80A18D70), then DieFumi (0x80B15D04, base fn_3_76070 =
   dEn_c::StateID_DieFumi) and DieFall (0x80B15D44, base fn_3_76060 = dEn_c::StateID_DieFall) as
   sFStateVirtualID_c (vtable 0x80AEEB00, destructor 0x80A18DD0)) */
static void himanbros_sinit_184e0(GM_CTX) {
    GM_FN(0x80A184E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 432);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -7096);
    R(3) = (R(29) + 936);
    R(26) = ld32(base, (R(29) + 936));
    R(6) = (R(29) + 948);
    R(5) = (R(29) + 960);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 23224);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1336);
    R(10) = ld32(base, (R(29) + 948));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 960));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 368), R(26));
    st32(base, (f + 372), R(12));
    st32(base, (f + 376), R(11));
    st32(base, (f + 380), R(10));
    st32(base, (f + 384), R(9));
    st32(base, (f + 388), R(8));
    st32(base, (f + 392), R(7));
    st32(base, (f + 396), R(6));
    st32(base, (f + 400), R(0));
    GM_CALLV(0x80A18564u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 392));
    R(31) = (R(31) + -5324);
    R(12) = ld32(base, (f + 396));
    R(30) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 400));
    R(4) = (R(30) + -29328);
    R(10) = ld32(base, (f + 380));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A185CCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 972);
    R(6) = (R(29) + 984);
    R(5) = (R(29) + 996);
    R(26) = ld32(base, (R(29) + 972));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1368);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 984));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 996));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 332), R(26));
    st32(base, (f + 336), R(12));
    st32(base, (f + 340), R(11));
    st32(base, (f + 344), R(10));
    st32(base, (f + 348), R(9));
    st32(base, (f + 352), R(8));
    st32(base, (f + 356), R(7));
    st32(base, (f + 360), R(6));
    st32(base, (f + 364), R(0));
    GM_CALLV(0x80A1862Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18688u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1008);
    R(6) = (R(29) + 1020);
    R(5) = (R(29) + 1032);
    R(26) = ld32(base, (R(29) + 1008));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1404);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 1020));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1032));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 296), R(26));
    st32(base, (f + 300), R(12));
    st32(base, (f + 304), R(11));
    st32(base, (f + 308), R(10));
    st32(base, (f + 312), R(9));
    st32(base, (f + 316), R(8));
    st32(base, (f + 320), R(7));
    st32(base, (f + 324), R(6));
    st32(base, (f + 328), R(0));
    GM_CALLV(0x80A186E8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18744u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1044);
    R(6) = (R(29) + 1056);
    R(5) = (R(29) + 1068);
    R(26) = ld32(base, (R(29) + 1044));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1440);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 1056));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1068));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 260), R(26));
    st32(base, (f + 264), R(12));
    st32(base, (f + 268), R(11));
    st32(base, (f + 272), R(10));
    st32(base, (f + 276), R(9));
    st32(base, (f + 280), R(8));
    st32(base, (f + 284), R(7));
    st32(base, (f + 288), R(6));
    st32(base, (f + 292), R(0));
    GM_CALLV(0x80A187A4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(26) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(28) + 208), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18800u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1080);
    R(6) = (R(29) + 1092);
    R(5) = (R(29) + 1104);
    R(26) = ld32(base, (R(29) + 1080));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1476);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 1092));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1104));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 224), R(26));
    st32(base, (f + 228), R(12));
    st32(base, (f + 232), R(11));
    st32(base, (f + 236), R(10));
    st32(base, (f + 240), R(9));
    st32(base, (f + 244), R(8));
    st32(base, (f + 248), R(7));
    st32(base, (f + 252), R(6));
    st32(base, (f + 256), R(0));
    GM_CALLV(0x80A18860u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(26) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(28) + 272), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A188BCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1116);
    R(6) = (R(29) + 1128);
    R(5) = (R(29) + 1140);
    R(26) = ld32(base, (R(29) + 1116));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1516);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 1128));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1140));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 188), R(26));
    st32(base, (f + 192), R(12));
    st32(base, (f + 196), R(11));
    st32(base, (f + 200), R(10));
    st32(base, (f + 204), R(9));
    st32(base, (f + 208), R(8));
    st32(base, (f + 212), R(7));
    st32(base, (f + 216), R(6));
    st32(base, (f + 220), R(0));
    GM_CALLV(0x80A1891Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(26) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(28) + 336), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18978u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1152);
    R(6) = (R(29) + 1164);
    R(5) = (R(29) + 1176);
    R(26) = ld32(base, (R(29) + 1152));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1548);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 1164));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1176));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A189D8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(26) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 400), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18A34u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1188);
    R(6) = (R(29) + 1200);
    R(5) = (R(29) + 1212);
    R(26) = ld32(base, (R(29) + 1188));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1584);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 464);
    R(10) = ld32(base, (R(29) + 1200));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1212));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A18A94u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 464);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 448);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 464), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18AF0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1224);
    R(6) = (R(29) + 1236);
    R(5) = (R(29) + 1248);
    R(26) = ld32(base, (R(29) + 1224));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1616);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 528);
    R(10) = ld32(base, (R(29) + 1236));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1248));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A18B50u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 528);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -29328);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 512);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 528), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A18BACu, 0x809A2E40u, 0);
    R(5) = (R(29) + 1260);
    R(4) = (R(29) + 1272);
    R(3) = (R(29) + 1284);
    R(11) = ld32(base, (R(29) + 1260));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1648);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1272));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1284));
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
    GM_CALLV(0x80A18C08u, 0x80A18E40u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 588);
    GM_CALLV(0x80A18C18u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 588);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + -5376);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A20000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -29232);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 576);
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
    st32(base, (R(28) + 588), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80A18C84u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1296);
    R(4) = (R(29) + 1308);
    R(3) = (R(29) + 1320);
    R(11) = ld32(base, (R(29) + 1296));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1684);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1308));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1320));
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
    GM_CALLV(0x80A18CE0u, 0x80A18E30u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 652);
    GM_CALLV(0x80A18CF0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 652);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -29232);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 640);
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
    st32(base, (R(28) + 652), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80A18D50u, 0x809A2E40u, 0);
    R(11) = (f + 432);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnHimanBros_c::StateID_DieFall) */
static void ret_dien_diefall_18e30(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of
   daEnHimanBros_c::StateID_DieFumi) */
static void ret_dien_diefumi_18e40(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (the static initialiser of daEnHnswich_c's states Wait, PushReserve, PushOn, DelWait,
   PushWait, MvOff, TimerDel, Del: sFStateID_c (vtable 0x80AEF2DC) at 0x80B15D88 + 64*k, each
   registered for destruction with 0x80A1BFC0) */
static void hnswich_sinit_1b990(GM_CTX) {
    GM_FN(0x80A1B990); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + -5272);
    R(3) = (R(29) + 1368);
    R(27) = ld32(base, (R(29) + 1368));
    R(6) = (R(29) + 1380);
    R(5) = (R(29) + 1392);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 23928);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1656);
    R(10) = ld32(base, (R(29) + 1380));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1392));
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
    GM_CALLV(0x80A1BA14u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 284));
    R(30) = (R(30) + -3364);
    R(12) = ld32(base, (f + 288));
    R(31) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(31) + -16448);
    R(10) = ld32(base, (f + 272));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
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
    GM_CALLV(0x80A1BA7Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1404);
    R(6) = (R(29) + 1416);
    R(5) = (R(29) + 1428);
    R(27) = ld32(base, (R(29) + 1404));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1684);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1416));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1428));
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
    GM_CALLV(0x80A1BADCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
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
    GM_CALLV(0x80A1BB38u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1440);
    R(6) = (R(29) + 1452);
    R(5) = (R(29) + 1464);
    R(27) = ld32(base, (R(29) + 1440));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1720);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 1452));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1464));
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
    GM_CALLV(0x80A1BB98u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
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
    GM_CALLV(0x80A1BBF4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1476);
    R(6) = (R(29) + 1488);
    R(5) = (R(29) + 1500);
    R(27) = ld32(base, (R(29) + 1476));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1752);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 1488));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1500));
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
    GM_CALLV(0x80A1BC54u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A1BCB0u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1512);
    R(6) = (R(29) + 1524);
    R(5) = (R(29) + 1536);
    R(27) = ld32(base, (R(29) + 1512));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1784);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 1524));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1536));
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
    GM_CALLV(0x80A1BD10u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A1BD6Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1548);
    R(6) = (R(29) + 1560);
    R(5) = (R(29) + 1572);
    R(27) = ld32(base, (R(29) + 1548));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1816);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 1560));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1572));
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
    GM_CALLV(0x80A1BDCCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A1BE28u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1584);
    R(6) = (R(29) + 1596);
    R(5) = (R(29) + 1608);
    R(27) = ld32(base, (R(29) + 1584));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1848);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 400);
    R(10) = ld32(base, (R(29) + 1596));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1608));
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
    GM_CALLV(0x80A1BE88u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 400);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -16448);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 384);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A1BEE4u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1620);
    R(6) = (R(29) + 1632);
    R(5) = (R(29) + 1644);
    R(27) = ld32(base, (R(29) + 1620));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1880);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 464);
    R(10) = ld32(base, (R(29) + 1632));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1644));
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
    GM_CALLV(0x80A1BF44u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 464);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -16448);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(28) + 448);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(28) + 464), R(30));
    st32(base, (R(3) + 12), R(29));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A1BFA0u, 0x809A2E40u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}
/* (the static initialiser of daEnIbaramushi_c's states: Wait (0x80B15F88) and Walk (0x80B15FC8)
   as sFStateID_c (vtable 0x80AEF9F8, destructor 0x80A1FC50), DieFumi (0x80B16004, base
   fn_3_7CF50 = dEn_c::StateID_DieFumi) as an sFStateVirtualID_c (vtable 0x80AEF9C4, destructor
   0x80A1FCB0), DieFumiFall (0x80B16048) as an sFStateID_c, and DieFall (0x80B16084, base
   fn_3_7CF40 = dEn_c::StateID_DieFall) as an sFStateVirtualID_c) */
static void ibaramushi_sinit_1f830(GM_CTX) {
    GM_FN(0x80A1F830); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 224);
    R(27) = (0 + 0x80AF0000u);
    R(26) = (0 + 0x80B10000u);
    R(27) = (R(27) + -3312);
    R(3) = (R(27) + 1360);
    R(24) = ld32(base, (R(27) + 1360));
    R(6) = (R(27) + 1372);
    R(5) = (R(27) + 1384);
    R(12) = ld32(base, (R(3) + 4));
    R(26) = (R(26) + 24440);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(27) + 1540);
    R(10) = ld32(base, (R(27) + 1372));
    R(3) = (R(26) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 1384));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(24));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A1F8B4u, 0x8015F7C0u, 0);
    R(28) = (0 + 0x80AF0000u);
    R(3) = (R(26) + 16);
    R(24) = ld32(base, (f + 176));
    R(28) = (R(28) + -1544);
    R(12) = ld32(base, (f + 180));
    R(29) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 184));
    R(4) = (R(29) + -944);
    R(10) = ld32(base, (f + 164));
    R(5) = (R(26) + 0);
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(26) + 16), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A1F91Cu, 0x809A2E40u, 0);
    R(3) = (R(27) + 1396);
    R(6) = (R(27) + 1408);
    R(5) = (R(27) + 1420);
    R(24) = ld32(base, (R(27) + 1396));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 1572);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 80);
    R(10) = ld32(base, (R(27) + 1408));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 1420));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(24));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A1F97Cu, 0x8015F7C0u, 0);
    R(3) = (R(26) + 80);
    R(24) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(29) + -944);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(26) + 64);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(26) + 80), R(28));
    st32(base, (R(3) + 12), R(24));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A1F9D8u, 0x809A2E40u, 0);
    R(5) = (R(27) + 1432);
    R(4) = (R(27) + 1444);
    R(3) = (R(27) + 1456);
    R(11) = ld32(base, (R(27) + 1432));
    R(10) = ld32(base, (R(5) + 4));
    R(30) = (R(27) + 1604);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 1444));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 1456));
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
    GM_CALLV(0x80A1FA34u, 0x80A1FD20u, 0);
    R(24) = R(3) |R(3);
    R(4) = R(30) |R(30);
    R(3) = (R(26) + 140);
    GM_CALLV(0x80A1FA44u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 140);
    R(25) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 112));
    R(30) = (R(30) + -1596);
    R(10) = ld32(base, (f + 92));
    R(31) = (0 + 0x80A20000u);
    R(9) = ld32(base, (f + 96));
    R(4) = (R(31) + -848);
    R(8) = ld32(base, (f + 100));
    R(5) = (R(26) + 128);
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(26) + 140), R(30));
    st32(base, (R(3) + 48), R(24));
    GM_CALLV(0x80A1FAB0u, 0x809A2E40u, 0);
    R(3) = (R(27) + 1468);
    R(6) = (R(27) + 1480);
    R(5) = (R(27) + 1492);
    R(25) = ld32(base, (R(27) + 1468));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(27) + 1640);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(26) + 208);
    R(10) = ld32(base, (R(27) + 1480));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(27) + 1492));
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
    GM_CALLV(0x80A1FB10u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 208);
    R(25) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(29) + -944);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(26) + 192);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(26) + 208), R(28));
    st32(base, (R(3) + 12), R(25));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A1FB6Cu, 0x809A2E40u, 0);
    R(5) = (R(27) + 1504);
    R(4) = (R(27) + 1516);
    R(3) = (R(27) + 1528);
    R(11) = ld32(base, (R(27) + 1504));
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(27) + 1680);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(27) + 1516));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(27) + 1528));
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
    GM_CALLV(0x80A1FBC8u, 0x80A1FD10u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(28) |R(28);
    R(3) = (R(26) + 268);
    GM_CALLV(0x80A1FBD8u, 0x8015F7C0u, 0);
    R(3) = (R(26) + 268);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -848);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(26) + 256);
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
    st32(base, (R(26) + 268), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80A1FC38u, 0x809A2E40u, 0);
    R(11) = (f + 224);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnIbaramushi_c::StateID_DieFall) */
static void ret_dien_diefall_1fd10(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of
   daEnIbaramushi_c::StateID_DieFumi) */
static void ret_dien_diefumi_1fd20(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (the static initialiser of daEnIceBros_c::StateID_JumpAttack at 0x80B160D8: an sFStateID_c
   (vtable 0x80AEFDE0) registered for destruction with 0x80A20850) */
static void icebros_sinit_20740(GM_CTX) {
    GM_FN(0x80A20740); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(7) = (R(7) + -1488);
    R(3) = (R(7) + 872);
    R(6) = (R(7) + 884);
    R(5) = (R(7) + 896);
    R(4) = (R(7) + 908);
    R(29) = (0 + 0x80B10000u);
    R(30) = ld32(base, (R(7) + 872));
    R(10) = ld32(base, (R(7) + 884));
    R(12) = ld32(base, (R(3) + 4));
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 24792);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(7) + 896));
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
    GM_CALLV(0x80A207C4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 24792);
    R(31) = ld32(base, (f + 32));
    R(30) = (R(30) + -544);
    R(12) = ld32(base, (f + 36));
    R(4) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 40));
    R(5) = (0 + 0x80B10000u);
    R(10) = ld32(base, (f + 20));
    R(4) = (R(4) + 2128);
    R(9) = ld32(base, (f + 24));
    R(5) = (R(5) + 24776);
    R(8) = ld32(base, (f + 28));
    R(7) = ld32(base, (f + 8));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 24792), R(30));
    st32(base, (R(3) + 12), R(31));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A20830u, 0x809A2E40u, 0);
    R(0) = lr;
}
/* (the static initialiser of daEnIcicle_c's states ParentWait, ParentChildDel,
   ParentCreateWait, ParentDel, AnmWait, DownWait, Vibration, DownMove: sFStateID_c (vtable
   0x80AF03D8) at 0x80B16118 + 64*k, each registered for destruction with 0x80A22250) */
static void icicle_sinit_21c20(GM_CTX) {
    GM_FN(0x80A21C20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 320);
    R(28) = (0 + 0x80AF0000u);
    R(29) = (0 + 0x80B10000u);
    R(28) = (R(28) + -488);
    R(3) = (R(28) + 904);
    R(27) = ld32(base, (R(28) + 904));
    R(6) = (R(28) + 916);
    R(5) = (R(28) + 928);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + 24840);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 1192);
    R(10) = ld32(base, (R(28) + 916));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 928));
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
    GM_CALLV(0x80A21CA4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 284));
    R(30) = (R(30) + 984);
    R(12) = ld32(base, (f + 288));
    R(31) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 292));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A21D0Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 940);
    R(6) = (R(28) + 952);
    R(5) = (R(28) + 964);
    R(27) = ld32(base, (R(28) + 940));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1228);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 952));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 964));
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
    GM_CALLV(0x80A21D6Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A21DC8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 976);
    R(6) = (R(28) + 988);
    R(5) = (R(28) + 1000);
    R(27) = ld32(base, (R(28) + 976));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1268);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 988));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1000));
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
    GM_CALLV(0x80A21E28u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A21E84u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1012);
    R(6) = (R(28) + 1024);
    R(5) = (R(28) + 1036);
    R(27) = ld32(base, (R(28) + 1012));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1312);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 1024));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1036));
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
    GM_CALLV(0x80A21EE4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A21F40u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1048);
    R(6) = (R(28) + 1060);
    R(5) = (R(28) + 1072);
    R(27) = ld32(base, (R(28) + 1048));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1344);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 1060));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1072));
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
    GM_CALLV(0x80A21FA0u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A21FFCu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1084);
    R(6) = (R(28) + 1096);
    R(5) = (R(28) + 1108);
    R(27) = ld32(base, (R(28) + 1084));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1376);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 1096));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1108));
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
    GM_CALLV(0x80A2205Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A220B8u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1120);
    R(6) = (R(28) + 1132);
    R(5) = (R(28) + 1144);
    R(27) = ld32(base, (R(28) + 1120));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1408);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 400);
    R(10) = ld32(base, (R(28) + 1132));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1144));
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
    GM_CALLV(0x80A22118u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 400);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A22174u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1156);
    R(6) = (R(28) + 1168);
    R(5) = (R(28) + 1180);
    R(27) = ld32(base, (R(28) + 1156));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1440);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 464);
    R(10) = ld32(base, (R(28) + 1168));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1180));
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
    GM_CALLV(0x80A221D4u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 464);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 8784);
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
    GM_CALLV(0x80A22230u, 0x809A2E40u, 0);
    R(11) = (f + 320);
    R(0) = lr;
}
/* (the static initialiser of daEnIgaKuribo_c's states: KyoroSt, Kyoro, Sleep, Jump, IgaWalk,
   IgaTurn as sFStateID_c (vtable 0x80AF0958) at 0x80B16318 + 64*k (destructor 0x80A246C0), then
   DieFumi at 0x80B16494 as an sFStateVirtualID_c (vtable 0x80AF0924, destructor 0x80A24720)
   over the base fn_3_819B0() = dEn_c::StateID_DieFumi) */
static void igakuribo_sinit_24130(GM_CTX) {
    GM_FN(0x80A24130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 288);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 1040);
    R(3) = (R(29) + 808);
    R(27) = ld32(base, (R(29) + 808));
    R(6) = (R(29) + 820);
    R(5) = (R(29) + 832);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 25352);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1060);
    R(10) = ld32(base, (R(29) + 820));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 832));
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
    GM_CALLV(0x80A241B4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 248));
    R(30) = (R(30) + 2392);
    R(12) = ld32(base, (f + 252));
    R(31) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 256));
    R(4) = (R(31) + 18112);
    R(10) = ld32(base, (f + 236));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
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
    GM_CALLV(0x80A2421Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 844);
    R(6) = (R(29) + 856);
    R(5) = (R(29) + 868);
    R(27) = ld32(base, (R(29) + 844));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1096);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 856));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 868));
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
    GM_CALLV(0x80A2427Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + 18112);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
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
    GM_CALLV(0x80A242D8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 880);
    R(6) = (R(29) + 892);
    R(5) = (R(29) + 904);
    R(27) = ld32(base, (R(29) + 880));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1128);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 892));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 904));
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
    GM_CALLV(0x80A24338u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 18112);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A24394u, 0x809A2E40u, 0);
    R(3) = (R(29) + 916);
    R(6) = (R(29) + 928);
    R(5) = (R(29) + 940);
    R(27) = ld32(base, (R(29) + 916));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1160);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 928));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 940));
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
    GM_CALLV(0x80A243F4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 18112);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A24450u, 0x809A2E40u, 0);
    R(3) = (R(29) + 952);
    R(6) = (R(29) + 964);
    R(5) = (R(29) + 976);
    R(27) = ld32(base, (R(29) + 952));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1192);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 272);
    R(10) = ld32(base, (R(29) + 964));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 976));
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
    GM_CALLV(0x80A244B0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 272);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 18112);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 256);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A2450Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 988);
    R(6) = (R(29) + 1000);
    R(5) = (R(29) + 1012);
    R(27) = ld32(base, (R(29) + 988));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1228);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 336);
    R(10) = ld32(base, (R(29) + 1000));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1012));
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
    GM_CALLV(0x80A2456Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 336);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 18112);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 320);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A245C8u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1024);
    R(4) = (R(29) + 1036);
    R(3) = (R(29) + 1048);
    R(11) = ld32(base, (R(29) + 1024));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1264);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1036));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1048));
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
    GM_CALLV(0x80A24624u, 0x80A24780u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 396);
    GM_CALLV(0x80A24634u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 396);
    R(30) = ld32(base, (f + 32));
    R(29) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 2340);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A20000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + 18208);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(28) + 384);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(29));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 396), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x80A246A0u, 0x809A2E40u, 0);
    R(11) = (f + 288);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4: the base state of
   daEnIgaKuribo_c::StateID_DieFumi) */
static void ret_dien_diefumi_24780(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
}
/* (the static initialiser of daEnIgaPuku_c's states: Swim, Turn, JumpReady, Jump as sFStateID_c
   (vtable 0x80AF0E08) at 0x80B164D8 + 64*k (destructor 0x80A26710), then DieFall at 0x80B165D4
   as an sFStateVirtualID_c (vtable 0x80AF0DD4, destructor 0x80A26770) over the base
   fn_3_83A00() = dEn_c::StateID_DieFall) */
static void igapuku_sinit_26300(GM_CTX) {
    GM_FN(0x80A26300); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 224);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 2448);
    R(3) = (R(29) + 760);
    R(27) = ld32(base, (R(29) + 760));
    R(6) = (R(29) + 772);
    R(5) = (R(29) + 784);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 25800);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 940);
    R(10) = ld32(base, (R(29) + 772));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 784));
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
    GM_CALLV(0x80A26384u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 176));
    R(30) = (R(30) + 3592);
    R(12) = ld32(base, (f + 180));
    R(31) = (0 + 0x80A20000u);
    R(11) = ld32(base, (f + 184));
    R(4) = (R(31) + 26384);
    R(10) = ld32(base, (f + 164));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A263ECu, 0x809A2E40u, 0);
    R(3) = (R(29) + 796);
    R(6) = (R(29) + 808);
    R(5) = (R(29) + 820);
    R(27) = ld32(base, (R(29) + 796));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 968);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 808));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 820));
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
    GM_CALLV(0x80A2644Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 26384);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A264A8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 832);
    R(6) = (R(29) + 844);
    R(5) = (R(29) + 856);
    R(27) = ld32(base, (R(29) + 832));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 996);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 844));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 856));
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
    GM_CALLV(0x80A26508u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 26384);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A26564u, 0x809A2E40u, 0);
    R(3) = (R(29) + 868);
    R(6) = (R(29) + 880);
    R(5) = (R(29) + 892);
    R(27) = ld32(base, (R(29) + 868));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1032);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 208);
    R(10) = ld32(base, (R(29) + 880));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 892));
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
    GM_CALLV(0x80A265C4u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 208);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 26384);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(28) + 192);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A26620u, 0x809A2E40u, 0);
    R(5) = (R(29) + 904);
    R(4) = (R(29) + 916);
    R(3) = (R(29) + 928);
    R(11) = ld32(base, (R(29) + 904));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1060);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 916));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 928));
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
    GM_CALLV(0x80A2667Cu, 0x80A267D0u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 268);
    GM_CALLV(0x80A2668Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 268);
    R(30) = ld32(base, (f + 32));
    R(29) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 3540);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A20000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + 26480);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(28) + 256);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(29));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(28) + 268), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x80A266F8u, 0x809A2E40u, 0);
    R(11) = (f + 224);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of daEnIgaPuku_c::StateID_DieFall) */
static void ret_dien_diefall_267d0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the build function of daEnItem_c: allocates 3688 bytes; dEn_c's constructor, the vtable
   0x80AF1210, a dHeapAllocator_c at +1316, +1344 = 0, an m3d::mdl_c at +1348 and ten more at
   +1412, an m3d::fanm_c at +2052 (vtable 0x80AD5DC0), an m3d::anmTexPat_c at +2108, +2152 = 0,
   three effects: mEf::levelEffect_c at +2156 and +2452 (vtable 0x803299A8) and an EGG::Effect
   with the vtable 0x80AEEFF0 at +2748, two arrays of ten 12-byte entries at +3108 and +3228
   (0x809D2930 / 0x809A2EE0), a dCircleLightMask_c at +3628 (mHeapAllocator_c, vtable 0x80317860
   at +3656), +3672 = a constant, +3676 = +3680 = 0; returns the object or 0) */
static void item_build_26ac0(GM_CTX) {
    GM_FN(0x80A26AC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(3) = (0 + 3688);
    GM_CALLV(0x80A26ADCu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(28) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A26C48; }
    GM_CALLV(0x80A26AECu, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 1316);
    R(4) = (R(4) + 4624);
    st32(base, (R(28) + 96), R(4));
    GM_CALLV(0x80A26B00u, 0x80069020u, 0);
    R(29) = (0 + 0);
    st32(base, (R(28) + 1344), R(29));
    R(3) = (R(28) + 1348);
    GM_CALLV(0x80A26B10u, 0x80169CD0u, 0);
    R(4) = (0 + 0x80170000u);
    R(5) = (0 + 0x80170000u);
    R(3) = (R(28) + 1412);
    R(6) = (0 + 64);
    R(4) = (R(4) + -25392);
    R(5) = (R(5) + -25312);
    R(7) = (0 + 10);
    GM_CALLV(0x80A26B30u, 0x802DC9A0u, 0);
    R(27) = (R(28) + 2052);
    R(3) = R(27) |R(27);
    GM_CALLV(0x80A26B3Cu, 0x80168D10u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80330000u);
    R(3) = (R(3) + 24000);
    st32(base, (R(27) + 0), R(3));
    R(4) = (R(4) + -27176);
    st32(base, (R(28) + 2108), R(29));
    R(3) = (R(28) + 2124);
    st32(base, (R(28) + 2112), R(4));
    st32(base, (R(28) + 2116), R(29));
    st32(base, (R(28) + 2120), R(29));
    GM_CALLV(0x80A26B68u, 0x8016A5E0u, 0);
    R(3) = (0 + 0x80330000u);
    R(27) = (R(28) + 2156);
    R(3) = (R(3) + -27320);
    st32(base, (R(28) + 2112), R(3));
    R(3) = R(27) |R(27);
    st32(base, (R(28) + 2152), R(29));
    GM_CALLV(0x80A26B84u, 0x802D7AA0u, 0);
    R(30) = (0 + 0x80330000u);
    R(31) = (R(28) + 2452);
    R(30) = (R(30) + -26280);
    st32(base, (R(27) + 0), R(30));
    R(3) = R(31) |R(31);
    st32(base, (R(27) + 276), R(29));
    st32(base, (R(27) + 280), R(29));
    st8(base, (R(27) + 284), R(29));
    st8(base, (R(27) + 285), R(29));
    st32(base, (R(27) + 288), R(29));
    st32(base, (R(27) + 292), R(29));
    GM_CALLV(0x80A26BB4u, 0x802D7AA0u, 0);
    st32(base, (R(31) + 0), R(30));
    R(27) = (R(28) + 2748);
    R(3) = R(27) |R(27);
    st32(base, (R(31) + 276), R(29));
    st32(base, (R(31) + 280), R(29));
    st8(base, (R(31) + 284), R(29));
    st8(base, (R(31) + 285), R(29));
    st32(base, (R(31) + 288), R(29));
    st32(base, (R(31) + 292), R(29));
    GM_CALLV(0x80A26BDCu, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80AF0000u);
    R(30) = (0 + 0x809D0000u);
    R(3) = (R(3) + -4112);
    R(31) = (0 + 0x809A0000u);
    st32(base, (R(27) + 0), R(3));
    R(3) = (R(28) + 3108);
    R(4) = (R(30) + 10544);
    R(5) = (R(31) + 12000);
    R(6) = (0 + 12);
    R(7) = (0 + 10);
    GM_CALLV(0x80A26C08u, 0x802DC9A0u, 0);
    R(3) = (R(28) + 3228);
    R(4) = (R(30) + 10544);
    R(5) = (R(31) + 12000);
    R(6) = (0 + 12);
    R(7) = (0 + 10);
    GM_CALLV(0x80A26C20u, 0x802DC9A0u, 0);
    R(3) = (R(28) + 3628);
    GM_CALLV(0x80A26C28u, 0x8016A740u, 0);
    R(4) = (0 + 0x80310000u);
    R(3) = (0 + 0x80AD0000u);
    R(4) = (R(4) + 30816);
    st32(base, (R(28) + 3656), R(4));
    { uint32_t ea_ = (R(3) + 4500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 3672); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(28) + 3676), R(29));
    st32(base, (R(28) + 3680), R(29));
L_80A26C48:;
    R(11) = (f + 32);
    R(3) = R(28) |R(28);
    R(0) = lr;
}
/* (the postCreate of daEnItem_c: the position saved at +3616..+3624, then dEn_c::postCreate (a
   tail call)) */
static void item_postcreate_27470(GM_CTX) {
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 3616); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 3620); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 3624); stfs(base, ea_, ctx->f[0].d); }
    GM_TAIL(0x800951D0u, 0); return;
}
/* (the execute of daEnItem_c: counts the byte +3581 down, runs the state manager +916,
   checkZoneBoundaries(0) unless the kind +3468 is 10 or 18 or +3585 is set; unless +3575 is
   set, places the model +1348 (position, y raised by a constant for the display type +3530 = 3
   or 16, Y rotation, scale +220, calcWorld); for type 2 its node 0 gives +3084..+3092 and the
   light mask +3656 is placed there (centre, radius, its vfunc +12), for type 11 node 0 gives
   +3096..+3104; then fn_3_860F0 and fn_3_86190, +3577 = 0, +3052 = 0, the position saved at
   +3616; returns 1) */
static void item_execute_27490(GM_CTX) {
    GM_FN(0x80A27490); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 4352);
    R(30) = R(3) |R(3);
    R(4) = ld8(base, (R(3) + 3581));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A274C4; }
    R(0) = (R(4) + -1);
    st8(base, (R(3) + 3581), R(0));
L_80A274C4:;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80A274D4u, ctx->ctr, 0);
    R(0) = ld32(base, (R(30) + 3468));
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if ((CR_BIT(ctx, 2))) { goto L_80A27500; }
    cr_cmp_u(ctx, 0, R(0), 0x12u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27500; }
    R(0) = ld8(base, (R(30) + 3585));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27500; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80A27500u, 0x80064F50u, 0);
L_80A27500:;
    R(0) = ld8(base, (R(30) + 3575));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27690; }
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(30) + 256));
    st16(base, (f + 16), R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 258));
    st16(base, (f + 18), R(0));
    R(0) = (int16_t)ld16(base, (R(30) + 260));
    st16(base, (f + 20), R(0));
    R(0) = ld16(base, (R(30) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27558; }
    { uint32_t ea_ = (R(31) + 364); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A2756C;
L_80A27558:;
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2756C; }
    { uint32_t ea_ = (R(31) + 436); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
L_80A2756C:;
    R(3) = (f + 36);
    R(4) = (f + 16);
    R(5) = (0 + 1);
    GM_CALLV(0x80A2757Cu, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 44); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(30) + 124);
    { uint32_t ea_ = (f + 40); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 36); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A27590u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 18));
    R(3) = (R(30) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80A275A4u, 0x8016EDD0u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (R(30) + 124);
    GM_CALLV(0x80A275B0u, 0x8016A170u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (R(30) + 220);
    GM_CALLV(0x80A275BCu, 0x8016A150u, 0);
    R(3) = (R(30) + 1348);
    R(4) = (0 + 0);
    GM_CALLV(0x80A275C8u, 0x8016A1A0u, 0);
    R(0) = ld16(base, (R(30) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2765C; }
    R(3) = (R(30) + 1348);
    GM_CALLV(0x80A275DCu, 0x80168400u, 0);
    st32(base, (f + 12), R(3));
    R(3) = (f + 12);
    R(4) = (0 + 0);
    GM_CALLV(0x80A275ECu, 0x8023B2A0u, 0);
    R(3) = (R(30) + 1348);
    R(5) = (f + 96);
    R(4) = (0 + 0);
    GM_CALLV(0x80A275FCu, 0x80168180u, 0);
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(30) + 3656);
    { uint32_t ea_ = (R(31) + 364); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 140); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 180); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 124); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 108); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 440); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 3084); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 3088); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 3092); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(30) + 3660); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(30) + 3664); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 3668); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(30) + 3672); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 3656));
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[6].d); }
    R(12) = ld32(base, (R(12) + 12));
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[1].d); }
    ctx->ctr = R(12);
    GM_CALLV(0x80A2765Cu, ctx->ctr, 0);
L_80A2765C:;
    R(0) = ld16(base, (R(30) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27690; }
    R(3) = (R(30) + 1348);
    R(5) = (f + 48);
    R(4) = (0 + 0);
    GM_CALLV(0x80A27678u, 0x80168180u, 0);
    { uint32_t ea_ = (f + 92); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 60); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 3096); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 3100); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 3104); stfs(base, ea_, ctx->f[2].d); }
L_80A27690:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A27698u, 0x80A28EC0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A276A0u, 0x80A28F60u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(30) + 3577), R(0));
    st32(base, (R(30) + 3052), R(0));
    { uint32_t ea_ = (R(30) + 3616); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 3620); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 3624); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}
/* (the draw of daEnItem_c: nothing when +3584 is set; without +3575 the model +1348's vfunc
   +20, and for the display type 2 (+3530) the light mask +3656's vfunc +16; with +3575 the ten
   models at +1412 are drawn, each at the point +3108 + 12k with the angles +3348 + 6k and the
   scale +3228 + 12k (the Y rotation is applied to the matrix +124, not to the local one);
   returns 1) */
static void item_draw_276e0(GM_CTX) {
    GM_FN(0x80A276E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(0) = ld8(base, (R(3) + 3584));
    R(25) = R(3) |R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2770C; }
    R(3) = (0 + 1);
    goto L_80A27858;
L_80A2770C:;
    R(0) = ld8(base, (R(3) + 3575));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2774C; }
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A27728u, ctx->ctr, 0);
    R(0) = ld16(base, (R(25) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27854; }
    R(12) = ld32(base, (R(25) + 3656));
    R(3) = (R(25) + 3656);
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80A27748u, ctx->ctr, 0);
    goto L_80A27854;
L_80A2774C:;
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(25) |R(25);
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(29) = R(25) |R(25);
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(30) = (R(3) + 3348);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[2].d); }
    R(28) = (R(3) + 1412);
    R(27) = (R(3) + 3228);
    R(26) = (0 + 0);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (f + 12), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (f + 14), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, (f + 16), R(0));
L_80A27794:;
    { uint32_t ea_ = (R(31) + 3108); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 20);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (f + 12);
    R(5) = (0 + 1);
    { uint32_t ea_ = (R(31) + 3112); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 3116); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(30) + 0));
    st16(base, (f + 12), R(0));
    R(0) = (int16_t)ld16(base, (R(29) + 3350));
    st16(base, (f + 14), R(0));
    R(0) = (int16_t)ld16(base, (R(29) + 3352));
    st16(base, (f + 16), R(0));
    GM_CALLV(0x80A277D4u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 28); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (f + 32);
    { uint32_t ea_ = (f + 24); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 20); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A277E8u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 14));
    R(3) = (R(25) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80A277FCu, 0x8016EDD0u, 0);
    R(3) = R(28) |R(28);
    R(4) = (f + 32);
    GM_CALLV(0x80A27808u, 0x8016A170u, 0);
    R(3) = R(28) |R(28);
    R(4) = R(27) |R(27);
    GM_CALLV(0x80A27814u, 0x8016A150u, 0);
    R(3) = R(28) |R(28);
    R(4) = (0 + 0);
    GM_CALLV(0x80A27820u, 0x8016A1A0u, 0);
    R(12) = ld32(base, (R(28) + 0));
    R(3) = R(28) |R(28);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A27834u, ctx->ctr, 0);
    R(26) = (R(26) + 1);
    R(30) = (R(30) + 6);
    cr_cmp_s(ctx, 0, (int32_t)R(26), 10);
    R(29) = (R(29) + 6);
    R(28) = (R(28) + 64);
    R(27) = (R(27) + 12);
    R(31) = (R(31) + 12);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80A27794; }
L_80A27854:;
    R(3) = (0 + 1);
L_80A27858:;
    R(11) = (f + 112);
    R(0) = lr;
}
/* (returns 1; the doDelete of daEnItem_c) */
static void item_dodelete_27870(GM_CTX) {
    R(3) = (0 + 1);
}
/* (the collision callback of daEnItem_c (r3 its collider, r4 the other's): against kind 3
   (+908): with profile 0x3C and neither item of type 11 nor flagged +3572, a shallow overlap
   (collider +132 below a constant) pushes x by a constant times the collider +100; with profile
   0x3B sets +3577 and, while +452 is below a constant, pushes x by a constant times +420 and
   negates the speed +232; against kind 1 or 2 (except a kind-2 collider whose byte +45 is 15,
   which clears +3052): +3573 = the kind, +3583 = the toucher's player number (vfunc +108),
   +3052 = the toucher) */
static void item_cc_callback_27880(GM_CTX) {
    GM_FN(0x80A27880); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(6) = (0 + 0x80AD0000u);
    R(6) = (R(6) + 4352);
    R(30) = ld32(base, (R(4) + 4));
    R(31) = ld32(base, (R(3) + 4));
    R(5) = ld8(base, (R(30) + 908));
    cr_cmp_u(ctx, 0, R(5), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27964; }
    R(4) = ld16(base, (R(30) + 8));
    cr_cmp_u(ctx, 0, R(4), 0x3Cu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2791C; }
    R(0) = ld16(base, (R(31) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((CR_BIT(ctx, 2))) { goto L_80A279B8; }
    R(0) = ld16(base, (R(30) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A278D8; }
    goto L_80A279B8;
L_80A278D8:;
    R(0) = ld8(base, (R(31) + 3572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2791C; }
    R(0) = ld8(base, (R(30) + 3572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2791C; }
    { uint32_t ea_ = (R(3) + 132); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(6) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 100); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A2791C; }
    { uint32_t ea_ = (R(6) + 444); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
L_80A2791C:;
    cr_cmp_u(ctx, 0, R(4), 0x3Bu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A279B8; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 3577), R(0));
    { uint32_t ea_ = (R(6) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 452); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 420); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A279B8; }
    { uint32_t ea_ = (R(6) + 448); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A279B8;
L_80A27964:;
    cr_cmp_u(ctx, 0, R(5), 0x1u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27974; }
    cr_cmp_u(ctx, 0, R(5), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A279B8; }
L_80A27974:;
    cr_cmp_u(ctx, 0, R(5), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27994; }
    R(0) = ld8(base, (R(4) + 45));
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27994; }
    R(0) = (0 + 0);
    st32(base, (R(31) + 3052), R(0));
    goto L_80A279B8;
L_80A27994:;
    st8(base, (R(31) + 3573), R(5));
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80A279ACu, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    st8(base, (R(31) + 3583), R(0));
    st32(base, (R(31) + 3052), R(30));
L_80A279B8:;
    R(0) = lr;
}
/* (returns in f1 the x speed for the direction byte +840 (the move states store it in +232):
   from the table 0x80AD11A0 when the display type +3530 is 14, else from 0x80AD1198) */
static void item_get_speed_x_27bb0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27BD4; }
    R(0) = ld8(base, (R(3) + 840));
    R(3) = (0 + 0x80AD0000u);
    R(3) = (R(3) + 4512);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    return;
L_80A27BD4:;
    R(0) = ld8(base, (R(3) + 840));
    R(3) = (0 + 0x80AD0000u);
    R(3) = (R(3) + 4504);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
}
/* (sets up daEnItem_c's model for the resource index r4: a frame heap on +1316, the arc / file
   / model names from the tables 0x80AF0EF8, 0x80AF0FD4, 0x80AF1030 ("I_kinoko", "I_fireflower",
   "I_star", "obj_coin", ...), the model +1348 set up (option 35 for the display types 0, 13, 6,
   else 32); for the types up to 2, 4, 6, 11, 13, 14 the "wait" anmChr (+2052) is bound, and for
   0, 13, 6 also the texture pattern "I_kinoko_switch" (+2112, res at +2108) at a start frame by
   type; for type 16 the same model is set up ten times at +1412; then adjustFrmHeap) */
static void item_create_model_27bf0(GM_CTX) {
    GM_FN(0x80A27BF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 80);
    R(5) = (0 + 0x80370000u);
    R(27) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80AD0000u);
    R(5) = ld32(base, (R(5) + 31816));
    R(31) = R(3) |R(3);
    R(29) = R(4) |R(4);
    R(27) = (R(27) + 3656);
    R(28) = (R(28) + 4352);
    R(4) = (0 + -1);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(3) = (R(3) + 1316);
    GM_CALLV(0x80A27C40u, 0x800690C0u, 0);
    R(5) = (0 + 0x80430000u);
    R(29) = rotl32(R(29), 2) & 0x3FFFCu;
    R(4) = (R(27) + 176);
    R(3) = (R(27) + 396);
    R(6) = ld32(base, (R(5) + -24520));
    R(5) = ld32(base, (R(3) + R(29)));
    R(4) = ld32(base, (R(4) + R(29)));
    R(3) = (R(6) + 4);
    GM_CALLV(0x80A27C64u, 0x800DF180u, 0);
    st32(base, (R(31) + 1344), R(3));
    R(4) = (R(27) + 484);
    R(3) = (R(31) + 1344);
    R(4) = ld32(base, (R(4) + R(29)));
    GM_CALLV(0x80A27C78u, 0x80239E30u, 0);
    R(0) = ld16(base, (R(31) + 3530));
    R(29) = R(3) |R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A27C98; }
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((CR_BIT(ctx, 2))) { goto L_80A27C98; }
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27CBC; }
L_80A27C98:;
    st32(base, (f + 32), R(3));
    R(3) = (R(31) + 1348);
    R(4) = (f + 32);
    R(5) = (R(31) + 1316);
    R(6) = (0 + 35);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A27CB8u, 0x80169D90u, 0);
    goto L_80A27CDC;
L_80A27CBC:;
    st32(base, (f + 28), R(3));
    R(3) = (R(31) + 1348);
    R(4) = (f + 28);
    R(5) = (R(31) + 1316);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A27CDCu, 0x80169D90u, 0);
L_80A27CDC:;
    R(0) = ld16(base, (R(31) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27CF0; }
    cr_cmp_u(ctx, 0, R(0), 0x10u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27CFC; }
L_80A27CF0:;
    R(3) = (R(31) + 1348);
    GM_CALLV(0x80A27CF8u, 0x80064BF0u, 0);
    goto L_80A27D04;
L_80A27CFC:;
    R(3) = (R(31) + 1348);
    GM_CALLV(0x80A27D04u, 0x80064C10u, 0);
L_80A27D04:;
    R(4) = ld16(base, (R(31) + 3530));
    cr_cmp_u(ctx, 0, R(4), 0x2u);
    if ((!CR_BIT(ctx, 1))) { goto L_80A27D48; }
    R(3) = (R(4) + 0x10000u);
    R(0) = (R(3) + -13);
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 1))) { goto L_80A27D48; }
    cr_cmp_u(ctx, 0, R(4), 0x6u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27D48; }
    cr_cmp_u(ctx, 0, R(4), 0x4u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27D48; }
    cr_cmp_u(ctx, 0, R(4), 0xBu);
    if ((CR_BIT(ctx, 2))) { goto L_80A27D48; }
    cr_cmp_u(ctx, 0, R(4), 0x10u);
    if ((CR_BIT(ctx, 2))) { goto L_80A27E70; }
    goto L_80A27EB0;
L_80A27D48:;
    R(3) = (R(31) + 1344);
    R(4) = (R(27) + 552);
    GM_CALLV(0x80A27D54u, 0x8023A0B0u, 0);
    st32(base, (f + 20), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(31) + 2052);
    R(4) = (f + 24);
    st32(base, (f + 24), R(29));
    R(5) = (f + 20);
    R(6) = (R(31) + 1316);
    R(7) = (0 + 0);
    GM_CALLV(0x80A27D78u, 0x801650D0u, 0);
    st32(base, (f + 40), R(30));
    R(3) = (R(31) + 2052);
    R(4) = (R(31) + 1348);
    R(5) = (f + 40);
    R(6) = (0 + 0);
    GM_CALLV(0x80A27D90u, 0x801651F0u, 0);
    { uint32_t ea_ = (R(28) + 368); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 1348);
    R(4) = (R(31) + 2052);
    GM_CALLV(0x80A27DA0u, 0x80169F80u, 0);
    R(0) = ld16(base, (R(31) + 3530));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A27DBC; }
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((CR_BIT(ctx, 2))) { goto L_80A27DBC; }
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27EB0; }
L_80A27DBC:;
    R(3) = (R(31) + 1344);
    R(4) = (R(27) + 560);
    GM_CALLV(0x80A27DC8u, 0x8023A200u, 0);
    st32(base, (R(31) + 2108), R(3));
    R(4) = (f + 16);
    R(5) = (f + 12);
    R(6) = (R(31) + 1316);
    st32(base, (f + 12), R(3));
    R(3) = (R(31) + 2112);
    R(7) = (0 + 0);
    R(8) = (0 + 1);
    st32(base, (f + 16), R(29));
    GM_CALLV(0x80A27DF0u, 0x80166830u, 0);
    R(0) = ld16(base, (R(31) + 3530));
    { uint32_t ea_ = (R(28) + 148); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27E08; }
    { uint32_t ea_ = (R(28) + 368); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    goto L_80A27E14;
L_80A27E08:;
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27E14; }
    { uint32_t ea_ = (R(28) + 448); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
L_80A27E14:;
    R(0) = ld32(base, (R(31) + 2108));
    R(3) = (R(31) + 2112);
    st32(base, (f + 36), R(0));
    R(4) = (R(31) + 1348);
    R(5) = (f + 36);
    R(6) = (0 + 0);
    R(7) = (0 + 1);
    GM_CALLV(0x80A27E34u, 0x80166BD0u, 0);
    R(12) = ld32(base, (R(31) + 1348));
    R(3) = (R(31) + 1348);
    R(4) = (R(31) + 2112);
    R(12) = ld32(base, (R(12) + 24));
    ctx->ctr = R(12);
    GM_CALLV(0x80A27E4Cu, ctx->ctr, 0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = (R(31) + 2112);
    R(4) = (0 + 0);
    GM_CALLV(0x80A27E5Cu, 0x80166EF0u, 0);
    { uint32_t ea_ = (R(28) + 148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(31) + 2112);
    R(4) = (0 + 0);
    GM_CALLV(0x80A27E6Cu, 0x80166F10u, 0);
    goto L_80A27EB0;
L_80A27E70:;
    R(27) = (R(31) + 1412);
    R(28) = (0 + 0);
L_80A27E78:;
    st32(base, (f + 8), R(29));
    R(3) = R(27) |R(27);
    R(4) = (f + 8);
    R(5) = (R(31) + 1316);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A27E98u, 0x80169D90u, 0);
    R(3) = R(27) |R(27);
    GM_CALLV(0x80A27EA0u, 0x80064BF0u, 0);
    R(28) = (R(28) + 1);
    R(27) = (R(27) + 64);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 10);
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_80A27E78; }
L_80A27EB0:;
    R(3) = (R(31) + 1316);
    GM_CALLV(0x80A27EB8u, 0x800690E0u, 0);
    R(11) = (f + 80);
    R(0) = lr;
}
/* (steps the phase byte +3578: 0 -> 1 once the y minus a constant passes the negated float +60
   of dBgParameter_c; in 1 and 2 checks the ground (dBc_c::checkFootEnm on +492, the water check
   0x800976B0 which, when it fails, sets +248 to a constant) and, with r4, the ceiling
   (checkHead); when the foot test passes (1: flags without 0x8000 and non-zero; 2: flag 0x8000
   or none) without a head hit, phase 3, +3028 (and +3040 with r4) = 0x800, +3572 = 0, else
   phase 2 from 1; in 3, on ground: the first time +3572 = 1 and fn_3_85F80, then +236 = a
   constant, fn_3_864F0 and fn_3_85C70) */
static void item_landing_phase_27f40(GM_CTX) {
    GM_FN(0x80A27F40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(29) = (0 + 0x80AD0000u);
    R(29) = (R(29) + 4352);
    R(28) = R(4) |R(4);
    R(0) = ld8(base, (R(3) + 3578));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27FAC; }
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = ld32(base, (R(4) + -25088));
    { uint32_t ea_ = (R(29) + 364); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 60); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A28130; }
    R(0) = (0 + 1);
    st8(base, (R(3) + 3578), R(0));
    goto L_80A28130;
L_80A27FAC:;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28050; }
    R(3) = (R(3) + 492);
    GM_CALLV(0x80A27FBCu, 0x80072BC0u, 0);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (R(31) + 172);
    GM_CALLV(0x80A27FCCu, 0x800976B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A27FDC; }
    { uint32_t ea_ = (R(29) + 400); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 248); stfs(base, ea_, ctx->f[0].d); }
L_80A27FDC:;
    R(0) = R(30) & 0x8000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A27FEC; }
    R(29) = (0 + 0);
    goto L_80A27FF4;
L_80A27FEC:;
    R(0) = cntlzw(R(30));
    R(29) = rotl32(R(0), 27) & 0xFFu;
L_80A27FF4:;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28014; }
    R(3) = (R(31) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x80A28008u, 0x8006EF40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28014; }
    R(29) = (0 + 0);
L_80A28014:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28044; }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(3) = (0 + 3);
    R(0) = (0 + 2048);
    st8(base, (R(31) + 3578), R(3));
    st32(base, (R(31) + 3028), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A28038; }
    st32(base, (R(31) + 3040), R(0));
L_80A28038:;
    R(0) = (0 + 0);
    st8(base, (R(31) + 3572), R(0));
    goto L_80A28130;
L_80A28044:;
    R(0) = (0 + 2);
    st8(base, (R(31) + 3578), R(0));
    goto L_80A28130;
L_80A28050:;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A280EC; }
    R(3) = (R(3) + 492);
    GM_CALLV(0x80A28060u, 0x80072BC0u, 0);
    R(30) = R(3) |R(3);
    R(3) = R(31) |R(31);
    R(4) = (R(31) + 172);
    GM_CALLV(0x80A28070u, 0x800976B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28080; }
    { uint32_t ea_ = (R(29) + 400); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 248); stfs(base, ea_, ctx->f[0].d); }
L_80A28080:;
    R(0) = R(30) & 0x8000u;
    CR0(ctx, R(0));
    R(29) = (0 + 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28090; }
    R(29) = (0 + 1);
L_80A28090:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2809C; }
    R(29) = (0 + 1);
L_80A2809C:;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A280BC; }
    R(3) = (R(31) + 492);
    R(4) = (0 + 0);
    GM_CALLV(0x80A280B0u, 0x8006EF40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A280BC; }
    R(29) = (0 + 0);
L_80A280BC:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28130; }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(3) = (0 + 3);
    R(0) = (0 + 2048);
    st8(base, (R(31) + 3578), R(3));
    st32(base, (R(31) + 3028), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A280E0; }
    st32(base, (R(31) + 3040), R(0));
L_80A280E0:;
    R(0) = (0 + 0);
    st8(base, (R(31) + 3572), R(0));
    goto L_80A28130;
L_80A280EC:;
    R(3) = (R(3) + 492);
    GM_CALLV(0x80A280F4u, 0x80072BC0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28130; }
    R(0) = ld8(base, (R(31) + 3572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28118; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 3572), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A28118u, 0x80A28D50u, 0);
L_80A28118:;
    { uint32_t ea_ = (R(29) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A28128u, 0x80A292C0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A28130u, 0x80A28A40u, 0);
L_80A28130:;
    R(0) = lr;
}
/* (when +628 has any of the bits 0x1FE000 and 0x800665A0(dActorMng_c::m_instance) answers
   non-zero, the float +236 = the constant 0x80AD12C0, or 0x80AD1270 when the byte +1117 is set) */
static void item_set_speed_y_28200(GM_CTX) {
    GM_FN(0x80A28200); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 628));
    R(0) = R(0) & 0x1FE000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A2825C; }
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -25280));
    GM_CALLV(0x80A2822Cu, 0x800665A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2825C; }
    R(0) = ld8(base, (R(31) + 1117));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28250; }
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 4800); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A2825C;
L_80A28250:;
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 4720); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80A2825C:;
    R(0) = lr;
}
/* (the model +1348's vfunc +28, a tail call) */
static void item_model_vf28_28270(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    { GM_TAIL(ctx->ctr, 0); return; }
}
/* (creates the effect "Wm_ob_itemget" (mEf::createEffect) at the position plus the centre
   offset +208..+216) */
static void item_get_effect_28280(GM_CTX) {
    GM_FN(0x80A28280); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(7) = (0 + 0x80AF0000u);
    R(4) = (0 + 0);
    R(5) = (f + 8);
    R(6) = (0 + 0);
    { uint32_t ea_ = (R(3) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 212); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 208); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = (R(7) + 4232);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    R(7) = (0 + 0);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[4].d); }
    GM_CALLV(0x80A282D8u, 0x8016C890u, 0);
    R(0) = lr;
}
/* (while the flag +3542 is set, counts the u16 +3540 down and clears the flag when it reaches
   0) */
static void item_timer_tick_28910(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3542));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) return;
    R(4) = ld16(base, (R(3) + 3540));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28930; }
    R(0) = (R(4) + -1);
    st16(base, (R(3) + 3540), R(0));
L_80A28930:;
    R(0) = ld16(base, (R(3) + 3540));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = (0 + 0);
    st16(base, (R(3) + 3542), R(0));
}
/* (returns in f1 the depth z by kind (the Wait state stores it in +180): 0x80AD1260 when the
   byte +911 is 1, 0x80AD12A8 for the display type 11 (+3530), else 0x80AD1298) */
static void item_get_z_28a00(GM_CTX) {
    R(0) = ld8(base, (R(3) + 911));
    R(4) = (0 + 0x80AD0000u);
    R(4) = (R(4) + 4352);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28A1C; }
    { uint32_t ea_ = (R(4) + 352); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    return;
L_80A28A1C:;
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28A30; }
    { uint32_t ea_ = (R(4) + 424); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    return;
L_80A28A30:;
    { uint32_t ea_ = (R(4) + 408); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
}
/* (+276 = a constant, then changes state (vfunc +212): to StateID_KinokoMove 0x80B16718 when
   fn_3_89340 says so, else to StateID_StarMove 0x80B16758 for the display type 2 (+3530), else
   to StateID_Wait 0x80B166D8) */
static void item_start_move_state_28a40(GM_CTX) {
    GM_FN(0x80A28A40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 4756); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0x80B10000u);
    R(31) = (R(31) + 26120);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 276); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A28A70u, 0x80A2C110u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28A94; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 272);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28A90u, ctx->ctr, 0);
    goto L_80A28AD4;
L_80A28A94:;
    R(0) = ld16(base, (R(30) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28ABC; }
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 336);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28AB8u, ctx->ctr, 0);
    goto L_80A28AD4;
L_80A28ABC:;
    R(12) = ld32(base, (R(30) + 96));
    R(3) = R(30) |R(30);
    R(4) = (R(31) + 208);
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28AD4u, ctx->ctr, 0);
L_80A28AD4:;
    R(0) = lr;
}
/* (sets bit 0x8000 of +380 (the collider's flags) and adds the collider +328 to the active
   list, a tail call) */
static void item_cc_enable_28bd0(GM_CTX) {
    R(0) = ld32(base, (R(3) + 380));
    R(0) = R(0) | 0x8000u;
    st32(base, (R(3) + 380), R(0));
    R(3) = (R(3) + 328);
    GM_TAIL(0x8008C330u, 0); return;
}
/* (unless the effect phase +3448 is 2: counts the byte +3586 down; at 0, at the position raised
   by a constant (another for the display type 13): phase 0 starts the effect +2748 (its vfunc
   +160) "Wm_ob_itemappear_ss" for type 13 or "Wm_ob_itemappear" with the scale +220 and sets
   phase 1; in phase 1 the effect follows (vfunc +176) and phase 2 follows when that returns 0) */
static void item_appear_effect_28bf0(GM_CTX) {
    GM_FN(0x80A28BF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 3448));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((CR_BIT(ctx, 2))) { goto L_80A28D30; }
    R(4) = ld8(base, (R(3) + 3586));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28C24; }
    R(0) = (R(4) + -1);
    st8(base, (R(3) + 3586), R(0));
L_80A28C24:;
    R(0) = ld8(base, (R(3) + 3586));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28D30; }
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28C68; }
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 4768); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A28C78;
L_80A28C68:;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 4716); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
L_80A28C78:;
    R(0) = ld32(base, (R(3) + 3448));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28CF8; }
    R(0) = ld16(base, (R(3) + 3530));
    R(4) = (0 + 1);
    st32(base, (R(3) + 3448), R(4));
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28CC8; }
    R(12) = ld32(base, (R(3) + 2748));
    R(4) = (0 + 0x80AF0000u);
    R(4) = (R(4) + 4264);
    R(6) = (f + 8);
    R(12) = ld32(base, (R(12) + 160));
    R(8) = (R(3) + 220);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    ctx->ctr = R(12);
    R(3) = (R(3) + 2748);
    GM_CALLV(0x80A28CC4u, ctx->ctr, 0);
    goto L_80A28D30;
L_80A28CC8:;
    R(12) = ld32(base, (R(3) + 2748));
    R(4) = (0 + 0x80AF0000u);
    R(4) = (R(4) + 4284);
    R(6) = (f + 8);
    R(12) = ld32(base, (R(12) + 160));
    R(8) = (R(3) + 220);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    ctx->ctr = R(12);
    R(3) = (R(3) + 2748);
    GM_CALLV(0x80A28CF4u, ctx->ctr, 0);
    goto L_80A28D30;
L_80A28CF8:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28D30; }
    R(12) = ld32(base, (R(3) + 2748));
    R(4) = (f + 8);
    R(6) = (R(3) + 220);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 176));
    ctx->ctr = R(12);
    R(3) = (R(3) + 2748);
    GM_CALLV(0x80A28D20u, ctx->ctr, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28D30; }
    R(0) = (0 + 2);
    st32(base, (R(31) + 3448), R(0));
L_80A28D30:;
    R(0) = lr;
}
/* (creates a landing effect at the position (z raised by a constant) chosen from the table
   0x80AF1114: "Wm_ob_itemlandsmoke", "Wm_ob_itemsndlandsmk" when the foot attribute
   (dBc_c::getFootAttr of +492) is 3, 12 or 15, "Wm_ob_itemsealandsmk" when dBc_c::checkWater at
   the centre (layer +911) finds water) */
static void item_land_effect_28d50(GM_CTX) {
    GM_FN(0x80A28D50); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 4872); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = (0 + 0);
    R(30) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[3].d); }
    R(3) = (R(3) + 492);
    { uint32_t ea_ = (f + 24); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A28D98u, 0x80070720u, 0);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((CR_BIT(ctx, 2))) { goto L_80A28DB4; }
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if ((CR_BIT(ctx, 2))) { goto L_80A28DB4; }
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28DB8; }
L_80A28DB4:;
    R(31) = (0 + 1);
L_80A28DB8:;
    { uint32_t ea_ = (R(30) + 176); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (0 + 0);
    { uint32_t ea_ = (R(30) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 208); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 216); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    R(3) = ld8(base, (R(30) + 911));
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A28DF4u, 0x80075270u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A28E00; }
    R(31) = (0 + 2);
L_80A28E00:;
    R(3) = (0 + 0x80AF0000u);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 4372);
    R(5) = (f + 20);
    R(3) = ld32(base, (R(3) + R(0)));
    R(4) = (0 + 0);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80A28E24u, 0x8016C890u, 0);
    R(0) = lr;
}
/* (at the actor's centre (getCenterPos), dBc_c::getUnitType and getUnitKind for the layer +911;
   when the kind byte is 3 and the type has bit 0x8000, calls 0x800943F0 with that point) */
static void item_unit_check_28e40(GM_CTX) {
    GM_FN(0x80A28E40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(3) = (f + 8);
    R(4) = R(30) |R(30);
    GM_CALLV(0x80A28E64u, 0x8006CED0u, 0);
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld8(base, (R(30) + 911));
    GM_CALLV(0x80A28E74u, 0x80070BA0u, 0);
    R(31) = R(3) |R(3);
    { uint32_t ea_ = (f + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = ld8(base, (R(30) + 911));
    GM_CALLV(0x80A28E88u, 0x80070BF0u, 0);
    R(0) = rotl32(R(3), 16) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28EA4; }
    R(0) = R(31) & 0x8000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A28EA4; }
    R(3) = (f + 8);
    GM_CALLV(0x80A28EA4u, 0x800943F0u, 0);
L_80A28EA4:;
    R(0) = lr;
}
/* (for the display type 2 (+3530): unless the current state (the state manager +916's vfunc
   +40, then that state's vfunc +20) is the state 0x80358044, the effect +2156 (its vfunc +160)
   "Wm_ob_startail" at the point +3084) */
static void item_star_tail_effect_28ec0(GM_CTX) {
    GM_FN(0x80A28EC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28F44; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28EF0u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80360000u);
    R(4) = (R(4) + -32572);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28F08u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A28F44; }
    R(12) = ld32(base, (R(31) + 2156));
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(31) + 2156);
    R(6) = (R(31) + 3084);
    R(12) = ld32(base, (R(12) + 160));
    R(4) = (R(4) + 4384);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80A28F44u, ctx->ctr, 0);
L_80A28F44:;
    R(0) = lr;
}
/* (for the display type 11 (+3530) while +3584 is clear: unless the current state is the state
   0x80358044, the effect +2156 (vfunc +160) "Wm_ob_itempropeller" at the point +3096) */
static void item_propeller_effect_28f60(GM_CTX) {
    GM_FN(0x80A28F60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28FF0; }
    R(0) = ld8(base, (R(3) + 3584));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A28FF0; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28F9Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80360000u);
    R(4) = (R(4) + -32572);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A28FB4u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A28FF0; }
    R(12) = ld32(base, (R(31) + 2156));
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(31) + 2156);
    R(6) = (R(31) + 3096);
    R(12) = ld32(base, (R(12) + 160));
    R(4) = (R(4) + 4400);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    ctx->ctr = R(12);
    GM_CALLV(0x80A28FF0u, ctx->ctr, 0);
L_80A28FF0:;
    R(0) = lr;
}
/* (0x800D8B00 on dQuake_c::m_instance for the player number +3583 with the arguments 7, 2, 0,
   0; a tail call) */
static void item_quake_start_290b0(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(0) = ld8(base, (R(3) + 3583));
    R(3) = ld32(base, (R(4) + -24568));
    R(5) = (0 + 7);
    R(6) = (0 + 2);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_TAIL(0x800D8B00u, 0); return;
}
/* (0x800D8D30 on dQuake_c::m_instance for the player number +3583 with zeros; a tail call) */
static void item_quake_stop_290e0(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(0) = ld8(base, (R(3) + 3583));
    R(3) = ld32(base, (R(4) + -24568));
    R(5) = (0 + 0);
    R(6) = (0 + 0);
    R(4) = (int8_t)R(0);
    R(7) = (0 + 0);
    GM_TAIL(0x800D8D30u, 0); return;
}
/* (the water-flag check 0x80097700 at the position: when it hits, the byte +1117 = 1 and
   returns 1; else 0) */
static void item_water_check_29100(GM_CTX) {
    GM_FN(0x80A29100); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (R(3) + 172);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A2911Cu, 0x80097700u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A29134; }
    R(0) = (0 + 1);
    st8(base, (R(31) + 1117), R(0));
    R(3) = (0 + 1);
    goto L_80A29138;
L_80A29134:;
    R(3) = (0 + 0);
L_80A29138:;
    R(0) = lr;
}
/* (dEn_c::WaterCheck (0x80097170) at the position; in water (+1117), on entering, the speed
   +248 is scaled by a constant and the max fall +276 = that constant times the float
   0x8042C1B8; out of water both get constants) */
static void item_water_speed_29150(GM_CTX) {
    GM_FN(0x80A29150); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (R(3) + 172);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 4352);
    { uint32_t ea_ = (R(31) + 368); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(29) = R(3) |R(3);
    R(30) = ld8(base, (R(3) + 1117));
    GM_CALLV(0x80A29184u, 0x80097170u, 0);
    R(0) = ld8(base, (R(29) + 1117));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A291BC; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A291CC; }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(29) + 248); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 380); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + -15944); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A291CC;
L_80A291BC:;
    { uint32_t ea_ = (R(31) + 400); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 404); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 276); stfs(base, ea_, ctx->f[0].d); }
L_80A291CC:;
    R(0) = lr;
}
/* (binds to the model +1348 the anmChr (+2052) named by the table 0x80AF1190[r4] ("out",
   "out2", "out3", "wait") with the play mode 0x80AD130C[r4], rate a constant; +3464 = r4) */
static void item_set_anim_29220(GM_CTX) {
    GM_FN(0x80A29220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AF0000u);
    R(5) = (R(5) + 4496);
    R(31) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1344);
    R(4) = ld32(base, (R(5) + R(31)));
    GM_CALLV(0x80A29258u, 0x8023A0B0u, 0);
    R(4) = (0 + 0x80AD0000u);
    st32(base, (f + 8), R(3));
    R(4) = (R(4) + 4876);
    R(3) = (R(29) + 2052);
    R(6) = ld32(base, (R(4) + R(31)));
    R(4) = (R(29) + 1348);
    R(5) = (f + 8);
    GM_CALLV(0x80A29278u, 0x801651F0u, 0);
    R(31) = (0 + 0x80AD0000u);
    R(3) = (R(29) + 1348);
    { uint32_t ea_ = (R(31) + 4720); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 2052);
    GM_CALLV(0x80A2928Cu, 0x80169F80u, 0);
    { uint32_t ea_ = (R(31) + 4720); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 2052);
    GM_CALLV(0x80A29298u, 0x801680E0u, 0);
    st32(base, (R(29) + 3464), R(30));
    R(0) = lr;
}
/* (switches to the animation 3 ("wait") with fn_3_86450 unless +3464 already is 3) */
static void item_anim_wait_292c0(GM_CTX) {
    R(0) = ld32(base, (R(3) + 3464));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((CR_BIT(ctx, 2))) return;
    R(4) = (0 + 3);
    GM_TAIL(0x80A29220u, 0); return;
}
/* (fn_3_86450(this, 1): the animation "out2", a tail call) */
static void item_anim_out2_292e0(GM_CTX) {
    R(4) = (0 + 1);
    GM_TAIL(0x80A29220u, 0); return;
}
/* (the begin of daEnItem_c::StateID_Wait: +3568 = 0, +3571 = 0, +3588 = 1, +3572 = 1, +3436 =
   60 for the display type 14, then the water check fn_3_86330 (a tail call)) */
static void item_state_wait_begin_29cd0(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    R(5) = (0 + 0);
    R(4) = (0 + 1);
    st16(base, (R(3) + 3568), R(5));
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    st8(base, (R(3) + 3571), R(5));
    st32(base, (R(3) + 3588), R(4));
    st8(base, (R(3) + 3572), R(4));
    if ((!CR_BIT(ctx, 2))) { goto L_80A29CFC; }
    R(0) = (0 + 60);
    st32(base, (R(3) + 3436), R(0));
L_80A29CFC:;
    GM_TAIL(0x80A29100u, 0); return;
}
/* (the end of daEnItem_c::StateID_Wait: empty) */
static void item_state_wait_end_29d00(GM_CTX) {

}
/* (the execute of daEnItem_c::StateID_Wait: calcSpeedY, posMove, the timer and appear-effect
   steps; unless the timer flag +3542 is set: floating (+3488) it stops and bobs on the water
   line of dBg_c (a sine of +3568, stepped by 1024) drifting with dWaterEntryMng_c's +2240,
   otherwise dEn_c::EnBgCheck: on ground it stops (landing effect and the wait animation when
   due), a ceiling hit sets +236, type 14 counts +3436 down to StateID_KinokoMove 0x80B16718,
   then the water speeds; when crushed (HasamareBgCheck) 0x80A28700 and return; then z from
   fn_3_85C30, the collider enabled once the phase +3476 = 3 is done (by speed or by the count
   +3532), the model update, fn_3_85430 and 0x80A28330 / 0x80A287B0; +3572 = landed) */
static void item_state_wait_exec_29d10(GM_CTX) {
    GM_FN(0x80A29D10); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 4352);
    R(29) = R(3) |R(3);
    GM_CALLV(0x80A29D44u, 0x8006CDE0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29D4Cu, 0x800955F0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29D54u, 0x80A28910u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29D5Cu, 0x80A28BF0u, 0);
    R(0) = ld16(base, (R(29) + 3542));
    R(30) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F10; }
    R(0) = ld32(base, (R(29) + 3488));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A29E08; }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 364); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -25136));
    { uint32_t ea_ = (R(29) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(3) + 0x90000u);
    { uint32_t ea_ = (R(3) + -316); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A29EF4; }
    { uint32_t ea_ = (R(31) + 148); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (f + 8);
    { uint32_t ea_ = (R(31) + 416); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 232); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d - ctx->f[0].d);
    R(3) = ld32(base, (R(3) + -24320));
    R(0) = (int16_t)ld16(base, (R(29) + 3568));
    { uint32_t ea_ = (R(3) + 2240); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + 644); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80A29DE8u, 0x80237BD0u, 0);
    { uint32_t ea_ = (R(31) + 416); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (int16_t)ld16(base, (R(29) + 3568));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    R(0) = (R(3) + 1024);
    st16(base, (R(29) + 3568), R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[0].d);
    { uint32_t ea_ = (R(29) + 176); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A29EF4;
L_80A29E08:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29E10u, 0x80096E60u, 0);
    R(28) = R(3) |R(3);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29E1Cu, 0x80A28E40u, 0);
    R(0) = R(28) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A29E64; }
    R(0) = ld32(base, (R(29) + 3588));
    R(3) = (0 + 1);
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(30) = (0 + 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    st8(base, (R(29) + 3571), R(3));
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 232); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80A29E54; }
    R(0) = ld8(base, (R(29) + 3572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29E64; }
L_80A29E54:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29E5Cu, 0x80A28D50u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29E64u, 0x80A292C0u, 0);
L_80A29E64:;
    R(0) = R(28) & 0x2u;
    CR0(ctx, R(0));
    R(0) = (0 + 0);
    st32(base, (R(29) + 3588), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A29E7C; }
    { uint32_t ea_ = (R(31) + 456); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80A29E7C:;
    R(0) = ld16(base, (R(29) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xEu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29ECC; }
    cr_cmp_u(ctx, 0, R(30), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29ECC; }
    R(3) = ld32(base, (R(29) + 3436));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A29EA4; }
    R(0) = (R(3) + -1);
    st32(base, (R(29) + 3436), R(0));
L_80A29EA4:;
    R(0) = ld32(base, (R(29) + 3436));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29ECC; }
    R(12) = ld32(base, (R(29) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(29) |R(29);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 26392);
    ctx->ctr = R(12);
    GM_CALLV(0x80A29ECCu, ctx->ctr, 0);
L_80A29ECC:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29ED4u, 0x80A29150u, 0);
    R(0) = ld8(base, (R(29) + 3571));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29EF4; }
    R(0) = ld32(base, (R(29) + 3492));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29EF4; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29EF4u, 0x80A289B0u, 0);
L_80A29EF4:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29EFCu, 0x80065110u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A29F10; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29F0Cu, 0x80A28700u, 0);
    goto L_80A29FC4;
L_80A29F10:;
    R(0) = ld32(base, (R(29) + 3488));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F28; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29F24u, 0x80A28A00u, 0);
    { uint32_t ea_ = (R(29) + 180); stfs(base, ea_, ctx->f[1].d); }
L_80A29F28:;
    R(0) = ld32(base, (R(29) + 3476));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F98; }
    R(0) = ld32(base, (R(29) + 3484));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F68; }
    { uint32_t ea_ = (R(29) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F98; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29F5Cu, 0x80A28BD0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(29) + 3476), R(0));
    goto L_80A29F98;
L_80A29F68:;
    R(3) = ld16(base, (R(29) + 3532));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A29F7C; }
    R(0) = (R(3) + -1);
    st16(base, (R(29) + 3532), R(0));
L_80A29F7C:;
    R(0) = ld16(base, (R(29) + 3532));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29F98; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29F90u, 0x80A28BD0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(29) + 3476), R(0));
L_80A29F98:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29FA0u, 0x80A28270u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29FA8u, 0x80A28200u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29FB0u, 0x80A28330u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A29FC0; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A29FC0u, 0x80A287B0u, 0);
L_80A29FC0:;
    st8(base, (R(29) + 3572), R(30));
L_80A29FC4:;
    R(0) = lr;
}
/* (the begin of daEnItem_c::StateID_KinokoMove: the x speed +232 from fn_3_84DE0, or the
   constant 0x80AD1194 when +3579 is set; +3572 = 1, +3588 = 1; when the water check fn_3_86330
   hits, +248 and +276 scaled by a constant (the latter with the float 0x8042C1B8); +3600 = 1) */
static void item_state_kinokomove_begin_29ff0(GM_CTX) {
    GM_FN(0x80A29FF0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld8(base, (R(3) + 3579));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A01C; }
    GM_CALLV(0x80A2A014u, 0x80A27BB0u, 0);
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[1].d); }
    goto L_80A2A028;
L_80A2A01C:;
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 4500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[0].d); }
L_80A2A028:;
    R(0) = (0 + 1);
    st8(base, (R(31) + 3572), R(0));
    R(3) = R(31) |R(31);
    st32(base, (R(31) + 3588), R(0));
    GM_CALLV(0x80A2A03Cu, 0x80A29100u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2A068; }
    R(4) = (0 + 0x80AD0000u);
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 248); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 4732); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + -15944); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 276); stfs(base, ea_, ctx->f[0].d); }
L_80A2A068:;
    R(0) = (0 + 1);
    st8(base, (R(31) + 3600), R(0));
    R(0) = lr;
}
/* (the end of daEnItem_c::StateID_KinokoMove: empty) */
static void item_state_kinokomove_end_2a090(GM_CTX) {

}
/* (the execute of daEnItem_c::StateID_KinokoMove: calcSpeedY, posMove, the timer and
   appear-effect steps; unless the timer flag +3542 is set: dEn_c::EnBgCheck and the unit check;
   on ground the x speed is refreshed (phases 4 and 7, and +3579 1 -> 2), the landing effect and
   wait animation when due, +3600 = 1 (else 0); a wall hit (bit 0x4) turns it round (+840
   flipped, +232 negated), a ceiling hit sets +236; the water speeds; crushed (HasamareBgCheck)
   -> 0x80A28700 and return; then z from fn_3_85C30, the collider enabled once phase 3 has +236
   <= 0, 0x80A28330 / 0x80A287B0, fn_3_85430, the model update; +3572 = landed) */
static void item_state_kinokomove_exec_2a0a0(GM_CTX) {
    GM_FN(0x80A2A0A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A2A0C0u, 0x8006CDE0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A0C8u, 0x800955F0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A0D0u, 0x80A28910u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A0D8u, 0x80A28BF0u, 0);
    R(0) = ld16(base, (R(30) + 3542));
    R(31) = (0 + 0);
    { uint32_t ea_ = (R(30) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A1FC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A108u, 0x80096E60u, 0);
    R(29) = R(3) |R(3);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A114u, 0x80A28E40u, 0);
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A2A194; }
    R(0) = ld32(base, (R(30) + 3476));
    R(31) = (0 + 1);
    cr_cmp_u(ctx, 0, R(0), 0x4u);
    if ((CR_BIT(ctx, 2))) { goto L_80A2A134; }
    cr_cmp_u(ctx, 0, R(0), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A140; }
L_80A2A134:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A13Cu, 0x80A27BB0u, 0);
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[1].d); }
L_80A2A140:;
    R(0) = ld8(base, (R(30) + 3579));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A160; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A154u, 0x80A27BB0u, 0);
    R(0) = (0 + 2);
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[1].d); }
    st8(base, (R(30) + 3579), R(0));
L_80A2A160:;
    R(0) = ld32(base, (R(30) + 3588));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A178; }
    R(0) = ld8(base, (R(30) + 3572));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A188; }
L_80A2A178:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A180u, 0x80A28D50u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A188u, 0x80A292C0u, 0);
L_80A2A188:;
    R(0) = (0 + 1);
    st8(base, (R(30) + 3600), R(0));
    goto L_80A2A19C;
L_80A2A194:;
    R(0) = (0 + 0);
    st8(base, (R(30) + 3600), R(0));
L_80A2A19C:;
    R(0) = R(29) & 0x4u;
    CR0(ctx, R(0));
    R(0) = (0 + 0);
    st32(base, (R(30) + 3588), R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A2A1C4; }
    { uint32_t ea_ = (R(30) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = ld8(base, (R(30) + 840));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(0) = R(0) ^ 0x1u;
    st8(base, (R(30) + 840), R(0));
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[0].d); }
L_80A2A1C4:;
    R(0) = R(29) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A2A1D8; }
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 4808); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80A2A1D8:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A1E0u, 0x80A29150u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A1E8u, 0x80065110u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2A1FC; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A1F8u, 0x80A28700u, 0);
    goto L_80A2A268;
L_80A2A1FC:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A204u, 0x80A28A00u, 0);
    R(0) = ld32(base, (R(30) + 3476));
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A23C; }
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(30) + 236); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A23C; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A234u, 0x80A28BD0u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 3476), R(0));
L_80A2A23C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A244u, 0x80A28330u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2A254; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A254u, 0x80A287B0u, 0);
L_80A2A254:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A25Cu, 0x80A28200u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2A264u, 0x80A28270u, 0);
    st8(base, (R(30) + 3572), R(31));
L_80A2A268:;
    R(0) = lr;
}
/* (the begin of daEnItem_c::StateID_CoinJump: for the mode +3480 = 3 the y is lowered by a
   constant, +236 = 0 and the box floats +792..+804 and +824..+836 set from constants; otherwise
   +236, +244, +248, +276 from constants and the count +3532 = 28; then the water check, z from
   fn_3_85C30, +1117 = 0, and for mode 3 the speeds +244..+252 / +276 from other constants and
   +3532 = 28) */
static void item_state_coinjump_begin_2aac0(GM_CTX) {
    GM_FN(0x80A2AAC0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 4352);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 3480));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2AB54; }
    { uint32_t ea_ = (R(3) + 176); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(4) = (R(31) + 184);
    { uint32_t ea_ = (R(31) + 656); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 660); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 664); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    { uint32_t ea_ = (R(31) + 148); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 4); ctx->f[6].d = ctx->ps1[6] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 184); ctx->f[7].d = ctx->ps1[7] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 12); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 8); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 176); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 800); stfs(base, ea_, ctx->f[7].d); }
    { uint32_t ea_ = (R(3) + 804); stfs(base, ea_, ctx->f[6].d); }
    { uint32_t ea_ = (R(3) + 792); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(3) + 796); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 824); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 828); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 832); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 836); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A2AB84;
L_80A2AB54:;
    { uint32_t ea_ = (R(31) + 392); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    R(0) = (0 + 28);
    { uint32_t ea_ = (R(31) + 404); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 368); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 400); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 236); stfs(base, ea_, ctx->f[4].d); }
    st16(base, (R(3) + 3532), R(0));
    { uint32_t ea_ = (R(3) + 276); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 252); stfs(base, ea_, ctx->f[0].d); }
L_80A2AB84:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2AB8Cu, 0x80A29100u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A2AB94u, 0x80A28A00u, 0);
    R(0) = ld32(base, (R(30) + 3480));
    R(3) = (0 + 0);
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    st8(base, (R(30) + 1117), R(3));
    if ((!CR_BIT(ctx, 2))) { goto L_80A2ABD4; }
    { uint32_t ea_ = (R(31) + 668); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(0) = (0 + 28);
    { uint32_t ea_ = (R(31) + 368); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 648); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 244); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 252); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(30) + 3532), R(0));
L_80A2ABD4:;
    R(0) = lr;
}
/* (the execute of daEnItem_c::StateID_CoinJump: calcSpeedY, posMove, the Y angle +258 turned by
   4096; counts +3532 down (in mode 3 the y then rises by a constant each frame); at the end the
   coin is given to the player +3472 (dScStage_c::m_isStaffCredit: StaffCreditsAddCoin, else
   daPyMng_c::incCoin 0x80060250), dScoreMng_c::ScoreSet for this and that player, then
   fBase_c::Delete) */
static void item_state_coinjump_exec_2ac00(GM_CTX) {
    GM_FN(0x80A2AC00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A2AC18u, 0x8006CDE0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A2AC20u, 0x800955F0u, 0);
    R(0) = ld32(base, (R(31) + 3480));
    R(4) = (0 + 0);
    R(3) = (int16_t)ld16(base, (R(31) + 258));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    R(0) = (R(3) + 4096);
    st16(base, (R(31) + 258), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A2AC70; }
    R(3) = ld16(base, (R(31) + 3532));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2AC54; }
    R(0) = (R(3) + -1);
    st16(base, (R(31) + 3532), R(0));
    goto L_80A2AC8C;
L_80A2AC54:;
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A2AC8C;
L_80A2AC70:;
    R(3) = ld16(base, (R(31) + 3532));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2AC88; }
    R(0) = (R(3) + -1);
    st16(base, (R(31) + 3532), R(0));
    goto L_80A2AC8C;
L_80A2AC88:;
    R(4) = (0 + 1);
L_80A2AC8C:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2ACE8; }
    R(3) = (0 + 0x80430000u);
    R(0) = ld8(base, (R(3) + -24033));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2ACB0; }
    R(3) = ld32(base, (R(31) + 3472));
    GM_CALLV(0x80A2ACACu, 0x800B5180u, 0);
    goto L_80A2ACBC;
L_80A2ACB0:;
    R(0) = ld32(base, (R(31) + 3472));
    R(3) = (int8_t)R(0);
    GM_CALLV(0x80A2ACBCu, 0x80060250u, 0);
L_80A2ACBC:;
    R(3) = (0 + 0x80AD0000u);
    R(5) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(3) + 4500); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = R(31) |R(31);
    R(3) = ld32(base, (R(5) + -24496));
    R(5) = (0 + 0);
    ctx->f[2].u = ctx->f[1].u;
    R(6) = ld32(base, (R(31) + 3472));
    GM_CALLV(0x80A2ACE0u, 0x800E20A0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A2ACE8u, 0x80162510u, 0);
L_80A2ACE8:;
    R(0) = lr;
}
/* (the begin of daEnItem_c::StateID_ObliquelyJumpMove: the speeds +244..+252 from constants;
   except for the display type 11 the bg sensors are set (dBc_c::set on +492 with the foot data
   +3028 = 0x800, the sensors 0x80AD1204 / 0x80AD1210), +568 = x, +276 a constant and the "out2"
   animation; for type 11 +3528 = 1, only the foot sensor set, +568 = x, +276 and z +180 from
   constants, +3452 = 32; then +3444 = 8, +3586 = 2, +3448 = 0, +3500 = 2, +3516 = 0) */
static void item_state_obliquelyjump_begin_2aeb0(GM_CTX) {
    GM_FN(0x80A2AEB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 4352);
    R(30) = R(3) |R(3);
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((CR_BIT(ctx, 2))) { goto L_80A2AF40; }
    { uint32_t ea_ = (R(31) + 368); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(8) = (0 + 0);
    { uint32_t ea_ = (R(31) + 400); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 2048);
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[2].d); }
    R(5) = (R(3) + 3028);
    R(6) = (R(31) + 260);
    R(7) = (R(31) + 272);
    { uint32_t ea_ = (R(3) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 252); stfs(base, ea_, ctx->f[0].d); }
    st8(base, (R(3) + 3572), R(8));
    st32(base, (R(3) + 3028), R(0));
    st32(base, (R(3) + 3032), R(8));
    st32(base, (R(3) + 3036), R(8));
    R(3) = (R(3) + 492);
    GM_CALLV(0x80A2AF24u, 0x8006D090u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 404); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 568); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A2AF3Cu, 0x80A292E0u, 0);
    goto L_80A2AF98;
L_80A2AF40:;
    { uint32_t ea_ = (R(31) + 368); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(31) + 592); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(6) = (R(31) + 260);
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[2].d); }
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    { uint32_t ea_ = (R(3) + 248); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 252); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(3) + 3528), R(0));
    R(3) = (R(3) + 492);
    GM_CALLV(0x80A2AF78u, 0x8006D090u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(0) = (0 + 32);
    { uint32_t ea_ = (R(31) + 616); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 424); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 568); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 276); stfs(base, ea_, ctx->f[1].d); }
    st32(base, (R(30) + 3452), R(0));
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[0].d); }
L_80A2AF98:;
    R(3) = (0 + 2);
    R(0) = (0 + 0);
    R(4) = (0 + 8);
    st32(base, (R(30) + 3444), R(4));
    st8(base, (R(30) + 3586), R(3));
    st32(base, (R(30) + 3448), R(0));
    st32(base, (R(30) + 3500), R(3));
    st32(base, (R(30) + 3516), R(0));
    R(0) = lr;
}
/* (the end of daEnItem_c::StateID_ObliquelyJumpMove: empty) */
static void item_state_obliquelyjump_end_2afd0(GM_CTX) {

}
/* (the execute of daEnItem_c::StateID_ObliquelyJumpMove: counts +3444 down (the collider
   enabled at 1) and runs 0x80A28330 except for type 11 before it ends; calcSpeedY and posMove
   unless +3516; the appear effect; type 11 goes on in 0x80A29430; otherwise, once +3444 is 0,
   the landing phases (fn_3_85170) and dEn_c::EnBgCheckFoot, with checkHead and EnBgCheckWall
   (which turns the x speed round); landing alone (no head or wall hit) gives the wait animation
   and the move state (fn_3_85C70); then the water speeds and the model update) */
static void item_state_obliquelyjump_exec_2afe0(GM_CTX) {
    GM_FN(0x80A2AFE0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(29) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 3444));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2B010; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 3444), R(0));
L_80A2B010:;
    R(0) = ld32(base, (R(3) + 3444));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B024; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B024u, 0x80A28BD0u, 0);
L_80A2B024:;
    R(0) = ld16(base, (R(29) + 3530));
    R(3) = (0 + 0);
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B048; }
    R(0) = ld32(base, (R(29) + 3444));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B04C; }
    R(3) = (0 + 1);
    goto L_80A2B04C;
L_80A2B048:;
    R(3) = (0 + 1);
L_80A2B04C:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2B05C; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B05Cu, 0x80A28330u, 0);
L_80A2B05C:;
    R(0) = ld32(base, (R(29) + 3516));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B078; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B070u, 0x8006CDE0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B078u, 0x800955F0u, 0);
L_80A2B078:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B080u, 0x80A28BF0u, 0);
    R(0) = ld16(base, (R(29) + 3530));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B098; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B094u, 0x80A29430u, 0);
    goto L_80A2B144;
L_80A2B098:;
    R(0) = ld32(base, (R(29) + 3444));
    R(31) = (0 + 0);
    R(30) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B0E4; }
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80A2B0B8u, 0x80A27F40u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B0C0u, 0x80096F60u, 0);
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 492);
    GM_CALLV(0x80A2B0CCu, 0x80070CB0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2B0E4; }
    R(3) = (0 + 0x80AD0000u);
    R(31) = R(31) | 0x1u;
    { uint32_t ea_ = (R(3) + 4500); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80A2B0E4:;
    R(4) = R(30) |R(30);
    R(3) = (R(29) + 492);
    GM_CALLV(0x80A2B0F0u, 0x8006EF40u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2B0FC; }
    R(31) = R(31) | 0x2u;
L_80A2B0FC:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B104u, 0x80097050u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2B11C; }
    { uint32_t ea_ = (R(29) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(31) = R(31) | 0x4u;
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(29) + 232); stfs(base, ea_, ctx->f[0].d); }
L_80A2B11C:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2B134; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B12Cu, 0x80A292C0u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B134u, 0x80A28A40u, 0);
L_80A2B134:;
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B13Cu, 0x80A29150u, 0);
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2B144u, 0x80A28270u, 0);
L_80A2B144:;
    R(0) = lr;
}
/* (the end of daEnItem_c::StateID_BlockAppearMultiJumpUp: a tail call of the ObliquelyJumpMove
   end fn_3_88200 (empty)) */
static void item_state_bamjumpup_end_2b2d0(GM_CTX) {
    GM_TAIL(0x80A2AFD0u, 0); return;
}
/* (the execute of daEnItem_c::StateID_BlockAppearMultiJumpUp: a tail call of the
   ObliquelyJumpMove execute fn_3_88210) */
static void item_state_bamjumpup_exec_2b2e0(GM_CTX) {
    GM_TAIL(0x80A2AFE0u, 0); return;
}
/* (sets the display type +3530 from the kind +3468 through the jump table 0x80AF11A4: 1 -> 2, 2
   and 4 -> 3, 7 -> 6, 9 -> 1, 25 -> 13; 0 -> 1 when GetWhetherPlayerCanGetPowerupOrNot
   (0x80A2BEA0) answers 1; 14 -> 4, 17 -> 14, 21 -> 11 when r4 or +3432 is set or that check
   answers 1; everything else 0) */
static void item_set_display_type_2bf20(GM_CTX) {
    GM_FN(0x80A2BF20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0);
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 3468));
    st16(base, (R(3) + 3530), R(5));
    cr_cmp_u(ctx, 0, R(0), 0x19u);
    if ((CR_BIT(ctx, 1))) { goto L_80A2C058; }
    R(5) = (0 + 0x80AF0000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = (R(5) + 4516);
    R(5) = ld32(base, (R(5) + R(0)));
    ctx->ctr = R(5);
    { switch (ctx->ctr) { case 0x80A2BF60u: goto L_80A2BF60; case 0x80A2BF78u: goto L_80A2BF78; case 0x80A2BFB0u: goto L_80A2BFB0; case 0x80A2BFE8u: goto L_80A2BFE8; case 0x80A2C020u: goto L_80A2C020; case 0x80A2C02Cu: goto L_80A2C02C; case 0x80A2C038u: goto L_80A2C038; case 0x80A2C044u: goto L_80A2C044; case 0x80A2C050u: goto L_80A2C050; case 0x80A2C058u: goto L_80A2C058; default: rt_fatal("80A2BF20: jump table target %08X", ctx->ctr); return; } }
L_80A2BF60:;
    GM_CALLV(0x80A2BF64u, 0x80A2BEA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C058; }
    R(0) = (0 + 1);
    st16(base, (R(31) + 3530), R(0));
    goto L_80A2C058;
L_80A2BF78:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2BF8C; }
    R(0) = ld32(base, (R(3) + 3432));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2BF98; }
L_80A2BF8C:;
    R(0) = (0 + 4);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2BF98:;
    GM_CALLV(0x80A2BF9Cu, 0x80A2BEA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C058; }
    R(0) = (0 + 4);
    st16(base, (R(31) + 3530), R(0));
    goto L_80A2C058;
L_80A2BFB0:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2BFC4; }
    R(0) = ld32(base, (R(3) + 3432));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2BFD0; }
L_80A2BFC4:;
    R(0) = (0 + 11);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2BFD0:;
    GM_CALLV(0x80A2BFD4u, 0x80A2BEA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C058; }
    R(0) = (0 + 11);
    st16(base, (R(31) + 3530), R(0));
    goto L_80A2C058;
L_80A2BFE8:;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2BFFC; }
    R(0) = ld32(base, (R(3) + 3432));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C008; }
L_80A2BFFC:;
    R(0) = (0 + 14);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2C008:;
    GM_CALLV(0x80A2C00Cu, 0x80A2BEA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C058; }
    R(0) = (0 + 14);
    st16(base, (R(31) + 3530), R(0));
    goto L_80A2C058;
L_80A2C020:;
    R(0) = (0 + 2);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2C02C:;
    R(0) = (0 + 6);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2C038:;
    R(0) = (0 + 1);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2C044:;
    R(0) = (0 + 13);
    st16(base, (R(3) + 3530), R(0));
    goto L_80A2C058;
L_80A2C050:;
    R(0) = (0 + 3);
    st16(base, (R(3) + 3530), R(0));
L_80A2C058:;
    R(0) = lr;
}
/* (sets the display type +3530 from the kind +3468 with no checks: 9 -> 1, 14 -> 4, 21 -> 11,
   17 -> 14, 1 -> 2, 7 -> 6, 25 -> 13, else 0) */
static void item_set_display_type_raw_2c070(GM_CTX) {
    R(4) = ld32(base, (R(3) + 3468));
    R(0) = (0 + 0);
    st16(base, (R(3) + 3530), R(0));
    cr_cmp_u(ctx, 0, R(4), 0x9u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C090; }
    R(0) = (0 + 1);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C090:;
    cr_cmp_u(ctx, 0, R(4), 0xEu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C0A4; }
    R(0) = (0 + 4);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C0A4:;
    cr_cmp_u(ctx, 0, R(4), 0x15u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C0B8; }
    R(0) = (0 + 11);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C0B8:;
    cr_cmp_u(ctx, 0, R(4), 0x11u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C0CC; }
    R(0) = (0 + 14);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C0CC:;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C0E0; }
    R(0) = (0 + 2);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C0E0:;
    cr_cmp_u(ctx, 0, R(4), 0x7u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C0F4; }
    R(0) = (0 + 6);
    st16(base, (R(3) + 3530), R(0));
    return;
L_80A2C0F4:;
    cr_cmp_u(ctx, 0, R(4), 0x19u);
    if ((!CR_BIT(ctx, 2))) return;
    R(0) = (0 + 13);
    st16(base, (R(3) + 3530), R(0));
}
/* (whether the display type +3530 is 0, 6 or 13; 1 or 0) */
static void item_is_walker_type_2c110(GM_CTX) {
    R(0) = ld16(base, (R(3) + 3530));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C12C; }
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C12C; }
    cr_cmp_u(ctx, 0, R(0), 0xDu);
    if ((!CR_BIT(ctx, 2))) { goto L_80A2C134; }
L_80A2C12C:;
    R(3) = (0 + 1);
    return;
L_80A2C134:;
    R(3) = (0 + 0);
}
/* (for the display types 3, 15 and 16 (+3530) the byte +877 = 0) */
static void item_clear_877_by_type_2c140(GM_CTX) {
    R(4) = ld16(base, (R(3) + 3530));
    cr_cmp_u(ctx, 0, R(4), 0x3u);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C160; }
    R(4) = (R(4) + 0x10000u);
    R(0) = (R(4) + -15);
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if ((CR_BIT(ctx, 1))) return;
L_80A2C160:;
    R(0) = (0 + 0);
    st8(base, (R(3) + 877), R(0));
}
/* (the destructor of daEnItem_c: the light mask +3628 (0x8016A780), the two 12-entry arrays
   +3228 and +3108 (0x809A2EE0), the effect +2748, the two mEf::levelEffect_c +2452 and +2156
   (cleanup, EGG::Effect's destructor), the anmTexPat_c +2112, the fanm_c +2052, the ten mdl_c
   at +1412, the mdl_c +1348, the dHeapAllocator_c +1316, dEn_c's destructor; freed from the
   game heap when r4 > 0; returns this) */
static void item_dtor_2c170(GM_CTX) {
    GM_FN(0x80A2C170); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C2AC; }
    R(4) = (0 + -1);
    R(3) = (R(3) + 3628);
    GM_CALLV(0x80A2C1A4u, 0x8016A780u, 0);
    R(31) = (0 + 0x809A0000u);
    R(3) = (R(29) + 3228);
    R(4) = (R(31) + 12000);
    R(5) = (0 + 12);
    R(6) = (0 + 10);
    GM_CALLV(0x80A2C1BCu, 0x802DCA98u, 0);
    R(3) = (R(29) + 3108);
    R(4) = (R(31) + 12000);
    R(5) = (0 + 12);
    R(6) = (0 + 10);
    GM_CALLV(0x80A2C1D0u, 0x802DCA98u, 0);
    { uint32_t a_ = R(29); R(3) = a_ + 0xABCu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A2C1E4; }
    if ((CR_BIT(ctx, 2))) { goto L_80A2C1E4; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A2C1E4u, 0x802D7B20u, 0);
L_80A2C1E4:;
    { uint32_t a_ = R(29); R(31) = a_ + 0x994u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80A2C214; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x80A2C200u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C214; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A2C214u, 0x802D7B20u, 0);
L_80A2C214:;
    { uint32_t a_ = R(29); R(31) = a_ + 0x86Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80A2C244; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x80A2C230u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A2C244; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A2C244u, 0x802D7B20u, 0);
L_80A2C244:;
    R(3) = (R(29) + 2112);
    R(4) = (0 + -1);
    GM_CALLV(0x80A2C250u, 0x80166A70u, 0);
    { uint32_t a_ = R(29); R(3) = a_ + 0x804u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A2C260; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A2C260u, 0x80168D80u, 0);
L_80A2C260:;
    R(4) = (0 + 0x80170000u);
    R(3) = (R(29) + 1412);
    R(4) = (R(4) + -25312);
    R(5) = (0 + 64);
    R(6) = (0 + 10);
    GM_CALLV(0x80A2C278u, 0x802DCA98u, 0);
    R(3) = (R(29) + 1348);
    R(4) = (0 + -1);
    GM_CALLV(0x80A2C284u, 0x80169D20u, 0);
    R(3) = (R(29) + 1316);
    R(4) = (0 + -1);
    GM_CALLV(0x80A2C290u, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80A2C29Cu, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80A2C2AC; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A2C2ACu, 0x80162920u, 0);
L_80A2C2AC:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (the static initialiser of daEnItem_c's states: UpMove, DownMove, DropMove, Wait, KinokoMove,
   StarMove, PropellerMove, EggCreateUp, ObliquelyMove, MeterDropMove, CoinJump, ControlMove,
   FreeDrop, ObliquelyJumpMove, BlockAppearMultiJumpUp, BlockAppearMultiJumpDown, BigCoinJump,
   BigCoinBreak, AkoyaLinkWait, RedCoinFlash as sFStateID_c (vtable 0x80AF1B74) at 0x80B16618 +
   64*k (destructor 0x80A2D2A0), then EatOut at 0x80B16B14 as an sFStateVirtualID_c (vtable
   0x80AF1B40, destructor 0x80A2D300) over the base fn_3_8A590() = the dEn_c state 0x80358104
   (EatOut)) */
static void item_sinit_2c2d0(GM_CTX) {
    GM_FN(0x80A2C2D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 800);
    R(28) = (0 + 0x80AF0000u);
    R(29) = (0 + 0x80B10000u);
    R(28) = (R(28) + 3656);
    R(3) = (R(28) + 1840);
    R(27) = ld32(base, (R(28) + 1840));
    R(6) = (R(28) + 1852);
    R(5) = (R(28) + 1864);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + 26120);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 2596);
    R(10) = ld32(base, (R(28) + 1852));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1864));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 728), R(27));
    st32(base, (f + 732), R(12));
    st32(base, (f + 736), R(11));
    st32(base, (f + 740), R(10));
    st32(base, (f + 744), R(9));
    st32(base, (f + 748), R(8));
    st32(base, (f + 752), R(7));
    st32(base, (f + 756), R(6));
    st32(base, (f + 760), R(0));
    GM_CALLV(0x80A2C354u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 752));
    R(30) = (R(30) + 7028);
    R(12) = ld32(base, (f + 756));
    R(31) = (0 + 0x80A30000u);
    R(11) = ld32(base, (f + 760));
    R(4) = (R(31) + -11616);
    R(10) = ld32(base, (f + 740));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 744));
    R(8) = ld32(base, (f + 748));
    R(7) = ld32(base, (f + 728));
    R(6) = ld32(base, (f + 732));
    R(0) = ld32(base, (f + 736));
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
    GM_CALLV(0x80A2C3BCu, 0x809A2E40u, 0);
    R(3) = (R(28) + 1876);
    R(6) = (R(28) + 1888);
    R(5) = (R(28) + 1900);
    R(27) = ld32(base, (R(28) + 1876));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2624);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 1888));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1900));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 692), R(27));
    st32(base, (f + 696), R(12));
    st32(base, (f + 700), R(11));
    st32(base, (f + 704), R(10));
    st32(base, (f + 708), R(9));
    st32(base, (f + 712), R(8));
    st32(base, (f + 716), R(7));
    st32(base, (f + 720), R(6));
    st32(base, (f + 724), R(0));
    GM_CALLV(0x80A2C41Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 716));
    R(12) = ld32(base, (f + 720));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 724));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 704));
    R(9) = ld32(base, (f + 708));
    R(8) = ld32(base, (f + 712));
    R(7) = ld32(base, (f + 692));
    R(6) = ld32(base, (f + 696));
    R(0) = ld32(base, (f + 700));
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
    GM_CALLV(0x80A2C478u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1912);
    R(6) = (R(28) + 1924);
    R(5) = (R(28) + 1936);
    R(27) = ld32(base, (R(28) + 1912));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2656);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 1924));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1936));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 656), R(27));
    st32(base, (f + 660), R(12));
    st32(base, (f + 664), R(11));
    st32(base, (f + 668), R(10));
    st32(base, (f + 672), R(9));
    st32(base, (f + 676), R(8));
    st32(base, (f + 680), R(7));
    st32(base, (f + 684), R(6));
    st32(base, (f + 688), R(0));
    GM_CALLV(0x80A2C4D8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(27) = ld32(base, (f + 680));
    R(12) = ld32(base, (f + 684));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 688));
    R(5) = (R(29) + 128);
    R(10) = ld32(base, (f + 668));
    R(9) = ld32(base, (f + 672));
    R(8) = ld32(base, (f + 676));
    R(7) = ld32(base, (f + 656));
    R(6) = ld32(base, (f + 660));
    R(0) = ld32(base, (f + 664));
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
    GM_CALLV(0x80A2C534u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1948);
    R(6) = (R(28) + 1960);
    R(5) = (R(28) + 1972);
    R(27) = ld32(base, (R(28) + 1948));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2688);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 1960));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 1972));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 620), R(27));
    st32(base, (f + 624), R(12));
    st32(base, (f + 628), R(11));
    st32(base, (f + 632), R(10));
    st32(base, (f + 636), R(9));
    st32(base, (f + 640), R(8));
    st32(base, (f + 644), R(7));
    st32(base, (f + 648), R(6));
    st32(base, (f + 652), R(0));
    GM_CALLV(0x80A2C594u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(27) = ld32(base, (f + 644));
    R(12) = ld32(base, (f + 648));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 652));
    R(5) = (R(29) + 192);
    R(10) = ld32(base, (f + 632));
    R(9) = ld32(base, (f + 636));
    R(8) = ld32(base, (f + 640));
    R(7) = ld32(base, (f + 620));
    R(6) = ld32(base, (f + 624));
    R(0) = ld32(base, (f + 628));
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
    GM_CALLV(0x80A2C5F0u, 0x809A2E40u, 0);
    R(3) = (R(28) + 1984);
    R(6) = (R(28) + 1996);
    R(5) = (R(28) + 2008);
    R(27) = ld32(base, (R(28) + 1984));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2716);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 1996));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2008));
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
    GM_CALLV(0x80A2C650u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(27) = ld32(base, (f + 608));
    R(12) = ld32(base, (f + 612));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 616));
    R(5) = (R(29) + 256);
    R(10) = ld32(base, (f + 596));
    R(9) = ld32(base, (f + 600));
    R(8) = ld32(base, (f + 604));
    R(7) = ld32(base, (f + 584));
    R(6) = ld32(base, (f + 588));
    R(0) = ld32(base, (f + 592));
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
    GM_CALLV(0x80A2C6ACu, 0x809A2E40u, 0);
    R(3) = (R(28) + 2020);
    R(6) = (R(28) + 2032);
    R(5) = (R(28) + 2044);
    R(27) = ld32(base, (R(28) + 2020));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2748);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 2032));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2044));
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
    GM_CALLV(0x80A2C70Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(27) = ld32(base, (f + 572));
    R(12) = ld32(base, (f + 576));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 580));
    R(5) = (R(29) + 320);
    R(10) = ld32(base, (f + 560));
    R(9) = ld32(base, (f + 564));
    R(8) = ld32(base, (f + 568));
    R(7) = ld32(base, (f + 548));
    R(6) = ld32(base, (f + 552));
    R(0) = ld32(base, (f + 556));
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
    GM_CALLV(0x80A2C768u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2056);
    R(6) = (R(28) + 2068);
    R(5) = (R(28) + 2080);
    R(27) = ld32(base, (R(28) + 2056));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2780);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 400);
    R(10) = ld32(base, (R(28) + 2068));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2080));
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
    GM_CALLV(0x80A2C7C8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 400);
    R(27) = ld32(base, (f + 536));
    R(12) = ld32(base, (f + 540));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 544));
    R(5) = (R(29) + 384);
    R(10) = ld32(base, (f + 524));
    R(9) = ld32(base, (f + 528));
    R(8) = ld32(base, (f + 532));
    R(7) = ld32(base, (f + 512));
    R(6) = ld32(base, (f + 516));
    R(0) = ld32(base, (f + 520));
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
    GM_CALLV(0x80A2C824u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2092);
    R(6) = (R(28) + 2104);
    R(5) = (R(28) + 2116);
    R(27) = ld32(base, (R(28) + 2092));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2816);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 464);
    R(10) = ld32(base, (R(28) + 2104));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2116));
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
    GM_CALLV(0x80A2C884u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 464);
    R(27) = ld32(base, (f + 500));
    R(12) = ld32(base, (f + 504));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 508));
    R(5) = (R(29) + 448);
    R(10) = ld32(base, (f + 488));
    R(9) = ld32(base, (f + 492));
    R(8) = ld32(base, (f + 496));
    R(7) = ld32(base, (f + 476));
    R(6) = ld32(base, (f + 480));
    R(0) = ld32(base, (f + 484));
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
    GM_CALLV(0x80A2C8E0u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2128);
    R(6) = (R(28) + 2140);
    R(5) = (R(28) + 2152);
    R(27) = ld32(base, (R(28) + 2128));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2848);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 528);
    R(10) = ld32(base, (R(28) + 2140));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2152));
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
    GM_CALLV(0x80A2C940u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 528);
    R(27) = ld32(base, (f + 464));
    R(12) = ld32(base, (f + 468));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 472));
    R(5) = (R(29) + 512);
    R(10) = ld32(base, (f + 452));
    R(9) = ld32(base, (f + 456));
    R(8) = ld32(base, (f + 460));
    R(7) = ld32(base, (f + 440));
    R(6) = ld32(base, (f + 444));
    R(0) = ld32(base, (f + 448));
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
    GM_CALLV(0x80A2C99Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 2164);
    R(6) = (R(28) + 2176);
    R(5) = (R(28) + 2188);
    R(27) = ld32(base, (R(28) + 2164));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2884);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 592);
    R(10) = ld32(base, (R(28) + 2176));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2188));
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
    GM_CALLV(0x80A2C9FCu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 592);
    R(27) = ld32(base, (f + 428));
    R(12) = ld32(base, (f + 432));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 436));
    R(5) = (R(29) + 576);
    R(10) = ld32(base, (f + 416));
    R(9) = ld32(base, (f + 420));
    R(8) = ld32(base, (f + 424));
    R(7) = ld32(base, (f + 404));
    R(6) = ld32(base, (f + 408));
    R(0) = ld32(base, (f + 412));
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
    GM_CALLV(0x80A2CA58u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2200);
    R(6) = (R(28) + 2212);
    R(5) = (R(28) + 2224);
    R(27) = ld32(base, (R(28) + 2200));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2920);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 656);
    R(10) = ld32(base, (R(28) + 2212));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2224));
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
    GM_CALLV(0x80A2CAB8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 656);
    R(27) = ld32(base, (f + 392));
    R(12) = ld32(base, (f + 396));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 400));
    R(5) = (R(29) + 640);
    R(10) = ld32(base, (f + 380));
    R(9) = ld32(base, (f + 384));
    R(8) = ld32(base, (f + 388));
    R(7) = ld32(base, (f + 368));
    R(6) = ld32(base, (f + 372));
    R(0) = ld32(base, (f + 376));
    st32(base, (R(29) + 656), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CB14u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2236);
    R(6) = (R(28) + 2248);
    R(5) = (R(28) + 2260);
    R(27) = ld32(base, (R(28) + 2236));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2952);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 720);
    R(10) = ld32(base, (R(28) + 2248));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2260));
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
    GM_CALLV(0x80A2CB74u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 720);
    R(27) = ld32(base, (f + 356));
    R(12) = ld32(base, (f + 360));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 364));
    R(5) = (R(29) + 704);
    R(10) = ld32(base, (f + 344));
    R(9) = ld32(base, (f + 348));
    R(8) = ld32(base, (f + 352));
    R(7) = ld32(base, (f + 332));
    R(6) = ld32(base, (f + 336));
    R(0) = ld32(base, (f + 340));
    st32(base, (R(29) + 720), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CBD0u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2272);
    R(6) = (R(28) + 2284);
    R(5) = (R(28) + 2296);
    R(27) = ld32(base, (R(28) + 2272));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 2984);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 784);
    R(10) = ld32(base, (R(28) + 2284));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2296));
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
    GM_CALLV(0x80A2CC30u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 784);
    R(27) = ld32(base, (f + 320));
    R(12) = ld32(base, (f + 324));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 328));
    R(5) = (R(29) + 768);
    R(10) = ld32(base, (f + 308));
    R(9) = ld32(base, (f + 312));
    R(8) = ld32(base, (f + 316));
    R(7) = ld32(base, (f + 296));
    R(6) = ld32(base, (f + 300));
    R(0) = ld32(base, (f + 304));
    st32(base, (R(29) + 784), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CC8Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 2308);
    R(6) = (R(28) + 2320);
    R(5) = (R(28) + 2332);
    R(27) = ld32(base, (R(28) + 2308));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3016);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 848);
    R(10) = ld32(base, (R(28) + 2320));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2332));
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
    GM_CALLV(0x80A2CCECu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 848);
    R(27) = ld32(base, (f + 284));
    R(12) = ld32(base, (f + 288));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 292));
    R(5) = (R(29) + 832);
    R(10) = ld32(base, (f + 272));
    R(9) = ld32(base, (f + 276));
    R(8) = ld32(base, (f + 280));
    R(7) = ld32(base, (f + 260));
    R(6) = ld32(base, (f + 264));
    R(0) = ld32(base, (f + 268));
    st32(base, (R(29) + 848), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CD48u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2344);
    R(6) = (R(28) + 2356);
    R(5) = (R(28) + 2368);
    R(27) = ld32(base, (R(28) + 2344));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3056);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 912);
    R(10) = ld32(base, (R(28) + 2356));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2368));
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
    GM_CALLV(0x80A2CDA8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 912);
    R(27) = ld32(base, (f + 248));
    R(12) = ld32(base, (f + 252));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 256));
    R(5) = (R(29) + 896);
    R(10) = ld32(base, (f + 236));
    R(9) = ld32(base, (f + 240));
    R(8) = ld32(base, (f + 244));
    R(7) = ld32(base, (f + 224));
    R(6) = ld32(base, (f + 228));
    R(0) = ld32(base, (f + 232));
    st32(base, (R(29) + 912), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CE04u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2380);
    R(6) = (R(28) + 2392);
    R(5) = (R(28) + 2404);
    R(27) = ld32(base, (R(28) + 2380));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3100);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 976);
    R(10) = ld32(base, (R(28) + 2392));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2404));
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
    GM_CALLV(0x80A2CE64u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 976);
    R(27) = ld32(base, (f + 212));
    R(12) = ld32(base, (f + 216));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 220));
    R(5) = (R(29) + 960);
    R(10) = ld32(base, (f + 200));
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
    st32(base, (R(29) + 976), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CEC0u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2416);
    R(6) = (R(28) + 2428);
    R(5) = (R(28) + 2440);
    R(27) = ld32(base, (R(28) + 2416));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3152);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1040);
    R(10) = ld32(base, (R(28) + 2428));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2440));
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
    GM_CALLV(0x80A2CF20u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1040);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(29) + 1024);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(29) + 1040), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2CF7Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 2452);
    R(6) = (R(28) + 2464);
    R(5) = (R(28) + 2476);
    R(27) = ld32(base, (R(28) + 2452));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3184);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1104);
    R(10) = ld32(base, (R(28) + 2464));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2476));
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
    GM_CALLV(0x80A2CFDCu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1104);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(29) + 1088);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(29) + 1104), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2D038u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2488);
    R(6) = (R(28) + 2500);
    R(5) = (R(28) + 2512);
    R(27) = ld32(base, (R(28) + 2488));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3220);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1168);
    R(10) = ld32(base, (R(28) + 2500));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2512));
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
    GM_CALLV(0x80A2D098u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1168);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(29) + 1152);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(29) + 1168), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2D0F4u, 0x809A2E40u, 0);
    R(3) = (R(28) + 2524);
    R(6) = (R(28) + 2536);
    R(5) = (R(28) + 2548);
    R(27) = ld32(base, (R(28) + 2524));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 3256);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 1232);
    R(10) = ld32(base, (R(28) + 2536));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 2548));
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
    GM_CALLV(0x80A2D154u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1232);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -11616);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 1216);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
    st32(base, (R(29) + 1232), R(30));
    st32(base, (R(3) + 12), R(27));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A2D1B0u, 0x809A2E40u, 0);
    R(5) = (R(28) + 2560);
    R(4) = (R(28) + 2572);
    R(3) = (R(28) + 2584);
    R(11) = ld32(base, (R(28) + 2560));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(28) + 3292);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(28) + 2572));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(28) + 2584));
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
    GM_CALLV(0x80A2D20Cu, 0x80A2D360u, 0);
    R(31) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(29) + 1292);
    GM_CALLV(0x80A2D21Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 1292);
    R(30) = ld32(base, (f + 32));
    R(28) = ld32(base, (f + 36));
    R(6) = (0 + 0x80AF0000u);
    R(12) = ld32(base, (f + 40));
    R(6) = (R(6) + 6976);
    R(11) = ld32(base, (f + 20));
    R(4) = (0 + 0x80A30000u);
    R(10) = ld32(base, (f + 24));
    R(4) = (R(4) + -11520);
    R(9) = ld32(base, (f + 28));
    R(5) = (R(29) + 1280);
    R(8) = ld32(base, (f + 8));
    R(7) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(3) + 12), R(30));
    st32(base, (R(3) + 16), R(28));
    st32(base, (R(3) + 20), R(12));
    st32(base, (R(3) + 24), R(11));
    st32(base, (R(3) + 28), R(10));
    st32(base, (R(3) + 32), R(9));
    st32(base, (R(3) + 36), R(8));
    st32(base, (R(3) + 40), R(7));
    st32(base, (R(3) + 44), R(0));
    st32(base, (R(29) + 1292), R(6));
    st32(base, (R(3) + 48), R(31));
    GM_CALLV(0x80A2D288u, 0x809A2E40u, 0);
    R(11) = (f + 800);
    R(0) = lr;
}
/* (returns the dEn_c state 0x80358104 (EatOut): the base state of daEnItem_c::StateID_EatOut) */
static void ret_dien_eatout_2d360(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32508);
}
/* (the static initialiser of daEnItemIvy_c's states Move, Wait, DemoWait: sFStateID_c (vtable
   0x80AF1F88) at 0x80B16B58 + 64*k, each registered for destruction with 0x80A2E5B0) */
static void itemivy_sinit_2e330(GM_CTX) {
    GM_FN(0x80A2E330); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 7080);
    R(3) = (R(29) + 792);
    R(27) = ld32(base, (R(29) + 792));
    R(6) = (R(29) + 804);
    R(5) = (R(29) + 816);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 27464);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 900);
    R(10) = ld32(base, (R(29) + 804));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 816));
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
    GM_CALLV(0x80A2E3B4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 8072);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80A30000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + -6736);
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
    GM_CALLV(0x80A2E41Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 828);
    R(6) = (R(29) + 840);
    R(5) = (R(29) + 852);
    R(27) = ld32(base, (R(29) + 828));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 928);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 840));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 852));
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
    GM_CALLV(0x80A2E47Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + -6736);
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
    GM_CALLV(0x80A2E4D8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 864);
    R(6) = (R(29) + 876);
    R(5) = (R(29) + 888);
    R(27) = ld32(base, (R(29) + 864));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 960);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 876));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 888));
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
    GM_CALLV(0x80A2E538u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + -6736);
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
    GM_CALLV(0x80A2E594u, 0x809A2E40u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}
/* (the static initialiser of daEnJellyFish_c's states: Wait, MoveUp, MoveDown as sFStateID_c
   (vtable 0x80AF27B4) at 0x80B16C18 + 64*k (destructor 0x80A314F0), then DieFall (0x80B16CD4,
   base fn_3_8E7F0 = dEn_c::StateID_DieFall) and Ice (0x80B16D14, base fn_3_8E7E0 =
   dEn_c::StateID_Ice) as sFStateVirtualID_c (vtable 0x80AF2780, destructor 0x80A31550)) */
static void jellyfish_sinit_310d0(GM_CTX) {
    GM_FN(0x80A310D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 224);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 8784);
    R(3) = (R(29) + 976);
    R(26) = ld32(base, (R(29) + 976));
    R(6) = (R(29) + 988);
    R(5) = (R(29) + 1000);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 27656);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 1156);
    R(10) = ld32(base, (R(29) + 988));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1000));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 152), R(26));
    st32(base, (f + 156), R(12));
    st32(base, (f + 160), R(11));
    st32(base, (f + 164), R(10));
    st32(base, (f + 168), R(9));
    st32(base, (f + 172), R(8));
    st32(base, (f + 176), R(7));
    st32(base, (f + 180), R(6));
    st32(base, (f + 184), R(0));
    GM_CALLV(0x80A31154u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 176));
    R(31) = (R(31) + 10164);
    R(12) = ld32(base, (f + 180));
    R(30) = (0 + 0x80A30000u);
    R(11) = ld32(base, (f + 184));
    R(4) = (R(30) + 5360);
    R(10) = ld32(base, (f + 164));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A311BCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 1012);
    R(6) = (R(29) + 1024);
    R(5) = (R(29) + 1036);
    R(26) = ld32(base, (R(29) + 1012));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1192);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 1024));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1036));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A3121Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(30) + 5360);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A31278u, 0x809A2E40u, 0);
    R(3) = (R(29) + 1048);
    R(6) = (R(29) + 1060);
    R(5) = (R(29) + 1072);
    R(26) = ld32(base, (R(29) + 1048));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 1224);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 1060));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 1072));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A312D8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + 5360);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 128);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 144), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A31334u, 0x809A2E40u, 0);
    R(5) = (R(29) + 1084);
    R(4) = (R(29) + 1096);
    R(3) = (R(29) + 1108);
    R(11) = ld32(base, (R(29) + 1084));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1260);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1096));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1108));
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
    GM_CALLV(0x80A31390u, 0x80A315C0u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 204);
    GM_CALLV(0x80A313A0u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 204);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + 10112);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A30000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 5456);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 192);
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
    st32(base, (R(28) + 204), R(30));
    st32(base, (R(3) + 48), R(26));
    GM_CALLV(0x80A3140Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 1120);
    R(4) = (R(29) + 1132);
    R(3) = (R(29) + 1144);
    R(11) = ld32(base, (R(29) + 1120));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1296);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 1132));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 1144));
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
    GM_CALLV(0x80A31468u, 0x80A315B0u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 268);
    GM_CALLV(0x80A31478u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 268);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 5456);
    R(11) = ld32(base, (f + 40));
    R(5) = (R(28) + 256);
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
    st32(base, (R(28) + 268), R(30));
    st32(base, (R(3) + 48), R(29));
    GM_CALLV(0x80A314D8u, 0x809A2E40u, 0);
    R(11) = (f + 224);
    R(0) = lr;
}
/* (returns dEn_c::StateID_Ice 0x80358004: the base state of daEnJellyFish_c::StateID_Ice) */
static void ret_dien_ice_315b0(GM_CTX) {
    R(3) = (0 + 0x80360000u);
    R(3) = (R(3) + -32764);
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4: the base state of
   daEnJellyFish_c::StateID_DieFall) */
static void ret_dien_diefall_315c0(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (the static initialiser of daEnJimenFPakkun_c's states Wait, AttackReady, Attack: sFStateID_c
   (vtable 0x80AF318C) at 0x80B16D58 + 64*k (Attack through the virtual slots +652/+656/+660),
   each registered for destruction with 0x80A336A0) */
static void jimenfpakkun_sinit_33420(GM_CTX) {
    GM_FN(0x80A33420); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 144);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 11664);
    R(3) = (R(29) + 800);
    R(27) = ld32(base, (R(29) + 800));
    R(6) = (R(29) + 812);
    R(5) = (R(29) + 824);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 27976);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 908);
    R(10) = ld32(base, (R(29) + 812));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 824));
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
    GM_CALLV(0x80A334A4u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(27) = ld32(base, (f + 104));
    R(30) = (R(30) + 12684);
    R(12) = ld32(base, (f + 108));
    R(31) = (0 + 0x80A30000u);
    R(11) = ld32(base, (f + 112));
    R(4) = (R(31) + 13984);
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
    GM_CALLV(0x80A3350Cu, 0x809A2E40u, 0);
    R(3) = (R(29) + 836);
    R(6) = (R(29) + 848);
    R(5) = (R(29) + 860);
    R(27) = ld32(base, (R(29) + 836));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 944);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 848));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 860));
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
    GM_CALLV(0x80A3356Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 13984);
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
    GM_CALLV(0x80A335C8u, 0x809A2E40u, 0);
    R(3) = (R(29) + 872);
    R(6) = (R(29) + 884);
    R(5) = (R(29) + 896);
    R(27) = ld32(base, (R(29) + 872));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 984);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 144);
    R(10) = ld32(base, (R(29) + 884));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 896));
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
    GM_CALLV(0x80A33628u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 144);
    R(29) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 13984);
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
    GM_CALLV(0x80A33684u, 0x809A2E40u, 0);
    R(11) = (f + 144);
    R(0) = lr;
}
/* (the static initialiser of daEnJimenPakkun_c's states Attack (0x80B16E14, base fn_3_91260 =
   the state 0x8035346C) and SakasaAttack (0x80B16E54, base fn_3_91250 = the state 0x803534AC):
   sFStateVirtualID_c (vtable 0x80AF3548), registered for destruction with 0x80A33FC0) */
static void jimenpakkun_sinit_33d80(GM_CTX) {
    GM_FN(0x80A33D80); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 112);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 12736);
    R(5) = (R(29) + 752);
    R(11) = ld32(base, (R(29) + 752));
    R(4) = (R(29) + 764);
    R(3) = (R(29) + 776);
    R(10) = ld32(base, (R(5) + 4));
    R(28) = (R(28) + 28168);
    R(9) = ld32(base, (R(5) + 8));
    R(27) = (R(29) + 824);
    R(8) = ld32(base, (R(29) + 764));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 776));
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
    GM_CALLV(0x80A33E00u, 0x80A34030u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 12);
    GM_CALLV(0x80A33E10u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 12);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + 13640);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A30000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + 16320);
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
    GM_CALLV(0x80A33E7Cu, 0x809A2E40u, 0);
    R(5) = (R(29) + 788);
    R(4) = (R(29) + 800);
    R(3) = (R(29) + 812);
    R(11) = ld32(base, (R(29) + 788));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 864);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 800));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 812));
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
    GM_CALLV(0x80A33ED8u, 0x80A34020u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 76);
    GM_CALLV(0x80A33EE8u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 76);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + 16320);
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
    GM_CALLV(0x80A33F48u, 0x809A2E40u, 0);
    R(11) = (f + 112);
    R(0) = lr;
}
/* (returns the main executable's state 0x803534AC: the base state of
   daEnJimenPakkun_c::StateID_SakasaAttack) */
static void ret_state_803534ac_34020(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 13484);
}
/* (returns the main executable's state 0x8035346C: the base state of
   daEnJimenPakkun_c::StateID_Attack) */
static void ret_state_8035346c_34030(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 13420);
}
/* (the build function of profile 83 (the profile at 0x80AF35B0): allocates 1832 bytes; dEn_c's
   constructor, the vtable 0x80AF3618 (daEnJugem_c using "g3d/jugem.brres" / "cloud"), a
   dHeapAllocator_c at +1320, +1348 = 0, an m3d::mdl_c at +1352, an m3d::fanm_c at +1416 (vtable
   0x80AD5DC0), an mEf::levelEffect_c at +1472 with its fields cleared; returns the object or 0) */
static void jugem_build_34320(GM_CTX) {
    GM_FN(0x80A34320); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1832);
    GM_CALLV(0x80A34344u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A343C0; }
    GM_CALLV(0x80A34354u, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(30) + 1320);
    R(4) = (R(4) + 13848);
    st32(base, (R(30) + 96), R(4));
    GM_CALLV(0x80A34368u, 0x80069020u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 1348), R(31));
    R(3) = (R(30) + 1352);
    GM_CALLV(0x80A34378u, 0x80169CD0u, 0);
    R(28) = (R(30) + 1416);
    R(3) = R(28) |R(28);
    GM_CALLV(0x80A34384u, 0x80168D10u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(29) = (R(30) + 1472);
    R(3) = (R(3) + 24000);
    st32(base, (R(28) + 0), R(3));
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A3439Cu, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -26280);
    st32(base, (R(29) + 0), R(3));
    st32(base, (R(29) + 276), R(31));
    st32(base, (R(29) + 280), R(31));
    st8(base, (R(29) + 284), R(31));
    st8(base, (R(29) + 285), R(31));
    st32(base, (R(29) + 288), R(31));
    st32(base, (R(29) + 292), R(31));
L_80A343C0:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the build function of profile 84 (the profile at 0x80AF35BC): the same code as 0x80A34320,
   compared line by line: allocates 1832 bytes and builds the same object with the vtable
   0x80AF3618; returns the object or 0) */
static void jugem_build2_343f0(GM_CTX) {
    GM_FN(0x80A343F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(3) = (0 + 1832);
    GM_CALLV(0x80A34414u, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A34490; }
    GM_CALLV(0x80A34424u, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(30) + 1320);
    R(4) = (R(4) + 13848);
    st32(base, (R(30) + 96), R(4));
    GM_CALLV(0x80A34438u, 0x80069020u, 0);
    R(31) = (0 + 0);
    st32(base, (R(30) + 1348), R(31));
    R(3) = (R(30) + 1352);
    GM_CALLV(0x80A34448u, 0x80169CD0u, 0);
    R(28) = (R(30) + 1416);
    R(3) = R(28) |R(28);
    GM_CALLV(0x80A34454u, 0x80168D10u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(29) = (R(30) + 1472);
    R(3) = (R(3) + 24000);
    st32(base, (R(28) + 0), R(3));
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A3446Cu, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80330000u);
    R(3) = (R(3) + -26280);
    st32(base, (R(29) + 0), R(3));
    st32(base, (R(29) + 276), R(31));
    st32(base, (R(29) + 280), R(31));
    st8(base, (R(29) + 284), R(31));
    st8(base, (R(29) + 285), R(31));
    st32(base, (R(29) + 288), R(31));
    st32(base, (R(29) + 292), R(31));
L_80A34490:;
    R(3) = R(30) |R(30);
    R(0) = lr;
}
/* (the create of daEnJugem_c (vtable 0x80AF3618): +1796 = 1 for profile 84, +1788 = z, the
   model (fn_3_91FE0) and fn_3_92230 into a local; centre offsets, zero speeds, +1800 = 600,
   +1812 = 600 times the settings bits 16-19, the box +792..+804 from constants; profile 84:
   scale a constant and StateID_EntryBlock 0x80B16E98; settings bit 0x100: x at the screen left
   plus a constant times a dBg_c float, direction 0, angle 0, StateID_EntryJugem 0x80B16ED8;
   otherwise the direction from the local result, the Y angle from 0x80AD1798, StateID_Move
   0x80B16F18 (vfunc +212); then createChild of profile 86 with the settings (ORed with 2 for
   profile 84) at the position; returns 1) */
static void jugem_create_344c0(GM_CTX) {
    GM_FN(0x80A344C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 5928);
    R(30) = (0 + 0x80B10000u);
    R(30) = (R(30) + 28296);
    R(29) = R(3) |R(3);
    R(0) = ld16(base, (R(3) + 8));
    st32(base, (R(3) + 1796), R(4));
    cr_cmp_u(ctx, 0, R(0), 0x54u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A34508; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 1796), R(0));
L_80A34508:;
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 1788); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A34518u, 0x80A34DB0u, 0);
    R(3) = R(29) |R(29);
    R(4) = (f + 8);
    R(5) = (0 + 0);
    GM_CALLV(0x80A34528u, 0x80A35000u, 0);
    R(5) = ld32(base, (R(29) + 4));
    R(3) = (R(31) + 120);
    { uint32_t ea_ = (R(31) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(6) = (0 + 600);
    R(4) = rotl32(R(5), 16) & 0xFu;
    R(0) = ld32(base, (R(29) + 1796));
    R(4) = ((int32_t)R(4) * 600);
    { uint32_t ea_ = (R(31) + 140); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4); ctx->f[4].d = ctx->ps1[4] = ldfs(base, ea_); }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    { uint32_t ea_ = (R(31) + 120); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 12); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 8); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(29) + 208); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 216); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 232); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 240); stfs(base, ea_, ctx->f[1].d); }
    st32(base, (R(29) + 1800), R(6));
    st32(base, (R(29) + 1812), R(4));
    { uint32_t ea_ = (R(29) + 800); stfs(base, ea_, ctx->f[5].d); }
    { uint32_t ea_ = (R(29) + 804); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(29) + 792); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(29) + 796); stfs(base, ea_, ctx->f[2].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80A345BC; }
    { uint32_t ea_ = (R(31) + 144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(29) + 220); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (R(30) + 16);
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 228); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A345B8u, ctx->ctr, 0);
    goto L_80A34688;
L_80A345BC:;
    R(0) = rotl32(R(5), 24) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A34628; }
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x80430000u);
    R(4) = ld32(base, (R(4) + -25136));
    R(0) = (0 + 0);
    R(5) = ld32(base, (R(3) + -25088));
    R(3) = R(29) |R(29);
    R(4) = (R(4) + 0x90000u);
    { uint32_t ea_ = (R(31) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(30) + 80);
    { uint32_t ea_ = (R(5) + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 144); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(29) + 840), R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(29) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 172); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(29) + 228); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(29) + 258), R(0));
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34624u, ctx->ctr, 0);
    goto L_80A34688;
L_80A34628:;
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A34640; }
    R(0) = (0 + 1);
    st8(base, (R(29) + 840), R(0));
    goto L_80A34648;
L_80A34640:;
    R(0) = (0 + 0);
    st8(base, (R(29) + 840), R(0));
L_80A34648:;
    R(0) = ld8(base, (R(29) + 840));
    R(3) = (R(31) + 48);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 112);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = (R(29) + 220); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + R(0)));
    R(3) = R(29) |R(29);
    { uint32_t ea_ = (R(29) + 224); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (R(30) + 144);
    { uint32_t ea_ = (R(29) + 228); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (R(29) + 258), R(0));
    R(12) = ld32(base, (R(29) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34688u, ctx->ctr, 0);
L_80A34688:;
    R(0) = ld32(base, (R(29) + 1796));
    R(5) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A3469C; }
    R(5) = (0 + 2);
L_80A3469C:;
    R(0) = ld32(base, (R(29) + 4));
    R(4) = R(29) |R(29);
    R(6) = (R(29) + 172);
    R(3) = (0 + 86);
    R(5) = R(5) |R(0);
    R(7) = (0 + 0);
    R(8) = (0 + 0);
    GM_CALLV(0x80A346BCu, 0x80064680u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (the preExecute of daEnJugem_c, shared with the vtable 0x80AF3AEC: dEn_c::beforeExecute; 0
   when it fails, or when +1804 is 1 and the Yoshi of the player +1830 (daPyMng_c::getYoshi) has
   +5448 set; else 1) */
static void jugem_preexecute_346e0(GM_CTX) {
    GM_FN(0x80A346E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A346F8u, 0x80095240u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A34708; }
    R(3) = (0 + 0);
    goto L_80A34740;
L_80A34708:;
    R(0) = ld32(base, (R(31) + 1804));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A3473C; }
    R(3) = ld8(base, (R(31) + 1830));
    R(3) = (int8_t)R(3);
    GM_CALLV(0x80A34720u, 0x8005FA60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A3473C; }
    R(0) = ld32(base, (R(3) + 5448));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A3473C; }
    R(3) = (0 + 0);
    goto L_80A34740;
L_80A3473C:;
    R(3) = (0 + 1);
L_80A34740:;
    R(0) = lr;
}
/* (the execute of daEnJugem_c: for profile 84 (+1796) counts +1812 down and sets the u16 +1080
   = 1 when it reaches 1; the state manager +916's execute, fn_3_91AC0, fn_3_91C40,
   checkZoneBoundaries(0); returns 1) */
static void jugem_execute_34760(GM_CTX) {
    GM_FN(0x80A34760); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 1796));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A347A8; }
    R(4) = ld32(base, (R(3) + 1812));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A34794; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 1812), R(0));
L_80A34794:;
    R(0) = ld32(base, (R(3) + 1812));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A347A8; }
    R(0) = (0 + 1);
    st16(base, (R(3) + 1080), R(0));
L_80A347A8:;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    GM_CALLV(0x80A347B8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A347C0u, 0x80A34890u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A347C8u, 0x80A34A10u, 0);
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A347D4u, 0x80064F50u, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (the draw of daEnJugem_c: the model +1352's vfunc +20; returns 1) */
static void jugem_draw_347f0(GM_CTX) {
    GM_FN(0x80A347F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A3480Cu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (the doDelete of daEnJugem_c: with the settings bit 0x10 and the linked actor
   (fBase_c::search of +1768) present, sets that actor's u16 +1280 to 255, or to 0 when +1080 is
   set; returns 1) */
static void jugem_dodelete_34820(GM_CTX) {
    GM_FN(0x80A34820); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 4));
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A34870; }
    R(3) = ld32(base, (R(3) + 1768));
    GM_CALLV(0x80A34848u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A34870; }
    R(0) = ld16(base, (R(31) + 1080));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A34868; }
    R(0) = (0 + 255);
    st16(base, (R(3) + 1280), R(0));
    goto L_80A34870;
L_80A34868:;
    R(0) = (0 + 0);
    st16(base, (R(3) + 1280), R(0));
L_80A34870:;
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (places daEnJugem_c's model +1352: translation to the position, rotations Y, X, Z by the
   angles +256..+260 (Y halved when in StateID_Escape 0x80B16F58 with +1804 = 1), the scale
   +1124..+1132, calcWorld; its node 0 translation is kept at +1772..+1780) */
static void jugem_place_model_34890(GM_CTX) {
    GM_FN(0x80A34890); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    { uint32_t ea_ = (R(3) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 40));
    { uint32_t ea_ = (R(3) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 48); stfs(base, ea_, ctx->f[0].d); }
    st16(base, (f + 20), R(5));
    st16(base, (f + 22), R(4));
    st16(base, (f + 24), R(0));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x80A348E8u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28632);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34900u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A34928; }
    R(0) = ld32(base, (R(31) + 1804));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A34928; }
    R(0) = (int16_t)ld16(base, (f + 22));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    st16(base, (f + 22), R(0));
L_80A34928:;
    { uint32_t ea_ = (f + 48); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 124);
    { uint32_t ea_ = (f + 44); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A3493Cu, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 124);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80A34950u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 124);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x80A34964u, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 124);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80A34978u, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1352);
    R(4) = (R(31) + 124);
    GM_CALLV(0x80A34984u, 0x8016A170u, 0);
    { uint32_t ea_ = (R(31) + 1132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(31) + 1352);
    { uint32_t ea_ = (R(31) + 1128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 28);
    { uint32_t ea_ = (R(31) + 1124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80A349A8u, 0x8016A150u, 0);
    R(3) = (R(31) + 1352);
    R(4) = (0 + 0);
    GM_CALLV(0x80A349B4u, 0x8016A1A0u, 0);
    R(3) = (R(31) + 1352);
    R(5) = (f + 56);
    R(4) = (0 + 0);
    GM_CALLV(0x80A349C4u, 0x80168180u, 0);
    { uint32_t ea_ = (f + 100); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 84); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 1772); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 1776); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 1780); stfs(base, ea_, ctx->f[2].d); }
    R(0) = lr;
}
/* (when the counter +1800 is at least 90, the effect +1472 (vfunc +160) "Wm_en_movecloud" at
   the position with the scale +220, a tail call) */
static void jugem_move_effect_34a10(GM_CTX) {
    R(0) = ld32(base, (R(3) + 1800));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 90);
    if ((CR_BIT(ctx, 0))) return;
    R(12) = ld32(base, (R(3) + 1472));
    R(4) = (0 + 0x80AF0000u);
    R(4) = (R(4) + 13784);
    R(6) = (R(3) + 172);
    R(12) = ld32(base, (R(12) + 160));
    R(8) = (R(3) + 220);
    R(5) = (0 + 0);
    R(7) = (0 + 0);
    ctx->ctr = R(12);
    R(3) = (R(3) + 1472);
    { GM_TAIL(ctx->ctr, 0); return; }
}
/* (returns in f1 the screen left (dBgParameter_c::ms_Instance_p +56) minus the dBg_c float at
   m_bg_p + 0x8FEA8) */
static void jugem_screen_left_34a50(GM_CTX) {
    R(4) = (0 + 0x80430000u);
    R(3) = (0 + 0x80430000u);
    R(4) = ld32(base, (R(4) + -25136));
    R(3) = ld32(base, (R(3) + -25088));
    R(4) = (R(4) + 0x90000u);
    { uint32_t ea_ = (R(4) + -344); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 56); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
}
/* (walks the connected children (fBase_c::getConnectChild / getConnectBrNext); when there are
   none, or one of them is in the state 0x80B170D4 or 0x80B17094 or has +2068 set, fn_3_91F60) */
static void jugem_check_children_34c20(GM_CTX) {
    GM_FN(0x80A34C20); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(26) = R(3) |R(3);
    R(29) = (0 + 0);
    R(28) = (0 + 0);
    GM_CALLV(0x80A34C44u, 0x801625B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(27) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A34CF4; }
    R(29) = (0 + 1);
    R(30) = (0 + 0x80B10000u);
    R(31) = (0 + 0x80B10000u);
    goto L_80A34CEC;
L_80A34C60:;
    R(12) = ld32(base, (R(27) + 916));
    R(3) = (R(27) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34C74u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(30) + 28884);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34C88u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A34CDC; }
    R(12) = ld32(base, (R(27) + 916));
    R(3) = (R(27) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34CACu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (R(31) + 28820);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34CC0u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A34CDC; }
    R(0) = ld32(base, (R(27) + 2068));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A34CE0; }
L_80A34CDC:;
    R(28) = (0 + 1);
L_80A34CE0:;
    R(3) = R(27) |R(27);
    GM_CALLV(0x80A34CE8u, 0x801625D0u, 0);
    R(27) = R(3) |R(3);
L_80A34CEC:;
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if ((!CR_BIT(ctx, 2))) { GM_LOOP(); goto L_80A34C60; }
L_80A34CF4:;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A34D04; }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A34D0C; }
L_80A34D04:;
    R(3) = R(26) |R(26);
    GM_CALLV(0x80A34D0Cu, 0x80A34D30u, 0);
L_80A34D0C:;
    R(11) = (f + 32);
    R(0) = lr;
}
/* (the collider +328 initialised from 0x80AD1760 and added to the list, the speeds +232..+240 =
   a constant, then the state changed (vfunc +212) to StateID_CloudWait 0x80B16F98) */
static void jugem_release_34d30(GM_CTX) {
    GM_FN(0x80A34D30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AD0000u);
    R(5) = (R(5) + 5984);
    R(31) = R(3) |R(3);
    R(4) = R(31) |R(31);
    R(3) = (R(3) + 328);
    GM_CALLV(0x80A34D58u, 0x8008C3E0u, 0);
    R(3) = (R(31) + 328);
    GM_CALLV(0x80A34D60u, 0x8008C330u, 0);
    R(3) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80B10000u);
    { uint32_t ea_ = (R(3) + 6064); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(31) + 232); stfs(base, ea_, ctx->f[0].d); }
    R(4) = (R(4) + 28568);
    { uint32_t ea_ = (R(31) + 236); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 240); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(31) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A34D90u, ctx->ctr, 0);
    R(0) = lr;
}
/* (loads daEnJugem_c's cloud model: a frame heap on +1320, "g3d/jugem.brres" of the arc "jugem"
   (RetrieveFileFromArc) at +1348, the model "cloud" into +1352 (setup, 0x80064BD0), the anmChr
   "cloud_wait" into +1416, bound and played at a constant rate; then adjustFrmHeap) */
static void jugem_create_model_34db0(GM_CTX) {
    GM_FN(0x80A34DB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80AF0000u);
    R(31) = (R(31) + 13744);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1320);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x80A34DF0u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 56);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 72);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80A34E08u, 0x800DF180u, 0);
    st32(base, (R(29) + 1348), R(3));
    R(3) = (R(29) + 1348);
    R(4) = (R(31) + 80);
    GM_CALLV(0x80A34E18u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 1352);
    R(4) = (f + 16);
    R(5) = (R(29) + 1320);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A34E3Cu, 0x80169D90u, 0);
    R(3) = (R(29) + 1352);
    GM_CALLV(0x80A34E44u, 0x80064BD0u, 0);
    R(3) = (R(29) + 1348);
    R(4) = (R(31) + 88);
    GM_CALLV(0x80A34E50u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1416);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(29) + 1320);
    R(7) = (0 + 0);
    GM_CALLV(0x80A34E74u, 0x801650D0u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(29) + 1416);
    R(4) = (R(29) + 1352);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    GM_CALLV(0x80A34E8Cu, 0x801651F0u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = (R(29) + 1352);
    { uint32_t ea_ = (R(4) + 6080); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1416);
    GM_CALLV(0x80A34EA0u, 0x80169F80u, 0);
    R(3) = (R(29) + 1320);
    GM_CALLV(0x80A34EA8u, 0x800690E0u, 0);
    R(0) = lr;
}
/* (+244 = the table 0x80AD1790[side] for the player r4 (daPyMng_c::getPlayer): the side
   compares this x with the point from 0x800B30C0 plus or minus a constant margin, chosen by
   where the player stands relative to that point) */
static void jugem_set_speed_x_34ed0(GM_CTX) {
    GM_FN(0x80A34ED0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    R(3) = (int8_t)R(4);
    GM_CALLV(0x80A34EF0u, 0x8005F900u, 0);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A34EF8u, 0x800B30C0u, 0);
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(31) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 6084); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A34F34; }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A34F2C; }
    R(0) = (0 + 1);
    goto L_80A34F70;
L_80A34F2C:;
    R(0) = (0 + 0);
    goto L_80A34F70;
L_80A34F34:;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A34F60; }
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A34F58; }
    R(0) = (0 + 1);
    goto L_80A34F70;
L_80A34F58:;
    R(0) = (0 + 0);
    goto L_80A34F70;
L_80A34F60:;
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
L_80A34F70:;
    R(3) = (0 + 0x80AD0000u);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = (R(3) + 6032);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 244); stfs(base, ea_, ctx->f[0].d); }
    R(0) = lr;
}
/* (counts +1800 down; below 90 the byte +292 blinks with bit 0x2 of the u16 +1826, which is
   stepped; returns 1 once +1800 reaches 0, else 0) */
static void jugem_timer_34fa0(GM_CTX) {
    R(4) = ld32(base, (R(3) + 1800));
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 1800), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 90);
    if ((!CR_BIT(ctx, 0))) { goto L_80A34FF4; }
    R(0) = ld16(base, (R(3) + 1826));
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A34FCC; }
    R(0) = (0 + 1);
    st8(base, (R(3) + 292), R(0));
    goto L_80A34FD4;
L_80A34FCC:;
    R(0) = (0 + 0);
    st8(base, (R(3) + 292), R(0));
L_80A34FD4:;
    R(0) = ld32(base, (R(3) + 1800));
    R(4) = ld16(base, (R(3) + 1826));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = (R(4) + 1);
    st16(base, (R(3) + 1826), R(0));
    if ((CR_BIT(ctx, 1))) { goto L_80A34FF4; }
    R(3) = (0 + 1);
    return;
L_80A34FF4:;
    R(3) = (0 + 0);
}
/* (dActor_c::searchNearPlayer into a local vector: *r4 = its x and *r5 = its y when a player
   was found, both the constant 0x80AD17B0 otherwise (null pointers skipped); returns the player
   found or 0) */
static void jugem_near_player_vec_35000(GM_CTX) {
    GM_FN(0x80A35000); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(5) |R(5);
    R(30) = R(4) |R(4);
    R(4) = (f + 8);
    GM_CALLV(0x80A35024u, 0x80064740u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A35058; }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35040; }
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 6064); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[0].d); }
L_80A35040:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35078; }
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(4) + 6064); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A35078;
L_80A35058:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35068; }
    { uint32_t ea_ = (f + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 0); stfs(base, ea_, ctx->f[0].d); }
L_80A35068:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35078; }
    { uint32_t ea_ = (f + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 0); stfs(base, ea_, ctx->f[0].d); }
L_80A35078:;
    R(0) = lr;
}
/* (turns the Y angle +258: when the constants 0x80AD1758 and 0x80AD17B0 differ, SmoothRotation
   (step 256) toward 16384 for a negative x speed +232 or -16384 otherwise; when they are equal,
   toward cM::atan2s(f1, -f2) with 0x8015F2E0 (16, 512)) */
static void jugem_turn_35090(GM_CTX) {
    GM_FN(0x80A35090); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(5) + 5976); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 6064); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(31) = R(3) |R(3);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((CR_BIT(ctx, 2))) { goto L_80A350F4; }
    { uint32_t ea_ = (R(3) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A350D0; }
    R(4) = (0 + 16384);
    goto L_80A350D4;
L_80A350D0:;
    R(4) = (0 + -16384);
L_80A350D4:;
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    R(3) = (f + 8);
    st16(base, (f + 8), R(0));
    R(5) = (0 + 256);
    GM_CALLV(0x80A350E8u, 0x8015F4F0u, 0);
    R(0) = (int16_t)ld16(base, (f + 8));
    st16(base, (R(31) + 258), R(0));
    goto L_80A35114;
L_80A350F4:;
    ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    GM_CALLV(0x80A350FCu, 0x801611C0u, 0);
    R(0) = R(3) |R(3);
    R(3) = (R(31) + 258);
    R(4) = (int16_t)R(0);
    R(5) = (0 + 16);
    R(6) = (0 + 512);
    GM_CALLV(0x80A35114u, 0x8015F2E0u, 0);
L_80A35114:;
    R(0) = lr;
}
/* (the begin of daEnJugem_c::StateID_EntryBlock: the area +841 of the current course file
   (dCd_c::m_instance, dCdFile_c::getAreaP 0x8008E410); without it fBase_c::Delete; else the
   target height +1784 = a constant times (the settings bits 20-23 + 10) minus the area's bottom
   (its u16 +2 plus +6), +1828 = whether y +176 is at or above it, the turn toward the nearest
   player (fn_3_92230, fn_3_922C0), +236 = one of two constants by +1828, +1816 = 0) */
static void jugem_state_entryblock_begin_35130(GM_CTX) {
    GM_FN(0x80A35130); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80430000u);
    R(5) = (0 + 0x80430000u);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 5928);
    R(30) = R(3) |R(3);
    R(4) = ld32(base, (R(4) + -24120));
    R(5) = ld32(base, (R(5) + -24936));
    R(0) = ld8(base, (R(4) + 4622));
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(5) + R(0);
    R(0) = ld32(base, (R(3) + 44));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A3517C; }
    goto L_80A35180;
L_80A3517C:;
    R(3) = (0 + 0);
L_80A35180:;
    R(4) = ld8(base, (R(30) + 841));
    R(5) = (0 + 0);
    GM_CALLV(0x80A3518Cu, 0x8008E410u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A351A0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A3519Cu, 0x80162510u, 0);
    goto L_80A35270;
L_80A351A0:;
    R(4) = ld32(base, (R(30) + 4));
    R(0) = (0 + 0x43300000u);
    st32(base, (f + 16), R(0));
    R(4) = rotl32(R(4), 12) & 0xFu;
    { uint32_t ea_ = (R(31) + 176); ctx->f[4].u = ld64(base, ea_); }
    R(4) = (R(4) + 10);
    st32(base, (f + 20), R(4));
    { uint32_t ea_ = (R(31) + 160); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); ctx->f[0].u = ld64(base, ea_); }
    st32(base, (f + 24), R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[4].d);
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st32(base, (f + 32), R(0));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d * ctx->f[2].d);
    { uint32_t ea_ = (R(30) + 1784); stfs(base, ea_, ctx->f[3].d); }
    R(0) = ld16(base, (R(3) + 2));
    st32(base, (f + 28), R(0));
    R(0) = ld16(base, (R(3) + 6));
    { uint32_t ea_ = (f + 24); ctx->f[1].u = ld64(base, ea_); }
    st32(base, (f + 36), R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[4].d);
    { uint32_t ea_ = (f + 32); ctx->f[1].u = ld64(base, ea_); }
    ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 1784); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A35220; }
    R(0) = (0 + 0);
    st8(base, (R(30) + 1828), R(0));
    goto L_80A35228;
L_80A35220:;
    R(0) = (0 + 1);
    st8(base, (R(30) + 1828), R(0));
L_80A35228:;
    R(3) = R(30) |R(30);
    R(4) = (f + 12);
    R(5) = (f + 8);
    GM_CALLV(0x80A35238u, 0x80A35000u, 0);
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80A35248u, 0x80A35090u, 0);
    R(0) = ld8(base, (R(30) + 1828));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35260; }
    { uint32_t ea_ = (R(31) + 164); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A35268;
L_80A35260:;
    { uint32_t ea_ = (R(31) + 168); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[0].d); }
L_80A35268:;
    R(0) = (0 + 0);
    st32(base, (R(30) + 1816), R(0));
L_80A35270:;
    R(0) = lr;
}
/* (the end of daEnJugem_c::StateID_EntryBlock: empty) */
static void jugem_state_entryblock_end_35290(GM_CTX) {

}
/* (the execute of daEnJugem_c::StateID_EntryBlock: while +1816 is 0 the scale +220..+228 grows
   by a constant up to a limit, which sets +1816; then each frame the near-player vector,
   dBaseActor_c::posMove, x shifted by fn_3_91C80, the turn; when y passes the target +1784
   (direction +1828) it stops there (+236 = 0) and changes to StateID_Move 0x80B16F18; then
   fn_3_91E50 and the model's vfunc +28) */
static void jugem_state_entryblock_exec_352a0(GM_CTX) {
    GM_FN(0x80A352A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 5928);
    R(30) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 1816));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A3530C; }
    { uint32_t ea_ = (R(3) + 220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = (R(31) + 48);
    { uint32_t ea_ = (R(31) + 184); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A352FC; }
    R(0) = (0 + 1);
    { uint32_t ea_ = (R(3) + 220); stfs(base, ea_, ctx->f[0].d); }
    st32(base, (R(3) + 1816), R(0));
L_80A352FC:;
    { uint32_t ea_ = (R(3) + 220); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 228); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A353D0;
L_80A3530C:;
    R(4) = (f + 12);
    R(5) = (f + 8);
    GM_CALLV(0x80A35318u, 0x80A35000u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35320u, 0x8006CD40u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35328u, 0x80A34A50u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80A35344u, 0x80A35090u, 0);
    R(0) = ld8(base, (R(30) + 1828));
    R(3) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A3536C; }
    { uint32_t ea_ = (R(30) + 1784); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A35380; }
    R(3) = (0 + 1);
    goto L_80A35380;
L_80A3536C:;
    { uint32_t ea_ = (R(30) + 1784); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 176); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A35380; }
    R(3) = (0 + 1);
L_80A35380:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A353B4; }
    { uint32_t ea_ = (R(31) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (0 + 0x80B10000u);
    { uint32_t ea_ = (R(30) + 1784); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[1].d); }
    R(4) = (R(4) + 28440);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A353B4u, ctx->ctr, 0);
L_80A353B4:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A353BCu, 0x80A34C20u, 0);
    R(12) = ld32(base, (R(30) + 1352));
    R(3) = (R(30) + 1352);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A353D0u, ctx->ctr, 0);
L_80A353D0:;
    R(0) = lr;
}
/* (the begin of daEnJugem_c::StateID_EntryJugem: +1831 = 0; the target x speed +244 from the
   pair 0x80AD17D0 by whether x is right of a point across the screen (dBgParameter_c +56 + its
   width +64 times a constant); +232 = its negation, +284 a constant, +1792 = a z step from z, z
   +180 a constant; the sound 440 (SndObjctCmnEmy::startSound on dAudio::g_pSndObjEmy) at the
   centre (cvtSndObjctPos)) */
static void jugem_state_entryjugem_begin_353f0(GM_CTX) {
    GM_FN(0x80A353F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80430000u);
    R(5) = (R(5) + 5928);
    R(0) = (0 + 0);
    { uint32_t ea_ = (R(5) + 188); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(3) + 1831), R(0));
    R(4) = ld32(base, (R(4) + -25088));
    { uint32_t ea_ = (R(4) + 64); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 56); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    { uint32_t ea_ = (R(3) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A35448; }
    R(4) = (R(5) + 104);
    { uint32_t ea_ = (R(4) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A35450;
L_80A35448:;
    { uint32_t ea_ = (R(5) + 104); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[0].d); }
L_80A35450:;
    { uint32_t ea_ = (R(5) + 196); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = R(3) |R(3);
    { uint32_t ea_ = (R(3) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 244); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(5) + 200); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[4].u = ctx->f[3].u ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(5) + 192); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 204); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 232); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 284); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(3) + 1792); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 180); stfs(base, ea_, ctx->f[0].d); }
    R(3) = (f + 16);
    GM_CALLV(0x80A35490u, 0x8006CED0u, 0);
    R(4) = (0 + 0x80430000u);
    R(3) = (f + 8);
    R(31) = ld32(base, (R(4) + -25252));
    R(4) = (f + 16);
    GM_CALLV(0x80A354A4u, 0x8006A4B0u, 0);
    R(3) = R(31) |R(31);
    R(5) = (f + 8);
    R(4) = (0 + 440);
    R(6) = (0 + 0);
    GM_CALLV(0x80A354B8u, 0x80197F00u, 0);
    R(0) = lr;
}
/* (the end of daEnJugem_c::StateID_EntryJugem: empty) */
static void jugem_state_entryjugem_end_354d0(GM_CTX) {

}
/* (the execute of daEnJugem_c::StateID_EntryJugem: the near-player vector, calcSpeedX, posMove,
   x shifted by fn_3_91C80; each time the speed reaches its target the count +1831 rises (to 3),
   the target flips by screen side and +284 shrinks to a floor; the turn; z steps by +1792 up to
   +1788 and the scale grows by a constant; once the scale passes its limit with the count at 3,
   z = +1788 and the state becomes StateID_Move 0x80B16F18; then fn_3_91E50, the scale
   +220..+228 stored, the model's vfunc +28) */
static void jugem_state_entryjugem_exec_354e0(GM_CTX) {
    GM_FN(0x80A354E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 12);
    R(5) = (f + 8);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 5928);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A35514u, 0x80A35000u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A3551Cu, 0x8006CD90u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35524u, 0x8006CD40u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A3552Cu, 0x80A34A50u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 232); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 244); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[1].d); }
    if ((!CR_BIT(ctx, 2))) { goto L_80A355B8; }
    R(3) = ld8(base, (R(30) + 1831));
    cr_cmp_u(ctx, 0, R(3), 0x3u);
    if ((!CR_BIT(ctx, 0))) { goto L_80A3555C; }
    R(0) = (R(3) + 1);
    st8(base, (R(30) + 1831), R(0));
L_80A3555C:;
    R(3) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(31) + 188); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = ld32(base, (R(3) + -25088));
    { uint32_t ea_ = (R(30) + 172); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 64); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 56); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A35594; }
    R(3) = (R(31) + 104);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 244); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A3559C;
L_80A35594:;
    { uint32_t ea_ = (R(31) + 104); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 244); stfs(base, ea_, ctx->f[0].d); }
L_80A3559C:;
    { uint32_t ea_ = (R(30) + 284); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 208); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A355B8; }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[1].d); }
L_80A355B8:;
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80A355C8u, 0x80A35090u, 0);
    { uint32_t ea_ = (R(30) + 180); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1792); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 1788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 220); ctx->f[31].d = ctx->ps1[31] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 200); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[1].d); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A355F8; }
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[0].d); }
L_80A355F8:;
    R(3) = (R(31) + 48);
    { uint32_t ea_ = (R(3) + 4); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A3563C; }
    R(0) = ld8(base, (R(30) + 1831));
    ctx->f[31].u = ctx->f[0].u;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if ((!CR_BIT(ctx, 2))) { goto L_80A3563C; }
    { uint32_t ea_ = (R(30) + 1788); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80B10000u);
    { uint32_t ea_ = (R(30) + 180); stfs(base, ea_, ctx->f[0].d); }
    R(3) = R(30) |R(30);
    R(4) = (R(4) + 28440);
    R(12) = ld32(base, (R(30) + 96));
    R(12) = ld32(base, (R(12) + 212));
    ctx->ctr = R(12);
    GM_CALLV(0x80A3563Cu, ctx->ctr, 0);
L_80A3563C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35644u, 0x80A34C20u, 0);
    { uint32_t ea_ = (R(30) + 220); stfs(base, ea_, ctx->f[31].d); }
    R(3) = (R(30) + 1352);
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(30) + 228); stfs(base, ea_, ctx->f[31].d); }
    R(12) = ld32(base, (R(30) + 1352));
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A35664u, ctx->ctr, 0);
    R(0) = lr;
}
/* (the begin of daEnJugem_c::StateID_Move: when a player is near (fn_3_92230), the bg sensor
   set (dBc_c::set on +492 with 0x80AD1784), the target x speed for that player's number (vfunc
   +108) by fn_3_92100, +284 = a constant) */
static void jugem_state_move_begin_35690(GM_CTX) {
    GM_FN(0x80A35690); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 12);
    R(5) = (f + 8);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A356B4u, 0x80A35000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35704; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80A356CCu, ctx->ctr, 0);
    R(31) = ld8(base, (R(3) + 0));
    R(5) = (0 + 0x80AD0000u);
    R(4) = R(30) |R(30);
    R(3) = (R(30) + 492);
    R(5) = (R(5) + 6020);
    R(6) = (0 + 0);
    R(7) = (0 + 0);
    GM_CALLV(0x80A356ECu, 0x8006D090u, 0);
    R(3) = R(30) |R(30);
    R(4) = (int8_t)R(31);
    GM_CALLV(0x80A356F8u, 0x80A34ED0u, 0);
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 6136); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 284); stfs(base, ea_, ctx->f[0].d); }
L_80A35704:;
    R(0) = lr;
}
/* (the end of daEnJugem_c::StateID_Move: empty) */
static void jugem_state_move_end_35720(GM_CTX) {

}
/* (the execute of daEnJugem_c::StateID_Move: while a player is near: calcSpeedX, posMove, x
   shifted by fn_3_91C80, dBc_c::checkFoot, a new target speed (fn_3_92100) once reached, the
   turn; when +1080 is set and this is profile 84 or has the settings bit 0x10, the state
   becomes StateID_Escape 0x80B16F58; otherwise fn_3_91E50 and the model's vfunc +28) */
static void jugem_state_move_exec_35730(GM_CTX) {
    GM_FN(0x80A35730); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 12);
    R(5) = (f + 8);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A35754u, 0x80A35000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35854; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80A3576Cu, ctx->ctr, 0);
    R(31) = ld8(base, (R(3) + 0));
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35778u, 0x8006CD90u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35780u, 0x8006CD40u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35788u, 0x80A34A50u, 0);
    { uint32_t ea_ = (R(30) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(30) + 492);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(30) + 172); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A3579Cu, 0x8006DB30u, 0);
    { uint32_t ea_ = (R(30) + 232); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 244); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80A357B8; }
    R(3) = R(30) |R(30);
    R(4) = (int8_t)R(31);
    GM_CALLV(0x80A357B8u, 0x80A34ED0u, 0);
L_80A357B8:;
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80A357C8u, 0x80A35090u, 0);
    R(0) = ld32(base, (R(30) + 1796));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A35800; }
    R(0) = ld16(base, (R(30) + 1080));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35800; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 28504);
    ctx->ctr = R(12);
    GM_CALLV(0x80A357FCu, ctx->ctr, 0);
    goto L_80A35854;
L_80A35800:;
    R(0) = ld32(base, (R(30) + 4));
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A35838; }
    R(0) = ld16(base, (R(30) + 1080));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35838; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 28504);
    ctx->ctr = R(12);
    GM_CALLV(0x80A35834u, ctx->ctr, 0);
    goto L_80A35854;
L_80A35838:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35840u, 0x80A34C20u, 0);
    R(12) = ld32(base, (R(30) + 1352));
    R(3) = (R(30) + 1352);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A35854u, ctx->ctr, 0);
L_80A35854:;
    R(0) = lr;
}
/* (the begin of daEnJugem_c::StateID_Escape: +284 and the target x speed +244 from the
   constants 0x80AD17F8 and 0x80AD17D0) */
static void jugem_state_escape_begin_35870(GM_CTX) {
    R(5) = (0 + 0x80AD0000u);
    R(4) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(5) + 6136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 6096); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 284); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 244); stfs(base, ea_, ctx->f[0].d); }
}
/* (the execute of daEnJugem_c::StateID_Escape: while a player is near (fn_3_92230): calcSpeedX,
   posMove, x shifted by fn_3_91C80, dBc_c::checkFoot, the turn, fn_3_91E50 and the model's
   vfunc +28) */
static void jugem_state_escape_exec_358a0(GM_CTX) {
    GM_FN(0x80A358A0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (f + 12);
    R(5) = (f + 8);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A358C0u, 0x80A35000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35930; }
    R(12) = ld32(base, (R(3) + 96));
    R(12) = ld32(base, (R(12) + 108));
    ctx->ctr = R(12);
    GM_CALLV(0x80A358D8u, ctx->ctr, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A358E0u, 0x8006CD90u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A358E8u, 0x8006CD40u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A358F0u, 0x80A34A50u, 0);
    { uint32_t ea_ = (R(31) + 172); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(31) + 492);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A35904u, 0x8006DB30u, 0);
    { uint32_t ea_ = (f + 12); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (f + 8); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    GM_CALLV(0x80A35914u, 0x80A35090u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A3591Cu, 0x80A34C20u, 0);
    R(12) = ld32(base, (R(31) + 1352));
    R(3) = (R(31) + 1352);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A35930u, ctx->ctr, 0);
L_80A35930:;
    R(0) = lr;
}
/* (daEnJugem_c StateID_CloudWait initialise: the byte +1830 = -1, the u16 counter +1824 = 96) */
static void jugem_state_cloudwait_init_35950(GM_CTX) {
    R(4) = (0 + -1);
    R(0) = (0 + 96);
    st8(base, (R(3) + 1830), R(4));
    st16(base, (R(3) + 1824), R(0));
}
/* (daEnJugem_c StateID_CloudWait execute: deletes the actor when fn_3_921D0 says so; else grows
   the scale +220/+224/+228 up to a limit, chases the speeds +232 and +236 to a constant
   (fn_8015F470), moves by speed, nudges pos.y +176 up or down by the global 0x8042A040 flag +56
   when speed.y is settled and +1808 is set, counts +1824 down or else turns rot.y +258 toward 0
   (SmoothRotation step 192), then the model +1352 vfunc +28) */
static void jugem_state_cloudwait_exec_35980(GM_CTX) {
    GM_FN(0x80A35980); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 5928);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A359A4u, 0x80A34FA0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A359BC; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 0);
    GM_CALLV(0x80A359B8u, 0x80064D10u, 0);
    goto L_80A35AD0;
L_80A359BC:;
    R(3) = (R(31) + 48);
    { uint32_t ea_ = (R(30) + 220); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 4); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A359F0; }
    { uint32_t ea_ = (R(31) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A359E4; }
    ctx->f[2].u = ctx->f[1].u;
L_80A359E4:;
    { uint32_t ea_ = (R(30) + 220); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 224); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 228); stfs(base, ea_, ctx->f[2].d); }
L_80A359F0:;
    { uint32_t ea_ = (R(31) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 232); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80A35A0C; }
    { uint32_t ea_ = (R(31) + 216); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(30) + 232);
    GM_CALLV(0x80A35A0Cu, 0x8015F470u, 0);
L_80A35A0C:;
    { uint32_t ea_ = (R(31) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((CR_BIT(ctx, 2))) { goto L_80A35A28; }
    { uint32_t ea_ = (R(31) + 216); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(30) + 236);
    GM_CALLV(0x80A35A28u, 0x8015F470u, 0);
L_80A35A28:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A35A30u, 0x8006CD40u, 0);
    { uint32_t ea_ = (R(31) + 136); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 236); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 2))) { goto L_80A35A84; }
    R(0) = ld32(base, (R(30) + 1808));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35A84; }
    R(3) = (0 + 0x80430000u);
    R(3) = ld32(base, (R(3) + -25280));
    R(0) = ld32(base, (R(3) + 56));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35A74; }
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 220); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A35A84;
L_80A35A74:;
    { uint32_t ea_ = (R(30) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 220); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 176); stfs(base, ea_, ctx->f[0].d); }
L_80A35A84:;
    R(3) = ld16(base, (R(30) + 1824));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A35A9C; }
    R(0) = (R(3) + -1);
    st16(base, (R(30) + 1824), R(0));
    goto L_80A35ABC;
L_80A35A9C:;
    R(0) = (int16_t)ld16(base, (R(30) + 258));
    R(3) = (f + 8);
    st16(base, (f + 8), R(0));
    R(4) = (0 + 0);
    R(5) = (0 + 192);
    GM_CALLV(0x80A35AB4u, 0x8015F4F0u, 0);
    R(0) = (int16_t)ld16(base, (f + 8));
    st16(base, (R(30) + 258), R(0));
L_80A35ABC:;
    R(12) = ld32(base, (R(30) + 1352));
    R(3) = (R(30) + 1352);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A35AD0u, ctx->ctr, 0);
L_80A35AD0:;
    R(0) = lr;
}
/* (creates a stage actor of profile 84 at the position r3, its settings = r4 << 20 with r5 <<
   16, no rotation; a tail call to dStageActor_c::create) */
static void jugem_spawn_profile84_360c0(GM_CTX) {
    R(6) = R(3) |R(3);
    R(0) = rotl32(R(5), 16) & 0xFFFF0000u;
    R(4) = rotl32(R(4), 20) & 0xFFF00000u;
    R(3) = (0 + 84);
    R(5) = R(6) |R(6);
    R(6) = (0 + 0);
    R(4) = R(4) |R(0);
    R(7) = (0 + 0);
    GM_TAIL(0x80064610u, 0); return;
}
/* (daEnJugem_c destructor: the level effect at +1472 cleaned up and destroyed, the anim +1416,
   model +1352 and heap allocator +1320 destroyed, then dEn_c's destructor; freed when r4 > 0) */
static void jugem_dtor_36100(GM_CTX) {
    GM_FN(0x80A36100); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A3619C; }
    { uint32_t a_ = R(3); R(31) = a_ + 0x5C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80A36158; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x80A36144u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A36158; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A36158u, 0x802D7B20u, 0);
L_80A36158:;
    { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A36168; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A36168u, 0x80168D80u, 0);
L_80A36168:;
    R(3) = (R(29) + 1352);
    R(4) = (0 + -1);
    GM_CALLV(0x80A36174u, 0x80169D20u, 0);
    R(3) = (R(29) + 1320);
    R(4) = (0 + -1);
    GM_CALLV(0x80A36180u, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80A3618Cu, 0x80095130u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80A3619C; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A3619Cu, 0x80162920u, 0);
L_80A3619C:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (static initialiser of daEnJugem_c: builds its six state objects EntryBlock 0x80B16E98,
   EntryJugem 0x80B16ED8, Move 0x80B16F18, Escape 0x80B16F58, CloudWait 0x80B16F98, CloudMove
   0x80B16FD8 from the function table 0x80AF38B0 and the names 0x80AF3988.., each registered for
   destruction) */
static void jugem_static_init_361c0(GM_CTX) {
    GM_FN(0x80A361C0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 256);
    R(28) = (0 + 0x80AF0000u);
    R(29) = (0 + 0x80B10000u);
    R(28) = (R(28) + 13744);
    R(3) = (R(28) + 768);
    R(27) = ld32(base, (R(28) + 768));
    R(6) = (R(28) + 780);
    R(5) = (R(28) + 792);
    R(12) = ld32(base, (R(3) + 4));
    R(29) = (R(29) + 28296);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(28) + 984);
    R(10) = ld32(base, (R(28) + 780));
    R(3) = (R(29) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 792));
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
    GM_CALLV(0x80A36244u, 0x8015F7C0u, 0);
    R(30) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 16);
    R(27) = ld32(base, (f + 212));
    R(30) = (R(30) + 14912);
    R(12) = ld32(base, (f + 216));
    R(31) = (0 + 0x80A30000u);
    R(11) = ld32(base, (f + 220));
    R(4) = (R(31) + 26224);
    R(10) = ld32(base, (f + 200));
    R(5) = (R(29) + 0);
    R(9) = ld32(base, (f + 204));
    R(8) = ld32(base, (f + 208));
    R(7) = ld32(base, (f + 188));
    R(6) = ld32(base, (f + 192));
    R(0) = ld32(base, (f + 196));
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
    GM_CALLV(0x80A362ACu, 0x809A2E40u, 0);
    R(3) = (R(28) + 804);
    R(6) = (R(28) + 816);
    R(5) = (R(28) + 828);
    R(27) = ld32(base, (R(28) + 804));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1016);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 80);
    R(10) = ld32(base, (R(28) + 816));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 828));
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
    GM_CALLV(0x80A3630Cu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 80);
    R(27) = ld32(base, (f + 176));
    R(12) = ld32(base, (f + 180));
    R(4) = (R(31) + 26224);
    R(11) = ld32(base, (f + 184));
    R(5) = (R(29) + 64);
    R(10) = ld32(base, (f + 164));
    R(9) = ld32(base, (f + 168));
    R(8) = ld32(base, (f + 172));
    R(7) = ld32(base, (f + 152));
    R(6) = ld32(base, (f + 156));
    R(0) = ld32(base, (f + 160));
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
    GM_CALLV(0x80A36368u, 0x809A2E40u, 0);
    R(3) = (R(28) + 840);
    R(6) = (R(28) + 852);
    R(5) = (R(28) + 864);
    R(27) = ld32(base, (R(28) + 840));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1048);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 144);
    R(10) = ld32(base, (R(28) + 852));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 864));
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
    GM_CALLV(0x80A363C8u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 144);
    R(27) = ld32(base, (f + 140));
    R(12) = ld32(base, (f + 144));
    R(4) = (R(31) + 26224);
    R(11) = ld32(base, (f + 148));
    R(5) = (R(29) + 128);
    R(10) = ld32(base, (f + 128));
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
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
    GM_CALLV(0x80A36424u, 0x809A2E40u, 0);
    R(3) = (R(28) + 876);
    R(6) = (R(28) + 888);
    R(5) = (R(28) + 900);
    R(27) = ld32(base, (R(28) + 876));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1076);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 208);
    R(10) = ld32(base, (R(28) + 888));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 900));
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
    GM_CALLV(0x80A36484u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 208);
    R(27) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(31) + 26224);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(29) + 192);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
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
    GM_CALLV(0x80A364E0u, 0x809A2E40u, 0);
    R(3) = (R(28) + 912);
    R(6) = (R(28) + 924);
    R(5) = (R(28) + 936);
    R(27) = ld32(base, (R(28) + 912));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1104);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 272);
    R(10) = ld32(base, (R(28) + 924));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 936));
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
    GM_CALLV(0x80A36540u, 0x8015F7C0u, 0);
    R(3) = (R(29) + 272);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(4) = (R(31) + 26224);
    R(11) = ld32(base, (f + 76));
    R(5) = (R(29) + 256);
    R(10) = ld32(base, (f + 56));
    R(9) = ld32(base, (f + 60));
    R(8) = ld32(base, (f + 64));
    R(7) = ld32(base, (f + 44));
    R(6) = ld32(base, (f + 48));
    R(0) = ld32(base, (f + 52));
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
    GM_CALLV(0x80A3659Cu, 0x809A2E40u, 0);
    R(3) = (R(28) + 948);
    R(6) = (R(28) + 960);
    R(5) = (R(28) + 972);
    R(27) = ld32(base, (R(28) + 948));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(28) + 1136);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(29) + 336);
    R(10) = ld32(base, (R(28) + 960));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(28) + 972));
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
    GM_CALLV(0x80A365FCu, 0x8015F7C0u, 0);
    R(3) = (R(29) + 336);
    R(28) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(7) = R(27) |R(27);
    R(11) = ld32(base, (f + 40));
    R(4) = (R(31) + 26224);
    R(10) = ld32(base, (f + 20));
    R(5) = (R(29) + 320);
    R(9) = ld32(base, (f + 24));
    R(8) = ld32(base, (f + 28));
    R(6) = ld32(base, (f + 12));
    R(0) = ld32(base, (f + 16));
    st32(base, (R(29) + 336), R(30));
    st32(base, (R(3) + 12), R(28));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A36658u, 0x809A2E40u, 0);
    R(11) = (f + 256);
    R(0) = lr;
}
/* (daEnJugemBody_c build function in its profile: allocates 2096 bytes, dEn_c constructor, the
   daEnJugem_c part (vtable 0x80AF3618, heap allocator +1320, model +1352, anim +1416, level
   effect +1472), then vtable 0x80AF3AF0 with a second allocator +1836, model +1868 and anim
   +1932; returns the object or 0) */
static void jugembody_build_367f0(GM_CTX) {
    GM_FN(0x80A367F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(3) = (0 + 2096);
    GM_CALLV(0x80A3680Cu, 0x801628C0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A368B8; }
    GM_CALLV(0x80A3681Cu, 0x80094E80u, 0);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(29) + 1320);
    R(4) = (R(4) + 13848);
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x80A36830u, 0x80069020u, 0);
    R(30) = (0 + 0);
    st32(base, (R(29) + 1348), R(30));
    R(3) = (R(29) + 1352);
    GM_CALLV(0x80A36840u, 0x80169CD0u, 0);
    R(28) = (R(29) + 1416);
    R(3) = R(28) |R(28);
    GM_CALLV(0x80A3684Cu, 0x80168D10u, 0);
    R(31) = (0 + 0x80AD0000u);
    R(27) = (R(29) + 1472);
    R(31) = (R(31) + 24000);
    st32(base, (R(28) + 0), R(31));
    R(3) = R(27) |R(27);
    GM_CALLV(0x80A36864u, 0x802D7AA0u, 0);
    R(3) = (0 + 0x80330000u);
    R(4) = (0 + 0x80AF0000u);
    R(3) = (R(3) + -26280);
    st32(base, (R(27) + 0), R(3));
    R(4) = (R(4) + 15088);
    st32(base, (R(27) + 276), R(30));
    R(3) = (R(29) + 1836);
    st32(base, (R(27) + 280), R(30));
    st8(base, (R(27) + 284), R(30));
    st8(base, (R(27) + 285), R(30));
    st32(base, (R(27) + 288), R(30));
    st32(base, (R(27) + 292), R(30));
    st32(base, (R(29) + 96), R(4));
    GM_CALLV(0x80A3689Cu, 0x80069020u, 0);
    st32(base, (R(29) + 1864), R(30));
    R(3) = (R(29) + 1868);
    GM_CALLV(0x80A368A8u, 0x80169CD0u, 0);
    R(30) = (R(29) + 1932);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A368B4u, 0x80168D10u, 0);
    st32(base, (R(30) + 0), R(31));
L_80A368B8:;
    R(11) = (f + 32);
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (daEnJugemBody_c create: +2076 = settings bit 0x2, model setup fn_3_948C0, four constant
   floats to +792..+804, the collision +328 from the table 0x80AD1850, freezeMgr setup (3, 0, 4)
   at +1156, flag 0x20000 in +1276, +2064 set when +2076, the floats +208..+216, speeds zeroed,
   +1296 = 2, fn_3_94700, then the state 0x80B17018 (Move); returns 1) */
static void jugembody_create_368e0(GM_CTX) {
    GM_FN(0x80A368E0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(0) = (0 + 0);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 6208);
    R(30) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 4));
    st32(base, (R(3) + 2076), R(0));
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A3691C; }
    R(0) = (0 + 1);
    st32(base, (R(3) + 2076), R(0));
L_80A3691C:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A36924u, 0x80A37690u, 0);
    R(5) = (R(31) + 56);
    { uint32_t ea_ = (R(31) + 56); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(5) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(4) = R(30) |R(30);
    { uint32_t ea_ = (R(5) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (R(30) + 328);
    { uint32_t ea_ = (R(5) + 8); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(5) = (R(31) + 16);
    { uint32_t ea_ = (R(30) + 800); stfs(base, ea_, ctx->f[3].d); }
    { uint32_t ea_ = (R(30) + 804); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(30) + 792); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 796); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A36958u, 0x8008C3E0u, 0);
    R(3) = (R(30) + 1156);
    R(4) = (0 + 3);
    R(5) = (0 + 0);
    R(6) = (0 + 4);
    GM_CALLV(0x80A3696Cu, 0x800B86F0u, 0);
    R(0) = ld32(base, (R(30) + 2076));
    R(3) = ld32(base, (R(30) + 1276));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(0) = R(3) | 0x20000u;
    st32(base, (R(30) + 1276), R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A3698C; }
    { uint32_t ea_ = (R(31) + 72); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(30) + 2064); stfs(base, ea_, ctx->f[0].d); }
L_80A3698C:;
    { uint32_t ea_ = (R(31) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(0) = (0 + 2);
    { uint32_t ea_ = (R(31) + 80); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = R(30) |R(30);
    { uint32_t ea_ = (R(30) + 208); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 212); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(30) + 216); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 232); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(30) + 240); stfs(base, ea_, ctx->f[1].d); }
    st32(base, (R(30) + 1296), R(0));
    GM_CALLV(0x80A369BCu, 0x80A374D0u, 0);
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 28696);
    ctx->ctr = R(12);
    GM_CALLV(0x80A369D8u, ctx->ctr, 0);
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (daEnJugemBody_c execute: runs the state manager +916 (vfunc +16), then checks the zone
   boundaries (dStageActor_c::checkZoneBoundaries 0) while the current state is DieFall
   0x80B170D4 or DieFumi 0x80B17094; returns 1) */
static void jugembody_execute_36a00(GM_CTX) {
    GM_FN(0x80A36A00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(12) = ld32(base, (R(3) + 916));
    R(12) = ld32(base, (R(12) + 16));
    ctx->ctr = R(12);
    R(3) = (R(3) + 916);
    GM_CALLV(0x80A36A28u, ctx->ctr, 0);
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36A3Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28884);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36A54u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A36AA0; }
    R(12) = ld32(base, (R(31) + 916));
    R(3) = (R(31) + 916);
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36A78u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28820);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36A90u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A36AAC; }
L_80A36AA0:;
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A36AACu, 0x80064F50u, 0);
L_80A36AAC:;
    R(3) = (0 + 1);
    R(0) = lr;
}
/* (daEnJugemBody_c draw: the model at +1868, its vfunc +20; returns 1) */
static void jugembody_draw_36ad0(GM_CTX) {
    GM_FN(0x80A36AD0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    { uint32_t ea_ = R(3) + 1868; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36AECu, ctx->ctr, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (daEnJugemBody_c doDelete: fn_3_94A80 on itself; returns 1) */
static void jugembody_do_delete_36b00(GM_CTX) {
    GM_FN(0x80A36B00); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x80A36B10u, 0x80A37850u, 0);
    R(0) = lr;
    R(3) = (0 + 1);
}
/* (daEnJugemBody_c slot +92: a tail call to fn_3_94790) */
static void jugembody_vcall_5c_36b30(GM_CTX) {
    GM_TAIL(0x80A37560u, 0); return;
}
/* (daEnJugemBody_c collision handler, slot +248: with the parent actor in StateID_EntryJugem
   0x80B16ED8 it acts only when the other actor lacks bit 0x1 of +4308 and its scale +220
   exceeds a constant, otherwise always; then Enfumi_check: a stomp (1 or 3) stores the byte
   from the other's vfunc +108 at +909 and calls fn_3_93EC0, no stomp outside EntryJugem calls
   the other's vfunc +1012 (this, 0)) */
static void jugembody_hit_player_36b40(GM_CTX) {
    GM_FN(0x80A36B40); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 48);
    R(27) = R(3) |R(3);
    R(28) = R(4) |R(4);
    R(29) = R(5) |R(5);
    GM_CALLV(0x80A36B64u, 0x80162590u, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(30) = (0 + 0);
    R(31) = ld32(base, (R(29) + 4));
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36B7Cu, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28376);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36B94u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A36BCC; }
    R(0) = ld32(base, (R(31) + 4308));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A36BD0; }
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(27) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 6292); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A36BD0; }
    R(30) = (0 + 1);
    goto L_80A36BD0;
L_80A36BCC:;
    R(30) = (0 + 2);
L_80A36BD0:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A36C60; }
    R(3) = R(27) |R(27);
    R(4) = R(28) |R(28);
    R(5) = R(29) |R(29);
    R(6) = (0 + 0);
    GM_CALLV(0x80A36BECu, 0x800964A0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A36C3C; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((CR_BIT(ctx, 2))) { goto L_80A36C04; }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80A36C60; }
L_80A36C04:;
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    { uint32_t ea_ = (R(28) + 148); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(12) = ld32(base, (R(12) + 108));
    { uint32_t ea_ = (R(28) + 144); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    ctx->ctr = R(12);
    GM_CALLV(0x80A36C28u, ctx->ctr, 0);
    R(0) = ld8(base, (R(3) + 0));
    R(3) = R(27) |R(27);
    st8(base, (R(27) + 909), R(0));
    GM_CALLV(0x80A36C38u, 0x80A36C90u, 0);
    goto L_80A36C60;
L_80A36C3C:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80A36C60; }
    R(12) = ld32(base, (R(31) + 96));
    R(3) = R(31) |R(31);
    R(4) = R(27) |R(27);
    R(5) = (0 + 0);
    R(12) = ld32(base, (R(12) + 1012));
    ctx->ctr = R(12);
    GM_CALLV(0x80A36C60u, ctx->ctr, 0);
L_80A36C60:;
    R(11) = (f + 48);
    R(0) = lr;
}
/* (daEnJugemBody_c collision handler, slot +252: a tail call to the slot +248 handler
   0x80A36B40) */
static void jugembody_hit_player2_36c80(GM_CTX) {
    GM_TAIL(0x80A36B40u, 0); return;
}
/* (daEnJugemBody_c slot +128, being eaten: removes the collision +328 from its list, +892 = 1,
   fn_3_94A80, then dEn_c::eatIn with the eater r4) */
static void jugembody_eat_in_372d0(GM_CTX) {
    GM_FN(0x80A372D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(4) |R(4);
    R(30) = R(3) |R(3);
    R(3) = (R(3) + 328);
    GM_CALLV(0x80A372F4u, 0x8008C380u, 0);
    R(0) = (0 + 1);
    st32(base, (R(30) + 892), R(0));
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A37304u, 0x80A37850u, 0);
    R(3) = R(30) |R(30);
    R(4) = R(31) |R(31);
    GM_CALLV(0x80A37310u, 0x80097C40u, 0);
    R(0) = lr;
}
/* (daEnJugemBody_c: copies from the parent actor its point +1772..+1780 to the position
   +172..+180, its rotation +256..+260 and its scale +220..+228; deletes itself
   (fBase_c::Delete) when there is no parent) */
static void jugembody_follow_parent_374d0(GM_CTX) {
    GM_FN(0x80A374D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A374E8u, 0x80162590u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A3753C; }
    { uint32_t ea_ = (R(3) + 1772); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 172); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1776); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 176); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 1780); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 180); stfs(base, ea_, ctx->f[0].d); }
    R(0) = (int16_t)ld16(base, (R(3) + 256));
    st16(base, (R(31) + 256), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (R(31) + 258), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    st16(base, (R(31) + 260), R(0));
    { uint32_t ea_ = (R(3) + 220); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 220); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 224); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 224); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 228); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 228); stfs(base, ea_, ctx->f[0].d); }
    goto L_80A37544;
L_80A3753C:;
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A37544u, 0x80162510u, 0);
L_80A37544:;
    R(0) = lr;
}
/* (daEnJugemBody_c model matrix: the position raised by +2064 through changePosAngle,
   PSMTXTrans into +1988, rotations Y, X, Z, then the model +1868 gets the matrix, the scale
   +1124..+1132 and calcWorld; the translation of node 7's matrix is kept at +2040..+2048) */
static void jugembody_calc_model_37560(GM_CTX) {
    GM_FN(0x80A37560); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 1);
    R(4) = (f + 20);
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
    { uint32_t ea_ = (R(3) + 2064); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(3) = (f + 40);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    { uint32_t ea_ = (f + 44); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A375C0u, 0x80064AF0u, 0);
    { uint32_t ea_ = (f + 48); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    R(3) = (R(31) + 1988);
    { uint32_t ea_ = (f + 44); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 40); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    GM_CALLV(0x80A375D4u, 0x801C0BD0u, 0);
    R(0) = ld16(base, (f + 22));
    R(3) = (R(31) + 1988);
    st16(base, (f + 16), R(0));
    R(4) = (f + 16);
    GM_CALLV(0x80A375E8u, 0x8016EDD0u, 0);
    R(0) = ld16(base, (f + 20));
    R(3) = (R(31) + 1988);
    st16(base, (f + 12), R(0));
    R(4) = (f + 12);
    GM_CALLV(0x80A375FCu, 0x8016ECB0u, 0);
    R(0) = ld16(base, (f + 24));
    R(3) = (R(31) + 1988);
    st16(base, (f + 8), R(0));
    R(4) = (f + 8);
    GM_CALLV(0x80A37610u, 0x8016EEF0u, 0);
    R(3) = (R(31) + 1868);
    R(4) = (R(31) + 1988);
    GM_CALLV(0x80A3761Cu, 0x8016A170u, 0);
    { uint32_t ea_ = (R(31) + 1132); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(3) = (R(31) + 1868);
    { uint32_t ea_ = (R(31) + 1128); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (f + 28);
    { uint32_t ea_ = (R(31) + 1124); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 28); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[2].d); }
    GM_CALLV(0x80A37640u, 0x8016A150u, 0);
    R(3) = (R(31) + 1868);
    R(4) = (0 + 0);
    GM_CALLV(0x80A3764Cu, 0x8016A1A0u, 0);
    R(3) = (R(31) + 1868);
    R(5) = (f + 56);
    R(4) = (0 + 7);
    GM_CALLV(0x80A3765Cu, 0x80168180u, 0);
    { uint32_t ea_ = (f + 100); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 84); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (f + 68); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 2040); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(31) + 2044); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(31) + 2048); stfs(base, ea_, ctx->f[2].d); }
    R(0) = lr;
}
/* (daEnJugemBody_c model setup: a frame heap at +1836, the archive file 0x80AF3A88
   ("g3d/jugem.brres") as +1864, the model "jugem" set up at +1868 with setSoftLight_Enemy, the
   animation 0x80AF3AA0 bound through the anmChr +1932 at a constant rate, then the heap
   adjusted) */
static void jugembody_create_model_37690(GM_CTX) {
    GM_FN(0x80A37690); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 0x80370000u);
    R(6) = (0 + 0);
    R(7) = (0 + 32);
    R(31) = (0 + 0x80AF0000u);
    R(31) = (R(31) + 14968);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1836);
    R(5) = ld32(base, (R(4) + 31816));
    R(4) = (0 + -1);
    GM_CALLV(0x80A376D0u, 0x800690C0u, 0);
    R(3) = (0 + 0x80430000u);
    R(5) = (R(31) + 16);
    R(3) = ld32(base, (R(3) + -24520));
    R(4) = (R(31) + 32);
    R(3) = (R(3) + 4);
    GM_CALLV(0x80A376E8u, 0x800DF180u, 0);
    st32(base, (R(29) + 1864), R(3));
    R(3) = (R(29) + 1864);
    R(4) = (R(31) + 32);
    GM_CALLV(0x80A376F8u, 0x80239E30u, 0);
    st32(base, (f + 16), R(3));
    R(30) = R(3) |R(3);
    R(3) = (R(29) + 1868);
    R(4) = (f + 16);
    R(5) = (R(29) + 1836);
    R(6) = (0 + 32);
    R(7) = (0 + 1);
    R(8) = (0 + 0);
    GM_CALLV(0x80A3771Cu, 0x80169D90u, 0);
    R(3) = (R(29) + 1868);
    GM_CALLV(0x80A37724u, 0x80064BD0u, 0);
    R(3) = (R(29) + 1864);
    R(4) = (R(31) + 40);
    GM_CALLV(0x80A37730u, 0x8023A0B0u, 0);
    st32(base, (f + 8), R(3));
    R(31) = R(3) |R(3);
    R(3) = (R(29) + 1932);
    R(4) = (f + 12);
    st32(base, (f + 12), R(30));
    R(5) = (f + 8);
    R(6) = (R(29) + 1836);
    R(7) = (0 + 0);
    GM_CALLV(0x80A37754u, 0x801650D0u, 0);
    st32(base, (f + 20), R(31));
    R(3) = (R(29) + 1932);
    R(4) = (R(29) + 1868);
    R(5) = (f + 20);
    R(6) = (0 + 0);
    GM_CALLV(0x80A3776Cu, 0x801651F0u, 0);
    R(4) = (0 + 0x80AD0000u);
    R(3) = (R(29) + 1868);
    { uint32_t ea_ = (R(4) + 6420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1932);
    GM_CALLV(0x80A37780u, 0x80169F80u, 0);
    R(3) = (R(29) + 1836);
    GM_CALLV(0x80A37788u, 0x800690E0u, 0);
    R(0) = lr;
}
/* (daEnJugemBody_c animation change: the animation named by the table 0x80AF3AD8[r4] bound
   through the anmChr +1932 to the model +1868 with the play mode from 0x80AD1918[r4], the
   constant rate as bind rate and update rate; +2072 = r4) */
static void jugembody_set_anim_377b0(GM_CTX) {
    GM_FN(0x80A377B0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (0 + 0x80AF0000u);
    R(5) = (R(5) + 15064);
    R(31) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    R(3) = (R(3) + 1864);
    R(4) = ld32(base, (R(5) + R(31)));
    GM_CALLV(0x80A377E8u, 0x8023A0B0u, 0);
    R(4) = (0 + 0x80AD0000u);
    st32(base, (f + 8), R(3));
    R(4) = (R(4) + 6424);
    R(3) = (R(29) + 1932);
    R(6) = ld32(base, (R(4) + R(31)));
    R(4) = (R(29) + 1868);
    R(5) = (f + 8);
    GM_CALLV(0x80A37808u, 0x801651F0u, 0);
    R(31) = (0 + 0x80AD0000u);
    R(3) = (R(29) + 1868);
    { uint32_t ea_ = (R(31) + 6420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(4) = (R(29) + 1932);
    GM_CALLV(0x80A3781Cu, 0x80169F80u, 0);
    { uint32_t ea_ = (R(31) + 6420); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    R(3) = (R(29) + 1932);
    GM_CALLV(0x80A37828u, 0x801680E0u, 0);
    st32(base, (R(29) + 2072), R(30));
    R(0) = lr;
}
/* (daEnJugemBody_c: when the actor ID +2036 is set, deletes the actor it names (fBase_c::search
   then Delete; both branches on +2076 do the same) and clears +2036) */
static void jugembody_delete_child_37850(GM_CTX) {
    GM_FN(0x80A37850); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(4) = ld32(base, (R(3) + 2036));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A378B0; }
    R(0) = ld32(base, (R(3) + 2076));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37894; }
    R(3) = R(4) |R(4);
    GM_CALLV(0x80A37884u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A378A8; }
    GM_CALLV(0x80A37890u, 0x80162510u, 0);
    goto L_80A378A8;
L_80A37894:;
    R(3) = R(4) |R(4);
    GM_CALLV(0x80A3789Cu, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A378A8; }
    GM_CALLV(0x80A378A8u, 0x80162510u, 0);
L_80A378A8:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 2036), R(0));
L_80A378B0:;
    R(0) = lr;
}
/* (daEnJugemBody_c: only while the parent is in daEnJugem_c StateID_Move 0x80B16F18 it counts
   +2080 down; at zero it goes to StateID_ThrowActor 0x80B17058 and returns 0 when +2076 is set
   (+2080 = 45) or fewer than 4 actors of profile 57 exist, else reloads +2080 with 280
   (settings bit 0x01000000) or 140; otherwise returns 1) */
static void jugembody_check_throw_378d0(GM_CTX) {
    GM_FN(0x80A378D0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A378ECu, 0x80162590u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A379D4; }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A37904u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28440);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A3791Cu, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A379D4; }
    R(3) = ld32(base, (R(30) + 2080));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37944; }
    R(0) = (R(3) + -1);
    st32(base, (R(30) + 2080), R(0));
    goto L_80A379D4;
L_80A37944:;
    R(0) = ld32(base, (R(30) + 2076));
    R(31) = (0 + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37970; }
    R(3) = R(30) |R(30);
    R(4) = (0 + 57);
    GM_CALLV(0x80A37960u, 0x8006CF10u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    if ((!CR_BIT(ctx, 0))) { goto L_80A3797C; }
    R(31) = (0 + 1);
    goto L_80A3797C;
L_80A37970:;
    R(0) = (0 + 45);
    st32(base, (R(30) + 2080), R(0));
    R(31) = (0 + 1);
L_80A3797C:;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A379A8; }
    R(12) = ld32(base, (R(30) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(30) |R(30);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 28760);
    ctx->ctr = R(12);
    GM_CALLV(0x80A379A0u, ctx->ctr, 0);
    R(3) = (0 + 0);
    goto L_80A379D8;
L_80A379A8:;
    R(0) = ld32(base, (R(30) + 2076));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A379D4; }
    R(0) = ld32(base, (R(30) + 4));
    R(0) = rotl32(R(0), 8) & 0x1u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) { goto L_80A379CC; }
    R(0) = (0 + 280);
    st32(base, (R(30) + 2080), R(0));
    goto L_80A379D4;
L_80A379CC:;
    R(0) = (0 + 140);
    st32(base, (R(30) + 2080), R(0));
L_80A379D4:;
    R(3) = (0 + 1);
L_80A379D8:;
    R(0) = lr;
}
/* (daEnJugemBody_c throws the actor r4: with a target from fn_3_92230 (its x distance), the
   speed is a constant times the target's speed.x +232, minus or plus a table value 0x80AD1930
   (larger when far) by the side, clamped, times the sine of -rot.y; sound 441 at the actor's
   position, its byte +840 = the speed is negative, its speed +232..+240 = (that, a constant,
   0)) */
static void jugembody_throw_actor_379f0(GM_CTX) {
    GM_FN(0x80A379F0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(5) = (f + 12);
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 6208);
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(29) = R(3) |R(3);
    R(28) = R(4) |R(4);
    R(4) = (f + 16);
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A37A3Cu, 0x80A35000u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37B5C; }
    { uint32_t ea_ = (f + 16); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 84); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 232); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d * ctx->f[2].d);
    R(0) = ctx->cr;
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 248); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(3) = (0 + 0);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37A84; }
    R(3) = (0 + 1);
L_80A37A84:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37AB0; }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = (R(31) + 240);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 252); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d - ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A37AD0; }
    ctx->f[31].u = ctx->f[0].u;
    goto L_80A37AD0;
L_80A37AB0:;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = (R(31) + 240);
    { uint32_t ea_ = (R(3) + R(0)); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 256); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    if ((!CR_BIT(ctx, 1))) { goto L_80A37AD0; }
    ctx->f[31].u = ctx->f[0].u;
L_80A37AD0:;
    R(0) = (int16_t)ld16(base, (R(29) + 258));
    R(3) = (f + 8);
    R(0) = -(int32_t)R(0);
    st16(base, (f + 8), R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    { uint32_t ea_ = (R(31) + 260); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    GM_CALLV(0x80A37AF0u, 0x80237BD0u, 0);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d * ctx->f[1].d);
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
    R(0) = ctx->cr;
    { uint32_t ea_ = (R(28) + 180); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    R(4) = (0 + 0x80430000u);
    { uint32_t ea_ = (R(28) + 176); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(28) + 172); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    R(29) = rotl32(R(0), 1) & 0x1u;
    R(30) = ld32(base, (R(4) + -25252));
    R(3) = (f + 24);
    { uint32_t ea_ = (f + 32); stfs(base, ea_, ctx->f[2].d); }
    R(4) = (f + 32);
    { uint32_t ea_ = (f + 36); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 40); stfs(base, ea_, ctx->f[0].d); }
    GM_CALLV(0x80A37B30u, 0x8006A4B0u, 0);
    R(3) = R(30) |R(30);
    R(5) = (f + 24);
    R(4) = (0 + 441);
    R(6) = (0 + 0);
    GM_CALLV(0x80A37B44u, 0x80197F00u, 0);
    { uint32_t ea_ = (R(31) + 264); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 76); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    st8(base, (R(28) + 840), R(29));
    { uint32_t ea_ = (R(28) + 232); stfs(base, ea_, ctx->f[31].d); }
    { uint32_t ea_ = (R(28) + 236); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(28) + 240); stfs(base, ea_, ctx->f[0].d); }
L_80A37B5C:;
    R(0) = lr;
}
/* (daEnJugemBody_c throw sequence by the animation +2072: 1, at a frame spawns the held actor
   once (fn_3_442B0 when +2076 is set, else fn_3_114C90 with (settings and 3) << 4 or 1), links
   it to this and keeps its ID at +2036, at the end anim 2 with +2088 = 15; 2, counts +2088 down
   then anim 3; 3, at a frame releases and throws the held actor (fn_3_94C20), at the end the
   state Move 0x80B17018; returns 0 on a change, else 1) */
static void jugembody_throw_anim_37b90(GM_CTX) {
    GM_FN(0x80A37B90); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(0) = ld32(base, (R(3) + 2072));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37C78; }
    R(3) = (R(3) + 1932);
    GM_CALLV(0x80A37BB8u, 0x80168080u, 0);
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 6476); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37C4C; }
    R(0) = ld32(base, (R(31) + 2084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37C4C; }
    R(0) = ld32(base, (R(31) + 2076));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37C10; }
    R(3) = (R(31) + 172);
    GM_CALLV(0x80A37BECu, 0x809E7080u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37C44; }
    R(4) = ld32(base, (R(31) + 0));
    R(0) = (0 + 1);
    st32(base, (R(3) + 2552), R(4));
    st8(base, (R(3) + 2556), R(0));
    R(0) = ld32(base, (R(3) + 0));
    st32(base, (R(31) + 2036), R(0));
    goto L_80A37C44;
L_80A37C10:;
    R(0) = ld32(base, (R(31) + 4));
    R(3) = (R(31) + 172);
    R(0) = rotl32(R(0), 4) & 0x30u;
    R(4) = R(0) | 0x1u;
    GM_CALLV(0x80A37C24u, 0x80AB7A60u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37C44; }
    R(4) = ld32(base, (R(31) + 0));
    R(0) = (0 + 1);
    st32(base, (R(3) + 2516), R(4));
    st8(base, (R(3) + 2520), R(0));
    R(0) = ld32(base, (R(3) + 0));
    st32(base, (R(31) + 2036), R(0));
L_80A37C44:;
    R(0) = (0 + 1);
    st32(base, (R(31) + 2084), R(0));
L_80A37C4C:;
    R(3) = (R(31) + 1932);
    GM_CALLV(0x80A37C54u, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37D88; }
    R(0) = (0 + 15);
    st32(base, (R(31) + 2088), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 2);
    GM_CALLV(0x80A37C70u, 0x80A377B0u, 0);
    R(3) = (0 + 0);
    goto L_80A37D8C;
L_80A37C78:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37CB8; }
    R(4) = ld32(base, (R(3) + 2088));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37C94; }
    R(0) = (R(4) + -1);
    st32(base, (R(3) + 2088), R(0));
L_80A37C94:;
    R(0) = ld32(base, (R(3) + 2088));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37D88; }
    R(0) = (0 + 0);
    st32(base, (R(3) + 2084), R(0));
    R(3) = R(31) |R(31);
    R(4) = (0 + 3);
    GM_CALLV(0x80A37CB4u, 0x80A377B0u, 0);
    goto L_80A37D88;
L_80A37CB8:;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37D88; }
    R(3) = (R(3) + 1932);
    GM_CALLV(0x80A37CC8u, 0x80168080u, 0);
    R(3) = (0 + 0x80AD0000u);
    { uint32_t ea_ = (R(3) + 6480); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37D54; }
    R(0) = ld32(base, (R(31) + 2084));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37D54; }
    R(3) = ld32(base, (R(31) + 2036));
    R(0) = (0 + 1);
    st32(base, (R(31) + 2084), R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37D54; }
    R(0) = ld32(base, (R(31) + 2076));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37D2C; }
    GM_CALLV(0x80A37D0Cu, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A37D4C; }
    R(0) = (0 + 0);
    st8(base, (R(3) + 2556), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A37D28u, 0x80A379F0u, 0);
    goto L_80A37D4C;
L_80A37D2C:;
    GM_CALLV(0x80A37D30u, 0x80162D00u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A37D4C; }
    R(0) = (0 + 0);
    st8(base, (R(3) + 2520), R(0));
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A37D4Cu, 0x80A379F0u, 0);
L_80A37D4C:;
    R(0) = (0 + 0);
    st32(base, (R(31) + 2036), R(0));
L_80A37D54:;
    R(3) = (R(31) + 1932);
    GM_CALLV(0x80A37D5Cu, 0x80169020u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37D88; }
    R(12) = ld32(base, (R(31) + 96));
    R(4) = (0 + 0x80B10000u);
    R(3) = R(31) |R(31);
    R(12) = ld32(base, (R(12) + 212));
    R(4) = (R(4) + 28696);
    ctx->ctr = R(12);
    GM_CALLV(0x80A37D80u, ctx->ctr, 0);
    R(3) = (0 + 0);
    goto L_80A37D8C;
L_80A37D88:;
    R(3) = (0 + 1);
L_80A37D8C:;
    R(0) = lr;
}
/* (daEnJugemBody_c: the four collision floats +356..+368 = constants 0x80AD1850.. times the
   scale x +220 (+356, +364) and y +224 (+360, +368)) */
static void jugembody_scale_coll_37da0(GM_CTX) {
    R(5) = (0 + 0x80AD0000u);
    GM_FRAME(32); gptr f = gm_frame_sp;
    R(4) = (R(5) + 6224);
    { uint32_t ea_ = (R(5) + 6224); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(3) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 8); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d * ctx->f[1].d);
    { uint32_t ea_ = (R(4) + 4); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    { uint32_t ea_ = (R(3) + 224); ctx->f[3].d = ctx->ps1[3] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(4) + 12); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    { uint32_t ea_ = (f + 8); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (f + 12); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (f + 16); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (f + 20); stfs(base, ea_, ctx->f[0].d); }
    { uint32_t ea_ = (R(3) + 356); stfs(base, ea_, ctx->f[4].d); }
    { uint32_t ea_ = (R(3) + 360); stfs(base, ea_, ctx->f[2].d); }
    { uint32_t ea_ = (R(3) + 364); stfs(base, ea_, ctx->f[1].d); }
    { uint32_t ea_ = (R(3) + 368); stfs(base, ea_, ctx->f[0].d); }
}
/* (daEnJugemBody_c StateID_Move initialise: animation 0 (fn_3_949E0); a tail call) */
static void jugembody_state_move_init_37e10(GM_CTX) {
    R(4) = (0 + 0);
    GM_TAIL(0x80A377B0u, 0); return;
}
/* (daEnJugemBody_c StateID_Move finalise: empty) */
static void jugembody_state_move_final_37e20(GM_CTX) {

}
/* (daEnJugemBody_c StateID_Move execute: follows the parent and scales the collision; with
   +2076 set it adds the collision +328 once (+2092) when the parent is not in
   StateID_EntryBlock 0x80B16E98 and raises +2064 to its limit; also adds it once the scale +220
   reaches a constant; then the throw check fn_3_94B00 and, if it stays, the model +1868 vfunc
   +28) */
static void jugembody_state_move_exec_37e30(GM_CTX) {
    GM_FN(0x80A37E30); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = (0 + 0x80AD0000u);
    R(31) = (R(31) + 6208);
    R(30) = R(3) |R(3);
    GM_CALLV(0x80A37E54u, 0x80A374D0u, 0);
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A37E5Cu, 0x80A37DA0u, 0);
    R(0) = ld32(base, (R(30) + 2076));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37EF0; }
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A37E70u, 0x80162590u, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = ld32(base, (R(12) + 40));
    ctx->ctr = R(12);
    GM_CALLV(0x80A37E80u, ctx->ctr, 0);
    R(12) = ld32(base, (R(3) + 0));
    R(4) = (0 + 0x80B10000u);
    R(4) = (R(4) + 28312);
    R(12) = ld32(base, (R(12) + 20));
    ctx->ctr = R(12);
    GM_CALLV(0x80A37E98u, ctx->ctr, 0);
    R(0) = -(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37EC4; }
    R(0) = ld32(base, (R(30) + 2092));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37EC4; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 2092), R(0));
    R(3) = (R(30) + 328);
    GM_CALLV(0x80A37EC4u, 0x8008C330u, 0);
L_80A37EC4:;
    { uint32_t ea_ = (R(30) + 2064); ctx->f[2].d = ctx->ps1[2] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 76); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d);
    if ((!CR_BIT(ctx, 0))) { goto L_80A37EF0; }
    { uint32_t ea_ = (R(31) + 212); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    { uint32_t ea_ = (R(30) + 2064); stfs(base, ea_, ctx->f[0].d); }
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37EF0; }
    { uint32_t ea_ = (R(30) + 2064); stfs(base, ea_, ctx->f[1].d); }
L_80A37EF0:;
    { uint32_t ea_ = (R(30) + 220); ctx->f[1].d = ctx->ps1[1] = ldfs(base, ea_); }
    { uint32_t ea_ = (R(31) + 276); ctx->f[0].d = ctx->ps1[0] = ldfs(base, ea_); }
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if ((!CR_BIT(ctx, 2))) { goto L_80A37F20; }
    R(0) = ld32(base, (R(30) + 2092));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if ((!CR_BIT(ctx, 2))) { goto L_80A37F20; }
    R(0) = (0 + 1);
    st32(base, (R(30) + 2092), R(0));
    R(3) = (R(30) + 328);
    GM_CALLV(0x80A37F20u, 0x8008C330u, 0);
L_80A37F20:;
    R(3) = R(30) |R(30);
    GM_CALLV(0x80A37F28u, 0x80A378D0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A37F44; }
    R(12) = ld32(base, (R(30) + 1868));
    R(3) = (R(30) + 1868);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A37F44u, ctx->ctr, 0);
L_80A37F44:;
    R(0) = lr;
}
/* (daEnJugemBody_c StateID_ThrowActor initialise: animation 1, +2084 = 0) */
static void jugembody_state_throw_init_37f60(GM_CTX) {
    GM_FN(0x80A37F60); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(4) = (0 + 1);
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A37F7Cu, 0x80A377B0u, 0);
    R(0) = (0 + 0);
    st32(base, (R(31) + 2084), R(0));
    R(0) = lr;
}
/* (daEnJugemBody_c StateID_ThrowActor finalise: empty) */
static void jugembody_state_throw_final_37fa0(GM_CTX) {

}
/* (daEnJugemBody_c StateID_ThrowActor execute: follows the parent, runs the throw sequence
   fn_3_94DC0, then the model +1868 vfunc +28) */
static void jugembody_state_throw_exec_37fb0(GM_CTX) {
    GM_FN(0x80A37FB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    GM_CALLV(0x80A37FC8u, 0x80A374D0u, 0);
    R(3) = R(31) |R(31);
    GM_CALLV(0x80A37FD0u, 0x80A37B90u, 0);
    R(12) = ld32(base, (R(31) + 1868));
    R(3) = (R(31) + 1868);
    R(12) = ld32(base, (R(12) + 28));
    ctx->ctr = R(12);
    GM_CALLV(0x80A37FE4u, ctx->ctr, 0);
    R(0) = lr;
}
/* (daEnJugemBody_c destructor: its anim +1932, model +1868 and heap allocator +1836, then the
   daEnJugem_c part (level effect +1472, anim +1416, model +1352, allocator +1320) and dEn_c's
   destructor; freed when r4 > 0) */
static void jugembody_dtor_38220(GM_CTX) {
    GM_FN(0x80A38220); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(30) = R(4) |R(4);
    R(29) = R(3) |R(3);
    if ((CR_BIT(ctx, 2))) { goto L_80A382EC; }
    { uint32_t a_ = R(3); R(3) = a_ + 0x78Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A38258; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A38258u, 0x80168D80u, 0);
L_80A38258:;
    R(3) = (R(29) + 1868);
    R(4) = (0 + -1);
    GM_CALLV(0x80A38264u, 0x80169D20u, 0);
    R(3) = (R(29) + 1836);
    R(4) = (0 + -1);
    GM_CALLV(0x80A38270u, 0x80069060u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A382DC; }
    { uint32_t a_ = R(29); R(31) = a_ + 0x5C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if ((CR_BIT(ctx, 2))) { goto L_80A382A8; }
    R(4) = (0 + 0x80330000u);
    R(3) = R(31) |R(31);
    R(4) = (R(4) + -26280);
    st32(base, (R(31) + 0), R(4));
    GM_CALLV(0x80A38294u, 0x8016D4B0u, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if ((CR_BIT(ctx, 2))) { goto L_80A382A8; }
    R(3) = R(31) |R(31);
    R(4) = (0 + 0);
    GM_CALLV(0x80A382A8u, 0x802D7B20u, 0);
L_80A382A8:;
    { uint32_t a_ = R(29); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if ((CR_BIT(ctx, 2))) { goto L_80A382B8; }
    R(4) = (0 + 0);
    GM_CALLV(0x80A382B8u, 0x80168D80u, 0);
L_80A382B8:;
    R(3) = (R(29) + 1352);
    R(4) = (0 + -1);
    GM_CALLV(0x80A382C4u, 0x80169D20u, 0);
    R(3) = (R(29) + 1320);
    R(4) = (0 + -1);
    GM_CALLV(0x80A382D0u, 0x80069060u, 0);
    R(3) = R(29) |R(29);
    R(4) = (0 + 0);
    GM_CALLV(0x80A382DCu, 0x80095130u, 0);
L_80A382DC:;
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if ((!CR_BIT(ctx, 1))) { goto L_80A382EC; }
    R(3) = R(29) |R(29);
    GM_CALLV(0x80A382ECu, 0x80162920u, 0);
L_80A382EC:;
    R(3) = R(29) |R(29);
    R(0) = lr;
}
/* (static initialiser of daEnJugemBody_c: its state objects Move 0x80B17018 and ThrowActor
   0x80B17058 from the function table 0x80AF3D88, and the virtual states DieFumi 0x80B17094 and
   DieFall 0x80B170D4 based on dEn_c's (fn_3_95980, fn_3_95970), each with its name 0x80AF3E18..
   and registered for destruction) */
static void jugembody_static_init_38310(GM_CTX) {
    GM_FN(0x80A38310); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 176);
    R(29) = (0 + 0x80AF0000u);
    R(28) = (0 + 0x80B10000u);
    R(29) = (R(29) + 14968);
    R(3) = (R(29) + 784);
    R(26) = ld32(base, (R(29) + 784));
    R(6) = (R(29) + 796);
    R(5) = (R(29) + 808);
    R(12) = ld32(base, (R(3) + 4));
    R(28) = (R(28) + 28680);
    R(11) = ld32(base, (R(3) + 8));
    R(4) = (R(29) + 928);
    R(10) = ld32(base, (R(29) + 796));
    R(3) = (R(28) + 16);
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 808));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 116), R(26));
    st32(base, (f + 120), R(12));
    st32(base, (f + 124), R(11));
    st32(base, (f + 128), R(10));
    st32(base, (f + 132), R(9));
    st32(base, (f + 136), R(8));
    st32(base, (f + 140), R(7));
    st32(base, (f + 144), R(6));
    st32(base, (f + 148), R(0));
    GM_CALLV(0x80A38394u, 0x8015F7C0u, 0);
    R(31) = (0 + 0x80AF0000u);
    R(3) = (R(28) + 16);
    R(26) = ld32(base, (f + 140));
    R(31) = (R(31) + 16088);
    R(12) = ld32(base, (f + 144));
    R(30) = (0 + 0x80A40000u);
    R(11) = ld32(base, (f + 148));
    R(4) = (R(30) + -31104);
    R(10) = ld32(base, (f + 128));
    R(5) = (R(28) + 0);
    R(9) = ld32(base, (f + 132));
    R(8) = ld32(base, (f + 136));
    R(7) = ld32(base, (f + 116));
    R(6) = ld32(base, (f + 120));
    R(0) = ld32(base, (f + 124));
    st32(base, (R(28) + 16), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A383FCu, 0x809A2E40u, 0);
    R(3) = (R(29) + 820);
    R(6) = (R(29) + 832);
    R(5) = (R(29) + 844);
    R(26) = ld32(base, (R(29) + 820));
    R(12) = ld32(base, (R(3) + 4));
    R(4) = (R(29) + 960);
    R(11) = ld32(base, (R(3) + 8));
    R(3) = (R(28) + 80);
    R(10) = ld32(base, (R(29) + 832));
    R(9) = ld32(base, (R(6) + 4));
    R(8) = ld32(base, (R(6) + 8));
    R(7) = ld32(base, (R(29) + 844));
    R(6) = ld32(base, (R(5) + 4));
    R(0) = ld32(base, (R(5) + 8));
    st32(base, (f + 80), R(26));
    st32(base, (f + 84), R(12));
    st32(base, (f + 88), R(11));
    st32(base, (f + 92), R(10));
    st32(base, (f + 96), R(9));
    st32(base, (f + 100), R(8));
    st32(base, (f + 104), R(7));
    st32(base, (f + 108), R(6));
    st32(base, (f + 112), R(0));
    GM_CALLV(0x80A3845Cu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 80);
    R(26) = ld32(base, (f + 104));
    R(12) = ld32(base, (f + 108));
    R(4) = (R(30) + -31104);
    R(11) = ld32(base, (f + 112));
    R(5) = (R(28) + 64);
    R(10) = ld32(base, (f + 92));
    R(9) = ld32(base, (f + 96));
    R(8) = ld32(base, (f + 100));
    R(7) = ld32(base, (f + 80));
    R(6) = ld32(base, (f + 84));
    R(0) = ld32(base, (f + 88));
    st32(base, (R(28) + 80), R(31));
    st32(base, (R(3) + 12), R(26));
    st32(base, (R(3) + 16), R(12));
    st32(base, (R(3) + 20), R(11));
    st32(base, (R(3) + 24), R(10));
    st32(base, (R(3) + 28), R(9));
    st32(base, (R(3) + 32), R(8));
    st32(base, (R(3) + 36), R(7));
    st32(base, (R(3) + 40), R(6));
    st32(base, (R(3) + 44), R(0));
    GM_CALLV(0x80A384B8u, 0x809A2E40u, 0);
    R(5) = (R(29) + 856);
    R(4) = (R(29) + 868);
    R(3) = (R(29) + 880);
    R(11) = ld32(base, (R(29) + 856));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 996);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 868));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 880));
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
    GM_CALLV(0x80A38514u, 0x80A38750u, 0);
    R(26) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 140);
    GM_CALLV(0x80A38524u, 0x8015F7C0u, 0);
    R(3) = (R(28) + 140);
    R(27) = ld32(base, (f + 68));
    R(12) = ld32(base, (f + 72));
    R(30) = (0 + 0x80AF0000u);
    R(11) = ld32(base, (f + 76));
    R(30) = (R(30) + 16036);
    R(10) = ld32(base, (f + 56));
    R(31) = (0 + 0x80A40000u);
    R(9) = ld32(base, (f + 60));
    R(4) = (R(31) + -31008);
    R(8) = ld32(base, (f + 64));
    R(5) = (R(28) + 128);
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
    GM_CALLV(0x80A38590u, 0x809A2E40u, 0);
    R(5) = (R(29) + 892);
    R(4) = (R(29) + 904);
    R(3) = (R(29) + 916);
    R(11) = ld32(base, (R(29) + 892));
    R(10) = ld32(base, (R(5) + 4));
    R(27) = (R(29) + 1032);
    R(9) = ld32(base, (R(5) + 8));
    R(8) = ld32(base, (R(29) + 904));
    R(7) = ld32(base, (R(4) + 4));
    R(6) = ld32(base, (R(4) + 8));
    R(5) = ld32(base, (R(29) + 916));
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
    GM_CALLV(0x80A385ECu, 0x80A38740u, 0);
    R(29) = R(3) |R(3);
    R(4) = R(27) |R(27);
    R(3) = (R(28) + 204);
    GM_CALLV(0x80A385FCu, 0x8015F7C0u, 0);
    R(3) = (R(28) + 204);
    R(27) = ld32(base, (f + 32));
    R(12) = ld32(base, (f + 36));
    R(4) = (R(31) + -31008);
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
    GM_CALLV(0x80A3865Cu, 0x809A2E40u, 0);
    R(11) = (f + 176);
    R(0) = lr;
}
/* (returns dEn_c::StateID_DieFall 0x80357BF4) */
static void get_den_state_diefall_38740(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31732);
}
/* (returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void get_den_state_diefumi_38750(GM_CTX) {
    R(3) = (0 + 0x80350000u);
    R(3) = (R(3) + 31668);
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
E(fn_3_42090, 4) { coinangle_build_e4e60(GM_PASS); }
E(fn_3_42210, 4) { coinangle_create_e4fe0(GM_PASS); }
E(fn_3_42450, 4) { coinangle_execute_e5220(GM_PASS); }
E(fn_3_42500, 4) { coinangle_draw_e52d0(GM_PASS); }
E(fn_3_42510, 4) { coinangle_delete_e52e0(GM_PASS); }
E(fn_3_42600, 4) { coinangle_place_tile_e53d0(GM_PASS); }
E(fn_3_42720, 4) { coinangle_find_parent_e54f0(GM_PASS); }
E(fn_3_427C0, 4) { coinangle_attach_e5590(GM_PASS); }
E(fn_3_428D0, 4) { coinangle_follow_e56a0(GM_PASS); }
E(fn_3_42CE0, 4) { coinangle_is_quake_damage_e5ab0(GM_PASS); }
E(fn_3_42CF0, 4) { coinangle_dtor_e5ac0(GM_PASS); }
E(fn_3_42EA0, 4) { coinangle_sinit_e5c70(GM_PASS); }
E(fn_3_431E0, 4) { coinfloor_build_e5fb0(GM_PASS); }
E(fn_3_43300, 4) { coinfloor_create_e60d0(GM_PASS); }
E(fn_3_434D0, 4) { coinfloor_execute_e62a0(GM_PASS); }
E(fn_3_43500, 4) { coinfloor_draw_e62d0(GM_PASS); }
E(fn_3_43510, 4) { coinfloor_delete_e62e0(GM_PASS); }
E(fn_3_43570, 4) { coinfloor_find_floor_e6340(GM_PASS); }
E(fn_3_435D0, 4) { coinfloor_attach_e63a0(GM_PASS); }
E(fn_3_43720, 4) { coinfloor_follow_e64f0(GM_PASS); }
E(fn_3_43820, 4) { coinfloor_place_tile_e65f0(GM_PASS); }
E(fn_3_43930, 4) { empty_e6700(GM_PASS); }
E(fn_3_43950, 4) { coinfloor_anglemove_exec_e6720(GM_PASS); }
E(fn_3_439F0, 4) { coinfloor_dtor_e67c0(GM_PASS); }
E(fn_3_43B10, 4) { coinfloor_sinit_e68e0(GM_PASS); }
E(fn_3_43E50, 4) { coinjugem_build_e6c20(GM_PASS); }
E(fn_3_43F90, 4) { coinjugem_create_e6d60(GM_PASS); }
E(fn_3_44020, 4) { coinjugem_execute_e6df0(GM_PASS); }
E(fn_3_44070, 4) { coinjugem_draw_e6e40(GM_PASS); }
E(fn_3_440C0, 4) { coinjugem_delete_e6e90(GM_PASS); }
E(fn_3_440F0, 4) { coinjugem_follow_holder_e6ec0(GM_PASS); }
E(fn_3_44170, 4) { empty_e6f40(GM_PASS); }
E(fn_3_44180, 4) { coinjugem_set_z_e6f50(GM_PASS); }
E(fn_3_44190, 4) { coinjugem_check_release_e6f60(GM_PASS); }
E(fn_3_441C0, 4) { coinjugem_c_e6f90(GM_PASS); }
E(fn_3_441E0, 4) { coinjugem_throw_exec_e6fb0(GM_PASS); }
E(fn_3_442B0, 4) { coinjugem_spawn_e7080(GM_PASS); }
E(fn_3_442E0, 4) { coinjugem_dtor_e70b0(GM_PASS); }
E(fn_3_44400, 4) { coinjugem_sinit_e71d0(GM_PASS); }
E(fn_3_44D80, 4) { coinjump_sinit_e7b50(GM_PASS); }
E(fn_3_458B0, 4) { coinvolt_sinit_e8680(GM_PASS); }
E(fn_3_464B0, 4) { coinwater_sinit_e9280(GM_PASS); }
E(fn_3_46780, 4) { coinwind_build_e9550(GM_PASS); }
E(fn_3_46900, 4) { coinwind_create_e96d0(GM_PASS); }
E(fn_3_469C0, 4) { coinwind_execute_e9790(GM_PASS); }
E(fn_3_46A10, 4) { coinwind_draw_e97e0(GM_PASS); }
E(fn_3_46A40, 4) { coinwind_delete_e9810(GM_PASS); }
E(fn_3_46A70, 4) { coinwind_pow_e9840(GM_PASS); }
E(fn_3_46B00, 4) { coinwind_blow_e98d0(GM_PASS); }
E(fn_3_46BB0, 4) { empty_e9980(GM_PASS); }
E(fn_3_46BC0, 4) { empty_e9990(GM_PASS); }
E(fn_3_46BD0, 4) { coinwind_windmove_exec_e99a0(GM_PASS); }
E(fn_3_46C20, 4) { coinwind_powdown_begin_e99f0(GM_PASS); }
E(fn_3_46D00, 4) { coinwind_powdown_exec_e9ad0(GM_PASS); }
E(fn_3_46E70, 4) { coinwind_spawn_e9c40(GM_PASS); }
E(fn_3_46E90, 4) { coinwind_is_quake_damage_e9c60(GM_PASS); }
E(fn_3_46EA0, 4) { coinwind_dtor_e9c70(GM_PASS); }
E(fn_3_47020, 4) { coinwind_sinit_e9df0(GM_PASS); }
E(fn_3_49B70, 4) { crasher_sinit_ec940(GM_PASS); }
E(fn_3_4A340, 4) { ret_dien_diefall_ed110(GM_PASS); }
E(fn_3_4A350, 4) { ret_dien_diefumi_ed120(GM_PASS); }
E(fn_3_4C090, 4) { crow_sinit_eee60(GM_PASS); }
E(fn_3_4C7B0, 4) { ret_dien_diefall_ef580(GM_PASS); }
E(fn_3_4C7C0, 4) { ret_dien_diefumi_ef590(GM_PASS); }
E(fn_3_4D160, 4) { dokanpakkun_vf5c_tail_eff30(GM_PASS); }
E(fn_3_4D170, 4) { dokanpakkun_cc_add_eff40(GM_PASS); }
E(fn_3_4D1B0, 4) { dokanpakkun_cc_remove_eff80(GM_PASS); }
E(fn_3_4D310, 4) { dokanfpakkundown_sinit_f00e0(GM_PASS); }
E(fn_3_4D500, 4) { ret_dien_eatin_f02d0(GM_PASS); }
E(fn_3_4DE30, 4) { dokanfpakkunleft_sinit_f0c00(GM_PASS); }
E(fn_3_4E020, 4) { ret_dien_eatin_f0df0(GM_PASS); }
E(fn_3_4E9B0, 4) { dokanfpakkunright_sinit_f1780(GM_PASS); }
E(fn_3_4EBA0, 4) { ret_dien_eatin_f1970(GM_PASS); }
E(fn_3_4F660, 4) { dokanfpakkunup_sinit_f2430(GM_PASS); }
E(fn_3_4F850, 4) { ret_dien_eatin_f2620(GM_PASS); }
E(fn_3_501B0, 4) { dokanpakkundown_sinit_f2f80(GM_PASS); }
E(fn_3_503A0, 4) { ret_dien_eatin_f3170(GM_PASS); }
E(fn_3_50CB0, 4) { dokanpakkunleft_sinit_f3a80(GM_PASS); }
E(fn_3_50EA0, 4) { ret_dien_eatin_f3c70(GM_PASS); }
E(fn_3_517B0, 4) { dokanpakkunright_sinit_f4580(GM_PASS); }
E(fn_3_519A0, 4) { ret_dien_eatin_f4770(GM_PASS); }
E(fn_3_51C90, 4) { dokanpakkunup_build_f4a60(GM_PASS); }
E(fn_3_51D40, 4) { dokanpakkunup_init_cc_f4b10(GM_PASS); }
E(fn_3_51DF0, 4) { dokanpakkunup_set_cc_size_f4bc0(GM_PASS); }
E(fn_3_52040, 4) { dokanpakkunup_no_player_near_f4e10(GM_PASS); }
E(fn_3_52100, 4) { dokanpakkunup_follow_tongue_f4ed0(GM_PASS); }
E(fn_3_52190, 4) { dokanpakkunup_state_eatin_begin_f4f60(GM_PASS); }
E(fn_3_521C0, 4) { dokanpakkunup_state_eatin_end_f4f90(GM_PASS); }
E(fn_3_521D0, 4) { dokanpakkunup_state_eatin_exec_f4fa0(GM_PASS); }
E(fn_3_52300, 4) { dokanpakkunup_clear_1704_f50d0(GM_PASS); }
E(fn_3_52310, 4) { dokanpakkunup_dtor_f50e0(GM_PASS); }
E(fn_3_523B0, 4) { dokanpakkunup_sinit_f5180(GM_PASS); }
E(fn_3_525A0, 4) { ret_dien_eatin_f5370(GM_PASS); }
E(fn_3_52B60, 4) { en_80ae7ec8_empty_f5930(GM_PASS); }
E(fn_3_52B70, 4) { en_80ae7ec8_cc_add_f5940(GM_PASS); }
E(fn_3_54400, 4) { dosun_sinit_f71d0(GM_PASS); }
E(fn_3_54BD0, 4) { ret_dien_ice_f79a0(GM_PASS); }
E(fn_3_54BE0, 4) { ret_dien_diefall_f79b0(GM_PASS); }
E(fn_3_552D0, 4) { eatjugem_sinit_f80a0(GM_PASS); }
E(fn_3_554C0, 4) { ret_dien_eatout_f8290(GM_PASS); }
E(fn_3_557B0, 4) { sunlight_build_f8580(GM_PASS); }
E(fn_3_55810, 4) { sunlight_create_f85e0(GM_PASS); }
E(fn_3_55880, 4) { sunlight_execute_f8650(GM_PASS); }
E(fn_3_55890, 4) { sunlight_draw_f8660(GM_PASS); }
E(fn_3_558A0, 4) { sunlight_dodelete_f8670(GM_PASS); }
E(fn_3_558B0, 4) { sunlight_dtor_f8680(GM_PASS); }
E(fn_3_56EA0, 4) { firebar_sinit_f9c70(GM_PASS); }
E(fn_3_5A260, 4) { firesnake_sinit_fd030(GM_PASS); }
E(fn_3_5AE00, 4) { ret_dien_diefall_fdbd0(GM_PASS); }
E(fn_3_5B810, 4) { fixationicicle_sinit_fe5e0(GM_PASS); }
E(fn_3_5BAA0, 4) { fruit_build_fe870(GM_PASS); }
E(fn_3_5BBD0, 4) { sndhandle_ct_fe9a0(GM_PASS); }
E(fn_3_5BBF0, 4) { sndhandle_dtor_fe9c0(GM_PASS); }
E(fn_3_5BD50, 4) { fruit_create_feb20(GM_PASS); }
E(fn_3_5BE70, 4) { fruit_execute_fec40(GM_PASS); }
E(fn_3_5BEC0, 4) { fruit_draw_fec90(GM_PASS); }
E(fn_3_5BFC0, 4) { fruit_dodelete_fed90(GM_PASS); }
E(fn_3_5BFD0, 4) { fruit_create_model_feda0(GM_PASS); }
E(fn_3_5C120, 4) { fruit_sync_anim_feef0(GM_PASS); }
E(fn_3_5C1D0, 4) { fruit_eaten_fefa0(GM_PASS); }
E(fn_3_5C230, 4) { fruit_empty_ff000(GM_PASS); }
E(fn_3_5C240, 4) { fruit_collect_ff010(GM_PASS); }
E(fn_3_5C390, 4) { fruit_start_sound_ff160(GM_PASS); }
E(fn_3_5C3A0, 4) { fruit_state_wait_begin_ff170(GM_PASS); }
E(fn_3_5C3C0, 4) { fruit_state_wait_exec_ff190(GM_PASS); }
E(fn_3_5C480, 4) { fruit_ret0_ff250(GM_PASS); }
E(fn_3_5C490, 4) { fruit_empty_ff260(GM_PASS); }
E(fn_3_5C4B0, 4) { fruit_dtor_ff280(GM_PASS); }
E(fn_3_5CFB0, 4) { fruit_sinit_ffd80(GM_PASS); }
E(fn_3_5EE80, 4) { gabon_sinit_01c50(GM_PASS); }
E(fn_3_5F420, 4) { ret_dien_diefall_021f0(GM_PASS); }
E(fn_3_5F430, 4) { ret_dien_diefumi_02200(GM_PASS); }
E(fn_3_60980, 4) { gakenoko_sinit_03750(GM_PASS); }
E(fn_3_61090, 4) { ret_dien_diefumi_03e60(GM_PASS); }
E(fn_3_61450, 4) { ret_nostate_04220(GM_PASS); }
E(fn_3_64280, 4) { gesso_sinit_07050(GM_PASS); }
E(fn_3_65320, 4) { ret_dien_diefall_080f0(GM_PASS); }
E(fn_3_660B0, 4) { gessochild_sinit_08e80(GM_PASS); }
E(fn_3_66590, 4) { ret_dien_diesmoke_09360(GM_PASS); }
E(fn_3_665A0, 4) { ret_dien_diefall_09370(GM_PASS); }
E(fn_3_66980, 4) { glpole_ct_09750(GM_PASS); }
E(fn_3_66B50, 4) { fanm_ct_09920(GM_PASS); }
E(fn_3_66EE0, 4) { glpole_execute_09cb0(GM_PASS); }
E(fn_3_66FC0, 4) { glpole_draw_09d90(GM_PASS); }
E(fn_3_67280, 4) { glpole_dodelete_0a050(GM_PASS); }
E(fn_3_672E0, 4) { glpole_create_models_0a0b0(GM_PASS); }
E(fn_3_67720, 4) { glpole_node_cb_0a4f0(GM_PASS); }
E(fn_3_678E0, 4) { glpole_push_player_x_0a6b0(GM_PASS); }
E(fn_3_679F0, 4) { glpole_offscreen_x_0a7c0(GM_PASS); }
E(fn_3_67A50, 4) { glpole_clear_enemies_0a820(GM_PASS); }
E(fn_3_68080, 4) { glpole_player_goal_0ae50(GM_PASS); }
E(fn_3_68370, 4) { glpole_player_hanging_0b140(GM_PASS); }
E(fn_3_68760, 4) { glpole_anim_update_0b530(GM_PASS); }
E(fn_3_68800, 4) { glpole_state_check_begin_0b5d0(GM_PASS); }
E(fn_3_68810, 4) { glpole_state_check_end_0b5e0(GM_PASS); }
E(fn_3_68820, 4) { glpole_state_check_exec_0b5f0(GM_PASS); }
E(fn_3_688D0, 4) { glpole_state_flagdown_begin_0b6a0(GM_PASS); }
E(fn_3_68950, 4) { glpole_state_flagdown_end_0b720(GM_PASS); }
E(fn_3_68960, 4) { glpole_state_flagdown_exec_0b730(GM_PASS); }
E(fn_3_68A50, 4) { glpole_state_wait_begin_0b820(GM_PASS); }
E(fn_3_68A70, 4) { glpole_state_wait_exec_0b840(GM_PASS); }
E(fn_3_68A80, 4) { glpole_dtor_0b850(GM_PASS); }
E(fn_3_68BB0, 4) { glpole_sinit_0b980(GM_PASS); }
E(fn_3_69FC0, 4) { gokubutobigpileunder_sinit_0cd90(GM_PASS); }
E(fn_3_6A260, 4) { ret_state_80353c64_0d030(GM_PASS); }
E(fn_3_6A270, 4) { ret_state_80353be4_0d040(GM_PASS); }
E(fn_3_6B3D0, 4) { gokubutobigpileupper_sinit_0e1a0(GM_PASS); }
E(fn_3_6B670, 4) { ret_state_80353c64_0e440(GM_PASS); }
E(fn_3_6B680, 4) { ret_state_80353be4_0e450(GM_PASS); }
E(fn_3_6C410, 4) { greencoin_sinit_0f1e0(GM_PASS); }
E(fn_3_6D090, 4) { gurarock_sinit_0fe60(GM_PASS); }
E(fn_3_6E150, 4) { gurayuka_sinit_10f20(GM_PASS); }
E(fn_3_6EB10, 4) { guru_sinit_118e0(GM_PASS); }
E(fn_3_6FE70, 4) { hammerbros_sinit_12c40(GM_PASS); }
E(fn_3_70110, 4) { ret_state_80352cf4_12ee0(GM_PASS); }
E(fn_3_70120, 4) { ret_state_80352c34_12ef0(GM_PASS); }
E(fn_3_728F0, 4) { hanachan_sinit_156c0(GM_PASS); }
E(fn_3_72E80, 4) { ret_dien_diefall_15c50(GM_PASS); }
E(fn_3_75710, 4) { himanbros_sinit_184e0(GM_PASS); }
E(fn_3_76060, 4) { ret_dien_diefall_18e30(GM_PASS); }
E(fn_3_76070, 4) { ret_dien_diefumi_18e40(GM_PASS); }
E(fn_3_78BC0, 4) { hnswich_sinit_1b990(GM_PASS); }
E(fn_3_7CA60, 4) { ibaramushi_sinit_1f830(GM_PASS); }
E(fn_3_7CF40, 4) { ret_dien_diefall_1fd10(GM_PASS); }
E(fn_3_7CF50, 4) { ret_dien_diefumi_1fd20(GM_PASS); }
E(fn_3_7D970, 4) { icebros_sinit_20740(GM_PASS); }
E(fn_3_7EE50, 4) { icicle_sinit_21c20(GM_PASS); }
E(fn_3_81360, 4) { igakuribo_sinit_24130(GM_PASS); }
E(fn_3_819B0, 4) { ret_dien_diefumi_24780(GM_PASS); }
E(fn_3_83530, 4) { igapuku_sinit_26300(GM_PASS); }
E(fn_3_83A00, 4) { ret_dien_diefall_267d0(GM_PASS); }
E(fn_3_83CF0, 4) { item_build_26ac0(GM_PASS); }
E(fn_3_846A0, 4) { item_postcreate_27470(GM_PASS); }
E(fn_3_846C0, 4) { item_execute_27490(GM_PASS); }
E(fn_3_84910, 4) { item_draw_276e0(GM_PASS); }
E(fn_3_84AA0, 4) { item_dodelete_27870(GM_PASS); }
E(fn_3_84AB0, 4) { item_cc_callback_27880(GM_PASS); }
E(fn_3_84DE0, 4) { item_get_speed_x_27bb0(GM_PASS); }
E(fn_3_84E20, 4) { item_create_model_27bf0(GM_PASS); }
E(fn_3_85170, 4) { item_landing_phase_27f40(GM_PASS); }
E(fn_3_85430, 4) { item_set_speed_y_28200(GM_PASS); }
E(fn_3_854A0, 4) { item_model_vf28_28270(GM_PASS); }
E(fn_3_854B0, 4) { item_get_effect_28280(GM_PASS); }
E(fn_3_85B40, 4) { item_timer_tick_28910(GM_PASS); }
E(fn_3_85C30, 4) { item_get_z_28a00(GM_PASS); }
E(fn_3_85C70, 4) { item_start_move_state_28a40(GM_PASS); }
E(fn_3_85E00, 4) { item_cc_enable_28bd0(GM_PASS); }
E(fn_3_85E20, 4) { item_appear_effect_28bf0(GM_PASS); }
E(fn_3_85F80, 4) { item_land_effect_28d50(GM_PASS); }
E(fn_3_86070, 4) { item_unit_check_28e40(GM_PASS); }
E(fn_3_860F0, 4) { item_star_tail_effect_28ec0(GM_PASS); }
E(fn_3_86190, 4) { item_propeller_effect_28f60(GM_PASS); }
E(fn_3_862E0, 4) { item_quake_start_290b0(GM_PASS); }
E(fn_3_86310, 4) { item_quake_stop_290e0(GM_PASS); }
E(fn_3_86330, 4) { item_water_check_29100(GM_PASS); }
E(fn_3_86380, 4) { item_water_speed_29150(GM_PASS); }
E(fn_3_86450, 4) { item_set_anim_29220(GM_PASS); }
E(fn_3_864F0, 4) { item_anim_wait_292c0(GM_PASS); }
E(fn_3_86510, 4) { item_anim_out2_292e0(GM_PASS); }
E(fn_3_86F00, 4) { item_state_wait_begin_29cd0(GM_PASS); }
E(fn_3_86F30, 4) { item_state_wait_end_29d00(GM_PASS); }
E(fn_3_86F40, 4) { item_state_wait_exec_29d10(GM_PASS); }
E(fn_3_87220, 4) { item_state_kinokomove_begin_29ff0(GM_PASS); }
E(fn_3_872C0, 4) { item_state_kinokomove_end_2a090(GM_PASS); }
E(fn_3_872D0, 4) { item_state_kinokomove_exec_2a0a0(GM_PASS); }
E(fn_3_87CF0, 4) { item_state_coinjump_begin_2aac0(GM_PASS); }
E(fn_3_87E30, 4) { item_state_coinjump_exec_2ac00(GM_PASS); }
E(fn_3_880E0, 4) { item_state_obliquelyjump_begin_2aeb0(GM_PASS); }
E(fn_3_88200, 4) { item_state_obliquelyjump_end_2afd0(GM_PASS); }
E(fn_3_88210, 4) { item_state_obliquelyjump_exec_2afe0(GM_PASS); }
E(fn_3_88500, 4) { item_state_bamjumpup_end_2b2d0(GM_PASS); }
E(fn_3_88510, 4) { item_state_bamjumpup_exec_2b2e0(GM_PASS); }
E(fn_3_89150, 4) { item_set_display_type_2bf20(GM_PASS); }
E(fn_3_892A0, 4) { item_set_display_type_raw_2c070(GM_PASS); }
E(fn_3_89340, 4) { item_is_walker_type_2c110(GM_PASS); }
E(fn_3_89370, 4) { item_clear_877_by_type_2c140(GM_PASS); }
E(fn_3_893A0, 4) { item_dtor_2c170(GM_PASS); }
E(fn_3_89500, 4) { item_sinit_2c2d0(GM_PASS); }
E(fn_3_8A590, 4) { ret_dien_eatout_2d360(GM_PASS); }
E(fn_3_8B560, 4) { itemivy_sinit_2e330(GM_PASS); }
E(fn_3_8E300, 4) { jellyfish_sinit_310d0(GM_PASS); }
E(fn_3_8E7E0, 4) { ret_dien_ice_315b0(GM_PASS); }
E(fn_3_8E7F0, 4) { ret_dien_diefall_315c0(GM_PASS); }
E(fn_3_90650, 4) { jimenfpakkun_sinit_33420(GM_PASS); }
E(fn_3_90FB0, 4) { jimenpakkun_sinit_33d80(GM_PASS); }
E(fn_3_91250, 4) { ret_state_803534ac_34020(GM_PASS); }
E(fn_3_91260, 4) { ret_state_8035346c_34030(GM_PASS); }
E(fn_3_91550, 4) { jugem_build_34320(GM_PASS); }
E(fn_3_91620, 4) { jugem_build2_343f0(GM_PASS); }
E(fn_3_916F0, 4) { jugem_create_344c0(GM_PASS); }
E(fn_3_91910, 4) { jugem_preexecute_346e0(GM_PASS); }
E(fn_3_91990, 4) { jugem_execute_34760(GM_PASS); }
E(fn_3_91A20, 4) { jugem_draw_347f0(GM_PASS); }
E(fn_3_91A50, 4) { jugem_dodelete_34820(GM_PASS); }
E(fn_3_91AC0, 4) { jugem_place_model_34890(GM_PASS); }
E(fn_3_91C40, 4) { jugem_move_effect_34a10(GM_PASS); }
E(fn_3_91C80, 4) { jugem_screen_left_34a50(GM_PASS); }
E(fn_3_91E50, 4) { jugem_check_children_34c20(GM_PASS); }
E(fn_3_91F60, 4) { jugem_release_34d30(GM_PASS); }
E(fn_3_91FE0, 4) { jugem_create_model_34db0(GM_PASS); }
E(fn_3_92100, 4) { jugem_set_speed_x_34ed0(GM_PASS); }
E(fn_3_921D0, 4) { jugem_timer_34fa0(GM_PASS); }
E(fn_3_92230, 4) { jugem_near_player_vec_35000(GM_PASS); }
E(fn_3_922C0, 4) { jugem_turn_35090(GM_PASS); }
E(fn_3_92360, 4) { jugem_state_entryblock_begin_35130(GM_PASS); }
E(fn_3_924C0, 4) { jugem_state_entryblock_end_35290(GM_PASS); }
E(fn_3_924D0, 4) { jugem_state_entryblock_exec_352a0(GM_PASS); }
E(fn_3_92620, 4) { jugem_state_entryjugem_begin_353f0(GM_PASS); }
E(fn_3_92700, 4) { jugem_state_entryjugem_end_354d0(GM_PASS); }
E(fn_3_92710, 4) { jugem_state_entryjugem_exec_354e0(GM_PASS); }
E(fn_3_928C0, 4) { jugem_state_move_begin_35690(GM_PASS); }
E(fn_3_92950, 4) { jugem_state_move_end_35720(GM_PASS); }
E(fn_3_92960, 4) { jugem_state_move_exec_35730(GM_PASS); }
E(fn_3_92AA0, 4) { jugem_state_escape_begin_35870(GM_PASS); }
E(fn_3_92AD0, 4) { jugem_state_escape_exec_358a0(GM_PASS); }
E(fn_3_92B80, 4) { jugem_state_cloudwait_init_35950(GM_PASS); }
E(fn_3_92BB0, 4) { jugem_state_cloudwait_exec_35980(GM_PASS); }
E(fn_3_932F0, 4) { jugem_spawn_profile84_360c0(GM_PASS); }
E(fn_3_93330, 4) { jugem_dtor_36100(GM_PASS); }
E(fn_3_933F0, 4) { jugem_static_init_361c0(GM_PASS); }
E(fn_3_93A20, 4) { jugembody_build_367f0(GM_PASS); }
E(fn_3_93B10, 4) { jugembody_create_368e0(GM_PASS); }
E(fn_3_93C30, 4) { jugembody_execute_36a00(GM_PASS); }
E(fn_3_93D00, 4) { jugembody_draw_36ad0(GM_PASS); }
E(fn_3_93D30, 4) { jugembody_do_delete_36b00(GM_PASS); }
E(fn_3_93D60, 4) { jugembody_vcall_5c_36b30(GM_PASS); }
E(fn_3_93D70, 4) { jugembody_hit_player_36b40(GM_PASS); }
E(fn_3_93EB0, 4) { jugembody_hit_player2_36c80(GM_PASS); }
E(fn_3_94500, 4) { jugembody_eat_in_372d0(GM_PASS); }
E(fn_3_94700, 4) { jugembody_follow_parent_374d0(GM_PASS); }
E(fn_3_94790, 4) { jugembody_calc_model_37560(GM_PASS); }
E(fn_3_948C0, 4) { jugembody_create_model_37690(GM_PASS); }
E(fn_3_949E0, 4) { jugembody_set_anim_377b0(GM_PASS); }
E(fn_3_94A80, 4) { jugembody_delete_child_37850(GM_PASS); }
E(fn_3_94B00, 4) { jugembody_check_throw_378d0(GM_PASS); }
E(fn_3_94C20, 4) { jugembody_throw_actor_379f0(GM_PASS); }
E(fn_3_94DC0, 4) { jugembody_throw_anim_37b90(GM_PASS); }
E(fn_3_94FD0, 4) { jugembody_scale_coll_37da0(GM_PASS); }
E(fn_3_95040, 4) { jugembody_state_move_init_37e10(GM_PASS); }
E(fn_3_95050, 4) { jugembody_state_move_final_37e20(GM_PASS); }
E(fn_3_95060, 4) { jugembody_state_move_exec_37e30(GM_PASS); }
E(fn_3_95190, 4) { jugembody_state_throw_init_37f60(GM_PASS); }
E(fn_3_951D0, 4) { jugembody_state_throw_final_37fa0(GM_PASS); }
E(fn_3_951E0, 4) { jugembody_state_throw_exec_37fb0(GM_PASS); }
E(fn_3_95450, 4) { jugembody_dtor_38220(GM_PASS); }
E(fn_3_95540, 4) { jugembody_static_init_38310(GM_PASS); }
E(fn_3_95970, 4) { get_den_state_diefall_38740(GM_PASS); }
E(fn_3_95980, 4) { get_den_state_diefumi_38750(GM_PASS); }
