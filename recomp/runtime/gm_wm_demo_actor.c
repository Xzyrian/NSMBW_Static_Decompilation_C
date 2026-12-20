/* gm_wm_demo_actor.c - dWmDemoActor_c, the base of the world map's cutscene ("demo") actors
 * (d_wm_demo_actor.cpp, 0x800F5FD0-0x800F6F3C): the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6). Its functions were partly in gm_wmc_worldmap.c (the
 * transliteration) and moved here.
 *
 * A dWmActor_c (its vtable at + 96) with a heap allocator (+ 316), a model (+ 344), a shadow
 * model (+ 356), a jump target (+ 360) and a scale ramp (+ 372 ..): the jump to a point (a
 * parabola over a number of frames), the turn to a direction, the arrival tests, the shadow,
 * the cutscene end flag (+ 313) and the cutscene manager's queries. Names from NSMBW-Decomp
 * (d_wm_demo_actor.cpp / .hpp), otherwise "(by use)". The float code follows the PowerPC
 * instruction for instruction (single rounding, which half of a paired single each one sets).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_unit.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dWmDemoActor_c (offsets in the actor) */
#define DA_VTABLE           0x8031BE58u
#define AC_VTABLE           96          /* (dBase_c's vtable pointer) */
#define AC_MTX              124         /* mMtx_c: the model matrix */
#define AC_POS              172         /* mVec3_c mPos */
#define AC_LAST_POS         184         /* mVec3_c mLastPos */
#define AC_SCALE            220         /* mVec3_c mScale */
#define AC_SPEED_Y          236         /* mSpeed.y */
#define AC_ANG_X            256         /* s16 mAngle.x */
#define AC_ANG_Y            258         /* s16 mAngle.y */
#define AC_ANG3D_X          262         /* s16 mAngle3D.x */
#define AC_ANG3D_Y          264         /* s16 mAngle3D.y */
#define AC_SPEED_F          268         /* mSpeedF */
#define AC_ACCEL_Y          276         /* mAccelY */
#define AC_MAX_FALL         280         /* mMaxFallSpeed */
#define DA_CUT_END          313         /* bool mIsCutEnd */
#define DA_HEAP             316         /* mHeapAllocator_c mHeapAllocator */
#define DA_MODEL            344         /* m3d::smdl_c mModel */
#define DA_SHADOW           356         /* dWmSVMdl_c *mSvMdl */
#define DA_TARGET           360         /* mVec3_c mTargetPos */
#define DA_SCALE_CURR       372
#define DA_SCALE_DELTA      376
#define DA_SCALE_TARGET     380
#define DA_SCALE_DELAY      384
#define V_X                 0
#define V_Y                 4
#define V_Z                 8
/* ---- constants (.sdata2, r2 - 24808 ..) */
#define F_TWO               0x8042CF98u /* 2.0f */
#define D_I2F               0x8042CFA0u /* (double) 0x4330000080000000: the int-to-float magic */
#define F_MTWO              0x8042CFA8u /* -2.0f */
#define F_MAX_FALL          0x8042CFACu /* -50.0f */
#define F_DIR_EPS           0x8042CFB0u /* (setDirection: a zero direction under this) */
#define F_ZERO              0x8042CFB4u /* 0.0f */
#define F_DIR_DEF_Z         0x8042CFB8u /* (setDirection's default: (0, 0, this)) */
#define F_SHADOW_SCALE      0x8042CFBCu /* (CalcShadow(y, s): the y scale) */
#define F_BG_EPS            0x8042CFC0u /* (GetBgPosY: a flat route under this) */
#define I2F_HI              0x43300000u
#define I2F_SIGN            0x80000000u
/* ---- other classes */
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance (r13 - 21716) */
#define CS_STAFF_A          428         /* (m_1ac) */
#define CS_STAFF_B          432         /* (m_1b0) */
#define RES_MNG_P           0x8042A038u /* dResMng_c::m_instance */
#define RES_MNG_RES         4
#define GAME_HEAP_P         0x80377C48u /* (mHeap's game heap: the allocator's heap) */
#define SV_MDL_SIZE         12
#define SV_MDL_VT           0x8031BC14u /* dWmSVMdl_c (a scnLeaf_c) */
#define SV_VT_CREATE        32          /* (by use: create(allocator, model)) */
#define SV_VT_DRAW          20          /* (by use) */
#define VT_GET_ACTOR_TYPE   88
#define FB_ACTOR            2           /* fBase_c: the actor group */
#define ACTOR_MAP_FIRST     1           /* (ACTOR_MAP_DEMO .. ACTOR_MAP_PLAYER: 1-4) */
#define ACTOR_MAP_SPAN      3
#define CUT_NONE            0xFFFFFFFFu /* dCsSeqMng_c::CUTSCENE_CMD_NONE */
#define DIR_Y_ONLY          1           /* (GetBgPosY's / CsSPosSimple's direction types: 0-1 ...) */
#define DIR_Z_FIRST         2           /* 2-3: by z, 4-5: by x */
#define DIR_X_FIRST         4
#define HEAP_ALIGN          32
/* the unit's static object */
#define DA_STATIC           0x8031BE30u
#define DA_STATIC_REC       0x80373CE0u
#define DA_STATIC_P         0x8042A150u /* (r13 - 21808) */
#define DA_STATIC_DTOR      0x800F6F20u
#define OBJ_INIT_12         0x8042CF6Cu
#define OBJ_INIT_G          0x8042CF84u
static const uint32_t da_static_f[3] = { 0x8042CFC4u, 0x8042CFC8u, 0x8042CFCCu };

