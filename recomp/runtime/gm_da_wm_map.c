/* gm_da_wm_map.c - daWmMap_c, the world map actor, and daWmManta_c (by use: the manta of the
 * sea map, WM_MANTA) in its unit (d_basesNP, linked 0x808DE630-0x808E370C; daWmMap_c's DOL functions
 * are in gm_wm_map.c): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_wm-map-sub.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * daWmMap_c (WM_MAP, 0x6C510 bytes; vtable 0x80984938): the world's maps - their point data
 * (dCsvData_c, + 13204), model data and dWmConnect_c (gm_wm_map.c) -, the map models, a table of three
 * member functions at 0x809849A8. daWmManta_c (WM_MANTA, 552 bytes; vtable 0x80984630): a
 * dWmDemoActor_c. No upstream source: named by the profiles (dProf_getName), the vtables and by use.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos; jump tables as switches over CTR's case address, forward jumps out of loops
 * as flags), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives.
 * Names (wm-names): every function named by use (from NSMBW-Decomp where it has one); a comment
 * that starts "probably" reads the function's calls and fields, not every branch of it. The
 * main this-fields are #defines (AC_ / DA_ as gm_wm_demo_actor.c names them, the class's own by use).
 */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OBJ_SIZE            0x1F000     /* (daWmMap_c: what the verify can keep of it) */
#define MA_SIZE             552         /* daWmManta_c */
#define MP_ALLOC_SIZE       0x6C510     /* daWmMap_c */
/* the constants (r2), addresses and fields the bodies use */
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define D_80377C48          0x80377C48u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042CF6C          0x8042CF6Cu /* (by use) */
#define D_8042CF84          0x8042CF84u /* (by use) */
#define D_809A0834          0x809A0834u /* (by use) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance */
#define F_0                 0x8093CA20u /* 0f */
#define F_1                 0x8093CA1Cu /* 1f */
#define F_1_8               0x8093CA00u /* 1.8f */
#define F_250               0x8093CA04u /* 250f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance */
#define WCAMERA_P           0x8042A284u /* dWCamera_c::m_instance */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define WM_SCENE_NO         0x8042A24Eu /* u8 dScWMap_c::m_SceneNo */
#define WM_WORLD_NO         0x8042A24Du /* u8 dScWMap_c::m_WorldNo */

/* the fields: dBaseActor_c / dWmDemoActor_c's (named as gm_wm_demo_actor.c names them) and the
   class's own, by use (wm-names) */
#define AC_VTABLE           96          /* (dBase_c's vtable pointer) */
#define AC_POS              172         /* mVec3_c mPos */
#define AC_SCALE            220         /* mVec3_c mScale */
#define AC_ANG_X            256         /* s16 mAngle.x (.y + 2, .z + 4) */
#define AC_ANG_Y            258         /* s16 mAngle.y */
#define DA_CUT_END          313         /* bool dWmDemoActor_c::mIsCutEnd */
#define NL_COUNT            160         /* a name list (16 x 10 bytes): its count */
#define NL_CUR              164         /* ..its current entry (by use) */
#define MA_STATE            548         /* the state: an index into the table at 0x8093CA08 (by use) */
#define MP_OPEN_A           12672       /* the routes the course just cleared opens: a name list (by use) */
#define MP_OPEN_C           13008       /* the third: the animations started (by use) */
#define MP_MODE             13176       /* the mode: 0 start, 1 demo (the table at 0x8093CA28, by use) */
#define MP_OPENING          13180       /* 1 while the opening plays (by use) */
#define MP_OPEN_FLAG        13188       /* u8 (by use) */
#define MP_WORLD            13192       /* the world (by use) */
#define MP_CUR_IDX          13196       /* int currIdx: the current map (NSMBW-Decomp) */
#define MP_MAP_COUNT        13200       /* the number of maps (by use) */

/* 0x808DE630: the profile's build (WM_MANTA): new daWmManta_c (552 bytes) */
static void ma_build(GM_CTX) {
    I2_FN(0x808DE630u);
    R(3) = 552;
    BL(0x808DE644u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808DE650u, hle_fn_2_170EB0);
    }
}

