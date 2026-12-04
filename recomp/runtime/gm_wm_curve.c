/* gm_wm_curve.c - a curve through control points, sampled by distance (by use; no name upstream),
 * the world map's unit after dWmSeManager_c (0x80105FD0-0x80106DEC, with the unit's static
 * object): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). Used by the
 * world-map objects of d_basesNP (0x808DD...: the airship / Bowser's castle paths) and the boss
 * module (0x80B6D...). Its functions were partly in gm_wmc_worldmap.c (the transliteration) and
 * moved here.
 *
 * The object (24 bytes, no vtable): + 0 the segments (20 bytes each, num + 1 of them: the sample
 * count, the index, the samples' distances (float [div]), the segment's length, the samples'
 * positions (mVec3_c [div])), + 4 the control points (mVec3_c [num + 2]: the start and end ones
 * extrapolated when the start is zero), + 8 num, + 12 div, + 16 a parameter (the cubic's
 * tension, by use), + 20 the whole length. Each segment is a cubic through four control points
 * (pow for t^2 and t^3), sampled in proportion to its chord; a position at a distance walks the
 * segments, then the samples.
 *
 * Written by converting the recompiled bodies with a script (frames as I2_FN, calls as BL, the
 * float code instruction for instruction) and naming them; the branches were then restructured
 * by a second script (wm-restructure: loops, if / else, guard flags - no PowerPC-branch gotos).
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_unit.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- the curve */
#define CU_SIZE             24
#define CU_SEGS             0
#define CU_POINTS           4
#define CU_NUM              8
#define CU_DIV              12
#define CU_PARAM            16
#define CU_LEN              20
#define SEG_SIZE            20
#define SEG_N               0           /* the samples taken */
#define SEG_INDEX           4
#define SEG_DIST            8           /* float * */
#define SEG_LEN             12
#define SEG_POS             16          /* mVec3_c * */
#define VEC_SIZE            12
#define CU_SEG_DTOR         0x80106190u
#define VEC_CTOR            0x80015E30u /* mVec3_c's constructor / destructor (the arrays') */
#define VEC_DTOR            0x8000FBF0u
#define VEC_ZERO            0x80377DC8u /* mVec3_c::Zero */
#define I2F_HI              0x43300000u
/* ---- constants (.sdata2, r2 - 24184 ..) */
#define F_ZERO              0x8042D208u /* 0.0f */
#define F_MONE              0x8042D20Cu /* -1.0f */
#define D_I2F               0x8042D210u /* (double) the int-to-float magic */
#define D_TWO               0x8042D218u /* 2.0 (pow's exponents) */
#define D_THREE             0x8042D220u /* 3.0 */
#define F_TWO               0x8042D228u /* 2.0f */
#define F_ONE               0x8042D22Cu /* 1.0f */
#define F_THREE             0x8042D230u /* 3.0f */
#define F_EXTRAP            0x8042D234u /* 21.333f (the end points' extrapolation) */
/* the unit's static object */
#define CU_STATIC           0x80321BB0u
#define CU_STATIC_REC       0x80374910u
#define CU_STATIC_P         0x8042A280u /* (r13 - 21504) */
#define CU_STATIC_DTOR      0x80106DD0u
#define OBJ_INIT_12         0x8042CF6Cu
#define OBJ_INIT_G          0x8042CF84u
static const uint32_t cu_static_f[3] = { 0x8042D238u, 0x8042D23Cu, 0x8042D240u };   /* (r2 - 24136 ..) */

#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)  stfs(base, (a), F(n))
#define F(n)        ctx->f[n].d
#define FU(n)       ctx->f[n].u
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))