#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define F(n)        ctx->f[n].d
#define FU(n)       ctx->f[n].u
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single arithmetic: both halves */
#define FMR(d, s)   (FU(d) = FU(s))                             /* fmr: ps0 only */
#define FABS(n)     (FU(n) &= ~0x8000000000000000ull)
#define SIGN64      0x8000000000000000ull
/* an int to a float by the magic double (xoris / stw / lfd / fsubs), as the compiler writes it:
   the words at sp + o, r the integer register, the result into fd */
static void da_i2f(GM_CTX, gptr sp, uint32_t o, int r, int fd, int fmagic) {
    R(r) ^= I2F_SIGN; ctx->f[fmagic].u = ld64(base, D_I2F);
    gm_set_u32(sp + o + 4, R(r)); R(0) = I2F_HI; gm_set_u32(sp + o, R(0));
    FU(fd) = ld64(base, sp + o);
}

/* ================================================================== create / destroy */
/* 0x800F5FD0 dWmDemoActor_c() */
static void da_ctor(GM_CTX) {
    I2_FN(0x800F5FD0u);
    NV_R(31, R(3)); BL(0x800F5FE8u, hle_fn_800F2710);
    R(4) = DA_VTABLE; R(3) = R(31) + DA_HEAP; gm_set_u32(R(31) + AC_VTABLE, R(4));
    BL(0x800F5FFCu, hle_fn_8016A740);
    R(3) = R(31) + DA_MODEL; BL(0x800F6004u, hle_fn_8016A2F0);
    R(3) = R(31);
}
/* 0x800F6E30 ~dWmDemoActor_c() (deleting) */
static void da_dtor(GM_CTX) {
    I2_FN(0x800F6E30u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = 0xFFFFFFFFu; R(3) += DA_MODEL; BL(0x800F6E60u, hle_fn_8016A340);
        R(3) = R(30) + DA_HEAP; R(4) = 0xFFFFFFFFu; BL(0x800F6E6Cu, hle_fn_8016A780);
        R(3) = R(30); R(4) = 0; BL(0x800F6E78u, hle_fn_800F2770);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x800F6E88u, hle__Z17FreeFromGameHeap1Pv); }
    }
    R(3) = R(30);
}
/* 0x800F6020 GetChildDemoActor(prev, &next): the next actor after prev; next = it if it is one of
   the world map's demo / object / enemy / player actors, else 0 */
static void da_GetChildDemoActor(GM_CTX) {
    I2_FN(0x800F6020u);
    NV_R(30, R(4)); R(4) = R(3); R(3) = FB_ACTOR;
    BL(0x800F6044u, hle_searchByBaseType__7fBase_cFiP7fBase_c);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (none) { R(0) = 0; gm_set_u32(R(30), R(0)); R(3) = 0; return; }
    R(12) = gm_u32(R(3) + AC_VTABLE); R(12) = gm_u32(R(12) + VT_GET_ACTOR_TYPE); ctx->ctr = R(12);
    ctx->lr = 0x800F6070u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = R(3) - ACTOR_MAP_FIRST;
    if (CMPU(R(0), ACTOR_MAP_SPAN) <= 0) gm_set_u32(R(30), R(31));
    else { R(0) = 0; gm_set_u32(R(30), R(0)); }
    R(3) = R(31);
}
/* 0x800F60B0 processCutsceneCommand(id, first): any command ends the cut */
static void da_processCutsceneCommand(GM_CTX) {
    if (CMPS(R(4), CUT_NONE) == 0) return;
    R(0) = 1; gm_set_u8(R(3) + DA_CUT_END, (uint8_t)R(0));
}
/* 0x800F60E0 isStaff(): one of the cutscene manager's two cast */
static void da_isStaff(GM_CTX) {
    R(4) = gm_u32(CS_SEQ_MNG_P); R(0) = gm_u32(R(4) + CS_STAFF_A); R(4) = gm_u32(R(4) + CS_STAFF_B);
    if (CMPU(R(0), R(3)) == 0 || CMPU(R(4), R(3)) == 0) { R(3) = 1; return; }
    R(3) = 0;
}

