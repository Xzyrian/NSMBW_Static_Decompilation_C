/* gm_ax.c - the AX FX library's hot loop with its registers in locals (track A: the platform's
 * audio effects stay the game's own code; this only makes one run faster).
 *
 * AXFXReverbHiExpCallback (fn_801A3880, between AXFXReverbHiExpShutdown and __AllocDelayLine):
 * the SDK's "high quality" reverb, run for every 3 ms AX frame on the AUX bus buffers (left,
 * right, surround: 96 samples each) - the game's nw4r::snd FxReverbHi calls it. Recompiled, it
 * was most of the time spent in game code (8.5 % of all samples in a Linux level profile, 4.3 %
 * of a Windows laptop's): the recompiler's code keeps every PowerPC register in ppc_context in
 * memory, loading and storing it around every instruction.
 *
 * The function below is tools/gm_localize.py's output
 * (python3 tools/gm_localize.py 801A3880 hle_fn_801A3880): the recompiled statements unchanged -
 * every guest memory access, every floating point operation and its rounding, in order - with
 * r0-r31, f0-f13 / ps1, ctr and lr in C locals, written back to ctx before every call, around
 * ppc_poll and on return. So ctx and guest memory end up exactly as the recompiled code leaves
 * them - register-exact by construction. 8.5 % -> 7.2 % of a level profile; most of what is left
 * is the arithmetic's latency chain and denormals (the reverb's tail: x86 takes a slow path for
 * them, here in every rounding to single - flushing them to zero would take a quarter off, but
 * the PowerPC keeps them, so the results would differ). (gm_localize --singles, the values as C
 * floats, is slower here: float operations on denormals all take that path.) Checked with the deterministic replay's memory hash
 * (all of guest memory, every frame: identical to the recompiled code's over 17,081 frames).
 * Not with RT_GM_VERIFY: the effect's delay lines (about 20 heap buffers it reaches through its
 * struct) would have to be among the ranges it puts back between the two runs, and they can be
 * bigger than its buffer. Regenerate it rather than edit it - but for one line, marked "ahead":
 * before the sample loop (L_801A3940), sdk_reverb_ahead (rt_sdk_axfx.c) does all samples but the
 * last a block at a time, with the same results; this code does the last one, and all of them
 * when it can't (RT_SDK_ORIG=1). Put the line back after regenerating.
 * USA rev 2 main.dol addresses. */
#include "gm.h"
#include "rt_sdk.h"