/* ================================================================== the curve */
/* 0x80105FD0 (by use): the curve(num, div, param) - num + 2 control points (zero), num + 1 segments of div samples each (their distances and positions on the heap) */
static void cu_ctor(GM_CTX) {
    I2_FN(0x80105FD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    R(26) = R(3);
    R(27) = R(5);
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(4));
    gm_set_u32(R(3) + 12, R(5));
    STFS(R(3) + 16, 1);
    if (!CR_BIT(ctx, 2)) {
        R(23) = R(4) + 1;
        R(3) = ((int32_t)R(23) * SEG_SIZE);
        R(3) = R(3) + 16;
        BL(0x80106024u, __nwa__FUl_802B9250);
        R(5) = 0x80100000u;
        R(7) = R(23);
        R(5) = CU_SEG_DTOR;
        R(4) = 0;
        R(6) = SEG_SIZE;
        BL(0x8010603Cu, __construct_new_array_802DC7E0);
        R(4) = gm_u32(R(26) + CU_NUM);
        gm_set_u32(R(26) + CU_SEGS, R(3));
        R(23) = R(4) + 2;
        R(3) = ((int32_t)R(23) * VEC_SIZE);
        R(3) = R(3) + 16;
        BL(0x80106054u, __nwa__FUl_802B9250);
        R(4) = 0x80010000u;
        R(5) = 0x80010000u;
        R(7) = R(23);
        R(6) = VEC_SIZE;
        R(4) = VEC_CTOR;
        R(5) = VEC_DTOR;
        BL(0x80106070u, __construct_new_array_802DC7E0);
        R(4) = 0x80370000u;
        gm_set_u32(R(26) + CU_POINTS, R(3));
        R(3) = VEC_ZERO;
        R(7) = 0;
        R(6) = 0;
        for (;;) {
            R(5) = gm_u32(R(26) + CU_NUM);
            R(0) = R(5) + 2;
            if (CMPS(R(7), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(26) + CU_POINTS);
            R(7) = R(7) + 1;
            LFS(0, VEC_ZERO);
            STFS(R(6) + R(0), 0);
            R(5) = R(0) + R(6);
            R(6) = R(6) + 12;
            LFS(0, R(3) + 4);
            STFS(R(5) + 4, 0);
            LFS(0, R(3) + 8);
            STFS(R(5) + 8, 0);
        }
        { uint32_t a_ = R(5); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        R(28) = 0;
        if (CR_BIT(ctx, 1)) {
            R(3) = ((int32_t)R(27) * VEC_SIZE);
            LFS(31, F_ZERO);
            R(30) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(31) = 0;
            R(29) = R(3) + 16;
            R(23) = 0x80010000u;
            R(24) = 0x80010000u;
            R(25) = 0;
            for (;;) {
                R(3) = gm_u32(R(26) + CU_NUM);
                R(0) = R(3) + 1;
                if (CMPS(R(28), R(0)) >= 0) break;
                GM_LOOP();
                R(0) = gm_u32(R(26) + CU_SEGS);
                R(5) = R(28) + 1;
                R(3) = R(30);
                R(4) = R(0) + R(31);
                gm_set_u32(R(4) + 4, R(5));
                BL(0x80106108u, __nwa__FUl_802B9250);
                R(0) = gm_u32(R(26) + CU_SEGS);
                R(4) = R(0) + R(31);
                gm_set_u32(R(4) + 8, R(3));
                R(3) = R(29);
                R(0) = gm_u32(R(26) + CU_SEGS);
                R(4) = R(0) + R(31);
                STFS(R(4) + 12, 31);
                BL(0x80106128u, __nwa__FUl_802B9250);
                R(7) = R(27);
                R(4) = VEC_CTOR;
                R(5) = VEC_DTOR;
                R(6) = VEC_SIZE;
                BL(0x8010613Cu, __construct_new_array_802DC7E0);
                R(0) = gm_u32(R(26) + CU_SEGS);
                R(28) = R(28) + 1;
                R(4) = R(0) + R(31);
                gm_set_u32(R(4) + 16, R(3));
                R(3) = gm_u32(R(26) + CU_SEGS);
                gm_set_u32(R(3) + R(31), R(25));
                R(31) = R(31) + 20;
            }
        }
    }
    R(3) = R(26);
    R(11) = sp + 48;
    return;
}
/* 0x80106190 (by use): a segment's destructor (deleting): its arrays freed */
static void cu_seg_dtor(GM_CTX) {
    I2_FN(0x80106190u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + SEG_DIST);
        BL(0x801061BCu, hle___dla__FPv);
        R(4) = 0x80010000u;
        R(3) = gm_u32(R(30) + SEG_POS);
        R(4) = VEC_DTOR;
        BL(0x801061CCu, __destroy_new_array_802DCB10);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x801061DCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
    return;
}
/* 0x80106200 (by use): the curve's destructor (deleting): the points, the segments */
static void cu_dtor(GM_CTX) {
    I2_FN(0x80106200u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(31) = R(4);
    R(30) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + CU_POINTS);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80010000u;
            R(4) = VEC_DTOR;
            BL(0x8010623Cu, __destroy_new_array_802DCB10);
        }
        R(3) = gm_u32(R(30) + CU_SEGS);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80100000u;
            R(4) = CU_SEG_DTOR;
            BL(0x80106254u, __destroy_new_array_802DCB10);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80106264u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
    return;
}
/* 0x80106280 (by use): control point i (1-based: + 1 past the start point) */
static void cu_setPoint(GM_CTX) {
    R(0) = R(4) + 1;
    R(3) = gm_u32(R(3) + CU_POINTS);
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    LFS(2, R(5) + 0);
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    { uint32_t ea_ = R(3) + R(0); stfs(base, ea_, F(2)); R(3) = ea_; }
    STFS(R(3) + CU_POINTS, 1);
    STFS(R(3) + CU_NUM, 0);
    return;
}
/* 0x801062B0 (by use): the samples - the end points extrapolated if the start one is zero, the longest chord, then each segment sampled in proportion to its chord: the positions, the distances between them, the segment's and the whole length */
static void cu_calc(GM_CTX) {
    I2_FN(0x801062B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(5) = gm_u32(R(3) + 4);
    R(4) = 0x80370000u;
    LFS(0, VEC_ZERO);
    R(20) = R(3);
    LFS(1, R(5) + 0);
    R(0) = 0;
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = VEC_ZERO;
        LFS(1, R(5) + 4);
        LFS(0, R(3) + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(5) + 8);
            LFS(0, R(3) + 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(20);
        BL(0x80106334u, hle_fn_801068B0);
    }
    R(0) = gm_u32(R(20) + CU_NUM);
    R(22) = 1;
    LFS(29, F_MONE);
    if (CMPS(R(0), 1) > 0) {
        R(21) = 12;
        for (;;) {
            R(0) = gm_u32(R(20) + CU_NUM);
            if (CMPS(R(22), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = R(22) + 1;
            R(4) = gm_u32(R(20) + CU_POINTS);
            R(0) = ((int32_t)R(0) * VEC_SIZE);
            R(3) = sp + 44;
            R(5) = R(4) + R(21);
            LFS(0, R(5) + 8);
            R(4) = R(4) + R(0);
            LFS(2, R(5) + 4);
            LFS(4, R(4) + 8);
            LFS(3, R(4) + 4);
            FS(4, F(4) - F(0));
            LFS(1, R(4) + 0);
            LFS(0, R(5) + 0);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            STFS(sp + 48, 2);
            STFS(sp + 44, 0);
            STFS(sp + 52, 4);
            BL(0x8010639Cu, PSVECMag_801C14C0);
            cr_fcmp(ctx, 0, F(1), F(29));
            if (CR_BIT(ctx, 1)) {
                FU(29) = FU(1);
            }
            R(21) = R(21) + 12;
            R(22) = R(22) + 1;
        }
    }
    R(0) = gm_u32(R(20) + CU_NUM);
    R(23) = 1;
    LFS(30, F_ZERO);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(20) + CU_LEN, 30);
    if (CR_BIT(ctx, 1)) {
        { uint32_t ea_ = (D_I2F); FU(31) = ld64(base, ea_); }
        R(28) = 12;
        R(27) = 20;
        R(30) = I2F_HI;
        R(29) = 0;
        for (;;) {
            R(0) = gm_u32(R(20) + CU_NUM);
            if (CMPS(R(23), R(0)) >= 0) break;
            GM_LOOP();
            R(0) = R(23) + 1;
            R(4) = gm_u32(R(20) + CU_POINTS);
            R(0) = ((int32_t)R(0) * VEC_SIZE);
            R(3) = gm_u32(R(20) + CU_DIV);
            R(5) = R(4) + R(28);
            R(22) = R(3) - 1;
            LFS(0, R(5) + 8);
            R(4) = R(4) + R(0);
            LFS(1, R(4) + 8);
            R(3) = sp + 32;
            LFS(3, R(4) + 4);
            FS(4, F(1) - F(0));
            LFS(2, R(5) + 4);
            LFS(1, R(4) + 0);
            LFS(0, R(5) + 0);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            STFS(sp + 36, 2);
            STFS(sp + 32, 0);
            STFS(sp + 40, 4);
            BL(0x80106440u, PSVECMag_801C14C0);
            FS(0, F(1) / F(29));
            R(3) = R(22) ^ 0x80000000u;
            gm_set_u32(sp + 60, R(3));
            R(21) = 0;
            R(0) = gm_u32(R(20) + CU_SEGS);
            gm_set_u32(sp + 56, R(30));
            { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
            R(3) = R(0) + R(27);
            STFS(R(3) - 8, 30);
            FS(1, F(1) - F(31));
            R(0) = gm_u32(R(20) + CU_SEGS);
            FS(0, F(1) * F(0));
            R(3) = R(0) + R(27);
            gm_set_u32(R(3) - 20, R(29));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 64; st64(base, ea_, FU(0)); }
            R(22) = gm_u32(sp + 68);                    /* (the samples: the float's integer, by the stack) */
            if (CMPS(R(22), 0) >= 0) {
                R(0) = R(23) - 1;
                R(31) = R(22) ^ 0x80000000u;
                R(24) = ((int32_t)R(0) * SEG_SIZE);
                R(26) = 0;
                R(25) = 0;
                for (;;) {
                    if (CMPS(R(21), R(22)) > 0) break;
                    GM_LOOP();
                    R(0) = R(21) ^ 0x80000000u;
                    gm_set_u32(sp + 68, R(0));
                    R(0) = gm_u32(R(20) + CU_SEGS);
                    R(4) = R(20);
                    gm_set_u32(sp + 64, R(30));
                    R(3) = sp + 20;
                    R(5) = R(0) + R(24);
                    { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
                    gm_set_u32(sp + 60, R(31));
                    FS(1, F(0) - F(31));
                    gm_set_u32(sp + 56, R(30));
                    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) - F(31));
                    FS(1, F(1) / F(0));
                    BL(0x801064E0u, hle_fn_80106620);
                    R(0) = gm_u32(R(20) + CU_SEGS);
                    cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
                    LFS(0, sp + 20);
                    R(3) = R(27) + R(0);
                    R(0) = gm_u32(R(3) - 4);
                    STFS(R(26) + R(0), 0);
                    R(3) = R(0) + R(26);
                    LFS(0, sp + 24);
                    STFS(R(3) + 4, 0);
                    LFS(0, sp + 28);
                    STFS(R(3) + 8, 0);
                    if (CR_BIT(ctx, 1)) {
                        R(4) = gm_u32(R(20) + CU_SEGS);
                        R(0) = R(21) - 1;
                        R(0) = ((int32_t)R(0) * VEC_SIZE);
                        R(3) = sp + 8;
                        R(4) = R(27) + R(4);
                        R(4) = gm_u32(R(4) - 4);
                        R(5) = R(4) + R(0);
                        R(4) = R(4) + R(26);
                        LFS(1, R(4) + 8);
                        LFS(0, R(5) + 8);
                        LFS(3, R(4) + 4);
                        FS(4, F(1) - F(0));
                        LFS(2, R(5) + 4);
                        LFS(1, R(4) + 0);
                        LFS(0, R(5) + 0);
                        FS(2, F(3) - F(2));
                        FS(0, F(1) - F(0));
                        STFS(sp + 12, 2);
                        STFS(sp + 8, 0);
                        STFS(sp + 16, 4);
                        BL(0x80106564u, PSVECMag_801C14C0);
                        R(0) = gm_u32(R(20) + CU_SEGS);
                        R(3) = R(27) + R(0);
                        R(0) = gm_u32(R(3) - 12);
                        R(3) = R(0) + R(25);
                        STFS(R(3) - 4, 1);
                        R(0) = gm_u32(R(20) + CU_SEGS);
                        R(4) = R(27) + R(0);
                        R(0) = gm_u32(R(4) - 12);
                        LFS(1, R(4) - 8);
                        R(3) = R(0) + R(25);
                        LFS(0, R(3) - 4);
                        FS(0, F(1) + F(0));
                        STFS(R(4) - 8, 0);
                    }
                    R(0) = gm_u32(R(20) + CU_SEGS);
                    R(26) = R(26) + 12;
                    R(25) = R(25) + 4;
                    R(21) = R(21) + 1;
                    R(4) = R(27) + R(0);
                    R(3) = gm_u32(R(4) - 20);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(4) - 20, R(0));
                }
            }
            R(0) = gm_u32(R(20) + CU_SEGS);
            R(28) = R(28) + 12;
            LFS(1, R(20) + CU_LEN);
            R(23) = R(23) + 1;
            R(3) = R(0) + R(27);
            R(27) = R(27) + 20;
            LFS(0, R(3) - 8);
            FS(0, F(1) + F(0));
            STFS(R(20) + CU_LEN, 0);
        }
    }
    R(11) = sp + 128;
    return;
}
/* 0x80106620 (by use): the position at t in a segment (a cubic through its four control points; pow for t^2, t^3), into r3 */
static void cu_getPos(GM_CTX) {
    I2_FN(0x80106620u);
    gptr sp = gm_frame_sp;
    R(6) = gm_u32(R(5) + SEG_INDEX);
    R(5) = R(6) - 1;
    R(0) = R(6) + 2;
    R(5) = ((int32_t)R(5) * VEC_SIZE);
    { uint32_t ea_ = (D_TWO); FU(2) = ld64(base, ea_); }
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    FU(30) = FU(1);
    R(31) = R(4);
    R(30) = R(3);
    R(3) = R(6) + 1;
    R(7) = gm_u32(R(4) + CU_POINTS);
    R(3) = ((int32_t)R(3) * VEC_SIZE);
    { uint32_t ea_ = R(5) + R(7); F(4) = ctx->ps1[4] = ldfs(base, ea_); R(5) = ea_; }
    { uint32_t ea_ = R(3) + R(7); F(7) = ctx->ps1[7] = ldfs(base, ea_); R(3) = ea_; }
    R(4) = ((int32_t)R(6) * VEC_SIZE);
    { uint32_t ea_ = R(4) + R(7); F(10) = ctx->ps1[10] = ldfs(base, ea_); R(4) = ea_; }
    LFS(3, R(5) + SEG_INDEX);
    LFS(0, R(5) + SEG_DIST);
    LFS(6, R(3) + 4);
    LFS(5, R(3) + 8);
    R(3) = R(7) + R(0);
    STFS(sp + 80, 4);
    LFS(9, R(4) + CU_POINTS);
    LFS(8, R(4) + CU_NUM);
    STFS(sp + 84, 3);
    LFS(4, R(7) + R(0));
    STFS(sp + 88, 0);
    LFS(3, R(3) + 4);
    LFS(0, R(3) + 8);
    STFS(sp + 92, 10);
    STFS(sp + 96, 9);
    STFS(sp + 100, 8);
    STFS(sp + 104, 7);
    STFS(sp + 108, 6);
    STFS(sp + 112, 5);
    STFS(sp + 116, 4);
    STFS(sp + 120, 3);
    STFS(sp + 124, 0);
    BL(0x80106708u, fn_802E861C);
    F(31) = frsp(F(1));
    { uint32_t ea_ = (D_THREE); FU(2) = ld64(base, ea_); }
    FU(1) = FU(30);
    BL(0x80106718u, fn_802E861C);
    F(13) = frsp(F(1));
    LFS(5, F_TWO);
    LFS(12, R(31) + CU_PARAM);
    LFS(2, F_THREE);
    FS(3, F(5) * F(31));
    FU(6) = FU(13) ^ 0x8000000000000000ull;
    FS(0, F(5) * F(12));
    LFS(10, F_ONE);
    FS(7, F(5) - F(12));
    LFS(4, sp + 88);
    FS(8, F(6) + F(3));
    FS(1, F(12) - F(2));
    FS(0, F(2) - F(0));
    LFS(3, sp + 84);
    FS(9, F(8) - F(30));
    LFS(6, sp + 80);
    FS(8, F(7) * F(13));
    FS(7, F(1) * F(31));
    FS(25, F(12) * F(9));
    LFS(2, sp + 100);
    FS(5, F(12) - F(5));
    LFS(1, sp + 96);
    FS(11, F(8) + F(7));
    FS(7, F(13) - F(31));
    FS(8, F(0) * F(31));
    LFS(0, sp + 92);
    FS(26, F(10) + F(11));
    FS(9, F(5) * F(13));
    LFS(5, sp + 112);
    FS(10, F(4) * F(25));
    FS(11, F(3) * F(25));
    LFS(4, sp + 108);
    FS(31, F(1) * F(26));
    FS(6, F(6) * F(25));
    LFS(1, sp + 120);
    FS(29, F(0) * F(26));
    FS(13, F(2) * F(26));
    LFS(2, sp + 124);
    FS(25, F(12) * F(7));
    FS(27, F(6) + F(29));
    STFS(sp + 68, 6);
    FS(7, F(10) + F(13));
    FS(6, F(1) * F(25));
    LFS(0, sp + 116);
    FS(26, F(2) * F(25));
    FS(25, F(0) * F(25));
    LFS(3, sp + 104);
    FS(28, F(11) + F(31));
    FS(1, F(12) * F(30));
    STFS(sp + 52, 7);
    FS(0, F(9) + F(8));
    STFS(sp + 72, 11);
    FS(2, F(1) + F(0));
    STFS(sp + 76, 10);
    STFS(sp + 56, 29);
    FS(1, F(4) * F(2));
    FS(0, F(5) * F(2));
    STFS(sp + 60, 31);
    FS(2, F(3) * F(2));
    FS(4, F(28) + F(1));
    STFS(sp + 64, 13);
    FS(3, F(7) + F(0));
    FS(5, F(27) + F(2));
    STFS(sp + 44, 27);
    FS(9, F(4) + F(6));
    FS(8, F(3) + F(26));
    STFS(sp + 48, 28);
    FS(7, F(5) + F(25));
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    STFS(sp + 20, 5);
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 8, 25);
    STFS(sp + 12, 6);
    STFS(sp + 16, 26);
    STFS(R(30) + 0, 7);
    STFS(R(30) + 4, 9);
    STFS(R(30) + 8, 8);
    return;
}
/* 0x801068B0 (by use): the start and end points extrapolated from the first / last three */
static void cu_extrapolate(GM_CTX) {
    I2_FN(0x801068B0u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + CU_POINTS);
    R(30) = R(3);
    LFS(4, F_TWO);
    R(4) = sp + 92;
    LFS(1, R(5) + 12);
    LFS(0, R(5) + 24);
    LFS(2, R(5) + 16);
    FS(6, F(1) + F(0));
    LFS(1, R(5) + 28);
    LFS(0, R(5) + 36);
    FS(5, F(2) + F(1));
    LFS(1, R(5) + 40);
    FS(8, F(6) - F(0));
    LFS(3, R(5) + 20);
    FS(7, F(5) - F(1));
    LFS(2, R(5) + 32);
    LFS(0, R(5) + 44);
    FS(2, F(3) + F(2));
    STFS(sp + 80, 6);
    LFS(1, F_EXTRAP);
    STFS(R(5) + 0, 8);
    FS(6, F(2) - F(0));
    STFS(R(5) + 4, 7);
    STFS(R(5) + 8, 6);
    R(5) = gm_u32(R(3) + CU_NUM);
    R(7) = gm_u32(R(3) + CU_POINTS);
    R(3) = sp + 120;
    R(6) = R(5) - 1;
    STFS(sp + 88, 2);
    R(0) = R(6) + 1;
    R(31) = ((int32_t)R(0) * VEC_SIZE);
    STFS(sp + 84, 5);
    R(0) = R(6) - 1;
    STFS(sp + 68, 8);
    R(5) = R(7) + R(31);
    LFS(0, R(7) + R(31));
    R(6) = ((int32_t)R(6) * VEC_SIZE);
    LFS(3, R(5) + 8);
    LFS(2, R(5) + 4);
    FS(9, F(0) * F(4));
    FS(5, F(3) * F(4));
    STFS(sp + 76, 6);
    R(6) = R(7) + R(6);
    FS(8, F(2) * F(4));
    LFS(3, R(6) + 8);
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    LFS(2, R(6) + 4);
    LFS(0, R(6) + 0);
    FS(10, F(5) - F(3));
    FS(11, F(8) - F(2));
    R(7) = R(7) + R(0);
    FS(12, F(9) - F(0));
    STFS(sp + 112, 10);
    STFS(sp + 104, 12);
    STFS(sp + 108, 11);
    LFS(2, R(5) + 8);
    LFS(4, R(6) + 8);
    LFS(0, R(7) + 8);
    FS(13, F(2) - F(4));
    LFS(3, R(5) + 4);
    FS(29, F(0) - F(4));
    LFS(2, R(6) + 4);
    LFS(0, R(7) + 4);
    FS(31, F(3) - F(2));
    FS(28, F(0) - F(2));
    LFS(4, R(5) + 0);
    LFS(3, R(6) + 0);
    LFS(0, R(7) + 0);
    FS(2, F(31) * F(29));
    FS(30, F(4) - F(3));
    FS(27, F(0) - F(3));
    STFS(sp + 72, 7);
    FS(0, F(13) * F(28));
    FS(4, F(30) * F(28));
    STFS(sp + 56, 9);
    FS(3, F(31) * F(27));
    FS(6, F(2) - F(0));
    STFS(sp + 60, 8);
    FS(2, F(13) * F(27));
    FS(0, F(30) * F(29));
    STFS(sp + 64, 5);
    FS(3, F(4) - F(3));
    STFS(sp + 44, 12);
    FS(0, F(2) - F(0));
    STFS(sp + 48, 11);
    STFS(sp + 52, 10);
    STFS(sp + 32, 30);
    STFS(sp + 36, 31);
    STFS(sp + 40, 13);
    STFS(sp + 20, 27);
    STFS(sp + 24, 28);
    STFS(sp + 28, 29);
    STFS(sp + 92, 6);
    STFS(sp + 96, 0);
    STFS(sp + 100, 3);
    BL(0x80106A6Cu, hle_fn_80238270);
    R(4) = sp + 104;
    R(3) = sp + 120;
    R(5) = R(4);
    BL(0x80106A7Cu, PSMTXMultVec_801C1160);
    R(5) = gm_u32(R(30) + CU_POINTS);
    R(3) = gm_u32(R(30) + CU_NUM);
    LFS(1, sp + 104);
    R(4) = R(5) + R(31);
    R(0) = R(3) + 1;
    LFS(0, R(5) + R(31));
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    LFS(3, sp + 112);
    FS(4, F(1) + F(0));
    LFS(2, R(4) + 8);
    LFS(1, sp + 108);
    LFS(0, R(4) + 4);
    FS(2, F(3) + F(2));
    R(3) = R(5) + R(0);
    FS(0, F(1) + F(0));
    STFS(R(5) + R(0), 4);
    STFS(R(3) + CU_POINTS, 0);
    STFS(R(3) + CU_NUM, 2);
    STFS(sp + 8, 4);
    STFS(sp + 12, 0);
    STFS(sp + 16, 2);
    return;
}
/* 0x80106B10 (by use): control point i, into r3 */
static void cu_getPoint(GM_CTX) {
    R(0) = R(5) + 1;
    R(4) = gm_u32(R(4) + CU_POINTS);
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    R(4) = R(4) + R(0);
    LFS(0, R(4) + CU_NUM);
    LFS(1, R(4) + CU_POINTS);
    LFS(2, R(4) + CU_SEGS);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
    return;
}
/* 0x80106B40 (by use): the position at a distance along the curve (the segment, then the samples), into r3 */
static void cu_getPosAtDist(GM_CTX) {
    I2_FN(0x80106B40u);
    gptr sp = gm_frame_sp;
    R(8) = 0;
    R(5) = 0;
    R(7) = gm_u32(R(4) + CU_NUM);
    ctx->ctr = R(7);
    if (CMPS(R(7), 0) > 0) {
        for (;;) {
            R(9) = gm_u32(R(4) + CU_SEGS);
            R(6) = R(9) + R(5);
            LFS(0, R(6) + 12);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                FS(1, F(1) - F(0));
            } else {
                R(8) = ((int32_t)R(8) * SEG_SIZE);
                R(10) = 0;
                R(11) = 0;
                R(7) = 0;
                R(5) = gm_u32(R(9) + R(8));
                R(6) = R(9) + R(8);
                { uint32_t a_ = R(5); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                ctx->ctr = R(0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        R(5) = gm_u32(R(6) + 8);
                        LFS(0, R(5) + R(7));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            FS(1, F(1) - F(0));
                        } else {
                            R(10) = R(11);
                            break;
                        }
                        R(7) = R(7) + 4;
                        R(11) = R(11) + 1;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
                R(5) = R(9) + R(8);
                R(7) = I2F_HI;
                R(9) = gm_u32(R(5) + 8);
                R(0) = rotl32(R(10), 2) & 0xFFFFFFFCu;
                R(8) = R(10) ^ 0x80000000u;
                R(6) = gm_u32(R(5) + 0);
                LFS(0, R(9) + R(0));
                R(0) = R(6) - 1;
                gm_set_u32(sp + 12, R(8));
                FS(1, F(1) / F(0));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 8, R(7));
                { uint32_t ea_ = (D_I2F); FU(3) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                gm_set_u32(sp + 20, R(0));
                FS(2, F(0) - F(3));
                gm_set_u32(sp + 16, R(7));
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(2) + F(1));
                FS(0, F(0) - F(3));
                FS(1, F(1) / F(0));
                BL(0x80106C2Cu, hle_fn_80106620);
                return;
            }
            R(5) = R(5) + 20;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(0) = R(7) - 1;
    R(5) = gm_u32(R(4) + CU_SEGS);
    R(0) = ((int32_t)R(0) * SEG_SIZE);
    LFS(1, F_ONE);
    R(5) = R(5) + R(0);
    BL(0x80106C54u, hle_fn_80106620);
    return;
}
/* 0x80106C70 (by use): the distance along the curve to the control point equal to v, -1 if none */
static void cu_getDistToPoint(GM_CTX) {
    R(8) = gm_u32(R(3) + CU_NUM);
    R(9) = 1;
    LFS(1, F_ZERO);
    R(6) = VEC_SIZE;
    R(5) = R(8) + 2;
    R(7) = 20;
    R(0) = R(5) - 1;
    ctx->ctr = R(0);
    if (CMPS(R(5), 1) > 0) {
        for (;;) {
            R(5) = gm_u32(R(3) + CU_POINTS);
            R(0) = 0;
            LFS(0, R(4) + 0);
            { uint32_t ea_ = R(5) + R(6); F(2) = ctx->ps1[2] = ldfs(base, ea_); R(5) = ea_; }
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(2, R(5) + 4);
                LFS(0, R(4) + 4);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(5) + 8);
                    LFS(0, R(4) + 8);
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                    }
                }
            }
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(3) + CU_SEGS);
                R(6) = R(6) + 12;
                R(9) = R(9) + 1;
                R(5) = R(0) + R(7);
                R(7) = R(7) + 20;
                LFS(0, R(5) - 8);
                FS(1, F(1) + F(0));
                ctx->ctr--;
                if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
            }
            break;
        }
    }
    R(0) = R(8) + 1;
    if (CMPS(R(9), R(0)) != 0) return;
    LFS(1, F_MONE);
    return;
}
/* 0x80106D10 (by use): the start point (+ 0) */
static void cu_setStart(GM_CTX) {
    R(3) = gm_u32(R(3) + CU_POINTS);
    LFS(0, R(4) + 0);
    STFS(R(3) + CU_SEGS, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + CU_POINTS, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + CU_NUM, 0);
    return;
}
/* 0x80106D30 (by use): the end point (num + 1) */
static void cu_setEnd(GM_CTX) {
    R(5) = gm_u32(R(3) + CU_NUM);
    R(3) = gm_u32(R(3) + CU_POINTS);
    R(0) = R(5) + 1;
    LFS(2, R(4) + 0);
    R(0) = ((int32_t)R(0) * VEC_SIZE);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    { uint32_t ea_ = R(3) + R(0); stfs(base, ea_, F(2)); R(3) = ea_; }
    STFS(R(3) + CU_POINTS, 1);
    STFS(R(3) + CU_NUM, 0);
    return;
}
/* 0x80106D60: the unit's static object */
static void cu_sinit(GM_CTX) {
    I2_FN(0x80106D60u);
    wmu_sinit(ctx, base, gm_frame_sp, CU_STATIC, gm_u32(OBJ_INIT_12), cu_static_f, CU_STATIC_DTOR,
              CU_STATIC_REC, 0x80106DB8u, gm_u32(OBJ_INIT_G), CU_STATIC_P);
}