/* 0x808DE660: daWmManta_c::daWmManta_c (by use): dWmDemoActor_c(), the vtable, the heap allocator, the model */
static void ma_ctor(GM_CTX) {
    I2_FN(0x808DE660u);
    NV_R(31, R(3));
    BL(0x808DE678u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 17968;
    gm_set_u32(R(31) + AC_VTABLE, R(4));
    BL(0x808DE68Cu, hle___ct__16dHeapAllocator_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x808DE69Cu, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808DE6BCu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808DE6E0: daWmManta_c's destructor (this, flags) */
static void ma_dtor(GM_CTX) {
    I2_FN(0x808DE6E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 488;
        BL(0x808DE71Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = -1;
        BL(0x808DE728u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 392;
        R(4) = -1;
        BL(0x808DE734u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808DE748u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808DE754u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808DE760u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DE770u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808DE790: daWmManta_c::create (vtable) */
static void ma_create(GM_CTX) {
    I2_FN(0x808DE790u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808DE7A8u, hle_fn_2_171120);
    R(4) = 0x80940000u;
    LFS(3, R(31) + AC_POS);
    LFS(2, R(31) + AC_POS + 4);
    R(3) = R(31);
    LFS(1, R(31) + AC_POS + 8);
    LFS(0, F_250);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808DE7D4u, hle_fn_2_171290);
    R(3) = R(31);
    R(4) = R(31) + 424;
    BL(0x808DE7E0u, hle_fn_2_1711D0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808DE800: daWmManta_c::execute (vtable) */
static void ma_execute(GM_CTX) {
    I2_FN(0x808DE800u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808DE828u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + AC_VTABLE);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DE844u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + MA_STATE);
    R(4) = 0x80940000u;
    R(4) = R(4) - 13816;
    R(3) = R(30);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808DE860u, __ptmf_scall_802DCBFC);
    R(3) = R(30);
    R(4) = R(30) + 424;
    BL(0x808DE870u, hle_fn_2_1711D0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808DE890: daWmManta_c::draw (vtable) */
static void ma_draw(GM_CTX) {
    I2_FN(0x808DE890u);
    { uint32_t ea_ = R(3) + 424; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DE8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808DE8C0: daWmManta_c::doDelete (vtable) */
static void ma_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808DE8D0: the model "togezo" (g3d/togezo.brres) on a frame heap (by use) */
static void ma_createModel(GM_CTX) {
    I2_FN(0x808DE8D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808DE904u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 17940;
    R(4) = R(31) + 17960;
    R(3) = R(3) + 4;
    BL(0x808DE924u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 420, R(3));
    R(3) = R(30) + 420;
    R(4) = R(31) + 17960;
    BL(0x808DE934u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 424;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808DE954u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 424;
    BL(0x808DE95Cu, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808DE964u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x808DE980: (this, model): the model's matrix from the position and angle, its scale, calcWorld (by use) */
static void ma_calcModel(GM_CTX) {
    I2_FN(0x808DE980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(3, R(3) + AC_POS + 8);
    LFS(2, R(3) + AC_POS + 4);
    LFS(1, R(3) + AC_POS);
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANG_X));
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANG_Y));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANG_X + 4));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808DE9D4u, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808DEA00u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x808DEA0Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + 220;
    BL(0x808DEA18u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808DEA24u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808DEA40: the scale 1.8 each way, then the wait state (by use) */
static void ma_initScale(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, F_1_8);
    STFS(R(3) + AC_SCALE, 0);
    STFS(R(3) + AC_SCALE + 4, 0);
    STFS(R(3) + AC_SCALE + 8, 0);
    hle_fn_2_1712B0(ctx, base); return;
}

/* 0x808DEA60: the state (+ 548) 0: the wait (its table at 0x8093CA08) (by use) */
static void ma_setStateWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + MA_STATE, R(0));
}

/* 0x808DEA70: the wait state (empty) (by use) */
static void ma_stateWait(GM_CTX) {
    return;
}

/* 0x808DEA80: daWmManta_c::processCutsceneCommand (vtable) */
static void ma_processCutsceneCommand(GM_CTX) {
    if (CMPS(R(4), -1) == 0) return;
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808DEA98: (empty; no reference to it found) (by use) */
static void ma_empty(GM_CTX) {
    return;
}

/* 0x808DEAA0: the map's model count: 1 if the model "CS_W<world>" exists, otherwise how many of "CS_W<world>a", "..b" .. do (by use) */
static void mp_subMapCount(GM_CTX) {
    I2_FN(0x808DEAA0u);
    gptr sp = gm_frame_sp;
    R(4) = 16;
    R(3) = sp + 32;
    NV_R(31, 0x80430000u);
    NV_R(30, 0x80980000u);
    R(5) = R(30) + 18180;
    R(6) = gm_u8(WM_WORLD_NO);
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808DEAD8u, snprintf_802E16E8);
    R(6) = gm_u8(R(31) - 23987);
    R(3) = sp + 16;
    R(5) = R(30) + 18180;
    R(4) = 16;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808DEAF4u, snprintf_802E16E8);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = R(5) + 18192;
    R(4) = sp + 32;
    R(3) = R(3) + 4;
    BL(0x808DEB10u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x808DEB20u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = R(30) + 97;
        gm_set_u8(sp + 21, (uint8_t)R(0));
        R(3) = sp + 8;
        R(4) = sp + 16;
        gm_set_u8(sp + 22, (uint8_t)R(31));
        BL(0x808DEB50u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, R(30) + 1);
            GM_LOOP(); continue;
        }
        R(3) = R(30);
        return;
    }
}

/* 0x808DEB80: daWmMap_c::GetCurrentWorld (NSMBW-Decomp, unofficial): dScWMap_c::m_WorldNo */
static void mp_GetCurrentWorld(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u8(R(3) - 23987);
}

/* 0x808DEB90: the profile's build (WM_MAP): new daWmMap_c (0x6C510 bytes) */
static void mp_build(GM_CTX) {
    I2_FN(0x808DEB90u);
    R(3) = 0x70000u;
    R(3) = R(3) - 15088;
    BL(0x808DEBA8u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808DEBB4u, hle_fn_2_171420);
    }
}

/* 0x808DEBD0: daWmMap_c::daWmMap_c */
static void mp_ctor(GM_CTX) {
    I2_FN(0x808DEBD0u);
    NV_R(31, R(3));
    BL(0x808DEBE8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 388;
    R(4) = R(4) + 18744;
    gm_set_u32(R(31) + AC_VTABLE, R(4));
    BL(0x808DEBFCu, hle___ct__16dHeapAllocator_cFv);
    R(4) = 0x808E0000u;
    R(5) = 0x800F0000u;
    R(3) = R(31) + 416;
    R(6) = 3064;
    R(4) = R(4) - 4992;
    R(5) = R(5) - 7504;
    R(7) = 4;
    BL(0x808DEC1Cu, __construct_array_802DC9A0);
    R(4) = 0x808E0000u;
    R(5) = 0x800F0000u;
    R(6) = 0x10000u;
    R(3) = R(31) + 13204;
    R(4) = R(4) - 4496;
    R(5) = R(5) + 13568;
    R(6) = R(6) + 25880;
    R(7) = 4;
    BL(0x808DEC40u, __construct_array_802DC9A0);
    R(3) = R(31) + 0x60000u;
    R(4) = 0x808E0000u;
    R(5) = 0x808E0000u;
    R(6) = 16136;
    R(4) = R(4) - 4464;
    R(7) = 4;
    R(5) = R(5) - 4288;
    R(3) = R(3) - 14348;
    BL(0x808DEC64u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808DEC80: a map model's constructor (3064 bytes, four at + 416): its m3d::mdl_c, three allocators, 16 animations of 72 bytes, the member at + 2012 (by use) */
static void mp_mapModel_ctor(GM_CTX) {
    I2_FN(0x808DEC80u);
    R(4) = 0x80320000u;
    R(4) = R(4) - 17480;
    NV_R(30, 0);
    NV_R(29, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 4, R(30));
    R(3) = R(3) + 8;
    BL(0x808DECB8u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(29) + 76, R(30));
    NV_R(31, R(31) - 27176);
    R(3) = R(29) + 84;
    gm_set_u32(R(29) + 72, R(31));
    gm_set_u32(R(29) + 80, R(30));
    BL(0x808DECD4u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80970000u;
    gm_set_u32(R(29) + 112, R(31));
    R(3) = R(3) - 14896;
    gm_set_u32(R(29) + 72, R(3));
    R(3) = R(29) + 124;
    gm_set_u32(R(29) + 116, R(30));
    gm_set_u32(R(29) + 120, R(30));
    BL(0x808DECF4u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 152, R(30));
    R(3) = R(3) - 27368;
    gm_set_u32(R(29) + 112, R(3));
    R(3) = R(29) + 168;
    gm_set_u32(R(29) + 156, R(31));
    gm_set_u32(R(29) + 160, R(30));
    gm_set_u32(R(29) + 164, R(30));
    BL(0x808DED18u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    R(4) = 0x808E0000u;
    R(3) = R(3) - 27272;
    R(5) = 0x808E0000u;
    gm_set_u32(R(29) + 156, R(3));
    R(3) = R(29) + 200;
    R(4) = R(4) - 4736;
    R(5) = R(5) - 4656;
    gm_set_u32(R(29) + 196, R(30));
    R(6) = 72;
    R(7) = 16;
    BL(0x808DED48u, __construct_array_802DC9A0);
    R(4) = 0x80980000u;
    R(3) = R(29);
    R(4) = R(4) + 18880;
    gm_set_u32(R(29) + 2012, R(4));
}

/* 0x808DED80: a map model's animation (72 bytes): its m3d::fanm_c at + 16 (by use) */
static void mp_mapAnm_ctor(GM_CTX) {
    I2_FN(0x808DED80u);
    NV_R(31, R(3) + 16);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x808DEDA4u, hle___ct__Q23m3d6fanm_cFv);
    R(4) = 0x80950000u;
    R(3) = R(30);
    R(4) = R(4) + 5416;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x808DEDD0: its destructor (this, flags) (by use) */
static void mp_mapAnm_dtor(GM_CTX) {
    I2_FN(0x808DEDD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808DEE04u, hle___dt__Q23m3d6fanm_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DEE14u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x808DEE30: the destructor (this, flags) of a map model's member at + 2012 (vtable 0x809849C0) (by use) */
static void mp_mapModelPart_dtor(GM_CTX) {
    I2_FN(0x808DEE30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808DEE58u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x808DEE70: dCsvData_c's constructor, inline (four at + 13204, 91,416 bytes each): the vtable 0x8031BE20, + 12 / + 16 / + 20 cleared (by use) */
static void mp_csvData_ctor(GM_CTX) {
    R(4) = 0x80320000u;
    R(0) = 0;
    R(4) = R(4) - 16864;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
}

/* 0x808DEE90: dWmConnect_c's constructor, inline (four at + 0x5C7F4, 16,136 bytes each): the vtable 0x809849A8, its 192 points of 84 bytes (by use) */
static void mp_connect_ctor(GM_CTX) {
    I2_FN(0x808DEE90u);
    R(6) = 0x80980000u;
    R(4) = 0x808E0000u;
    R(5) = 0x808E0000u;
    R(6) = R(6) + 18856;
    R(4) = R(4) - 4368;
    NV_R(31, R(3));
    R(5) = R(5) - 4352;
    R(7) = 192;
    gm_set_u32(R(3) + 0, R(6));
    R(6) = 84;
    R(3) = R(3) + 4;
    BL(0x808DEED0u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808DEEF0: a dWmConnect_c point's constructor: its vtable 0x809849B4 (by use) */
static void mp_point_ctor(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 18868;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x808DEF00: a dWmConnect_c point's destructor (this, flags) (by use) */
static void mp_point_dtor(GM_CTX) {
    I2_FN(0x808DEF00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808DEF28u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x808DEF40: dWmConnect_c's destructor (this, flags): its points destroyed (by use) */
static void mp_connect_dtor(GM_CTX) {
    I2_FN(0x808DEF40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x808E0000u;
        R(5) = 84;
        R(4) = R(4) - 4352;
        R(6) = 192;
        R(3) = R(3) + 4;
        BL(0x808DEF7Cu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DEF8Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x808DEFB0: daWmMap_c's destructor (this, flags) */
static void mp_dtor(GM_CTX) {
    I2_FN(0x808DEFB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80430000u;
        R(3) = R(3) + 0x60000u;
        R(0) = 0;
        R(4) = 0x808E0000u;
        gm_set_u32(WM_MAP_P, R(0));
        R(4) = R(4) - 4288;
        R(5) = 16136;
        R(6) = 4;
        R(3) = R(3) - 14348;
        BL(0x808DEFFCu, __destroy_arr_802DCA98);
        R(4) = 0x800F0000u;
        R(5) = 0x10000u;
        R(3) = R(30) + 13204;
        R(6) = 4;
        R(4) = R(4) + 13568;
        R(5) = R(5) + 25880;
        BL(0x808DF018u, __destroy_arr_802DCA98);
        R(4) = 0x800F0000u;
        R(3) = R(30) + 416;
        R(4) = R(4) - 7504;
        R(5) = 3064;
        R(6) = 4;
        BL(0x808DF030u, __destroy_arr_802DCA98);
        R(3) = R(30) + 388;
        R(4) = -1;
        BL(0x808DF03Cu, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808DF050u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808DF05Cu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808DF068u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DF078u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808DF0A0: daWmMap_c::create (vtable) */
static void mp_create(GM_CTX) {
    I2_FN(0x808DF0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 24672;
    NV_R(28, 0x80940000u);
    R(4) = R(3) + 0x70000u;
    NV_R(28, R(28) - 13800);
    NV_R(29, R(3));
    LFS(1, R(28) + 4);
    LFS(0, R(28) + 8);
    STFS(sp + 24, 1);
    STFS(sp + 28, 1);
    STFS(sp + 32, 1);
    STFS(R(4) - 15120, 1);
    STFS(R(4) - 15116, 1);
    STFS(R(4) - 15112, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(R(4) - 15108, 1);
    STFS(R(4) - 15104, 1);
    STFS(R(4) - 15100, 1);
    STFS(R(3) + AC_POS, 0);
    STFS(R(3) + AC_POS + 4, 0);
    STFS(R(3) + AC_POS + 8, 0);
    BL(0x808DF10Cu, hle_fn_2_1713D0);
    R(0) = R(3) & 0xFFu;
    gm_set_u32(R(29) + MP_WORLD, R(0));
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_SCENE_NO);
    gm_set_u32(R(29) + MP_CUR_IDX, R(0));
    BL(0x808DF124u, hle_fn_2_1712F0);
    NV_R(31, R(29) + 13204);
    gm_set_u32(R(29) + MP_MAP_COUNT, R(3));
    NV_R(25, R(31));
    NV_R(26, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + MP_MAP_COUNT);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(29) + MP_WORLD);
        R(3) = R(25);
        R(5) = R(26);
        BL(0x808DF148u, hle_fn_800F35A0);
        NV_R(25, R(25) + 0x10000u);
        NV_R(26, R(26) + 1);
        NV_R(25, R(25) + 25880);
    }
    R(4) = 0x80370000u;
    R(3) = R(29) + 388;
    R(5) = gm_u32(D_80377C48);
    R(4) = 0x20000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    BL(0x808DF180u, hle_fn_8016A960);
    NV_R(30, R(29) + 416);
    NV_R(26, R(31));
    NV_R(27, R(30));
    NV_R(24, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + MP_MAP_COUNT);
        if (CMPS(R(24), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(29) + MP_WORLD);
        R(3) = R(27);
        R(5) = R(24);
        BL(0x808DF1A4u, hle_fn_800EE470);
        R(3) = sp + 40;
        R(4) = 0;
        R(5) = 24576;
        BL(0x808DF1B4u, memset_800046B4);
        NV_R(23, 0);
        NV_R(22, 0);
        for (;;) {
            R(0) = rotl32(R(23), 2) & 0xFFFFFFFCu;
            NV_R(25, sp + 40);
            NV_R(25, R(25) + R(0));
            NV_R(21, 0);
            for (;;) {
                R(3) = R(26);
                R(5) = R(22);
                R(4) = 1;
                BL(0x808DF204u, hle_fn_800F5770);
                if (CMPS(R(21), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(26);
                R(5) = R(22);
                R(6) = R(21);
                R(4) = 1;
                BL(0x808DF1E4u, hle_fn_800F5730);
                gm_set_u32(R(25) + 0, R(3));
                NV_R(25, R(25) + 4);
                NV_R(23, R(23) + 1);
                NV_R(21, R(21) + 1);
            }
            R(0) = rotl32(R(23), 2) & 0xFFFFFFFCu;
            NV_R(25, sp + 40);
            NV_R(25, R(25) + R(0));
            NV_R(21, 0);
            for (;;) {
                R(3) = R(26);
                R(5) = R(22);
                R(4) = 0;
                BL(0x808DF254u, hle_fn_800F5770);
                if (CMPS(R(21), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(26);
                R(5) = R(22);
                R(6) = R(21);
                R(4) = 0;
                BL(0x808DF234u, hle_fn_800F5730);
                gm_set_u32(R(25) + 0, R(3));
                NV_R(25, R(25) + 4);
                NV_R(23, R(23) + 1);
                NV_R(21, R(21) + 1);
            }
            NV_R(22, R(22) + 1);
            if (CMPS(R(22), 192) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(27);
        R(6) = R(23);
        R(4) = R(29) + 388;
        R(5) = sp + 40;
        R(7) = R(29) + 172;
        BL(0x808DF280u, hle_fn_800EE4D0);
        R(3) = R(27);
        BL(0x808DF288u, hle_fn_800EFC70);
        R(3) = R(27);
        BL(0x808DF290u, hle_fn_800EFB50);
        NV_R(26, R(26) + 0x10000u);
        NV_R(24, R(24) + 1);
        NV_R(26, R(26) + 25880);
        NV_R(27, R(27) + 3064);
    }
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(29) + 388;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = 0;
    BL(0x808DF2C4u, hle_fn_800F2390);
    R(4) = R(29) + 0x70000u;
    gm_set_u32(R(4) - 15296, R(3));
    R(3) = R(29) + 388;
    BL(0x808DF2D4u, hle_fn_8016A9B0);
    R(3) = 0x80430000u;
    NV_R(27, R(29) + 0x60000u);
    gm_set_u32(WM_MAP_P, R(29));
    NV_R(28, R(30));
    NV_R(21, 0);
    NV_R(27, R(27) - 14348);
    for (;;) {
        R(0) = gm_u32(R(29) + MP_MAP_COUNT);
        if (CMPS(R(21), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(28) + 8;
        BL(0x808DF2FCu, hle_fn_800F5420);
        R(3) = R(31);
        R(4) = R(28) + 8;
        BL(0x808DF308u, hle_fn_800F54D0);
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28) + 8;
        BL(0x808DF318u, hle_fn_800F2D40);
        R(3) = R(28);
        BL(0x808DF320u, hle_fn_800EE490);
        NV_R(31, R(31) + 0x10000u);
        NV_R(27, R(27) + 16136);
        NV_R(31, R(31) + 25880);
        NV_R(21, R(21) + 1);
        NV_R(28, R(28) + 3064);
    }
    R(3) = R(29);
    BL(0x808DF348u, hle_fn_2_1759C0);
    R(3) = R(29);
    BL(0x808DF350u, hle_fn_2_173C50);
    NV_R(21, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + MP_MAP_COUNT);
        if (CMPS(R(21), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        BL(0x808DF360u, hle_fn_800EFC70);
        R(3) = R(30);
        BL(0x808DF368u, hle_fn_800EFB50);
        NV_R(30, R(30) + 3064);
        NV_R(21, R(21) + 1);
    }
    R(3) = R(29);
    BL(0x808DF384u, hle_fn_2_1757B0);
    R(3) = R(29);
    BL(0x808DF38Cu, hle_fn_2_171CE0);
    R(11) = sp + 24672;
    R(3) = 1;
}

/* 0x808DF3B0: daWmMap_c::execute (vtable) */
static void mp_execute(GM_CTX) {
    I2_FN(0x808DF3B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(4) = R(4) - 13784;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + MP_MODE);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808DF3DCu, __ptmf_scall_802DCBFC);
    R(0) = gm_u32(R(31) + MP_CUR_IDX);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x808DF3F4u, hle_fn_800EFC70);
    R(3) = R(31);
    BL(0x808DF3FCu, hle_fn_2_175A90);
    R(0) = gm_u32(R(31) + MP_CUR_IDX);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x808DF410u, hle_fn_800EFB50);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808DF430: daWmMap_c::draw (vtable) */
static void mp_draw(GM_CTX) {
    I2_FN(0x808DF430u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x70000u;
    NV_R(31, R(3));
    R(3) = gm_u32(R(4) - 15296);
    BL(0x808DF450u, hle_fn_800F2470);
    R(0) = gm_u32(R(31) + MP_CUR_IDX);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(31) + R(0);
    R(3) = R(3) + 416;
    BL(0x808DF464u, hle_fn_800EFE10);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808DF480: daWmMap_c::doDelete (vtable) */
static void mp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808DF490: the mode (+ 13176) 0: the start (by use) */
static void mp_setModeStart(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + MP_MODE, R(0));
}

/* 0x808DF4A0: mode 0 (the table at 0x8093CA28): straight to mode 1 (by use) */
static void mp_modeStart(GM_CTX) {
    hle_fn_2_171D00(ctx, base); return;
}

/* 0x808DF4B0: the mode (+ 13176) 1: the demo (by use) */
static void mp_setModeDemo(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + MP_MODE, R(0));
}

/* 0x808DF4C0: mode 1, each frame: the current cut's map work - the routes a clear opens, the camera, the pipes, the map's actors (by use) */
static void mp_modeDemo(GM_CTX) {
    I2_FN(0x808DF4C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = gm_u32(CS_SEQ_MNG_P);
    NV_R(29, gm_u8(R(3) + 356));
    BL(0x808DF4F0u, hle_GetCutName__11dCsSeqMng_cFv);
    R(4) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, gm_u32(WCAMERA_P));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 0)) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        int skip_1 = 0;
        int skip_2 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 104) == 0) {
                skip_1 = 1;
            }
            if (!skip_1) {
                if (CMPS(R(3), 107) == 0) {
                    skip_2 = 1;
                }
                if (!skip_2) {
                    skip_3 = 1;
                }
            }
        }
        if (!skip_3) {
            if (!skip_2) {
                if (!skip_1) {
                    R(3) = R(30);
                    BL(0x808DF530u, hle_fn_2_172060);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(30);
                        BL(0x808DF540u, hle_fn_2_172D90);
                        R(3) = R(30);
                        BL(0x808DF548u, hle_fn_2_172FC0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(29, 1);
                            gm_set_u32(R(30) + MP_OPENING, R(29));
                            R(3) = R(30);
                            BL(0x808DF560u, hle_fn_2_173000);
                            R(3) = R(30);
                            BL(0x808DF568u, hle_fn_2_1730C0);
                            gm_set_u8(R(30) + MP_OPEN_FLAG, (uint8_t)R(29));
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(30) + MP_OPEN_FLAG, (uint8_t)R(0));
                        }
                    }
                } else {
                    R(0) = gm_u32(R(30) + MP_CUR_IDX);
                    R(4) = 0x80320000u;
                    R(4) = R(4) - 13904;
                    R(3) = R(30) + 0x70000u;
                    R(0) = ((int32_t)R(0) * 3064);
                    R(4) = (int16_t)ld16(base, (R(4) + 100));
                    gm_set_u32(R(3) - 15268, R(4));
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x808DF5A4u, hle_fn_800EF370);
                }
            } else {
                R(0) = 7;
                gm_set_u32(R(31) + 1540, R(0));
                R(4) = R(30) + 0x70000u;
                R(3) = 0x80320000u;
                R(0) = R(4) - 15280;
                gm_set_u32(R(31) + 1524, R(0));
                R(4) = 0;
                R(3) = R(3) - 13904;
                gm_set_u32(R(31) + 1520, R(4));
                R(0) = R(3) + 20;
                gm_set_u8(R(31) + 1572, (uint8_t)R(4));
                gm_set_u32(R(31) + 1544, R(4));
                gm_set_u32(R(31) + 1820, R(0));
            }
        }
    }
    if (CMPS(R(28), 2) != 0) {
        if (CMPS(R(28), 104) == 0) {
            R(3) = R(30) + 0x70000u;
            R(4) = gm_u32(R(3) - 15268);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) - 15268, R(0));
            } else {
                if (CR_BIT(ctx, 2)) {
                    R(3) = 670;
                    R(4) = 0;
                    BL(0x808DF694u, hle_search__7fBase_cF6ActorsP7fBase_c);
                    LFS(1, R(3) + 180);
                    R(8) = R(30) + 0x70000u;
                    LFS(0, R(3) + 628);
                    R(4) = 0x80320000u;
                    LFS(3, R(3) + 176);
                    R(7) = 2;
                    FS(4, F(1) + F(0));
                    LFS(2, R(3) + 624);
                    LFS(1, R(3) + 172);
                    R(6) = R(8) - 15280;
                    LFS(0, R(3) + 620);
                    FS(2, F(3) + F(2));
                    FS(0, F(1) + F(0));
                    STFS(R(8) - 15276, 2);
                    R(4) = R(4) - 13904;
                    R(5) = 0;
                    STFS(R(8) - 15280, 0);
                    R(3) = R(4) + 8;
                    STFS(R(8) - 15272, 4);
                    R(0) = -1;
                    gm_set_u32(R(31) + 1540, R(7));
                    gm_set_u32(R(31) + 1524, R(6));
                    gm_set_u32(R(31) + 1520, R(5));
                    gm_set_u8(R(31) + 1572, (uint8_t)R(5));
                    gm_set_u32(R(31) + 1544, R(5));
                    gm_set_u32(R(31) + 1820, R(3));
                    STFS(sp + 8, 0);
                    STFS(sp + 12, 2);
                    STFS(sp + 16, 4);
                    gm_set_u32(R(8) - 15268, R(0));
                }
            }
            R(3) = R(30);
            BL(0x808DF714u, hle_fn_2_175BE0);
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            NV_R(29, R(3));
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x808DF72Cu, hle_fn_800EF430);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = gm_u32(R(31) + 1524);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            if (CMPS(R(29), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DF75Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(28), 106) == 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24148);
            BL(0x808DF76Cu, hle_fn_80101630);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0x80980000u;
                R(3) = R(30);
                R(4) = R(4) + 18220;
                BL(0x808DF784u, hle_fn_801002C0);
                R(4) = 0x80940000u;
                R(5) = R(3);
                LFS(1, F_1);
                R(3) = R(30);
                R(4) = 0;
                R(6) = 1;
                BL(0x808DF7A0u, hle_fn_2_173DD0);
            }
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DF7B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(28), 107) == 0) {
            R(0) = gm_u32(R(31) + 1524);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DF7D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(30) + MP_OPEN_FLAG);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + MP_OPENING);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(3) = R(30);
                BL(0x808DF648u, hle_fn_2_1730E0);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
                R(0) = 1;
                gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
                return;
            }
            return;
        }
        R(3) = R(30);
        BL(0x808DF62Cu, hle_fn_2_173080);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u32(R(30) + MP_OPENING, R(0));
        return;
    }
    R(0) = 1;
    gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
}

/* 0x808DF810: whether the course just played (dInfo_c + 84) is first cleared now and opens something: not of type 5 / 7 / 9, not an airship cleared with the airship elsewhere, not 0x25 in world 8 (by use) */
static void mp_isNewClear(GM_CTX) {
    I2_FN(0x808DF810u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(INFO_P));
    R(0) = gm_u32(R(31) + 84);
    NV_R(30, R(0) & 0xFFu);
    if (CMPU(R(30), 0xFFu) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(30);
    BL(0x808DF854u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPS(R(3), 5) != 0) {
        if (CMPS(R(3), 7) != 0) {
            if (CMPS(R(3), 9) == 0) {
                R(3) = 0;
                return;
            }
            R(3) = gm_u32(R(29) + MP_WORLD);
            R(4) = R(30);
            BL(0x808DF888u, hle_fn_800FD310);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                return;
            }
            R(3) = gm_u32(R(29) + MP_WORLD);
            if (CMPS(R(3), 7) == 0) {
                if (CMPU(R(30), 0x25u) == 0) {
                    R(3) = 0;
                    return;
                }
            }
            R(5) = gm_u32(R(31) + 68);
            R(4) = R(30);
            BL(0x808DF8C0u, hle_IsCourseFirstOmoteClear__6dWmLibFiii);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(29) + MP_WORLD);
                R(4) = R(30);
                R(5) = gm_u32(R(31) + 68);
                BL(0x808DF8D8u, hle_IsCourseFirstUraClear__6dWmLibFiii);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x808DF910: (this, point, k): whether point's neighbour k exists (by use) */
static void mp_hasNeighbour(GM_CTX) {
    I2_FN(0x808DF910u);
    gptr sp = gm_frame_sp;
    R(6) = 0x10000u;
    R(0) = R(6) + 25880;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + MP_CUR_IDX);
    R(0) = ((int32_t)R(7) * (int32_t)R(0));
    R(3) = R(3) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808DF948u, hle_fn_800F56B0);
    R(0) = gm_u32(R(30) + MP_CUR_IDX);
    R(6) = R(30) + 0x60000u;
    R(4) = R(3);
    R(5) = R(31);
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(6) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808DF968u, hle_fn_800F3270);
    R(0) = (uint32_t)-(int32_t)R(3);
    NV_R(31, gm_u32(sp + 12));
    R(0) = R(0) | R(3);
    NV_R(30, gm_u32(sp + 8));
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808DF990: (this, point, k): point's neighbour k (dWmConnect_c), 0 (by use) */
static void mp_neighbour(GM_CTX) {
    I2_FN(0x808DF990u);
    R(6) = 0x10000u;
    R(0) = R(6) + 25880;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + MP_CUR_IDX);
    R(0) = ((int32_t)R(7) * (int32_t)R(0));
    R(3) = R(3) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808DF9C8u, hle_fn_800F56B0);
    R(0) = gm_u32(R(30) + MP_CUR_IDX);
    R(6) = R(30) + 0x60000u;
    R(4) = R(3);
    R(5) = R(31);
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(6) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808DF9E8u, hle_fn_800F3270);
}

/* 0x808DFA00: (this, point, k): whether the route to point's neighbour k is open - a route of one of the maps between the two points whose courses are cleared and whose switch allows it (by use) */
static void mp_isLinkOpen(GM_CTX) {
    I2_FN(0x808DFA00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(6) = 0x10000u;
    R(7) = gm_u32(R(3) + MP_CUR_IDX);
    R(0) = R(6) + 25880;
    NV_R(27, R(3));
    R(0) = ((int32_t)R(7) * (int32_t)R(0));
    NV_R(19, R(5));
    R(3) = R(3) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808DFA38u, hle_fn_800F56B0);
    R(0) = gm_u32(R(27) + MP_CUR_IDX);
    NV_R(30, R(3));
    R(3) = R(27) + 0x60000u;
    R(5) = R(19);
    R(0) = ((int32_t)R(0) * 16136);
    R(4) = R(30);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808DFA5Cu, hle_fn_800F3270);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 64;
        return;
    }
    NV_R(31, R(27) + 13204);
    NV_R(26, R(27));
    NV_R(25, R(31));
    NV_R(29, R(3) + 4);
    NV_R(28, 0);
    NV_R(23, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + MP_MAP_COUNT);
        if (CMPS(R(23), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(22, 0);
        for (;;) {
            R(0) = gm_u32(R(26) + 13224);
            if (CMPS(R(22), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(25);
            R(4) = R(22);
            BL(0x808DFA9Cu, hle_fn_800F57F0);
            NV_R(21, R(3) + 1);
            NV_R(24, R(3));
            NV_R(20, R(3) + 5);
            R(4) = R(30);
            R(3) = R(21);
            R(5) = 4;
            BL(0x808DFAB8u, hle_strncmp);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_4 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = R(20);
                R(4) = R(29);
                R(5) = 4;
                BL(0x808DFAD0u, hle_strncmp);
                if (CMPS(R(3), 0) == 0) skip_4 = 1;
            }
            int skip_6 = 0;
            if (!skip_4) {
                R(3) = R(20);
                R(4) = R(30);
                R(5) = 4;
                BL(0x808DFAE8u, hle_strncmp);
                if (CMPS(R(3), 0) != 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    R(3) = R(21);
                    R(4) = R(29);
                    R(5) = 4;
                    BL(0x808DFB00u, hle_strncmp);
                    if (CMPS(R(3), 0) != 0) {
                        skip_6 = 1;
                    }
                }
            }
            if (!skip_6) {
                R(3) = R(27);
                R(4) = R(24);
                BL(0x808DFB14u, hle_fn_2_174AB0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    R(4) = R(30);
                    R(5) = R(29);
                    BL(0x808DFB2Cu, hle_fn_2_174BE0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(28, 1);
                    }
                }
            }
            NV_R(22, R(22) + 1);
        }
        NV_R(25, R(25) + 0x10000u);
        NV_R(26, R(26) + 0x10000u);
        NV_R(26, R(26) + 25880);
        NV_R(23, R(23) + 1);
        NV_R(25, R(25) + 25880);
    }
    NV_R(26, R(31));
    NV_R(25, R(27));
    NV_R(20, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + MP_MAP_COUNT);
        if (CMPS(R(20), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(21, 0);
        for (;;) {
            R(0) = gm_u32(R(25) + 13224);
            if (CMPS(R(21), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(26);
            R(4) = R(21);
            BL(0x808DFB8Cu, hle_fn_800F5930);
            if (CMPS(R(3), 2) >= 0) {
                R(3) = R(26);
                R(4) = R(21);
                BL(0x808DFBA0u, hle_fn_800F57F0);
                NV_R(24, R(3));
                NV_R(22, 0);
                NV_R(23, 0);
                for (;;) {
                    R(3) = R(26);
                    R(4) = R(21);
                    BL(0x808DFC0Cu, hle_fn_800F5930);
                    if (CMPS(R(23), R(3)) >= 0) break;
                    GM_LOOP();
                    R(3) = R(26);
                    R(4) = R(21);
                    R(5) = R(23);
                    BL(0x808DFBC0u, hle_fn_800F5810);
                    NV_R(19, R(3));
                    R(4) = R(30);
                    R(5) = 4;
                    BL(0x808DFBD0u, hle_strncmp);
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(22, R(22) | 0x1u);
                    }
                    R(3) = R(19);
                    R(4) = R(29);
                    R(5) = 4;
                    BL(0x808DFBECu, hle_strncmp);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = R(22) | 0x2u;
                        NV_R(22, R(0) & 0xFFu);
                    }
                    NV_R(23, R(23) + 1);
                }
                R(0) = R(22) & 0xFFu;
                if (CMPU(R(0), 0x3u) == 0) {
                    R(3) = R(27);
                    R(4) = R(24);
                    BL(0x808DFC2Cu, hle_fn_2_174AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(27);
                        R(4) = R(30);
                        R(5) = R(29);
                        BL(0x808DFC44u, hle_fn_2_174BE0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(28, 1);
                        }
                    }
                }
            }
            NV_R(21, R(21) + 1);
        }
        NV_R(26, R(26) + 0x10000u);
        NV_R(25, R(25) + 0x10000u);
        NV_R(25, R(25) + 25880);
        NV_R(20, R(20) + 1);
        NV_R(26, R(26) + 25880);
    }
    NV_R(26, R(27));
    NV_R(19, 0);
    for (;;) {
        R(0) = gm_u32(R(27) + MP_MAP_COUNT);
        if (CMPS(R(19), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(20, 0);
        for (;;) {
            R(0) = gm_u32(R(26) + 13224);
            if (CMPS(R(20), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = R(31);
            R(4) = R(20);
            BL(0x808DFCA0u, hle_fn_800F5930);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_7 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(20);
                BL(0x808DFCB4u, hle_fn_800F57F0);
                NV_R(21, R(3) + 1);
                NV_R(25, R(3));
                NV_R(22, R(3) + 5);
                R(4) = R(30);
                R(3) = R(21);
                R(5) = 4;
                BL(0x808DFCD0u, hle_strncmp);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_5 = 0;
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(22);
                    R(4) = R(30);
                    R(5) = 4;
                    BL(0x808DFCE8u, hle_strncmp);
                    if (CMPS(R(3), 0) != 0) skip_5 = 1;
                }
                if (!skip_5) {
                    NV_R(23, 0);
                    for (;;) {
                        R(3) = R(31);
                        R(4) = R(20);
                        BL(0x808DFD5Cu, hle_fn_800F5930);
                        if (CMPS(R(23), R(3)) >= 0) break;
                        GM_LOOP();
                        R(3) = R(31);
                        R(4) = R(20);
                        R(5) = R(23);
                        BL(0x808DFD08u, hle_fn_800F5810);
                        R(4) = R(29);
                        R(5) = 4;
                        BL(0x808DFD14u, hle_strncmp);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(27);
                            R(4) = R(25);
                            BL(0x808DFD28u, hle_fn_2_174AB0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(29);
                                BL(0x808DFD40u, hle_fn_2_174BE0);
                                if (CMPS(R(3), 0) != 0) {
                                    NV_R(28, 1);
                                }
                            }
                        }
                        NV_R(23, R(23) + 1);
                    }
                }
                R(3) = R(21);
                R(4) = R(29);
                R(5) = 4;
                BL(0x808DFD74u, hle_strncmp);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(22);
                    R(4) = R(29);
                    R(5) = 4;
                    BL(0x808DFD8Cu, hle_strncmp);
                    if (CMPS(R(3), 0) != 0) {
                        skip_7 = 1;
                    }
                }
                if (!skip_7) {
                    NV_R(21, 0);
                    for (;;) {
                        R(3) = R(31);
                        R(4) = R(20);
                        BL(0x808DFE00u, hle_fn_800F5930);
                        if (CMPS(R(21), R(3)) >= 0) break;
                        GM_LOOP();
                        R(3) = R(31);
                        R(4) = R(20);
                        R(5) = R(21);
                        BL(0x808DFDACu, hle_fn_800F5810);
                        R(4) = R(30);
                        R(5) = 4;
                        BL(0x808DFDB8u, hle_strncmp);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(27);
                            R(4) = R(25);
                            BL(0x808DFDCCu, hle_fn_2_174AB0);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = R(27);
                                R(4) = R(30);
                                R(5) = R(29);
                                BL(0x808DFDE4u, hle_fn_2_174BE0);
                                if (CMPS(R(3), 0) != 0) {
                                    NV_R(28, 1);
                                }
                            }
                        }
                        NV_R(21, R(21) + 1);
                    }
                }
            }
            NV_R(20, R(20) + 1);
        }
        NV_R(31, R(31) + 0x10000u);
        NV_R(26, R(26) + 0x10000u);
        NV_R(26, R(26) + 25880);
        NV_R(19, R(19) + 1);
        NV_R(31, R(31) + 25880);
    }
    R(3) = R(28);
    R(11) = sp + 64;
}

/* 0x808DFE60: the map's enemies (WM_KURIBO, WM_PUKU, ... by world): their start points from dInfo_c's map enemy info or at random, their revival counts (by use) */
static void mp_createEnemies(GM_CTX) {
    I2_FN(0x808DFE60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = gm_u32(R(3) + MP_WORLD);
    NV_R(24, R(3));
    NV_R(30, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_8 = 0;
    int skip_9 = 0;
    int skip_10 = 0;
    int skip_11 = 0;
    int skip_12 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            if (CMPS(R(0), 4) == 0) {
                skip_9 = 1;
            }
            if (!skip_9) {
                if (CMPS(R(0), 2) == 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPS(R(0), 6) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        skip_12 = 1;
                    }
                }
            }
        }
    }
    if (!skip_12) {
        if (!skip_11) {
            if (!skip_10) {
                if (!skip_9) {
                    if (!skip_8) {
                        NV_R(31, 655);
                        NV_R(30, 1);
                        skip_12 = 1;
                    }
                    if (!skip_12) {
                        NV_R(31, 656);
                        NV_R(30, 1);
                        skip_12 = 1;
                    }
                }
                if (!skip_12) {
                    NV_R(31, 657);
                    NV_R(30, 1);
                    skip_12 = 1;
                }
            }
            if (!skip_12) {
                NV_R(31, 658);
                NV_R(30, 1);
                skip_12 = 1;
            }
        }
        if (!skip_12) {
            NV_R(31, 659);
            NV_R(30, 1);
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(INFO_P));
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x808DFEFCu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(28, 0);
    NV_R(23, 0x80430000u);
    for (;;) {
        R(3) = R(24);
        R(4) = R(28);
        BL(0x808DFF10u, hle_GetNodeCount__9daWmMap_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(22, R(3));
        int skip_14 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 0) == 0) {
                skip_14 = 1;
            }
        }
        if (!skip_14) {
            R(4) = gm_u32(R(24) + MP_WORLD);
            R(3) = R(29);
            R(5) = R(28);
            R(6) = sp + 24;
            BL(0x808DFF38u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
            NV_R(27, gm_u32(sp + 28));
            R(4) = R(28);
            R(3) = gm_u32(R(24) + MP_WORLD);
            BL(0x808DFF48u, hle_getEnemyRevivalCount__6dWmLibFii);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(26, R(3));
            NV_R(25, R(26));
            if (CR_BIT(ctx, 1)) {
                BL(0x808DFF5Cu, hle_fn_800F7400);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(25, R(26) - 1);
                    R(3) = gm_u32(R(24) + MP_WORLD);
                    R(4) = R(28);
                    R(5) = R(25);
                    BL(0x808DFF78u, hle_fn_800FC190);
                }
            }
            if (CMPS(R(30), 0) != 0) {
                if (CMPS(R(25), 0) == 0) {
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    int skip_13 = 0;
                    if (CR_BIT(ctx, 0)) {
                        R(3) = R(22);
                        BL(0x808DFF98u, hle_rndInt__8dGameComFUl);
                        cr_cmp_u(ctx, 0, R(31), 0x292u);
                        NV_R(21, R(3));
                        if (CR_BIT(ctx, 2)) {
                            if (CMPS(R(28), 1) == 0) {
                                R(4) = gm_u32(R(24) + MP_WORLD);
                                R(3) = R(29);
                                R(6) = sp + 8;
                                R(5) = 0;
                                BL(0x808DFFC0u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
                                R(0) = rotl32(R(22), 1) & 0x1u;
                                R(3) = gm_u32(sp + 12);
                                R(0) = R(0) + R(22);
                                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
                                R(3) = R(3) + R(0);
                                R(0) = divw((int32_t)R(3), (int32_t)R(22));
                                R(0) = ((int32_t)R(0) * (int32_t)R(22));
                                NV_R(21, R(3) - R(0));
                            }
                        }
                        R(4) = gm_u32(R(24) + MP_WORLD);
                        R(3) = R(29);
                        R(5) = R(28);
                        R(6) = 0;
                        BL(0x808DFFF4u, hle_FUN_800bbc40__7dInfo_cFiii);
                        skip_13 = 1;
                    }
                    if (!skip_13) {
                        if (CMPS(R(26), 0) == 0) {
                            NV_R(21, R(27));
                            skip_13 = 1;
                        }
                        if (!skip_13) {
                            R(3) = R(22);
                            BL(0x808E0010u, hle_rndInt__8dGameComFUl);
                            cr_cmp_u(ctx, 0, R(31), 0x292u);
                            NV_R(21, R(3));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(23) - 24160);
                                NV_R(22, gm_u32(R(3) + 556));
                                for (;;) {
                                    R(3) = R(24);
                                    R(4) = R(28);
                                    BL(0x808E0030u, hle_fn_2_1729B0);
                                    NV_R(21, R(3));
                                    R(4) = R(22);
                                    BL(0x808E003Cu, hle_fn_2_18CFC0);
                                    if (CMPS(R(3), 0) == 0) break;
                                    GM_LOOP();
                                }
                            }
                            R(4) = gm_u32(R(24) + MP_WORLD);
                            R(3) = R(29);
                            R(5) = R(28);
                            R(6) = 0;
                            BL(0x808E0058u, hle_FUN_800bbc40__7dInfo_cFiii);
                        }
                    }
                    R(4) = gm_u32(R(24) + MP_WORLD);
                    R(3) = R(29);
                    R(6) = gm_u32(R(24) + MP_CUR_IDX);
                    R(5) = R(28);
                    R(7) = R(21);
                    BL(0x808E0070u, hle_SetMapEnemyInfo__7dInfo_cFiiii);
                }
                if (CMPU(R(31), 0x292u) == 0) {
                    R(4) = gm_u32(R(24) + MP_WORLD);
                    R(3) = R(29);
                    R(5) = R(28);
                    R(6) = 0;
                    BL(0x808E008Cu, hle_FUN_800bbc40__7dInfo_cFiii);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                R(3) = 0;
                if (CR_BIT(ctx, 1)) {
                    if (CMPS(R(26), 4) == 0) {
                        R(0) = gm_u8(sp + 36);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = 1;
                        }
                    }
                }
                if (CMPS(R(3), 0) == 0) {
                    if (CMPS(R(25), 0) != 0) {
                        skip_14 = 1;
                    }
                }
                if (!skip_14) {
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(21, R(27));
                    }
                    R(0) = rotl32(R(21), 4) & 0xFFFFFFF0u;
                    R(3) = R(31);
                    R(4) = R(24);
                    R(6) = R(24) + 172;
                    R(5) = R(0) | R(28);
                    R(7) = 0;
                    BL(0x808E00E8u, hle_fn_800F2A00);
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 3) >= 0) break;
        GM_LOOP();
    }
    BL(0x808E00F8u, hle_fn_800FC7F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(24) + MP_CUR_IDX);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            NV_R(21, 1);
            R(3) = gm_u32(R(3) - 24708);
            R(3) = gm_u32(R(3) + 84);
            BL(0x808E0120u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
            if (CMPS(R(3), 5) == 0) {
                NV_R(21, 0);
            }
            R(4) = R(24);
            R(5) = R(21);
            R(3) = 625;
            R(6) = 0;
            R(7) = 0;
            BL(0x808E0144u, hle_fn_800F2A00);
        }
    }
    R(11) = sp + 96;
}

/* 0x808E0160: (this, kind): an enemy's start node - the saved one or a random one of the "F" nodes (by use) */
static void mp_enemyStartNode(GM_CTX) {
    I2_FN(0x808E0160u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(28, R(4));
    R(4) = -1;
    NV_R(30, gm_u32(INFO_P));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x808E019Cu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = R(31);
    { uint32_t a_ = R(28); R(28) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    BL(0x808E01B0u, hle_GetNodeCount__9daWmMap_cFi);
    NV_R(31, R(3));
    R(3) = R(29);
    R(5) = R(28);
    R(4) = 2;
    BL(0x808E01C4u, hle_fn_800CE450);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(5) = R(28);
        R(6) = sp + 8;
        R(4) = 2;
        BL(0x808E01E0u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
        R(0) = rotl32(R(31), 1) & 0x1u;
        R(3) = gm_u32(sp + 12);
        R(0) = R(0) + R(31);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(3) = R(3) + R(0);
        R(0) = divw((int32_t)R(3), (int32_t)R(31));
        R(0) = ((int32_t)R(0) * (int32_t)R(31));
        R(3) = R(3) - R(0);
    } else {
        R(3) = R(30);
        R(5) = R(28);
        R(6) = sp + 8;
        R(4) = 2;
        BL(0x808E0218u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
        R(0) = rotl32(R(31), 1) & 0x1u;
        R(0) = R(0) + R(31);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(3) = (v_ >> 1); }
        BL(0x808E0228u, hle_rndInt__8dGameComFUl);
        R(0) = gm_u32(sp + 12);
        R(3) = R(0) + R(3);
        R(0) = divwu(R(3), R(31));
        R(0) = ((int32_t)R(0) * (int32_t)R(31));
        R(3) = R(3) - R(0);
    }
}

/* 0x808E0260: probably (this, ?, ?): a random point of the current map that is not a key point, has no course actor and suits the kind (by use) */
static void mp_randomPoint(GM_CTX) {
    I2_FN(0x808E0260u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(7) = 0x80430000u;
    R(6) = 0x10000u;
    NV_R(27, gm_u32(INFO_P));
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(31, R(5));
    NV_R(28, R(6) + 25880);
    for (;;) {
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        R(0) = ((int32_t)R(0) * (int32_t)R(28));
        R(3) = R(29) + R(0);
        R(3) = gm_u32(R(3) + 13216);
        BL(0x808E02A4u, hle_rndInt__8dGameComFUl);
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        NV_R(26, R(3));
        R(4) = R(26);
        NV_R(25, 1);
        R(0) = ((int32_t)R(0) * (int32_t)R(28));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808E02C4u, hle_fn_800F56B0);
        BL(0x808E02C8u, hle_fn_800F9970);
        if (CMPS(R(3), 1) == 0) {
            NV_R(25, 0);
        }
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        R(4) = R(26);
        R(0) = ((int32_t)R(0) * (int32_t)R(28));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808E02ECu, hle_fn_800F56B0);
        BL(0x808E02F0u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
        BL(0x808E02F4u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        int skip_15 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 3) != 0) {
                if (CMPS(R(3), 6) != 0) skip_15 = 1;
            }
        }
        if (!skip_15) {
            NV_R(25, 0);
        }
        R(0) = gm_u32(R(27) + 68);
        if (CMPS(R(26), R(0)) == 0) {
            NV_R(25, 0);
        }
        if (CMPS(R(30), 0) == 0) {
            if (CMPS(R(26), R(31)) == 0) {
                NV_R(25, 0);
            }
        }
        NV_R(24, 0);
        int skip_16 = 0;
        for (;;) {
            R(4) = R(24);
            R(3) = 655;
            BL(0x808E0344u, hle_search__7fBase_cF6ActorsP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(24, R(3));
            if (CR_BIT(ctx, 2)) {
                skip_16 = 1;
                break;
            }
            if (CMPS(R(30), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 112);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E0368u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(26), R(3)) == 0) {
                    NV_R(25, 0);
                    skip_16 = 1;
                    break;
                }
                if (skip_16) break;
            }
            if (skip_16) break;
            R(12) = gm_u32(R(24) + 96);
            R(3) = R(24);
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E038Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(26), R(3)) == 0) break;
            GM_LOOP();
        }
        if (!skip_16) {
            NV_R(25, 0);
        }
        if (CMPS(R(25), 0) != 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
    R(3) = R(26);
}

/* 0x808E03C0: a dWmEnemy_c's current path point (+ 1672, + 8), -1 while it revives (fn_800F87E0) (by use) */
static void en_curPointIdx(GM_CTX) {
    I2_FN(0x808E03C0u);
    NV_R(31, R(3));
    BL(0x808E03D8u, hle_fn_800F87E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = -1;
    } else {
        R(3) = gm_u32(R(31) + 1672);
        R(3) = gm_u32(R(3) + 8);
    }
}

/* 0x808E0410: a dWmEnemy_c's next path point: dWmEnPath_c (+ 388)::GetNextPointIdx (by use) */
static void en_nextPointIdx(GM_CTX) {
    R(3) = R(3) + 388;
    hle_fn_800F71C0(ctx, base); return;
}

/* 0x808E0420: four rows of 40 bytes zeroed, then + 160 / + 164 (unrolled in the PowerPC code) */
static void mp_clearTable(GM_CTX) {
    R(0) = 4;
    R(5) = R(3);
    R(6) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u8(R(5) + 0, (uint8_t)R(4));
        R(6) = R(6) + 3;
        gm_set_u8(R(5) + 1, (uint8_t)R(4));
        gm_set_u8(R(5) + 2, (uint8_t)R(4));
        gm_set_u8(R(5) + 3, (uint8_t)R(4));
        gm_set_u8(R(5) + 4, (uint8_t)R(4));
        gm_set_u8(R(5) + 5, (uint8_t)R(4));
        gm_set_u8(R(5) + 6, (uint8_t)R(4));
        gm_set_u8(R(5) + 7, (uint8_t)R(4));
        gm_set_u8(R(5) + 8, (uint8_t)R(4));
        gm_set_u8(R(5) + 9, (uint8_t)R(4));
        gm_set_u8(R(5) + 10, (uint8_t)R(4));
        gm_set_u8(R(5) + 11, (uint8_t)R(4));
        gm_set_u8(R(5) + 12, (uint8_t)R(4));
        gm_set_u8(R(5) + 13, (uint8_t)R(4));
        gm_set_u8(R(5) + 14, (uint8_t)R(4));
        gm_set_u8(R(5) + 15, (uint8_t)R(4));
        gm_set_u8(R(5) + 16, (uint8_t)R(4));
        gm_set_u8(R(5) + 17, (uint8_t)R(4));
        gm_set_u8(R(5) + 18, (uint8_t)R(4));
        gm_set_u8(R(5) + 19, (uint8_t)R(4));
        gm_set_u8(R(5) + 20, (uint8_t)R(4));
        gm_set_u8(R(5) + 21, (uint8_t)R(4));
        gm_set_u8(R(5) + 22, (uint8_t)R(4));
        gm_set_u8(R(5) + 23, (uint8_t)R(4));
        gm_set_u8(R(5) + 24, (uint8_t)R(4));
        gm_set_u8(R(5) + 25, (uint8_t)R(4));
        gm_set_u8(R(5) + 26, (uint8_t)R(4));
        gm_set_u8(R(5) + 27, (uint8_t)R(4));
        gm_set_u8(R(5) + 28, (uint8_t)R(4));
        gm_set_u8(R(5) + 29, (uint8_t)R(4));
        gm_set_u8(R(5) + 30, (uint8_t)R(4));
        gm_set_u8(R(5) + 31, (uint8_t)R(4));
        gm_set_u8(R(5) + 32, (uint8_t)R(4));
        gm_set_u8(R(5) + 33, (uint8_t)R(4));
        gm_set_u8(R(5) + 34, (uint8_t)R(4));
        gm_set_u8(R(5) + 35, (uint8_t)R(4));
        gm_set_u8(R(5) + 36, (uint8_t)R(4));
        gm_set_u8(R(5) + 37, (uint8_t)R(4));
        gm_set_u8(R(5) + 38, (uint8_t)R(4));
        gm_set_u8(R(5) + 39, (uint8_t)R(4));
        R(5) = R(5) + 40;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(3) + 160, R(0));
    gm_set_u32(R(3) + 164, R(0));
}

/* 0x808E04F0: (list, name): name (10 bytes) added to a list of 16 (its count at + 160) (by use) */
static void nl_add(GM_CTX) {
    I2_FN(0x808E04F0u);
    R(5) = 10;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 160);
    R(0) = ((int32_t)R(0) * 10);
    R(3) = R(3) + R(0);
    BL(0x808E0518u, strncpy_802E19F8);
    R(3) = gm_u32(R(31) + 160);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 160, R(0));
}

/* 0x808E0540: probably the three lists (+ 12672, + 12840, + 13008) of routes and points the course just cleared opens (by use) */
static void mp_collectOpenings(GM_CTX) {
    I2_FN(0x808E0540u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(27, gm_u32(INFO_P));
    R(3) = R(3) + 12672;
    BL(0x808E0568u, hle_fn_2_172C70);
    R(3) = R(29) + 12840;
    BL(0x808E0570u, hle_fn_2_172C70);
    R(3) = R(29) + 13008;
    BL(0x808E0578u, hle_fn_2_172C70);
    R(0) = gm_u32(R(27) + 96);
    NV_R(31, 1);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    int skip_17 = 0;
    int skip_18 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) == 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            skip_18 = 1;
        }
    }
    if (!skip_18) {
        if (!skip_17) {
            NV_R(31, 1);
            skip_18 = 1;
        }
        if (!skip_18) {
            NV_R(31, 0);
        }
    }
    R(3) = gm_u32(R(27) + 80);
    R(5) = sp + 8;
    R(0) = gm_u32(R(27) + 84);
    NV_R(27, gm_u32(R(29) + MP_CUR_IDX));
    R(3) = R(3) & 0xFFu;
    R(4) = R(0) & 0xFFu;
    BL(0x808E05BCu, hle_fn_800F9370);
    R(3) = R(29);
    R(5) = R(27);
    R(4) = sp + 8;
    BL(0x808E05CCu, hle_fn_801002D0);
    R(4) = 0x10000u;
    NV_R(30, R(3));
    R(0) = R(4) + 25880;
    R(0) = ((int32_t)R(27) * (int32_t)R(0));
    R(4) = R(31);
    R(5) = R(30);
    R(3) = R(29) + R(0);
    NV_R(28, R(3) + 13204);
    R(3) = R(28);
    BL(0x808E05F4u, hle_fn_800F5770);
    NV_R(27, R(3));
    NV_R(26, 0);
    for (;;) {
        if (CMPS(R(26), R(27)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(30);
        R(6) = R(26);
        BL(0x808E0614u, hle_fn_800F5730);
        R(4) = R(3);
        R(3) = R(29) + 12672;
        BL(0x808E0620u, hle_fn_2_172D40);
        NV_R(26, R(26) + 1);
    }
    NV_R(27, 0x10000u);
    R(3) = gm_u32(R(29) + MP_CUR_IDX);
    R(0) = R(27) + 25880;
    R(4) = R(31);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(5) = R(30);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808E0650u, hle_fn_800F5770);
    NV_R(28, R(3));
    NV_R(27, R(27) + 25880);
    NV_R(26, 0);
    for (;;) {
        if (CMPS(R(26), R(28)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        R(4) = R(31);
        R(5) = R(30);
        R(6) = R(26);
        R(0) = ((int32_t)R(0) * (int32_t)R(27));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808E0680u, hle_fn_800F5730);
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        NV_R(25, R(3));
        R(4) = R(25);
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(29) + R(0);
        R(3) = R(3) + 416;
        BL(0x808E069Cu, hle_fn_800F0CC0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(25);
            R(3) = R(29) + 13008;
            BL(0x808E06B0u, hle_fn_2_172D40);
        }
        NV_R(26, R(26) + 1);
    }
    NV_R(28, 0x10000u);
    R(3) = gm_u32(R(29) + MP_CUR_IDX);
    R(0) = R(28) + 25880;
    R(4) = R(31);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(5) = R(30);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808E06E0u, hle_fn_800F5970);
    NV_R(27, R(3));
    NV_R(28, R(28) + 25880);
    NV_R(25, 0);
    for (;;) {
        if (CMPS(R(25), R(27)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        R(4) = R(31);
        R(5) = R(30);
        R(6) = R(25);
        R(0) = ((int32_t)R(0) * (int32_t)R(28));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808E0710u, hle_fn_800F59A0);
        R(0) = gm_u32(R(29) + MP_CUR_IDX);
        NV_R(26, R(3));
        R(4) = R(26);
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(29) + R(0);
        R(3) = R(3) + 416;
        BL(0x808E072Cu, hle_fn_800F0C10);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(26);
            R(3) = R(29) + 12840;
            BL(0x808E0740u, hle_fn_2_172D40);
        }
        NV_R(25, R(25) + 1);
    }
    R(11) = sp + 64;
}

