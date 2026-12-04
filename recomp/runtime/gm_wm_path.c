/* gm_wm_path.c - dWmPath_c (d_wm_path.cpp, 0x800FDA50-0x800FDB2C) and the unit after it
 * (0x800FDB30-0x800FE01C, by use: the world-map actors' demo steps): the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-dol-actors.md). The functions were in
 * gm_wmc_worldmap.c (the transliteration) or recompiled only, and moved here.
 *
 * dWmPath_c (404 bytes): the vtable, 32 points (mVec3_c) from + 4, a / b / c at + 392.
 * The actors' helpers work on a world-map actor (dWmDemoActor_c, the vtable at + 96): its position
 * (+ 172), the effects (+ 428, two), a demo (step + 440, + 444, a timer + 448, an animation + 452)
 * and a sound (+ 456). Names from NSMBW-Decomp where they exist, otherwise "(by use)".
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WM_WORLD_NO         0x8042A24Du /* dScWMap_c::m_WorldNo (r13 - 21555) */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance (r13 - 21748) */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance (r13 - 21728) */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance (r13 - 21508) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance (r13 - 21524) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (r13 - 22276) */
#define REMOCON_P           0x8042A028u /* dRemoconMng_c::m_instance (r13 - 22104) */
#define STAGE_P             0x8042A1C8u /* dScStage_c::m_instance (r13 - 21688) */
#define PA_SIZE             404
#define PA_VTABLE           0x8031C1E0u
#define PA_POINTS           4           /* mVec3_c [32] */
#define AC_POS              172         /* mVec3_c (a dWmDemoActor_c's) */
#define AC_EFFECT           428         /* s32 [2]: the effect handles (-1 none) */
#define AC_DEMO_STEP        440
#define AC_DEMO_TIMER       448
#define AC_DEMO_ANM         452
#define AC_SOUND            456         /* s32: the sound handle (-1 none) */
#define AC_SIZE             464         /* (what the helpers touch) */
/* the unit's static object */
#define PA_STATIC           0x8031C1F0u
#define PA_STATIC_REC       0x80373D20u
#define PA_STATIC_P         0x8042A170u /* (r13 - 21776) */
#define PA_STATIC_DTOR      0x800FE010u
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
static const uint32_t pa_static_f[3] = { 0x8042D048u, 0x8042D04Cu, 0x8042D050u };   /* (r2 - 24632 ..) */
/* the constants (r2), addresses and fields the bodies use */
#define AC_DEMO_444         444         /* (by use) */
#define AC_POS_Y            176
#define AC_POS_Z            180
#define AC_VT               96          /* the actor's vtable */
#define F_2160              0x8042D048u /* 2160f (r2 - 24632) */
#define F_M30               0x8042D04Cu /* -30f (r2 - 24628) */
#define F_M478              0x8042D050u /* -478f (r2 - 24624) */
#define INFO_COURSE_KIND    84          /* (dInfo_c, by use) */
#define MVEC_CTOR           0x80015E30u /* mVec3_c::mVec3_c */
#define MVEC_DTOR           0x8000FBF0u /* mVec3_c's destructor (by use) */
#define PA_A                392
#define PA_B                396
#define PA_C                400
#define VT_IS_ANM_END       116         /* (by use: the animation done) */
#define VT_SET_ANM          112         /* (the actor's vtable, by use: set an animation) */
#define VT_SET_LOOP         128         /* (by use) */

/* 0x800FDA50: dWmPath_c::dWmPath_c: the vtable, the 32 points constructed (mVec3_c), a = b = c = 0 */
static void pa_ctor(GM_CTX) {
    I2_FN(0x800FDA50u);
    R(6) = PA_VTABLE;
    R(4) = MVEC_CTOR;
    NV_R(31, R(3));
    R(5) = MVEC_DTOR;
    R(7) = 32;
    gm_set_u32(R(3) + 0, R(6));
    R(6) = 12;
    R(3) = R(3) + 4;
    BL(0x800FDA90u, __construct_array_802DC9A0);
    R(0) = 0;
    gm_set_u32(R(31) + PA_A, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + PA_B, R(0));
    gm_set_u32(R(31) + PA_C, R(0));
}

