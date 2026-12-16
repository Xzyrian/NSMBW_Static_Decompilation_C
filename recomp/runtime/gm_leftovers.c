/* gm_leftovers.c - the last functions of d_basesNP's otherwise finished units (stage 6, row
 * "leftovers"; HANDOFF_leftovers.md): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6).
 *
 *  - dMdCamera_c (MD_CAMERA, profile 395; linked 0x809157A0-0x809160EF, 11 functions): the
 *    opening movie's camera. A dBase_c (668 bytes) holding an EGG::Screen (+ 112), an
 *    EGG::LookAtCamera (+ 248) for the 3D camera the object's parameter names, an
 *    EGG::ProjectOrtho (+ 384) and a second LookAtCamera (+ 480) for camera 1 (2D). Each frame,
 *    unless the movie scene (dScMovie_c) holds it, it puts the eye / target / up it keeps (+ 620 ..)
 *    into the 3D camera, sizes the screen to the TV mode (4:3 or 16:9) with the movie scene's zoom
 *    and offsets, and assigns both cameras to their nw4r cameras. All of it was in gm_bs_bases.c
 *    (the module's transliteration) and moved here.
 *  - daDTest_c (DTEST, profile 605; 0x80932F70-0x8093342F, 9 functions): a test actor no course
 *    places (the class name is its allocator's, "daDTest_c::m_allocator"). A dStageActor_c with a
 *    heap, models and animations it never loads (its createModel only returns 1); its execute puts
 *    the unit's static scale and angle on it and calculates its matrix, its draw does nothing.
 *    The unit's static init (the vectors it uses, in .ctors: run at the module's link) was in
 *    gm_bs_bases.c; the rest was recompiled only.
 *  - WM_TEST / WM_TEST2 (profiles 15 / 16; 0x80933430-0x80933783, 8 functions): one world-map
 *    test actor class, "daWmTest_c" (made from the profiles: both builds make the same class with
 *    the same vtable), a dWmActor_c with a player model (dPyMdlMng_c, + 340) in player 1's
 *    character and power-up, turning in place; WM_TEST2 stands elsewhere and larger.
 *
 * Names: the profiles' (dProf_getName's table), the vtable slots' (fBase_c's, NSMBW-Decomp's
 * headers) and the symbols of what they call; fields "(by use)". Converted from the recompiled
 * bodies by tools/gm_conv.py, then restructured (no gotos) and named by hand.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- the classes, fields fBase_c's / dBaseActor_c's (NSMBW-Decomp's member order) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_MATRIX           124         /* dBaseActor_c: mMtx_c mMatrix */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c mPos */
#define AC_POS_Y            176
#define AC_POS_Z            180
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale */
#define AC_SCALE_Y          224
#define AC_SCALE_Z          228
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y, z) */
#define AC_ANGLE_Y          258
#define AC_ANGLE_Z          260

/* ---- dMdCamera_c (MD_CAMERA) */
#define MC_SIZE             668
#define MC_VTABLE           0x8098AA68u /* dMdCamera_c's vtable */
#define MC_RO               0x8093DD00u /* the unit's .rodata floats (r30 / r31 point here) */
#define MCR_0               0           /* 0f */
#define MCR_10              4           /* 10f */
#define MCR_1               8           /* 1f */
#define MCR_FAR             12          /* 20000f (the far plane) */
#define MCR_EXEC_Z          16          /* 10000f (the eye's z over the target, by use) */
#define MCR_U2D             24          /* (double) 0x4330000000000000: an unsigned int to a double */
#define MCR_ROUND           32          /* int[4] { 0, 3, 2, 1 }: what to add to round to a multiple of 4 */
#define MCR_HALF            48          /* 0.5f */
#define MCR_100             52          /* 100f */
#define MCR_S2D             56          /* (double) 0x4330000080000000: a signed int to a double */
#define MC_SCREEN           112         /* EGG::Screen (an EGG::Frustum: + 0 the projection type) */
#define SCR_116             116         /* (by use: set to 1 at create, the "2D" flag?) */
#define SCR_SIZE_X          120         /* the screen's size */
#define SCR_SIZE_Y          124
#define SCR_NEAR            136
#define SCR_FAR             140
#define SCR_180             180         /* f32 (by use: 16:9 only) */
#define SCR_SCALE_X         152         /* (by use: the scale the TV mode needs) */
#define SCR_SCALE_Y         156
#define SCR_SCALE_Z         160
#define SCR_FLAGS           164         /* u16: | 1 = changed */
#define SCR_VTABLE          168         /* (EGG::Frustum's vtable pointer) */
#define SCR_VT_SET_CAMERA   16          /* (the vtable slot: called with the nw4r camera, by use) */
#define MC_CAM              248         /* EGG::LookAtCamera (3D: the camera the parameter names) */
#define MC_CAM_EYE          348         /*   its eye, target and up (+ 100 ..) */
#define MC_ORTHO            384         /* EGG::ProjectOrtho */
#define ORTHO_NEAR          456
#define ORTHO_FAR           460
#define ORTHO_VT_SET_CAMERA 40          /* (the vtable slot: called with nw4r camera 1, by use) */
#define MC_CAM2             480         /* EGG::LookAtCamera (camera 1: 2D) */
#define MC_CAM2_EYE         580         /*   its eye, target and up */
#define CAM_VT_UPDATE       20          /* (the LookAtCamera's vtable slot: calculate the matrix) */
#define MC_CAM_ID           616         /* the nw4r camera (the object's parameter) */
#define MC_EYE              620         /* mVec3_c: the eye */
#define MC_TARGET           632         /* mVec3_c: what it looks at */
#define MC_UP               644         /* mVec3_c */
#define MC_656              656         /* mVec3_c (by use: (0, 0, the eye's z) at setpos) */
#define LOOKAT_VTABLE       0x80350078u /* __vt__Q23EGG12LookAtCamera */
#define TV_MODE_INFO        0x803504E0u /* EGG::Screen::sTVModeInfo: { u16 width, height } [3] */
#define TV_MODE             0x8042AF08u /* EGG::Screen::sTVMode */
#define MOVIE_P             0x8042A1B8u /* dScMovie_c::m_instance */
#define MOVIE_HOLD          412         /* u8: the movie scene holds the camera */
#define MOVIE_OFS_X         388         /* f32: the camera's x / y offsets */
#define MOVIE_OFS_Y         392
#define MOVIE_ZOOM          396         /* f32 */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define QUAKE_OFS_X         40          /* f32: the shake's offsets */
#define QUAKE_OFS_Y         44
#define SCREEN_W            0x8042A0ECu /* GlobalScreenWidth */
#define SCREEN_H            0x8042A0F0u /* GlobalScreenHeight */
#define VIDEO_P             0x8042A480u /* mVideo::m_video (its render mode: + 4 the frame buffer's width) */
#define MC_STATIC           0x809A12F4u /* the unit's static object (its constructor is fn_2_1A7FA0) */
#define MC_STATIC_REC       0x809A12E8u /* its registration record */
#define MC_STATIC_DTOR      0x80915760u /* fn_2_1A7FB0 */