/* 0x808E0770: whether one of the three lists is not empty (by use) */
static void mp_hasOpenings(GM_CTX) {
    R(0) = gm_u32(R(3) + MP_OPEN_A + NL_COUNT);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 13168);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 13000);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
                return;
            }
        }
    }
    R(3) = 1;
}

/* 0x808E07B0: probably each name of the third list (+ 13008): its animation on the current map model started (fn_800F0630) (by use) */
static void mp_startOpenAnms(GM_CTX) {
    I2_FN(0x808E07B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(29, R(3) + 13008);
    NV_R(28, 0);
    NV_R(30, 0x80940000u);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(0) = gm_u32(R(27) + MP_OPEN_C + NL_COUNT);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(27) + MP_CUR_IDX);
        R(4) = R(29);
        LFS(1, R(30) - 13792);
        R(0) = ((int32_t)R(0) * 3064);
        LFS(2, R(31) - 13760);
        R(3) = R(27) + R(0);
        R(3) = R(3) + 416;
        BL(0x808E07FCu, hle_fn_800F0630);
        NV_R(29, R(29) + 10);
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 32;
}

/* 0x808E0830: probably whether the current map model's open animations are done (fn_800F0730 returns 0) (by use) */
static void mp_openAnmsDone(GM_CTX) {
    I2_FN(0x808E0830u);
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E0850u, hle_fn_800F0730);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808E0870: probably + 0x6C444 moved to + 0x6C448, + 0x6C444 cleared (by use) */
static void mp_keepOpenFlag(GM_CTX) {
    R(4) = R(3) + 0x70000u;
    R(0) = 0;
    R(3) = gm_u32(R(4) - 15292);
    gm_set_u32(R(4) - 15288, R(3));
    gm_set_u32(R(4) - 15292, R(0));
}