void hle_fn_801A3880(ppc_context *ctx, uint8_t *base) {
    uint32_t r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, r25, r26, r27, r28, r29, r30, r31;
    ppc_fpr f0_0, f0_1, f0_2, f10_0, f10_1, f10_2, f10_3, f10_4, f10_5, f10_6, f11_0, f11_1, f11_2, f12_0, f12_1, f13_0, f13_1, f1_0, f1_1, f2_0, f2_1, f2_10, f2_11, f2_12, f2_13, f2_14, f2_15, f2_16, f2_17, f2_18, f2_19, f2_2, f2_20, f2_21, f2_22, f2_23, f2_24, f2_25, f2_3, f2_4, f2_5, f2_6, f2_7, f2_8, f2_9, f3_0, f3_1, f3_2, f4_0, f4_1, f5_0, f5_1, f5_2, f6_0, f6_1, f7_0, f7_1, f7_10, f7_11, f7_12, f7_13, f7_14, f7_15, f7_16, f7_17, f7_18, f7_19, f7_2, f7_20, f7_21, f7_22, f7_23, f7_24, f7_25, f7_26, f7_27, f7_3, f7_4, f7_5, f7_6, f7_7, f7_8, f7_9, f8_0, f8_1, f8_10, f8_11, f8_12, f8_13, f8_2, f8_3, f8_4, f8_5, f8_6, f8_7, f8_8, f8_9, f9_0, f9_1, f9_2, f9_3, f9_4, f9_5, f9_6, f9_7;
    int e_f10_6 = 1, e_f11_2 = 1, e_f12_1 = 1, e_f13_1 = 1, e_f1_1 = 1, e_f3_2 = 1, e_f4_1 = 1, e_f5_2 = 1, e_f6_1 = 1, e_f7_27 = 1, e_f8_13 = 1, e_f9_7 = 1;   /* (still the entry value: ctx holds it) */
    double p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13;
    uint32_t ctr, lr;
    { r0 = ctx->r[0]; r1 = ctx->r[1]; r2 = ctx->r[2]; r3 = ctx->r[3]; r4 = ctx->r[4]; r5 = ctx->r[5]; r6 = ctx->r[6]; r7 = ctx->r[7]; r8 = ctx->r[8]; r9 = ctx->r[9]; r10 = ctx->r[10]; r11 = ctx->r[11]; r12 = ctx->r[12]; r25 = ctx->r[25]; r26 = ctx->r[26]; r27 = ctx->r[27]; r28 = ctx->r[28]; r29 = ctx->r[29]; r30 = ctx->r[30]; r31 = ctx->r[31]; p0 = ctx->ps1[0]; p1 = ctx->ps1[1]; p2 = ctx->ps1[2]; p3 = ctx->ps1[3]; p4 = ctx->ps1[4]; p5 = ctx->ps1[5]; p6 = ctx->ps1[6]; p7 = ctx->ps1[7]; p8 = ctx->ps1[8]; p9 = ctx->ps1[9]; p10 = ctx->ps1[10]; p11 = ctx->ps1[11]; p12 = ctx->ps1[12]; p13 = ctx->ps1[13]; ctr = ctx->ctr; lr = ctx->lr; f0_0 = ctx->f[0]; f1_0 = ctx->f[1]; f2_0 = ctx->f[2]; f3_0 = ctx->f[3]; f4_0 = ctx->f[4]; f5_0 = ctx->f[5]; f6_0 = ctx->f[6]; f7_0 = ctx->f[7]; f8_0 = ctx->f[8]; f9_0 = ctx->f[9]; f10_0 = ctx->f[10]; f11_0 = ctx->f[11]; f12_0 = ctx->f[12]; f13_0 = ctx->f[13]; }
    PPC_ENTER(0x801A3880u);
    { uint32_t ea_ = r1 + -112; st32(base, ea_, r1); r1 = ea_; }
    r0 = lr;
    st32(base, (uint32_t)(r1 + 116), r0);
    r11 = (uint32_t)(r1 + 112);
    lr = 0x801A3894u; { ctx->r[0] = r0; ctx->r[1] = r1; ctx->r[2] = r2; ctx->r[3] = r3; ctx->r[4] = r4; ctx->r[5] = r5; ctx->r[6] = r6; ctx->r[7] = r7; ctx->r[8] = r8; ctx->r[9] = r9; ctx->r[10] = r10; ctx->r[11] = r11; ctx->r[12] = r12; ctx->r[25] = r25; ctx->r[26] = r26; ctx->r[27] = r27; ctx->r[28] = r28; ctx->r[29] = r29; ctx->r[30] = r30; ctx->r[31] = r31; ctx->ps1[0] = p0; ctx->ps1[1] = p1; ctx->ps1[2] = p2; ctx->ps1[3] = p3; ctx->ps1[4] = p4; ctx->ps1[5] = p5; ctx->ps1[6] = p6; ctx->ps1[7] = p7; ctx->ps1[8] = p8; ctx->ps1[9] = p9; ctx->ps1[10] = p10; ctx->ps1[11] = p11; ctx->ps1[12] = p12; ctx->ps1[13] = p13; ctx->ctr = ctr; ctx->lr = lr; ctx->f[0] = f0_0; ctx->f[1] = f1_0; ctx->f[2] = f2_0; ctx->f[3] = f3_0; ctx->f[4] = f4_0; ctx->f[5] = f5_0; ctx->f[6] = f6_0; ctx->f[7] = f7_0; ctx->f[8] = f8_0; ctx->f[9] = f9_0; ctx->f[10] = f10_0; ctx->f[11] = f11_0; ctx->f[12] = f12_0; ctx->f[13] = f13_0; } __save_gpr_entry_802DCD6C(ctx, base); { r0 = ctx->r[0]; r1 = ctx->r[1]; r2 = ctx->r[2]; r3 = ctx->r[3]; r4 = ctx->r[4]; r5 = ctx->r[5]; r6 = ctx->r[6]; r7 = ctx->r[7]; r8 = ctx->r[8]; r9 = ctx->r[9]; r10 = ctx->r[10]; r11 = ctx->r[11]; r12 = ctx->r[12]; r25 = ctx->r[25]; r26 = ctx->r[26]; r27 = ctx->r[27]; r28 = ctx->r[28]; r29 = ctx->r[29]; r30 = ctx->r[30]; r31 = ctx->r[31]; p0 = ctx->ps1[0]; p1 = ctx->ps1[1]; p2 = ctx->ps1[2]; p3 = ctx->ps1[3]; p4 = ctx->ps1[4]; p5 = ctx->ps1[5]; p6 = ctx->ps1[6]; p7 = ctx->ps1[7]; p8 = ctx->ps1[8]; p9 = ctx->ps1[9]; p10 = ctx->ps1[10]; p11 = ctx->ps1[11]; p12 = ctx->ps1[12]; p13 = ctx->ps1[13]; ctr = ctx->ctr; lr = ctx->lr; f0_0 = ctx->f[0]; f1_0 = ctx->f[1]; f2_0 = ctx->f[2]; f3_0 = ctx->f[3]; f4_0 = ctx->f[4]; f5_0 = ctx->f[5]; f6_0 = ctx->f[6]; f7_0 = ctx->f[7]; f8_0 = ctx->f[8]; f9_0 = ctx->f[9]; f10_0 = ctx->f[10]; f11_0 = ctx->f[11]; f12_0 = ctx->f[12]; f13_0 = ctx->f[13]; }
    r0 = ld32(base, (uint32_t)(r4 + 268));
    cr_cmp_s(ctx, 0, (int32_t)r0, 0);
    if ((CR_BIT(ctx, 2))) { goto L_801A38AC; }
    r0 = r0 & 0xFFFFFFFDu;
    st32(base, (uint32_t)(r4 + 268), r0);
    goto L_801A3D8C;
L_801A38AC:;
    r7 = ld32(base, (uint32_t)(r4 + 312));
    r6 = ld32(base, (uint32_t)(r3 + 0));
    r5 = ld32(base, (uint32_t)(r3 + 4));
    cr_cmp_s(ctx, 0, (int32_t)r7, 0);
    r0 = ld32(base, (uint32_t)(r3 + 8));
    st32(base, (uint32_t)(r1 + 44), r6);
    st32(base, (uint32_t)(r1 + 48), r5);
    st32(base, (uint32_t)(r1 + 52), r0);
    if ((CR_BIT(ctx, 2))) { goto L_801A38E8; }
    r5 = ld32(base, (uint32_t)(r7 + 0));
    r3 = ld32(base, (uint32_t)(r7 + 4));
    r0 = ld32(base, (uint32_t)(r7 + 8));
    st32(base, (uint32_t)(r1 + 8), r5);
    st32(base, (uint32_t)(r1 + 12), r3);
    st32(base, (uint32_t)(r1 + 16), r0);
L_801A38E8:;
    r7 = ld32(base, (uint32_t)(r4 + 316));
    cr_cmp_s(ctx, 0, (int32_t)r7, 0);
    if ((CR_BIT(ctx, 2))) { goto L_801A3900; }
    r3 = ld32(base, (uint32_t)(r7 + 0));
    r5 = ld32(base, (uint32_t)(r7 + 4));
    r6 = ld32(base, (uint32_t)(r7 + 8));
L_801A3900:;
    { uint32_t ea_ = (uint32_t)(r2 + -20800); f0_1.d = p0 = ldfs(base, ea_); }
    r31 = (uint32_t)(0 + 0);
    { uint32_t ea_ = (uint32_t)(r4 + 264); f1_1.d = p1 = ldfs(base, ea_); }
    r29 = (uint32_t)(0 + 0);
    { uint32_t ea_ = (uint32_t)(r2 + -20796); f5_1.d = p5 = ldfs(base, ea_); }
    r0 = (uint32_t)(0 + 0x43300000u);
    { uint32_t ea_ = (uint32_t)(r4 + 308); f3_1.d = p3 = ldfs(base, ea_); }
    f4_1.d = p4 = frsp(f0_1.d - f1_1.d);
    { uint32_t ea_ = (uint32_t)(r2 + -20792); f2_1.d = p2 = ldfs(base, ea_); }
    r30 = (uint32_t)(0 + 3);
    { uint32_t ea_ = (uint32_t)(r4 + 300); f0_2.d = p0 = ldfs(base, ea_); }
    f5_2.d = p5 = frsp(f5_1.d * f3_1.d);
    { uint32_t ea_ = (uint32_t)(r4 + 248); f3_2.d = p3 = ldfs(base, ea_); }
    f6_1.d = p6 = frsp(f2_1.d * f0_2.d);
    { uint32_t ea_ = (uint32_t)(r2 + -20784); f0_0.u = ld64(base, ea_); }
    r0 = r0 | 0x0u;
    { uint32_t *out[3] = {&r3, &r5, &r6}; r31 = sdk_reverb_ahead(ctx, r4, r1, r2, out); }   /* ahead */
L_801A3940:;
    r9 = r4 |r4;
    r10 = r4 |r4;
    r11 = r4 |r4;
    r7 = (uint32_t)(r1 + 8);
    r8 = (uint32_t)(r1 + 44);
    r12 = (uint32_t)(r1 + 20);
    ctr = r30;
    r0 = r0 | 0x0u;
L_801A3960:;
    r26 = ld32(base, (uint32_t)(r4 + 312));
    cr_cmp_s(ctx, 0, (int32_t)r26, 0);
    if ((CR_BIT(ctx, 2))) { goto L_801A39A0; }
    r27 = ld32(base, (uint32_t)(r7 + 0));
    r28 = ld32(base, (uint32_t)(r8 + 0));
    r26 = ld32(base, (uint32_t)(r27 + 0));
    r27 = (uint32_t)(r27 + 4);
    r28 = ld32(base, (uint32_t)(r28 + 0));
    st32(base, (uint32_t)(r1 + 56), r0);
    r26 = r28 + r26;
    r26 = r26 ^ 0x80000000u;
    st32(base, (uint32_t)(r1 + 60), r26);
    { uint32_t ea_ = (uint32_t)(r1 + 56); f2_2.u = ld64(base, ea_); }
    st32(base, (uint32_t)(r7 + 0), r27);
    f11_1.d = p11 = frsp(f2_2.d - f0_0.d);
    goto L_801A39BC;
L_801A39A0:;
    r26 = ld32(base, (uint32_t)(r8 + 0));
    st32(base, (uint32_t)(r1 + 64), r0);
    r26 = ld32(base, (uint32_t)(r26 + 0));
    r26 = r26 ^ 0x80000000u;
    st32(base, (uint32_t)(r1 + 68), r26);
    { uint32_t ea_ = (uint32_t)(r1 + 64); f2_3.u = ld64(base, ea_); }
    f11_1.d = p11 = frsp(f2_3.d - f0_0.d);
L_801A39BC:;
    r28 = ld32(base, (uint32_t)(r4 + 12));
    r27 = ld32(base, (uint32_t)(r4 + 16));
    r26 = ld32(base, (uint32_t)(r4 + 20));
    r28 = rotl32(r28, 2) & 0xFFFFFFFCu;
    r25 = ld32(base, (uint32_t)(r9 + 0));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r4 + 32); f9_1.d = p9 = ldfs(base, ea_); }
    r26 = rotl32(r26, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r25 + r28); f8_1.d = p8 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r4 + 36); f7_1.d = p7 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r25 + r27); f2_4.d = p2 = ldfs(base, ea_); }
    f8_2.d = p8 = frsp(f9_1.d * f8_1.d);
    { uint32_t ea_ = (uint32_t)(r4 + 40); f10_1.d = p10 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r25 + r26); f9_2.d = p9 = ldfs(base, ea_); }
    f2_5.d = p2 = frsp(f7_1.d * f2_4.d);
    { uint32_t ea_ = (uint32_t)(r25 + r26); stfs(base, ea_, f11_1.d); }
    f7_2.d = p7 = frsp(f10_1.d * f9_2.d);
    f2_6.d = p2 = frsp(f8_2.d + f2_5.d);
    r27 = ld32(base, (uint32_t)(r4 + 60));
    cr_cmp_s(ctx, 0, (int32_t)r27, 0);
    f2_7.d = p2 = frsp(f7_2.d + f2_6.d);
    if ((CR_BIT(ctx, 2))) { goto L_801A3A2C; }
    r27 = ld32(base, (uint32_t)(r4 + 56));
    r28 = ld32(base, (uint32_t)(r9 + 44));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r28 + r27); f9_3.d = p9 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r28 + r27); stfs(base, ea_, f11_1.d); }
    goto L_801A3A30;