/* ---- daDTest_c (DTEST) */
#define DT_SIZE             1224
#define DT_VTABLE           0x8098FDFCu /* daDTest_c's vtable */
#define DT_ALLOCATOR_NAME   0x8098FDE4u /* "daDTest_c::m_allocator" */
#define DT_ALLOCATOR        916         /* dHeapAllocator_c */
#define DT_HEAP_SIZE        0x10000u
#define DT_MDL              948         /* m3d::mdl_c */
#define DT_FANM             1012        /* m3d::fanm_c */
#define DT_ANM_PAT          1068        /* m3d::anmTexPat_c */
#define DT_MDL2             1112        /* m3d::mdl_c */
#define DT_ANM_SRT          1176        /* m3d::anmTexSrt_c */
#define DT_1216             1216        /* (by use: 0 at the build) */
#define DT_ALLOC_HEAP_SIZE  936         /* the allocator's heap size (by use: compared with 0x8016A5D0's result) */
#define DT_STATIC           0x809A2C58u /* the unit's statics: */
#define DTS_SCALE           4           /*   mVec3_c (1, 1, 1): the actor's scale */
#define DTS_OFFSET          16          /*   mVec3_c (0, 0, 100): added to the position for the matrix */
#define DTS_ANGLE_Y         28          /*   s16 (never written: 0) */
#define DTS_VEC_A           32          /*   mVec3_c (-100, 50, 0), (100, 50, 0), (-100, -50, 0), (100, -50, 0) */
#define DTS_VEC_B           44          /*   (by use: corners) */
#define DTS_VEC_C           56
#define DTS_VEC_D           68
#define DT_STATIC_LEN       80
#define DT_STATIC_GUARD     0x809A2CA8u /* u8: the statics are set up */
#define DT_RO               0x8093E248u /* .rodata: 0.5, 1000, 1, 0, 100, -100, 50, -50 */
#define BG_PARAM_P          0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DT_READY            0x80429E24u /* (by use: 0 while the course's resources aren't there) */
#define EGG_CUR_HEAP        0x8042AE10u /* EGG::Heap::sCurrentHeap */
#define FANM_VTABLE         0x80951528u /* (m3d::fanm_c's, by use) */
#define BANM_VTABLE         0x803295D8u /* __vt__Q23m3d6banm_c (stored first, then replaced by the derived ones) */
#define ANM_PAT_VTABLE      0x80329548u /* __vt__Q23m3d11anmTexPat_c */
#define ANM_SRT_VTABLE      0x80329578u /* (m3d::anmTexSrt_c's, by use) */

/* ---- daWmTest_c (WM_TEST, WM_TEST2) */
#define WT_SIZE             352
#define WT_VTABLE           0x8098FEE8u /* daWmTest_c's vtable (both profiles) */
#define WT_ALLOCATOR        312         /* dHeapAllocator_c */
#define WT_MDL_MNG          340         /* dPyMdlMng_c */
#define WT_MDL              344         /*   its model (dPyMdlMng_c::mpMdl) */
#define PYMDL_VT_SET_ANM    92          /* (the player model's vtable slot: an animation, by use) */
#define WT_ANM              169         /* (the animation, by use) */
#define WT_PROF_2           16          /* WM_TEST2's profile */
#define WT_TURN             512         /* the angle added each frame */
#define WT_RO               0x8093E268u /* .rodata (r5 / r31 point here): */
#define WTR_0               0           /*   0f */
#define WTR_ANM_RATE        4           /*   1.2f */
#define WTR_ANM_BLEND       8           /*   10f */
#define WTR_X               12          /*   320f */
#define WTR_X_SCALE         16          /*   1.0526316f (320 / 304) */
#define WTR_SCALE           20          /*   5f */
#define WTR_2_Y             24          /*   3f (WM_TEST2: y = 0 - 3) */
#define WTR_2_Z             28          /*   -4000f */
#define WTR_2_SCALE         32          /*   5.3f */
#define PY_TYPE             0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_MODE             0x80354E70u /* daPyMng_c::mPlayerMode[4] */

#define LSL2(v)             (rotl32((v), 2) & 0xFFFFFFFCu)

/* a call through the vtable at obj + vt (r3 = the object; r12 / CTR as the PowerPC code) */
static void lo_vcall(GM_CTX, uint32_t ra, gptr vt, uint32_t slot) {
    R(12) = gm_u32(vt); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the deleting destructor's tail: delete the object when r31 (the flag) > 0, r3 = the object */
static void lo_dtor_free(GM_CTX, uint32_t ra) {
    if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(ra, hle__Z17FreeFromGameHeap1Pv); }
    R(3) = R(30);
}

/* ================================================================== dMdCamera_c (MD_CAMERA) */
/* 0x809157A0: the profile's build: new dMdCamera_c */
static void mc_build(GM_CTX) {
    I2_FN(0x809157A0u);
    R(3) = MC_SIZE; BL(0x809157B4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) BL(0x809157C0u, hle_fn_2_1A8020);
}
/* 0x809157D0: the constructor - the screen, the cameras (eye 0, target 0, up y 1), the ortho
   projection (near 1, far 20000) */