/* ================================================================== the jump */
/* 0x800F6110 InitJumpParam(start, target, frames, speed, maxY): level or not */
static void da_InitJumpParam(GM_CTX) {
    LFS(3, R(4) + V_Y); LFS(0, R(5) + V_Y);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 2)) hle_fn_800F6130(ctx, base);
    else hle_fn_800F6220(ctx, base);
}
/* the jump's horizontal speed: the xz distance (start - target at sp + 8) / frames (f29 / f31) */
static void da_jump_xz(GM_CTX, gptr sp, uint32_t ra, int fframes) {
    BL(ra, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FS(0, F(1) / F(fframes));
    (void)sp;
}
/* 0x800F6130 __initJumpParam1(start, target, frames, speed, maxY): landing level, a = -2 v / t */
static void da_initJumpParam1(GM_CTX) {
    I2_FN(0x800F6130u);
    gptr sp = gm_frame_sp;
    LFS(0, F_TWO); R(6) ^= I2F_SIGN; R(0) = I2F_HI; FS(0, F(0) * F(1));
    FU(4) = ld64(base, D_I2F); LFS(3, R(5) + V_Z);
    FMR(31, 2); FU(2) = FU(0) ^ SIGN64; LFS(0, R(4) + V_Z); FMR(30, 1);
    gm_set_u32(sp + 28, R(6)); gm_set_u32(sp + 24, R(0)); FU(1) = ld64(base, sp + 24);
    NV_R(31, R(3));
    FS(29, F(1) - F(4)); LFS(1, R(5) + V_X); FS(4, F(3) - F(0)); LFS(0, R(4) + V_X); LFS(3, R(5) + V_Y);
    FS(1, F(1) - F(0)); FS(28, F(2) / F(29)); LFS(2, R(4) + V_Y);
    STFS(sp + 8, 1); STFS(sp + 16, 4); FS(2, F(3) - F(2)); FS(0, F(4) * F(4)); FS(1, F(1) * F(1));
    STFS(sp + 12, 2); FS(1, F(1) + F(0));
    da_jump_xz(GM_PASS, sp, 0x800F61D8u, 29);
    STFS(R(31) + AC_MAX_FALL, 31); STFS(R(31) + AC_ACCEL_Y, 28); STFS(R(31) + AC_SPEED_Y, 30); STFS(R(31) + AC_SPEED_F, 0);
}
/* 0x800F6220 __initJumpParam2: to another height, a = (v t - dy) x -2 / t^2 */
static void da_initJumpParam2(GM_CTX) {
    I2_FN(0x800F6220u);
    gptr sp = gm_frame_sp;
    R(6) ^= I2F_SIGN; FU(4) = ld64(base, D_I2F); R(0) = I2F_HI; LFS(0, R(4) + V_Y); FMR(30, 2);
    LFS(2, R(5) + V_Y); gm_set_u32(sp + 28, R(6)); FS(5, F(2) - F(0)); LFS(2, R(5) + V_Z);
    gm_set_u32(sp + 24, R(0)); LFS(0, R(4) + V_Z); FU(3) = ld64(base, sp + 24); FS(6, F(2) - F(0));
    FS(31, F(3) - F(4)); LFS(3, F_MTWO); FMR(29, 1); FS(4, F(1) * F(31)); FS(2, F(31) * F(31));
    LFS(1, R(5) + V_X); FS(4, F(4) - F(5)); LFS(0, R(4) + V_X);
    NV_R(31, R(3));
    FS(7, F(1) - F(0)); FS(3, F(3) * F(4)); STFS(sp + 12, 5); FS(0, F(6) * F(6)); FS(1, F(7) * F(7));
    STFS(sp + 8, 7); FS(28, F(3) / F(2)); STFS(sp + 16, 6); FS(1, F(1) + F(0));
    da_jump_xz(GM_PASS, sp, 0x800F62D0u, 31);
    STFS(R(31) + AC_MAX_FALL, 30); STFS(R(31) + AC_ACCEL_Y, 28); STFS(R(31) + AC_SPEED_Y, 29); STFS(R(31) + AC_SPEED_F, 0);
}
/* 0x800F6320 initJumpBase(pos, frames, speed): the target, the jump, the angle to it */
static void da_initJumpBase(GM_CTX) {
    I2_FN(0x800F6320u);
    R(6) = R(5); LFS(2, F_MAX_FALL); R(5) = R(3) + DA_TARGET; NV_R(31, R(3));
    for (uint32_t k = 0; k < 3; k++) { LFS(0, R(4) + 4 * k); STFS(R(3) + DA_TARGET + 4 * k, 0); }
    R(4) = R(3) + AC_POS;
    BL(0x800F6360u, hle_fn_800F6110);
    R(3) = R(31) + AC_POS; R(4) = R(31) + DA_TARGET;
    BL(0x800F636Cu, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
    gm_set_u16(R(31) + AC_ANG_Y, (uint16_t)R(3)); gm_set_u16(R(31) + AC_ANG3D_Y, (uint16_t)R(3));
}
/* 0x800F6390 procJumpBase(): a frame of the jump; at the target when passing its height going down */
static void da_procJumpBase(GM_CTX) {
    I2_FN(0x800F6390u);
    NV_R(31, R(3)); BL(0x800F63A8u, hle_fn_8006CC00);
    R(3) = R(31); BL(0x800F63B0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(31) + AC_LAST_POS + V_Y); LFS(1, R(31) + DA_TARGET + V_Y);
    cr_fcmp(ctx, 0, F(0), F(1)); CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + AC_POS + V_Y);
        cr_fcmp(ctx, 0, F(0), F(1)); CR_SETBIT(ctx, 2, CR_BIT(ctx, 0) | CR_BIT(ctx, 2));
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(31) + DA_TARGET + V_X); R(3) = 1; LFS(1, R(31) + DA_TARGET + V_Y); LFS(0, R(31) + DA_TARGET + V_Z);
            STFS(R(31) + AC_POS + V_X, 2); STFS(R(31) + AC_POS + V_Y, 1); STFS(R(31) + AC_POS + V_Z, 0);
            return;
        }
    }
    R(3) = 0;
}