/* ================================================================== hle entry points
   Verified memory: the curve, its points and segments (and the samples' arrays).
   Left out of RT_GM_VERIFY: the constructor and the destructors (they allocate / free), the
   static init / destroy. */
#define A(i) GM_ARG(i)
static void cu_selftest(GM_CTX);
GM_HLE_INT (fn_80105FD0, 0, 0)          { cu_ctor(GM_PASS); }
GM_HLE_INT (fn_80106190, 0, 0)          { cu_seg_dtor(GM_PASS); }
GM_HLE_INT (fn_80106200, 0, 0)          { cu_dtor(GM_PASS); }
GM_HLE_VOID(fn_80106280, gm_u32(A(0) + CU_POINTS), 0x400) { cu_setPoint(GM_PASS); }
GM_HLE_VOID(fn_801062B0, A(0), CU_SIZE, gm_u32(A(0) + CU_POINTS), 0x400, gm_u32(A(0) + CU_SEGS), 0x400) { cu_calc(GM_PASS); }
GM_HLE_VOID(fn_80106620, A(0), VEC_SIZE) { cu_getPos(GM_PASS); }
GM_HLE_VOID(fn_801068B0, gm_u32(A(0) + CU_POINTS), 0x400) { cu_extrapolate(GM_PASS); }
GM_HLE_VOID(fn_80106B10, A(0), VEC_SIZE) { cu_getPoint(GM_PASS); }
GM_HLE_VOID(fn_80106B40, A(0), VEC_SIZE) { cu_getPosAtDist(GM_PASS); }
GM_HLE_VOID(fn_80106C70, 0, 0)          { cu_getDistToPoint(GM_PASS); }
GM_HLE_VOID(fn_80106D10, gm_u32(A(0) + CU_POINTS), VEC_SIZE) { cu_setStart(GM_PASS); }
GM_HLE_VOID(fn_80106D30, gm_u32(A(0) + CU_POINTS), 0x400) { cu_setEnd(GM_PASS); }
GM_HLE_VOID(fn_80106D60, 0, 0)          { cu_selftest(GM_PASS); cu_sinit(GM_PASS); }   /* (RT_GM_SELFTEST=wmcurve) */
GM_HLE_VOID(fn_80106DD0, 0, 0)          { wmu_destroy(ctx, base, CU_STATIC); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmcurve)
   A scratch curve (4 points + the ends, 5 segments of 6 samples, their arrays in the scratch):
   the points' setters / getter, the extrapolation, calc (the samples), the position in a segment
   and at a distance, the distance to a point - random points, distances and t. */