static void mc_ctor(GM_CTX) {
    I2_FN(0x809157D0u);
    NV_R(30, MC_RO);
    NV_R(29, R(3));
    BL(0x809157F8u, __ct__7dBase_cFv_8006C420);
    R(4) = MC_VTABLE; R(3) = R(29) + MC_SCREEN;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8091580Cu, hle___ct__Q23EGG6ScreenFv);
    LFS(2, R(30) + MCR_0);
    NV_R(31, LOOKAT_VTABLE);
    LFS(1, R(30) + MCR_10);
    LFS(0, R(30) + MCR_1);
    R(3) = R(29) + MC_ORTHO;
    gm_set_u32(R(29) + MC_CAM, R(31));
    STFS(R(29) + MC_CAM_EYE + 0, 2);     /* eye (0, 10, 0) */
    STFS(R(29) + MC_CAM_EYE + 4, 1);
    STFS(R(29) + MC_CAM_EYE + 8, 2);
    STFS(R(29) + MC_CAM_EYE + 12, 2);    /* target 0 */
    STFS(R(29) + MC_CAM_EYE + 16, 2);
    STFS(R(29) + MC_CAM_EYE + 20, 2);
    STFS(R(29) + MC_CAM_EYE + 24, 2);    /* up (0, 1, 0) */
    STFS(R(29) + MC_CAM_EYE + 28, 0);
    STFS(R(29) + MC_CAM_EYE + 32, 2);
    BL(0x80915850u, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(3, R(30) + MCR_0);
    R(3) = R(29);
    LFS(1, R(30) + MCR_1);
    LFS(2, R(30) + MCR_10);
    LFS(0, R(30) + MCR_FAR);
    gm_set_u32(R(29) + MC_CAM2, R(31));
    STFS(R(29) + MC_CAM2_EYE + 0, 3);    /* camera 1: eye (0, 10, 0), target 0, up (0, 1, 0) */
    STFS(R(29) + MC_CAM2_EYE + 4, 2);
    STFS(R(29) + MC_CAM2_EYE + 8, 3);
    STFS(R(29) + MC_CAM2_EYE + 12, 3);
    STFS(R(29) + MC_CAM2_EYE + 16, 3);
    STFS(R(29) + MC_CAM2_EYE + 20, 3);
    STFS(R(29) + MC_CAM2_EYE + 24, 3);
    STFS(R(29) + MC_CAM2_EYE + 28, 1);
    STFS(R(29) + MC_CAM2_EYE + 32, 3);
    STFS(R(29) + MC_EYE + 0, 3);         /* eye (0, 0, 1) */
    STFS(R(29) + MC_EYE + 4, 3);
    STFS(R(29) + MC_EYE + 8, 1);
    STFS(R(29) + MC_UP + 0, 3);          /* up (0, 1, 0) */
    STFS(R(29) + MC_UP + 4, 1);
    STFS(R(29) + MC_UP + 8, 3);
    STFS(R(29) + ORTHO_NEAR, 1);
    STFS(R(29) + ORTHO_FAR, 0);
}
/* 0x809158D0: dMdCamera_c::create (vtable + 0x8) - the screen sized to the TV mode (near 1, far
   20000), the camera the parameter names, the first frame's matrices */