/* ================================================================== direction / arrival */
/* 0x800F6410 setDirection(dir): the angle to a direction (normalised; a zero one: (0, 0, 1)) */
static void da_setDirection(GM_CTX) {
    I2_FN(0x800F6410u);
    gptr sp = gm_frame_sp;
    LFS(0, R(4) + V_Z); LFS(1, R(4) + V_Y); NV_R(31, R(3)); LFS(2, R(4) + V_X); R(3) = sp + 20;
    STFS(sp + 20, 2); STFS(sp + 24, 1); STFS(sp + 28, 0);
    BL(0x800F6444u, hle_fn_80170980);
    LFS(1, sp + 20); LFS(0, F_DIR_EPS); FABS(1); F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, sp + 28); FABS(1); F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(1, F_ZERO); LFS(0, F_DIR_DEF_Z);
            STFS(sp + 8, 1); STFS(sp + 12, 1); STFS(sp + 16, 0);
            STFS(sp + 20, 1); STFS(sp + 24, 1); STFS(sp + 28, 0);
        }
    }
    LFS(1, sp + 20); LFS(2, sp + 28);
    BL(0x800F649Cu, hle_fn_801611C0);
    gm_set_u16(R(31) + AC_ANG_Y, (uint16_t)R(3)); gm_set_u16(R(31) + AC_ANG3D_Y, (uint16_t)R(3));
}
/* 0x800F64C0 rotDirectionY(angle, is3D) / 0x800F64E0 rotDirectionX */
static void da_rotDirection(GM_CTX, uint32_t ang, uint32_t ang3d) {
    R(0) = (uint32_t)(int32_t)gm_s16(R(3) + ang);
    const int no3d = CMPS(R(5), 0) == 0;
    R(0) += R(4); gm_set_u16(R(3) + ang, (uint16_t)R(0));
    if (!no3d) gm_set_u16(R(3) + ang3d, (uint16_t)R(0));
}
/* the arrival test: |target - last| >= |target - start| ... (f30 / f31 the two distances, f1 the third) */
static void da_arrived(GM_CTX, int a, int b) {
    FS(0, F(b) - F(a)); LFS(2, F_ZERO);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(1) - F(a));
        cr_fcmp(ctx, 0, F(0), F(2)); CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
        if (CR_BIT(ctx, 2)) { R(3) = 1; return; }
    }
    R(3) = 0;
}
/* 0x800F6500 checkArriveTargetXYZ(start, target) */
static void da_checkArriveTargetXYZ(GM_CTX) {
    I2_FN(0x800F6500u);
    NV_R(31, R(4)); R(4) = R(5); NV_R(30, R(3)); R(3) = R(31);
    BL(0x800F6538u, hle_fn_801C1650); BL(0x800F653Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FMR(30, 1); R(3) = R(31); R(4) = R(30) + AC_LAST_POS;
    BL(0x800F654Cu, hle_fn_801C1650); BL(0x800F6550u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FMR(31, 1); R(3) = R(31); R(4) = R(30) + AC_POS;
    BL(0x800F6560u, hle_fn_801C1650); BL(0x800F6564u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    da_arrived(GM_PASS, 30, 31);
}
/* 0x800F65C0 checkArriveTargetXZ(start, target) */
static void da_checkArriveTargetXZ(GM_CTX) {
    I2_FN(0x800F65C0u);
    gptr sp = gm_frame_sp;
    LFS(2, R(5) + V_Z); LFS(0, R(4) + V_Z); FS(3, F(2) - F(0)); LFS(1, R(5) + V_X); LFS(0, R(4) + V_X);
    FS(4, F(1) - F(0)); LFS(2, R(5) + V_Y); FS(0, F(3) * F(3)); LFS(1, R(4) + V_Y); FS(2, F(2) - F(1));
    FS(1, F(4) * F(4)); NV_R(31, R(4)); FS(1, F(1) + F(0)); NV_R(30, R(3));
    STFS(sp + 32, 4); STFS(sp + 36, 2); STFS(sp + 40, 3);
    BL(0x800F662Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    {   /* (last - start: f2 the z first) */
        LFS(2, R(30) + AC_LAST_POS + V_Z); FMR(31, 1); LFS(0, R(31) + V_Z); LFS(1, R(30) + AC_LAST_POS + V_X);
        FS(3, F(2) - F(0)); LFS(0, R(31) + V_X); LFS(2, R(30) + AC_LAST_POS + V_Y); FS(4, F(1) - F(0));
        LFS(1, R(31) + V_Y); FS(0, F(3) * F(3)); FS(2, F(2) - F(1)); STFS(sp + 20, 4); FS(1, F(4) * F(4));
        STFS(sp + 24, 2); FS(1, F(1) + F(0)); STFS(sp + 28, 3);
        BL(0x800F6670u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    }
    {   /* (pos - start) */
        LFS(2, R(30) + AC_POS + V_Z); FMR(30, 1); LFS(0, R(31) + V_Z); LFS(1, R(30) + AC_POS + V_X);
        FS(3, F(2) - F(0)); LFS(0, R(31) + V_X); LFS(2, R(30) + AC_POS + V_Y); FS(4, F(1) - F(0));
        LFS(1, R(31) + V_Y); FS(0, F(3) * F(3)); FS(2, F(2) - F(1)); STFS(sp + 8, 4); FS(1, F(4) * F(4));
        STFS(sp + 12, 2); FS(1, F(1) + F(0)); STFS(sp + 16, 3);
        BL(0x800F66B4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    }
    da_arrived(GM_PASS, 31, 30);
}

/* ================================================================== the shadow */
/* 0x800F6710 CreateShadowModel(arc, path, mdlName, param4): the allocator, the model, the shadow */
static void da_CreateShadowModel(GM_CTX) {
    I2_FN(0x800F6710u);
    R(7) = 0x80370000u; R(8) = 0; NV_R(31, R(6)); R(6) = 0; NV_R(30, R(5)); NV_R(29, R(4)); R(4) = 0xFFFFFFFFu;
    NV_R(28, R(3)); R(3) += DA_HEAP; R(5) = gm_u32(GAME_HEAP_P); R(7) = HEAP_ALIGN;
    BL(0x800F675Cu, hle_fn_8016A960);
    R(3) = gm_u32(RES_MNG_P); R(4) = R(29); R(5) = R(30); R(3) += RES_MNG_RES;
    BL(0x800F6770u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gptr sp = gm_frame_sp;
    gm_set_u32(sp + 12, R(3)); R(4) = R(31); R(3) = sp + 12;
    BL(0x800F6780u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3)); R(3) = R(28) + DA_MODEL; R(4) = sp + 8; R(5) = R(28) + DA_HEAP; R(6) = HEAP_ALIGN; R(7) = 1; R(8) = 0;
    BL(0x800F67A0u, hle_fn_8016A3A0);
    R(3) = SV_MDL_SIZE; BL(0x800F67A8u, hle___nw__FUl);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) { BL(0x800F67B8u, hle___ct__Q23m3d9scnLeaf_cFv); R(3) = SV_MDL_VT; gm_set_u32(R(31), R(3)); }
    gm_set_u32(R(28) + DA_SHADOW, R(31)); R(3) = R(31); R(4) = R(28) + DA_HEAP; R(5) = R(28) + DA_MODEL;
    R(12) = gm_u32(R(31)); R(12) = gm_u32(R(12) + SV_VT_CREATE); ctx->ctr = R(12);
    ctx->lr = 0x800F67E4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + DA_HEAP; BL(0x800F67ECu, hle_fn_8016A9B0);
}
/* 0x800F6810 CalcShadow(yOffs, scaleX, scaleY, scaleZ): the model at the actor (+ y), turned, scaled */
static void da_CalcShadow(GM_CTX) {
    I2_FN(0x800F6810u);
    gptr sp = gm_frame_sp;
    R(0) = 0; FMR(31, 4); FMR(30, 3); FMR(29, 2); NV_R(31, R(3));
    LFS(5, R(3) + AC_POS + V_Z); LFS(0, R(3) + AC_POS + V_Y); R(4) = (uint32_t)(int32_t)gm_s16(R(3) + AC_ANG_Y);
    FMR(3, 5); FS(0, F(0) + F(1)); LFS(1, R(3) + AC_POS + V_X); STFS(sp + 28, 1); R(3) += AC_MTX; FMR(2, 0);
    STFS(sp + 36, 5); gm_set_u16(sp + 22, (uint16_t)R(4)); gm_set_u16(sp + 24, (uint16_t)R(0)); gm_set_u16(sp + 20, (uint16_t)R(0));
    STFS(sp + 32, 0);
    BL(0x800F6888u, hle_PSMTXTrans);
    R(6) = gm_u16(sp + 24); R(3) = R(31) + AC_MTX; R(7) = gm_u16(sp + 22); R(4) = sp + 8; R(0) = gm_u16(sp + 20); R(5) = sp + 12;
    gm_set_u16(sp + 16, (uint16_t)R(6)); R(6) = sp + 16; gm_set_u16(sp + 12, (uint16_t)R(7)); gm_set_u16(sp + 8, (uint16_t)R(0));
    BL(0x800F68B4u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + DA_MODEL; R(4) = R(31) + AC_MTX; BL(0x800F68C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    FMR(1, 29); R(3) = R(31) + DA_MODEL; FMR(2, 30); FMR(3, 31);
    BL(0x800F68D4u, hle_setScale__Q23m3d5mdl_cFfff);
    R(3) = R(31) + DA_MODEL; R(4) = 0; BL(0x800F68E0u, hle_calcWorld__Q23m3d5mdl_cFb);
}
/* 0x800F6910 CalcShadow(yOffs, scale): (scale, the default y scale, scale) */
static void da_CalcShadow2(GM_CTX) {
    FMR(4, 2); LFS(3, F_SHADOW_SCALE);
    hle_fn_800F6810(ctx, base);
}
/* 0x800F6920 DrawShadow(): the shadow model's draw (a tail call through its vtable) */
static void da_DrawShadow(GM_CTX) {
    R(3) = gm_u32(R(3) + DA_SHADOW);
    if (CMPS(R(3), 0) == 0) return;
    R(12) = gm_u32(R(3)); R(12) = gm_u32(R(12) + SV_VT_DRAW); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== the demo jump */
/* 0x800F6940 _initDemoJumpBaseCore(pos, delay, frames, speed, startScale, targetScale, &angY) */
static void da_initDemoJumpBaseCore(GM_CTX) {
    I2_FN(0x800F6940u);
    gptr sp = gm_frame_sp;
    R(8) = R(6) ^ I2F_SIGN; FU(4) = ld64(base, D_I2F); R(0) = I2F_HI; FS(5, F(3) - F(2)); LFS(7, R(4) + V_Z);
    gm_set_u32(sp + 28, R(8)); F(6) = frsp(F(2)); LFS(8, R(4) + V_X); gm_set_u32(sp + 24, R(0)); FU(0) = ld64(base, sp + 24);
    NV_R(31, R(7)); FS(0, F(0) - F(4)); LFS(4, R(4) + V_Y); NV_R(30, R(3)); R(4) = sp + 8; FS(0, F(5) / F(0));
    gm_set_u32(R(3) + DA_SCALE_DELAY, R(5)); R(5) = R(6);
    STFS(R(3) + DA_SCALE_CURR, 2); STFS(R(3) + AC_SCALE + V_X, 6); STFS(R(3) + AC_SCALE + V_Y, 6); STFS(R(3) + AC_SCALE + V_Z, 6);
    STFS(R(3) + DA_SCALE_TARGET, 3); STFS(R(3) + DA_SCALE_DELTA, 0);
    STFS(sp + 8, 8); STFS(sp + 12, 4); STFS(sp + 16, 7);
    BL(0x800F69C4u, hle_fn_800F6320);
    R(0) = (uint32_t)(int32_t)gm_s16(R(31)); gm_set_u16(R(30) + AC_ANG_Y, (uint16_t)R(0));
}
/* 0x800F69F0 _initDemoJumpBase(pos, delay, frames, speed, startScale, targetScale, dir) */
static void da_initDemoJumpBase(GM_CTX) {
    I2_FN(0x800F69F0u);
    gptr sp = gm_frame_sp;
    FMR(31, 3); FMR(30, 2); LFS(2, R(7) + V_Z); FMR(29, 1); LFS(1, R(7) + V_X);
    NV_R(31, R(6)); NV_R(30, R(5)); NV_R(29, R(4)); NV_R(28, R(3));
    BL(0x800F6A4Cu, hle_fn_801611C0);
    FMR(1, 29); gm_set_u16(sp + 8, (uint16_t)R(3)); FMR(2, 30); R(3) = R(28); FMR(3, 31);
    R(4) = R(29); R(5) = R(30); R(6) = R(31); R(7) = sp + 8;
    BL(0x800F6A74u, hle_fn_800F6940);
}
/* 0x800F6AB0 _procDemoJumpBase(): after the delay, the scale ramp, then the jump's frame */
static void da_procDemoJumpBase(GM_CTX) {
    R(4) = gm_u32(R(3) + DA_SCALE_DELAY);
    if (CMPS(R(4), 0) > 0) { R(0) = R(4) - 1; gm_set_u32(R(3) + DA_SCALE_DELAY, R(0)); R(3) = 0; return; }
    LFS(1, R(3) + DA_SCALE_CURR); LFS(2, R(3) + DA_SCALE_DELTA); LFS(0, F_ZERO);
    FS(1, F(1) + F(2)); cr_fcmp(ctx, 0, F(2), F(0)); STFS(R(3) + DA_SCALE_CURR, 1);
    LFS(0, R(3) + DA_SCALE_TARGET);
    int keep;                                   /* (growing: under the target; shrinking: over it) */
    if (CR_BIT(ctx, 1)) { cr_fcmp(ctx, 0, F(1), F(0)); keep = CR_BIT(ctx, 0); }
    else { cr_fcmp(ctx, 0, F(1), F(0)); keep = CR_BIT(ctx, 1); }
    if (keep) { for (uint32_t k = 0; k < 3; k++) STFS(R(3) + AC_SCALE + 4 * k, 1); }
    else { STFS(R(3) + DA_SCALE_CURR, 0); for (uint32_t k = 0; k < 3; k++) STFS(R(3) + AC_SCALE + 4 * k, 0); }
    hle_fn_800F6390(ctx, base);
}
/* the height on a route by one axis (the slope y / axis times the actor's distance on it) */
static void da_bg_slope(GM_CTX, uint32_t axis, uint32_t pos) {
    LFS(4, R(4) + axis); LFS(2, R(5) + axis); LFS(0, R(3) + pos); FS(5, F(4) - F(2)); LFS(3, R(5) + V_Y);
    FS(4, F(0) - F(4)); LFS(2, R(4) + V_Y); LFS(0, F_BG_EPS); FABS(5); FABS(4); FS(6, F(3) - F(2));
    F(2) = frsp(F(5)); F(3) = frsp(F(4)); FU(4) = FU(6) & ~SIGN64; FS(3, F(3) / F(2)); F(2) = frsp(F(4));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) FMR(6, 1);
    FS(1, F(6) * F(3)); LFS(0, R(4) + V_Y); FS(1, F(0) + F(1));
}
/* 0x800F6B50 GetBgPosY(start, target, directionType): the ground's height under the actor */
static void da_GetBgPosY(GM_CTX) {
    R(0) = R(6) - DIR_Z_FIRST; LFS(1, F_ZERO);
    if (CMPU(R(0), 1) <= 0) { da_bg_slope(GM_PASS, V_Z, AC_POS + V_Z); return; }
    R(0) = R(6) - DIR_X_FIRST;
    if (CMPU(R(0), 1) <= 0) { da_bg_slope(GM_PASS, V_X, AC_POS + V_X); return; }
    if (CMPU(R(6), 1) <= 0) { LFS(1, R(5) + V_Y); return; }
}
/* 0x800F6C40 CsSPosSimple(directionType, yTarget): y kept above / below the target */
static void da_CsSPosSimple(GM_CTX) {
    R(0) = R(4) - DIR_Z_FIRST;
    if (CMPU(R(0), 3) <= 0) {
        LFS(2, R(3) + AC_SPEED_Y); LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) return;
        LFS(0, R(3) + AC_POS + V_Y); cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) return;
        STFS(R(3) + AC_POS + V_Y, 1); return;
    }
    if (CMPS(R(4), 0) == 0) {
        LFS(0, R(3) + AC_POS + V_Y); cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) return;
        STFS(R(3) + AC_POS + V_Y, 1); return;
    }
    if (CMPS(R(4), DIR_Y_ONLY) == 0) {
        LFS(0, R(3) + AC_POS + V_Y); cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) return;
        STFS(R(3) + AC_POS + V_Y, 1);
    }
}
/* 0x800F6CB0 clearSpeedAll() */
static void da_clearSpeedAll(GM_CTX) {
    LFS(0, F_ZERO);
    STFS(R(3) + AC_SPEED_F, 0); STFS(R(3) + AC_ACCEL_Y, 0); STFS(R(3) + AC_SPEED_Y, 0); STFS(R(3) + AC_MAX_FALL, 0);
}
/* 0x800F6CD0 adjustHeightBase(start, target, directionType): a negative type from the points */
static void da_adjustHeightBase(GM_CTX) {
    I2_FN(0x800F6CD0u);
    const int neg = CMPS(R(6), 0) < 0;
    NV_R(31, R(6)); NV_R(30, R(5)); NV_R(29, R(4)); NV_R(28, R(3));
    if (neg) { R(3) = R(29); R(4) = R(30); BL(0x800F6D10u, hle_getPointDir__6dWmLibFRC7mVec3_cRC7mVec3_c); NV_R(31, R(3)); }
    R(3) = R(28); R(4) = R(29); R(5) = R(30); R(6) = R(31);
    BL(0x800F6D28u, hle_fn_800F6B50);
    R(3) = R(28); R(4) = R(31);
    BL(0x800F6D34u, hle_fn_800F6C40);
}
/* 0x800F6D60 isCutsceneCommandPlaying(list, count): the cutscene manager's command one of them */
static void da_isCutsceneCommandPlaying(GM_CTX) {
    I2_FN(0x800F6D60u);
    NV_R(31, R(5)); NV_R(30, R(4)); R(3) = gm_u32(CS_SEQ_MNG_P);
    BL(0x800F6D84u, hle_GetCutName__11dCsSeqMng_cFv);
    R(4) = 0; ctx->ctr = R(31);
    if (CMPS(R(31), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(30));
            if (CMPS(R(3), R(0)) == 0) { R(4) = 1; break; }
            NV_R(30, R(30) + 4);
            if (--ctx->ctr != 0) { GM_LOOP(); continue; }
            break;
        }
    }
    R(3) = R(4);
}
/* 0x800F6EB0: the unit's static object */
static void da_sinit(GM_CTX) {
    I2_FN(0x800F6EB0u);
    wmu_sinit(ctx, base, gm_frame_sp, DA_STATIC, gm_u32(OBJ_INIT_12), da_static_f, DA_STATIC_DTOR,
              DA_STATIC_REC, 0x800F6F08u, gm_u32(OBJ_INIT_G), DA_STATIC_P);
}

/* ================================================================== hle entry points
   Verified memory: the actor (its jump / shadow fields), the frame's vectors.
   Left out of RT_GM_VERIFY: the constructor, the destructor, CreateShadowModel (they allocate /
   free), the static init / destroy, procJumpBase / _procDemoJumpBase (they move the actor through
   the speed update twice). */
#define A(i) GM_ARG(i)
#define DA_MEM A(0), 400
static void da_selftest(GM_CTX);
GM_HLE_INT (fn_800F5FD0, 0, 0)          { da_ctor(GM_PASS); }
GM_HLE_INT (fn_800F6020, A(1), 4)       { da_GetChildDemoActor(GM_PASS); }
GM_HLE_VOID(fn_800F60B0, DA_MEM)        { da_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_800F60D0, DA_MEM)        { R(0) = 1; gm_set_u8(R(3) + DA_CUT_END, (uint8_t)R(0)); }   /* setCutEnd */
GM_HLE_INT (fn_800F60E0, 0, 0)          { da_isStaff(GM_PASS); }
GM_HLE_VOID(fn_800F6110, DA_MEM)        { da_InitJumpParam(GM_PASS); }
GM_HLE_VOID(fn_800F6130, DA_MEM)        { da_initJumpParam1(GM_PASS); }
GM_HLE_VOID(fn_800F6220, DA_MEM)        { da_initJumpParam2(GM_PASS); }
GM_HLE_VOID(fn_800F6320, DA_MEM)        { da_initJumpBase(GM_PASS); }
GM_HLE_INT (fn_800F6390, DA_MEM)        { da_procJumpBase(GM_PASS); }
GM_HLE_VOID(fn_800F6410, DA_MEM)        { da_setDirection(GM_PASS); }
GM_HLE_VOID(fn_800F64C0, DA_MEM)        { da_rotDirection(GM_PASS, AC_ANG_Y, AC_ANG3D_Y); }
GM_HLE_VOID(fn_800F64E0, DA_MEM)        { da_rotDirection(GM_PASS, AC_ANG_X, AC_ANG3D_X); }
GM_HLE_INT (fn_800F6500, 0, 0)          { da_checkArriveTargetXYZ(GM_PASS); }
GM_HLE_INT (fn_800F65C0, 0, 0)          { da_checkArriveTargetXZ(GM_PASS); }
GM_HLE_VOID(fn_800F6710, 0, 0)          { da_CreateShadowModel(GM_PASS); }
GM_HLE_VOID(fn_800F6810, DA_MEM)        { da_CalcShadow(GM_PASS); }
GM_HLE_VOID(fn_800F6910, DA_MEM)        { da_CalcShadow2(GM_PASS); }
GM_HLE_VOID(fn_800F6920, 0, 0)          { da_DrawShadow(GM_PASS); }
GM_HLE_VOID(fn_800F6940, DA_MEM)        { da_initDemoJumpBaseCore(GM_PASS); }
GM_HLE_VOID(fn_800F69F0, DA_MEM)        { da_initDemoJumpBase(GM_PASS); }
GM_HLE_INT (fn_800F6AB0, DA_MEM)        { da_procDemoJumpBase(GM_PASS); }
GM_HLE_VOID(fn_800F6B50, 0, 0)          { da_GetBgPosY(GM_PASS); }
GM_HLE_VOID(fn_800F6C40, DA_MEM)        { da_CsSPosSimple(GM_PASS); }
GM_HLE_VOID(fn_800F6CB0, DA_MEM)        { da_clearSpeedAll(GM_PASS); }
GM_HLE_VOID(fn_800F6CD0, DA_MEM)        { da_adjustHeightBase(GM_PASS); }
GM_HLE_INT (fn_800F6D60, 0, 0)          { da_isCutsceneCommandPlaying(GM_PASS); }
GM_HLE_VOID(fn_800F6DD0, DA_MEM)        { R(0) = 0; gm_set_u8(R(3) + DA_CUT_END, (uint8_t)R(0)); }   /* clearCutEnd */
GM_HLE_INT (fn_800F6DE0, 0, 0)          { R(3) = gm_u8(R(3) + DA_CUT_END); }                         /* checkCutEnd */
GM_HLE_INT (fn_800F6DF0, 0, 0)          { R(3) = ACTOR_MAP_FIRST; }                                   /* GetActorType: ACTOR_MAP_DEMO */
GM_HLE_INT (fn_800F6E00, 0, 0)          { R(3) = 1; }                                                 /* doDelete: SUCCEEDED */
GM_HLE_INT (fn_800F6E10, 0, 0)          { R(3) = 1; }                                                 /* draw */
GM_HLE_INT (fn_800F6E20, 0, 0)          { R(3) = 1; }                                                 /* create */
GM_HLE_INT (fn_800F6E30, 0, 0)          { da_dtor(GM_PASS); }
GM_HLE_VOID(fn_800F6EB0, 0, 0)          { da_selftest(GM_PASS); da_sinit(GM_PASS); }   /* (RT_GM_SELFTEST=wmdemo) */
GM_HLE_VOID(fn_800F6F20, 0, 0)          { wmu_destroy(ctx, base, DA_STATIC); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmdemo)
   The pure ones over a scratch actor (positions, speeds, angles, the scale ramp at random) and
   random vectors / floats: the jump parameters, the arrival tests, the ground height, the
   direction, the cut flags. f1-f4 are random floats in each call. */
#define DA_SCRATCH          0x80380000u
#define VEC_SCRATCH         (DA_SCRATCH + 0x200)
#define DA_SCRATCH_LEN      0x240
static const gm_test_t da_tests[] = {
    GM_TEST(fn_800F60B0, 0, "cb"), GM_TEST(fn_800F60D0, 0, ""), GM_TEST(fn_800F6DD0, 0, ""), GM_TEST(fn_800F6DE0, 0, ""),
    GM_TEST(fn_800F6110, 0, "VWf"), GM_TEST(fn_800F6130, 0, "VWf"), GM_TEST(fn_800F6220, 0, "VWf"),
    GM_TEST(fn_800F64C0, 0, "ab"), GM_TEST(fn_800F64E0, 0, "ab"), GM_TEST(fn_800F65C0, 0, "VW"),
    GM_TEST(fn_800F6B50, 0, "VWd"), GM_TEST(fn_800F6C40, 0, "d"), GM_TEST(fn_800F6CB0, 0, ""),
    GM_TEST(fn_800F6AB0, 0, ""), GM_TEST(fn_800F6DF0, 0, ""), GM_TEST(fn_800F6E00, 0, ""), GM_TEST(fn_800F6E10, 0, ""),
    GM_TEST(fn_800F6E20, 0, ""),
};
static float da_rf(void) { return (float)((int32_t)(gm_rand() % 2001) - 1000) / 8.0f; }
static void da_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < DA_SCRATCH_LEN; a += 4) gm_set_f32(DA_SCRATCH + a, da_rf());
    gm_set_u32(DA_SCRATCH + DA_SCALE_DELAY, gm_rand() % 3);
    for (int i = 1; i <= 4; i++) { F(i) = ctx->ps1[i] = da_rf(); }
    if (gm_rand() % 4 == 0) gm_set_f32(VEC_SCRATCH + 0x10 + V_Y, gm_f32(VEC_SCRATCH + V_Y));   /* (level jumps) */
}
static uint32_t da_arg(char k) {
    if (k == 'c') return gm_rand() % 4 ? gm_rand() % 40 : CUT_NONE;
    if (k == 'b') return gm_rand() % 2;
    if (k == 'V') return VEC_SCRATCH;
    if (k == 'W') return VEC_SCRATCH + 0x10;
    if (k == 'f') return 1 + gm_rand() % 60;
    if (k == 'a') return gm_rand() & 0xFFFF;
    if (k == 'd') return gm_rand() % 8;
    return 0xDEADBEEFu;
}
static void da_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmdemo")) return;
    const gptr r[] = { DA_SCRATCH, DA_SCRATCH_LEN };
    const gm_selftest_t t = { "wmdemo", da_tests, (int)(sizeof da_tests / sizeof *da_tests), 300, r, 1, da_randomize, da_arg };
    gm_selftest(GM_PASS, &t);
}