#define CU_SCRATCH          0x80380000u
#define CU_S_NUM            4
#define CU_S_DIV            6
#define CU_S_POINTS         (CU_SCRATCH + 0x40)
#define CU_S_SEGS           (CU_S_POINTS + VEC_SIZE * (CU_S_NUM + 2))
#define CU_SCRATCH_ARR      (CU_S_SEGS + SEG_SIZE * (CU_S_NUM + 1))
#define CU_ARR_LEN          ((CU_S_NUM + 1) * CU_S_DIV * (4 + VEC_SIZE))
#define CU_S_VEC            (CU_SCRATCH_ARR + CU_ARR_LEN)
#define CU_SCRATCH_LEN      (CU_S_VEC + 0x20 - CU_SCRATCH)
static const gm_test_t cu_tests[] = {
    GM_TEST(fn_80106280, 0, "pV"), GM_TEST(fn_80106D10, 0, "V"), GM_TEST(fn_80106D30, 0, "V"),
    GM_TEST(fn_80106B10, 0, "!OCp"), GM_TEST(fn_801068B0, 0, ""), GM_TEST(fn_801062B0, 0, ""),
    GM_TEST(fn_80106620, 0, "!OCs"), GM_TEST(fn_80106B40, 0, "!OC"), GM_TEST(fn_80106C70, 0, "V"),
};
static float cu_rf(void) { return (float)((int32_t)(gm_rand() % 4001) - 2000) / 16.0f; }
static void cu_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < CU_SCRATCH_LEN; a += 4) gm_set_f32(CU_SCRATCH + a, cu_rf());
    gm_set_u32(CU_SCRATCH + CU_SEGS, CU_S_SEGS); gm_set_u32(CU_SCRATCH + CU_POINTS, CU_S_POINTS);
    gm_set_u32(CU_SCRATCH + CU_NUM, CU_S_NUM); gm_set_u32(CU_SCRATCH + CU_DIV, CU_S_DIV);
    gm_set_f32(CU_SCRATCH + CU_PARAM, (float)(gm_rand() % 9) / 8.0f);
    if (round % 3 == 0) for (uint32_t k = 0; k < 3; k++) gm_set_f32(CU_S_POINTS + 4 * k, 0.0f);   /* (the extrapolated start) */
    for (uint32_t s = 0; s <= CU_S_NUM; s++) {
        const gptr g = CU_S_SEGS + SEG_SIZE * s;
        gm_set_u32(g + SEG_N, 2 + gm_rand() % (CU_S_DIV - 1));   /* (at least two samples: t divides by n - 1) */ gm_set_u32(g + SEG_INDEX, s + 1);
        gm_set_u32(g + SEG_DIST, CU_SCRATCH_ARR + 4 * CU_S_DIV * s);
        gm_set_f32(g + SEG_LEN, (float)(1 + gm_rand() % 200));
        gm_set_u32(g + SEG_POS, CU_SCRATCH_ARR + (CU_S_NUM + 1) * CU_S_DIV * 4 + VEC_SIZE * CU_S_DIV * s);
        for (uint32_t i = 0; i < CU_S_DIV; i++) gm_set_f32(CU_SCRATCH_ARR + 4 * CU_S_DIV * s + 4 * i, (float)(1 + gm_rand() % 50));
    }
    if (gm_rand() % 2)                          /* (getDistToPoint: v one of the points) */
        for (uint32_t k = 0; k < 3; k++) gm_set_u32(CU_S_VEC + 4 * k, gm_u32(CU_S_POINTS + VEC_SIZE * (1 + gm_rand() % CU_S_NUM) + 4 * k));
    F(1) = ctx->ps1[1] = (float)(gm_rand() % 1001) / 1000.0f;   /* (t in [0, 1]; a distance up to 1) */
}
static uint32_t cu_arg(char k) {
    if (k == 'p') return gm_rand() % CU_S_NUM;
    if (k == 'V') return CU_S_VEC;
    if (k == 'O') return CU_S_VEC + VEC_SIZE;
    if (k == 'C') return CU_SCRATCH;
    if (k == 's') return CU_S_SEGS + SEG_SIZE * (gm_rand() % (CU_S_NUM - 1));   /* (its four points within the array) */
    return 0xDEADBEEFu;
}
static void cu_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmcurve")) return;
    const gptr r[] = { CU_SCRATCH, CU_SCRATCH_LEN };
    const gm_selftest_t t = { "wmcurve", cu_tests, (int)(sizeof cu_tests / sizeof *cu_tests), 300, r, 1, cu_randomize, cu_arg };
    gm_selftest(GM_PASS, &t);
}