/* 0x808E0890: the route opening's step (a tail call) (by use) */
static void mp_openDemo(GM_CTX) {
    hle_fn_2_1730F0(ctx, base); return;
}

/* 0x808E08A0: probably the route opening, step by step (the switch at 0x80984734): each route of the first list (+ 12672) shown, the stones, the camera, the sounds (by use) */
static void mp_openDemoStep(GM_CTX) {
    I2_FN(0x808E08A0u);
    gptr sp = gm_frame_sp;
    R(6) = R(3) + 0x70000u;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(5) = gm_u32(R(6) - 15292);
    R(4) = gm_u32(R(4) - 24160);
    cr_cmp_u(ctx, 0, R(5), 0xFu);
    NV_R(31, gm_u32(R(4) + 668));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80980000u;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 18228;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x808E08F8u: {
        BL(0x808E08FCu, hle_fn_2_173920);
        for (;;) {
            if (CMPS(R(3), 0) != 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(0) = R(3) - 1;
            if (CMPS(R(4), R(0)) == 0) {
                R(3) = 1;
                return;
            }
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + MP_OPEN_A + NL_CUR, R(0));
            R(3) = R(30);
            BL(0x808E092Cu, hle_fn_2_173920);
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 1;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E094Cu: {
        R(4) = R(30);
        R(3) = sp + 128;
        BL(0x808E0958u, hle_fn_2_173A90);
        R(4) = R(30);
        R(3) = sp + 116;
        BL(0x808E0964u, hle_fn_2_173B80);
        R(3) = R(31);
        R(4) = sp + 128;
        R(5) = sp + 116;
        BL(0x808E0974u, hle_fn_4_569E0);
        R(5) = R(30) + 0x70000u;
        R(0) = 0;
        R(4) = gm_u32(R(5) - 15292);
        R(3) = 2;
        gm_set_u32(R(5) - 15288, R(4));
        gm_set_u32(R(5) - 15292, R(3));
        gm_set_u32(R(5) - 15284, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0994u: {
        R(0) = gm_u32(R(31) + 116);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(6) - 15284);
        if (CMPS(R(3), 30) > 0) {
            R(0) = 3;
            gm_set_u32(R(6) - 15288, R(5));
            gm_set_u32(R(6) - 15292, R(0));
            R(3) = 0;
            return;
        }
        R(0) = R(3) + 1;
        gm_set_u32(R(6) - 15284, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E09C8u: {
        R(0) = gm_u32(R(3) + 12836);
        R(0) = ((int32_t)R(0) * 10);
        R(4) = R(3) + R(0);
        R(4) = R(4) + 12672;
        BL(0x808E09DCu, hle_fn_2_173F70);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        R(3) = R(30);
        BL(0x808E09F4u, hle_fn_2_173920);
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30);
            R(3) = sp + 104;
            BL(0x808E0A08u, hle_fn_2_173A90);
            R(4) = R(30);
            R(3) = sp + 92;
            BL(0x808E0A14u, hle_fn_2_173B80);
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31);
            R(5) = sp + 104;
            R(6) = sp + 92;
            R(12) = gm_u32(R(12) + 16);
            R(4) = 1;
            ctx->ctr = R(12);
            { ctx->lr = 0x808E0A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(4) = R(30);
            R(3) = sp + 80;
            BL(0x808E0A44u, hle_fn_2_175420);
            R(4) = R(30);
            R(3) = sp + 68;
            BL(0x808E0A50u, hle_fn_2_175420);
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31);
            R(5) = sp + 80;
            R(6) = sp + 68;
            R(12) = gm_u32(R(12) + 16);
            R(4) = 1;
            ctx->ctr = R(12);
            { ctx->lr = 0x808E0A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 5;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0A88u: {
        R(0) = gm_u32(R(31) + 116);
        if (CMPS(R(0), 0) == 0) {
            BL(0x808E0A98u, hle_fn_2_173920);
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(30);
                R(3) = sp + 56;
                BL(0x808E0AACu, hle_fn_2_173A90);
                R(4) = R(30);
                R(3) = sp + 44;
                BL(0x808E0AB8u, hle_fn_2_173B80);
                R(12) = gm_u32(R(31) + 4);
                R(3) = R(31);
                R(5) = sp + 56;
                R(6) = sp + 44;
                R(12) = gm_u32(R(12) + 16);
                R(4) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x808E0AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(4) = R(30);
                R(3) = sp + 32;
                BL(0x808E0AE8u, hle_fn_2_175420);
                R(4) = R(30);
                R(3) = sp + 20;
                BL(0x808E0AF4u, hle_fn_2_175420);
                R(12) = gm_u32(R(31) + 4);
                R(3) = R(31);
                R(5) = sp + 32;
                R(6) = sp + 20;
                R(12) = gm_u32(R(12) + 16);
                R(4) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x808E0B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(4) = R(30) + 0x70000u;
            R(0) = 5;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(6) - 15288);
        if (CMPS(R(0), 7) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 0x80320000u;
        R(0) = 0x43300000u;
        R(3) = R(3) - 13904;
        R(5) = 0x80940000u;
        R(3) = gm_u8(R(3) + 2);
        R(4) = 0x80940000u;
        gm_set_u32(sp + 148, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 4);
        gm_set_u32(sp + 144, R(0));
        { uint32_t ea_ = (R(5) - 13752); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
        LFS(0, R(4) - 13756);
        FS(1, F(1) - F(2));
        R(12) = gm_u32(R(12) + 24);
        FS(1, F(0) / F(1));
        ctx->ctr = R(12);
        { ctx->lr = 0x808E0B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        return;
    }
    case 0x808E0B84u: {
        R(0) = gm_u32(R(31) + 116);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0;
            return;
        }
        BL(0x808E0B94u, hle_fn_2_173920);
        NV_R(29, R(3));
        R(3) = R(30);
        BL(0x808E0BA0u, hle_fn_2_175070);
        R(0) = R(29) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x808E0BB0u, hle_fn_2_173940);
            if (CMPS(R(3), 0) >= 0) {
                R(4) = 0x10000u;
                R(5) = gm_u32(R(30) + MP_CUR_IDX);
                R(0) = R(4) + 25880;
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(4) = R(3);
                R(5) = 0x80000u;
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x808E0BDCu, hle_fn_800F57A0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 8;
                    R(5) = 1;
                    BL(0x808E0BF4u, hle_fn_4_56180);
                }
            }
            R(3) = 0x80940000u;
            LFS(0, F_0);
            STFS(sp + 8, 0);
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            R(3) = gm_u32(R(30) + MP_CUR_IDX);
            R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(3) = ((int32_t)R(3) * 3064);
            R(0) = ((int32_t)R(0) * 10);
            R(3) = R(30) + R(3);
            R(4) = R(30) + R(0);
            R(3) = R(3) + 416;
            R(4) = R(4) + 12672;
            BL(0x808E0C2Cu, hle_fn_800EFE20);
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E0C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(30) + 0x70000u;
            R(0) = 7;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        R(0) = R(29) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30) + 0x70000u;
            R(0) = 8;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        R(0) = R(29) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30) + 0x70000u;
            R(0) = 9;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        R(0) = R(29) & 0x8u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 10;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0CBCu: {
        R(5) = 0x80320000u;
        R(4) = 0x43300000u;
        R(5) = R(5) - 13904;
        R(6) = 0x80940000u;
        R(0) = gm_u8(R(5) + 2);
        R(5) = 0x80940000u;
        gm_set_u32(sp + 148, R(0));
        { uint32_t ea_ = (R(6) - 13752); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 144, R(4));
        R(0) = gm_u32(R(3) + 13196);
        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
        LFS(0, R(5) - 13756);
        R(4) = ((int32_t)R(0) * 3064);
        FS(1, F(1) - F(2));
        R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(3) = R(3) + R(4);
        FS(31, F(0) / F(1));
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(3) + 416;
        R(4) = R(30) + R(0);
        R(4) = R(4) + 12672;
        BL(0x808E0D14u, hle_fn_800EFE20);
        R(12) = gm_u32(R(31) + 4);
        FU(1) = FU(31);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E0D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(30) + MP_CUR_IDX);
        FU(1) = FU(31);
        R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(3) = ((int32_t)R(3) * 3064);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(30) + R(3);
        R(4) = R(30) + R(0);
        R(3) = R(3) + 416;
        R(4) = R(4) + 12672;
        BL(0x808E0D54u, hle_fn_800F01B0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
        R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(0) = R(3) - 1;
        if (CMPS(R(4), R(0)) == 0) {
            R(4) = R(30) + 0x70000u;
            R(0) = 11;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        for (;;) {
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(3) = R(30);
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + MP_OPEN_A + NL_CUR, R(0));
            BL(0x808E0D9Cu, hle_fn_2_175540);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(30) + 0x70000u;
                R(0) = 4;
                R(3) = gm_u32(R(4) - 15292);
                gm_set_u32(R(4) - 15288, R(3));
                gm_set_u32(R(4) - 15292, R(0));
                R(3) = 0;
                return;
            }
            R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(0) = R(3) - 1;
            if (CMPS(R(4), R(0)) == 0) break;
            GM_LOOP();
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 11;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0DE8u: {
        R(4) = gm_u32(R(3) + 13196);
        R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(4) = ((int32_t)R(4) * 3064);
        R(3) = R(3) + R(4);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(3) + 416;
        R(4) = R(30) + R(0);
        R(4) = R(4) + 12672;
        BL(0x808E0E0Cu, hle_fn_800F0800);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
        R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(0) = R(3) - 1;
        if (CMPS(R(4), R(0)) == 0) {
            R(4) = R(30) + 0x70000u;
            R(0) = 11;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        for (;;) {
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(3) = R(30);
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + MP_OPEN_A + NL_CUR, R(0));
            BL(0x808E0E54u, hle_fn_2_175540);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(30) + 0x70000u;
                R(0) = 4;
                R(3) = gm_u32(R(4) - 15292);
                gm_set_u32(R(4) - 15288, R(3));
                gm_set_u32(R(4) - 15292, R(0));
                R(3) = 0;
                return;
            }
            R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(0) = R(3) - 1;
            if (CMPS(R(4), R(0)) == 0) break;
            GM_LOOP();
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 11;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0EA0u: {
        R(4) = gm_u32(R(3) + 13196);
        R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(4) = ((int32_t)R(4) * 3064);
        R(3) = R(3) + R(4);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(3) + 416;
        R(4) = R(30) + R(0);
        R(4) = R(4) + 12672;
        BL(0x808E0EC4u, hle_fn_800F0AD0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
        R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(0) = R(3) - 1;
        if (CMPS(R(4), R(0)) == 0) {
            R(4) = R(30) + 0x70000u;
            R(0) = 11;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
            R(3) = 0;
            return;
        }
        for (;;) {
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(3) = R(30);
            R(0) = R(4) + 1;
            gm_set_u32(R(30) + MP_OPEN_A + NL_CUR, R(0));
            BL(0x808E0F0Cu, hle_fn_2_175540);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(30) + 0x70000u;
                R(0) = 4;
                R(3) = gm_u32(R(4) - 15292);
                gm_set_u32(R(4) - 15288, R(3));
                gm_set_u32(R(4) - 15292, R(0));
                R(3) = 0;
                return;
            }
            R(3) = gm_u32(R(30) + MP_OPEN_A + NL_COUNT);
            R(4) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
            R(0) = R(3) - 1;
            if (CMPS(R(4), R(0)) == 0) break;
            GM_LOOP();
        }
        R(4) = R(30) + 0x70000u;
        R(0) = 11;
        R(3) = gm_u32(R(4) - 15292);
        gm_set_u32(R(4) - 15288, R(3));
        gm_set_u32(R(4) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0F58u: {
        R(3) = 0;
        R(0) = 12;
        gm_set_u32(R(6) - 15284, R(3));
        gm_set_u32(R(6) - 15292, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E0F6Cu: {
        R(4) = 0x80320000u;
        R(0) = gm_u32(R(6) - 15284);
        R(4) = R(4) - 13904;
        R(4) = (int16_t)ld16(base, (R(4) + 4));
        if (CMPS(R(4), R(0)) < 0) {
            BL(0x808E0F88u, hle_fn_2_1753B0);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(30) + 0x70000u;
                R(5) = 0;
                R(3) = gm_u32(R(4) - 15292);
                R(0) = 13;
                gm_set_u32(R(4) - 15284, R(5));
                gm_set_u32(R(4) - 15288, R(3));
                gm_set_u32(R(4) - 15292, R(0));
                R(3) = 0;
                return;
            }
        }
        R(0) = gm_u32(R(31) + 116);
        if (CMPS(R(0), 0) == 0) {
            R(4) = R(30) + 0x70000u;
            R(3) = gm_u32(R(4) - 15284);
            R(0) = R(3) + 1;
            gm_set_u32(R(4) - 15284, R(0));
            R(3) = 0;
            return;
        }
        R(3) = R(30) + 0x70000u;
        R(0) = gm_u32(R(3) - 15288);
        if (CMPS(R(0), 7) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 0x80320000u;
        R(0) = 0x43300000u;
        R(3) = R(3) - 13904;
        R(5) = 0x80940000u;
        R(3) = gm_u8(R(3) + 2);
        R(4) = 0x80940000u;
        gm_set_u32(sp + 148, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 4);
        gm_set_u32(sp + 144, R(0));
        { uint32_t ea_ = (R(5) - 13752); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
        LFS(0, R(4) - 13756);
        FS(1, F(1) - F(2));
        R(12) = gm_u32(R(12) + 24);
        FS(1, F(0) / F(1));
        ctx->ctr = R(12);
        { ctx->lr = 0x808E1028u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        return;
    }
    case 0x808E102Cu: {
        R(3) = 0x80320000u;
        R(0) = gm_u32(R(6) - 15284);
        R(3) = R(3) - 13904;
        R(3) = (int16_t)ld16(base, (R(3) + 6));
        if (CMPS(R(3), R(0)) < 0) {
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E1058u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(30) + 0x70000u;
            R(0) = 15;
            R(3) = gm_u32(R(4) - 15292);
            gm_set_u32(R(4) - 15288, R(3));
            gm_set_u32(R(4) - 15292, R(0));
        }
        R(4) = R(30) + 0x70000u;
        R(3) = gm_u32(R(4) - 15284);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) - 15284, R(0));
        R(3) = 0;
        return;
    }
    case 0x808E1080u: {
        R(0) = gm_u32(R(31) + 116);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E10A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    case 0x808E10A8u: {
        R(3) = 0;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x808E10D0: the current route of the first list (+ 12836)'s animation state (by use) */
static void mp_curRouteAnm(GM_CTX) {
    R(0) = gm_u32(R(3) + MP_OPEN_A + NL_CUR);
    R(0) = ((int32_t)R(0) * 10);
    R(4) = R(3) + R(0);
    R(4) = R(4) + 12672;
    hle_fn_2_1739B0(ctx, base); return;
}

/* 0x808E10F0: the current route's end point's index, -1 (by use) */
static void mp_curRouteEnd(GM_CTX) {
    I2_FN(0x808E10F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, -1);
    NV_R(30, R(3));
    BL(0x808E1110u, hle_fn_2_173920);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + MP_OPEN_A + NL_CUR);
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(30) + R(0);
        R(3) = R(3) + 12672;
        BL(0x808E1130u, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x808E113Cu, hle_fn_801002C0);
        NV_R(31, R(3));
    }
    R(3) = R(31);
}

/* 0x808E1160: probably (this, name): the current map model's animation of a route - 1 running, 2 shown .. (fn_800F0D50 / CC0 / C10 / B60) (by use) */
static void mp_routeAnmState(GM_CTX) {
    I2_FN(0x808E1160u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E1198u, hle_fn_800F0D50);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x1u);
        R(3) = R(31);
        return;
    }
    R(0) = gm_u32(R(29) + MP_CUR_IDX);
    R(4) = R(30);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E11C0u, hle_fn_800F0CC0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x2u);
    }
    R(0) = gm_u32(R(29) + MP_CUR_IDX);
    R(4) = R(30);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E11E4u, hle_fn_800F0C10);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x4u);
    }
    R(0) = gm_u32(R(29) + MP_CUR_IDX);
    R(4) = R(30);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(29) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E1208u, hle_fn_800F0B60);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x8u);
    }
    R(3) = R(31);
}

/* 0x808E1240: (out, this): the current route's start point's position (by use) */
static void mp_curRouteStartPos(GM_CTX) {
    I2_FN(0x808E1240u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x808E1264u, hle_fn_2_173920);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12836);
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(31) + R(0);
        R(3) = R(3) + 12672;
        BL(0x808E1284u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
        R(4) = R(31);
        R(3) = sp + 16;
        R(5) = sp + 8;
        BL(0x808E1294u, hle_fn_80100270);
        LFS(0, sp + 24);
        LFS(1, sp + 20);
        LFS(2, sp + 16);
        STFS(R(30) + 0, 2);
        STFS(R(30) + 4, 1);
        STFS(R(30) + 8, 0);
        return;
    }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80370000u;
                R(3) = R(4) + 32200;
                LFS(2, D_80377DC8);
                LFS(0, R(3) + 8);
                LFS(1, R(3) + 4);
                STFS(R(30) + 4, 1);
                STFS(R(30) + 0, 2);
                STFS(R(30) + 8, 0);
                return;
            }
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
}