static void mc_create(GM_CTX) {
    I2_FN(0x809158D0u);
    const gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(5) = TV_MODE_INFO;
    R(8) = MC_RO;
    R(0) = 0;
    FU(3) = ld64(base, R(8) + MCR_U2D);
    gm_set_u32(R(3) + MC_SCREEN, R(0));
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + SCR_116);
    R(4) = gm_u32(TV_MODE);
    gm_set_u32(sp + 8, R(6));
    CMPS(R(0), 1);
    R(9) = (uint32_t)((int32_t)R(4) * 12);
    R(4) = gm_u16(R(3) + SCR_FLAGS);
    gm_set_u32(sp + 16, R(6));
    LFS(1, R(8) + MCR_1);
    R(0) = R(4) | 1;
    R(7) = R(5) + R(9);
    R(5) = gm_u16(R(5) + R(9));
    R(7) = gm_u16(R(7) + 2);
    gm_set_u32(sp + 12, R(7));
    gm_set_u32(sp + 20, R(5));
    FU(0) = ld64(base, sp + 8);
    FU(2) = ld64(base, sp + 16);
    FS(4, F(0) - F(3));                  /* the TV mode's height */
    LFS(0, R(8) + MCR_FAR);
    FS(2, F(2) - F(3));                  /* and width */
    gm_set_u16(R(3) + SCR_FLAGS, (uint16_t)R(0));
    STFS(R(3) + SCR_SIZE_Y, 4);
    STFS(R(3) + SCR_SIZE_X, 2);
    STFS(R(3) + SCR_NEAR, 1);
    STFS(R(3) + SCR_FAR, 0);
    if (!CR_BIT(ctx, 2)) {               /* (the compare above: + 116 != 1) */
        R(4) = R(0) | 1; R(0) = 1;
        gm_set_u16(R(3) + SCR_FLAGS, (uint16_t)R(4));
        gm_set_u32(R(3) + SCR_116, R(0));
    }
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(R(3) + MC_CAM_ID, R(0));
    R(3) = R(31);
    LFS(1, R(8) + MCR_EXEC_Z);
    BL(0x80915990u, hle_fn_2_1A8320);
    R(3) = gm_u32(R(31) + MC_CAM_ID); R(4) = R(31);
    BL(0x8091599Cu, hle_fn_80101940);
    R(3) = R(31); BL(0x809159A4u, hle_fn_2_1A8390);
    R(3) = R(31); BL(0x809159ACu, hle_fn_2_1A8800);
    R(3) = 1;
}
/* 0x809159D0: dMdCamera_c::doDelete (vtable + 0x14) */
static void mc_doDelete(GM_CTX) {
    I2_FN(0x809159D0u);
    R(4) = 0;
    R(3) = gm_u32(R(3) + MC_CAM_ID);
    BL(0x809159E8u, hle_fn_80101940);
    R(3) = 1;
}
/* 0x80915A00: dMdCamera_c::execute (vtable + 0x20) - unless the movie scene holds the camera */
static void mc_execute(GM_CTX) {
    I2_FN(0x80915A00u);
    NV_R(31, R(3));
    R(4) = gm_u32(MOVIE_P);
    R(0) = gm_u8(R(4) + MOVIE_HOLD);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return; }
    R(4) = 0x80940000u;
    LFS(1, MC_RO + MCR_EXEC_Z);
    BL(0x80915A3Cu, hle_fn_2_1A8320);
    R(3) = R(31); BL(0x80915A44u, hle_fn_2_1A8390);
    R(3) = R(31); BL(0x80915A4Cu, hle_fn_2_1A8800);
    R(3) = 1;
}
/* 0x80915A70: dMdCamera_c::draw (vtable + 0x2C) - the viewport jitter of an interlaced field */
static void mc_draw(GM_CTX) {
    I2_FN(0x80915A70u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + MC_CAM_ID);
    BL(0x80915A8Cu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    BL(0x80915A94u, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(0) = gm_u8(R(3) + 24);             /* (GXRenderModeObj::field_rendering) */
    if (CMPS(R(0), 0) != 0) {
        BL(0x80915AA4u, hle_VIGetNextField);
        R(4) = R(3); R(3) = sp + 8;
        BL(0x80915AB0u, SetViewportJitter__Q34nw4r3g3d6CameraFUi_80253E20);
    }
    R(3) = R(31); BL(0x80915AB8u, hle_fn_2_1A8800);
    R(3) = 1;
}
/* 0x80915AD0 (by use): the eye and target at the movie scene's offsets plus the shake's (the eye
   z = f1, the target's 0), the vector + 656 (0, 0, the eye's z) */
static void mc_setpos(GM_CTX) {
    GM_FRAME(32);
    const gptr sp = gm_frame_sp;
    R(6) = gm_u32(MOVIE_P);
    R(4) = 0x80940000u;
    LFS(0, MC_RO + MCR_0);
    R(5) = gm_u32(QUAKE_P);
    FS(3, F(0) + F(1));
    LFS(4, R(6) + MOVIE_OFS_X);
    LFS(2, R(5) + QUAKE_OFS_X);
    LFS(5, R(6) + MOVIE_OFS_Y);
    LFS(1, R(5) + QUAKE_OFS_Y);
    FS(2, F(4) + F(2));
    STFS(sp + 16, 0);
    FS(1, F(5) + F(1));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(R(3) + MC_TARGET + 0, 2);
    STFS(R(3) + MC_TARGET + 4, 1);
    STFS(R(3) + MC_TARGET + 8, 0);
    STFS(R(3) + MC_EYE + 0, 2);
    STFS(R(3) + MC_EYE + 4, 1);
    STFS(R(3) + MC_EYE + 8, 3);
    STFS(R(3) + MC_656 + 0, 0);
    STFS(R(3) + MC_656 + 4, 0);
    STFS(R(3) + MC_656 + 8, 3);
}

/* 0x80915B40 (by use): the cameras' matrices and the screen. The 3D camera takes the eye /
   target / up; the screen is the movie scene's zoom times the window's half size (orthographic);
   on 4:3 that's all, on 16:9 the frame buffer's width scaled to the screen and rounded to a
   multiple of 4 sets the scale and the size. Camera 1 (2D) and the ortho projection over the
   whole screen. */
static void mc_calc(GM_CTX) {
    I2_FN(0x80915B40u);
    const gptr sp = gm_frame_sp;
    R(4) = 0x80430000u; R(5) = 0x80430000u;
    R(0) = 0x43300000u;
    NV_R(31, MC_RO);
    NV_R(30, R(3));
    LFS(0, R(31) + MCR_HALF);
    R(6) = gm_u32(MOVIE_P);
    LFS(1, SCREEN_H);
    LFS(3, SCREEN_W);
    FS(1, F(0) * F(1));
    LFS(2, R(6) + MOVIE_ZOOM);
    FS(0, F(0) * F(3));
    LFS(8, R(3) + MC_EYE + 0);
    LFS(7, R(3) + MC_EYE + 4);
    NV_FL(31, frsp(F(2) * F(1)));        /* the half height and width, zoomed */
    NV_FL(28, frsp(F(2) * F(0)));
    LFS(6, R(3) + MC_EYE + 8);
    LFS(5, R(3) + MC_TARGET + 0);
    LFS(4, R(3) + MC_TARGET + 4);
    FU(30) = FU(31) ^ 0x8000000000000000ull;
    LFS(3, R(3) + MC_TARGET + 8);
    LFS(2, R(3) + MC_UP + 0);
    FU(29) = FU(28) ^ 0x8000000000000000ull;
    LFS(1, R(3) + MC_UP + 4);
    LFS(0, R(3) + MC_UP + 8);
    for (int i = 0; i < 9; i++) STFS(R(3) + MC_CAM_EYE + 4 * (uint32_t)i, 8 - i);
    R(3) = R(3) + MC_CAM; R(12) = gm_u32(R(3));          /* (lwzu) */
    gm_set_u32(sp + 112, R(0));
    R(12) = gm_u32(R(12) + CAM_VT_UPDATE);
    gm_set_u32(sp + 120, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x80915C1Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    FU(1) = FU(31);
    LFS(5, R(31) + MCR_1);
    FU(2) = FU(30);
    LFS(6, R(31) + MCR_FAR);
    FU(3) = FU(29);
    R(3) = R(30) + MC_SCREEN;
    FU(4) = FU(28);
    BL(0x80915C3Cu, hle_ResetOrthographic__Q23EGG7FrustumFffffff);
    /* the TV modes' sizes as floats: [sp + 72] 4:3 width, [76] 4:3 height, [64] 16:9 width,
       [68] 16:9 height (sTVModeInfo: { 640?, .. } by mode) */
    R(3) = TV_MODE_INFO;
    FU(2) = ld64(base, R(31) + MCR_U2D);
    R(5) = R(3);
    R(0) = gm_u16(R(3));
    R(3) = gm_u16(R(5) + 14);
    gm_set_u32(sp + 116, R(3));
    R(4) = gm_u16(R(5) + 12);
    FU(0) = ld64(base, sp + 112);
    gm_set_u32(sp + 124, R(4));
    FS(4, F(0) - F(2));
    R(3) = gm_u16(R(5) + 2);
    FU(0) = ld64(base, sp + 120);
    gm_set_u32(sp + 116, R(3));
    FS(3, F(0) - F(2));
    gm_set_u32(sp + 124, R(0));
    FU(1) = ld64(base, sp + 112);
    FU(0) = ld64(base, sp + 120);
    FS(1, F(1) - F(2));
    STFS(sp + 72, 3);
    FS(0, F(0) - F(2));
    STFS(sp + 76, 4);
    STFS(sp + 64, 0);
    STFS(sp + 68, 1);
    BL(0x80915C9Cu, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFF;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        /* 16:9 (aspect 0): the frame buffer's width over the screen's, rounded to a multiple of 4 */
        LFS(5, sp + 64);
        R(3) = gm_u32(VIDEO_P);
        R(4) = R(31) + MCR_ROUND;
        FU(0) = fctiw_bits(F(5), 1);
        FU(1) = ld64(base, R(31) + MCR_U2D);
        R(3) = gm_u32(R(3));
        st64(base, sp + 160, FU(0));
        R(0) = gm_u16(R(3) + 4);
        gm_set_u32(sp + 116, R(0));
        R(0) = gm_u32(sp + 164);
        FU(0) = ld64(base, sp + 112);
        LFS(2, sp + 72);
        R(3) = R(0) ^ 0x80000000u;
        FS(4, F(0) - F(1));
        LFS(1, sp + 76);
        LFS(3, sp + 68);
        LFS(0, R(31) + MCR_HALF);
        FS(2, F(4) / F(2));
        FU(6) = ld64(base, R(31) + MCR_S2D);
        STFS(sp + 56, 5);
        FS(1, F(1) * F(2));
        FS(2, F(3) * F(2));
        FU(1) = fctiw_bits(F(1), 1);
        FS(2, F(3) - F(2));
        st64(base, sp + 136, FU(1));
        R(0) = gm_u32(sp + 140);
        FS(1, F(0) * F(2));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 116, R(0));
        FU(2) = fctiw_bits(F(1), 1);
        FU(1) = ld64(base, sp + 112);
        st64(base, sp + 128, FU(2));
        FS(4, F(1) - F(6));
        R(0) = gm_u32(sp + 132);
        FU(1) = fctiw_bits(F(4), 1);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 124, R(0));
        st64(base, sp + 152, FU(1));
        FU(1) = ld64(base, sp + 120);
        R(0) = gm_u32(sp + 156);
        FS(1, F(1) - F(6));
        R(0) = (R(0) & 1) ^ 0x80000000u;
        gm_set_u32(sp + 116, R(0));
        FU(3) = fctiw_bits(F(1), 1);
        FU(2) = ld64(base, sp + 112);
        st64(base, sp + 144, FU(3));
        FS(2, F(2) - F(6));
        R(0) = gm_u32(sp + 148);
        FS(4, F(4) - F(2));
        R(0) = (R(0) & 1) ^ 0x80000000u;
        gm_set_u32(sp + 124, R(0));
        FU(2) = fctiw_bits(F(4), 1);
        FU(3) = ld64(base, sp + 120);
        STFS(sp + 60, 4);
        FS(3, F(3) - F(6));
        st64(base, sp + 168, FU(2));
        R(0) = gm_u32(sp + 172);
        FS(1, F(1) + F(3));
        gm_set_u32(sp + 124, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 116, R(0));
        FU(3) = ld64(base, sp + 120);
        FU(2) = ld64(base, sp + 112);
        FS(5, F(3) - F(6));
        FS(4, F(2) - F(6));
        FU(3) = fctiw_bits(F(5), 1);
        FU(2) = fctiw_bits(F(4), 1);
        st64(base, sp + 176, FU(3));
        st64(base, sp + 184, FU(2));
        R(3) = gm_u32(sp + 180);
        R(0) = gm_u32(sp + 188);
        R(3) = rotl32(R(3), 2) & 0xC;
        R(0) = rotl32(R(0), 2) & 0xC;
        R(3) = gm_u32(R(4) + R(3));
        R(0) = gm_u32(R(4) + R(0));
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 124, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 116, R(0));
        FU(3) = ld64(base, sp + 120);
        FU(2) = ld64(base, sp + 112);
        FS(3, F(3) - F(6));
        FS(2, F(2) - F(6));
        FS(6, F(5) + F(3));
        FS(5, F(4) + F(2));
        STFS(sp + 88, 6);
        STFS(sp + 92, 5);
        FS(4, F(28) - F(29));
        LFS(2, R(31) + MCR_1);
        FS(7, F(0) * F(5));
        STFS(sp + 104, 2);
        FS(2, F(0) * F(6));
        R(0) = gm_u16(R(30) + SCR_FLAGS);
        FU(4) = FU(4) & ~0x8000000000000000ull;
        R(0) = R(0) | 1;
        FS(3, F(31) - F(30));
        STFS(sp + 52, 7);
        F(0) = frsp(F(4));
        STFS(sp + 48, 2);
        FU(3) = FU(3) & ~0x8000000000000000ull;
        STFS(sp + 80, 2);
        FS(0, F(0) / F(6));
        STFS(sp + 12, 7);
        gm_set_u16(R(30) + SCR_FLAGS, (uint16_t)R(0));
        STFS(R(30) + SCR_180, 1);
        STFS(sp + 96, 0);
        F(3) = frsp(F(3));
        FS(0, F(3) / F(5));
        STFS(sp + 100, 0);
    } else {
        /* 4:3: the screen at the 4:3 mode's size, scaled to the window */
        FS(2, F(28) - F(29));
        LFS(4, sp + 76);
        FS(1, F(31) - F(30));
        LFS(3, sp + 72);
        LFS(0, R(31) + MCR_HALF);
        FU(2) = FU(2) & ~0x8000000000000000ull;
        FU(5) = FU(1) & ~0x8000000000000000ull;
        LFS(1, R(31) + MCR_1);
        FS(6, F(0) * F(4));
        STFS(sp + 40, 3);
        F(2) = frsp(F(2));
        F(7) = frsp(F(5));
        FS(5, F(0) * F(3));
        STFS(sp + 44, 4);
        FS(2, F(2) / F(3));
        STFS(sp + 88, 3);
        STFS(sp + 92, 4);
        STFS(sp + 104, 1);
        STFS(sp + 32, 5);
        STFS(sp + 36, 6);
        FS(0, F(7) / F(4));
        STFS(sp + 96, 2);
        STFS(sp + 16, 5);
        STFS(sp + 28, 6);
        STFS(sp + 100, 0);
    }
    /* the screen's size and scale, camera 1 (eye (0, 0, 100) .. up) and the ortho volume */
    LFS(4, R(31) + MCR_0);
    R(3) = R(30) + MC_CAM2;
    LFS(0, R(31) + MCR_100);
    R(0) = gm_u16(R(30) + SCR_FLAGS);
    FS(3, F(4) - F(0));
    LFS(9, sp + 88);
    LFS(8, sp + 92);
    R(0) = R(0) | 1;
    LFS(7, sp + 96);
    LFS(6, sp + 100);
    LFS(5, sp + 104);
    LFS(2, R(30) + MC_UP + 0);
    LFS(1, R(30) + MC_UP + 4);
    LFS(0, R(30) + MC_UP + 8);
    STFS(R(30) + SCR_SIZE_X, 9);
    gm_set_u16(R(30) + SCR_FLAGS, (uint16_t)R(0));
    STFS(R(30) + SCR_SIZE_Y, 8);
    STFS(R(30) + SCR_SCALE_X, 7);
    STFS(R(30) + SCR_SCALE_Y, 6);
    STFS(R(30) + SCR_SCALE_Z, 5);
    STFS(R(30) + MC_CAM2_EYE + 0, 4);    /* eye (0, 0, 0) */
    STFS(R(30) + MC_CAM2_EYE + 4, 4);
    STFS(R(30) + MC_CAM2_EYE + 8, 4);
    STFS(R(30) + MC_CAM2_EYE + 12, 4);   /* target (0, 0, -100) */
    STFS(R(30) + MC_CAM2_EYE + 16, 4);
    STFS(R(30) + MC_CAM2_EYE + 20, 3);
    STFS(R(30) + MC_CAM2_EYE + 24, 2);   /* up: the 3D camera's */
    STFS(R(30) + MC_CAM2_EYE + 28, 1);
    STFS(R(30) + MC_CAM2_EYE + 32, 0);
    lo_vcall(GM_PASS, 0x80915F50u, R(30) + MC_CAM2, CAM_VT_UPDATE);
    LFS(2, R(31) + MCR_0);
    LFS(1, SCREEN_H);
    R(3) = R(30) + MC_ORTHO;
    FU(3) = FU(2);
    FU(4) = FU(1);
    BL(0x80915F6Cu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
}
/* 0x80915FB0 (by use): both cameras and the screen to their nw4r cameras (the parameter's, 1) */
static void mc_assign(GM_CTX) {
    I2_FN(0x80915FB0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + MC_CAM_ID);
    BL(0x80915FCCu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(31) + MC_CAM; R(4) = sp + 16;
    BL(0x80915FDCu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    R(0) = gm_u32(sp + 16);
    R(3) = R(31) + MC_SCREEN;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    lo_vcall(GM_PASS, 0x80915FFCu, R(31) + SCR_VTABLE, SCR_VT_SET_CAMERA);
    R(3) = 1;
    BL(0x80916004u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + MC_ORTHO; R(4) = sp + 12;
    lo_vcall(GM_PASS, 0x80916020u, R(31) + MC_ORTHO, ORTHO_VT_SET_CAMERA);
    R(3) = R(31) + MC_CAM2; R(4) = sp + 12;
    BL(0x8091602Cu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}
/* 0x80916040: the deleting destructor (vtable + 0x48) */
static void mc_dtor(GM_CTX) {
    I2_FN(0x80916040u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = 0; BL(0x8091606Cu, __dt__7dBase_cFv_8006C490);
        lo_dtor_free(GM_PASS, 0x8091607Cu);
    }
    R(3) = R(30);
}
/* 0x809160A0: the unit's static init - its static object built and registered */
static void mc_sinit(GM_CTX) {
    I2_FN(0x809160A0u);
    NV_R(31, 0x809A0000u);
    R(3) = MC_STATIC; BL(0x809160BCu, hle_fn_2_1A7FA0);
    R(4) = 0x80910000u; R(5) = 0x809A0000u;
    R(3) = MC_STATIC; R(4) = MC_STATIC_DTOR; R(5) = MC_STATIC_REC;
    BL(0x809160D4u, __register_global_object_8076D820);
}

/* ================================================================== daDTest_c (DTEST) */
/* 0x80932F70: the profile's build: new daDTest_c (the constructor inlined) */
static void dt_build(GM_CTX) {
    I2_FN(0x80932F70u);
    R(3) = DT_SIZE; BL(0x80932F94u, hle_AllocateMemoryBlock);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(29, R(3));
    if (!none) {
        BL(0x80932FA4u, hle___ct__13dStageActor_cFv);
        R(4) = DT_VTABLE; R(3) = R(29) + DT_ALLOCATOR;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80932FB8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + DT_ALLOCATOR + 28, R(30));
        R(3) = R(29) + DT_MDL; BL(0x80932FC8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + DT_FANM);
        R(3) = R(28); BL(0x80932FD4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80950000u; NV_R(31, 0x80330000u);
        R(3) = FANM_VTABLE;
        gm_set_u32(R(28), R(3));
        NV_R(31, BANM_VTABLE);
        gm_set_u32(R(29) + DT_ANM_PAT, R(31));        /* anmTexPat_c: its banm_c base */
        R(3) = R(29) + DT_ANM_PAT + 12;
        gm_set_u32(R(29) + DT_ANM_PAT + 4, R(30));
        gm_set_u32(R(29) + DT_ANM_PAT + 8, R(30));
        BL(0x80932FFCu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u; R(3) = ANM_PAT_VTABLE;
        gm_set_u32(R(29) + DT_ANM_PAT, R(3));
        R(3) = R(29) + DT_MDL2;
        gm_set_u32(R(29) + DT_ANM_PAT + 40, R(30));
        BL(0x80933014u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + DT_ANM_SRT, R(31));        /* anmTexSrt_c: the same */
        R(3) = R(29) + DT_ANM_SRT + 12;
        gm_set_u32(R(29) + DT_ANM_SRT + 4, R(30));
        gm_set_u32(R(29) + DT_ANM_SRT + 8, R(30));
        BL(0x80933028u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u; R(3) = ANM_SRT_VTABLE;
        gm_set_u32(R(29) + DT_ANM_SRT, R(3));
        gm_set_u32(R(29) + DT_1216, R(30));
    }
    R(3) = R(29);
}
/* 0x80933060: daDTest_c::create (vtable + 0x8) - not until the course is ready; the heap made
   (64 KB from the current heap, "daDTest_c::m_allocator"), createModel, the heap adjusted */
static void dt_create(GM_CTX) {
    I2_FN(0x80933060u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DT_READY);
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
    R(5) = gm_u32(EGG_CUR_HEAP); R(6) = DT_ALLOCATOR_NAME;
    R(4) = DT_HEAP_SIZE; R(7) = 32; R(8) = 0; R(3) = R(3) + DT_ALLOCATOR;
    BL(0x809330B0u, hle_fn_8016A960);
    R(3) = R(31); BL(0x809330B8u, hle_fn_2_1C59E0);
    R(3) = R(31) + DT_ALLOCATOR; BL(0x809330C0u, hle_fn_8016A9B0);
    R(3) = 1;
}
/* 0x809330E0: daDTest_c::execute (vtable + 0x20) - the static scale and angle, the matrix */
static void dt_execute(GM_CTX) {
    I2_FN(0x809330E0u);
    R(4) = DT_STATIC;
    LFS(2, R(4) + DTS_SCALE + 8);
    LFS(1, R(4) + DTS_SCALE + 4);
    LFS(0, R(4) + DTS_SCALE + 0);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 1);
    STFS(R(3) + AC_SCALE_Z, 2);
    R(0) = (uint32_t)gm_s16(R(4) + DTS_ANGLE_Y);
    gm_set_u16(R(3) + AC_ANGLE_Y, (uint16_t)R(0));
    BL(0x80933118u, hle_fn_2_1C59F0);
    R(3) = 1;
}
/* 0x80933130: daDTest_c::draw (vtable + 0x2C): nothing */
static void dt_draw(GM_CTX) { R(3) = 1; }
/* 0x80933140: daDTest_c::doDelete (vtable + 0x14) - the heap freed if it was made */
static void dt_doDelete(GM_CTX) {
    I2_FN(0x80933140u);
    NV_R(31, R(3));
    BL(0x80933158u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + DT_ALLOC_HEAP_SIZE);
    if (CMPU(R(0), R(3)) != 0) { R(3) = R(31) + DT_ALLOCATOR; BL(0x8093316Cu, hle_fn_8016A880); }
    R(3) = 1;
}
/* 0x80933190 (by use): createModel - nothing loaded */
static void dt_createModel(GM_CTX) { R(3) = 1; }
/* 0x809331A0 (by use): the matrix - the position plus the static offset, the angle (YXZ); the
   background parameters' values read into locals and not used */
static void dt_calc(GM_CTX) {
    I2_FN(0x809331A0u);
    const gptr sp = gm_frame_sp;
    R(4) = DT_STATIC;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(4) + DTS_OFFSET + 8);
    LFS(2, R(3) + AC_POS_Y);
    FS(3, F(1) + F(0));
    LFS(0, R(4) + DTS_OFFSET + 4);
    LFS(1, R(3) + AC_POS_X);
    FS(2, F(2) + F(0));
    LFS(0, R(4) + DTS_OFFSET + 0);
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    FS(1, F(1) + F(0));
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 20, (uint16_t)R(6));
    R(3) = R(3) + AC_MATRIX;
    gm_set_u16(sp + 22, (uint16_t)R(5));
    gm_set_u16(sp + 24, (uint16_t)R(0));
    STFS(sp + 52, 1);
    STFS(sp + 56, 2);
    STFS(sp + 60, 3);
    BL(0x8093320Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + AC_MATRIX;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, (uint16_t)R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, (uint16_t)R(7));
    gm_set_u16(sp + 8, (uint16_t)R(0));
    BL(0x80933238u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = 0x80430000u;
    R(5) = gm_u32(BG_PARAM_P);
    if (CMPS(R(5), 0) == 0) return;
    R(4) = 0x80940000u;
    LFS(1, R(5) + 64);
    LFS(0, DT_RO + 0);
    R(3) = 0x80940000u;
    LFS(3, R(5) + 68);
    FS(2, F(0) * F(1));
    LFS(4, R(5) + 56);
    FS(1, F(0) * F(3));
    LFS(3, R(5) + 60);
    LFS(0, DT_RO + 4);
    FS(2, F(2) + F(4));
    FS(1, F(3) - F(1));
    STFS(sp + 48, 0);
    STFS(sp + 52, 2);
    STFS(sp + 32, 1);
}
/* 0x809332A0: the deleting destructor (vtable + 0x48) */
static void dt_dtor(GM_CTX) {
    I2_FN(0x809332A0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = -1; R(3) = R(3) + DT_ANM_SRT; BL(0x809332D0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + DT_MDL2; R(4) = -1; BL(0x809332DCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + DT_ANM_PAT; R(4) = -1; BL(0x809332E8u, hle___dt__Q23m3d11anmTexPat_cFv);
        {   const uint32_t a = R(30); R(3) = a + DT_FANM; ctx->xer_ca = R(3) < a; }    /* (addic.) */
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) { R(4) = 0; BL(0x809332F8u, hle___dt__Q23m3d6fanm_cFv); }
        R(3) = R(30) + DT_MDL; R(4) = -1; BL(0x80933304u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + DT_ALLOCATOR; R(4) = -1; BL(0x80933310u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30); R(4) = 0; BL(0x8093331Cu, hle___dt__13dStageActor_cFv);
        lo_dtor_free(GM_PASS, 0x8093332Cu);
    }
    R(3) = R(30);
}
static void lo_selftest(GM_CTX);          /* (below: RT_GM_SELFTEST=leftovers) */
/* 0x80933350: the unit's static init (in .ctors: at the module's link) - the statics, once */
static void dt_sinit(GM_CTX) {
    GM_FRAME(80);
    const gptr sp = gm_frame_sp;
    R(4) = 0x809A0000u;
    R(5) = DT_RO;
    R(0) = (uint32_t)(int8_t)gm_u8(DT_STATIC_GUARD);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(3) = DT_STATIC;
    LFS(4, R(5) + 12);                   /* 0 */
    LFS(5, R(5) + 8);                    /* 1 */
    LFS(3, R(5) + 16);                   /* 100 */
    R(0) = 1;
    LFS(2, R(5) + 20);                   /* -100 */
    LFS(1, R(5) + 24);                   /* 50 */
    LFS(0, R(5) + 28);                   /* -50 */
    /* each vector to the frame first (the constructor's temporary), then to its static */
    static const struct { uint8_t sp, x, y, z; } v[6] = {
        { 68, 5, 5, 5 }, { 56, 4, 4, 3 }, { 44, 2, 1, 4 }, { 32, 3, 1, 4 }, { 20, 2, 0, 4 }, { 8, 3, 0, 4 },
    };
    static const uint8_t at[6] = { DTS_SCALE, DTS_OFFSET, DTS_VEC_A, DTS_VEC_B, DTS_VEC_C, DTS_VEC_D };
    for (int i = 0; i < 6; i++) {
        STFS(sp + v[i].sp + 0, v[i].x); STFS(sp + v[i].sp + 4, v[i].y); STFS(sp + v[i].sp + 8, v[i].z);
        STFS(R(3) + at[i] + 0, v[i].x); STFS(R(3) + at[i] + 4, v[i].y); STFS(R(3) + at[i] + 8, v[i].z);
    }
    gm_set_u8(DT_STATIC_GUARD, (uint8_t)R(0));
}

/* ================================================================== daWmTest_c (WM_TEST, WM_TEST2) */
/* 0x80933430 / 0x80933490: the profiles' builds (the same): new daWmTest_c */
static void wt_build(GM_CTX, uint32_t at) {
    I2_FN(at); /* FNADDR 0x80933430 0x80933490 */
    R(3) = WT_SIZE; BL(at + 0x18, hle_AllocateMemoryBlock);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        BL(at + 0x28, hle_fn_800F2710);
        R(4) = WT_VTABLE; R(3) = R(31) + WT_ALLOCATOR;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(at + 0x3C, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(31) + WT_MDL_MNG; R(4) = 0;
        BL(at + 0x48, __ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e_800D6CC0);
    }
    R(3) = R(31);
}
/* 0x809334F0: daWmTest_c::create (vtable + 0x8) - at the origin, the model */
static void wt_create(GM_CTX) {
    I2_FN(0x809334F0u);
    R(4) = 0x80940000u;
    LFS(0, WT_RO + WTR_0);
    STFS(R(3) + AC_POS_X, 0);
    STFS(R(3) + AC_POS_Y, 0);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x80933514u, hle_fn_2_1C5D80);
    R(3) = 1;
}
/* 0x80933530 (by use): the player model - player 1's character and power-up, an animation */
static void wt_initModel(GM_CTX) {
    I2_FN(0x80933530u);
    R(4) = PY_MODE; R(5) = PY_TYPE; R(6) = 0;
    NV_R(31, WT_RO);
    NV_R(30, R(3));
    R(3) = R(3) + WT_MDL_MNG;
    R(0) = gm_u32(R(5));
    R(0) = LSL2(R(0));
    R(0) = gm_u32(R(4) + R(0));
    R(4) = 0;
    R(5) = R(0) & 0xFF;
    BL(0x8093357Cu, create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e_800D6DF0);
    R(3) = gm_u32(R(30) + WT_MDL);
    R(4) = WT_ANM;
    LFS(1, R(31) + WTR_ANM_RATE);
    LFS(2, R(31) + WTR_ANM_BLEND);
    LFS(3, R(31) + WTR_0);
    lo_vcall(GM_PASS, 0x809335A0u, R(3), PYMDL_VT_SET_ANM);
}
/* 0x809335C0: daWmTest_c::execute (vtable + 0x20) - turn; WM_TEST2 stands back and larger */
static void wt_execute(GM_CTX) {
    I2_FN(0x809335C0u);
    R(5) = WT_RO;
    LFS(4, R(5) + WTR_0);
    LFS(3, R(5) + WTR_X);
    LFS(1, R(5) + WTR_X_SCALE);
    FS(2, F(3) - F(4));
    LFS(0, R(5) + WTR_SCALE);
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    FS(1, F(1) * F(2));
    CMPU(R(0), WT_PROF_2);
    R(0) = R(4) + WT_TURN;
    gm_set_u16(R(3) + AC_ANGLE_Y, (uint16_t)R(0));
    FS(3, F(3) - F(1));
    STFS(R(3) + AC_POS_Y, 4);
    STFS(R(3) + AC_POS_Z, 4);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_POS_X, 3);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {                /* (the compare above: WM_TEST2) */
        LFS(1, R(5) + WTR_2_Y);
        LFS(0, R(5) + WTR_2_SCALE);
        FS(2, F(4) - F(1));
        LFS(1, R(5) + WTR_2_Z);
        STFS(R(3) + AC_POS_X, 3);
        STFS(R(3) + AC_POS_Y, 2);
        STFS(R(3) + AC_POS_Z, 1);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        STFS(R(3) + AC_SCALE_Z, 0);
    }
    R(3) = R(3) + WT_MDL_MNG;
    BL(0x80933650u, hle_play__11dPyMdlMng_cFv);
    R(3) = 1;
}
/* 0x80933670: vtable + 0x50 (by use: dWmActor_c's model draw) - the model at the position,
   angle and scale, drawn */
static void wt_draw(GM_CTX) {
    I2_FN(0x80933670u);
    const gptr sp = gm_frame_sp;
    R(4) = sp + 28; R(5) = sp + 8; R(6) = sp + 16;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2); STFS(sp + 32, 1); STFS(sp + 36, 0);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    STFS(sp + 16, 2); STFS(sp + 20, 1); STFS(sp + 24, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X); gm_set_u16(sp + 8, (uint16_t)R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y); gm_set_u16(sp + 10, (uint16_t)R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = R(3) + WT_MDL_MNG;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    BL(0x809336E0u, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
    R(3) = R(31) + WT_MDL_MNG;
    BL(0x809336E8u, hle_draw__11dPyMdlMng_cFv);
}
/* 0x80933700: daWmTest_c::doDelete (vtable + 0x14) */
static void wt_doDelete(GM_CTX) { R(3) = 1; }
/* 0x80933710: the deleting destructor (vtable + 0x48) */
static void wt_dtor(GM_CTX) {
    I2_FN(0x80933710u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = -1; R(3) = R(3) + WT_MDL_MNG; BL(0x80933740u, hle___dt__11dPyMdlMng_cFv);
        R(3) = R(30) + WT_ALLOCATOR; R(4) = -1; BL(0x8093374Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30); R(4) = 0; BL(0x80933758u, hle_fn_800F2770);
        lo_dtor_free(GM_PASS, 0x80933768u);
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
/* dMdCamera_c */
GM_HLE_INT (fn_2_1A7FF0, 0, 0)                  { mc_build(GM_PASS); }
GM_HLE_INT (fn_2_1A8020, A(0), MC_SIZE)         { mc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1A8120, A(0), MC_SIZE)         { mc_create(GM_PASS); }
GM_HLE_INT (fn_2_1A8220, A(0), MC_SIZE)         { mc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A8250, A(0), MC_SIZE)         { mc_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A82C0, A(0), MC_SIZE)         { mc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1A8320, A(0), MC_SIZE)         { mc_setpos(GM_PASS); }
GM_HLE_VOID(fn_2_1A8390, A(0), MC_SIZE)         { mc_calc(GM_PASS); }
GM_HLE_VOID(fn_2_1A8800, A(0), MC_SIZE)         { mc_assign(GM_PASS); }
GM_HLE_INT (fn_2_1A8890, A(0), MC_SIZE)         { mc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1A88F0, MC_STATIC, 4, MC_STATIC_REC, 12) { mc_sinit(GM_PASS); }
/* daDTest_c */
GM_HLE_INT (fn_2_1C57C0, 0, 0)                  { dt_build(GM_PASS); }
GM_HLE_INT (fn_2_1C58B0, A(0), DT_SIZE)         { dt_create(GM_PASS); }
GM_HLE_INT (fn_2_1C5930, A(0), DT_SIZE)         { dt_execute(GM_PASS); }
GM_HLE_INT (fn_2_1C5980, A(0), DT_SIZE)         { dt_draw(GM_PASS); }
GM_HLE_INT (fn_2_1C5990, A(0), DT_SIZE)         { dt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1C59E0, A(0), DT_SIZE)         { dt_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_1C59F0, A(0), DT_SIZE)         { dt_calc(GM_PASS); }
GM_HLE_INT (fn_2_1C5AF0, A(0), DT_SIZE)         { dt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1C5BA0, DT_STATIC, DT_STATIC_LEN, DT_STATIC_GUARD, 1) { lo_selftest(GM_PASS); dt_sinit(GM_PASS); }
/* daWmTest_c */
GM_HLE_INT (fn_2_1C5C80, 0, 0)                  { wt_build(GM_PASS, 0x80933430u); }
GM_HLE_INT (fn_2_1C5CE0, 0, 0)                  { wt_build(GM_PASS, 0x80933490u); }
GM_HLE_INT (fn_2_1C5D40, A(0), WT_SIZE)         { wt_create(GM_PASS); }
GM_HLE_VOID(fn_2_1C5D80, A(0), WT_SIZE)         { wt_initModel(GM_PASS); }
GM_HLE_INT (fn_2_1C5E10, A(0), WT_SIZE)         { wt_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1C5EC0, A(0), WT_SIZE)         { wt_draw(GM_PASS); }
GM_HLE_INT (fn_2_1C5F50, A(0), WT_SIZE)         { wt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1C5F60, A(0), WT_SIZE)         { wt_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=leftovers)
   The functions that work on the object alone: the empty ones (daDTest_c's draw and createModel,
   daWmTest_c's doDelete), daDTest_c's execute and its matrix (the statics, PSMTXTrans and
   applyRotationYXZ on the object; the background parameters' pointer read) and daWmTest_c's
   execute without its model's play (not here: it needs a model) - over a scratch object with
   random contents; run once from the DTEST unit's static init (at the module's link, every run).
   Not here: the builds, constructors and destructors, the camera's functions (they need the
   movie scene, the cameras and the screen), the models. */
#define LO_SCRATCH          0x80380000u
#define LO_SCRATCH_LEN      0x500       /* (the larger class, daDTest_c's 1,224 bytes, rounded up) */
static const gm_test_t lo_tests[] = {
    GM_TEST(fn_2_1C5980, 0, ""), GM_TEST(fn_2_1C59E0, 0, ""), GM_TEST(fn_2_1C5F50, 0, ""),
    GM_TEST(fn_2_1C5930, 0, ""), GM_TEST(fn_2_1C59F0, 0, ""),
};
static void lo_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < LO_SCRATCH_LEN; a += 4)
        gm_set_u32(LO_SCRATCH + a, gm_rand() % 2 ? gm_rand() & 0xFFFF : 0x40000000u + (gm_rand() & 0x00FFFFFFu));
}
static void lo_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("leftovers")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { LO_SCRATCH, LO_SCRATCH_LEN };
    const gm_selftest_t t = { "leftovers", lo_tests, (int)(sizeof lo_tests / sizeof *lo_tests), 300, r, 1, lo_randomize, NULL };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