L_801A3A2C:;
    f9_3.u = f11_1.u;
L_801A3A30:;
    r27 = ld32(base, (uint32_t)(r4 + 104));
    r25 = ld32(base, (uint32_t)(r10 + 68));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r4 + 140); f7_3.d = p7 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r25 + r27); f8_3.d = p8 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r2 + -20804); f10_2.d = p10 = ldfs(base, ea_); }
    f7_4.d = p7 = frsp(f8_3.d * f7_3.d);
    f10_3.d = p10 = frsp(f10_2.d + f8_3.d);
    f7_5.d = p7 = frsp(f9_3.d + f7_4.d);
    { uint32_t ea_ = (uint32_t)(r25 + r27); stfs(base, ea_, f7_5.d); }
    r27 = ld32(base, (uint32_t)(r4 + 108));
    r26 = ld32(base, (uint32_t)(r10 + 72));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r4 + 144); f7_6.d = p7 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r26 + r27); f8_4.d = p8 = ldfs(base, ea_); }
    f7_7.d = p7 = frsp(f8_4.d * f7_6.d);
    f10_4.d = p10 = frsp(f10_3.d + f8_4.d);
    f7_8.d = p7 = frsp(f9_3.d + f7_7.d);
    { uint32_t ea_ = (uint32_t)(r26 + r27); stfs(base, ea_, f7_8.d); }
    r27 = ld32(base, (uint32_t)(r4 + 112));
    r28 = ld32(base, (uint32_t)(r10 + 76));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r4 + 148); f7_9.d = p7 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r28 + r27); f8_5.d = p8 = ldfs(base, ea_); }
    f7_10.d = p7 = frsp(f8_5.d * f7_9.d);
    f10_5.d = p10 = frsp(f10_4.d + f8_5.d);
    f7_11.d = p7 = frsp(f9_3.d + f7_10.d);
    { uint32_t ea_ = (uint32_t)(r28 + r27); stfs(base, ea_, f7_11.d); }
    r27 = ld32(base, (uint32_t)(r4 + 176));
    r25 = ld32(base, (uint32_t)(r11 + 152));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r25 + r27); f8_6.d = p8 = ldfs(base, ea_); }
    f7_12.d = p7 = frsp(f8_6.d * f3_2.d);
    f7_13.d = p7 = frsp(f10_5.d + f7_12.d);
    { uint32_t ea_ = (uint32_t)(r25 + r27); stfs(base, ea_, f7_13.d); }
    f7_14.d = p7 = frsp(f7_13.d * f3_2.d);
    r27 = ld32(base, (uint32_t)(r4 + 180));
    r26 = ld32(base, (uint32_t)(r11 + 156));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    f8_7.d = p8 = frsp(f8_6.d - f7_14.d);
    { uint32_t ea_ = (uint32_t)(r26 + r27); f9_4.d = p9 = ldfs(base, ea_); }
    f7_15.d = p7 = frsp(f9_4.d * f3_2.d);
    f7_16.d = p7 = frsp(f8_7.d + f7_15.d);
    { uint32_t ea_ = (uint32_t)(r26 + r27); stfs(base, ea_, f7_16.d); }
    f8_8.d = p8 = frsp(f7_16.d * f3_2.d);
    { uint32_t ea_ = (uint32_t)(r9 + 252); f7_17.d = p7 = ldfs(base, ea_); }
    f8_9.d = p8 = frsp(f9_4.d - f8_8.d);
    f7_18.d = p7 = frsp(f1_1.d * f7_17.d);
    f8_10.d = p8 = frsp(f4_1.d * f8_9.d);
    f9_5.d = p9 = frsp(f8_10.d + f7_18.d);
    { uint32_t ea_ = (uint32_t)(r9 + 252); stfs(base, ea_, f9_5.d); }
    r27 = ld32(base, (uint32_t)(r9 + 212));
    r28 = ld32(base, (uint32_t)(r9 + 200));
    r27 = rotl32(r27, 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (uint32_t)(r28 + r27); f8_11.d = p8 = ldfs(base, ea_); }
    f7_19.d = p7 = frsp(f8_11.d * f3_2.d);
    f7_20.d = p7 = frsp(f9_5.d + f7_19.d);
    { uint32_t ea_ = (uint32_t)(r28 + r27); stfs(base, ea_, f7_20.d); }
    f7_21.d = p7 = frsp(f7_20.d * f3_2.d);
    r27 = ld32(base, (uint32_t)(r9 + 212));
    r27 = (uint32_t)(r27 + 1);
    st32(base, (uint32_t)(r9 + 212), r27);
    f7_22.d = p7 = frsp(f8_11.d - f7_21.d);
    r28 = ld32(base, (uint32_t)(r9 + 224));
    { uint32_t ea_ = (uint32_t)(r12 + 0); stfs(base, ea_, f7_22.d); }
    cr_cmp_u(ctx, 0, r27, r28);
    if ((CR_BIT(ctx, 0))) { goto L_801A3B40; }
    st32(base, (uint32_t)(r9 + 212), r29);