/* 0x808E1330: (out, this): the current route's end point's position (by use) */
static void mp_curRouteEndPos(GM_CTX) {
    I2_FN(0x808E1330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x808E1354u, hle_fn_2_173920);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12836);
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(31) + R(0);
        R(3) = R(3) + 12672;
        BL(0x808E1374u, hle_GetEndPointNameFromRouteName__6dWmLibFPCcPc);
        R(4) = R(31);
        R(3) = sp + 16;
        R(5) = sp + 8;
        BL(0x808E1384u, hle_fn_80100270);
        LFS(0, sp + 24);
        LFS(1, sp + 20);
        LFS(2, sp + 16);
        STFS(R(30) + 0, 2);
        STFS(R(30) + 4, 1);
        STFS(R(30) + 8, 0);
        return;
    }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80370000u;
                R(3) = R(4) + 32200;
                LFS(2, D_80377DC8);
                LFS(0, R(3) + 8);
                LFS(1, R(3) + 4);
                STFS(R(30) + 4, 1);
                STFS(R(30) + 0, 2);
                STFS(R(30) + 8, 0);
                return;
            }
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x808E13C4u, hle_fn_2_175420);
}

/* 0x808E1400: probably at create: the routes of the cleared courses shown (by use) */
static void mp_initRouteAnms(GM_CTX) {
    I2_FN(0x808E1400u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(22, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x808E1428u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(26, R(22) + 13204);
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(0) = gm_u32(R(22) + MP_MAP_COUNT);
        if (CMPS(R(25), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(24, 0);
        for (;;) {
            NV_R(27, gm_u32(R(22) + MP_WORLD));
            R(3) = R(26);
            R(4) = R(24);
            BL(0x808E144Cu, hle_fn_800F56B0);
            BL(0x808E1450u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(23, R(3));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(27);
                R(4) = R(23);
                BL(0x808E1468u, hle_IsCourseOmoteClear__6dWmLibFii);
                NV_R(28, R(3));
                R(3) = R(27);
                R(4) = R(23);
                BL(0x808E1478u, hle_IsCourseUraClear__6dWmLibFii);
                NV_R(29, R(3));
                R(3) = R(27);
                R(4) = R(23);
                R(5) = R(24);
                BL(0x808E148Cu, hle_IsCourseFirstOmoteClear__6dWmLibFiii);
                NV_R(30, R(3));
                R(3) = R(27);
                R(4) = R(23);
                R(5) = R(24);
                BL(0x808E14A0u, hle_IsCourseFirstUraClear__6dWmLibFiii);
                cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                R(0) = 1;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(30), 0) == 0) {
                        R(0) = 0;
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                NV_R(28, 1);
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(3), 0) == 0) {
                        NV_R(28, 0);
                    }
                }
                if (CMPS(R(0), 0) == 0) {
                    LFS(1, R(31) - 13796);
                    R(3) = R(22);
                    R(4) = R(25);
                    R(5) = R(24);
                    R(6) = 1;
                    BL(0x808E14F0u, hle_fn_2_173DD0);
                }
                if (CMPS(R(28), 0) == 0) {
                    LFS(1, R(31) - 13796);
                    R(3) = R(22);
                    R(4) = R(25);
                    R(5) = R(24);
                    R(6) = 0;
                    BL(0x808E1510u, hle_fn_2_173DD0);
                }
                R(3) = R(27);
                R(4) = R(23);
                BL(0x808E151Cu, hle_fn_800FD310);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(31) - 13796);
                    R(3) = R(22);
                    R(4) = R(25);
                    R(5) = R(24);
                    R(6) = 1;
                    BL(0x808E153Cu, hle_fn_2_173DD0);
                }
            }
            NV_R(24, R(24) + 1);
            if (CMPS(R(24), 192) >= 0) break;
            GM_LOOP();
        }
        NV_R(26, R(26) + 0x10000u);
        NV_R(25, R(25) + 1);
        NV_R(26, R(26) + 25880);
    }
    R(11) = sp + 48;
}

/* 0x808E1580: probably (this, name): a route's animation set, shown or hidden (by use) */
static void mp_setRouteAnm(GM_CTX) {
    I2_FN(0x808E1580u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(7) = 0x10000u;
    R(6) = cntlzw(R(6));
    R(0) = R(7) + 25880;
    FU(30) = FU(1);
    R(7) = ((int32_t)R(4) * (int32_t)R(0));
    NV_R(23, R(3));
    R(0) = rotl32(R(6), 27) & 0x7FFFFFFu;
    NV_R(24, R(4));
    R(0) = cntlzw(R(0));
    NV_R(25, R(5));
    R(3) = R(3) + R(7);
    NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
    NV_R(28, R(3) + 13204);
    R(4) = R(29);
    R(3) = R(28);
    BL(0x808E15E4u, hle_fn_800F5770);
    R(4) = 0x80940000u;
    NV_R(30, R(3));
    LFS(31, F_1);
    NV_R(27, 0);
    for (;;) {
        if (CMPS(R(27), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(25);
        R(6) = R(27);
        BL(0x808E160Cu, hle_fn_800F5730);
        NV_R(26, R(3));
        R(3) = R(23);
        R(4) = R(26);
        BL(0x808E161Cu, hle_fn_2_1739B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        NV_R(31, R(3));
        int skip_19 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = R(23);
            R(4) = R(26);
            BL(0x808E1634u, hle_fn_2_173F70);
            if (CMPS(R(3), 0) != 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                R(0) = gm_u32(R(23) + MP_CUR_IDX);
                FU(1) = FU(30);
                R(4) = R(26);
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(23) + R(0);
                R(3) = R(3) + 416;
                BL(0x808E1658u, hle_fn_800F0580);
            }
        }
        if (!skip_19) {
            R(3) = gm_u32(R(23) + MP_CUR_IDX);
            if (CMPS(R(24), R(3)) == 0) {
                R(0) = R(31) & 0x4u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = ((int32_t)R(3) * 3064);
                    cr_fcmp(ctx, 0, F(31), F(30));
                    R(4) = R(26);
                    R(3) = R(23) + R(0);
                    R(3) = R(3) + 416;
                    R(5) = ctx->cr;
                    R(5) = rotl32(R(5), 3) & 0x1u;
                    BL(0x808E168Cu, hle_fn_800F02C0);
                }
                R(0) = R(31) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(23) + MP_CUR_IDX);
                    cr_fcmp(ctx, 0, F(31), F(30));
                    R(4) = R(26);
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(23) + R(0);
                    R(3) = R(3) + 416;
                    R(5) = ctx->cr;
                    R(5) = rotl32(R(5), 3) & 0x1u;
                    BL(0x808E16B8u, hle_fn_800F0440);
                }
                R(0) = R(31) & 0x8u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(23) + MP_CUR_IDX);
                    cr_fcmp(ctx, 0, F(31), F(30));
                    R(4) = R(26);
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(23) + R(0);
                    R(3) = R(3) + 416;
                    R(5) = ctx->cr;
                    R(5) = rotl32(R(5), 3) & 0x1u;
                    BL(0x808E16E4u, hle_fn_800F0380);
                }
            }
        }
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 48;
}

/* 0x808E1720: (this, route): whether its start point is the map's start ("W?S", kind 2) (by use) */
static void mp_routeFromStart(GM_CTX) {
    I2_FN(0x808E1720u);
    gptr sp = gm_frame_sp;
    R(3) = R(4);
    R(4) = sp + 8;
    BL(0x808E1738u, hle_GetStartPointNameFromRouteName__6dWmLibFPCcPc);
    R(3) = sp + 8;
    BL(0x808E1740u, hle_fn_800F9970);
    R(0) = R(3) - 2;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808E1760: at create: the map model's nodes walked - each node's actor (the course and object actors, the start, the decorations) created (by use) */
static void mp_createNodeActors(GM_CTX) {
    I2_FN(0x808E1760u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    NV_R(21, R(3));
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 424;
    BL(0x808E178Cu, hle_fn_80168400);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = -1;
    NV_R(27, gm_u32(INFO_P));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x808E17A8u, hle_getSaveGame__10dSaveMng_cFSc);
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(21) + MP_CUR_IDX);
    R(3) = gm_u8(R(3) - 23986);
    NV_R(26, 0);
    if (CMPS(R(3), R(0)) == 0) {
        BL(0x808E17C4u, hle_fn_800FCBB0);
        NV_R(26, R(3));
    }
    R(3) = R(21);
    BL(0x808E17D0u, hle_fn_2_174630);
    NV_R(29, 0x10000u);
    NV_R(25, 0);
    NV_R(30, 0x80980000u);
    NV_R(28, R(29) + 25880);
    for (;;) {
        R(3) = sp + 12;
        BL(0x808E1C24u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(25), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(25);
        R(3) = sp + 12;
        BL(0x808E17F0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        gm_set_u32(sp + 8, R(3));
        R(0) = gm_u32(R(3) + 92);
        if (CMPS(R(0), 0) != 0) {
            NV_R(20, R(3) + R(0));
        } else {
            NV_R(20, 0);
        }
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, R(3) + R(0));
        } else {
            NV_R(31, 0);
        }
        R(0) = gm_u32(R(21) + MP_CUR_IDX);
        R(4) = R(31);
        NV_R(23, 0);
        R(0) = ((int32_t)R(0) * (int32_t)R(28));
        R(3) = R(21) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808E1840u, hle_fn_800F53A0);
        R(4) = gm_u8(R(31) + 0);
        NV_R(22, R(3));
        NV_R(24, rotl32(R(3), 8) & 0xFF00u);
        R(0) = (int8_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 75);
        int skip_26 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) == 0) {
                skip_26 = 1;
            }
            if (!skip_26) {
                R(0) = gm_u32(R(3) + 20);
                R(0) = R(0) & 0xFFFFFEFFu;
                gm_set_u32(R(3) + 20, R(0));
                skip_26 = 1;
            }
        }
        if (!skip_26) {
            if (CMPS(R(0), 70) == 0) {
                R(3) = R(21);
                R(4) = R(25);
                R(5) = sp + 28;
                BL(0x808E188Cu, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
                R(3) = gm_u32(R(21) + MP_CUR_IDX);
                R(0) = R(29) + 25880;
                R(4) = R(22);
                R(5) = 2;
                R(0) = ((int32_t)R(3) * (int32_t)R(0));
                R(3) = R(21) + R(0);
                R(3) = R(3) + 13204;
                BL(0x808E18ACu, hle_fn_800F57A0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(24, R(24) | 0xFFu);
                }
                R(3) = gm_u32(R(21) + MP_CUR_IDX);
                R(0) = R(29) + 25880;
                R(4) = R(22);
                R(5) = 1024;
                R(0) = ((int32_t)R(3) * (int32_t)R(0));
                R(3) = R(21) + R(0);
                R(3) = R(3) + 13204;
                BL(0x808E18D8u, hle_fn_800F57A0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_21 = 0;
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(31) + 1);
                    R(5) = sp + 28;
                    R(3) = 642;
                    R(6) = 0;
                    R(4) = (int8_t)R(0);
                    R(0) = R(4) - 97;
                    R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                    R(0) = R(0) | 0xFFu;
                    R(4) = R(24) | R(0);
                    BL(0x808E1908u, hle_fn_800F29F0);
                    NV_R(23, R(3));
                    skip_21 = 1;
                }
                if (!skip_21) {
                    R(3) = gm_u32(R(21) + MP_CUR_IDX);
                    R(0) = R(29) + 25880;
                    R(4) = R(22);
                    R(5) = 0x100000u;
                    R(0) = ((int32_t)R(3) * (int32_t)R(0));
                    R(3) = R(21) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x808E1930u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = gm_u8(R(31) + 3);
                        R(5) = sp + 28;
                        R(3) = 677;
                        R(6) = 0;
                        R(0) = R(4) - 49;
                        R(4) = R(0) & 0xFFu;
                        BL(0x808E1954u, hle_fn_800F29F0);
                        NV_R(23, R(3));
                        skip_21 = 1;
                    }
                    if (!skip_21) {
                        R(3) = gm_u32(R(21) + MP_CUR_IDX);
                        R(0) = R(29) + 25880;
                        R(4) = R(22);
                        R(5) = 2048;
                        R(0) = ((int32_t)R(3) * (int32_t)R(0));
                        R(3) = R(21) + R(0);
                        R(3) = R(3) + 13204;
                        BL(0x808E197Cu, hle_fn_800F57A0);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u8(R(31) + 3);
                            R(5) = sp + 28;
                            R(3) = 632;
                            R(6) = 0;
                            R(7) = (int8_t)R(0);
                            R(4) = R(7) - 48;
                            { uint32_t a_ = R(7); R(0) = 0x30u - a_; ctx->xer_ca = 0x30u >= a_; }
                            R(0) = ~(R(4) | R(0));
                            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
                            R(0) = R(29) & ~R(0);
                            R(0) = R(0) | 0xFFu;
                            R(4) = R(24) | R(0);
                            BL(0x808E19B8u, hle_fn_800F29F0);
                            NV_R(23, R(3));
                        }
                    }
                }
                R(3) = gm_u32(sp + 8);
                if (CMPS(R(3), 0) == 0) {
                    skip_26 = 1;
                }
                if (!skip_26) {
                    R(0) = gm_u32(R(3) + 20);
                    R(0) = R(0) & 0xFFFFFEFFu;
                    gm_set_u32(R(3) + 20, R(0));
                    skip_26 = 1;
                }
            }
            if (!skip_26) {
                if (CMPS(R(0), 87) == 0) {
                    R(0) = gm_u8(R(31) + 2);
                    if (CMPS(R(0), 83) == 0) {
                        skip_26 = 1;
                    }
                }
                if (!skip_26) {
                    R(0) = (int8_t)R(4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 87);
                    int skip_24 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        skip_24 = 1;
                    }
                    if (!skip_24) {
                        R(0) = gm_u8(R(31) + 2);
                        R(3) = (int8_t)R(0);
                        R(0) = R(3) - 48;
                        if (CMPU(R(0), 0x28u) > 0) {
                            skip_24 = 1;
                        }
                        if (!skip_24) {
                            R(3) = R(30) + 18292;
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(3) = gm_u32(R(3) + R(0));
                            ctx->ctr = R(3);
                            switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
                            case 0x808E1A20u: {
                                R(0) = gm_u32(R(21) + MP_CUR_IDX);
                                R(3) = R(21) + 0x60000u;
                                R(4) = R(31);
                                R(0) = ((int32_t)R(0) * 16136);
                                R(3) = R(3) + R(0);
                                R(3) = R(3) - 14348;
                                BL(0x808E1A3Cu, hle_fn_800F31E0);
                                NV_R(31, R(3));
                                R(3) = R(21);
                                R(4) = R(25);
                                R(5) = sp + 28;
                                BL(0x808E1A50u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
                                R(0) = R(31) & 0xFFu;
                                R(5) = sp + 28;
                                NV_R(24, R(24) | R(0));
                                R(3) = 638;
                                R(4) = R(24);
                                R(6) = 0;
                                BL(0x808E1A6Cu, hle_fn_800F29F0);
                                NV_R(23, R(3));
                                BL(0x808E1A74u, hle_fn_800FCA50);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                int skip_23 = 0;
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(21) + MP_WORLD);
                                    R(0) = R(0) & 0xFFu;
                                    R(3) = R(27) + R(0);
                                    R(0) = gm_u8(R(3) + 917);
                                    if (CMPS(R(31), R(0)) == 0) {
                                        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                                        int skip_20 = 0;
                                        if (CR_BIT(ctx, 2)) {
                                            BL(0x808E1AA0u, hle_fn_800FCAE0);
                                            if (CMPS(R(3), 0) == 0) skip_20 = 1;
                                        }
                                        if (!skip_20) {
                                            R(0) = 1;
                                        } else {
                                            R(0) = 0;
                                        }
                                        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                                        R(4) = R(23);
                                        NV_R(24, R(24) | R(0));
                                        R(6) = R(23) + 172;
                                        R(5) = R(24);
                                        R(3) = 679;
                                        R(7) = 0;
                                        BL(0x808E1AD4u, hle_fn_800F2A00);
                                        gm_set_u32(R(3) + 388, R(25));
                                    }
                                    if (CMPS(R(26), 0) == 0) {
                                        skip_23 = 1;
                                    }
                                    if (!skip_23) {
                                        R(0) = gm_u32(R(21) + MP_WORLD);
                                        R(0) = R(0) & 0xFFu;
                                        R(3) = R(27) + R(0);
                                        R(0) = gm_u8(R(3) + 927);
                                        if (CMPS(R(31), R(0)) != 0) {
                                            skip_23 = 1;
                                        }
                                        if (!skip_23) {
                                            R(4) = R(23);
                                            R(5) = R(24) | 0x20000u;
                                            R(6) = R(23) + 172;
                                            R(3) = 679;
                                            R(7) = 0;
                                            BL(0x808E1B10u, hle_fn_800F2A00);
                                            gm_set_u32(R(3) + 388, R(25));
                                            skip_23 = 1;
                                        }
                                    }
                                }
                                if (!skip_23) {
                                    BL(0x808E1B1Cu, hle_CheckIfSinglePlayer);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(3) = gm_u32(R(21) + MP_WORLD);
                                        R(0) = R(3) & 0xFFu;
                                        R(4) = R(27) + R(0);
                                        R(0) = gm_u8(R(4) + 917);
                                        if (CMPS(R(31), R(0)) == 0) {
                                            BL(0x808E1B40u, hle_fn_800FCA20);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(3) = 633;
                                                R(4) = 0;
                                                BL(0x808E1B54u, hle_search__7fBase_cF6ActorsP7fBase_c);
                                                R(0) = gm_u8(R(3) + 512);
                                                if (CMPS(R(0), 0) != 0) {
                                                    R(4) = R(23);
                                                    R(5) = R(24) | 0x20000u;
                                                    R(6) = R(23) + 172;
                                                    R(3) = 679;
                                                    R(7) = 0;
                                                    BL(0x808E1B78u, hle_fn_800F2A00);
                                                    gm_set_u32(R(3) + 388, R(25));
                                                }
                                            }
                                        }
                                    }
                                }
                                R(3) = gm_u32(sp + 8);
                                if (CMPS(R(3), 0) == 0) {
                                    skip_26 = 1;
                                    break;
                                }
                                R(0) = gm_u32(R(3) + 20);
                                R(0) = R(0) & 0xFFFFFEFFu;
                                gm_set_u32(R(3) + 20, R(0));
                                skip_26 = 1;
                                break;
                            }
                            case 0x808E1B98u: {
                                break;
                            }
                            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
                            }
                        }
                    }
                    if (!skip_26) {
                        cr_cmp_s(ctx, 0, (int32_t)R(20), 0);
                        int skip_25 = 0;
                        if (CR_BIT(ctx, 2)) {
                            skip_25 = 1;
                        }
                        if (!skip_25) {
                            R(3) = gm_u32(R(21) + MP_CUR_IDX);
                            R(0) = R(29) + 25880;
                            R(4) = gm_u32(R(20) + 8);
                            R(0) = ((int32_t)R(3) * (int32_t)R(0));
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                            R(3) = R(21) + R(0);
                            R(3) = R(3) + 13204;
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = R(20) + R(4);
                            } else {
                                R(4) = 0;
                            }
                            BL(0x808E1BD0u, hle_fn_800F53A0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(5) = R(3);
                            if (CR_BIT(ctx, 0)) {
                                R(3) = R(21);
                                R(4) = sp + 8;
                                BL(0x808E1BE8u, hle_fn_2_174940);
                                skip_26 = 1;
                            }
                            if (!skip_26) {
                                R(3) = R(21);
                                R(4) = sp + 8;
                                BL(0x808E1BF8u, hle_fn_2_174760);
                                NV_R(23, R(3));
                                skip_26 = 1;
                            }
                        }
                        if (!skip_26) {
                            R(3) = R(21);
                            R(4) = sp + 8;
                            BL(0x808E1C0Cu, hle_fn_2_174940);
                        }
                    }
                }
            }
        }
        if (CMPS(R(23), 0) != 0) {
            gm_set_u32(R(23) + 388, R(25));
        }
        NV_R(25, R(25) + 1);
    }
    R(3) = 679;
    R(4) = 0;
    BL(0x808E1C38u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80370000u;
        R(5) = sp + 16;
        R(4) = R(3) + 32200;
        LFS(2, D_80377DC8);
        LFS(0, R(4) + 8);
        R(3) = 679;
        LFS(1, R(4) + 4);
        R(4) = 0x30000u;
        STFS(sp + 16, 2);
        R(6) = 0;
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x808E1C74u, hle_fn_800F29F0);
        R(0) = 0;
        gm_set_u32(R(3) + 388, R(0));
    }
    R(0) = gm_u32(R(21) + MP_WORLD);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 3) != 0) {
            if (CMPS(R(0), 6) == 0) {
                NV_R(20, 0);
                for (;;) {
                    R(4) = R(21);
                    R(5) = R(20);
                    R(3) = 672;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x808E1CE4u, hle_fn_800F2A00);
                    NV_R(20, R(20) + 1);
                    if (CMPS(R(20), 3) >= 0) break;
                    GM_LOOP();
                }
                R(4) = R(21);
                R(3) = 673;
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x808E1D08u, hle_fn_800F2A00);
                NV_R(20, 0);
                for (;;) {
                    R(4) = R(21);
                    R(5) = R(20);
                    R(3) = 674;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x808E1D24u, hle_fn_800F2A00);
                    NV_R(20, R(20) + 1);
                    if (CMPS(R(20), 2) >= 0) break;
                    GM_LOOP();
                }
                R(3) = 0;
                BL(0x808E1DC0u, hle_fn_2_1613F0);
                R(11) = sp + 96;
                return;
            }
            if (CMPS(R(0), 4) == 0) {
                R(4) = R(21);
                R(3) = 685;
                R(5) = 0;
                R(6) = 0;
                R(7) = 0;
                BL(0x808E1D4Cu, hle_fn_800F2A00);
                R(3) = gm_u32(R(21) + MP_WORLD);
                BL(0x808E1D54u, hle_fn_800FC970);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(20, 0x80430000u);
                    R(4) = gm_u32(R(21) + MP_WORLD);
                    R(3) = gm_u32(INFO_P);
                    R(5) = 0;
                    BL(0x808E1D70u, hle_fn_800BBC50);
                    R(3) = gm_u32(R(20) - 24708);
                    R(5) = 0;
                    R(4) = gm_u32(R(21) + MP_WORLD);
                    BL(0x808E1D80u, hle_fn_800BBC60);
                    R(3) = 0;
                    BL(0x808E1DC0u, hle_fn_2_1613F0);
                    R(11) = sp + 96;
                    return;
                }
                R(4) = R(21);
                R(6) = R(21) + 172;
                R(7) = R(21) + 256;
                R(3) = 624;
                R(5) = 0;
                BL(0x808E1D9Cu, hle_fn_800F2A00);
                R(3) = 0;
                BL(0x808E1DC0u, hle_fn_2_1613F0);
                R(11) = sp + 96;
                return;
            }
            if (CMPS(R(0), 5) == 0) {
                R(4) = R(21);
                R(3) = 674;
                R(5) = 3;
                R(6) = 0;
                R(7) = 0;
                BL(0x808E1DB8u, hle_fn_800F2A00);
                R(3) = 0;
                BL(0x808E1DC0u, hle_fn_2_1613F0);
                R(11) = sp + 96;
                return;
            }
            R(3) = 0;
            BL(0x808E1DC0u, hle_fn_2_1613F0);
            R(11) = sp + 96;
            return;
        }
    }
    R(4) = R(21);
    R(3) = 668;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x808E1CC4u, hle_fn_800F2A00);
    R(3) = 0;
    BL(0x808E1DC0u, hle_fn_2_1613F0);
    R(11) = sp + 96;
}