/* 0x800FDAC0: dWmPath_c::~dWmPath_c(this, flags): the points destroyed, deleted if flags > 0 */
static void pa_dtor(GM_CTX) {
    I2_FN(0x800FDAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 12;
        R(4) = MVEC_DTOR;
        R(6) = 32;
        R(3) = R(3) + 4;
        BL(0x800FDAFCu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800FDB0Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x800FDB30: ac_reached(this, target, dir): whether the actor's position (+ 172) is at or past the target in the direction (0, 1: y; 2, 3: z; 4, 5: x), snapped to it (but y) */
static void ac_reached(GM_CTX) {
    if (CMPS(R(5), 3) != 0) {
        if (CMPS(R(5), 2) == 0) {
            LFS(1, R(3) + AC_POS_Z);
            LFS(0, R(4) + 8);
            if (!wm_fge(GM_PASS, 1, 0)) {
                R(3) = 0;
                return;
            }
            STFS(R(3) + AC_POS_Z, 0);
            R(3) = 1;
            return;
        }
        if (CMPS(R(5), 4) == 0) {
            LFS(1, R(3) + AC_POS);
            LFS(0, R(4) + 0);
            if (!wm_fle(GM_PASS, 1, 0)) {
                R(3) = 0;
                return;
            }
            STFS(R(3) + AC_POS, 0);
            R(3) = 1;
            return;
        }
        if (CMPS(R(5), 5) == 0) {
            LFS(1, R(3) + AC_POS);
            LFS(0, R(4) + 0);
            if (!wm_fge(GM_PASS, 1, 0)) {
                R(3) = 0;
                return;
            }
            STFS(R(3) + AC_POS, 0);
            R(3) = 1;
            return;
        }
        if (CMPS(R(5), 0) == 0) {
            LFS(1, R(3) + AC_POS_Y);
            LFS(0, R(4) + 4);
            if (!wm_fge(GM_PASS, 1, 0)) {
                R(3) = 0;
                return;
            }
            R(3) = 1;
            return;
        }
        if (CMPS(R(5), 1) == 0) {
            LFS(1, R(3) + AC_POS_Y);
            LFS(0, R(4) + 4);
            if (wm_fle(GM_PASS, 1, 0)) {
                R(3) = 1;
                return;
            }
            R(3) = 0;
            return;
        }
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(4) + 8);
    if (!wm_fle(GM_PASS, 1, 0)) {
        R(3) = 0;
        return;
    }
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = 1;
}

/* 0x800FDC30: ac_arrive(this, start, target, how): how 0 dWmDemoActor_c::checkArriveTargetXYZ, 1 ..XZ, otherwise 0 */
static void ac_arrive(GM_CTX) {
    if (CMPS(R(6), 0) == 0) { hle_fn_800FDC60(ctx, base); return; }
    if (CMPS(R(6), 1) == 0) { hle_fn_800FDC70(ctx, base); return; }
    R(3) = 0;
}

/* 0x800FDC60: checkArriveTargetXYZ, as a tail call */
static void ac_arriveXYZ(GM_CTX) {
    hle_fn_800F6500(ctx, base); return;
}

/* 0x800FDC70: checkArriveTargetXZ, as a tail call */
static void ac_arriveXZ(GM_CTX) {
    hle_fn_800F65C0(ctx, base); return;
}

/* 0x800FDC80: the actor's two effects (+ 428) ended (dWmEffectManager_c::endEffect), the handles -1 */
static void ac_endEffects(GM_CTX) {
    I2_FN(0x800FDC80u);
    NV_R(31, -1);
    NV_R(30, R(3));
    NV_R(29, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + AC_EFFECT);
        if (CMPS(R(4), 0) >= 0) {
            R(3) = gm_u32(EF_MGR_P);
            BL(0x800FDCB8u, hle_endEffect__18dWmEffectManager_cFi);
            gm_set_u32(R(30) + AC_EFFECT, R(31));
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800FDCF0: the actor's sound (+ 456) ended (dWmSeManager_c::endSound), the handle -1 */
static void ac_endSound(GM_CTX) {
    I2_FN(0x800FDCF0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + AC_SOUND);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = gm_u32(SE_P);
        BL(0x800FDD18u, hle_endSound__14dWmSeManager_cFi);
        R(0) = -1;
        gm_set_u32(R(31) + AC_SOUND, R(0));
    }
}

/* 0x800FDD40: ac_startDemo(this, arg): the demo at step 0 (+ 440), + 444 = 2, + 452 = arg */
static void ac_startDemo(GM_CTX) {
    R(5) = 0;
    R(0) = 2;
    gm_set_u32(R(3) + AC_DEMO_STEP, R(5));
    gm_set_u32(R(3) + AC_DEMO_444, R(0));
    gm_set_u32(R(3) + AC_DEMO_ANM, R(4));
}

/* 0x800FDD60: one frame of the demo: the steps 0 -> 1 (the animation + 452) -> 2 (when done: animation 5) -> 4 / 6 -> 7 (a 30-frame wait) -> 8 (done: 1) */
static void ac_demo(GM_CTX) {
    I2_FN(0x800FDD60u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + AC_DEMO_STEP);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(3) + AC_VT);
            R(5) = 0;
            R(4) = gm_u32(R(3) + AC_DEMO_ANM);
            R(12) = gm_u32(R(12) + VT_SET_ANM);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 2;
            gm_set_u32(R(30) + AC_DEMO_STEP, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(12) = gm_u32(R(3) + AC_VT);
            R(12) = gm_u32(R(12) + VT_IS_ANM_END);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDDFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(12) = gm_u32(R(30) + AC_VT);
            R(3) = R(30);
            R(4) = 5;
            R(5) = 1;
            R(12) = gm_u32(R(12) + VT_SET_ANM);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDE20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 4;
            gm_set_u32(R(30) + AC_DEMO_STEP, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(12) = gm_u32(R(3) + AC_VT);
            R(12) = gm_u32(R(12) + VT_IS_ANM_END);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDE3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(12) = gm_u32(R(30) + AC_VT);
            R(3) = R(30);
            R(4) = 1;
            R(12) = gm_u32(R(12) + VT_SET_LOOP);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDE5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 30;
            R(0) = 7;
            gm_set_u32(R(30) + AC_DEMO_TIMER, R(3));
            gm_set_u32(R(30) + AC_DEMO_STEP, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(12) = gm_u32(R(3) + AC_VT);
            R(12) = gm_u32(R(12) + VT_IS_ANM_END);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDE80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(12) = gm_u32(R(30) + AC_VT);
            R(3) = R(30);
            R(4) = 1;
            R(12) = gm_u32(R(12) + VT_SET_LOOP);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDEA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 30;
            R(0) = 7;
            gm_set_u32(R(30) + AC_DEMO_TIMER, R(3));
            gm_set_u32(R(30) + AC_DEMO_STEP, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 7) == 0) {
            R(4) = gm_u32(R(3) + AC_DEMO_TIMER);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + AC_DEMO_TIMER, R(0));
                R(3) = R(31);
                return;
            }
            R(12) = gm_u32(R(3) + AC_VT);
            R(4) = 0;
            R(12) = gm_u32(R(12) + VT_SET_LOOP);
            ctx->ctr = R(12);
            { ctx->lr = 0x800FDEE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 8;
            gm_set_u32(R(30) + AC_DEMO_STEP, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 8) == 0) {
            NV_R(31, 1);
            R(3) = R(31);
            return;
        }
        R(3) = R(31);
        return;
    }
    R(0) = 1;
    gm_set_u32(R(3) + AC_DEMO_STEP, R(0));
    R(3) = R(31);
}

/* 0x800FDF10: ac_isCourseType(?, type): type is 1, 2, 4, 5 or 6 */
static void ac_isCourseType(GM_CTX) {
    R(4) = R(4) - 1;
    R(3) = 0;
    if (CMPU(R(4), 0x5u) > 0) return;
    R(0) = 1;
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(0) & 0x3Bu;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(3) = 1;
}

/* 0x800FDF40: whether dInfo_c + 84 is at most 19, or 37 with the airship not here */
static void ac_inCourse(GM_CTX) {
    I2_FN(0x800FDF40u);
    R(3) = gm_u32(INFO_P);
    R(0) = gm_u32(R(3) + INFO_COURSE_KIND);
    if (CMPU(R(0), 0x13u) > 0) {
        if (CMPS(R(0), 37) != 0) {
            R(3) = 0;
            return;
        }
        BL(0x800FDF68u, hle_fn_800FBFB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x800FDF90: (empty) */
static void ac_nop(GM_CTX) {
    return;
}

/* 0x800FDFA0: the unit's static object (gm_wm_unit.h) */
static void pa_sinit(GM_CTX) {
    I2_FN(0x800FDFA0u);
    wmu_sinit(ctx, base, gm_frame_sp, PA_STATIC, gm_u32(OBJ_INIT_12), pa_static_f, PA_STATIC_DTOR,
              PA_STATIC_REC, 0x800FDFF8u, gm_u32(OBJ_INIT_G), PA_STATIC_P);
}

/* 0x800FE010: its destroy */
static void pa_destroy(GM_CTX) {
    wmu_destroy(ctx, base, PA_STATIC);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
GM_HLE_VOID(fn_800FDA50, A(0), PA_SIZE) { pa_ctor(GM_PASS); }
GM_HLE_INT (fn_800FDAC0, 0, 0) { pa_dtor(GM_PASS); }
GM_HLE_INT (fn_800FDB30, A(0), AC_SIZE) { ac_reached(GM_PASS); }
GM_HLE_INT (fn_800FDC30, 0, 0) { ac_arrive(GM_PASS); }
GM_HLE_VOID(fn_800FDC60, 0, 0) { ac_arriveXYZ(GM_PASS); }
GM_HLE_VOID(fn_800FDC70, 0, 0) { ac_arriveXZ(GM_PASS); }
GM_HLE_VOID(fn_800FDC80, A(0), AC_SIZE) { ac_endEffects(GM_PASS); }
GM_HLE_VOID(fn_800FDCF0, A(0), AC_SIZE) { ac_endSound(GM_PASS); }
GM_HLE_VOID(fn_800FDD40, A(0), AC_SIZE) { ac_startDemo(GM_PASS); }
GM_HLE_INT (fn_800FDD60, A(0), AC_SIZE) { ac_demo(GM_PASS); }
GM_HLE_INT (fn_800FDF10, 0, 0) { ac_isCourseType(GM_PASS); }
GM_HLE_INT (fn_800FDF40, 0, 0) { ac_inCourse(GM_PASS); }
GM_HLE_VOID(fn_800FDF90, 0, 0) { ac_nop(GM_PASS); }
GM_HLE_VOID(fn_800FDFA0, PA_STATIC, WMU_SIZE, PA_STATIC_P, 4) { pa_sinit(GM_PASS); }
GM_HLE_VOID(fn_800FE010, 0, 0) { pa_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmpath)
   dWmPath_c's constructor / destructor (no delete) over scratch, the arrival checks and the
   course-type / dInfo_c tests. Not here: the effects' / sound's end and the demo (the managers'
   handles, the actor's virtual calls), the static init / destroy. */
#define PA_SCRATCH          0x80380000u
#define PA_SCRATCH_LEN      0x240
#define PA_S_VEC            (PA_SCRATCH + 0x200)
static const gm_test_t pa_tests[] = {
    GM_TEST(fn_800FDA50, 0, ""), GM_TEST(fn_800FDAC0, 0, "z"), GM_TEST(fn_800FDB30, 0, "Vd"),
    GM_TEST(fn_800FDC30, 0, "VVd"), GM_TEST(fn_800FDC60, 0, "VV"), GM_TEST(fn_800FDC70, 0, "VV"),
    GM_TEST(fn_800FDD40, 0, "v"), GM_TEST(fn_800FDF10, 0, "!vt"), GM_TEST(fn_800FDF40, 0, "!"),
    GM_TEST(fn_800FDF90, 0, ""),
};
static float pa_rf(void) { return (float)((int32_t)(gm_rand() % 401) - 200) / 4.0f; }
static void pa_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < PA_SCRATCH_LEN; a += 4) gm_set_u32(PA_SCRATCH + a, gm_rand());
    for (uint32_t a = 0; a < 12; a += 4) gm_set_f32(PA_SCRATCH + AC_POS + a, pa_rf());
    for (uint32_t a = 0; a < 0x40; a += 4) gm_set_f32(PA_S_VEC + a, gm_rand() % 3 ? pa_rf() : gm_f32(PA_SCRATCH + AC_POS + a % 12));
}
static uint32_t pa_arg(char k) {
    if (k == 'V') return PA_S_VEC + 12 * (gm_rand() % 4);
    if (k == 'd') return gm_rand() % 7;
    if (k == 't') return gm_rand() % 9;
    if (k == 'z') return 0;                     /* (the destructor's flags: no delete) */
    return 0xDEADBEEFu;
}
void gm_wmpath_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmpath")) return;
    const gptr r[] = { PA_SCRATCH, PA_SCRATCH_LEN };
    const gm_selftest_t t = { "wmpath", pa_tests, (int)(sizeof pa_tests / sizeof *pa_tests), 300, r, 1, pa_randomize, pa_arg };
    gm_selftest(GM_PASS, &t);
}