L_801A3B40:;
    { uint32_t ea_ = (uint32_t)(r12 + 0); f7_23.d = p7 = ldfs(base, ea_); }
    r7 = (uint32_t)(r7 + 4);
    r8 = (uint32_t)(r8 + 4);
    r9 = (uint32_t)(r9 + 4);
    f7_24.d = p7 = frsp(f7_23.d * f5_2.d);
    r10 = (uint32_t)(r10 + 12);
    r11 = (uint32_t)(r11 + 8);
    f2_8.d = p2 = frsp(f7_24.d + f2_7.d);
    { uint32_t ea_ = (uint32_t)(r12 + 0); stfs(base, ea_, f2_8.d); }
    r12 = (uint32_t)(r12 + 4);
    ctr--;
    if ((ctr != 0)) { if (((++ppc_poll_counter) & 0xFF) == 0 && (ctx->msr & 0x8000u)) { { ctx->r[0] = r0; ctx->r[1] = r1; ctx->r[2] = r2; ctx->r[3] = r3; ctx->r[4] = r4; ctx->r[5] = r5; ctx->r[6] = r6; ctx->r[7] = r7; ctx->r[8] = r8; ctx->r[9] = r9; ctx->r[10] = r10; ctx->r[11] = r11; ctx->r[12] = r12; ctx->r[25] = r25; ctx->r[26] = r26; ctx->r[27] = r27; ctx->r[28] = r28; ctx->r[29] = r29; ctx->r[30] = r30; ctx->r[31] = r31; ctx->ps1[0] = p0; ctx->ps1[1] = p1; ctx->ps1[2] = p2; ctx->ps1[3] = p3; ctx->ps1[4] = p4; ctx->ps1[5] = p5; ctx->ps1[6] = p6; ctx->ps1[7] = p7; ctx->ps1[8] = p8; ctx->ps1[9] = p9; ctx->ps1[10] = p10; ctx->ps1[11] = p11; ctx->ps1[12] = p12; ctx->ps1[13] = p13; ctx->ctr = ctr; ctx->lr = lr; ctx->f[0] = f0_0; ctx->f[1] = f1_1; ctx->f[2] = f2_8; ctx->f[3] = f3_2; ctx->f[4] = f4_1; ctx->f[5] = f5_2; ctx->f[6] = f6_1; ctx->f[7] = f7_24; ctx->f[8] = f8_11; ctx->f[9] = f9_5; ctx->f[10] = f10_5; ctx->f[11] = f11_1; if (!e_f12_1) ctx->f[12] = f12_1; if (!e_f13_1) ctx->f[13] = f13_1; } ppc_poll(ctx, base); { r0 = ctx->r[0]; r1 = ctx->r[1]; r2 = ctx->r[2]; r3 = ctx->r[3]; r4 = ctx->r[4]; r5 = ctx->r[5]; r6 = ctx->r[6]; r7 = ctx->r[7]; r8 = ctx->r[8]; r9 = ctx->r[9]; r10 = ctx->r[10]; r11 = ctx->r[11]; r12 = ctx->r[12]; r25 = ctx->r[25]; r26 = ctx->r[26]; r27 = ctx->r[27]; r28 = ctx->r[28]; r29 = ctx->r[29]; r30 = ctx->r[30]; r31 = ctx->r[31]; p0 = ctx->ps1[0]; p1 = ctx->ps1[1]; p2 = ctx->ps1[2]; p3 = ctx->ps1[3]; p4 = ctx->ps1[4]; p5 = ctx->ps1[5]; p6 = ctx->ps1[6]; p7 = ctx->ps1[7]; p8 = ctx->ps1[8]; p9 = ctx->ps1[9]; p10 = ctx->ps1[10]; p11 = ctx->ps1[11]; p12 = ctx->ps1[12]; p13 = ctx->ps1[13]; ctr = ctx->ctr; lr = ctx->lr; f0_0 = ctx->f[0]; f1_1 = ctx->f[1]; f2_8 = ctx->f[2]; f3_2 = ctx->f[3]; f4_1 = ctx->f[4]; f5_2 = ctx->f[5]; f6_1 = ctx->f[6]; f7_24 = ctx->f[7]; f8_11 = ctx->f[8]; f9_5 = ctx->f[9]; f10_5 = ctx->f[10]; f11_1 = ctx->f[11]; if (!e_f12_1) f12_1 = ctx->f[12]; if (!e_f13_1) f13_1 = ctx->f[13]; } } goto L_801A3960; }
    { uint32_t ea_ = (uint32_t)(r1 + 24); f12_1.d = p12 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r1 + 28); f11_2.d = p11 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r1 + 20); f10_6.d = p10 = ldfs(base, ea_); }
    f2_9.d = p2 = frsp(f12_1.d + f11_2.d);
    r12 = ld32(base, (uint32_t)(r1 + 44));
    f7_25.d = p7 = frsp(f10_6.d + f11_2.d);
    r8 = ld32(base, (uint32_t)(r1 + 52));
    r11 = (uint32_t)(r12 + 4);
    r10 = ld32(base, (uint32_t)(r1 + 48));
    f9_6.d = p9 = frsp(f2_9.d * f6_1.d);
    r7 = (uint32_t)(r8 + 4);
    f8_12.d = p8 = frsp(f7_25.d * f6_1.d);
    r9 = (uint32_t)(r10 + 4);
    { uint32_t ea_ = (uint32_t)(r4 + 320); f2_10.d = p2 = ldfs(base, ea_); }
    f13_1.d = p13 = frsp(f10_6.d + f12_1.d);
    f9_7.d = p9 = frsp(f10_6.d + f9_6.d);
    st32(base, (uint32_t)(r1 + 44), r11);
    f8_13.d = p8 = frsp(f12_1.d + f8_12.d);
    f7_26.d = p7 = frsp(f13_1.d * f6_1.d);
    st32(base, (uint32_t)(r1 + 52), r7);
    f2_11.d = p2 = frsp(f9_7.d * f2_10.d);
    { uint32_t ea_ = (uint32_t)(r1 + 32); stfs(base, ea_, f9_7.d); }
    f7_27.d = p7 = frsp(f11_2.d + f7_26.d);
    f2_12.u = fctiw_bits(f2_11.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 36); stfs(base, ea_, f8_13.d); }
    { uint32_t ea_ = (uint32_t)(r1 + 64); st64(base, ea_, f2_12.u); }
    r11 = ld32(base, (uint32_t)(r1 + 68));
    st32(base, (uint32_t)(r12 + 0), r11);
    { uint32_t ea_ = (uint32_t)(r4 + 320); f2_13.d = p2 = ldfs(base, ea_); }
    { uint32_t ea_ = (uint32_t)(r1 + 40); stfs(base, ea_, f7_27.d); }
    f2_14.d = p2 = frsp(f8_13.d * f2_13.d);
    st32(base, (uint32_t)(r1 + 48), r9);
    f2_15.u = fctiw_bits(f2_14.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 56); st64(base, ea_, f2_15.u); }
    r7 = ld32(base, (uint32_t)(r1 + 60));
    st32(base, (uint32_t)(r10 + 0), r7);
    { uint32_t ea_ = (uint32_t)(r4 + 320); f2_16.d = p2 = ldfs(base, ea_); }
    f2_17.d = p2 = frsp(f7_27.d * f2_16.d);
    f2_0.u = fctiw_bits(f2_17.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 72); st64(base, ea_, f2_0.u); }
    r7 = ld32(base, (uint32_t)(r1 + 76));
    st32(base, (uint32_t)(r8 + 0), r7);
    r7 = ld32(base, (uint32_t)(r4 + 316));
    cr_cmp_s(ctx, 0, (int32_t)r7, 0);
    if ((CR_BIT(ctx, 2))) { goto L_801A3C74; }
    { uint32_t ea_ = (uint32_t)(r4 + 324); f2_18.d = p2 = ldfs(base, ea_); }
    f2_19.d = p2 = frsp(f9_7.d * f2_18.d);
    f2_20.u = fctiw_bits(f2_19.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 72); st64(base, ea_, f2_20.u); }
    r7 = ld32(base, (uint32_t)(r1 + 76));
    st32(base, (uint32_t)(r3 + 0), r7);
    r3 = (uint32_t)(r3 + 4);
    { uint32_t ea_ = (uint32_t)(r4 + 324); f2_21.d = p2 = ldfs(base, ea_); }
    f2_22.d = p2 = frsp(f8_13.d * f2_21.d);
    f2_23.u = fctiw_bits(f2_22.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 64); st64(base, ea_, f2_23.u); }
    r7 = ld32(base, (uint32_t)(r1 + 68));
    st32(base, (uint32_t)(r5 + 0), r7);
    r5 = (uint32_t)(r5 + 4);
    { uint32_t ea_ = (uint32_t)(r4 + 324); f2_24.d = p2 = ldfs(base, ea_); }
    f2_25.d = p2 = frsp(f7_27.d * f2_24.d);
    f2_0.u = fctiw_bits(f2_25.d, 1);
    { uint32_t ea_ = (uint32_t)(r1 + 56); st64(base, ea_, f2_0.u); }
    r7 = ld32(base, (uint32_t)(r1 + 60));
    st32(base, (uint32_t)(r6 + 0), r7);
    r6 = (uint32_t)(r6 + 4);