/* 0x808E1DE0: probably the start point's node "W<world>S" and its actor (by use) */
static void mp_createStart(GM_CTX) {
    I2_FN(0x808E1DE0u);
    gptr sp = gm_frame_sp;
    R(7) = 0;
    R(5) = 0;
    R(0) = 87;
    R(4) = sp + 8;
    NV_R(29, R(3));
    gm_set_u8(sp + 8, (uint8_t)R(0));
    R(0) = 83;
    R(6) = gm_u32(R(3) + MP_WORLD);
    R(6) = R(6) + 49;
    gm_set_u8(sp + 9, (uint8_t)R(6));
    gm_set_u8(sp + 10, (uint8_t)R(0));
    gm_set_u8(sp + 11, (uint8_t)R(7));
    BL(0x808E1E2Cu, hle_fn_80100530);
    R(5) = gm_u32(R(29) + MP_CUR_IDX);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = sp + 8;
    NV_R(30, 1);
    R(6) = 0;
    BL(0x808E1E48u, hle_fn_801005C0);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(3) = R(29);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 12;
    BL(0x808E1E74u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(0) = gm_u32(R(31) + 8);
    NV_R(30, rotl32(R(30), 8) & 0xFFFFFF00u);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + R(0);
    } else {
        R(3) = 0;
    }
    R(3) = R(3) + 3;
    BL(0x808E1E98u, atoi_802E2108);
    R(4) = 0x80430000u;
    R(3) = rotl32(R(3), 16) & 0xFFFF0000u;
    R(0) = gm_u32(D_8042CF84);
    R(7) = R(30) | R(3);
    R(5) = sp + 12;
    R(3) = 633;
    R(4) = R(7) | R(0);
    R(6) = 0;
    BL(0x808E1EBCu, hle_fn_800F29F0);
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(31) + 12);
    } else {
        R(0) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u32(R(3) + 388, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 20);
        R(0) = R(0) & 0xFFFFFEFFu;
        gm_set_u32(R(31) + 20, R(0));
    }
}

/* 0x808E1F10: (this, node, ?): a node named after a map object (the table at 0x8093CA50: cobKinokoRed .. cobPeachCastle) - its actor created (by use) */
static void mp_createObjActor(GM_CTX) {
    I2_FN(0x808E1F10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, 0x80940000u);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(27, R(27) - 13744);
    NV_R(31, 0);
    for (;;) {
        NV_R(26, gm_u32(R(27) + 0));
        R(3) = R(26);
        BL(0x808E1F48u, strlen_802DC69C);
        R(4) = gm_u32(R(29) + 0);
        R(5) = R(3);
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(4) + R(0);
        } else {
            R(3) = 0;
        }
        R(4) = R(26);
        BL(0x808E1F70u, hle_strncmp);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) + 1);
            NV_R(27, R(27) + 8);
            if (CMPS(R(31), 11) < 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(31), 11) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(4) = gm_u32(R(29) + 0);
        R(0) = gm_u32(R(4) + 92);
        if (CMPS(R(0), 0) != 0) {
            NV_R(27, R(4) + R(0));
        } else {
            NV_R(27, 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(3) = R(28);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = sp + 8;
        BL(0x808E1FD4u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
        R(0) = gm_u32(R(28) + MP_CUR_IDX);
        R(3) = R(28) + 0x60000u;
        R(4) = gm_u32(R(27) + 8);
        R(0) = ((int32_t)R(0) * 16136);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(3) = R(3) + R(0);
        R(3) = R(3) - 14348;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(27) + R(4);
        } else {
            R(4) = 0;
        }
        BL(0x808E2004u, hle_fn_800F31E0);
        R(4) = 0x80940000u;
        R(5) = R(3) & 0xFFu;
        R(4) = R(4) - 13744;
        R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
        R(4) = R(4) + R(0);
        NV_R(27, R(3));
        R(3) = ld16(base, (R(4) + 4));
        R(4) = R(28);
        R(5) = (rotl32(R(30), 8) & 0xFF00u) | (R(5) & ~0xFF00u);
        R(6) = sp + 8;
        R(7) = 0;
        BL(0x808E2034u, hle_fn_800F2A00);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(26, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(29) + 0);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 12);
            } else {
                R(0) = 0;
            }
            gm_set_u32(R(3) + 388, R(0));
        }
        R(3) = gm_u32(R(29) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) & 0xFFFFFEFFu;
            gm_set_u32(R(3) + 20, R(0));
        }
        if (CMPS(R(31), 0) != 0) {
            if (CMPS(R(31), 1) == 0) {
                R(3) = gm_u32(R(28) + MP_WORLD);
                R(4) = R(27);
                R(5) = 128;
                BL(0x808E20B4u, hle_fn_80102700);
                R(3) = R(26);
                R(11) = sp + 48;
                return;
            }
            if (CMPS(R(31), 2) == 0) {
                R(3) = gm_u32(R(28) + MP_WORLD);
                R(4) = R(27);
                R(5) = 512;
                BL(0x808E20C8u, hle_fn_80102700);
                R(3) = R(26);
                R(11) = sp + 48;
                return;
            }
            R(3) = R(26);
            R(11) = sp + 48;
            return;
        }
        R(3) = gm_u32(R(28) + MP_WORLD);
        R(4) = R(27);
        R(5) = 256;
        BL(0x808E20A0u, hle_fn_80102700);
        R(3) = R(26);
        R(11) = sp + 48;
        return;
    }
}

/* 0x808E20F0: (this, node): a node named after a decoration (the table at 0x8093CAA8: cobKiller .. Pakkun) - its actor created (by use) */
static void mp_createDecoration(GM_CTX) {
    I2_FN(0x808E20F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, 0x80940000u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, 0);
    NV_R(31, R(31) - 13656);
    for (;;) {
        NV_R(30, gm_u32(R(31) + 0));
        R(3) = R(30);
        BL(0x808E2124u, strlen_802DC69C);
        R(4) = gm_u32(R(27) + 0);
        NV_R(28, R(3));
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(4) + R(0);
        } else {
            R(3) = 0;
        }
        R(4) = R(30);
        R(5) = R(28);
        BL(0x808E2150u, hle_strncmp);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 8);
            if (CMPS(R(29), 8) < 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(29), 8) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(4) = gm_u32(R(27) + 0);
        R(3) = R(26);
        if (CMPS(R(4), 0) != 0) {
            R(4) = gm_u32(R(4) + 12);
        } else {
            R(4) = 0;
        }
        R(5) = sp + 8;
        BL(0x808E219Cu, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
        NV_R(30, gm_u32(R(27) + 0));
        NV_R(31, 0);
        R(0) = gm_u32(R(30) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30) + R(0);
        } else {
            R(3) = 0;
        }
        BL(0x808E21C0u, strlen_802DC69C);
        R(0) = R(28) + 3;
        if (CMPU(R(3), R(0)) < 0) {
            R(0) = gm_u32(R(30) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(30) + R(0);
            } else {
                R(0) = 0;
            }
            R(3) = R(0) + R(28);
            BL(0x808E21ECu, atoi_802E2108);
            NV_R(31, R(3));
        }
        if (CMPS(R(29), 1) == 0) {
            NV_R(31, R(31) | 0x10000u);
        }
        R(3) = 0x80940000u;
        R(0) = rotl32(R(29), 3) & 0xFFFFFFF8u;
        R(3) = R(3) - 13656;
        R(4) = R(26);
        R(3) = R(3) + R(0);
        R(5) = R(31);
        R(3) = ld16(base, (R(3) + 4));
        R(6) = sp + 8;
        R(7) = 0;
        BL(0x808E2224u, hle_fn_800F2A00);
        R(4) = gm_u32(R(27) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0xFFFFFEFFu;
            gm_set_u32(R(4) + 20, R(0));
        }
        R(11) = sp + 48;
        return;
    }
}

/* 0x808E2260: (this, route): whether a route's courses are cleared (by use) */
static void mp_isRouteCleared(GM_CTX) {
    I2_FN(0x808E2260u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(31, R(3) + 13204);
    NV_R(30, 0);
    int skip_27 = 0;
    for (;;) {
        R(0) = gm_u32(R(26) + MP_MAP_COUNT);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(29, 0);
        for (;;) {
            NV_R(28, 0);
            for (;;) {
                R(3) = R(31);
                R(5) = R(29);
                R(4) = 1;
                BL(0x808E22D0u, hle_fn_800F5770);
                if (CMPS(R(28), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(31);
                R(5) = R(29);
                R(6) = R(28);
                R(4) = 1;
                BL(0x808E22A8u, hle_fn_800F5730);
                R(4) = R(3);
                R(3) = R(27);
                BL(0x808E22B4u, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    skip_27 = 1;
                    break;
                }
                NV_R(28, R(28) + 1);
            }
            if (skip_27) break;
            NV_R(28, 0);
            for (;;) {
                R(3) = R(31);
                R(5) = R(29);
                R(4) = 0;
                BL(0x808E231Cu, hle_fn_800F5770);
                if (CMPS(R(28), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(31);
                R(5) = R(29);
                R(6) = R(28);
                R(4) = 0;
                BL(0x808E22F4u, hle_fn_800F5730);
                R(4) = R(3);
                R(3) = R(27);
                BL(0x808E2300u, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    skip_27 = 1;
                    break;
                }
                NV_R(28, R(28) + 1);
            }
            if (skip_27) break;
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 192) >= 0) break;
            GM_LOOP();
        }
        if (skip_27) break;
        NV_R(31, R(31) + 0x10000u);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 25880);
    }
    if (!skip_27) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(26);
    R(4) = R(27);
    BL(0x808E235Cu, hle_fn_2_174CD0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x808E2390: probably (this, a, b): whether the switch (dInfo_c, fn_800BBC70) allows the route between the points a and b (by use) */
static void mp_isRouteSwitchOk(GM_CTX) {
    I2_FN(0x808E2390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(3) = 0x80430000u;
    NV_R(28, R(4));
    R(3) = gm_u32(R(3) - 24708);
    R(4) = gm_u32(R(27) + MP_WORLD);
    NV_R(29, R(5));
    BL(0x808E23C0u, hle_fn_800BBC70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    NV_R(31, 0x10000u);
    R(3) = gm_u32(R(27) + MP_CUR_IDX);
    R(0) = R(31) + 25880;
    R(4) = R(28);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(5) = R(29);
    R(3) = R(27) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808E23F8u, hle_fn_800F5850);
    R(5) = gm_u32(R(27) + MP_CUR_IDX);
    R(0) = R(31) + 25880;
    R(4) = R(3);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(27) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808E2414u, hle_fn_800F5950);
    if (CMPS(R(30), 1) != 0) {
        if (CMPS(R(30), 2) == 0) {
            R(0) = R(3) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                R(11) = sp + 32;
                return;
            }
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        if (CMPS(R(30), 3) == 0) {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(11) = sp + 32;
                return;
            }
            R(3) = 1;
            R(11) = sp + 32;
            return;
        }
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x808E2480: (this, route): whether the course of the route's point is cleared, either exit (by use) */
static void mp_routeCourseCleared(GM_CTX) {
    I2_FN(0x808E2480u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(25, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    NV_R(26, R(4));
    R(4) = -1;
    BL(0x808E24ACu, hle_getSaveGame__10dSaveMng_cFSc);
    R(3) = 0x80430000u;
    NV_R(31, R(25) + 13204);
    NV_R(30, gm_u32(D_8042CF84));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + MP_MAP_COUNT);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(28, 0);
        for (;;) {
            NV_R(27, 0);
            for (;;) {
                R(3) = R(31);
                R(5) = R(28);
                R(4) = 1;
                BL(0x808E254Cu, hle_fn_800F5770);
                if (CMPS(R(27), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(31);
                R(5) = R(28);
                R(6) = R(27);
                R(4) = 1;
                BL(0x808E24E0u, hle_fn_800F5730);
                R(4) = R(3);
                R(3) = R(26);
                BL(0x808E24ECu, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31);
                    R(4) = R(28);
                    BL(0x808E2500u, hle_fn_800F56B0);
                    BL(0x808E2504u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                    R(4) = R(3);
                    int skip_28 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), R(30)) != 0) skip_28 = 1;
                    }
                    if (!skip_28) {
                        R(3) = 1;
                    } else {
                        R(3) = gm_u32(R(25) + MP_WORLD);
                        BL(0x808E2528u, hle_IsCourseOmoteClear__6dWmLibFii);
                    }
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        R(11) = sp + 48;
                        return;
                    }
                }
                NV_R(27, R(27) + 1);
            }
            NV_R(27, 0);
            for (;;) {
                R(3) = R(31);
                R(5) = R(28);
                R(4) = 0;
                BL(0x808E25DCu, hle_fn_800F5770);
                if (CMPS(R(27), R(3)) >= 0) break;
                GM_LOOP();
                R(3) = R(31);
                R(5) = R(28);
                R(6) = R(27);
                R(4) = 0;
                BL(0x808E2570u, hle_fn_800F5730);
                R(4) = R(3);
                R(3) = R(26);
                BL(0x808E257Cu, hle_strcmp);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31);
                    R(4) = R(28);
                    BL(0x808E2590u, hle_fn_800F56B0);
                    BL(0x808E2594u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                    R(4) = R(3);
                    int skip_29 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        if (CMPS(R(3), R(30)) != 0) skip_29 = 1;
                    }
                    if (!skip_29) {
                        R(3) = 1;
                    } else {
                        R(3) = gm_u32(R(25) + MP_WORLD);
                        BL(0x808E25B8u, hle_IsCourseUraClear__6dWmLibFii);
                    }
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        R(11) = sp + 48;
                        return;
                    }
                }
                NV_R(27, R(27) + 1);
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 192) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 0x10000u);
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 25880);
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x808E2630: (this, point index, k): its neighbour k's index, -1 (by use) */
static void mp_neighbourIndex(GM_CTX) {
    I2_FN(0x808E2630u);
    NV_R(30, R(5));
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E2660u, hle_GetPointFromIndex__12dWmConnect_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = -1;
        return;
    }
    R(4) = R(30);
    BL(0x808E267Cu, hle_fn_800F33C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x808E2690u, hle_fn_800F33C0);
        R(3) = gm_u32(R(3) + 76);
        return;
    }
    R(3) = -1;
}

/* 0x808E26C0: (this, point index, k): the route action of its link k (by use) */
static void mp_linkAction(GM_CTX) {
    I2_FN(0x808E26C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E26ECu, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    NV_R(31, gm_u32(sp + 12));
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 48);
}

/* 0x808E2710: (this, point index): the first of its links' actions that is set, -1 (by use) */
static void mp_firstLinkAction(GM_CTX) {
    I2_FN(0x808E2710u);
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E2734u, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(0) = gm_u32(R(3) + 48);
    if (CMPS(R(0), -1) == 0) {
        R(0) = gm_u32(R(3) + 52);
        if (CMPS(R(0), -1) == 0) {
            R(3) = R(3) + 8;
            R(0) = gm_u32(R(3) + 48);
            if (CMPS(R(0), -1) == 0) {
                R(0) = gm_u32(R(3) + 52);
                if (CMPS(R(0), -1) == 0) {
                    R(0) = gm_u32(R(3) + 56);
                    if (CMPS(R(0), -1) == 0) {
                        R(0) = gm_u32(R(3) + 60);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
                    }
                }
            }
        }
    }
    R(3) = R(0);
}

/* 0x808E2790: (this, point index): its course number, -1 (by use) */
static void mp_pointCourse(GM_CTX) {
    I2_FN(0x808E2790u);
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E27B4u, hle_GetPointFromIndex__12dWmConnect_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = -1;
    } else {
        R(3) = gm_u32(R(3) + 72);
    }
}

/* 0x808E27E0: (this, point index): whether the walk stops there (+ 80) (by use) */
static void mp_pointStops(GM_CTX) {
    I2_FN(0x808E27E0u);
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E2804u, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(3) = gm_u32(R(3) + 80);
}

/* 0x808E2820: probably a route of the opening shown along its points ("Rstone": the stones' sound) (by use) */
static void mp_openRouteStep(GM_CTX) {
    I2_FN(0x808E2820u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(27, gm_u32(R(3) + MP_OPEN_A + NL_CUR));
    NV_R(31, 0x80940000u);
    NV_R(26, R(3));
    R(0) = ((int32_t)R(27) * 10);
    NV_R(31, R(31) - 13800);
    R(3) = R(3) + R(0);
    NV_R(30, R(3) + 12672);
    R(3) = R(30);
    BL(0x808E2858u, strlen_802DC69C);
    { uint32_t a_ = R(3); R(6) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(6) < a_; }
    CR0(ctx, R(6));
    NV_R(29, R(3));
    R(0) = R(6) + 1;
    R(3) = R(30) + R(6);
    ctx->ctr = R(0);
    if (!CR_BIT(ctx, 0)) {
        for (;;) {
            R(5) = gm_u8(R(3) + 0);
            R(4) = 0;
            R(0) = R(5) - 48;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x9u) <= 0) {
                R(4) = 1;
            }
            if (CMPS(R(4), 0) == 0) {
                NV_R(29, R(6));
                break;
            }
            R(6) = R(6) - 1;
            R(3) = R(3) - 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u32(R(26) + MP_CUR_IDX);
    R(4) = R(30);
    LFS(1, R(31) + 4);
    R(0) = ((int32_t)R(0) * 3064);
    LFS(2, R(31) + 8);
    R(3) = R(26) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E28C8u, hle_fn_800F0090);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(26) + MP_CUR_IDX);
        NV_R(28, 0);
        R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
        R(3) = ((int32_t)R(3) * 3064);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(26) + R(3);
        R(4) = R(26) + R(0);
        R(3) = R(3) + 416;
        R(4) = R(4) + 12672;
        BL(0x808E28F8u, hle_fn_800F0CC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(26) + MP_CUR_IDX);
            R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
            R(3) = ((int32_t)R(3) * 3064);
            LFS(1, R(31) + 4);
            LFS(2, R(31) + 40);
            R(0) = ((int32_t)R(0) * 10);
            R(3) = R(26) + R(3);
            R(4) = R(26) + R(0);
            R(3) = R(3) + 416;
            R(4) = R(4) + 12672;
            BL(0x808E292Cu, hle_fn_800F0630);
            NV_R(28, 1);
        }
        R(3) = gm_u32(R(26) + MP_CUR_IDX);
        R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
        R(3) = ((int32_t)R(3) * 3064);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(26) + R(3);
        R(4) = R(26) + R(0);
        R(3) = R(3) + 416;
        R(4) = R(4) + 12672;
        BL(0x808E2954u, hle_fn_800F0C10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(26) + MP_CUR_IDX);
            R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
            R(3) = ((int32_t)R(3) * 3064);
            LFS(1, R(31) + 4);
            LFS(2, R(31) + 8);
            R(0) = ((int32_t)R(0) * 10);
            R(3) = R(26) + R(3);
            R(4) = R(26) + R(0);
            R(3) = R(3) + 416;
            R(4) = R(4) + 12672;
            BL(0x808E2988u, hle_fn_800F09E0);
            NV_R(28, R(28) + 1);
        }
        if (CMPS(R(28), 0) > 0) {
            for (;;) {
                R(0) = gm_u32(R(26) + MP_OPEN_A + NL_COUNT);
                if (CMPS(R(27), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
                R(4) = R(30);
                R(5) = R(29);
                R(0) = R(3) + 1;
                gm_set_u32(R(26) + MP_OPEN_A + NL_CUR, R(0));
                R(0) = ((int32_t)R(0) * 10);
                R(3) = R(26) + R(0);
                NV_R(28, R(3) + 12672);
                R(3) = R(28);
                BL(0x808E29C0u, hle_strncmp);
                if (CMPS(R(3), 0) != 0) break;
                R(0) = gm_u32(R(26) + MP_CUR_IDX);
                R(4) = R(28);
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(26) + R(0);
                R(3) = R(3) + 416;
                BL(0x808E29E0u, hle_fn_800F0CC0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(26) + MP_CUR_IDX);
                    R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
                    R(3) = ((int32_t)R(3) * 3064);
                    LFS(1, R(31) + 4);
                    LFS(2, R(31) + 40);
                    R(0) = ((int32_t)R(0) * 10);
                    R(3) = R(26) + R(3);
                    R(4) = R(26) + R(0);
                    R(3) = R(3) + 416;
                    R(4) = R(4) + 12672;
                    BL(0x808E2A14u, hle_fn_800F0630);
                }
                R(3) = gm_u32(R(26) + MP_CUR_IDX);
                R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
                R(3) = ((int32_t)R(3) * 3064);
                R(0) = ((int32_t)R(0) * 10);
                R(3) = R(26) + R(3);
                R(4) = R(26) + R(0);
                R(3) = R(3) + 416;
                R(4) = R(4) + 12672;
                BL(0x808E2A38u, hle_fn_800F0C10);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(26) + MP_CUR_IDX);
                    R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
                    R(3) = ((int32_t)R(3) * 3064);
                    LFS(1, R(31) + 4);
                    LFS(2, R(31) + 8);
                    R(0) = ((int32_t)R(0) * 10);
                    R(3) = R(26) + R(3);
                    R(4) = R(26) + R(0);
                    R(3) = R(3) + 416;
                    R(4) = R(4) + 12672;
                    BL(0x808E2A6Cu, hle_fn_800F09E0);
                }
                NV_R(27, R(27) + 1);
            }
            R(4) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
            R(3) = (uint32_t)-(int32_t)R(4);
            R(0) = R(4) - 1;
            R(3) = R(3) & ~R(4);
            { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
            R(0) = R(0) & R(3);
            gm_set_u32(R(26) + MP_OPEN_A + NL_CUR, R(0));
        }
    }
    R(0) = gm_u32(R(26) + MP_OPEN_A + NL_CUR);
    R(4) = 0x80980000u;
    R(4) = R(4) + 18648;
    R(5) = 6;
    R(0) = ((int32_t)R(0) * 10);
    R(3) = R(26) + R(0);
    R(3) = R(3) + 12672;
    BL(0x808E2AB8u, hle_strncmp);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(26);
        R(3) = sp + 44;
        BL(0x808E2ACCu, hle_fn_2_173A90);
        R(4) = R(26);
        R(3) = sp + 32;
        BL(0x808E2AD8u, hle_fn_2_173B80);
        LFS(3, sp + 52);
        R(3) = 0x80430000u;
        LFS(2, sp + 40);
        R(5) = sp + 8;
        LFS(1, sp + 48);
        R(4) = 30;
        FS(2, F(3) + F(2));
        LFS(0, sp + 36);
        LFS(5, R(31) + 208);
        R(6) = 1;
        FS(3, F(1) + F(0));
        LFS(1, sp + 44);
        LFS(0, sp + 32);
        FS(4, F(2) * F(5));
        STFS(sp + 28, 2);
        FS(0, F(1) + F(0));
        R(3) = gm_u32(R(3) - 23940);
        FS(1, F(3) * F(5));
        STFS(sp + 24, 3);
        FS(2, F(0) * F(5));
        STFS(sp + 20, 0);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 4);
        BL(0x808E2B3Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    }
    R(11) = sp + 80;
}

/* 0x808E2B60: whether all 192 WM_COURSE actors are ready (fn_2_1611F0) (by use) */
static void mp_allCoursesReady(GM_CTX) {
    I2_FN(0x808E2B60u);
    NV_R(31, 1);
    NV_R(30, 0);
    for (;;) {
        R(4) = R(30);
        R(3) = 638;
        BL(0x808E2B88u, hle_fn_800F9BE0);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808E2B94u, hle_fn_2_1611F0);
            R(3) = R(31) & R(3);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            NV_R(31, rotl32(R(0), 1) & 0x1u);
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 192) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}

/* 0x808E2BD0: probably the opening's next route animation (by use) */
static void mp_nextRouteAnm(GM_CTX) {
    I2_FN(0x808E2BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 13196);
    R(0) = gm_u32(R(4) + 12836);
    R(3) = ((int32_t)R(5) * 3064);
    R(3) = R(4) + R(3);
    R(0) = ((int32_t)R(0) * 10);
    R(3) = R(3) + 416;
    R(4) = R(4) + R(0);
    R(4) = R(4) + 12672;
    BL(0x808E2C10u, hle_fn_800F0C10);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 13196);
        R(0) = gm_u32(R(31) + 12836);
        R(3) = ((int32_t)R(3) * 3064);
        R(0) = ((int32_t)R(0) * 10);
        R(3) = R(31) + R(3);
        R(4) = R(31) + R(0);
        R(3) = R(3) + 416;
        R(4) = R(4) + 12672;
        BL(0x808E2C3Cu, hle_fn_800F0CC0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(31) + 13196);
            R(0) = gm_u32(R(31) + 12836);
            R(3) = ((int32_t)R(3) * 3064);
            R(0) = ((int32_t)R(0) * 10);
            R(3) = R(31) + R(3);
            R(4) = R(31) + R(0);
            R(3) = R(3) + 416;
            R(4) = R(4) + 12672;
            BL(0x808E2C68u, hle_fn_800F0B60);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0x80370000u;
                R(3) = R(4) + 32200;
                LFS(2, D_80377DC8);
                LFS(0, R(3) + 8);
                LFS(1, R(3) + 4);
                STFS(R(30) + 4, 1);
                STFS(R(30) + 0, 2);
                STFS(R(30) + 8, 0);
                return;
            }
        }
    }
    R(3) = gm_u32(R(31) + 13196);
    R(5) = sp + 8;
    R(0) = gm_u32(R(31) + 12836);
    R(3) = ((int32_t)R(3) * 3064);
    R(0) = ((int32_t)R(0) * 10);
    R(3) = R(31) + R(3);
    R(4) = R(31) + R(0);
    R(3) = R(3) + 416;
    R(4) = R(4) + 12672;
    BL(0x808E2C98u, hle_fn_800F0EC0);
    LFS(0, sp + 16);
    LFS(1, sp + 12);
    LFS(2, sp + 8);
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
}

/* 0x808E2CF0: probably whether the opening's route animations are done (by use) */
static void mp_routeAnmsDone(GM_CTX) {
    I2_FN(0x808E2CF0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + MP_OPEN_A + NL_CUR);
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    R(4) = ((int32_t)R(4) * 10);
    R(4) = R(3) + R(4);
    R(0) = ((int32_t)R(0) * 3064);
    NV_R(31, R(4) + 12672);
    R(3) = R(3) + R(0);
    R(4) = R(31);
    R(3) = R(3) + 416;
    BL(0x808E2D30u, hle_fn_800F0C10);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + MP_CUR_IDX);
        R(4) = R(31);
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(30) + R(0);
        R(3) = R(3) + 416;
        BL(0x808E2D50u, hle_fn_800F0CC0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(4) = R(31);
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(30) + R(0);
            R(3) = R(3) + 416;
            BL(0x808E2D70u, hle_fn_800F0B60);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(30) + MP_CUR_IDX);
                R(4) = R(31);
                R(0) = ((int32_t)R(0) * 3064);
                R(3) = R(30) + R(0);
                R(3) = R(3) + 416;
                BL(0x808E2D90u, hle_fn_800F0D50);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x808E2DC0: (this, ?, point index): whether the point has one neighbour only (not world 8's "W8C0") (by use) */
static void mp_isDeadEnd(GM_CTX) {
    I2_FN(0x808E2DC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + MP_CUR_IDX);
    NV_R(28, R(5));
    R(5) = R(3) + 0x60000u;
    NV_R(27, R(3));
    R(0) = ((int32_t)R(0) * 16136);
    R(4) = R(28);
    R(3) = R(5) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808E2DF8u, hle_GetPointFromIndex__12dWmConnect_cFi);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x808E2E10u, hle_fn_800F33C0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, R(30) + 1);
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 6) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x7u) == 0) {
        R(4) = 0x80980000u;
        R(3) = R(27);
        R(4) = R(4) + 18656;
        BL(0x808E2E48u, hle_fn_801002C0);
        if (CMPS(R(28), R(3)) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
    }
    if (CMPS(R(30), 1) == 0) {
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x808E2E90: (this, point index): whether it is world 7's point "F7C0" (the table at 0x809846E0) (by use) */
static void mp_isF7C0(GM_CTX) {
    I2_FN(0x808E2E90u);
    R(5) = 0x80430000u;
    R(6) = 0x80980000u;
    NV_R(31, R(4));
    R(0) = gm_u8(WM_WORLD_NO);
    { uint32_t ea_ = R(6) + 18144; R(5) = ld32(base, ea_); R(6) = ea_; }
    if (CMPS(R(5), R(0)) == 0) {
        R(4) = gm_u32(R(6) + 4);
        BL(0x808E2EC4u, hle_fn_801002C0);
        if (CMPS(R(31), R(3)) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x808E2EF0: (out, this, map): the position of the map's start point (by use) */
static void mp_startPos(GM_CTX) {
    I2_FN(0x808E2EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x808E2F14u, hle_fn_801002F0);
    R(5) = R(3);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x808E2F24u, hle_fn_80100270);
    LFS(0, sp + 16);
    LFS(1, sp + 12);
    LFS(2, sp + 8);
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
}

/* 0x808E2F60: probably at create: the map's effects (+ 18080, dWmEffectManager_c) (by use) */
static void mp_createEffects(GM_CTX) {
    I2_FN(0x808E2F60u);
    NV_R(31, 0x80980000u);
    NV_R(31, R(31) + 18080);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + MP_WORLD);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            NV_R(29, 0x80430000u);
            R(3) = gm_u32(EF_MGR_P);
            R(6) = R(31) + 600;
            R(0) = ((int32_t)R(0) * 3064);
            R(4) = 28;
            R(7) = 0;
            R(8) = 0;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E303Cu, hle_fn_80103310);
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(6) = R(31) + 608;
            R(3) = gm_u32(R(29) - 23956);
            R(4) = 29;
            R(0) = ((int32_t)R(0) * 3064);
            R(7) = 0;
            R(8) = 0;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E3064u, hle_fn_80103310);
            return;
        }
        if (CMPS(R(0), 7) == 0) {
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            NV_R(29, 0x80430000u);
            R(3) = gm_u32(EF_MGR_P);
            R(6) = R(31) + 616;
            R(0) = ((int32_t)R(0) * 3064);
            R(4) = 30;
            R(7) = 0;
            R(8) = 0;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E3094u, hle_fn_80103310);
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(6) = R(31) + 616;
            R(3) = gm_u32(R(29) - 23956);
            R(4) = 31;
            R(0) = ((int32_t)R(0) * 3064);
            R(7) = 0;
            R(8) = 0;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E30BCu, hle_fn_80103310);
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(8) = R(30) + 0x70000u;
            R(3) = gm_u32(R(29) - 23956);
            R(6) = R(31) + 624;
            R(0) = ((int32_t)R(0) * 3064);
            R(4) = 42;
            R(7) = 0;
            R(8) = R(8) - 15120;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E30E8u, hle_fn_80103410);
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(8) = R(30) + 0x70000u;
            gm_set_u32(R(8) - 15128, R(3));
            R(6) = R(31) + 636;
            R(0) = ((int32_t)R(0) * 3064);
            R(4) = 42;
            R(3) = gm_u32(R(29) - 23956);
            R(7) = 0;
            R(8) = R(8) - 15120;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E3118u, hle_fn_80103410);
            R(4) = R(30) + 0x70000u;
            gm_set_u32(R(4) - 15124, R(3));
            return;
        }
        if (CMPS(R(0), 8) == 0) {
            R(0) = gm_u32(R(30) + MP_CUR_IDX);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23956);
            R(6) = R(31) + 648;
            R(0) = ((int32_t)R(0) * 3064);
            R(4) = 32;
            R(7) = 0;
            R(8) = 0;
            R(5) = R(30) + R(0);
            R(5) = R(5) + 424;
            BL(0x808E3150u, hle_fn_80103310);
            return;
        }
        return;
    }
    R(0) = gm_u32(R(3) + 13196);
    if (CMPS(R(0), 0) == 0) {
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23956);
        R(6) = R(31) + 584;
        R(4) = 26;
        R(5) = R(30) + R(0);
        R(5) = R(5) + 424;
        R(7) = 0;
        R(8) = 0;
        BL(0x808E2FE0u, hle_fn_80103310);
        return;
    }
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23956);
    R(6) = R(31) + 592;
    R(4) = 27;
    R(5) = R(30) + R(0);
    R(5) = R(5) + 424;
    R(7) = 0;
    R(8) = 0;
    BL(0x808E300Cu, hle_fn_80103310);
}