L_801A3C74:;
    r7 = ld32(base, (uint32_t)(r4 + 12));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 12), r8);
    r7 = ld32(base, (uint32_t)(r4 + 24));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3C90; }
    st32(base, (uint32_t)(r4 + 12), r29);
L_801A3C90:;
    r7 = ld32(base, (uint32_t)(r4 + 16));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 16), r8);
    r7 = ld32(base, (uint32_t)(r4 + 24));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3CAC; }
    st32(base, (uint32_t)(r4 + 16), r29);
L_801A3CAC:;
    r7 = ld32(base, (uint32_t)(r4 + 20));
    r9 = (uint32_t)(r4 + 8);
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 20), r8);
    r7 = ld32(base, (uint32_t)(r4 + 24));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3CCC; }
    st32(base, (uint32_t)(r9 + 12), r29);
L_801A3CCC:;
    r8 = ld32(base, (uint32_t)(r4 + 60));
    cr_cmp_s(ctx, 0, (int32_t)r8, 0);
    if ((CR_BIT(ctx, 2))) { goto L_801A3CF0; }
    r7 = ld32(base, (uint32_t)(r4 + 56));
    r7 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 56), r7);
    cr_cmp_u(ctx, 0, r7, r8);
    if ((CR_BIT(ctx, 0))) { goto L_801A3CF0; }
    st32(base, (uint32_t)(r4 + 56), r29);
L_801A3CF0:;
    r7 = ld32(base, (uint32_t)(r4 + 104));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 104), r8);
    r7 = ld32(base, (uint32_t)(r4 + 116));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3D0C; }
    st32(base, (uint32_t)(r4 + 104), r29);
L_801A3D0C:;
    r7 = ld32(base, (uint32_t)(r4 + 108));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 108), r8);
    r7 = ld32(base, (uint32_t)(r4 + 120));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3D28; }
    st32(base, (uint32_t)(r4 + 108), r29);
L_801A3D28:;
    r7 = ld32(base, (uint32_t)(r4 + 112));
    r9 = (uint32_t)(r4 + 8);
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 112), r8);
    r7 = ld32(base, (uint32_t)(r4 + 124));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3D48; }
    st32(base, (uint32_t)(r9 + 104), r29);
L_801A3D48:;
    r7 = ld32(base, (uint32_t)(r4 + 176));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 176), r8);
    r7 = ld32(base, (uint32_t)(r4 + 184));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3D64; }
    st32(base, (uint32_t)(r4 + 176), r29);
L_801A3D64:;
    r7 = ld32(base, (uint32_t)(r4 + 180));
    r8 = (uint32_t)(r7 + 1);
    st32(base, (uint32_t)(r4 + 180), r8);
    r7 = ld32(base, (uint32_t)(r4 + 188));
    cr_cmp_u(ctx, 0, r8, r7);
    if ((CR_BIT(ctx, 0))) { goto L_801A3D80; }
    st32(base, (uint32_t)(r4 + 180), r29);