/* 0x808E3170: at create: the nodes of the world's clip table (0x8031C9B0, 240 bytes a world) in the model (+ 0x6C450) (by use) */
static void mp_findClipNodes(GM_CTX) {
    I2_FN(0x808E3170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(29, 0x80320000u);
    NV_R(27, R(24));
    NV_R(26, 0);
    NV_R(29, R(29) - 13904);
    NV_R(28, 0);
    NV_R(30, 0x80980000u);
    NV_R(31, -1);
    for (;;) {
        R(0) = gm_u32(R(24) + MP_WORLD);
        R(4) = R(30) + 18736;
        R(0) = ((int32_t)R(0) * 240);
        R(0) = R(28) + R(0);
        R(3) = R(29) + R(0);
        NV_R(25, gm_u32(R(3) + 108));
        R(3) = R(25);
        BL(0x808E31C4u, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_30 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(24) + MP_CUR_IDX);
            if (CMPS(R(0), 0) == 0) skip_30 = 1;
        }
        if (!skip_30) {
            R(3) = R(27) + 0x70000u;
            gm_set_u32(R(3) - 15248, R(31));
        } else {
            R(3) = R(24);
            R(4) = R(25);
            R(5) = 0;
            BL(0x808E31F4u, hle_fn_80100530);
            if (CMPS(R(3), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 12);
                } else {
                    R(0) = 0;
                }
                R(3) = R(27) + 0x70000u;
                gm_set_u32(R(3) - 15248, R(0));
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 30);
        NV_R(28, R(28) + 8);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x808E3240: each frame: those nodes' spheres against the view (dWmViewClip_c::CheckClipSphere) (by use) */
static void mp_clipNodes(GM_CTX) {
    I2_FN(0x808E3240u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(25, R(3));
    NV_R(31, 0x80320000u);
    NV_R(27, gm_u32(WCAMERA_P));
    NV_R(29, R(25));
    NV_R(30, R(3) + 0x70000u);
    NV_R(31, R(31) - 13904);
    NV_R(26, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(29) + 0x70000u;
        R(4) = gm_u32(R(3) - 15248);
        if (CMPS(R(4), 0) < 0) break;
        R(3) = R(25);
        R(5) = sp + 12;
        BL(0x808E3294u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
        LFS(0, sp + 12);
        STFS(R(30) - 15264, 0);
        R(0) = gm_u32(R(25) + MP_WORLD);
        LFS(0, sp + 16);
        R(3) = ((int32_t)R(0) * 240);
        STFS(R(30) - 15260, 0);
        R(0) = gm_u32(R(25) + MP_CUR_IDX);
        LFS(0, sp + 20);
        R(3) = R(28) + R(3);
        STFS(R(30) - 15256, 0);
        R(3) = R(31) + R(3);
        LFS(0, R(3) + 104);
        R(0) = ((int32_t)R(0) * 3064);
        STFS(R(30) - 15252, 0);
        R(3) = R(25) + R(0);
        R(3) = R(3) + 424;
        BL(0x808E32D8u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(4) = R(29) + 0x70000u;
        R(3) = sp + 8;
        R(4) = gm_u32(R(4) - 15248);
        BL(0x808E32ECu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        R(4) = R(25) + 0x70000u;
        NV_R(24, R(3));
        R(3) = R(27) + 1272;
        R(4) = R(4) - 15264;
        BL(0x808E3300u, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_31 = 0;
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(24), 0) == 0) {
                skip_31 = 1;
            }
            if (!skip_31) {
                R(0) = gm_u32(R(25) + MP_CUR_IDX);
                R(3) = R(29) + 0x70000u;
                R(4) = gm_u32(R(3) - 15248);
                R(5) = 0;
                R(0) = ((int32_t)R(0) * 3064);
                R(6) = 1;
                R(3) = R(25) + R(0);
                R(3) = R(3) + 424;
                BL(0x808E3334u, hle_fn_800DFF30);
                skip_31 = 1;
            }
        }
        if (!skip_31) {
            if (CMPS(R(24), 0) != 0) {
                R(0) = gm_u32(R(25) + MP_CUR_IDX);
                R(3) = R(29) + 0x70000u;
                R(4) = gm_u32(R(3) - 15248);
                R(5) = 1;
                R(0) = ((int32_t)R(0) * 3064);
                R(6) = 1;
                R(3) = R(25) + R(0);
                R(3) = R(3) + 424;
                BL(0x808E3364u, hle_fn_800DFF30);
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 30);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x808E3390: probably a cut's actors - the house lights, the pipes, the cameras, the map enemies - and their sounds (by use) */
static void mp_demoActors(GM_CTX) {
    I2_FN(0x808E3390u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 0x70000u;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13800);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) - 15096);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_32 = 0;
    int skip_33 = 0;
    int skip_34 = 0;
    int skip_35 = 0;
    int skip_36 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_32 = 1;
        }
        if (!skip_32) {
            if (CMPS(R(0), 2) == 0) {
                skip_33 = 1;
            }
            if (!skip_33) {
                if (CMPS(R(0), 3) == 0) {
                    skip_34 = 1;
                }
                if (!skip_34) {
                    if (CMPS(R(0), 5) == 0) {
                        skip_35 = 1;
                    }
                    if (!skip_35) {
                        skip_36 = 1;
                    }
                }
            }
        }
    }
    if (!skip_36) {
        if (!skip_35) {
            if (!skip_34) {
                if (!skip_33) {
                    if (!skip_32) {
                        LFS(0, R(31) + 212);
                        R(3) = 0x80320000u;
                        STFS(R(4) - 15120, 0);
                        R(3) = R(3) - 13904;
                        R(0) = 1;
                        STFS(R(4) - 15116, 0);
                        STFS(R(4) - 15112, 0);
                        STFS(R(4) - 15108, 0);
                        STFS(R(4) - 15104, 0);
                        STFS(R(4) - 15100, 0);
                        R(3) = (int16_t)ld16(base, (R(3) + 84));
                        STFS(sp + 56, 0);
                        STFS(sp + 60, 0);
                        STFS(sp + 64, 0);
                        STFS(sp + 44, 0);
                        STFS(sp + 48, 0);
                        STFS(sp + 52, 0);
                        gm_set_u32(R(4) - 15284, R(3));
                        gm_set_u32(R(4) - 15096, R(0));
                        skip_36 = 1;
                    }
                    if (!skip_36) {
                        R(3) = gm_u32(R(4) - 15284);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            gm_set_u32(R(4) - 15284, R(0));
                            skip_36 = 1;
                        }
                        if (!skip_36) {
                            R(3) = 670;
                            R(4) = 0;
                            BL(0x808E3460u, hle_search__7fBase_cF6ActorsP7fBase_c);
                            LFS(0, R(3) + 180);
                            R(7) = 0x80430000u;
                            LFS(1, R(3) + 176);
                            R(5) = sp + 68;
                            LFS(2, R(3) + 172);
                            R(4) = 98;
                            STFS(sp + 68, 2);
                            R(6) = 1;
                            R(3) = gm_u32(SE_P);
                            STFS(sp + 72, 1);
                            STFS(sp + 76, 0);
                            BL(0x808E3490u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            R(4) = 0x80320000u;
                            R(3) = R(29) + 0x70000u;
                            R(4) = R(4) - 13904;
                            R(0) = 2;
                            R(4) = (int16_t)ld16(base, (R(4) + 86));
                            gm_set_u32(R(3) - 15284, R(4));
                            gm_set_u32(R(3) - 15096, R(0));
                            skip_36 = 1;
                        }
                    }
                }
                if (!skip_36) {
                    R(3) = gm_u32(R(4) - 15284);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        R(5) = 0x80320000u;
                        gm_set_u32(R(4) - 15284, R(0));
                        R(5) = R(5) - 13904;
                        R(0) = 0x43300000u;
                        { uint32_t ea_ = (R(31) + 224); FU(3) = ld64(base, ea_); }
                        R(3) = (int16_t)ld16(base, (R(5) + 86));
                        gm_set_u32(sp + 80, R(0));
                        R(0) = R(3) ^ 0x80000000u;
                        LFS(1, R(5) + 92);
                        gm_set_u32(sp + 84, R(0));
                        LFS(0, R(4) - 15108);
                        { uint32_t ea_ = sp + 80; FU(2) = ld64(base, ea_); }
                        FS(2, F(2) - F(3));
                        FS(1, F(1) / F(2));
                        FS(0, F(0) + F(1));
                        STFS(R(4) - 15108, 0);
                        STFS(R(4) - 15100, 0);
                        STFS(R(4) - 15104, 0);
                        skip_36 = 1;
                    }
                    if (!skip_36) {
                        R(3) = 0x80320000u;
                        R(0) = 3;
                        R(3) = R(3) - 13904;
                        R(3) = (int16_t)ld16(base, (R(3) + 88));
                        gm_set_u32(R(4) - 15284, R(3));
                        gm_set_u32(R(4) - 15096, R(0));
                        skip_36 = 1;
                    }
                }
            }
            if (!skip_36) {
                R(3) = gm_u32(R(4) - 15284);
                if (CMPS(R(3), 0) > 0) {
                    R(0) = R(3) - 1;
                    R(5) = 0x80320000u;
                    gm_set_u32(R(4) - 15284, R(0));
                    R(5) = R(5) - 13904;
                    R(0) = 0x43300000u;
                    { uint32_t ea_ = (R(31) + 224); FU(2) = ld64(base, ea_); }
                    R(3) = (int16_t)ld16(base, (R(5) + 88));
                    gm_set_u32(sp + 80, R(0));
                    R(0) = R(3) ^ 0x80000000u;
                    LFS(3, R(5) + 92);
                    gm_set_u32(sp + 84, R(0));
                    LFS(0, R(5) + 96);
                    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
                    FS(3, F(3) - F(0));
                    LFS(0, R(4) - 15108);
                    FS(1, F(1) - F(2));
                    FS(1, F(3) / F(1));
                    FS(0, F(0) - F(1));
                    STFS(R(4) - 15108, 0);
                    STFS(R(4) - 15100, 0);
                    STFS(R(4) - 15104, 0);
                    skip_36 = 1;
                }
                if (!skip_36) {
                    R(0) = 5;
                    gm_set_u32(R(4) - 15096, R(0));
                    skip_36 = 1;
                }
            }
        }
        if (!skip_36) {
            R(3) = R(4);
            R(4) = R(4) - 15108;
            R(3) = R(3) - 15120;
            BL(0x808E35A8u, fn_801C1650);
            BL(0x808E35ACu, sqrt__Q23EGG7Math_f_Ff_802BE470);
            LFS(0, R(31) + 216);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(30, 1);
            }
        }
    }
    R(4) = R(29) + 0x70000u;
    LFS(3, R(31) + 220);
    LFS(2, R(4) - 15112);
    R(3) = R(30);
    LFS(1, R(4) - 15116);
    FS(4, F(2) * F(3));
    LFS(0, R(4) - 15120);
    FS(5, F(1) * F(3));
    LFS(1, R(31) + 216);
    FS(3, F(0) * F(3));
    LFS(0, R(4) - 15104);
    FS(6, F(0) * F(1));
    LFS(2, R(4) - 15100);
    LFS(0, R(4) - 15108);
    FS(2, F(2) * F(1));
    STFS(sp + 36, 5);
    FS(0, F(0) * F(1));
    FS(5, F(5) + F(6));
    STFS(sp + 32, 3);
    FS(1, F(4) + F(2));
    FS(3, F(3) + F(0));
    STFS(R(4) - 15116, 5);
    STFS(R(4) - 15120, 3);
    STFS(R(4) - 15112, 1);
    NV_R(31, gm_u32(sp + 108));
    NV_R(30, gm_u32(sp + 104));
    NV_R(29, gm_u32(sp + 100));
    STFS(sp + 40, 4);
    STFS(sp + 20, 0);
    STFS(sp + 24, 6);
    STFS(sp + 28, 2);
    STFS(sp + 8, 3);
    STFS(sp + 12, 5);
    STFS(sp + 16, 1);
}

/* 0x808E3660: the unit's static object (gm_wm_unit.h) */
static void mp_sinit(GM_CTX) {
    I2_FN(0x808E3660u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13800;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 232);
    R(6) = R(6) + 18144;
    LFS(1, R(5) + 236);
    LFS(0, R(5) + 240);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 14064;
    R(5) = R(5) + 2088;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E36C4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0834, R(0));
}

/* 0x808E36F0: its destroy */
static void mp_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 18144;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void ms_selftests(GM_CTX);   /* (below: RT_GM_SELFTEST=wmmap2 / wmsub) */
GM_HLE_VOID(fn_2_170E80, A(0), MA_SIZE) { ma_build(GM_PASS); }
GM_HLE_INT (fn_2_170EB0, A(0), MA_SIZE) { ma_ctor(GM_PASS); }
GM_HLE_INT (fn_2_170F30, A(0), MA_SIZE) { ma_dtor(GM_PASS); }
GM_HLE_INT (fn_2_170FE0, A(0), MA_SIZE) { ma_create(GM_PASS); }
GM_HLE_INT (fn_2_171050, A(0), MA_SIZE) { ma_execute(GM_PASS); }
GM_HLE_INT (fn_2_1710E0, A(0), MA_SIZE) { ma_draw(GM_PASS); }
GM_HLE_INT (fn_2_171110, A(0), MA_SIZE) { ma_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_171120, A(0), MA_SIZE) { ma_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_1711D0, A(0), MA_SIZE) { ma_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_171290, A(0), MA_SIZE) { ma_initScale(GM_PASS); }
GM_HLE_VOID(fn_2_1712B0, A(0), MA_SIZE) { ma_setStateWait(GM_PASS); }
GM_HLE_VOID(fn_2_1712C0, A(0), MA_SIZE) { ma_stateWait(GM_PASS); }
GM_HLE_VOID(fn_2_1712D0, A(0), MA_SIZE) { ma_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_1712E8, A(0), MA_SIZE) { ma_empty(GM_PASS); }
GM_HLE_INT (fn_2_1712F0, A(0), MA_SIZE) { mp_subMapCount(GM_PASS); }
GM_HLE_INT (fn_2_1713D0, A(0), MA_SIZE) { mp_GetCurrentWorld(GM_PASS); }
GM_HLE_VOID(fn_2_1713E0, A(0), OBJ_SIZE) { mp_build(GM_PASS); }
GM_HLE_INT (fn_2_171420, A(0), OBJ_SIZE) { mp_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_1714D0, A(0), OBJ_SIZE) { mp_mapModel_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_1715D0, A(0), OBJ_SIZE) { mp_mapAnm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_171620, A(0), OBJ_SIZE) { mp_mapAnm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_171680, A(0), OBJ_SIZE) { mp_mapModelPart_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1716C0, A(0), OBJ_SIZE) { mp_csvData_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1716E0, A(0), OBJ_SIZE) { mp_connect_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_171740, A(0), OBJ_SIZE) { mp_point_ctor(GM_PASS); }
GM_HLE_INT (fn_2_171750, A(0), OBJ_SIZE) { mp_point_dtor(GM_PASS); }
GM_HLE_INT (fn_2_171790, A(0), OBJ_SIZE) { mp_connect_dtor(GM_PASS); }
GM_HLE_INT (fn_2_171800, A(0), OBJ_SIZE) { mp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1718F0, A(0), OBJ_SIZE) { mp_create(GM_PASS); }
GM_HLE_INT (fn_2_171C00, A(0), OBJ_SIZE) { ms_selftests(GM_PASS); mp_execute(GM_PASS); }
GM_HLE_INT (fn_2_171C80, A(0), OBJ_SIZE) { mp_draw(GM_PASS); }
GM_HLE_INT (fn_2_171CD0, A(0), OBJ_SIZE) { mp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_171CE0, A(0), OBJ_SIZE) { mp_setModeStart(GM_PASS); }
GM_HLE_VOID(fn_2_171CF0, A(0), OBJ_SIZE) { mp_modeStart(GM_PASS); }
GM_HLE_VOID(fn_2_171D00, A(0), OBJ_SIZE) { mp_setModeDemo(GM_PASS); }
GM_HLE_VOID(fn_2_171D10, A(0), OBJ_SIZE) { mp_modeDemo(GM_PASS); }
GM_HLE_INT (fn_2_172060, A(0), OBJ_SIZE) { mp_isNewClear(GM_PASS); }
GM_HLE_INT (fn_2_172160, A(0), OBJ_SIZE) { mp_hasNeighbour(GM_PASS); }
GM_HLE_VOID(fn_2_1721E0, A(0), OBJ_SIZE) { mp_neighbour(GM_PASS); }
GM_HLE_VOID(fn_2_172250, A(0), OBJ_SIZE) { mp_isLinkOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1726B0, A(0), OBJ_SIZE) { mp_createEnemies(GM_PASS); }
GM_HLE_INT (fn_2_1729B0, A(0), OBJ_SIZE) { mp_enemyStartNode(GM_PASS); }
GM_HLE_INT (fn_2_172AB0, A(0), OBJ_SIZE) { mp_randomPoint(GM_PASS); }
GM_HLE_INT (fn_2_172C10, A(0), OBJ_SIZE) { en_curPointIdx(GM_PASS); }
GM_HLE_VOID(fn_2_172C60, A(0), OBJ_SIZE) { en_nextPointIdx(GM_PASS); }
GM_HLE_VOID(fn_2_172C70, A(0), OBJ_SIZE) { mp_clearTable(GM_PASS); }
GM_HLE_VOID(fn_2_172D40, A(0), OBJ_SIZE) { nl_add(GM_PASS); }
GM_HLE_VOID(fn_2_172D90, A(0), OBJ_SIZE) { mp_collectOpenings(GM_PASS); }
GM_HLE_INT (fn_2_172FC0, A(0), OBJ_SIZE) { mp_hasOpenings(GM_PASS); }
GM_HLE_VOID(fn_2_173000, A(0), OBJ_SIZE) { mp_startOpenAnms(GM_PASS); }
GM_HLE_INT (fn_2_173080, A(0), OBJ_SIZE) { mp_openAnmsDone(GM_PASS); }
GM_HLE_VOID(fn_2_1730C0, A(0), OBJ_SIZE) { mp_keepOpenFlag(GM_PASS); }
GM_HLE_VOID(fn_2_1730E0, A(0), OBJ_SIZE) { mp_openDemo(GM_PASS); }
GM_HLE_INT (fn_2_1730F0, A(0), OBJ_SIZE) { mp_openDemoStep(GM_PASS); }
GM_HLE_VOID(fn_2_173920, A(0), OBJ_SIZE) { mp_curRouteAnm(GM_PASS); }
GM_HLE_INT (fn_2_173940, A(0), OBJ_SIZE) { mp_curRouteEnd(GM_PASS); }
GM_HLE_INT (fn_2_1739B0, A(0), OBJ_SIZE) { mp_routeAnmState(GM_PASS); }
GM_HLE_VOID(fn_2_173A90, A(0), OBJ_SIZE) { mp_curRouteStartPos(GM_PASS); }
GM_HLE_VOID(fn_2_173B80, A(0), OBJ_SIZE) { mp_curRouteEndPos(GM_PASS); }
GM_HLE_VOID(fn_2_173C50, A(0), OBJ_SIZE) { mp_initRouteAnms(GM_PASS); }
GM_HLE_VOID(fn_2_173DD0, A(0), OBJ_SIZE) { mp_setRouteAnm(GM_PASS); }
GM_HLE_INT (fn_2_173F70, A(0), OBJ_SIZE) { mp_routeFromStart(GM_PASS); }
GM_HLE_VOID(fn_2_173FB0, A(0), OBJ_SIZE) { mp_createNodeActors(GM_PASS); }
GM_HLE_VOID(fn_2_174630, A(0), OBJ_SIZE) { mp_createStart(GM_PASS); }
GM_HLE_VOID(fn_2_174760, A(0), OBJ_SIZE) { mp_createObjActor(GM_PASS); }
GM_HLE_VOID(fn_2_174940, A(0), OBJ_SIZE) { mp_createDecoration(GM_PASS); }
GM_HLE_VOID(fn_2_174AB0, A(0), OBJ_SIZE) { mp_isRouteCleared(GM_PASS); }
GM_HLE_VOID(fn_2_174BE0, A(0), OBJ_SIZE) { mp_isRouteSwitchOk(GM_PASS); }
GM_HLE_VOID(fn_2_174CD0, A(0), OBJ_SIZE) { mp_routeCourseCleared(GM_PASS); }
GM_HLE_INT (fn_2_174E80, A(0), OBJ_SIZE) { mp_neighbourIndex(GM_PASS); }
GM_HLE_INT (fn_2_174F10, A(0), OBJ_SIZE) { mp_linkAction(GM_PASS); }
GM_HLE_INT (fn_2_174F60, A(0), OBJ_SIZE) { mp_firstLinkAction(GM_PASS); }
GM_HLE_INT (fn_2_174FE0, A(0), OBJ_SIZE) { mp_pointCourse(GM_PASS); }
GM_HLE_INT (fn_2_175030, A(0), OBJ_SIZE) { mp_pointStops(GM_PASS); }
GM_HLE_VOID(fn_2_175070, A(0), OBJ_SIZE) { mp_openRouteStep(GM_PASS); }
GM_HLE_INT (fn_2_1753B0, A(0), OBJ_SIZE) { mp_allCoursesReady(GM_PASS); }
GM_HLE_VOID(fn_2_175420, A(0), OBJ_SIZE) { mp_nextRouteAnm(GM_PASS); }
GM_HLE_INT (fn_2_175540, A(0), OBJ_SIZE) { mp_routeAnmsDone(GM_PASS); }
GM_HLE_VOID(fn_2_175610, A(0), OBJ_SIZE) { mp_isDeadEnd(GM_PASS); }
GM_HLE_INT (fn_2_1756E0, A(0), OBJ_SIZE) { mp_isF7C0(GM_PASS); }
GM_HLE_VOID(fn_2_175740, A(0), OBJ_SIZE) { mp_startPos(GM_PASS); }
GM_HLE_VOID(fn_2_1757B0, A(0), OBJ_SIZE) { mp_createEffects(GM_PASS); }
GM_HLE_VOID(fn_2_1759C0, A(0), OBJ_SIZE) { mp_findClipNodes(GM_PASS); }
GM_HLE_VOID(fn_2_175A90, A(0), OBJ_SIZE) { mp_clipNodes(GM_PASS); }
GM_HLE_VOID(fn_2_175BE0, A(0), OBJ_SIZE) { mp_demoActors(GM_PASS); }
GM_HLE_VOID(fn_2_175EB0, A(0), OBJ_SIZE) { mp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_175F40, A(0), OBJ_SIZE) { mp_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmmap2)
   daWmMap_c's and daWmManta_c's functions that work on the object alone (the setters, the table
   clear, the tests of the map's flags) over a scratch object with random contents; run once from
   daWmMap_c::execute's first call (on the world map), with gm_da_wm_subplayer.c's (wmsub). Not here:
   what needs the live map (the models, the points), the creation, the static init / destroy. */
#define MS_SCRATCH          0x80380000u
#define MS_SCRATCH_LEN      0x3400
static const gm_test_t mp_tests2[] = {
    GM_TEST(fn_2_171110, 0, ""), GM_TEST(fn_2_1712B0, 0, ""), GM_TEST(fn_2_1712C0, 0, ""), GM_TEST(fn_2_1712E8, 0, ""),
    GM_TEST(fn_2_1713D0, 0, "!"), GM_TEST(fn_2_171CD0, 0, ""), GM_TEST(fn_2_171CE0, 0, ""), GM_TEST(fn_2_171D00, 0, ""),
    GM_TEST(fn_2_172C70, 0, ""), GM_TEST(fn_2_172FC0, 0, ""),
};
static void ms_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MS_SCRATCH_LEN; a += 4) gm_set_u32(MS_SCRATCH + a, gm_rand() % 4 ? 0 : gm_rand());
}
static void ms_selftests(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    const ppc_context keep = *ctx;
    if (gm_selftest_wanted("wmmap2")) {
        const gptr r[] = { MS_SCRATCH, MS_SCRATCH_LEN };
        const gm_selftest_t t = { "wmmap2", mp_tests2, (int)(sizeof mp_tests2 / sizeof *mp_tests2), 300, r, 1, ms_randomize, 0 };
        gm_selftest(GM_PASS, &t);
    }
    gm_wmsub_selftest(GM_PASS);
    *ctx = keep;
}