L_801A3D80:;
    r31 = (uint32_t)(r31 + 1);
    cr_cmp_u(ctx, 0, r31, 0x60u);
    if ((CR_BIT(ctx, 0))) { if (((++ppc_poll_counter) & 0xFF) == 0 && (ctx->msr & 0x8000u)) { { ctx->r[0] = r0; ctx->r[1] = r1; ctx->r[2] = r2; ctx->r[3] = r3; ctx->r[4] = r4; ctx->r[5] = r5; ctx->r[6] = r6; ctx->r[7] = r7; ctx->r[8] = r8; ctx->r[9] = r9; ctx->r[10] = r10; ctx->r[11] = r11; ctx->r[12] = r12; ctx->r[25] = r25; ctx->r[26] = r26; ctx->r[27] = r27; ctx->r[28] = r28; ctx->r[29] = r29; ctx->r[30] = r30; ctx->r[31] = r31; ctx->ps1[0] = p0; ctx->ps1[1] = p1; ctx->ps1[2] = p2; ctx->ps1[3] = p3; ctx->ps1[4] = p4; ctx->ps1[5] = p5; ctx->ps1[6] = p6; ctx->ps1[7] = p7; ctx->ps1[8] = p8; ctx->ps1[9] = p9; ctx->ps1[10] = p10; ctx->ps1[11] = p11; ctx->ps1[12] = p12; ctx->ps1[13] = p13; ctx->ctr = ctr; ctx->lr = lr; ctx->f[0] = f0_0; ctx->f[1] = f1_1; ctx->f[2] = f2_0; ctx->f[3] = f3_2; ctx->f[4] = f4_1; ctx->f[5] = f5_2; ctx->f[6] = f6_1; ctx->f[7] = f7_27; ctx->f[8] = f8_13; ctx->f[9] = f9_7; ctx->f[10] = f10_6; ctx->f[11] = f11_2; ctx->f[12] = f12_1; ctx->f[13] = f13_1; } ppc_poll(ctx, base); { r0 = ctx->r[0]; r1 = ctx->r[1]; r2 = ctx->r[2]; r3 = ctx->r[3]; r4 = ctx->r[4]; r5 = ctx->r[5]; r6 = ctx->r[6]; r7 = ctx->r[7]; r8 = ctx->r[8]; r9 = ctx->r[9]; r10 = ctx->r[10]; r11 = ctx->r[11]; r12 = ctx->r[12]; r25 = ctx->r[25]; r26 = ctx->r[26]; r27 = ctx->r[27]; r28 = ctx->r[28]; r29 = ctx->r[29]; r30 = ctx->r[30]; r31 = ctx->r[31]; p0 = ctx->ps1[0]; p1 = ctx->ps1[1]; p2 = ctx->ps1[2]; p3 = ctx->ps1[3]; p4 = ctx->ps1[4]; p5 = ctx->ps1[5]; p6 = ctx->ps1[6]; p7 = ctx->ps1[7]; p8 = ctx->ps1[8]; p9 = ctx->ps1[9]; p10 = ctx->ps1[10]; p11 = ctx->ps1[11]; p12 = ctx->ps1[12]; p13 = ctx->ps1[13]; ctr = ctx->ctr; lr = ctx->lr; f0_0 = ctx->f[0]; f1_1 = ctx->f[1]; f2_0 = ctx->f[2]; f3_2 = ctx->f[3]; f4_1 = ctx->f[4]; f5_2 = ctx->f[5]; f6_1 = ctx->f[6]; f7_27 = ctx->f[7]; f8_13 = ctx->f[8]; f9_7 = ctx->f[9]; f10_6 = ctx->f[10]; f11_2 = ctx->f[11]; f12_1 = ctx->f[12]; f13_1 = ctx->f[13]; } } goto L_801A3940; }
L_801A3D8C:;
    r11 = (uint32_t)(r1 + 112);
    lr = 0x801A3D94u; { ctx->r[0] = r0; ctx->r[1] = r1; ctx->r[2] = r2; ctx->r[3] = r3; ctx->r[4] = r4; ctx->r[5] = r5; ctx->r[6] = r6; ctx->r[7] = r7; ctx->r[8] = r8; ctx->r[9] = r9; ctx->r[10] = r10; ctx->r[11] = r11; ctx->r[12] = r12; ctx->r[25] = r25; ctx->r[26] = r26; ctx->r[27] = r27; ctx->r[28] = r28; ctx->r[29] = r29; ctx->r[30] = r30; ctx->r[31] = r31; ctx->ps1[0] = p0; ctx->ps1[1] = p1; ctx->ps1[2] = p2; ctx->ps1[3] = p3; ctx->ps1[4] = p4; ctx->ps1[5] = p5; ctx->ps1[6] = p6; ctx->ps1[7] = p7; ctx->ps1[8] = p8; ctx->ps1[9] = p9; ctx->ps1[10] = p10; ctx->ps1[11] = p11; ctx->ps1[12] = p12; ctx->ps1[13] = p13; ctx->ctr = ctr; ctx->lr = lr; ctx->f[0] = f0_0; if (!e_f1_1) ctx->f[1] = f1_1; ctx->f[2] = f2_0; if (!e_f3_2) ctx->f[3] = f3_2; if (!e_f4_1) ctx->f[4] = f4_1; if (!e_f5_2) ctx->f[5] = f5_2; if (!e_f6_1) ctx->f[6] = f6_1; if (!e_f7_27) ctx->f[7] = f7_27; if (!e_f8_13) ctx->f[8] = f8_13; if (!e_f9_7) ctx->f[9] = f9_7; if (!e_f10_6) ctx->f[10] = f10_6; if (!e_f11_2) ctx->f[11] = f11_2; if (!e_f12_1) ctx->f[12] = f12_1; if (!e_f13_1) ctx->f[13] = f13_1; } __restore_gpr_entry_802DCDB8(ctx, base); { r0 = ctx->r[0]; r1 = ctx->r[1]; r2 = ctx->r[2]; r3 = ctx->r[3]; r4 = ctx->r[4]; r5 = ctx->r[5]; r6 = ctx->r[6]; r7 = ctx->r[7]; r8 = ctx->r[8]; r9 = ctx->r[9]; r10 = ctx->r[10]; r11 = ctx->r[11]; r12 = ctx->r[12]; r25 = ctx->r[25]; r26 = ctx->r[26]; r27 = ctx->r[27]; r28 = ctx->r[28]; r29 = ctx->r[29]; r30 = ctx->r[30]; r31 = ctx->r[31]; p0 = ctx->ps1[0]; p1 = ctx->ps1[1]; p2 = ctx->ps1[2]; p3 = ctx->ps1[3]; p4 = ctx->ps1[4]; p5 = ctx->ps1[5]; p6 = ctx->ps1[6]; p7 = ctx->ps1[7]; p8 = ctx->ps1[8]; p9 = ctx->ps1[9]; p10 = ctx->ps1[10]; p11 = ctx->ps1[11]; p12 = ctx->ps1[12]; p13 = ctx->ps1[13]; ctr = ctx->ctr; lr = ctx->lr; f0_0 = ctx->f[0]; if (!e_f1_1) f1_1 = ctx->f[1]; f2_0 = ctx->f[2]; if (!e_f3_2) f3_2 = ctx->f[3]; if (!e_f4_1) f4_1 = ctx->f[4]; if (!e_f5_2) f5_2 = ctx->f[5]; if (!e_f6_1) f6_1 = ctx->f[6]; if (!e_f7_27) f7_27 = ctx->f[7]; if (!e_f8_13) f8_13 = ctx->f[8]; if (!e_f9_7) f9_7 = ctx->f[9]; if (!e_f10_6) f10_6 = ctx->f[10]; if (!e_f11_2) f11_2 = ctx->f[11]; if (!e_f12_1) f12_1 = ctx->f[12]; if (!e_f13_1) f13_1 = ctx->f[13]; }
    r0 = ld32(base, (uint32_t)(r1 + 116));
    lr = r0;
    r1 = (uint32_t)(r1 + 112);
    { ctx->r[0] = r0; ctx->r[1] = r1; ctx->r[2] = r2; ctx->r[3] = r3; ctx->r[4] = r4; ctx->r[5] = r5; ctx->r[6] = r6; ctx->r[7] = r7; ctx->r[8] = r8; ctx->r[9] = r9; ctx->r[10] = r10; ctx->r[11] = r11; ctx->r[12] = r12; ctx->r[25] = r25; ctx->r[26] = r26; ctx->r[27] = r27; ctx->r[28] = r28; ctx->r[29] = r29; ctx->r[30] = r30; ctx->r[31] = r31; ctx->ps1[0] = p0; ctx->ps1[1] = p1; ctx->ps1[2] = p2; ctx->ps1[3] = p3; ctx->ps1[4] = p4; ctx->ps1[5] = p5; ctx->ps1[6] = p6; ctx->ps1[7] = p7; ctx->ps1[8] = p8; ctx->ps1[9] = p9; ctx->ps1[10] = p10; ctx->ps1[11] = p11; ctx->ps1[12] = p12; ctx->ps1[13] = p13; ctx->ctr = ctr; ctx->lr = lr; ctx->f[0] = f0_0; if (!e_f1_1) ctx->f[1] = f1_1; ctx->f[2] = f2_0; if (!e_f3_2) ctx->f[3] = f3_2; if (!e_f4_1) ctx->f[4] = f4_1; if (!e_f5_2) ctx->f[5] = f5_2; if (!e_f6_1) ctx->f[6] = f6_1; if (!e_f7_27) ctx->f[7] = f7_27; if (!e_f8_13) ctx->f[8] = f8_13; if (!e_f9_7) ctx->f[9] = f9_7; if (!e_f10_6) ctx->f[10] = f10_6; if (!e_f11_2) ctx->f[11] = f11_2; if (!e_f12_1) ctx->f[12] = f12_1; if (!e_f13_1) ctx->f[13] = f13_1; } return;
}
