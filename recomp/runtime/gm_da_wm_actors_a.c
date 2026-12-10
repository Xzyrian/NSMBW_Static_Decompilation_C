/* gm_da_wm_actors_a.c - the world map's actors in d_basesNP linked 0x808C8400-0x808D78CF: the
 * units of the profiles WM_ANTLION, WM_ANTLION_MNG, WM_BOARD, WM_BUBBLE, WM_CANNON, WM_CASTLE,
 * WM_CLOUD, WM_COURSE, WM_DANCE_PAKKUN, WM_DOKAN, WM_DOKANROUTE, WM_GHOST, WM_GRID, WM_HANACHAN,
 * WM_ISLAND, WM_ITEM, WM_KILLER and WM_KILLERBULLET, one unit each, in that order: the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-actors-01.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a world-map actor (dWmActor_c / dWmDemoActor_c) built by its profile. The class
 * names are made from the profile names (dProf_getName) - there is no upstream source. The
 * functions are named by the profiles, the vtables (the build, the constructor, create, execute,
 * draw, doDelete, the destructor's slot, finalUpdate, processCutsceneCommand, the classes' own
 * virtuals vfXX), the state tables (pointers to members in .rodata) and the units' static init /
 * destroy; the rest `<prefix>_<module offset>` "(by use)".
 *
 * Converted from the recompiled bodies by a script (the prologues' saves and the epilogues'
 * restores left to I2_FN / GM_FN; the calls as BL; the polls on the back-edges), the branches
 * structured from the control-flow graph (if / else, loops with break / continue, the
 * compiler's condition chains as || / && with their compares inside, the jump tables as switch):
 * no PowerPC-branch gotos. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* the classes (size: the build's allocation; vtable) */
#define AL_SIZE             1968        /* WM_ANTLION: daWmAntlion_c, the antlion */
#define AM_SIZE             432         /* WM_ANTLION_MNG: daWmAntlionMng_c, the antlions' manager */
#define BD_SIZE             496         /* WM_BOARD: daWmBoard_c, the board */
#define BB_SIZE             2200        /* WM_BUBBLE: daWmBubble_c, the bubble */
#define CN_SIZE             436         /* WM_CANNON: daWmCannon_c, the cannon */
#define CS_SIZE             696         /* WM_CASTLE: daWmCastle_c, the castle */
#define CL_SIZE             604         /* WM_CLOUD: daWmCloud_c, the cloud */
#define CO_SIZE             596         /* WM_COURSE: daWmCourse_c, the course */
#define DP_SIZE             736         /* WM_DANCE_PAKKUN: daWmDancePakkun_c, the dancing Piranha Plant */
#define DK_SIZE             432         /* WM_DOKAN: daWmDokan_c, the pipe */
#define DR_SIZE             620         /* WM_DOKANROUTE: daWmDokanRoute_c, the pipe route */
#define GH_SIZE             984         /* WM_GHOST: daWmGhost_c, the ghost house */
#define GR_SIZE             356         /* WM_GRID: daWmGrid_c, the grid */
#define HC_SIZE             3840        /* WM_HANACHAN: daWmHanachan_c, Wiggler */
#define IS_SIZE             724         /* WM_ISLAND: daWmIsland_c, the island */
#define IT_SIZE             528         /* WM_ITEM: daWmItem_c, the item */
#define KI_SIZE             572         /* WM_KILLER: daWmKiller_c, the Bullet Bill */
#define KL_SIZE             520         /* WM_KILLERBULLET: daWmKillerBullet_c, the Bullet Bill bullet */
#define AL_VTABLE           0x80981AA0u
#define AM_VTABLE           0x80981BF8u
#define BD_VTABLE           0x80981CF8u
#define BB_VTABLE           0x809820D0u
#define CN_VTABLE           0x809821E8u
#define CS_VTABLE           0x80982338u
#define CL_VTABLE           0x80982588u
#define CO_VTABLE           0x80982730u
#define DP_VTABLE           0x809828D8u
#define DK_VTABLE           0x80982A38u
#define DR_VTABLE           0x80982BF0u
#define GH_VTABLE           0x80982E08u
#define GR_VTABLE           0x80982F50u
#define HC_VTABLE           0x809830D8u
#define IS_VTABLE           0x80983248u
#define IT_VTABLE           0x80983448u
#define KI_VTABLE           0x80983570u
#define KL_VTABLE           0x80983850u
#define OBJ_SIZE            3840         /* (the largest: what the verify keeps) */

/* 0x808C8400: daWmAntlion_c build (profile WM_ANTLION, 654): new daWmAntlion_c */
static void al_build(GM_CTX) {
    I2_FN(0x808C8400u);
    R(3) = 1968;
    BL(0x808C8414u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808C8420u, hle_fn_2_15AC80);
    }
}

/* 0x808C8430: daWmAntlion_c::daWmAntlion_c() */
static void al_ctor(GM_CTX) {
    I2_FN(0x808C8430u);
    NV_R(29, R(3));
    BL(0x808C8450u, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(29) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808C8464u, hle_fn_800F6F40);
    R(4) = 0x80980000u;
    R(3) = R(29) + 1768;
    R(4) = R(4) + 6816;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808C8478u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(29) + 1796;
    BL(0x808C8480u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, (R(29) + 1860));
    R(3) = R(30);
    BL(0x808C848Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(4) = 0x80330000u;
    NV_R(31, 0);
    gm_set_u32(R(29) + 1920, R(31));
    R(3) = R(3) + 5416;
    R(4) = R(4) - 27176;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 1928;
    gm_set_u32(R(29) + 1916, R(4));
    gm_set_u32(R(29) + 1924, R(31));
    BL(0x808C84B8u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 1956, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(29) + 1916, R(3));
    R(3) = R(29);
}

/* 0x808C84F0: daWmAntlion_c::dtor (vtable 0x80981AA0 + 0x48) */
static void al_dtor(GM_CTX) {
    I2_FN(0x808C84F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 1916;
        BL(0x808C8520u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x744u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808C8530u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1796;
        R(4) = (uint32_t)-1;
        BL(0x808C853Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1768;
        R(4) = (uint32_t)-1;
        BL(0x808C8548u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808C8554u, hle_fn_800F74A0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C8564u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C8580: daWmAntlion_c::create (vtable 0x80981AA0 + 0x8) */
static void al_create(GM_CTX) {
    I2_FN(0x808C8580u);
    NV_R(31, R(3));
    BL(0x808C8598u, hle_fn_2_15AF20);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15832);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C85D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C85F0: daWmAntlion_c::execute (vtable 0x80981AA0 + 0x20) */
static void al_execute(GM_CTX) {
    I2_FN(0x808C85F0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808C8618u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1916);
    R(3) = R(30) + 1916;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8648u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1796);
    R(3) = R(30) + 1796;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C865Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8670u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C8690: daWmAntlion_c::draw (vtable 0x80981AA0 + 0x2C) */
static void al_draw(GM_CTX) {
    I2_FN(0x808C8690u);
    { uint32_t ea_ = R(3) + 1796; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C86ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C86C0: daWmAntlion_c::doDelete (vtable 0x80981AA0 + 0x14) */
static void al_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808C86D0: (by use) */
static void al_15af20(GM_CTX) {
    I2_FN(0x808C86D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, 0x80980000u);
    NV_R(29, (R(29) + 6680));
    NV_R(28, R(3));
    R(3) = R(3) + 1768;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808C8714u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 120;
    R(3) = R(3) + 4;
    BL(0x808C872Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(29) + 120;
    BL(0x808C873Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1796;
    R(4) = sp + 8;
    R(5) = R(28) + 1768;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C8760u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(29) + 84);
    R(3) = sp + 28;
    BL(0x808C876Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(28) + 1860;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(30));
    R(6) = R(28) + 1768;
    R(7) = 0;
    BL(0x808C878Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    NV_R(31, 0x80940000u);
    R(0) = 1;
    gm_set_u8(R(28) + 1912, R(0));
    R(3) = R(28) + 1860;
    LFS(1, R(31) - 15828);
    BL(0x808C87A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 15828);
    R(3) = R(28) + 1860;
    BL(0x808C87B0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(28) + 1796);
    R(3) = R(28) + 1796;
    R(4) = R(28) + 1860;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C87C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(29) + 100);
    R(3) = sp + 28;
    BL(0x808C87D4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1916;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(30));
    R(6) = R(28) + 1768;
    R(7) = 0;
    R(8) = 1;
    BL(0x808C87F8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1796);
    R(3) = R(28) + 1796;
    R(4) = R(28) + 1916;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8810u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1916;
    R(4) = 0;
    R(5) = 0;
    BL(0x808C8820u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) - 15828);
    R(3) = R(28) + 1916;
    R(4) = 0;
    BL(0x808C8830u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) - 15828);
    R(3) = R(28) + 1916;
    R(4) = 0;
    BL(0x808C8840u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(28) + 1796);
    R(3) = R(28) + 1796;
    R(4) = R(28) + 1916;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8858u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1796;
    BL(0x808C8860u, hle_fn_800F2A20);
    R(3) = R(28) + 1768;
    BL(0x808C8868u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C8890: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xC8) */
static void al_vfC8(GM_CTX) {
    I2_FN(0x808C8890u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808C88DCu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808C8908u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 1796;
    R(4) = R(31) + 124;
    BL(0x808C8914u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1796;
    R(4) = R(31) + 220;
    BL(0x808C8920u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1796;
    R(4) = 0;
    BL(0x808C892Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808C8940: daWmAntlion_c::processCutsceneCommand (vtable 0x80981AA0 + 0x60) */
static void al_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808C8940u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15832));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 72) != 0) {
                if (CMPS(R(4), 74) == 0) {
                    R(3) = R(3) + 1860;
                    BL(0x808C89BCu, hle_getUpdateRate__Q23m3d6banm_cFv);
                    LFS(0, R(31) + 4);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                        LFS(1, R(31) + 12);
                        R(3) = R(29) + 1860;
                        BL(0x808C89D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    }
                }
            } else {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 112);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C899Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) >= 0) {
                    LFS(1, R(31) + 8);
                    R(3) = R(29) + 1860;
                    BL(0x808C89B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                }
            }
        }
        if (CMPS(R(30), 72) != 0) {
            if (CMPS(R(30), 74) != 0) {
                R(0) = 1;
                gm_set_u8(R(29) + 313, R(0));
            } else {
                R(3) = R(29) + 1860;
                BL(0x808C8A2Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
                LFS(0, R(31) + 4);
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 2)) || (R(3) = R(29) + 1860, BL(0x808C8A40u, hle_isAnimationDone__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808C8A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(1, R(31) + 4);
                    R(3) = R(29) + 1860;
                    BL(0x808C8A68u, hle_setUpdateRate__Q23m3d6banm_cFf);
                }
            }
        } else {
            R(3) = R(29) + 1860;
            BL(0x808C89F0u, hle_getUpdateRate__Q23m3d6banm_cFv);
            LFS(0, R(31) + 4);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 2)) || (R(3) = R(29) + 1860, BL(0x808C8A04u, hle_isAnimationDone__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C8A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x808C8A90: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x70) */
static void al_vf70(GM_CTX) {
    R(3) = gm_u32(R(3) + 1964);
}

/* 0x808C8AA0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xF4) */
static void al_vfF4(GM_CTX) {
    R(4) = gm_u32(R(3) + 1732);
    { uint32_t a_ = R(4); R(3) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
    R(0) = R(4) - 4;
    R(0) = R(3) | R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808C8AC0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xF0) */
static void al_vfF0(GM_CTX) {
}

/* 0x808C8AD0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xEC) */
static void al_vfEC(GM_CTX) {
}

/* 0x808C8AE0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xE8) */
static void al_vfE8(GM_CTX) {
    R(3) = 20;
}

/* 0x808C8AF0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xE4) */
static void al_vfE4(GM_CTX) {
    R(3) = 100;
}

/* 0x808C8B00: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xE0) */
static void al_vfE0(GM_CTX) {
    R(3) = 50;
}

/* 0x808C8B10: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xDC) */
static void al_vfDC(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8B20: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xD4) */
static void al_vfD4(GM_CTX) {
    hle_fn_800F8B80(ctx, base);
}

/* 0x808C8B30: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xCC) */
static void al_vfCC(GM_CTX) {
}

/* 0x808C8B40: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xC4) */
static void al_vfC4(GM_CTX) {
    R(3) = R(4);
}

/* 0x808C8B50: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xC0) */
static void al_vfC0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = rotl32(R(0), 28) & 0xFu;
}

/* 0x808C8B60: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xB8) */
static void al_vfB8(GM_CTX) {
}

/* 0x808C8B70: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xB4) */
static void al_vfB4(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, R(3) - 15824);
}

/* 0x808C8B80: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xB0) */
static void al_vfB0(GM_CTX) {
    R(3) = 0;
}

/* 0x808C8B90: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xAC) */
static void al_vfAC(GM_CTX) {
    R(5) = 0x80370000u;
    R(4) = R(5) + 32200;
    LFS(2, R(5) + 32200);
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 8, 0);
}

/* 0x808C8BC0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xA8) */
static void al_vfA8(GM_CTX) {
    LFS(0, R(4) + 172);
    LFS(3, R(4) + 180);
    LFS(2, R(4) + 176);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 8, 3);
}

/* 0x808C8BE0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xA4) */
static void al_vfA4(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8BF0: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0xA0) */
static void al_vfA0(GM_CTX) {
}

/* 0x808C8C00: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x9C) */
static void al_vf9C(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 144);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C8C10: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x98) */
static void al_vf98(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 140);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C8C20: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x7C) */
static void al_vf7C(GM_CTX) {
}

/* 0x808C8C30: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x78) */
static void al_vf78(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, R(3) - 15828);
}

/* 0x808C8C40: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x58) */
static void al_vf58(GM_CTX) {
    R(3) = 3;
}

/* 0x808C8C50: daWmAntlion_c::(by use) virtual (vtable 0x80981AA0 + 0x74) */
static void al_vf74(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808C8C60: the unit's static init */
static void al_sinit(GM_CTX) {
    I2_FN(0x808C8C60u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15832;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 16);
    R(6) = R(6) + 6696;
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 24);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 29456;
    R(5) = R(5) + 1272;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808C8CC4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1284, R(0));
}

/* 0x808C8CF0: the unit's static destroy */
static void al_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 6696;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808C8D10: daWmAntlionMng_c build (profile WM_ANTLION_MNG, 625): new daWmAntlionMng_c */
static void am_build(GM_CTX) {
    I2_FN(0x808C8D10u);
    R(3) = 432;
    BL(0x808C8D24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808C8D30u, hle_fn_2_15B590);
    }
}

/* 0x808C8D40: daWmAntlionMng_c::daWmAntlionMng_c() */
static void am_ctor(GM_CTX) {
    I2_FN(0x808C8D40u);
    NV_R(31, R(3));
    BL(0x808C8D58u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 7160;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808C8D6Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31);
}

/* 0x808C8D90: daWmAntlionMng_c::dtor (vtable 0x80981BF8 + 0x48) */
static void am_dtor(GM_CTX) {
    I2_FN(0x808C8D90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 392;
        BL(0x808C8DC0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808C8DD4u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808C8DE0u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808C8DECu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C8DFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C8E20: daWmAntlionMng_c::create (vtable 0x80981BF8 + 0x8) */
static void am_create(GM_CTX) {
    I2_FN(0x808C8E20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0;
        R(5) = 0;
        BL(0x808C8E50u, hle_fn_2_15BD70);
    } else {
        R(4) = 1;
        R(5) = 1;
        BL(0x808C8E60u, hle_fn_2_15BD70);
        R(3) = R(31);
        BL(0x808C8E68u, hle_fn_2_15B7B0);
    }
    R(4) = R(31);
    R(3) = 686;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x808C8E80u, hle_fn_800F2A00);
    R(3) = 1;
}

/* 0x808C8EA0: daWmAntlionMng_c::execute (vtable 0x80981BF8 + 0x20) */
static void am_execute(GM_CTX) {
    I2_FN(0x808C8EA0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808C8EC8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C8EE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 424);
    R(4) = 0x80940000u;
    R(4) = R(4) - 15768;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808C8F00u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 1;
}

/* 0x808C8F20: daWmAntlionMng_c::draw (vtable 0x80981BF8 + 0x2C) */
static void am_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8F30: daWmAntlionMng_c::doDelete (vtable 0x80981BF8 + 0x14) */
static void am_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808C8F40: (by use) */
static void am_15b790(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 424, R(0));
}

/* 0x808C8F50: (by use) a state (the member pointer at 0x8093C268) */
static void am_state0(GM_CTX) {
}

/* 0x808C8F60: (by use) */
static void am_15b7b0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 420, R(0));
    gm_set_u32(R(3) + 424, R(0));
}

/* 0x808C8F70: (by use) a state (the member pointer at 0x8093C274) */
static void am_state1(GM_CTX) {
    I2_FN(0x808C8F70u);
    NV_R(31, R(3));
    BL(0x808C8F88u, hle_fn_2_15BF50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808C8F98u, hle_fn_2_15B790);
    }
}

/* 0x808C8FB0: daWmAntlionMng_c::processCutsceneCommand (vtable 0x80981BF8 + 0x60) */
static void am_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808C8FB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 74) != 0) {
                if (CMPS(R(4), 72) != 0) {
                    if (CMPS(R(4), 89) != 0) {
                        if (CMPS(R(4), 142) != 0) {
                            if (CMPS(R(4), 144) == 0) {
                                R(3) = 0x80430000u;
                                R(3) = gm_u32(R(3) - 24160);
                                BL(0x808C905Cu, hle_fn_2_19B140);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = R(30);
                                    BL(0x808C906Cu, hle_fn_2_15BE50);
                                }
                            }
                        } else {
                            R(3) = 0x80430000u;
                            R(3) = gm_u32(R(3) - 24160);
                            BL(0x808C9034u, hle_fn_2_19B140);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = 0;
                                R(0) = 20;
                                gm_set_u32(R(30) + 420, R(3));
                                gm_set_u32(R(30) + 428, R(0));
                            }
                        }
                    } else {
                        R(0) = 20;
                        gm_set_u32(R(3) + 428, R(0));
                    }
                } else {
                    BL(0x808C9018u, hle_fn_2_15BC00);
                }
            } else {
                R(0) = 1;
                gm_set_u32(R(3) + 420, R(0));
            }
        }
        if (CMPS(R(31), 74) != 0) {
            if (CMPS(R(31), 72) != 0) {
                if (CMPS(R(31), 89) != 0) {
                    if (CMPS(R(31), 142) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(30) + 313, R(0));
                    } else {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 24160);
                        BL(0x808C915Cu, hle_fn_2_19B140);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(30) + 420);
                            if (CMPS(R(0), 1) >= 0) {
                                R(3) = R(30);
                                BL(0x808C9178u, hle_fn_2_15BF50);
                                if (CMPS(R(3), 0) != 0) {
                                    R(12) = gm_u32(R(30) + 96);
                                    R(3) = R(30);
                                    R(12) = gm_u32(R(12) + 104);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808C9194u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                            } else {
                                R(3) = gm_u32(R(30) + 428);
                                if (CMPS(R(3), 0) > 0) {
                                    R(3) = R(3) - 1;
                                    R(0) = 1;
                                    gm_set_u32(R(30) + 428, R(3));
                                    gm_set_u32(R(30) + 420, R(0));
                                }
                            }
                        } else {
                            R(12) = gm_u32(R(30) + 96);
                            R(3) = R(30);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808C91CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                } else {
                    R(3) = gm_u32(R(30) + 428);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(30) + 428, R(0));
                    } else {
                        R(3) = R(30);
                        R(4) = 0;
                        R(5) = 1;
                        BL(0x808C9130u, hle_fn_2_15BD70);
                        R(3) = R(30);
                        BL(0x808C9138u, hle_fn_2_15BE50);
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808C914Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C9104u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24160);
            BL(0x808C909Cu, hle_fn_2_19B140);
            if (CMPS(R(3), 0) != 0 && (BL(0x808C90A8u, hle_isPlayerStarMode__12daWmPlayer_cFv), CMPS(R(3), 0) != 0)) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808C90C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(30);
                BL(0x808C90D0u, hle_fn_2_15BF50);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808C90ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808C91F0: (by use) */
static void am_15ba40(GM_CTX) {
    I2_FN(0x808C91F0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(0) = (uint32_t)-1;
    gm_set_u32(sp + 8, R(0));
    NV_R(25, R(4));
    NV_R(31, gm_u32(R(3) - 24180));
    NV_R(26, R(5));
    gm_set_u32(sp + 12, R(0));
    NV_R(27, R(6));
    NV_R(28, R(7));
    NV_R(23, (sp + 8));
    gm_set_u32(sp + 16, R(0));
    NV_R(30, 0);
    NV_R(24, 0);
    NV_R(29, 0);
    gm_set_u32(sp + 20, R(0));
    NV_R(22, 0x10000u);
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 28, R(0));
    gm_set_u32(sp + 32, R(0));
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    for (;;) {
        if (CMPS(R(27), 0) == 0) {
            R(3) = gm_u32(R(31) + 13196);
            R(0) = R(22) + 25880;
            R(4) = R(29);
            R(5) = 1024;
            R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
            R(3) = R(31) + R(0);
            R(3) = R(3) + 13204;
            BL(0x808C9280u, hle_fn_800F57C0);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(23) + R(24), R(29));
                NV_R(30, (R(30) + 1));
                NV_R(24, (R(24) + 4));
            }
        } else {
            if (CMPS(R(27), 1) == 0) {
                R(3) = gm_u32(R(31) + 13196);
                R(0) = R(22) + 25880;
                R(4) = R(29);
                R(5) = 2048;
                R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
                R(3) = R(31) + R(0);
                R(3) = R(3) + 13204;
                BL(0x808C92C0u, hle_fn_800F57C0);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u32(R(23) + R(24), R(29));
                    NV_R(30, (R(30) + 1));
                    NV_R(24, (R(24) + 4));
                }
            }
        }
        NV_R(29, (R(29) + 1));
        if (CMPS(R(29), 192) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(26));
    NV_R(31, 0);
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
    } else {
        R(3) = 0x80430000u;
        NV_R(23, R(25));
        R(3) = gm_u32(R(3) - 24160);
        NV_R(29, (sp + 8));
        NV_R(24, (uint32_t)-1);
        NV_R(22, gm_u32(R(3) + 556));
        for (;;) {
            R(3) = R(30);
            BL(0x808C9314u, fn_800B2ED0);
            R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(29) + R(3));
            if (CMPS(R(0), 0) > 0 && ((CMPS(R(28), 0) != 0 && CMPS(R(22), R(0)) != 0) || CMPS(R(28), 0) == 0)) {
                gm_set_u32(R(23) + 0, R(0));
                NV_R(23, (R(23) + 4));
                NV_R(31, (R(31) + 1));
                gm_set_u32(R(29) + R(3), R(24));
            }
            if (CMPS(R(31), R(26)) != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = 0x80430000u;
        NV_R(22, rotl32(R(27), 1) & 0xFFFFFFFEu);
        NV_R(23, gm_u32(R(3) - 24180));
        NV_R(26, 0);
        NV_R(24, (uint32_t)-1);
        for (;;) {
            R(3) = gm_u32(R(23) + 13192);
            R(4) = R(22);
            BL(0x808C9374u, hle_getEnemyRevivalCount__6dWmLibFii);
            if (CMPS(R(3), 0) > 0) {
                gm_set_u32(R(25) + 0, R(24));
            }
            NV_R(26, (R(26) + 1));
            NV_R(25, (R(25) + 4));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 2);
            NV_R(22, (R(22) + 1));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = 1;
    }
    R(11) = sp + 96;
}

/* 0x808C93B0: (by use) */
static void am_15bc00(GM_CTX) {
    I2_FN(0x808C93B0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    { uint32_t ea_ = R(6) + -15744; R(5) = gm_u32(ea_); R(6) = ea_; }
    R(7) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(6) + 4);
    NV_R(21, R(3));
    gm_set_u32(sp + 16, R(5));
    NV_R(28, (sp + 16));
    NV_R(25, gm_u32(R(7) - 24180));
    NV_R(23, 0);
    gm_set_u32(sp + 20, R(0));
    NV_R(27, 0);
    NV_R(24, gm_u32(R(4) - 24708));
    NV_R(31, 0x10000u);
    NV_R(20, 0x80430000u);
    NV_R(29, 0x80980000u);
    NV_R(30, 0);
    for (;;) {
        R(6) = gm_u32(R(28) + 0);
        R(3) = R(21);
        R(7) = gm_u8(R(29) + 7152);
        R(4) = sp + 8;
        R(5) = 2;
        BL(0x808C9420u, hle_fn_2_15BA40);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u8(R(29) + 7152, R(30));
            R(3) = 654;
            R(4) = 0;
            BL(0x808C9438u, hle_fn_8006C500);
            NV_R(26, (sp + 8));
            NV_R(22, 0);
            for (;;) {
                R(4) = gm_u32(R(26) + 0);
                if (CMPS(R(4), 0) >= 0) {
                    R(3) = gm_u32(R(25) + 13196);
                    R(0) = R(31) + 25880;
                    R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
                    R(3) = R(25) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x808C9464u, hle_fn_800F56B0);
                    R(0) = gm_u8(R(3) + 3);
                    R(3) = R(24);
                    R(4) = gm_u32(R(25) + 13192);
                    R(5) = R(22) + R(27);
                    R(8) = (uint32_t)(int8_t)R(0);
                    R(6) = gm_u32(R(25) + 13196);
                    R(7) = gm_u32(R(26) + 0);
                    NV_R(19, (R(8) - 48));
                    BL(0x808C9488u, hle_SetMapEnemyInfo__7dInfo_cFiiii);
                    R(0) = gm_u32(R(25) + 13196);
                    R(5) = R(19);
                    R(4) = 1;
                    R(6) = 1;
                    R(0) = (uint32_t)((int32_t)R(0) * 3064);
                    R(3) = R(25) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x808C94A8u, fn_800EF570);
                    R(5) = gm_u32(R(26) + 0);
                    R(4) = R(25);
                    R(3) = sp + 36;
                    BL(0x808C94B8u, hle_fn_80100200);
                    LFS(0, sp + 44);
                    R(5) = sp + 24;
                    LFS(1, sp + 40);
                    R(4) = 88;
                    LFS(2, sp + 36);
                    R(6) = 1;
                    STFS(sp + 24, 2);
                    R(3) = gm_u32(R(20) - 23940);
                    STFS(sp + 28, 1);
                    STFS(sp + 32, 0);
                    BL(0x808C94E4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                }
                NV_R(22, (R(22) + 1));
                NV_R(26, (R(26) + 4));
                if (CMPS(R(22), 2) < 0) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
        }
        NV_R(23, (R(23) + 1));
        NV_R(27, (R(27) + 2));
        cr_cmp_s(ctx, 0, (int32_t)R(23), 2);
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 112;
}

/* 0x808C9520: (by use) */
static void am_15bd70(GM_CTX) {
    I2_FN(0x808C9520u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(R(31) - 24180));
    NV_R(24, R(4));
    NV_R(28, gm_u32(R(3) - 24708));
    NV_R(25, R(5));
    NV_R(27, 0);
    NV_R(30, 0);
    NV_R(23, 0x10000u);
    for (;;) {
        NV_R(26, 0);
        for (;;) {
            R(4) = gm_u32(R(29) + 13192);
            R(3) = R(28);
            R(5) = R(26) + R(30);
            R(6) = sp + 8;
            BL(0x808C9570u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
            R(4) = gm_u32(sp + 12);
            if (CMPS(R(4), 0) >= 0) {
                R(3) = gm_u32(R(29) + 13196);
                R(0) = R(23) + 25880;
                R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
                R(3) = R(29) + R(0);
                R(3) = R(3) + 13204;
                BL(0x808C9594u, hle_fn_800F56B0);
                R(7) = gm_u32(R(31) - 24180);
                R(4) = R(24);
                R(0) = gm_u8(R(3) + 3);
                R(6) = R(25);
                R(5) = gm_u32(R(7) + 13196);
                R(3) = (uint32_t)(int8_t)R(0);
                R(0) = (uint32_t)((int32_t)R(5) * 3064);
                R(5) = R(3) - 48;
                R(3) = R(7) + R(0);
                R(3) = R(3) + 416;
                BL(0x808C95C0u, fn_800EF570);
            }
            NV_R(26, (R(26) + 1));
            if (CMPS(R(26), 2) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(27, (R(27) + 1));
        NV_R(30, (R(30) + 2));
        if (CMPS(R(27), 2) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x808C9600: (by use) */
static void am_15be50(GM_CTX) {
    I2_FN(0x808C9600u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(R(4) - 24180));
    NV_R(27, 0);
    NV_R(28, gm_u32(R(3) - 24708));
    NV_R(31, 0);
    for (;;) {
        NV_R(26, 0);
        for (;;) {
            NV_R(30, R(26) + R(31));
            R(4) = gm_u32(R(29) + 13192);
            R(3) = R(28);
            R(6) = sp + 8;
            R(5) = R(30);
            BL(0x808C9648u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(0), 0) >= 0) {
                R(4) = gm_u32(R(29) + 13192);
                R(3) = R(28);
                R(6) = gm_u32(R(29) + 13196);
                R(5) = R(30);
                R(7) = (uint32_t)-1;
                BL(0x808C966Cu, hle_SetMapEnemyInfo__7dInfo_cFiiii);
            }
            NV_R(26, (R(26) + 1));
            if (CMPS(R(26), 2) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(27, (R(27) + 1));
        NV_R(31, (R(31) + 2));
        if (CMPS(R(27), 2) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x808C96A0: (by use) */
static void am_15bef0(GM_CTX) {
    I2_FN(0x808C96A0u);
    NV_R(31, 0x80430000u);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u8(R(31) - 23987);
        R(4) = R(30);
        BL(0x808C96C8u, hle_getEnemyRevivalCount__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        } else {
            NV_R(30, (R(30) + 1));
            if (CMPS(R(30), 2) >= 0) {
                R(3) = 0;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808C9700: (by use) */
static void am_15bf50(GM_CTX) {
    I2_FN(0x808C9700u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 420);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) != 0) {
                if (CMPS(R(0), 4) != 0) {
                    if (CMPS(R(0), 5) != 0) {
                        if (CMPS(R(0), 6) != 0) {
                            if (CMPS(R(0), 7) == 0) {
                                NV_R(31, 1);
                            }
                        } else {
                            R(4) = gm_u32(R(3) + 428);
                            if (CMPS(R(4), 0) > 0) {
                                R(0) = R(4) - 1;
                                gm_set_u32(R(3) + 428, R(0));
                            } else {
                                R(0) = 7;
                                gm_set_u32(R(3) + 420, R(0));
                            }
                        }
                    } else {
                        R(4) = gm_u32(R(3) + 428);
                        if (CMPS(R(4), 0) > 0) {
                            R(0) = R(4) - 1;
                            gm_set_u32(R(3) + 428, R(0));
                        } else {
                            R(3) = 0x80430000u;
                            R(3) = gm_u32(R(3) - 24180);
                            R(0) = gm_u32(R(3) + 13196);
                            R(0) = (uint32_t)((int32_t)R(0) * 3064);
                            R(3) = R(3) + R(0);
                            R(3) = R(3) + 416;
                            BL(0x808C97F8u, fn_800EF700);
                            R(3) = 30;
                            R(0) = 6;
                            gm_set_u32(R(30) + 428, R(3));
                            gm_set_u32(R(30) + 420, R(0));
                        }
                    }
                } else {
                    R(4) = 0;
                    R(5) = 1;
                    BL(0x808C97B0u, hle_fn_2_15BD70);
                    R(3) = 5;
                    R(0) = 20;
                    gm_set_u32(R(30) + 420, R(3));
                    gm_set_u32(R(30) + 428, R(0));
                }
            } else {
                R(4) = 0;
                R(5) = 1;
                BL(0x808C9798u, hle_fn_2_15BD70);
                R(0) = 4;
                gm_set_u32(R(30) + 420, R(0));
            }
        } else {
            R(4) = gm_u32(R(3) + 428);
            { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 428, R(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = 3;
                gm_set_u32(R(3) + 420, R(0));
            }
        }
    } else {
        R(4) = 60;
        R(0) = 2;
        gm_set_u32(R(3) + 428, R(4));
        gm_set_u32(R(3) + 420, R(0));
    }
    R(3) = R(31);
}

/* 0x808C9850: (by use) */
static void am_15c0a0(GM_CTX) {
    I2_FN(0x808C9850u);
    NV_R(31, 0x80430000u);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u8(R(31) - 23987);
        R(4) = R(30);
        BL(0x808C9878u, hle_getEnemyRevivalCount__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u8(R(31) - 23987);
            R(4) = R(30);
            R(5) = 4;
            BL(0x808C9890u, hle_fn_800FC190);
            return;
        } else {
            NV_R(30, (R(30) + 1));
            if (CMPS(R(30), 2) >= 0) {
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808C98C0: daWmAntlionMng_c::(by use) virtual (vtable 0x80981BF8 + 0x58) */
static void am_vf58(GM_CTX) {
    R(3) = 1;
}

/* 0x808C98D0: the unit's static init */
static void am_sinit(GM_CTX) {
    I2_FN(0x808C98D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15792;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 72);
    R(6) = R(6) + 7104;
    LFS(1, R(5) + 76);
    LFS(0, R(5) + 80);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 26272;
    R(5) = R(5) + 1288;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808C9934u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1300, R(0));
}

/* 0x808C9960: the unit's static destroy */
static void am_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 7104;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808C9980: daWmBoard_c build (profile WM_BOARD, 677): new daWmBoard_c */
static void bd_build(GM_CTX) {
    I2_FN(0x808C9980u);
    R(3) = 496;
    BL(0x808C9994u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808C99A0u, hle_fn_2_15C200);
    }
}

/* 0x808C99B0: daWmBoard_c::daWmBoard_c() */
static void bd_ctor(GM_CTX) {
    I2_FN(0x808C99B0u);
    NV_R(30, R(3));
    BL(0x808C99CCu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 7416;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808C99E8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 424, R(31));
    R(3) = R(30) + 428;
    BL(0x808C99F8u, hle_fn_8016A2F0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 444, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 440, R(3));
    R(3) = R(30) + 452;
    gm_set_u32(R(30) + 448, R(31));
    BL(0x808C9A14u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 480, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(30) + 440, R(3));
    R(3) = R(30);
}

/* 0x808C9A40: daWmBoard_c::dtor (vtable 0x80981CF8 + 0x48) */
static void bd_dtor(GM_CTX) {
    I2_FN(0x808C9A40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 492);
        R(4) = 0x80980000u;
        R(4) = R(4) + 7416;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808C9A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(30) + 440;
        R(4) = (uint32_t)-1;
        BL(0x808C9AA4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808C9AB0u, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808C9ABCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808C9AD4u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808C9AE0u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808C9AECu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808C9AFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808C9B20: daWmBoard_c::create (vtable 0x80981CF8 + 0x8) */
static void bd_create(GM_CTX) {
    I2_FN(0x808C9B20u);
    NV_R(31, R(3));
    BL(0x808C9B38u, hle_fn_2_15C5D0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15700);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808C9B64u, hle_fn_2_15C810);
    R(3) = R(31);
    BL(0x808C9B6Cu, hle_fn_2_15C8C0);
    R(3) = 28;
    BL(0x808C9B74u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(0) = 0;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, R(0));
        gm_set_u8(R(3) + 13, R(0));
        gm_set_u8(R(3) + 14, R(0));
        gm_set_u32(R(3) + 24, R(0));
    }
    gm_set_u32(R(31) + 492, R(3));
    R(4) = 0x80940000u;
    R(5) = R(4) - 15704;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) - 15704);
    gm_set_u32(R(3) + 24, R(5));
    R(4) = R(4) - 1;
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    R(3) = 1;
}

/* 0x808C9BE0: daWmBoard_c::execute (vtable 0x80981CF8 + 0x20) */
static void bd_execute(GM_CTX) {
    I2_FN(0x808C9BE0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 492);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 492);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 440;
        R(4) = 0;
        BL(0x808C9C28u, getEntryField28__Q23m3d11anmTexSrt_cFi_80167B80);
        R(3) = gm_u32(R(30) + 492);
        BL(0x808C9C30u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(30) + 440;
        R(4) = 0;
        BL(0x808C9C3Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(3) = R(31);
    BL(0x808C9C4Cu, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808C9C5Cu, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C9C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 488);
        R(4) = 0x80940000u;
        R(4) = R(4) - 15696;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808C9C98u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(4) = 0x80430000u;
    R(3) = 0x80980000u;
    NV_R(31, gm_u32(R(4) - 24180));
    R(5) = 0;
    R(4) = gm_u32(R(3) + 7288);
    R(3) = R(31);
    BL(0x808C9CB8u, hle_fn_80100530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!(CR_BIT(ctx, 2))) {
        R(4) = gm_u32(R(3) + 8);
        R(3) = R(31);
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(0) + R(4);
        } else {
            R(4) = 0;
        }
        R(5) = R(30) + 172;
        BL(0x808C9CE8u, hle_fn_801006E0);
    }
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 440);
    R(3) = R(30) + 440;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808C9D18u, hle_fn_2_15C810);
    R(3) = 1;
}

/* 0x808C9D40: daWmBoard_c::draw (vtable 0x80981CF8 + 0x2C) */
static void bd_draw(GM_CTX) {
    I2_FN(0x808C9D40u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808C9D70: daWmBoard_c::doDelete (vtable 0x80981CF8 + 0x14) */
static void bd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808C9D80: (by use) */
static void bd_15c5d0(GM_CTX) {
    I2_FN(0x808C9D80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80980000u);
    NV_R(30, (R(30) + 7272));
    NV_R(28, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808C9DC4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 120;
    R(3) = R(3) + 4;
    BL(0x808C9DDCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 424, R(3));
    R(3) = R(28) + 424;
    R(4) = R(30) + 120;
    BL(0x808C9DECu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(4) = sp + 12;
    R(5) = R(28) + 396;
    R(6) = 64;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 428;
    R(7) = 1;
    R(8) = 0;
    BL(0x808C9E10u, hle_fn_8016A3A0);
    NV_R(31, gm_u32(R(28) + 432));
    NV_R(29, 0);
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 28688;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808C9E44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x30000u;
    R(4) = R(4) + 1;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(30) + 96;
    R(3) = R(28) + 424;
    R(4) = gm_u32(R(4) + 0);
    NV_R(31, 0x80940000u);
    BL(0x808C9E94u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 24);
    R(4) = sp + 20;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 440;
    R(5) = sp + 16;
    R(6) = R(28) + 396;
    gm_set_u32(sp + 20, R(0));
    R(7) = 0;
    R(8) = 1;
    BL(0x808C9EBCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(28) + 440;
    R(4) = 0;
    R(5) = 0;
    BL(0x808C9ECCu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) - 15680);
    R(3) = R(28) + 440;
    R(4) = 0;
    BL(0x808C9EDCu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) - 15680);
    R(3) = R(28) + 440;
    R(4) = 0;
    BL(0x808C9EECu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(28) + 428);
    R(3) = R(28) + 428;
    R(4) = R(28) + 440;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808C9F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, 0);
    for (;;) {
        R(3) = sp + 28;
        R(5) = R(30) + 136;
        R(6) = R(29) + 1;
        R(4) = 10;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x808C9F20u, snprintf_802E16E8);
        R(3) = sp + 24;
        R(4) = sp + 28;
        BL(0x808C9F2Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
        cr_cmp_s(ctx, 6, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!(CR_BIT(ctx, 26))) {
            R(0) = gm_u32(R(28) + 4);
            R(0) = R(0) & 0xFu;
            if (CMPS(R(29), R(0)) == 0) {
                R(3) = R(28) + 428;
                if (!(CR_BIT(ctx, 26))) {
                    R(4) = gm_u32(R(4) + 12);
                } else {
                    R(4) = 0;
                }
                R(5) = 1;
                BL(0x808C9F64u, fn_8000D660);
            } else {
                R(3) = R(28) + 428;
                if (!(CR_BIT(ctx, 26))) {
                    R(4) = gm_u32(R(4) + 12);
                } else {
                    R(4) = 0;
                }
                R(5) = 0;
                BL(0x808C9F84u, fn_8000D660);
            }
        }
        NV_R(29, (R(29) + 1));
        if (CMPS(R(29), 8) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(28) + 428;
    BL(0x808C9F98u, hle_fn_800F2A20);
    R(3) = R(28) + 396;
    BL(0x808C9FA0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808C9FC0: (by use) */
static void bd_15c810(GM_CTX) {
    I2_FN(0x808C9FC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808CA00Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CA038u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808CA044u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808CA050u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808CA05Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CA070: (by use) */
static void bd_15c8c0(GM_CTX) {
    I2_FN(0x808CA070u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0xFu;
    BL(0x808CA090u, hle_fn_800FC470);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 292, R(0));
    }
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, R(4) - 15676);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    BL(0x808CA0BCu, hle_fn_2_15C920);
}

/* 0x808CA0D0: (by use) */
static void bd_15c920(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 488, R(0));
}

/* 0x808CA0E0: (by use) a state (the member pointer at 0x8093C2B0) */
static void bd_state0(GM_CTX) {
}

/* 0x808CA0F0: daWmBoard_c::processCutsceneCommand (vtable 0x80981CF8 + 0x60) */
static void bd_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808CA0F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && (BL(0x808CA110u, hle_fn_800F60E0), CMPS(R(3), 0) == 0)) {
        R(0) = 1;
        gm_set_u8(R(31) + 313, R(0));
    }
}

/* 0x808CA140: the unit's static init */
static void bd_sinit(GM_CTX) {
    I2_FN(0x808CA140u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15704;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 32);
    R(6) = R(6) + 7308;
    LFS(1, R(5) + 36);
    LFS(0, R(5) + 40);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 24112;
    R(5) = R(5) + 1304;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CA1A4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1316, R(0));
}

/* 0x808CA1D0: the unit's static destroy */
static void bd_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 7308;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CA1F0: daWmBubble_c build (profile WM_BUBBLE, 678): new daWmBubble_c */
static void bb_build(GM_CTX) {
    I2_FN(0x808CA1F0u);
    R(3) = 2200;
    BL(0x808CA204u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CA210u, hle_fn_2_15CA70);
    }
}

/* 0x808CA220: daWmBubble_c::daWmBubble_c() */
static void bb_ctor(GM_CTX) {
    I2_FN(0x808CA220u);
    NV_R(31, R(3));
    BL(0x808CA238u, hle_fn_800F5FD0);
    R(3) = 0x80980000u;
    R(4) = 0x80980000u;
    R(3) = R(3) + 8400;
    gm_set_u32(R(31) + 96, R(3));
    R(4) = R(4) + 8512;
    gm_set_u32(R(31) + 392, R(4));
    R(3) = R(31) + 400;
    gm_set_u32(R(31) + 396, R(31));
    BL(0x808CA25Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(4) = 0x80170000u;
    R(5) = 0x80170000u;
    R(3) = R(31) + 428;
    R(6) = 64;
    R(4) = R(4) - 25392;
    R(5) = R(5) - 25312;
    R(7) = 3;
    BL(0x808CA27Cu, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 620;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 3;
    BL(0x808CA29Cu, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x80160000u;
    R(3) = R(31) + 788;
    R(6) = 44;
    R(4) = R(4) + 1696;
    R(5) = R(5) + 30368;
    R(7) = 3;
    BL(0x808CA2BCu, __construct_array_802DC9A0);
    R(0) = 0;
    R(4) = 0x808D0000u;
    R(5) = 0x808D0000u;
    gm_set_u8(R(31) + 940, R(0));
    R(3) = R(31) + 952;
    R(4) = R(4) - 23744;
    R(5) = R(5) - 23632;
    R(6) = 124;
    R(7) = 10;
    BL(0x808CA2E4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808CA300: (by use) */
static void bb_15cb50(GM_CTX) {
    I2_FN(0x808CA300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808CA328u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808CA340: (by use) */
static void bb_15cb90(GM_CTX) {
    I2_FN(0x808CA340u);
    NV_R(30, R(3));
    R(3) = R(3) + 16;
    BL(0x808CA360u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = 0x80330000u;
    NV_R(31, 0);
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 80, R(3));
    R(3) = R(30) + 92;
    gm_set_u32(R(30) + 84, R(31));
    gm_set_u32(R(30) + 88, R(31));
    BL(0x808CA380u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 120, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(30) + 80, R(3));
    R(3) = R(30);
}

/* 0x808CA3B0: (by use) */
static void bb_15cc00(GM_CTX) {
    I2_FN(0x808CA3B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 80;
        BL(0x808CA3E0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 16;
        R(4) = (uint32_t)-1;
        BL(0x808CA3ECu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CA3FCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808CA420: daWmBubble_c::dtor (vtable 0x809820D0 + 0x48) */
static void bb_dtor(GM_CTX) {
    I2_FN(0x808CA420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 948);
        R(4) = 0x80980000u;
        R(4) = R(4) + 8400;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808CA478u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = 0x808D0000u;
        R(3) = R(30) + 952;
        R(4) = R(4) - 23632;
        R(5) = 124;
        R(6) = 10;
        BL(0x808CA490u, __destroy_arr_802DCA98);
        R(4) = 0x80160000u;
        R(3) = R(30) + 788;
        R(4) = R(4) + 30368;
        R(5) = 44;
        R(6) = 3;
        BL(0x808CA4A8u, __destroy_arr_802DCA98);
        R(4) = 0x807C0000u;
        R(3) = R(30) + 620;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 3;
        BL(0x808CA4C0u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(30) + 428;
        R(4) = R(4) - 25312;
        R(5) = 64;
        R(6) = 3;
        BL(0x808CA4D8u, __destroy_arr_802DCA98);
        R(3) = R(30) + 400;
        R(4) = (uint32_t)-1;
        BL(0x808CA4E4u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CA4F8u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CA504u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CA510u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CA520u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CA540: (by use) */
static void bb_15cd90(GM_CTX) {
    I2_FN(0x808CA540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808CA568u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808CA580: daWmBubble_c::create (vtable 0x809820D0 + 0x8) */
static void bb_create(GM_CTX) {
    I2_FN(0x808CA580u);
    NV_R(30, R(3));
    BL(0x808CA59Cu, hle_fn_2_15D1E0);
    LFS(2, R(30) + 172);
    R(3) = R(30);
    LFS(1, R(30) + 176);
    LFS(0, R(30) + 180);
    STFS(R(30) + 928, 2);
    STFS(R(30) + 932, 1);
    STFS(R(30) + 936, 0);
    BL(0x808CA5BCu, hle_fn_2_15CED0);
    R(4) = 0x80940000u;
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 176);
    R(3) = 64;
    LFS(1, R(30) + 180);
    LFS(0, R(4) - 15656);
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
    BL(0x808CA5E8u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80980000u;
        R(4) = 0x80940000u;
        R(5) = R(5) + 8388;
        gm_set_u32(R(3) + 0, R(5));
        LFS(0, R(4) - 15652);
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(5) = 0x80980000u;
    gm_set_u32(R(30) + 948, R(3));
    R(5) = R(5) + 7720;
    R(4) = R(30) + 392;
    R(0) = R(5) + 44;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(30) + 428;
    BL(0x808CA634u, hle_fn_8016A000);
    R(3) = R(30);
    BL(0x808CA63Cu, hle_fn_2_15D4A0);
    NV_R(31, (R(30) + 428));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = 0;
        R(5) = 0;
        BL(0x808CA654u, hle_fn_8016A2A0);
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 64));
        if (CMPS(R(30), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = 1;
}

/* 0x808CA680: (by use) */
static void bb_15ced0(GM_CTX) {
    I2_FN(0x808CA680u);
    NV_R(31, R(3));
    BL(0x808CA698u, hle_fn_2_15D8E0);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0x80980000u;
    R(3) = R(3) + 7720;
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    LFS(0, R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    if (CR_BIT(ctx, 2) || CMPS(R(0), 1) == 0) {
        R(4) = 0x809A0000u;
        R(3) = 0x80940000u;
        R(5) = gm_u32(R(4) + 1336);
        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
        R(4) = 0x80430000u;
        LFS(0, R(3) - 15656);
        R(0) = R(5) | R(0);
        gm_set_u32(R(31) + 4, R(0));
        R(0) = rotl32(R(0), 16) & 0xFFFFu;
        R(3) = gm_u32(R(4) - 24160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        LFS(2, R(3) + 172);
        STFS(R(31) + 172, 2);
        LFS(1, R(3) + 176);
        STFS(R(31) + 176, 1);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(1, R(3) + 180);
        STFS(R(31) + 180, 1);
        STFS(R(31) + 176, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(4) - 24160);
            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
            if (CMPS(R(0), 0) > 0) {
                R(3) = 0x80940000u;
                LFS(0, R(3) - 15648);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                STFS(R(31) + 172, 0);
            } else {
                R(3) = 0x80940000u;
                LFS(0, R(3) - 15648);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                STFS(R(31) + 172, 0);
            }
        }
        R(3) = R(31);
        BL(0x808CA754u, hle_fn_2_15D910);
    }
}

/* 0x808CA770: daWmBubble_c::execute (vtable 0x809820D0 + 0x20) */
static void bb_execute(GM_CTX) {
    I2_FN(0x808CA770u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CA798u, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808CA7A8u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CA7C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808CA7CCu, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if ((CMPS(R(3), 0) != 0 && (R(3) = R(31), BL(0x808CA7DCu, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 56) == 0)) || (R(3) = R(31), BL(0x808CA7ECu, FUN_80915600__11dCsSeqMng_cFv_80915610), CMPS(R(3), 0) == 0) || (R(0) = gm_u32(R(30) + 920), CMPS(R(0), 2) == 0)) {
        R(4) = 0x80980000u;
        R(3) = 0x809A0000u;
        R(4) = R(4) + 7720;
        LFS(1, R(4) + 16);
        R(3) = R(3) + 1344;
        LFS(2, R(4) + 20);
        BL(0x808CA81Cu, hle_fn_800FC5C0);
        R(3) = R(31);
        BL(0x808CA824u, hle_GetCutName__11dCsSeqMng_cFv);
        if (CMPS(R(3), 77) != 0 && (R(3) = R(31), BL(0x808CA834u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 76) != 0)) {
            R(0) = gm_u32(R(30) + 920);
            R(4) = 0x80940000u;
            R(4) = R(4) - 15640;
            R(3) = R(30);
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(12) = R(4) + R(0);
            BL(0x808CA858u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
        }
    }
    R(0) = gm_u8(R(30) + 940);
    if (CMPS(R(0), 0) != 0 && (R(3) = R(31), BL(0x808CA870u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 86) != 0)) {
        R(3) = gm_u32(R(30) + 948);
        BL(0x808CA880u, hle_fn_801037C0);
    }
    R(3) = R(31);
    BL(0x808CA888u, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) == 0 || (R(3) = R(31), BL(0x808CA898u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 56) == 0)) {
        R(3) = R(30);
        BL(0x808CA8A8u, hle_fn_2_15E410);
    }
    R(3) = R(30);
    BL(0x808CA8B0u, hle_fn_2_15D4A0);
    R(3) = 1;
}

/* 0x808CA8D0: daWmBubble_c::draw (vtable 0x809820D0 + 0x2C) */
static void bb_draw(GM_CTX) {
    I2_FN(0x808CA8D0u);
    R(4) = 1;
    NV_R(29, R(3));
    BL(0x808CA8F4u, hle_fn_800F6920);
    NV_R(31, (R(29) + 428));
    NV_R(30, 0);
    for (;;) {
        if (CMPU(R(30), 0x1u) <= 0) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808CA918u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 64));
        if (CMPS(R(30), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(31, (R(29) + 968));
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CA944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 124));
        if (CMPS(R(30), 10) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = 1;
}

/* 0x808CA980: daWmBubble_c::doDelete (vtable 0x809820D0 + 0x14) */
static void bb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CA990: (by use) */
static void bb_15d1e0(GM_CTX) {
    I2_FN(0x808CA990u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(27, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(31, R(3));
    NV_R(27, (R(27) + 7656));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 400;
    BL(0x808CA9CCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(27) + 648;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(27) + 668;
    R(3) = R(3) + 4;
    BL(0x808CA9E4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 52, R(3));
    NV_R(25, (R(27) + 612));
    NV_R(26, (R(31) + 428));
    NV_R(24, (R(27) + 624));
    NV_R(23, (R(31) + 788));
    NV_R(22, (R(27) + 636));
    NV_R(21, (R(31) + 620));
    NV_R(20, 0);
    NV_R(29, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(25) + 0);
        R(3) = sp + 52;
        BL(0x808CAA14u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 36, R(3));
        NV_R(30, R(3));
        R(3) = R(26);
        R(4) = sp + 36;
        R(5) = R(31) + 400;
        R(6) = 548;
        R(7) = 1;
        R(8) = 0;
        BL(0x808CAA38u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(26);
        BL(0x808CAA40u, hle_fn_800F2A30);
        R(4) = gm_u32(R(24) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(3) = sp + 52;
            BL(0x808CAA54u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 28, R(3));
            NV_R(28, R(3));
            R(3) = R(23);
            R(4) = sp + 32;
            gm_set_u32(sp + 32, R(30));
            R(5) = sp + 28;
            R(6) = R(31) + 400;
            R(7) = 0;
            R(8) = 1;
            BL(0x808CAA7Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
            gm_set_u32(sp + 48, R(28));
            R(3) = R(23);
            R(4) = R(26);
            R(5) = sp + 48;
            R(6) = 0;
            R(7) = 0;
            BL(0x808CAA98u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
            LFS(1, R(29) - 15592);
            R(3) = R(23);
            R(4) = 0;
            BL(0x808CAAA8u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
            R(12) = gm_u32(R(26) + 0);
            R(3) = R(26);
            R(4) = R(23);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808CAAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = gm_u32(R(22) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(3) = sp + 52;
            BL(0x808CAAD4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 20, R(3));
            NV_R(28, R(3));
            R(3) = R(21);
            R(4) = sp + 24;
            gm_set_u32(sp + 24, R(30));
            R(5) = sp + 20;
            R(6) = R(31) + 400;
            R(7) = 0;
            BL(0x808CAAF8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            gm_set_u32(sp + 44, R(28));
            R(3) = R(21);
            R(4) = R(26);
            R(5) = sp + 44;
            R(6) = 0;
            BL(0x808CAB10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(29) - 15592);
            R(3) = R(26);
            R(4) = R(21);
            BL(0x808CAB20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
        NV_R(20, (R(20) + 1));
        NV_R(26, (R(26) + 64));
        cr_cmp_s(ctx, 0, (int32_t)R(20), 3);
        NV_R(24, (R(24) + 4));
        NV_R(23, (R(23) + 44));
        NV_R(22, (R(22) + 4));
        NV_R(21, (R(21) + 56));
        NV_R(25, (R(25) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(26, (R(31) + 968));
    NV_R(25, (R(31) + 1032));
    NV_R(20, 0);
    NV_R(30, 0x80940000u);
    for (;;) {
        R(3) = sp + 52;
        R(4) = R(27) + 676;
        BL(0x808CAB60u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(28, R(3));
        R(3) = R(26);
        R(4) = sp + 16;
        R(5) = R(31) + 400;
        R(6) = 548;
        R(7) = 1;
        R(8) = 0;
        BL(0x808CAB84u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(26);
        BL(0x808CAB8Cu, hle_fn_800F2A30);
        R(3) = sp + 52;
        R(4) = R(27) + 676;
        BL(0x808CAB98u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(29, R(3));
        R(3) = R(25);
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(28));
        R(5) = sp + 8;
        R(6) = R(31) + 400;
        R(7) = 0;
        R(8) = 1;
        BL(0x808CABC0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
        gm_set_u32(sp + 40, R(29));
        R(3) = R(25);
        R(4) = R(26);
        R(5) = sp + 40;
        R(6) = 0;
        R(7) = 0;
        BL(0x808CABDCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        LFS(1, R(30) - 15592);
        R(3) = R(25);
        R(4) = 0;
        BL(0x808CABECu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = R(25);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CAC04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(20, (R(20) + 1));
        NV_R(25, (R(25) + 124));
        cr_cmp_s(ctx, 0, (int32_t)R(20), 10);
        NV_R(26, (R(26) + 124));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(31) + 400;
    BL(0x808CAC20u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(27) + 688;
    R(3) = R(31);
    R(6) = R(4);
    R(5) = R(27) + 704;
    R(7) = 0;
    BL(0x808CAC38u, hle_fn_800F6710);
    R(11) = sp + 112;
}

/* 0x808CAC50: (by use) */
static void bb_15d4a0(GM_CTX) {
    I2_FN(0x808CAC50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    LFS(3, R(3) + 228);
    NV_R(31, 0x80940000u);
    LFS(1, R(3) + 224);
    NV_R(31, (R(31) - 15656));
    LFS(2, R(3) + 220);
    NV_R(30, R(3));
    STFS(sp + 172, 2);
    NV_R(23, (R(3) + 788));
    LFS(0, R(31) + 64);
    NV_R(24, 0);
    STFS(sp + 176, 1);
    STFS(sp + 180, 3);
    R(3) = gm_u32(R(3) + 948);
    STFS(sp + 124, 0);
    LFS(4, R(3) + 12);
    STFS(sp + 128, 0);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[4].d);
    STFS(sp + 132, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[4].d);
    STFS(sp + 112, 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[4].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[4].d);
    STFS(sp + 116, 4);
    STFS(sp + 120, 4);
    STFS(sp + 172, 2);
    STFS(sp + 176, 1);
    STFS(sp + 180, 0);
    for (;;) {
        R(12) = gm_u32(R(23) + 0);
        R(3) = R(23);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CACF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(24, (R(24) + 1));
        NV_R(23, (R(23) + 44));
        if (CMPS(R(24), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(23, (R(30) + 1032));
    NV_R(24, 0);
    for (;;) {
        R(12) = gm_u32(R(23) + 0);
        R(3) = R(23);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CAD20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(24, (R(24) + 1));
        NV_R(23, (R(23) + 124));
        if (CMPS(R(24), 10) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(3, R(30) + 180);
    R(3) = R(30) + 124;
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
    STFS(sp + 160, 1);
    STFS(sp + 164, 2);
    STFS(sp + 168, 3);
    gm_set_u16(sp + 56, R(5));
    gm_set_u16(sp + 58, R(4));
    gm_set_u16(sp + 60, R(0));
    BL(0x808CAD68u, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 60);
    R(3) = R(30) + 124;
    R(7) = gm_u16(sp + 58);
    R(4) = sp + 44;
    R(0) = gm_u16(sp + 56);
    R(5) = sp + 48;
    gm_set_u16(sp + 52, R(6));
    R(6) = sp + 52;
    gm_set_u16(sp + 48, R(7));
    gm_set_u16(sp + 44, R(0));
    BL(0x808CAD94u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(30) + 428;
    R(4) = R(30) + 124;
    BL(0x808CADA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 428;
    R(4) = sp + 172;
    BL(0x808CADACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 428;
    R(4) = 0;
    BL(0x808CADB8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 428;
    BL(0x808CADC0u, hle_fn_80168400);
    R(3) = R(30) + 428;
    R(5) = sp + 184;
    R(4) = 0;
    BL(0x808CADD0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(3, sp + 228);
    R(3) = R(30) + 124;
    LFS(2, sp + 212);
    LFS(1, sp + 196);
    R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
    STFS(sp + 148, 1);
    STFS(sp + 152, 2);
    STFS(sp + 156, 3);
    STFS(sp + 160, 1);
    STFS(sp + 164, 2);
    STFS(sp + 168, 3);
    gm_set_u16(sp + 56, R(5));
    gm_set_u16(sp + 58, R(4));
    gm_set_u16(sp + 60, R(0));
    BL(0x808CAE14u, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 60);
    R(3) = R(30) + 124;
    R(7) = gm_u16(sp + 58);
    R(4) = sp + 32;
    R(0) = gm_u16(sp + 56);
    R(5) = sp + 36;
    gm_set_u16(sp + 40, R(6));
    R(6) = sp + 40;
    gm_set_u16(sp + 36, R(7));
    gm_set_u16(sp + 32, R(0));
    BL(0x808CAE40u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(30) + 492;
    R(4) = R(30) + 124;
    BL(0x808CAE4Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(3, sp + 180);
    R(3) = R(30) + 492;
    LFS(2, R(31) + 68);
    R(4) = sp + 100;
    LFS(1, sp + 176);
    LFS(0, sp + 172);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    STFS(sp + 108, 3);
    STFS(sp + 100, 0);
    STFS(sp + 104, 1);
    BL(0x808CAE80u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x808CAE8Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(2, sp + 156);
    R(3) = R(30) + 124;
    LFS(0, R(31) + 72);
    LFS(1, sp + 148);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(2, sp + 152);
    R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
    STFS(sp + 160, 1);
    STFS(sp + 164, 2);
    STFS(sp + 168, 3);
    gm_set_u16(sp + 56, R(5));
    gm_set_u16(sp + 58, R(4));
    gm_set_u16(sp + 60, R(0));
    BL(0x808CAECCu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 60);
    R(3) = R(30) + 124;
    R(7) = gm_u16(sp + 58);
    R(4) = sp + 20;
    R(0) = gm_u16(sp + 56);
    R(5) = sp + 24;
    gm_set_u16(sp + 28, R(6));
    R(6) = sp + 28;
    gm_set_u16(sp + 24, R(7));
    gm_set_u16(sp + 20, R(0));
    BL(0x808CAEF8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(30) + 556;
    R(4) = R(30) + 124;
    BL(0x808CAF04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 556;
    R(4) = sp + 172;
    BL(0x808CAF10u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 556;
    R(4) = 0;
    BL(0x808CAF1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    NV_R(26, 0x80980000u);
    NV_R(29, gm_u16(sp + 60));
    NV_R(28, gm_u16(sp + 58));
    NV_R(24, R(30));
    LFS(30, R(31) + 64);
    NV_R(25, (R(30) + 952));
    { uint32_t ea_ = R(31) + 80; ctx->f[31].u = ld64(base, ea_); }
    NV_R(23, (R(30) + 968));
    NV_R(31, gm_u16(sp + 56));
    NV_R(26, (R(26) + 7720));
    NV_R(22, 0);
    NV_R(27, 0x43300000u);
    for (;;) {
        R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 40);
        R(3) = R(30) + 124;
        R(4) = gm_u32(R(30) + 948);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 236, R(0));
        LFS(6, R(4) + 12);
        gm_set_u32(sp + 232, R(27));
        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[30].d * ctx->f[6].d);
        LFS(5, R(30) + 228);
        { uint32_t ea_ = sp + 232; ctx->f[4].u = ld64(base, ea_); }
        LFS(0, R(24) + 964);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[31].d);
        LFS(1, R(25) + 0);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d + ctx->f[6].d);
        LFS(2, R(25) + 4);
        LFS(3, R(25) + 8);
        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[0].d / ctx->f[4].d);
        LFS(4, R(30) + 224);
        LFS(0, R(30) + 220);
        STFS(sp + 160, 1);
        STFS(sp + 164, 2);
        STFS(sp + 168, 3);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[6].d);
        STFS(sp + 88, 30);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[6].d);
        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[5].d * ctx->f[7].d);
        STFS(sp + 92, 30);
        ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[4].d * ctx->f[7].d);
        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[0].d * ctx->f[7].d);
        STFS(sp + 96, 30);
        STFS(sp + 76, 6);
        STFS(sp + 80, 6);
        STFS(sp + 84, 6);
        STFS(sp + 64, 0);
        STFS(sp + 68, 4);
        STFS(sp + 72, 5);
        STFS(sp + 136, 7);
        STFS(sp + 140, 9);
        STFS(sp + 144, 8);
        BL(0x808CAFECu, PSMTXTrans_801C0BD0);
        gm_set_u16(sp + 16, R(29));
        R(3) = R(30) + 124;
        R(4) = sp + 8;
        R(5) = sp + 12;
        gm_set_u16(sp + 12, R(28));
        R(6) = sp + 16;
        gm_set_u16(sp + 8, R(31));
        BL(0x808CB00Cu, hle_applyRotationYXZ__4mMtxFPsPsPs);
        R(3) = R(23);
        R(4) = R(30) + 124;
        BL(0x808CB018u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(23);
        R(4) = sp + 136;
        BL(0x808CB024u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(23);
        R(4) = 0;
        BL(0x808CB030u, hle_calcWorld__Q23m3d5mdl_cFb);
        NV_R(22, (R(22) + 1));
        NV_R(24, (R(24) + 124));
        cr_cmp_s(ctx, 0, (int32_t)R(22), 10);
        NV_R(23, (R(23) + 124));
        NV_R(25, (R(25) + 124));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = 0x80980000u;
    R(3) = R(30);
    R(4) = R(4) + 7720;
    LFS(1, R(4) + 28);
    LFS(2, R(4) + 24);
    BL(0x808CB060u, hle_fn_800F6910);
    R(11) = sp + 288;
}

/* 0x808CB090: (by use) */
static void bb_15d8e0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 920, R(0));
}

/* 0x808CB0A0: (by use) a state (the member pointer at 0x8093C2E8) */
static void bb_state0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 0) == 0) {
        hle_fn_2_15DB20(ctx, base);
    }
}

/* 0x808CB0B0: (by use) */
static void bb_15d900(GM_CTX) {
}

/* 0x808CB0C0: (by use) */
static void bb_15d910(GM_CTX) {
    I2_FN(0x808CB0C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 16) & 0xFFFFu;
    if (CMPS(R(0), 2) == 0) {
        R(0) = R(4) & 0xFFu;
        R(8) = 0x80980000u;
        R(0) = (uint32_t)((int32_t)R(0) * 44);
        R(4) = 0x80940000u;
        R(8) = R(8) + 7720;
        LFS(4, R(4) - 15652);
        R(7) = 0x80370000u;
        LFS(2, R(3) + 180);
        R(5) = R(8) + R(0);
        LFS(3, R(3) + 172);
        LFS(1, R(5) + 100);
        R(4) = sp + 8;
        LFS(0, R(5) + 92);
        R(7) = R(7) + 32224;
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d - ctx->f[1].d);
        LFS(2, R(8) + 64);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[0].d);
        LFS(1, R(8) + 4);
        LFS(0, R(8) + 68);
        R(5) = 0;
        STFS(sp + 8, 3);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
        R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 60);
        STFS(sp + 16, 5);
        LFS(1, R(8) + 56);
        STFS(sp + 12, 4);
        BL(0x808CB154u, hle_fn_800F69F0);
    }
    R(3) = 15;
    R(0) = 2;
    gm_set_u32(R(31) + 924, R(3));
    gm_set_u32(R(31) + 920, R(0));
}

/* 0x808CB180: (by use) a state (the member pointer at 0x8093C300) */
static void bb_state2(GM_CTX) {
    I2_FN(0x808CB180u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 2) == 0 && (BL(0x808CB1ACu, hle_fn_800F6AB0), CMPS(R(3), 0) != 0)) {
        R(3) = 0x80980000u;
        LFS(0, R(30) + 188);
        LFS(1, R(3) + 7720);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1)) && (LFS(0, R(30) + 176), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23956);
            R(4) = 17;
            R(6) = 0;
            R(7) = 0;
            BL(0x808CB1F4u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 95;
            R(6) = 1;
            BL(0x808CB20Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        }
        R(0) = 0;
        gm_set_u8(R(30) + 292, R(0));
    }
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 1) == 0 && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24148), BL(0x808CB230u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 162) != 0)) {
        R(3) = gm_u32(R(30) + 924);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 924, R(0));
        } else {
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 86;
                R(6) = 1;
                BL(0x808CB26Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                NV_R(31, 0x80430000u);
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(31) - 23956);
                R(7) = R(30) + 220;
                R(4) = 21;
                R(6) = 0;
                BL(0x808CB288u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(3) = gm_u32(R(31) - 23956);
                R(5) = R(30) + 172;
                R(7) = R(30) + 220;
                R(4) = 22;
                R(6) = 0;
                BL(0x808CB2A0u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(3) = gm_u32(R(30) + 924);
                R(0) = 0;
                gm_set_u8(R(30) + 292, R(0));
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 924, R(0));
            }
        }
    }
}

/* 0x808CB2D0: (by use) */
static void bb_15db20(GM_CTX) {
    I2_FN(0x808CB2D0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 920, R(4));
    gm_set_u8(R(3) + 940, R(0));
    BL(0x808CB2F8u, hle_fn_2_15DE50);
    LFS(4, R(31) + 180);
    R(3) = 0x80980000u;
    LFS(5, R(31) + 176);
    R(3) = R(3) + 7720;
    LFS(3, R(31) + 172);
    STFS(sp + 8, 3);
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    R(0) = gm_u32(R(31) + 4);
    R(0) = R(0) & 0xFFu;
    R(0) = (uint32_t)((int32_t)R(0) * 44);
    R(8) = R(3) + R(0);
    LFS(2, R(8) + 92);
    LFS(1, R(8) + 96);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[2].d);
    LFS(0, R(8) + 100);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d - ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d - ctx->f[0].d);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    LFS(0, R(31) + 180);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(1, R(3) + 4);
        R(7) = 0x80370000u;
        LFS(2, R(8) + 84);
        R(3) = R(31);
        LFS(0, R(8) + 88);
        R(4) = sp + 8;
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
        R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 72);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
        R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 80);
        LFS(1, R(8) + 76);
        R(7) = R(7) + 32224;
        BL(0x808CB38Cu, hle_fn_800F69F0);
    } else {
        LFS(1, R(3) + 4);
        R(7) = 0x80370000u;
        LFS(2, R(8) + 88);
        R(3) = R(31);
        LFS(0, R(8) + 84);
        R(4) = sp + 8;
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
        R(5) = (uint32_t)(int16_t)gm_u16(R(8) + 72);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
        R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 80);
        LFS(1, R(8) + 76);
        R(7) = R(7) + 32224;
        BL(0x808CB3C4u, hle_fn_800F69F0);
    }
    R(0) = 0;
    R(3) = 0x80980000u;
    gm_set_u32(R(31) + 944, R(0));
    R(3) = R(3) + 7720;
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 38);
    gm_set_u32(R(31) + 924, R(0));
}

/* 0x808CB3F0: (by use) a state (the member pointer at 0x8093C2F4) */
static void bb_state1(GM_CTX) {
    I2_FN(0x808CB3F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808CB408u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 941);
        R(3) = R(31);
        LFS(0, R(31) + 180);
        R(0) = cntlzw(R(0));
        LFS(1, R(31) + 176);
        LFS(2, R(31) + 172);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u8(R(31) + 941, R(0));
        STFS(sp + 32, 2);
        STFS(sp + 12, 1);
        STFS(sp + 28, 0);
        BL(0x808CB440u, hle_fn_2_15DB20);
    }
    R(3) = 0x80940000u;
    LFS(1, R(31) + 236);
    LFS(0, R(3) - 15652);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        R(4) = 0x80980000u;
        R(3) = 0x10000u;
        R(4) = R(4) + 7720;
        R(5) = gm_u32(R(31) + 944);
        R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 34);
        R(0) = R(3) - 32768;
        R(3) = R(5) + R(4);
        if (CMPS(R(3), R(0)) < 0) {
            R(0) = R(3);
        }
        gm_set_u32(R(31) + 944, R(0));
        R(3) = 0x80980000u;
        LFS(0, R(31) + 188);
        LFS(1, R(3) + 7720);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1)) && (LFS(0, R(31) + 176), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23956);
            R(4) = 17;
            R(6) = 0;
            R(7) = 0;
            BL(0x808CB4C0u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 95;
            R(6) = 1;
            BL(0x808CB4D8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        }
    } else {
        R(3) = 0x80980000u;
        LFS(0, R(31) + 188);
        LFS(1, R(3) + 7720);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0)) && (LFS(0, R(31) + 176), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23956);
            R(4) = 17;
            R(6) = 0;
            R(7) = 0;
            BL(0x808CB51Cu, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 94;
            R(6) = 1;
            BL(0x808CB534u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        }
    }
    R(3) = gm_u32(R(31) + 924);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 924, R(0));
    } else {
        R(3) = R(31);
        BL(0x808CB554u, hle_fn_2_15E310);
        R(3) = 0x80980000u;
        R(3) = R(3) + 7720;
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 38);
        gm_set_u32(R(31) + 924, R(0));
    }
    R(3) = R(31);
    BL(0x808CB56Cu, hle_fn_2_15DEF0);
}

/* 0x808CB580: (by use) */
static void bb_15ddd0(GM_CTX) {
    I2_FN(0x808CB580u);
    R(4) = 21;
    R(6) = 0;
    R(0) = 3;
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    R(5) = R(30) + 172;
    gm_set_u32(R(3) + 920, R(0));
    R(7) = R(30) + 220;
    R(3) = gm_u32(R(31) - 23956);
    BL(0x808CB5BCu, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = gm_u32(R(31) - 23956);
    R(5) = R(30) + 172;
    R(7) = R(30) + 220;
    R(4) = 22;
    R(6) = 0;
    BL(0x808CB5D4u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808CB5F0: (by use) a state (the member pointer at 0x8093C30C) */
static void bb_state3(GM_CTX) {
    hle_fn_2_15DB20(ctx, base);
}

/* 0x808CB600: (by use) */
static void bb_15de50(GM_CTX) {
    GM_FN(0x808CB600u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, R(4) - 15568);
    R(4) = 0x80980000u;
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(4) + 7720;
    STFS(R(3) + 220, 0);
    R(0) = R(0) & 0xFFu;
    LFS(3, R(3) + 936);
    R(0) = (uint32_t)((int32_t)R(0) * 44);
    STFS(R(3) + 224, 0);
    LFS(2, R(3) + 932);
    STFS(R(3) + 228, 0);
    R(4) = R(4) + R(0);
    LFS(0, R(4) + 112);
    LFS(1, R(4) + 108);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(3, R(3) + 928);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d + ctx->f[1].d);
    LFS(2, R(4) + 104);
    LFS(0, R(4) + 100);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[4].d + ctx->f[0].d);
    LFS(1, R(4) + 96);
    LFS(0, R(4) + 92);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[1].d);
    STFS(sp + 24, 5);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(sp + 20, 2);
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 6);
    STFS(R(3) + 172, 0);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 6);
}

/* 0x808CB6A0: (by use) */
static void bb_15def0(GM_CTX) {
    I2_FN(0x808CB6A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 940);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x809A0000u;
        NV_R(31, 0);
        R(4) = R(4) + 1344;
        BL(0x808CB6D4u, hle_fn_2_15E050);
        if (CMPS(R(3), 0) != 0 && (R(3) = 0x80430000u, R(4) = gm_u32(R(3) - 24160), R(0) = gm_u8(R(4) + 396), CMPS(R(0), 0) != 0) && (R(3) = 0x80940000u, LFS(0, R(4) + 176), LFS(1, R(3) - 15648), LFS(2, R(30) + 176), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1)))) {
            NV_R(31, 1);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u8(R(30) + 940, R(31));
        if (!(CR_BIT(ctx, 2))) {
            BL(0x808CB720u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0x80430000u;
                LFS(2, R(30) + 176);
                R(8) = gm_u32(R(3) - 24160);
                R(3) = 0x80430000u;
                LFS(3, R(30) + 180);
                R(7) = 0x80940000u;
                LFS(1, R(8) + 176);
                R(5) = sp + 8;
                LFS(0, R(8) + 180);
                R(4) = 15;
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
                LFS(2, R(30) + 172);
                LFS(1, R(8) + 172);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
                LFS(0, R(7) - 15564);
                R(6) = 0;
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
                STFS(sp + 24, 4);
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d * ctx->f[0].d);
                R(3) = gm_u32(R(3) - 23956);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[0].d);
                STFS(sp + 28, 3);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                STFS(sp + 20, 1);
                R(7) = 0;
                STFS(sp + 8, 0);
                STFS(sp + 12, 2);
                STFS(sp + 16, 5);
                BL(0x808CB79Cu, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(0) = gm_u32(R(30) + 4);
                R(3) = 0x80430000u;
                R(4) = 0x809A0000u;
                R(3) = gm_u32(R(3) - 24148);
                R(0) = R(0) & 0xFFu;
                gm_set_u32(R(4) + 1336, R(0));
                R(4) = 40;
                R(5) = 0;
                R(6) = 0;
                R(7) = 128;
                BL(0x808CB7C8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            } else {
                R(3) = 0x80430000u;
                R(4) = 1;
                R(3) = gm_u32(R(3) - 24160);
                BL(0x808CB7DCu, hle_fn_80101230);
                R(3) = R(30);
                BL(0x808CB7E4u, hle_fn_2_15DDD0);
            }
        }
    }
}

/* 0x808CB800: (by use) */
static void bb_15e050(GM_CTX) {
    GM_FN(0x808CB800u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    LFS(4, R(5) - 15564);
    LFS(1, R(4) + 0);
    R(6) = R(6) + 7720;
    LFS(0, R(4) + 12);
    R(0) = 0;
    LFS(2, R(6) + 12);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, R(6) + 8);
    ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[2].d * ctx->f[4].d);
    LFS(1, R(4) + 0);
    ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[0].d * ctx->f[4].d);
    LFS(0, R(3) + 172);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[5].d * ctx->f[4].d);
    LFS(3, R(4) + 8);
    LFS(2, R(4) + 20);
    STFS(sp + 8, 5);
    ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[6].d - ctx->f[1].d);
    LFS(1, R(4) + 4);
    ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[0].d - ctx->f[6].d);
    LFS(0, R(4) + 16);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    STFS(sp + 20, 6);
    ctx->f[7].u = ctx->f[7].u & ~0x8000000000000000ull;
    STFS(sp + 16, 2);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[3].u = ctx->f[8].u & ~0x8000000000000000ull;
    ctx->f[5].d = frsp(ctx->f[7].d);
    STFS(sp + 12, 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[4].d);
    ctx->f[0].d = frsp(ctx->f[3].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[4].d);
    STFS(sp + 24, 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[9].d + ctx->f[0].d);
    STFS(sp + 28, 3);
    if ((cr_fcmp(ctx, 0, ctx->f[5].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(1, R(4) + 8);
        LFS(0, R(3) + 180);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
        ctx->f[0].d = frsp(ctx->f[1].d);
        ctx->f[1].d = frsp(ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[10].d + ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(0) = 1;
        }
    }
    R(3) = R(0);
}

/* 0x808CB8E0: (by use) */
static void bb_15e130(GM_CTX) {
    I2_FN(0x808CB8E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x808CB904u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = 0x80980000u;
    R(4) = R(4) + 8376;
    BL(0x808CB928u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x808CB93Cu, hle_fn_80241710);
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80940000u;
        R(0) = gm_u32(R(3) + 944);
        R(3) = R(31);
        { uint32_t ea_ = R(4) - 15576; ctx->f[1].u = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(sp + 8, 0);
        BL(0x808CB980u, hle_fn_80241AA0);
    }
}

/* 0x808CB9A0: daWmBubble_c::processCutsceneCommand (vtable 0x809820D0 + 0x60) */
static void bb_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808CB9A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CB9DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) != 0 && CMPS(R(30), 86) == 0 && (R(0) = gm_u8(R(29) + 940), CMPS(R(0), 0) != 0)) {
                R(4) = 0x80940000u;
                R(3) = gm_u32(R(29) + 948);
                LFS(1, R(4) - 15652);
                R(4) = 1;
                R(5) = (uint32_t)-1;
                BL(0x808CBA18u, hle_fn_801038F0);
                R(3) = 0x80430000u;
                R(5) = R(29) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 100;
                R(6) = 1;
                BL(0x808CBA30u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            if (CMPS(R(30), 86) == 0) {
                R(0) = gm_u8(R(29) + 940);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(29) + 948);
                    BL(0x808CBA4Cu, hle_fn_801037C0);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0x80940000u;
                        R(3) = gm_u32(R(29) + 948);
                        LFS(1, R(4) - 15652);
                        R(4) = 0;
                        R(5) = (uint32_t)-1;
                        BL(0x808CBA6Cu, hle_fn_801038F0);
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808CBA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                } else {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808CBA98u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(29) + 313, R(0));
            }
        }
    }
}

/* 0x808CBAC0: (by use) */
static void bb_15e310(GM_CTX) {
    I2_FN(0x808CBAC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2192);
    LFS(0, R(3) + 172);
    R(0) = (uint32_t)((int32_t)R(0) * 124);
    R(4) = R(3) + R(0);
    STFS(R(4) + 952, 0);
    LFS(0, R(3) + 176);
    STFS(R(4) + 956, 0);
    LFS(0, R(3) + 180);
    R(3) = 8;
    STFS(R(4) + 960, 0);
    BL(0x808CBB00u, rndInt__8dGameComFUl_800B2EE0);
    R(7) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(3) = 0x80940000u;
    R(6) = 0x80940000u;
    gm_set_u32(sp + 8, R(7));
    R(5) = 0x80980000u;
    { uint32_t ea_ = R(3) - 15552; ctx->f[3].u = ld64(base, ea_); }
    R(4) = 0x80940000u;
    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
    R(5) = R(5) + 7720;
    R(0) = gm_u32(R(31) + 2192);
    R(3) = 0x66660000u;
    LFS(1, R(31) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    LFS(0, R(6) - 15560);
    R(0) = (uint32_t)((int32_t)R(0) * 124);
    gm_set_u32(sp + 16, R(7));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    { uint32_t ea_ = R(4) - 15576; ctx->f[1].u = ld64(base, ea_); }
    R(6) = R(31) + R(0);
    R(0) = R(3) + 26215;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
    STFS(R(6) + 952, 0);
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 40);
    R(3) = gm_u32(R(31) + 2192);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    R(3) = (uint32_t)((int32_t)R(3) * 124);
    { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    R(3) = R(31) + R(3);
    STFS(R(3) + 964, 0);
    R(3) = gm_u32(R(31) + 2192);
    R(4) = R(3) + 1;
    R(0) = (uint32_t)(((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(3);
    R(0) = (uint32_t)((int32_t)R(0) * 10);
    R(0) = R(4) - R(0);
    gm_set_u32(R(31) + 2192, R(0));
}

/* 0x808CBBC0: (by use) */
static void bb_15e410(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(2, R(5) - 15592);
    R(0) = 2;
    R(5) = 0;
    LFS(0, R(4) - 15544);
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        LFS(1, R(3) + 964);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(R(3) + 964, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 964, 0);
        }
        LFS(1, R(3) + 1088);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(R(3) + 1088, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 1088, 0);
        }
        LFS(1, R(3) + 1212);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(R(3) + 1212, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 1212, 0);
        }
        LFS(1, R(3) + 1336);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(R(3) + 1336, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 1336, 0);
        }
        LFS(1, R(3) + 1460);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        STFS(R(3) + 1460, 1);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(3) + 1460, 0);
        }
        R(3) = R(3) + 620;
        R(5) = R(5) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808CBC70: the unit's static init */
static void bb_sinit(GM_CTX) {
    I2_FN(0x808CBC70u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808D0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 7672;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15656));
    R(4) = R(4) - 16576;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 116);
    NV_R(30, (R(30) + 1320));
    LFS(1, R(31) + 120);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 124);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 248, 2);
    STFS(sp + 252, 1);
    STFS(sp + 256, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CBCE0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 48);
    R(3) = 0x80370000u;
    R(4) = R(3) + 32200;
    LFS(2, R(3) + 32200);
    R(5) = 0x80430000u;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    R(0) = gm_u32(R(5) - 12412);
    R(3) = R(30) + 24;
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    gm_set_u32(R(30) + 12, R(0));
    STFS(R(30) + 24, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 2);
    STFS(R(3) + 16, 1);
    STFS(R(3) + 20, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(2, R(31) + 4);
        R(3) = R(3) + 7720;
        LFS(1, R(31) + 128);
        LFS(0, R(31) + 132);
        STFS(sp + 236, 2);
        STFS(sp + 240, 2);
        STFS(sp + 244, 1);
        STFS(R(3) + 92, 2);
        STFS(R(3) + 96, 2);
        STFS(R(3) + 100, 1);
        STFS(sp + 224, 2);
        STFS(sp + 228, 2);
        STFS(sp + 232, 0);
        STFS(R(3) + 104, 2);
        STFS(R(3) + 108, 2);
        STFS(R(3) + 112, 0);
        STFS(sp + 212, 2);
        STFS(sp + 216, 2);
        STFS(sp + 220, 1);
        STFS(R(3) + 136, 2);
        STFS(R(3) + 140, 2);
        STFS(R(3) + 144, 1);
        STFS(sp + 200, 2);
        STFS(sp + 204, 2);
        STFS(sp + 208, 0);
        STFS(R(3) + 148, 2);
        STFS(R(3) + 152, 2);
        STFS(R(3) + 156, 0);
        STFS(sp + 188, 2);
        STFS(sp + 192, 2);
        STFS(sp + 196, 1);
        STFS(R(3) + 180, 2);
        STFS(R(3) + 184, 2);
        STFS(R(3) + 188, 1);
        STFS(sp + 176, 2);
        STFS(sp + 180, 2);
        STFS(sp + 184, 0);
        STFS(R(3) + 192, 2);
        STFS(R(3) + 196, 2);
        STFS(R(3) + 200, 0);
        STFS(sp + 164, 2);
        STFS(sp + 168, 2);
        STFS(sp + 172, 1);
        STFS(R(3) + 224, 2);
        STFS(R(3) + 228, 2);
        STFS(R(3) + 232, 1);
        STFS(sp + 152, 2);
        STFS(sp + 156, 2);
        STFS(sp + 160, 0);
        STFS(R(3) + 236, 2);
        STFS(R(3) + 240, 2);
        STFS(R(3) + 244, 0);
        STFS(sp + 140, 2);
        STFS(sp + 144, 2);
        STFS(sp + 148, 1);
        STFS(R(3) + 268, 2);
        STFS(R(3) + 272, 2);
        STFS(R(3) + 276, 1);
        STFS(sp + 128, 2);
        STFS(sp + 132, 2);
        STFS(sp + 136, 0);
        STFS(R(3) + 280, 2);
        STFS(R(3) + 284, 2);
        STFS(R(3) + 288, 0);
        STFS(sp + 116, 2);
        STFS(sp + 120, 2);
        STFS(sp + 124, 1);
        STFS(R(3) + 312, 2);
        STFS(R(3) + 316, 2);
        STFS(R(3) + 320, 1);
        STFS(sp + 104, 2);
        STFS(sp + 108, 2);
        STFS(sp + 112, 0);
        STFS(R(3) + 324, 2);
        STFS(R(3) + 328, 2);
        STFS(R(3) + 332, 0);
        STFS(sp + 92, 2);
        STFS(sp + 96, 2);
        STFS(sp + 100, 1);
        STFS(R(3) + 356, 2);
        STFS(R(3) + 360, 2);
        STFS(R(3) + 364, 1);
        STFS(sp + 80, 2);
        STFS(sp + 84, 2);
        STFS(sp + 88, 0);
        R(0) = 1;
        STFS(R(3) + 368, 2);
        STFS(R(3) + 372, 2);
        STFS(R(3) + 376, 0);
        STFS(sp + 68, 2);
        STFS(sp + 72, 2);
        STFS(sp + 76, 1);
        STFS(R(3) + 400, 2);
        STFS(R(3) + 404, 2);
        STFS(R(3) + 408, 1);
        STFS(sp + 56, 2);
        STFS(sp + 60, 2);
        STFS(sp + 64, 0);
        STFS(R(3) + 412, 2);
        STFS(R(3) + 416, 2);
        STFS(R(3) + 420, 0);
        STFS(sp + 44, 2);
        STFS(sp + 48, 2);
        STFS(sp + 52, 1);
        STFS(R(3) + 444, 2);
        STFS(R(3) + 448, 2);
        STFS(R(3) + 452, 1);
        STFS(sp + 32, 2);
        STFS(sp + 36, 2);
        STFS(sp + 40, 0);
        STFS(R(3) + 456, 2);
        STFS(R(3) + 460, 2);
        STFS(R(3) + 464, 0);
        STFS(sp + 20, 2);
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(R(3) + 488, 2);
        STFS(R(3) + 492, 2);
        STFS(R(3) + 496, 1);
        STFS(sp + 8, 2);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        STFS(R(3) + 500, 2);
        STFS(R(3) + 504, 2);
        STFS(R(3) + 508, 0);
        gm_set_u8(R(30) + 48, R(0));
    }
}

/* 0x808CBF40: the unit's static destroy */
static void bb_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 7672;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CBF60: daWmCannon_c build (profile WM_CANNON, 643): new daWmCannon_c */
static void cn_build(GM_CTX) {
    I2_FN(0x808CBF60u);
    R(3) = 436;
    BL(0x808CBF74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CBF80u, hle_fn_2_15E7E0);
    }
}

/* 0x808CBF90: daWmCannon_c::daWmCannon_c() */
static void cn_ctor(GM_CTX) {
    I2_FN(0x808CBF90u);
    NV_R(31, R(3));
    BL(0x808CBFA8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 8680;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808CBFC4u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 420;
    BL(0x808CBFCCu, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808CBFF0: daWmCannon_c::dtor (vtable 0x809821E8 + 0x48) */
static void cn_dtor(GM_CTX) {
    I2_FN(0x808CBFF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 420;
        BL(0x808CC020u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808CC02Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CC044u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CC050u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CC05Cu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CC06Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CC090: daWmCannon_c::create (vtable 0x809821E8 + 0x8) */
static void cn_create(GM_CTX) {
    I2_FN(0x808CC090u);
    NV_R(31, R(3));
    BL(0x808CC0A8u, hle_fn_2_15E9F0);
    R(3) = R(31);
    BL(0x808CC0B0u, hle_fn_2_15EA20);
    R(3) = R(31);
    BL(0x808CC0B8u, hle_fn_2_15EAD0);
    R(3) = 1;
}

/* 0x808CC0D0: daWmCannon_c::execute (vtable 0x809821E8 + 0x20) */
static void cn_execute(GM_CTX) {
    I2_FN(0x808CC0D0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CC0F8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC114u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 420);
    R(3) = R(30) + 420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808CC13Cu, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808CC144u, hle_fn_2_15EAD0);
    R(3) = 1;
}

/* 0x808CC160: daWmCannon_c::draw (vtable 0x809821E8 + 0x2C) */
static void cn_draw(GM_CTX) {
    I2_FN(0x808CC160u);
    { uint32_t ea_ = R(3) + 420; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC17Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CC190: daWmCannon_c::doDelete (vtable 0x809821E8 + 0x14) */
static void cn_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CC1A0: (by use) */
static void cn_15e9f0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 180);
    LFS(0, R(4) - 15516);
    STFS(R(3) + 296, 3);
    STFS(R(3) + 300, 2);
    STFS(R(3) + 304, 1);
    STFS(R(3) + 308, 0);
}

/* 0x808CC1D0: (by use) */
static void cn_15ea20(GM_CTX) {
    I2_FN(0x808CC1D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808CC204u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 8648;
    R(4) = R(31) + 8664;
    R(3) = R(3) + 4;
    BL(0x808CC224u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 8664;
    BL(0x808CC234u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 420;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CC254u, hle_fn_8016A3A0);
    R(3) = R(30) + 420;
    BL(0x808CC25Cu, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808CC264u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808CC280: (by use) */
static void cn_15ead0(GM_CTX) {
    I2_FN(0x808CC280u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808CC2CCu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CC2F8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808CC304u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808CC310u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808CC31Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CC330: daWmCannon_c::processCutsceneCommand (vtable 0x809821E8 + 0x60) */
static void cn_processCutsceneCommand(GM_CTX) {
    if (CMPS(R(4), -1) != 0) {
        if (CMPS(R(4), 27) != 0) {
            if (CMPS(R(4), 28) != 0) {
                if (CMPS(R(4), 29) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 313, R(0));
                } else {
                    R(0) = 1;
                    gm_set_u8(R(3) + 313, R(0));
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(3) + 313, R(0));
            }
        } else {
            R(0) = 1;
            gm_set_u8(R(3) + 313, R(0));
        }
    }
}

/* 0x808CC390: the unit's static init */
static void cn_sinit(GM_CTX) {
    I2_FN(0x808CC390u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15520;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 8);
    R(6) = R(6) + 8600;
    LFS(1, R(5) + 12);
    LFS(0, R(5) + 16);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 15328;
    R(5) = R(5) + 1376;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CC3F4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1388, R(0));
}

/* 0x808CC420: the unit's static destroy */
static void cn_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 8600;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CC440: daWmCastle_c build (profile WM_CASTLE, 626): new daWmCastle_c */
static void cs_build(GM_CTX) {
    I2_FN(0x808CC440u);
    R(3) = 696;
    BL(0x808CC454u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CC460u, hle_fn_2_15ECC0);
    }
}

/* 0x808CC470: daWmCastle_c::daWmCastle_c() */
static void cs_ctor(GM_CTX) {
    I2_FN(0x808CC470u);
    NV_R(30, R(3));
    BL(0x808CC48Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 9016;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808CC4A8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 424, R(31));
    R(3) = R(30) + 428;
    BL(0x808CC4B8u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 440;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 4;
    BL(0x808CC4D8u, __construct_array_802DC9A0);
    gm_set_u32(R(30) + 692, R(31));
    R(3) = R(30);
}

/* 0x808CC500: daWmCastle_c::dtor (vtable 0x80982338 + 0x48) */
static void cs_dtor(GM_CTX) {
    I2_FN(0x808CC500u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 4;
        R(3) = R(3) + 440;
        BL(0x808CC53Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808CC548u, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808CC554u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CC56Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CC578u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CC584u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CC594u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CC5B0: daWmCastle_c::create (vtable 0x80982338 + 0x8) */
static void cs_create(GM_CTX) {
    I2_FN(0x808CC5B0u);
    NV_R(31, R(3));
    BL(0x808CC5C8u, hle_fn_2_15EF60);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15496);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808CC5F4u, hle_fn_2_15F0A0);
    R(3) = R(31);
    BL(0x808CC5FCu, hle_fn_2_15F150);
    R(3) = 1;
}

/* 0x808CC620: daWmCastle_c::execute (vtable 0x80982338 + 0x20) */
static void cs_execute(GM_CTX) {
    I2_FN(0x808CC620u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CC648u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC664u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 668);
    R(4) = 0x80940000u;
    R(4) = R(4) - 15492;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808CC680u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808CC698u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC6ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808CC6B4u, hle_fn_2_15F0A0);
    R(3) = 1;
}

/* 0x808CC6D0: daWmCastle_c::draw (vtable 0x80982338 + 0x2C) */
static void cs_draw(GM_CTX) {
    I2_FN(0x808CC6D0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CC6ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CC700: daWmCastle_c::doDelete (vtable 0x80982338 + 0x14) */
static void cs_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CC710: (by use) */
static void cs_15ef60(GM_CTX) {
    I2_FN(0x808CC710u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(31, (R(31) + 8800));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808CC74Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 176;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 192;
    R(3) = R(3) + 4;
    BL(0x808CC764u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 424, R(3));
    R(3) = R(24) + 424;
    R(4) = R(31) + 192;
    BL(0x808CC774u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(24) + 428;
    R(4) = sp + 8;
    R(5) = R(24) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CC798u, hle_fn_8016A3A0);
    NV_R(27, 0x80940000u);
    NV_R(29, (R(31) + 160));
    NV_R(26, R(24));
    NV_R(28, (R(24) + 440));
    NV_R(27, (R(27) - 15480));
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(24) + 424;
        BL(0x808CC7C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(30));
        R(6) = R(24) + 396;
        R(7) = 0;
        BL(0x808CC7E0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 492, R(0));
        LFS(1, R(31) - 15464);
        BL(0x808CC7F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 15464);
        R(3) = R(28);
        BL(0x808CC800u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(25, (R(25) + 1));
        NV_R(28, (R(28) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(27, (R(27) + 4));
        NV_R(26, (R(26) + 56));
        NV_R(29, (R(29) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(24) + 428;
    BL(0x808CC824u, hle_fn_800F2A20);
    R(3) = R(24) + 396;
    BL(0x808CC82Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808CC850: (by use) */
static void cs_15f0a0(GM_CTX) {
    I2_FN(0x808CC850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808CC89Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CC8C8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808CC8D4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808CC8E0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808CC8ECu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CC900: (by use) */
static void cs_15f150(GM_CTX) {
    I2_FN(0x808CC900u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = (uint32_t)-1;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15496));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 688, R(6));
    NV_R(29, gm_u32(R(5) - 24148));
    NV_R(28, gm_u32(R(4) - 24160));
    gm_set_u32(R(3) + 664, R(0));
    gm_set_u8(R(3) + 672, R(6));
    BL(0x808CC950u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808CC960u, hle_fn_800FD820);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x2u) > 0) {
            if (CMPS(R(3), 6) != 0) {
                if (CMPS(R(3), 5) != 0 && CMPS(R(3), 7) != 0) {
                    if (CMPS(R(3), 0) == 0 || CMPS(R(3), 8) == 0) {
                        R(3) = R(30);
                        BL(0x808CCA8Cu, hle_fn_800FD880);
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = 1;
                            gm_set_u8(R(30) + 672, R(0));
                            R(3) = R(30) + 428;
                            R(4) = R(30) + 440;
                            R(12) = gm_u32(R(30) + 428);
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808CCAB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            LFS(1, R(30) + 480);
                            R(3) = R(30) + 440;
                            LFS(0, R(31) + 36);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                            BL(0x808CCAC8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(3) = R(30);
                            BL(0x808CCAD0u, hle_fn_2_15F860);
                        }
                    }
                } else {
                    R(12) = gm_u32(R(30) + 428);
                    R(3) = R(30) + 428;
                    R(4) = R(30) + 440;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808CCA64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(1, R(31) + 32);
                    R(3) = R(30) + 440;
                    BL(0x808CCA70u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 9;
                    gm_set_u32(R(30) + 664, R(0));
                    R(3) = R(30);
                    BL(0x808CCA80u, hle_fn_2_15F860);
                }
            } else {
                R(3) = R(30);
                BL(0x808CC9A0u, hle_fn_800FD880);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = 11;
                    gm_set_u32(R(30) + 664, R(0));
                } else {
                    R(0) = 10;
                    gm_set_u32(R(30) + 664, R(0));
                }
                R(3) = R(30);
                BL(0x808CC9C4u, hle_fn_2_15F860);
            }
        } else {
            R(12) = gm_u32(R(30) + 428);
            R(3) = R(30) + 428;
            R(4) = R(30) + 440;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808CC9E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(31) + 32);
            R(3) = R(30) + 440;
            BL(0x808CC9ECu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(3) = R(30);
            BL(0x808CC9F4u, hle_fn_800FD920);
            if (CMPS(R(3), 0) != 0) {
                BL(0x808CCA00u, hle_fn_800FC0A0);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x808CCA0Cu, hle_fn_800FBFB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 28;
                        gm_set_u32(R(30) + 664, R(0));
                    } else {
                        R(0) = 9;
                        gm_set_u32(R(30) + 664, R(0));
                    }
                } else {
                    R(0) = 27;
                    gm_set_u32(R(30) + 664, R(0));
                }
            } else {
                R(0) = 9;
                gm_set_u32(R(30) + 664, R(0));
            }
            R(3) = R(30);
            BL(0x808CCA48u, hle_fn_2_15F860);
        }
    } else {
        R(3) = R(30);
        BL(0x808CCADCu, hle_fn_800FD820);
        if (CMPS(R(3), 1) == 0) {
            R(0) = 10;
            gm_set_u32(R(30) + 664, R(0));
        }
    }
    R(4) = gm_u32(R(30) + 664);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(29);
        R(5) = R(30);
        R(6) = R(28);
        R(7) = 200;
        BL(0x808CCB0Cu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
    BL(0x808CCB10u, hle_fn_800FC370);
    if (CMPS(R(3), 0) == 0 && (BL(0x808CCB1Cu, hle_fn_800FBFB0), CMPS(R(3), 0) != 0)) {
        R(3) = gm_u32(R(30) + 664);
        R(0) = R(3) - 27;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(4) = R(30);
            R(6) = sp + 20;
            R(3) = 644;
            R(5) = 2;
            R(7) = 0;
            BL(0x808CCB4Cu, hle_fn_800F2A00);
            R(0) = gm_u32(R(30) + 664);
            if (CMPS(R(0), 28) == 0) {
                LFS(1, R(30) + 180);
                R(4) = R(30);
                LFS(0, R(31) + 40);
                R(6) = sp + 8;
                LFS(2, R(30) + 176);
                R(3) = 675;
                LFS(3, R(30) + 172);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                STFS(sp + 8, 3);
                R(5) = 0;
                R(7) = 0;
                STFS(sp + 12, 2);
                STFS(sp + 16, 0);
                BL(0x808CCB90u, hle_fn_800F2A00);
            }
        }
        R(3) = R(30);
        BL(0x808CCB98u, hle_fn_800FD8A0);
        if (CMPS(R(3), 0) == 0) {
            R(5) = 0x80370000u;
            R(4) = R(30);
            R(3) = R(5) + 32200;
            LFS(2, R(5) + 32200);
            LFS(1, R(3) + 4);
            R(6) = sp + 20;
            LFS(0, R(3) + 8);
            R(3) = 644;
            STFS(sp + 20, 2);
            R(5) = 1;
            R(7) = 0;
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x808CCBD8u, hle_fn_800F2A00);
        }
    }
    R(3) = R(30);
    BL(0x808CCBE0u, hle_fn_2_15F450);
}

/* 0x808CCC00: (by use) */
static void cs_15f450(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 668, R(0));
}

/* 0x808CCC10: (by use) a state (the member pointer at 0x8093C37C) */
static void cs_state0(GM_CTX) {
}

/* 0x808CCC20: daWmCastle_c::processCutsceneCommand (vtable 0x80982338 + 0x60) */
static void cs_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808CCC20u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 15496));
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808CCC5Cu, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, R(0));
        } else {
            if (CMPS(R(29), 0) != 0) {
                if (CMPS(R(28), 95) != 0) {
                    if (CMPS(R(28), 17) != 0) {
                        if (CMPS(R(28), 19) != 0) {
                            if (CMPS(R(28), 20) != 0) {
                                if (CMPS(R(28), 18) == 0) {
                                    R(3) = R(31) + 428;
                                    R(4) = 0;
                                    BL(0x808CCE58u, hle_fn_80168520);
                                    R(12) = gm_u32(R(31) + 428);
                                    R(3) = R(31) + 428;
                                    R(4) = R(31) + 552;
                                    R(12) = gm_u32(R(12) + 24);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808CCE70u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    LFS(1, R(30) + 32);
                                    R(3) = R(31) + 552;
                                    BL(0x808CCE7Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                    LFS(1, R(30) + 36);
                                    R(3) = R(31) + 552;
                                    BL(0x808CCE88u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                    R(3) = 0x80430000u;
                                    R(5) = R(31) + 172;
                                    R(3) = gm_u32(R(3) - 23940);
                                    R(4) = 33;
                                    R(6) = 1;
                                    BL(0x808CCEA0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                }
                            } else {
                                R(3) = R(31) + 428;
                                R(4) = 0;
                                BL(0x808CCE00u, hle_fn_80168520);
                                R(12) = gm_u32(R(31) + 428);
                                R(3) = R(31) + 428;
                                R(4) = R(31) + 496;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808CCE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(1, R(30) + 32);
                                R(3) = R(31) + 496;
                                BL(0x808CCE24u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                LFS(1, R(30) + 36);
                                R(3) = R(31) + 496;
                                BL(0x808CCE30u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(31) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 34;
                                R(6) = 1;
                                BL(0x808CCE48u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        } else {
                            R(0) = gm_u8(R(31) + 672);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(31) + 428;
                                R(4) = 0;
                                BL(0x808CCDA8u, hle_fn_80168520);
                                R(12) = gm_u32(R(31) + 428);
                                R(3) = R(31) + 428;
                                R(4) = R(31) + 440;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808CCDC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(1, R(30) + 32);
                                R(3) = R(31) + 440;
                                BL(0x808CCDCCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                LFS(1, R(30) + 44);
                                R(3) = R(31) + 440;
                                BL(0x808CCDD8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(31) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 32;
                                R(6) = 1;
                                BL(0x808CCDF0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        }
                    } else {
                        R(3) = 644;
                        R(4) = 0;
                        BL(0x808CCD70u, hle_search__7fBase_cF6ActorsP7fBase_c);
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = 60;
                            gm_set_u32(R(31) + 692, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u32(R(31) + 692, R(0));
                        }
                    }
                } else {
                    R(3) = R(31);
                    BL(0x808CCCACu, hle_fn_800FD800);
                    if (CMPS(R(3), 4) == 0) {
                        R(3) = R(31);
                        BL(0x808CCCBCu, hle_fn_800FD820);
                        if (CMPS(R(3), 4) != 0 && (R(3) = R(31), BL(0x808CCCCCu, hle_fn_800FD820), CMPS(R(3), 7) != 0)) {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808CCD48u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(31) + 672, R(0));
                            R(3) = R(31) + 428;
                            R(4) = 0;
                            BL(0x808CCCE8u, hle_fn_80168520);
                            R(12) = gm_u32(R(31) + 428);
                            R(3) = R(31) + 428;
                            R(4) = R(31) + 496;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808CCD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            LFS(1, R(30) + 32);
                            R(3) = R(31) + 496;
                            BL(0x808CCD0Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            LFS(1, R(30) + 36);
                            R(3) = R(31) + 496;
                            BL(0x808CCD18u, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(31) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 34;
                            R(6) = 1;
                            BL(0x808CCD30u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    } else {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808CCD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            if (CMPS(R(28), 17) != 0) {
                if (CMPS(R(28), 19) != 0) {
                    if (CMPS(R(28), 20) != 0) {
                        if (CMPS(R(28), 18) != 0) {
                            R(0) = 1;
                            gm_set_u8(R(31) + 313, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(31) + 672, R(0));
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    } else {
                        R(3) = R(31) + 496;
                        BL(0x808CCFB4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0;
                            R(0) = 1;
                            gm_set_u8(R(31) + 672, R(3));
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    }
                } else {
                    R(3) = R(31) + 440;
                    BL(0x808CCF88u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0 || (R(0) = gm_u8(R(31) + 672), CMPS(R(0), 0) != 0)) {
                        R(0) = 1;
                        gm_set_u8(R(31) + 672, R(0));
                        gm_set_u8(R(31) + 313, R(0));
                    }
                }
            } else {
                R(3) = gm_u32(R(31) + 692);
                if (CMPS(R(3), 1) == 0) {
                    R(0) = gm_u8(R(31) + 672);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(31) + 428;
                        R(4) = 0;
                        BL(0x808CCEE8u, hle_fn_80168520);
                        R(12) = gm_u32(R(31) + 428);
                        R(3) = R(31) + 428;
                        R(4) = R(31) + 440;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808CCF00u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        LFS(1, R(30) + 32);
                        R(3) = R(31) + 440;
                        BL(0x808CCF0Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                        LFS(1, R(30) + 44);
                        R(3) = R(31) + 440;
                        BL(0x808CCF18u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = 0x80430000u;
                        R(5) = R(31) + 172;
                        R(3) = gm_u32(R(3) - 23940);
                        R(4) = 32;
                        R(6) = 1;
                        BL(0x808CCF30u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    }
                    R(3) = gm_u32(R(31) + 692);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(31) + 692, R(0));
                } else {
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(31) + 692, R(0));
                    } else {
                        R(3) = R(31) + 440;
                        BL(0x808CCF5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0 || (R(0) = gm_u8(R(31) + 672), CMPS(R(0), 0) != 0)) {
                            R(0) = 1;
                            gm_set_u8(R(31) + 672, R(0));
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    }
                }
            }
        }
    }
}

/* 0x808CD010: (by use) */
static void cs_15f860(GM_CTX) {
    I2_FN(0x808CD010u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 688);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 688, R(0));
        R(4) = R(3) + 676;
        BL(0x808CD040u, hle_fn_2_15FA10);
        R(5) = gm_u32(R(31) + 4);
        R(4) = R(31);
        R(6) = R(31) + 676;
        R(3) = 669;
        R(7) = 0;
        BL(0x808CD058u, hle_fn_800F2A00);
    }
}

/* 0x808CD070: (by use) */
static void cs_15f8c0(GM_CTX) {
    I2_FN(0x808CD070u);
    ctx->f[30].u = ctx->f[1].u;
    R(3) = 626;
    ctx->f[31].u = ctx->f[2].u;
    R(4) = 0;
    BL(0x808CD098u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[1].u = ctx->f[30].u;
        ctx->f[2].u = ctx->f[31].u;
        BL(0x808CD0ACu, hle_fn_2_15F920);
    }
}

/* 0x808CD0D0: (by use) */
static void cs_15f920(GM_CTX) {
    I2_FN(0x808CD0D0u);
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(3) = R(3) + 608;
    BL(0x808CD104u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0 || (R(3) = R(31) + 608, BL(0x808CD114u, hle_getUpdateRate__Q23m3d6banm_cFv), R(3) = 0x80940000u, LFS(0, R(3) - 15464), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 2)))) {
        R(3) = R(31) + 428;
        R(4) = 0;
        BL(0x808CD130u, hle_fn_80168520);
        R(12) = gm_u32(R(31) + 428);
        R(3) = R(31) + 428;
        R(4) = R(31) + 608;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CD148u; ppc_call_indirect(ctx, base, ctx->ctr); }
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(31) + 608;
        BL(0x808CD154u, hle_setUpdateRate__Q23m3d6banm_cFf);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(31) + 608;
        BL(0x808CD160u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 74;
        R(6) = 1;
        BL(0x808CD178u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(3) = 0x80430000u;
        R(6) = 0x80980000u;
        R(3) = gm_u32(R(3) - 23956);
        R(5) = R(31) + 428;
        R(6) = R(6) + 8992;
        R(4) = 41;
        R(7) = 0;
        R(8) = 0;
        BL(0x808CD19Cu, hle_fn_80103310);
    }
}

/* 0x808CD1C0: (by use) */
static void cs_15fa10(GM_CTX) {
    I2_FN(0x808CD1C0u);
    gptr sp = gm_frame_sp;
    R(6) = R(3);
    R(5) = 0x80980000u;
    R(3) = sp + 8;
    R(5) = R(5) + 9004;
    NV_R(31, R(4));
    R(4) = R(6) + 428;
    BL(0x808CD1ECu, hle_fn_800FC4F0);
    LFS(0, sp + 8);
    R(3) = 1;
    STFS(R(31) + 0, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 4, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 8, 0);
}

/* 0x808CD220: (by use) */
static void cs_15fa70(GM_CTX) {
    R(5) = 0x80980000u;
    LFS(4, R(4) + 180);
    R(5) = R(5) + 8864;
    LFS(3, R(4) + 176);
    LFS(0, R(5) + 16);
    LFS(2, R(5) + 12);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[0].d);
    LFS(1, R(4) + 172);
    LFS(0, R(5) + 8);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 8, 4);
}

/* 0x808CD260: the unit's static init */
static void cs_sinit(GM_CTX) {
    I2_FN(0x808CD260u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808D0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 8816;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15496));
    R(4) = R(4) - 11456;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 48);
    NV_R(30, (R(30) + 1392));
    LFS(1, R(31) + 52);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 56);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CD2D0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(2, R(31) + 32);
        R(3) = R(3) + 8864;
        LFS(1, R(31) + 40);
        LFS(0, R(31) + 60);
        R(0) = 1;
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(3) + 8, 2);
        STFS(R(3) + 12, 1);
        STFS(R(3) + 16, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808CD340: the unit's static destroy */
static void cs_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 8816;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CD360: daWmCloud_c build (profile WM_CLOUD, 673): new daWmCloud_c */
static void cl_build(GM_CTX) {
    I2_FN(0x808CD360u);
    R(3) = 604;
    BL(0x808CD374u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CD380u, hle_fn_2_15FBE0);
    }
}

/* 0x808CD390: daWmCloud_c::daWmCloud_c() */
static void cl_ctor(GM_CTX) {
    I2_FN(0x808CD390u);
    NV_R(31, R(3));
    BL(0x808CD3A8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 9608;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 396;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808CD3C4u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 424, R(0));
    R(3) = R(31) + 428;
    BL(0x808CD3D4u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 440;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808CD3F4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808CD410: daWmCloud_c::dtor (vtable 0x80982588 + 0x48) */
static void cl_dtor(GM_CTX) {
    I2_FN(0x808CD410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 600);
        R(4) = 0x80980000u;
        R(4) = R(4) + 9608;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808CD468u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 440;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 1;
        BL(0x808CD480u, __destroy_arr_802DCA98);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808CD48Cu, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808CD498u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CD4B0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CD4BCu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CD4C8u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CD4D8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CD500: daWmCloud_c::create (vtable 0x80982588 + 0x8) */
static void cl_create(GM_CTX) {
    I2_FN(0x808CD500u);
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x808CD51Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(0) = 0;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, R(0));
        gm_set_u8(R(3) + 13, R(0));
        gm_set_u8(R(3) + 14, R(0));
        gm_set_u32(R(3) + 24, R(0));
    }
    R(5) = 0x80940000u;
    gm_set_u32(R(31) + 600, R(3));
    R(5) = R(5) - 15424;
    R(4) = 7;
    R(0) = R(5) + 84;
    gm_set_u32(R(3) + 24, R(0));
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    R(3) = R(31);
    BL(0x808CD578u, hle_fn_2_15FF50);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15336);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808CD5A4u, hle_fn_2_160080);
    R(3) = R(31);
    BL(0x808CD5ACu, hle_fn_2_160220);
    R(3) = R(31);
    BL(0x808CD5B4u, hle_fn_2_160130);
    R(3) = 1;
}

/* 0x808CD5D0: daWmCloud_c::execute (vtable 0x80982588 + 0x20) */
static void cl_execute(GM_CTX) {
    I2_FN(0x808CD5D0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 600);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CD5FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 600);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(30) + 480);
        BL(0x808CD614u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(30) + 440;
        BL(0x808CD61Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(3) = R(31);
    BL(0x808CD62Cu, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808CD63Cu, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CD658u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 500);
        R(4) = 0x80940000u;
        R(4) = R(4) - 15332;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808CD678u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(3) = R(30);
    BL(0x808CD684u, hle_fn_2_1602B0);
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CD698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808CD6A0u, hle_fn_2_160080);
    R(3) = 1;
}

/* 0x808CD6C0: daWmCloud_c::draw (vtable 0x80982588 + 0x2C) */
static void cl_draw(GM_CTX) {
    I2_FN(0x808CD6C0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CD6DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CD6F0: daWmCloud_c::doDelete (vtable 0x80982588 + 0x14) */
static void cl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CD700: (by use) */
static void cl_15ff50(GM_CTX) {
    I2_FN(0x808CD700u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(27, R(3));
    NV_R(31, (R(31) + 9280));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808CD73Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 288;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 304;
    R(3) = R(3) + 4;
    BL(0x808CD754u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 424, R(3));
    R(3) = R(27) + 424;
    R(4) = R(31) + 312;
    BL(0x808CD764u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 428;
    R(4) = sp + 8;
    R(5) = R(27) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CD788u, hle_fn_8016A3A0);
    NV_R(28, 0x80940000u);
    R(4) = gm_u32(R(31) + 280);
    NV_R(29, (R(27) + 440));
    R(3) = R(27) + 424;
    NV_R(28, (R(28) - 15320));
    NV_R(31, 0x80940000u);
    BL(0x808CD7A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(30));
    R(6) = R(27) + 396;
    R(7) = 0;
    BL(0x808CD7C4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(29);
    gm_set_u8(R(27) + 492, R(0));
    LFS(1, R(31) - 15316);
    BL(0x808CD7D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 15316);
    R(3) = R(29);
    BL(0x808CD7E4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(27) + 428);
    R(3) = R(27) + 428;
    R(4) = R(29);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CD7FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 428;
    BL(0x808CD804u, fn_800F2A10);
    R(3) = R(27) + 396;
    BL(0x808CD80Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 48;
}

/* 0x808CD830: (by use) */
static void cl_160080(GM_CTX) {
    I2_FN(0x808CD830u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808CD87Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CD8A8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808CD8B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808CD8C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808CD8CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CD8E0: (by use) */
static void cl_160130(GM_CTX) {
    I2_FN(0x808CD8E0u);
    R(4) = 0x80940000u;
    R(5) = 0x80370000u;
    LFS(1, R(4) - 15312);
    NV_R(31, R(3));
    LFS(0, R(5) + 32200);
    R(5) = R(5) + 32200;
    STFS(R(3) + 172, 0);
    LFS(0, R(5) + 4);
    STFS(R(3) + 176, 0);
    LFS(0, R(5) + 8);
    STFS(R(3) + 180, 0);
    R(3) = R(3) + 440;
    BL(0x808CD924u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 440;
    LFS(1, R(4) - 15316);
    BL(0x808CD934u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31) + 428;
    R(4) = 0;
    R(5) = 0;
    BL(0x808CD944u, hle_fn_8016A2A0);
    R(3) = R(31);
    BL(0x808CD94Cu, hle_fn_2_1601B0);
}

/* 0x808CD960: (by use) */
static void cl_1601b0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 500, R(0));
}

/* 0x808CD970: (by use) a state (the member pointer at 0x8093C41C) */
static void cl_state0(GM_CTX) {
}

/* 0x808CD980: daWmCloud_c::processCutsceneCommand (vtable 0x80982588 + 0x60) */
static void cl_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808CD980u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && (BL(0x808CD9A0u, hle_fn_800F60E0), CMPS(R(3), 0) == 0)) {
        R(0) = 1;
        gm_set_u8(R(31) + 313, R(0));
    }
}

/* 0x808CD9D0: (by use) */
static void cl_160220(GM_CTX) {
    I2_FN(0x808CD9D0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(30, 0x80980000u);
    NV_R(29, R(27));
    NV_R(28, 0);
    NV_R(30, (R(30) + 9456));
    NV_R(31, (uint32_t)-1);
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(29) + 504, R(31));
        } else {
            R(3) = R(27) + 428;
            BL(0x808CDA18u, hle_fn_80168400);
            gm_set_u32(sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = gm_u32(R(30) + 0);
            BL(0x808CDA28u, hle_fn_80164F00);
            gm_set_u32(R(29) + 504, R(3));
        }
        NV_R(28, (R(28) + 1));
        NV_R(29, (R(29) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(28), 20);
        NV_R(30, (R(30) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x808CDA60: (by use) */
static void cl_1602b0(GM_CTX) {
    I2_FN(0x808CDA60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(26, R(3));
    NV_R(29, 0x80940000u);
    NV_R(28, gm_u32(R(4) - 23932));
    NV_R(30, R(26));
    NV_R(27, 0);
    NV_R(29, (R(29) - 15424));
    for (;;) {
        R(5) = gm_u32(R(30) + 504);
        if (CMPS(R(5), 0) >= 0) {
            R(3) = sp + 12;
            R(4) = R(26) + 428;
            BL(0x808CDAA8u, hle_getModelNodePos__6dWmLibFPCQ23m3d6bmdl_ci);
            LFS(2, sp + 12);
            R(3) = R(26) + 428;
            LFS(1, sp + 16);
            LFS(0, sp + 20);
            LFS(3, R(29) + 4);
            STFS(sp + 24, 2);
            STFS(sp + 28, 1);
            STFS(sp + 32, 0);
            STFS(R(26) + 584, 2);
            STFS(R(26) + 588, 1);
            STFS(R(26) + 592, 0);
            STFS(R(26) + 596, 3);
            BL(0x808CDADCu, hle_fn_80168400);
            gm_set_u32(sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = gm_u32(R(30) + 504);
            BL(0x808CDAECu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            NV_R(31, R(3));
            R(3) = R(28) + 1272;
            R(4) = R(26) + 584;
            BL(0x808CDAFCu, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c);
            if (CMPS(R(3), 0) == 0) {
                if (CMPS(R(31), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + 20);
                    R(0) = R(0) & 0xFFFFFEFFu;
                    gm_set_u32(R(31) + 20, R(0));
                }
            } else {
                if (CMPS(R(31), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + 20);
                    R(0) = R(0) | 0x100u;
                    gm_set_u32(R(31) + 20, R(0));
                }
            }
            NV_R(27, (R(27) + 1));
            NV_R(29, (R(29) + 4));
            cr_cmp_s(ctx, 0, (int32_t)R(27), 20);
            NV_R(30, (R(30) + 4));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x808CDB70: the unit's static init */
static void cl_sinit(GM_CTX) {
    I2_FN(0x808CDB70u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15432;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 124);
    R(6) = R(6) + 9296;
    LFS(1, R(5) + 128);
    LFS(0, R(5) + 132);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 9216;
    R(5) = R(5) + 1416;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CDBD4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1428, R(0));
}

/* 0x808CDC00: the unit's static destroy */
static void cl_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 9296;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CDC20: daWmCourse_c build (profile WM_COURSE, 638): new daWmCourse_c */
static void co_build(GM_CTX) {
    I2_FN(0x808CDC20u);
    R(3) = 596;
    BL(0x808CDC34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CDC40u, hle_fn_2_1604A0);
    }
}

/* 0x808CDC50: daWmCourse_c::daWmCourse_c() */
static void co_ctor(GM_CTX) {
    I2_FN(0x808CDC50u);
    NV_R(30, R(3));
    BL(0x808CDC6Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 10032;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 392;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808CDC88u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 420, R(31));
    R(3) = R(30) + 424;
    BL(0x808CDC98u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x80160000u;
    R(3) = R(30) + 436;
    R(6) = 44;
    R(4) = R(4) + 1808;
    R(5) = R(5) + 24176;
    R(7) = 3;
    BL(0x808CDCB8u, __construct_array_802DC9A0);
    gm_set_u32(R(30) + 580, R(31));
    R(3) = R(30);
}

/* 0x808CDCE0: daWmCourse_c::dtor (vtable 0x80982730 + 0x48) */
static void co_dtor(GM_CTX) {
    I2_FN(0x808CDCE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x80160000u;
        R(5) = 44;
        R(4) = R(4) + 24176;
        R(6) = 3;
        R(3) = R(3) + 436;
        BL(0x808CDD1Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808CDD28u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808CDD34u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CDD4Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CDD58u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CDD64u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CDD74u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CDD90: daWmCourse_c::create (vtable 0x80982730 + 0x8) */
static void co_create(GM_CTX) {
    I2_FN(0x808CDD90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808CDDB0u, hle_fn_2_160A70);
    R(3) = R(30);
    BL(0x808CDDB8u, hle_fn_2_160E20);
    R(3) = 0x80940000u;
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 176);
    R(0) = 0;
    LFS(1, R(30) + 180);
    LFS(0, R(3) - 15280);
    gm_set_u8(R(30) + 592, R(0));
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
    BL(0x808CDDE8u, hle_fn_800FC370);
    if (CMPS(R(3), 0) == 0 && (R(0) = gm_u32(R(30) + 4), R(3) = R(0) & 0xFFu, BL(0x808CDDFCu, hle_GetCourseTypeFromCourseNo__6dWmLibFi), CMPS(R(3), 8) == 0)) {
        R(3) = 0x80430000u;
        NV_R(31, gm_u8(R(3) - 23987));
        BL(0x808CDE10u, hle_fn_800FBFB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x808CDE20u, hle_fn_800FD8A0);
            if (CMPS(R(3), 0) != 0 && (R(3) = R(30), BL(0x808CDE30u, hle_fn_800FD8C0), CMPS(R(3), 0) == 0)) {
                R(3) = R(30);
                BL(0x808CDF60u, hle_fn_800FD8A0);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPU(R(31), 0x7u) == 0) {
                        R(5) = 0x80370000u;
                        R(4) = R(30);
                        R(3) = R(5) + 32200;
                        LFS(2, R(5) + 32200);
                        LFS(0, R(3) + 8);
                        R(6) = sp + 32;
                        LFS(1, R(3) + 4);
                        R(3) = 644;
                        STFS(sp + 32, 2);
                        R(5) = 3;
                        R(7) = 0;
                        STFS(sp + 36, 1);
                        STFS(sp + 40, 0);
                        BL(0x808CDFA8u, hle_fn_800F2A00);
                        R(0) = gm_u32(R(30) + 4);
                        R(0) = R(0) & 0xFFu;
                        if (CMPS(R(0), 37) == 0 && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u32(R(3) + 84), CMPS(R(0), 37) == 0) && (R(3) = gm_u32(R(3) + 96), R(0) = R(3) - 2, CMPU(R(0), 0x3u) <= 0)) {
                            R(3) = 0x80430000u;
                            R(4) = 48;
                            R(3) = gm_u32(R(3) - 24148);
                            R(5) = 0;
                            R(6) = 0;
                            R(7) = 200;
                            BL(0x808CDFF8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                        }
                    } else {
                        R(5) = 0x80370000u;
                        R(4) = R(30);
                        R(3) = R(5) + 32200;
                        LFS(2, R(5) + 32200);
                        LFS(0, R(3) + 8);
                        R(6) = sp + 20;
                        LFS(1, R(3) + 4);
                        R(3) = 671;
                        STFS(sp + 20, 2);
                        R(5) = 0;
                        R(7) = 0;
                        STFS(sp + 24, 1);
                        STFS(sp + 28, 0);
                        BL(0x808CE034u, hle_fn_800F2A00);
                    }
                }
            } else {
                R(3) = R(30);
                NV_R(29, 3);
                BL(0x808CDE44u, hle_fn_800FD8C0);
                if (CMPS(R(3), 0) != 0 && (R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 23987), CMPU(R(0), 0x7u) != 0)) {
                    NV_R(29, 4);
                }
                R(5) = 0x80370000u;
                R(4) = R(30);
                R(3) = R(5) + 32200;
                LFS(2, R(5) + 32200);
                LFS(0, R(3) + 8);
                R(5) = R(29);
                LFS(1, R(3) + 4);
                R(6) = sp + 44;
                STFS(sp + 44, 2);
                R(3) = 644;
                R(7) = 0;
                STFS(sp + 48, 1);
                STFS(sp + 52, 0);
                BL(0x808CDE98u, hle_fn_800F2A00);
                cr_cmp_u(ctx, 0, R(31), 0x7u);
                NV_R(29, R(3));
                if (!(CR_BIT(ctx, 2))) {
                    R(3) = R(30);
                    BL(0x808CDEACu, hle_fn_800FD920);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        LFS(0, R(29) + 172);
                        R(8) = gm_u32(R(3) - 24160);
                        R(3) = 0x80430000u;
                        R(4) = 36;
                        R(5) = 0;
                        STFS(R(8) + 172, 0);
                        R(6) = 0;
                        R(7) = 200;
                        LFS(0, R(29) + 176);
                        STFS(R(8) + 176, 0);
                        LFS(0, R(29) + 180);
                        STFS(R(8) + 180, 0);
                        R(3) = gm_u32(R(3) - 24148);
                        BL(0x808CDEF0u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                    }
                } else {
                    R(3) = R(30);
                    BL(0x808CDEFCu, hle_fn_800FD8C0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(31);
                        BL(0x808CDF0Cu, fn_2_1899F0_808F71A0);
                        R(4) = 0;
                        R(5) = 4;
                        BL(0x808CDF18u, fn_2_189960_808F7110);
                        R(3) = 0x80430000u;
                        LFS(0, R(29) + 172);
                        R(8) = gm_u32(R(3) - 24160);
                        R(3) = 0x80430000u;
                        R(4) = 43;
                        R(5) = 0;
                        STFS(R(8) + 172, 0);
                        R(6) = 0;
                        R(7) = 200;
                        LFS(0, R(29) + 176);
                        STFS(R(8) + 176, 0);
                        LFS(0, R(29) + 180);
                        STFS(R(8) + 180, 0);
                        R(3) = gm_u32(R(3) - 24148);
                        BL(0x808CDF54u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                    }
                }
            }
            R(3) = R(30);
            BL(0x808CE03Cu, hle_fn_800FD900);
            if (CMPS(R(3), 0) != 0 && ((R(3) = R(30), BL(0x808CE04Cu, hle_fn_800FD8A0), CMPS(R(3), 0) == 0) || CMPU(R(31), 0x7u) == 0)) {
                R(3) = 0x80430000u;
                R(4) = 34;
                R(3) = gm_u32(R(3) - 24148);
                R(5) = 0;
                R(6) = 0;
                R(7) = 200;
                BL(0x808CE078u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            }
        } else {
            R(5) = 0x80370000u;
            R(4) = R(30);
            R(3) = R(5) + 32200;
            LFS(2, R(5) + 32200);
            LFS(0, R(3) + 8);
            R(6) = sp + 8;
            LFS(1, R(3) + 4);
            R(3) = 671;
            STFS(sp + 8, 2);
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x808CE0B4u, hle_fn_800F2A00);
            R(3) = R(30);
            BL(0x808CE0BCu, hle_fn_800FD920);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 37;
                R(3) = gm_u32(R(3) - 24148);
                R(5) = 0;
                R(6) = 0;
                R(7) = 200;
                BL(0x808CE0E0u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            }
        }
    }
    R(3) = R(30) + 424;
    R(4) = 0;
    R(5) = 0;
    BL(0x808CE0F0u, hle_fn_8016A2A0);
    R(3) = 1;
}

/* 0x808CE110: daWmCourse_c::execute (vtable 0x80982730 + 0x20) */
static void co_execute(GM_CTX) {
    I2_FN(0x808CE110u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CE138u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CE154u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808CE15Cu, hle_fn_2_160ED0);
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(30) + 4);
    R(3) = gm_u32(R(3) - 12412);
    if (CMPU(R(3), R(0)) != 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(30) + 388);
        R(3) = gm_u32(R(3) - 24180);
        R(5) = R(30) + 172;
        BL(0x808CE184u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    }
    R(3) = R(30);
    BL(0x808CE18Cu, hle_fn_2_160E20);
    R(3) = R(30);
    BL(0x808CE194u, hle_fn_2_161760);
    R(0) = gm_u32(R(30) + 568);
    R(0) = (uint32_t)((int32_t)R(0) * 44);
    R(3) = R(30) + R(0);
    { uint32_t ea_ = R(3) + 436; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CE1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CE1C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CE1E0: daWmCourse_c::draw (vtable 0x80982730 + 0x2C) */
static void co_draw(GM_CTX) {
    I2_FN(0x808CE1E0u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CE1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CE210: daWmCourse_c::doDelete (vtable 0x80982730 + 0x14) */
static void co_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CE220: (by use) */
static void co_160a70(GM_CTX) {
    I2_FN(0x808CE220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80940000u);
    NV_R(28, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(30, R(3));
    NV_R(31, (R(31) - 15296));
    NV_R(28, (R(28) + 9872));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808CE264u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 128;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 144;
    R(3) = R(3) + 4;
    BL(0x808CE27Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 420, R(3));
    R(3) = R(30) + 420;
    R(4) = R(28) + 144;
    BL(0x808CE28Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 424;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CE2ACu, hle_fn_8016A3A0);
    R(3) = R(30) + 424;
    BL(0x808CE2B4u, hle_fn_80168400);
    NV_R(29, R(3));
    NV_R(28, (R(28) + 112));
    NV_R(27, (R(30) + 436));
    NV_R(26, (R(31) + 20));
    NV_R(25, 0);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(30) + 420;
        BL(0x808CE2D4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(27);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(29));
        R(6) = R(30) + 392;
        R(7) = 0;
        R(8) = 1;
        BL(0x808CE2F8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
        LFS(1, R(31) + 32);
        R(3) = R(27);
        R(4) = 0;
        BL(0x808CE308u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        LFS(1, R(31) + 32);
        R(3) = R(27);
        R(4) = 0;
        BL(0x808CE318u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(4) = gm_u32(R(26) + 0);
        R(3) = R(27);
        R(5) = 0;
        BL(0x808CE328u, hle_setEntryByte34__Q23m3d8anmClrFUci);
        NV_R(25, (R(25) + 1));
        NV_R(27, (R(27) + 44));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 3);
        NV_R(26, (R(26) + 4));
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(0) & 0xFFu;
    BL(0x808CE34Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    R(4) = 0x809A0000u;
    R(5) = 255;
    R(4) = gm_u32(R(4) + 1444);
    NV_R(29, R(3));
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(30) + 568, R(5));
    if (CMPU(R(4), R(0)) != 0) {
        R(3) = R(30);
        BL(0x808CE374u, hle_fn_800FD7E0);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(3), 1) != 0) {
                    LFS(1, R(31) + 32);
                    R(3) = R(30);
                    R(4) = 0;
                    ctx->f[2].u = ctx->f[1].u;
                    BL(0x808CE4D0u, hle_fn_2_161140);
                } else {
                    LFS(1, R(31) + 32);
                    R(3) = R(30);
                    R(4) = 0;
                    ctx->f[2].u = ctx->f[1].u;
                    BL(0x808CE3C0u, hle_fn_2_161140);
                }
            } else {
                LFS(1, R(31) + 32);
                R(3) = R(30);
                R(4) = 0;
                ctx->f[2].u = ctx->f[1].u;
                BL(0x808CE3A8u, hle_fn_2_161140);
            }
        } else {
            R(3) = R(30);
            BL(0x808CE3CCu, hle_fn_800FD800);
            R(0) = R(3) - 1;
            if (CMPU(R(0), 0x2u) > 0) {
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(3), 4) != 0) {
                        R(0) = gm_u32(R(30) + 4);
                        R(3) = 0x80430000u;
                        R(3) = gm_u8(R(3) - 23987);
                        R(4) = R(0) & 0xFFu;
                        BL(0x808CE49Cu, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
                        if (CMPS(R(3), 0) != 0) {
                            LFS(1, R(31) + 36);
                            R(3) = R(30);
                            LFS(2, R(31) + 32);
                            R(4) = 1;
                            BL(0x808CE4B8u, hle_fn_2_161140);
                        }
                    } else {
                        LFS(1, R(31) + 36);
                        R(3) = R(30);
                        LFS(2, R(31) + 32);
                        R(4) = 1;
                        BL(0x808CE484u, hle_fn_2_161140);
                    }
                } else {
                    R(3) = R(31) + 0;
                    LFS(2, R(31) + 32);
                    LFS(1, R(3) + 4);
                    R(3) = R(30);
                    R(4) = 2;
                    BL(0x808CE404u, hle_fn_2_161140);
                    R(0) = gm_u32(R(30) + 4);
                    R(3) = 0x80430000u;
                    R(3) = gm_u8(R(3) - 23987);
                    R(4) = R(0) & 0xFFu;
                    BL(0x808CE418u, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(31) + 36);
                        R(3) = R(30);
                        LFS(2, R(31) + 32);
                        R(4) = 1;
                        BL(0x808CE434u, hle_fn_2_161140);
                    }
                }
            } else {
                if (CMPS(R(29), 4) == 0) {
                    LFS(1, R(31) + 32);
                    R(3) = R(30);
                    R(4) = 0;
                    ctx->f[2].u = ctx->f[1].u;
                    BL(0x808CE454u, hle_fn_2_161140);
                } else {
                    LFS(1, R(31) + 32);
                    R(3) = R(30);
                    LFS(2, R(31) + 36);
                    R(4) = 0;
                    BL(0x808CE46Cu, hle_fn_2_161140);
                }
            }
        }
    } else {
        R(3) = R(30);
        BL(0x808CE4DCu, hle_fn_800FD8A0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + 0;
            LFS(2, R(31) + 32);
            LFS(1, R(3) + 4);
            R(3) = R(30);
            R(4) = 2;
            BL(0x808CE4FCu, hle_fn_2_161140);
        } else {
            LFS(1, R(31) + 32);
            R(3) = R(30);
            R(4) = 0;
            ctx->f[2].u = ctx->f[1].u;
            BL(0x808CE514u, hle_fn_2_161140);
        }
    }
    BL(0x808CE518u, hle_fn_800FD2E0);
    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(30) + 4), R(3) = R(0) & 0xFFu, BL(0x808CE52Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi), CMPS(R(3), 4) == 0)) {
        LFS(1, R(31) + 32);
        R(3) = R(30);
        LFS(2, R(31) + 36);
        R(4) = 0;
        BL(0x808CE548u, hle_fn_2_161140);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(3) - 23987);
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(R(30) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 40) == 0)) {
        LFS(1, R(31) + 32);
        R(3) = R(30);
        LFS(2, R(31) + 36);
        R(4) = 0;
        BL(0x808CE57Cu, hle_fn_2_161140);
    }
    BL(0x808CE580u, hle_fn_800FC370);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808CE590u, hle_fn_2_161560);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x808CE59Cu, hle_fn_2_1615C0);
    R(3) = R(30) + 424;
    BL(0x808CE5A4u, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808CE5ACu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808CE5D0: (by use) */
static void co_160e20(GM_CTX) {
    I2_FN(0x808CE5D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808CE61Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CE648u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808CE654u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808CE660u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808CE66Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CE680: (by use) */
static void co_160ed0(GM_CTX) {
    R(0) = gm_u32(R(3) + 576);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                R(0) = 3;
                gm_set_u32(R(3) + 576, R(0));
            }
        } else {
            R(0) = 2;
            gm_set_u32(R(3) + 576, R(0));
        }
    } else {
        R(0) = gm_u8(R(3) + 572);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 576, R(0));
        }
    }
}

/* 0x808CE6D0: daWmCourse_c::processCutsceneCommand (vtable 0x80982730 + 0x60) */
static void co_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808CE6D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, R(4));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 94) != 0) {
                if (CMPS(R(4), 147) == 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 584, R(0));
                    BL(0x808CE760u, hle_fn_2_161810);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 31;
                        gm_set_u32(R(31) + 584, R(0));
                    }
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 24708);
                    R(0) = gm_u8(R(3) + 896);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = 0;
                        gm_set_u32(R(31) + 584, R(0));
                    }
                    R(3) = R(31);
                    BL(0x808CE794u, hle_fn_800FD840);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 0;
                        gm_set_u32(R(31) + 584, R(0));
                    }
                }
            } else {
                R(0) = 0;
                gm_set_u32(R(3) + 584, R(0));
                BL(0x808CE71Cu, hle_fn_2_161810);
                if (CMPS(R(3), 0) != 0 && ((R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u8(R(3) + 896), CMPS(R(0), 0) == 0) || (R(3) = R(31), BL(0x808CE740u, hle_fn_800FD840), CMPS(R(3), 0) != 0))) {
                    R(0) = 10;
                    gm_set_u32(R(31) + 584, R(0));
                }
            }
        }
        if (CMPS(R(30), 3) != 0) {
            if (CMPS(R(30), 94) != 0) {
                if (CMPS(R(30), 147) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, R(0));
                } else {
                    R(0) = gm_u32(R(31) + 584);
                    if (CMPS(R(0), 0) > 0) {
                        if (CMPS(R(0), 1) == 0 && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u8(R(3) + 896), CMPS(R(0), 0) != 0)) {
                            R(3) = R(31);
                            R(4) = 1;
                            BL(0x808CE864u, hle_fn_2_1615C0);
                            R(3) = 0x80430000u;
                            R(6) = 0x80980000u;
                            R(3) = gm_u32(R(3) - 23956);
                            R(5) = R(31) + 424;
                            R(6) = R(6) + 10016;
                            R(4) = 33;
                            R(7) = 0;
                            R(8) = 0;
                            BL(0x808CE888u, hle_fn_80103310);
                            R(3) = 0x80430000u;
                            R(5) = R(31) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 31;
                            R(6) = 1;
                            BL(0x808CE8A0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            R(0) = 1;
                            gm_set_u8(R(31) + 592, R(0));
                        }
                        R(3) = gm_u32(R(31) + 584);
                        R(0) = R(3) - 1;
                        gm_set_u32(R(31) + 584, R(0));
                    } else {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808CE8CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(0) = gm_u32(R(31) + 584);
                if (CMPS(R(0), 0) > 0) {
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = R(31);
                        R(4) = 1;
                        BL(0x808CE808u, hle_fn_2_1615C0);
                    }
                    R(3) = gm_u32(R(31) + 584);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(31) + 584, R(0));
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808CE82Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            R(3) = R(31);
            BL(0x808CE7C8u, hle_fn_2_1611F0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808CE7E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x808CE8F0: (by use) */
static void co_161140(GM_CTX) {
    I2_FN(0x808CE8F0u);
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(30, R(4));
    R(4) = 2;
    NV_R(29, R(3));
    R(3) = R(3) + 424;
    BL(0x808CE92Cu, hle_fn_80168520);
    R(0) = (uint32_t)((int32_t)R(30) * 44);
    R(12) = gm_u32(R(29) + 424);
    R(3) = R(29) + 424;
    R(12) = gm_u32(R(12) + 24);
    R(4) = R(29) + R(0);
    NV_R(31, (R(4) + 436));
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CE950u; ppc_call_indirect(ctx, base, ctx->ctr); }
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(31);
    R(4) = 0;
    BL(0x808CE960u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31);
    R(4) = 0;
    BL(0x808CE970u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    gm_set_u32(R(29) + 568, R(30));
}

/* 0x808CE9A0: (by use) */
static void co_1611f0(GM_CTX) {
    I2_FN(0x808CE9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x808CE9C0u, hle_fn_800FD7E0);
    if (CMPS(R(3), 1) != 0 && ((R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 23987), CMPU(R(0), 0x7u) != 0) || (R(0) = gm_u32(R(30) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 23) != 0) || (BL(0x808CE9ECu, hle_fn_2_191BC0), CMPS(R(3), 0) == 0))) {
        NV_R(31, 1);
    } else {
        R(0) = gm_u32(R(30) + 580);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        NV_R(31, 1);
                    }
                } else {
                    R(3) = 60;
                    R(0) = 0x43300000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(3));
                    R(5) = 0x80940000u;
                    R(4) = 0;
                    gm_set_u32(sp + 8, R(0));
                    R(3) = R(30) + 524;
                    { uint32_t ea_ = R(5) - 15256; ctx->f[1].u = ld64(base, ea_); }
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
                    BL(0x808CEAC0u, hle_queryEntrySomething__Q23m3d8anmClrFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        BL(0x808CEAD0u, hle_fn_2_1613F0);
                        R(0) = 4;
                        gm_set_u32(R(30) + 580, R(0));
                    }
                }
            } else {
                R(3) = 0x80430000u;
                R(6) = 0x80980000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 424;
                R(6) = R(6) + 10016;
                R(4) = 33;
                R(7) = 0;
                R(8) = 0;
                BL(0x808CEA4Cu, hle_fn_80103310);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 31;
                R(6) = 1;
                BL(0x808CEA64u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(4) = 0x80940000u;
                R(3) = 0x80940000u;
                R(4) = R(4) - 15296;
                LFS(2, R(3) - 15264);
                LFS(1, R(4) + 4);
                R(3) = R(30);
                R(4) = 2;
                BL(0x808CEA84u, hle_fn_2_161140);
                R(0) = 3;
                gm_set_u32(R(30) + 580, R(0));
            }
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 580, R(0));
        }
    }
    R(3) = R(31);
}

/* 0x808CEB10: (by use) */
static void co_161360(GM_CTX) {
    I2_FN(0x808CEB10u);
    NV_R(31, 0);
    for (;;) {
        R(4) = R(31);
        R(3) = 638;
        BL(0x808CEB34u, hle_fn_800F9BE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2) && (R(0) = gm_u32(R(3) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 40) != 0) && (BL(0x808CEB54u, hle_fn_800FD7E0), R(0) = R(3) - 2, CMPU(R(0), 0x1u) <= 0) && (R(3) = R(30), BL(0x808CEB68u, hle_fn_800FD8A0), CMPS(R(3), 0) == 0)) {
            R(3) = R(30);
            return;
        } else {
            NV_R(31, (R(31) + 1));
            if (CMPS(R(31), 192) >= 0) {
                R(3) = 0;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808CEBA0: (by use) */
static void co_1613f0(GM_CTX) {
    I2_FN(0x808CEBA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    NV_R(29, 0);
    NV_R(30, 0);
    NV_R(28, 0x80430000u);
    for (;;) {
        R(4) = R(30);
        R(3) = 638;
        BL(0x808CEBD8u, hle_fn_800F9BE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2) && (R(0) = gm_u32(R(3) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 40) != 0) && ((BL(0x808CEBF8u, hle_fn_800FD7E0), CMPS(R(3), 1) == 0) || ((R(0) = gm_u8(R(28) - 23987), CMPU(R(0), 0x7u) == 0) && (R(0) = gm_u32(R(31) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 23) == 0) && (BL(0x808CEC20u, hle_fn_2_191BC0), CMPS(R(3), 0) != 0)))) {
            NV_R(29, 1);
        }
        NV_R(30, (R(30) + 1));
        if (CMPS(R(30), 192) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = 638;
        R(4) = 0;
        BL(0x808CEC4Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(4) = 0x80940000u;
        NV_R(28, 0x80940000u);
        R(0) = 60;
        { uint32_t ea_ = R(4) - 15256; ctx->f[31].u = ld64(base, ea_); }
        NV_R(27, R(3));
        NV_R(28, (R(28) - 15296));
        NV_R(30, R(0) ^ 0x80000000u);
        NV_R(29, 0x80940000u);
        NV_R(31, 0x43300000u);
        for (;;) {
            if (CMPS(R(27), 0) != 0) {
                GM_LOOP();
                if (CMPS(R(26), 0) != 0) {
                    LFS(1, R(28) + 4);
                    R(3) = R(27) + 524;
                    R(4) = 0;
                    BL(0x808CEC8Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                } else {
                    LFS(1, R(29) - 15264);
                    R(3) = R(27) + 524;
                    R(4) = 0;
                    BL(0x808CECA0u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                    gm_set_u32(sp + 12, R(30));
                    R(3) = R(27) + 524;
                    R(4) = 0;
                    gm_set_u32(sp + 8, R(31));
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
                    BL(0x808CECBCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                }
                R(4) = R(27);
                R(3) = 638;
                BL(0x808CECC8u, hle_search__7fBase_cF6ActorsP7fBase_c);
                NV_R(27, R(3));
                continue;
            }
            break;
        }
    }
    R(11) = sp + 48;
}

/* 0x808CED00: (by use) */
static void co_161550(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 524;
    hle_getFrameForEntry__Q23m3d8anmClrFv(ctx, base);
}

/* 0x808CED10: (by use) */
static void co_161560(GM_CTX) {
    I2_FN(0x808CED10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0xFFu;
    if (CMPU(R(3), 0x9u) <= 0 && (BL(0x808CED38u, hle_fn_800FC470), CMPS(R(3), 0) == 0)) {
        R(4) = 0x80940000u;
        R(3) = R(31);
        LFS(1, R(4) - 15264);
        R(4) = 0;
        ctx->f[2].u = ctx->f[1].u;
        BL(0x808CED58u, hle_fn_2_161140);
    }
}

/* 0x808CED70: (by use) */
static void co_1615c0(GM_CTX) {
    I2_FN(0x808CED70u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15296));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFFu;
    if (!(CR_BIT(ctx, 2))) {
        LFS(31, R(31) + 32);
    } else {
        R(3) = R(31) + 0;
        LFS(31, R(3) + 4);
    }
    if (CMPS(R(0), 3) == 0 && (R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 23987), CMPU(R(0), 0x2u) == 0)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(0) = gm_u8(R(3) + 896);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x808CEDECu, hle_fn_800FD980);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 32);
                R(3) = R(30);
                LFS(2, R(31) + 36);
                R(4) = 0;
                BL(0x808CEE08u, hle_fn_2_161140);
            } else {
                R(3) = R(30);
                BL(0x808CEE14u, hle_fn_800FD9A0);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(31) + 36);
                    R(3) = R(30);
                    LFS(2, R(31) + 32);
                    R(4) = 1;
                    BL(0x808CEE30u, hle_fn_2_161140);
                } else {
                    R(3) = 0;
                    R(0) = 0x43300000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(3));
                    { uint32_t ea_ = R(31) + 40; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[1].u = ctx->f[31].u;
                    gm_set_u32(sp + 8, R(0));
                    R(3) = R(30);
                    R(4) = 2;
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
                    BL(0x808CEE64u, hle_fn_2_161140);
                }
            }
        } else {
            R(3) = R(30);
            BL(0x808CEE70u, hle_fn_800FD960);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 32);
                R(3) = R(30);
                LFS(2, R(31) + 36);
                R(4) = 0;
                BL(0x808CEE8Cu, hle_fn_2_161140);
            } else {
                R(3) = R(30);
                BL(0x808CEE98u, hle_fn_800FD940);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(31) + 36);
                    R(3) = R(30);
                    LFS(2, R(31) + 32);
                    R(4) = 1;
                    BL(0x808CEEB4u, hle_fn_2_161140);
                } else {
                    R(3) = 0;
                    R(0) = 0x43300000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(3));
                    { uint32_t ea_ = R(31) + 40; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[1].u = ctx->f[31].u;
                    gm_set_u32(sp + 8, R(0));
                    R(3) = R(30);
                    R(4) = 2;
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
                    BL(0x808CEEE8u, hle_fn_2_161140);
                }
            }
        }
    }
}

/* 0x808CEF10: (by use) */
static void co_161760(GM_CTX) {
    I2_FN(0x808CEF10u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 592);
    if (CMPS(R(0), 0) != 0) {
        BL(0x808CEF3Cu, hle_fn_2_161360);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808CEF48u, hle_fn_2_161550);
            ctx->f[31].u = ctx->f[1].u;
            R(3) = R(31) + 524;
            R(4) = 0;
            BL(0x808CEF58u, hle_getFrameForEntry__Q23m3d8anmClrFv);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 2))) {
                R(5) = 0x80940000u;
                R(3) = R(31) + 524;
                R(5) = R(5) - 15296;
                R(4) = 0;
                LFS(1, R(5) + 4);
                BL(0x808CEF78u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                R(0) = 0;
                gm_set_u8(R(31) + 592, R(0));
            }
        } else {
            R(5) = 0x80940000u;
            R(3) = R(31) + 524;
            R(5) = R(5) - 15296;
            R(4) = 0;
            LFS(1, R(5) + 4);
            BL(0x808CEF9Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
            R(0) = 0;
            gm_set_u8(R(31) + 592, R(0));
        }
    }
}

/* 0x808CEFC0: (by use) */
static void co_161810(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0;
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 3) == 0 && (R(4) = 0x80430000u, R(0) = gm_u8(R(4) - 23987), CMPU(R(0), 0x2u) == 0)) {
        R(3) = 1;
    }
}

/* 0x808CEFF0: daWmCourse_c::(by use) virtual (vtable 0x80982730 + 0x74) */
static void co_vf74(GM_CTX) {
    R(3) = gm_u32(R(3) + 576);
    R(0) = R(3) - 3;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808CF010: the unit's static init */
static void co_sinit(GM_CTX) {
    I2_FN(0x808CF010u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15296;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 48);
    R(6) = R(6) + 9888;
    LFS(1, R(5) + 52);
    LFS(0, R(5) + 56);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 3936;
    R(5) = R(5) + 1432;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CF074u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1444, R(0));
}

/* 0x808CF0A0: the unit's static destroy */
static void co_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 9888;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CF0C0: daWmDancePakkun_c build (profile WM_DANCE_PAKKUN, 683): new daWmDancePakkun_c */
static void dp_build(GM_CTX) {
    I2_FN(0x808CF0C0u);
    R(3) = 736;
    BL(0x808CF0D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CF0E0u, hle_fn_2_161940);
    }
}

/* 0x808CF0F0: daWmDancePakkun_c::daWmDancePakkun_c() */
static void dp_ctor(GM_CTX) {
    I2_FN(0x808CF0F0u);
    NV_R(29, R(3));
    BL(0x808CF110u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 10456;
    gm_set_u32(R(29) + 388, R(0));
    R(3) = R(29) + 396;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808CF12Cu, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(29) + 424, R(30));
    R(3) = R(29) + 428;
    BL(0x808CF13Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(29) + 492;
    BL(0x808CF144u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(29) + 556;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808CF164u, __construct_array_802DC9A0);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(29) + 616, R(30));
    NV_R(31, (R(31) - 27176));
    R(3) = R(29) + 624;
    gm_set_u32(R(29) + 612, R(31));
    gm_set_u32(R(29) + 620, R(30));
    BL(0x808CF180u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80970000u;
    gm_set_u32(R(29) + 652, R(31));
    R(3) = R(3) - 14896;
    gm_set_u32(R(29) + 612, R(3));
    R(3) = R(29) + 664;
    gm_set_u32(R(29) + 656, R(30));
    gm_set_u32(R(29) + 660, R(30));
    BL(0x808CF1A0u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 692, R(30));
    R(3) = R(3) - 27272;
    gm_set_u32(R(29) + 652, R(3));
    R(3) = R(29);
}

/* 0x808CF1D0: daWmDancePakkun_c::dtor (vtable 0x809828D8 + 0x48) */
static void dp_dtor(GM_CTX) {
    I2_FN(0x808CF1D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 652;
        BL(0x808CF200u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x264u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808CF210u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 556;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 1;
        BL(0x808CF228u, __destroy_arr_802DCA98);
        R(3) = R(30) + 492;
        R(4) = (uint32_t)-1;
        BL(0x808CF234u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808CF240u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808CF24Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CF264u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CF270u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CF27Cu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CF28Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CF2B0: daWmDancePakkun_c::create (vtable 0x809828D8 + 0x8) */
static void dp_create(GM_CTX) {
    I2_FN(0x808CF2B0u);
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x808CF2CCu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(0) = 0;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, R(0));
        gm_set_u8(R(3) + 13, R(0));
        gm_set_u8(R(3) + 14, R(0));
        gm_set_u32(R(3) + 24, R(0));
    }
    R(0) = gm_u32(R(31) + 4);
    R(4) = 0x80980000u;
    gm_set_u32(R(31) + 732, R(3));
    R(4) = R(4) + 10336;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(4) + R(0);
    R(5) = R(4) + 52;
    gm_set_u32(R(3) + 24, R(5));
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 52);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u32(R(3) + 8, R(0));
    R(3) = R(31);
    BL(0x808CF338u, hle_fn_2_161D90);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15232);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808CF364u, hle_fn_2_162090);
    R(3) = R(31);
    R(4) = R(31) + 428;
    BL(0x808CF370u, hle_fn_2_161EF0);
    R(4) = 0x80940000u;
    R(3) = 1;
    LFS(0, R(4) - 15228);
    STFS(R(31) + 728, 0);
}

/* 0x808CF3A0: daWmDancePakkun_c::execute (vtable 0x809828D8 + 0x20) */
static void dp_execute(GM_CTX) {
    I2_FN(0x808CF3A0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 732);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CF3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, R(3) - 15228);
    LFS(0, R(30) + 728);
    NV_R(31, gm_u32(R(4) - 24148));
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)) && (R(3) = gm_u32(R(30) + 732), R(0) = gm_u8(R(3) + 12), CMPS(R(0), 0) != 0)) {
        LFS(31, R(30) + 596);
        ctx->f[1].u = ctx->f[31].u;
        BL(0x808CF40Cu, hle_getAnmRate__12dWmBgmSync_cFf);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d / ctx->f[1].d);
        LFS(1, R(30) + 596);
        R(3) = gm_u32(R(30) + 732);
        STFS(R(30) + 728, 0);
        BL(0x808CF420u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(30) + 556;
        BL(0x808CF428u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(31);
    BL(0x808CF430u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CF44Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 700);
    R(4) = 0x80940000u;
    R(4) = R(4) - 15224;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808CF468u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    BL(0x808CF474u, hle_fn_2_162180);
    R(3) = R(30);
    BL(0x808CF47Cu, hle_fn_2_161EE0);
    R(0) = 1;
    gm_set_u8(R(30) + 720, R(0));
    R(3) = R(30);
    R(4) = R(30) + 428;
    BL(0x808CF490u, hle_fn_2_161EF0);
    R(3) = 1;
}

/* 0x808CF4C0: daWmDancePakkun_c::draw (vtable 0x809828D8 + 0x2C) */
static void dp_draw(GM_CTX) {
    I2_FN(0x808CF4C0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CF4DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CF4F0: daWmDancePakkun_c::doDelete (vtable 0x809828D8 + 0x14) */
static void dp_doDelete(GM_CTX) {
    I2_FN(0x808CF4F0u);
    R(3) = gm_u32(R(3) + 732);
    if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808CF520u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808CF540: (by use) */
static void dp_161d90(GM_CTX) {
    I2_FN(0x808CF540u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(27, R(3));
    NV_R(31, (R(31) + 10272));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808CF57Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 156;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 176;
    R(3) = R(3) + 4;
    BL(0x808CF594u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 424, R(3));
    R(3) = R(27) + 424;
    R(4) = R(31) + 176;
    BL(0x808CF5A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 428;
    R(4) = sp + 12;
    R(5) = R(27) + 396;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CF5C8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    gm_set_u32(sp + 8, R(30));
    R(3) = R(27) + 492;
    R(4) = sp + 8;
    R(5) = R(27) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808CF5E8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(28, 0x80940000u);
    R(4) = gm_u32(R(31) + 152);
    NV_R(29, (R(27) + 556));
    R(3) = R(27) + 424;
    NV_R(28, (R(28) - 15212));
    NV_R(31, 0x80940000u);
    BL(0x808CF604u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29);
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(30));
    R(6) = R(27) + 396;
    R(7) = 0;
    BL(0x808CF624u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(29);
    gm_set_u8(R(27) + 608, R(0));
    LFS(1, R(31) - 15228);
    BL(0x808CF638u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 15228);
    R(3) = R(29);
    BL(0x808CF644u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(27) + 428);
    R(3) = R(27) + 428;
    R(4) = R(29);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CF65Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 428;
    BL(0x808CF664u, hle_fn_800F2A30);
    R(3) = R(27) + 396;
    BL(0x808CF66Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 48;
}

/* 0x808CF690: (by use) */
static void dp_161ee0(GM_CTX) {
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808CF6A0: (by use) */
static void dp_161ef0(GM_CTX) {
    I2_FN(0x808CF6A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15232));
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(0) = gm_u32(R(3) + 4);
    LFS(31, R(3) + 596);
    R(3) = R(3) + 556;
    STFS(sp + 28, 2);
    NV_R(30, R(0) & 0xFFu);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u16(sp + 20, R(6));
    gm_set_u16(sp + 22, R(5));
    gm_set_u16(sp + 24, R(4));
    BL(0x808CF718u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 24);
    R(3) = 0x80980000u;
    R(3) = R(3) + 10336;
    R(0) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[31].d - ctx->f[0].d);
    R(3) = R(3) + R(0);
    LFS(2, R(3) + 4);
    R(3) = R(28) + 556;
    LFS(0, sp + 32);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[3].d);
    LFS(31, R(28) + 596);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(sp + 32, 0);
    BL(0x808CF754u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, R(31) + 24);
    R(3) = R(28) + 556;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d / ctx->f[0].d);
    BL(0x808CF768u, hle_getUpdateRate__Q23m3d6banm_cFv);
    LFS(0, R(31) + 4);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 1))) {
        { uint32_t ea_ = R(31) + 32; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[31].d = ctx->f[0].d - ctx->f[31].d;
    }
    ctx->f[3].d = frsp(ctx->f[31].d);
    LFS(2, R(31) + 40);
    R(3) = 0x80430000u;
    LFS(1, sp + 28);
    LFS(0, R(3) - 8996);
    R(3) = R(28) + 124;
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[3].d);
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 40; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 44);
    gm_set_u16(sp + 22, R(0));
    BL(0x808CF7BCu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(28) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808CF7E8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(29);
    R(4) = R(28) + 124;
    BL(0x808CF7F4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29);
    R(4) = R(28) + 220;
    BL(0x808CF800u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808CF80Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808CF840: (by use) */
static void dp_162090(GM_CTX) {
    I2_FN(0x808CF840u);
    R(0) = 16384;
    NV_R(31, 0x80980000u);
    R(4) = R(31) + 10336;
    NV_R(30, R(3));
    LFS(3, R(3) + 172);
    LFS(0, R(4) + 64);
    LFS(2, R(3) + 176);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(1, R(3) + 180);
    STFS(R(3) + 172, 0);
    LFS(0, R(4) + 68);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(3) + 176, 0);
    LFS(0, R(4) + 72);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    gm_set_u16(R(3) + 258, R(0));
    STFS(R(3) + 180, 0);
    BL(0x808CF89Cu, hle_fn_2_162180);
    LFS(0, R(31) + 10336);
    R(3) = R(30);
    STFS(R(30) + 220, 0);
    STFS(R(30) + 224, 0);
    STFS(R(30) + 228, 0);
    BL(0x808CF8B4u, hle_fn_2_162120);
}

/* 0x808CF8D0: (by use) */
static void dp_162120(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 700, R(0));
}

/* 0x808CF8E0: (by use) a state (the member pointer at 0x8093C488) */
static void dp_state0(GM_CTX) {
    I2_FN(0x808CF8E0u);
    NV_R(31, R(3));
    R(3) = R(3) + 556;
    BL(0x808CF8FCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 556;
        BL(0x808CF90Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        R(3) = R(31) + 556;
        BL(0x808CF918u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x808CF930: (by use) */
static void dp_162180(GM_CTX) {
}

/* 0x808CF940: the unit's static init */
static void dp_sinit(GM_CTX) {
    I2_FN(0x808CF940u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808D0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 10288;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15232));
    R(4) = R(4) - 1520;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 44);
    NV_R(30, (R(30) + 1448));
    LFS(1, R(31) + 48);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 52);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CF9B0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(1, R(31) + 4);
        R(3) = R(3) + 10336;
        LFS(0, R(31) + 56);
        R(0) = 1;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
        STFS(R(3) + 64, 1);
        STFS(R(3) + 68, 0);
        STFS(R(3) + 72, 1);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808CFA10: the unit's static destroy */
static void dp_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 10288;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CFA30: daWmDokan_c build (profile WM_DOKAN, 642): new daWmDokan_c */
static void dk_build(GM_CTX) {
    I2_FN(0x808CFA30u);
    R(3) = 432;
    BL(0x808CFA44u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CFA50u, hle_fn_2_1622B0);
    }
}

/* 0x808CFA60: daWmDokan_c::daWmDokan_c() */
static void dk_ctor(GM_CTX) {
    I2_FN(0x808CFA60u);
    NV_R(31, R(3));
    BL(0x808CFA78u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 10808;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808CFA94u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 420;
    BL(0x808CFA9Cu, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808CFAC0: daWmDokan_c::dtor (vtable 0x80982A38 + 0x48) */
static void dk_dtor(GM_CTX) {
    I2_FN(0x808CFAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 420;
        BL(0x808CFAF0u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808CFAFCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CFB14u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CFB20u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CFB2Cu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CFB3Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CFB60: daWmDokan_c::create (vtable 0x80982A38 + 0x8) */
static void dk_create(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 180);
    LFS(0, R(4) - 15168);
    STFS(R(3) + 296, 3);
    STFS(R(3) + 300, 2);
    STFS(R(3) + 304, 1);
    STFS(R(3) + 308, 0);
    R(3) = 1;
}

/* 0x808CFB90: daWmDokan_c::execute (vtable 0x80982A38 + 0x20) */
static void dk_execute(GM_CTX) {
    I2_FN(0x808CFB90u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CFBB8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CFBD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808CFBE8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = 1;
}

/* 0x808CFC10: daWmDokan_c::draw (vtable 0x80982A38 + 0x2C) */
static void dk_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808CFC20: daWmDokan_c::doDelete (vtable 0x80982A38 + 0x14) */
static void dk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808CFC30: daWmDokan_c::processCutsceneCommand (vtable 0x80982A38 + 0x60) */
static void dk_processCutsceneCommand(GM_CTX) {
    if (CMPS(R(4), -1) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 313, R(0));
    }
}

/* 0x808CFC50: the unit's static init */
static void dk_sinit(GM_CTX) {
    I2_FN(0x808CFC50u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15168;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 4);
    R(6) = R(6) + 10760;
    LFS(1, R(5) + 8);
    LFS(0, R(5) + 12);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 800;
    R(5) = R(5) + 1472;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808CFCB4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1484, R(0));
}

/* 0x808CFCE0: the unit's static destroy */
static void dk_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 10760;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808CFD00: daWmDokanRoute_c build (profile WM_DOKANROUTE, 684): new daWmDokanRoute_c */
static void dr_build(GM_CTX) {
    I2_FN(0x808CFD00u);
    R(3) = 620;
    BL(0x808CFD14u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808CFD20u, hle_fn_2_162580);
    }
}

/* 0x808CFD30: daWmDokanRoute_c::daWmDokanRoute_c() */
static void dr_ctor(GM_CTX) {
    I2_FN(0x808CFD30u);
    NV_R(31, R(3));
    BL(0x808CFD48u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 11248;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 396;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808CFD64u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 424, R(0));
    R(3) = R(31) + 428;
    BL(0x808CFD74u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 492;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808CFD94u, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x80160000u;
    R(3) = R(31) + 548;
    R(6) = 44;
    R(4) = R(4) + 1696;
    R(5) = R(5) + 30368;
    R(7) = 1;
    BL(0x808CFDB4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808CFDD0: daWmDokanRoute_c::dtor (vtable 0x80982BF0 + 0x48) */
static void dr_dtor(GM_CTX) {
    I2_FN(0x808CFDD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x80160000u;
        R(5) = 44;
        R(4) = R(4) + 30368;
        R(6) = 1;
        R(3) = R(3) + 548;
        BL(0x808CFE0Cu, __destroy_arr_802DCA98);
        R(4) = 0x807C0000u;
        R(3) = R(30) + 492;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 1;
        BL(0x808CFE24u, __destroy_arr_802DCA98);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808CFE30u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808CFE3Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808CFE54u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808CFE60u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808CFE6Cu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808CFE7Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808CFEA0: daWmDokanRoute_c::create (vtable 0x80982BF0 + 0x8) */
static void dr_create(GM_CTX) {
    I2_FN(0x808CFEA0u);
    NV_R(31, R(3));
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 180);
    STFS(R(3) + 608, 2);
    STFS(R(3) + 612, 1);
    STFS(R(3) + 616, 0);
    BL(0x808CFED0u, hle_fn_2_162850);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15144);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808CFEFCu, hle_fn_2_162AD0);
    R(3) = R(31);
    R(4) = R(31) + 428;
    BL(0x808CFF08u, hle_fn_2_162A10);
    R(3) = 1;
}

/* 0x808CFF20: daWmDokanRoute_c::execute (vtable 0x80982BF0 + 0x20) */
static void dr_execute(GM_CTX) {
    I2_FN(0x808CFF20u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808CFF48u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CFF64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 596);
    R(4) = 0x80940000u;
    R(4) = R(4) - 15140;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808CFF80u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    BL(0x808CFF8Cu, hle_fn_2_162BC0);
    R(3) = R(30);
    BL(0x808CFF94u, hle_fn_2_162A00);
    R(3) = R(30);
    R(4) = R(30) + 428;
    BL(0x808CFFA0u, hle_fn_2_162A10);
    R(3) = 1;
}

/* 0x808CFFC0: daWmDokanRoute_c::draw (vtable 0x80982BF0 + 0x2C) */
static void dr_draw(GM_CTX) {
    I2_FN(0x808CFFC0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808CFFDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808CFFF0: daWmDokanRoute_c::doDelete (vtable 0x80982BF0 + 0x14) */
static void dr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D0000: (by use) */
static void dr_162850(GM_CTX) {
    I2_FN(0x808D0000u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(25, R(3));
    NV_R(31, (R(31) + 10928));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808D003Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 288;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 304;
    R(3) = R(3) + 4;
    BL(0x808D0054u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(25) + 424, R(3));
    R(3) = R(25) + 424;
    R(4) = R(31) + 304;
    BL(0x808D0064u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(25) + 428;
    R(4) = sp + 8;
    R(5) = R(25) + 396;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D0088u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(29, (R(31) + 280));
    NV_R(27, 0x80940000u);
    R(4) = gm_u32(R(29) + 0);
    NV_R(28, (R(25) + 492));
    NV_R(27, (R(27) - 15128));
    NV_R(26, (R(25) + 548));
    R(3) = R(25) + 424;
    NV_R(31, 0x80940000u);
    BL(0x808D00ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(28);
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(30));
    R(6) = R(25) + 396;
    R(7) = 0;
    BL(0x808D00CCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(27) + 0);
    R(3) = R(28);
    gm_set_u8(R(25) + 544, R(0));
    LFS(1, R(31) - 15124);
    BL(0x808D00E0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 15124);
    R(3) = R(28);
    BL(0x808D00ECu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = gm_u32(R(29) + 0);
    R(3) = R(25) + 424;
    BL(0x808D00F8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(26);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(30));
    R(6) = R(25) + 396;
    R(7) = 0;
    R(8) = 1;
    BL(0x808D011Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(4) = gm_u32(R(27) + 0);
    R(3) = R(26);
    R(5) = 0;
    BL(0x808D012Cu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) - 15124);
    R(3) = R(26);
    R(4) = 0;
    BL(0x808D013Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) - 15124);
    R(3) = R(26);
    R(4) = 0;
    BL(0x808D014Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(25) + 428);
    R(3) = R(25) + 428;
    R(4) = R(28);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D0164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + 428);
    R(3) = R(25) + 428;
    R(4) = R(26);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D017Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(25) + 428;
    BL(0x808D0184u, fn_800F2A10);
    R(3) = R(25) + 396;
    BL(0x808D018Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808D01B0: (by use) */
static void dr_162a00(GM_CTX) {
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808D01C0: (by use) */
static void dr_162a10(GM_CTX) {
    I2_FN(0x808D01C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808D0214u, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808D0240u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x808D024Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + 220;
    BL(0x808D0258u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808D0264u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D0280: (by use) */
static void dr_162ad0(GM_CTX) {
    I2_FN(0x808D0280u);
    NV_R(31, R(3));
    BL(0x808D0298u, hle_fn_2_162BC0);
    R(3) = R(31);
    BL(0x808D02A0u, hle_fn_2_162D80);
    R(4) = 0x80980000u;
    R(3) = R(31);
    LFS(0, R(4) + 11044);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    BL(0x808D02BCu, hle_fn_2_162B20);
}

/* 0x808D02D0: (by use) */
static void dr_162b20(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 596, R(0));
}

/* 0x808D02E0: (by use) a state (the member pointer at 0x8093C4DC) */
static void dr_state0(GM_CTX) {
}

/* 0x808D02F0: daWmDokanRoute_c::processCutsceneCommand (vtable 0x80982BF0 + 0x60) */
static void dr_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D02F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0 && CMPS(R(4), 2) == 0) {
            BL(0x808D0328u, hle_fn_2_162EC0);
        }
        if (CMPS(R(31), 2) == 0) {
            R(3) = R(30);
            BL(0x808D0338u, hle_fn_2_162FA0);
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D0350u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808D0370: (by use) */
static void dr_162bc0(GM_CTX) {
    I2_FN(0x808D0370u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(5) = 0x80370000u;
    R(7) = 0x80940000u;
    R(6) = R(6) + 11044;
    R(4) = R(5) + 32236;
    R(7) = R(7) - 15152;
    LFS(31, R(7) + 28);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    LFS(5, R(3) + 616);
    R(0) = R(0) & 0xFFu;
    LFS(3, R(3) + 612);
    R(0) = (uint32_t)((int32_t)R(0) * 24);
    LFS(1, R(3) + 608);
    R(6) = R(6) + R(0);
    LFS(4, R(6) + 12);
    LFS(2, R(6) + 8);
    LFS(0, R(6) + 4);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d + ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 180, 4);
    STFS(R(3) + 172, 0);
    STFS(R(3) + 176, 2);
    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 26);
    LFS(1, R(4) + 8);
    LFS(3, R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(5, R(5) + 32236);
    STFS(sp + 32, 0);
    STFS(sp + 36, 2);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    STFS(sp + 48, 3);
    STFS(sp + 52, 1);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) == 0) {
                    R(4) = 0x80370000u;
                    R(3) = R(4) + 32212;
                    LFS(0, R(4) + 32212);
                    LFS(2, R(3) + 8);
                    LFS(1, R(3) + 4);
                    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    ctx->f[3].u = ctx->f[2].u ^ 0x8000000000000000ull;
                    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    STFS(sp + 8, 0);
                    ctx->f[2].d = frsp(ctx->f[0].d);
                    ctx->f[0].d = frsp(ctx->f[3].d);
                    STFS(sp + 12, 1);
                    ctx->f[1].d = frsp(ctx->f[1].d);
                    STFS(sp + 16, 3);
                    STFS(sp + 44, 2);
                    STFS(sp + 48, 1);
                    STFS(sp + 52, 0);
                }
            } else {
                R(4) = 0x80370000u;
                R(3) = R(4) + 32212;
                LFS(2, R(4) + 32212);
                LFS(1, R(3) + 4);
                LFS(0, R(3) + 8);
                STFS(sp + 44, 2);
                STFS(sp + 48, 1);
                STFS(sp + 52, 0);
            }
        } else {
            ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(31, R(7) + 36);
            ctx->f[3].u = ctx->f[3].u ^ 0x8000000000000000ull;
            ctx->f[2].u = ctx->f[5].u ^ 0x8000000000000000ull;
            STFS(sp + 28, 0);
            ctx->f[0].d = frsp(ctx->f[0].d);
            ctx->f[1].d = frsp(ctx->f[3].d);
            STFS(sp + 20, 2);
            ctx->f[2].d = frsp(ctx->f[2].d);
            STFS(sp + 24, 3);
            STFS(sp + 44, 2);
            STFS(sp + 48, 1);
            STFS(sp + 52, 0);
        }
    } else {
        STFS(sp + 44, 5);
        LFS(31, R(7) + 32);
        STFS(sp + 48, 3);
        STFS(sp + 52, 1);
    }
    LFS(1, sp + 44);
    LFS(2, sp + 52);
    BL(0x808D04F4u, hle_fn_801611C0);
    ctx->f[1].u = ctx->f[31].u;
    gm_set_u16(R(31) + 258, R(3));
    R(4) = 0;
    gm_set_u16(R(31) + 264, R(3));
    R(3) = R(31) + 548;
    BL(0x808D050Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x808D0530: (by use) */
static void dr_162d80(GM_CTX) {
    I2_FN(0x808D0530u);
    R(4) = 0x80980000u;
    R(4) = R(4) + 11008;
    NV_R(28, R(3));
    R(5) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    NV_R(31, R(5) & 0xFFu);
    R(3) = gm_u32(R(4) + R(0));
    BL(0x808D0574u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    R(4) = 0x80940000u;
    R(6) = 0x80430000u;
    R(4) = R(4) - 15152;
    R(5) = 0x80940000u;
    R(0) = gm_u8(R(4) + R(31));
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(6) - 24708));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(31, R(5) - 15124);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 0x80430000u);
            R(4) = R(29);
            R(3) = gm_u8(R(31) - 23987);
            BL(0x808D05F8u, hle_IsCourseUraClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0 && (R(3) = gm_u8(R(31) - 23987), R(4) = R(29), R(5) = gm_u32(R(30) + 68), BL(0x808D0610u, hle_IsCourseFirstUraClear__6dWmLibFiii), CMPS(R(3), 0) == 0)) {
                R(3) = R(28);
                BL(0x808D0620u, hle_fn_2_163170);
                ctx->f[31].u = ctx->f[1].u;
            }
        }
    } else {
        NV_R(31, 0x80430000u);
        R(4) = R(29);
        R(3) = gm_u8(R(31) - 23987);
        BL(0x808D05B8u, hle_IsCourseOmoteClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0 && (R(3) = gm_u8(R(31) - 23987), R(4) = R(29), R(5) = gm_u32(R(30) + 68), BL(0x808D05D0u, hle_IsCourseFirstOmoteClear__6dWmLibFiii), CMPS(R(3), 0) == 0)) {
            R(3) = R(28);
            BL(0x808D05E0u, hle_fn_2_163170);
            ctx->f[31].u = ctx->f[1].u;
        }
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 492;
    BL(0x808D0630u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(28) + 492;
    LFS(1, R(4) - 15124);
    BL(0x808D0640u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808D0670: (by use) */
static void dr_162ec0(GM_CTX) {
    I2_FN(0x808D0670u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + 4);
    R(4) = 0x80980000u;
    R(4) = R(4) + 11008;
    NV_R(31, R(3));
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    NV_R(30, R(5) & 0xFFu);
    R(3) = gm_u32(R(4) + R(0));
    BL(0x808D06A4u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    R(4) = 0x80940000u;
    R(5) = 0x80430000u;
    R(4) = R(4) - 15152;
    NV_R(29, gm_u32(R(5) - 24708));
    NV_R(28, gm_u8(R(4) + R(30)));
    R(0) = 0;
    gm_set_u32(R(31) + 604, R(0));
    NV_R(27, R(3));
    if ((CMPS(R(28), 0) != 0 && (R(3) = 0x80430000u, R(5) = gm_u32(R(29) + 68), R(3) = gm_u8(R(3) - 23987), R(4) = R(27), BL(0x808D06E0u, hle_IsCourseFirstOmoteClear__6dWmLibFiii), CMPS(R(3), 0) != 0)) || (CMPS(R(28), 0) == 0 && (R(3) = 0x80430000u, R(5) = gm_u32(R(29) + 68), R(3) = gm_u8(R(3) - 23987), R(4) = R(27), BL(0x808D0704u, hle_IsCourseFirstUraClear__6dWmLibFiii), CMPS(R(3), 0) != 0))) {
        R(3) = (uint32_t)((int32_t)R(30) * 24);
        R(4) = 0x80980000u;
        R(0) = 1;
        R(4) = R(4) + 11044;
        R(3) = R(4) + R(3);
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 20);
        gm_set_u32(R(31) + 600, R(3));
        gm_set_u32(R(31) + 604, R(0));
    }
    R(11) = sp + 32;
}

/* 0x808D0750: (by use) */
static void dr_162fa0(GM_CTX) {
    I2_FN(0x808D0750u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 604);
    R(0) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(0) & 0xFFu);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 1) != 0) {
            if (CMPS(R(4), 2) != 0) {
                if (CMPS(R(4), 3) != 0) {
                    if (CMPS(R(4), 4) == 0) {
                        R(4) = 0x80940000u;
                        R(3) = R(3) + 492;
                        LFS(1, R(4) - 15124);
                        BL(0x808D08E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D08FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                } else {
                    R(5) = gm_u32(R(3) + 600);
                    if (CMPS(R(5), 0) > 0) {
                        R(0) = (uint32_t)((int32_t)R(31) * 24);
                        R(4) = 0x80980000u;
                        R(7) = R(5) - 1;
                        gm_set_u32(R(3) + 600, R(7));
                        R(4) = R(4) + 11044;
                        R(8) = R(4) + R(0);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(8) + 24);
                        if (CMPS(R(7), R(0)) <= 0) {
                            R(5) = 0x43300000u;
                            R(6) = R(0) ^ 0x80000000u;
                            R(0) = R(7) ^ 0x80000000u;
                            R(7) = 0x80940000u;
                            gm_set_u32(sp + 12, R(6));
                            R(4) = 0x80940000u;
                            { uint32_t ea_ = R(7) - 15112; ctx->f[5].u = ld64(base, ea_); }
                            R(3) = R(3) + 492;
                            gm_set_u32(sp + 8, R(5));
                            LFS(1, R(4) - 15116);
                            { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(sp + 20, R(0));
                            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[5].d);
                            LFS(0, R(8) + 16);
                            gm_set_u32(sp + 16, R(5));
                            { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                            gm_set_u32(sp + 28, R(6));
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[5].d);
                            gm_set_u32(sp + 24, R(5));
                            { uint32_t ea_ = sp + 24; ctx->f[2].u = ld64(base, ea_); }
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[5].d);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
                            BL(0x808D08C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        }
                    } else {
                        R(0) = 4;
                        gm_set_u32(R(3) + 604, R(0));
                    }
                }
            } else {
                R(3) = 0x80430000u;
                R(5) = R(29) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 45;
                R(6) = 1;
                BL(0x808D07F4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                NV_R(30, (uint32_t)((int32_t)R(31) * 24));
                NV_R(31, 0x80980000u);
                R(3) = R(29) + 492;
                NV_R(31, (R(31) + 11044));
                R(4) = R(31) + R(30);
                LFS(1, R(4) + 16);
                BL(0x808D0810u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = R(31) + R(30);
                R(0) = 3;
                R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 20);
                R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 22);
                R(3) = R(3) - R(4);
                gm_set_u32(R(29) + 600, R(3));
                gm_set_u32(R(29) + 604, R(0));
            }
        } else {
            R(4) = gm_u32(R(3) + 600);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 600, R(0));
            } else {
                R(0) = 2;
                gm_set_u32(R(3) + 604, R(0));
            }
        }
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D07B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808D0920: (by use) */
static void dr_163170(GM_CTX) {
    GM_FN(0x808D0920u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x43300000u;
    R(5) = 0x80980000u;
    R(4) = 0x80940000u;
    R(0) = R(0) & 0xFFu;
    { uint32_t ea_ = R(4) - 15112; ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)((int32_t)R(0) * 24);
    R(5) = R(5) + 11044;
    gm_set_u32(sp + 8, R(3));
    R(7) = R(5) + R(0);
    gm_set_u32(sp + 16, R(3));
    R(8) = (uint32_t)(int16_t)gm_u16(R(7) + 24);
    R(3) = 0;
    R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 20);
    R(4) = R(8) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    R(5) = (uint32_t)(int16_t)gm_u16(R(7) + 22);
    cr_cmp_s(ctx, 1, (int32_t)R(8), 0);
    { uint32_t ea_ = sp + 16; ctx->f[1].u = ld64(base, ea_); }
    R(4) = R(5) - R(6);
    LFS(0, R(7) + 16);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(4));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(8), 8);
        R(7) = R(8) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4) && (R(4) = 0x80000000u, R(4) = R(4) - 2, CMPS(R(8), R(4)) <= 0)) {
                R(5) = 1;
            }
            if (CMPS(R(5), 0) != 0) {
                R(5) = 0x80980000u;
                R(4) = R(7) + 7;
                R(5) = R(5) + 11044;
                R(6) = 0x80940000u;
                R(8) = R(5) + R(0);
                R(4) = rotl32(R(4), 29) & 0x1FFFFFFFu;
                R(9) = (uint32_t)(int16_t)gm_u16(R(8) + 24);
                R(5) = 0x80940000u;
                { uint32_t ea_ = R(6) - 15112; ctx->f[5].u = ld64(base, ea_); }
                R(11) = R(9) ^ 0x80000000u;
                LFS(4, R(5) - 15116);
                LFS(3, R(8) + 16);
                ctx->ctr = R(4);
                if (CMPS(R(7), 0) > 0) {
                    for (;;) {
                        gm_set_u32(sp + 20, R(11));
                        R(5) = R(3) ^ 0x80000000u;
                        R(4) = R(3) + 1;
                        R(9) = R(3) + 2;
                        gm_set_u32(sp + 12, R(5));
                        R(10) = R(4) ^ 0x80000000u;
                        { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                        R(8) = R(3) + 3;
                        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                        R(7) = R(3) + 4;
                        gm_set_u32(sp + 20, R(11));
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[2].d - ctx->f[5].d);
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[0].d - ctx->f[5].d);
                        R(6) = R(3) + 5;
                        { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
                        R(5) = R(3) + 6;
                        gm_set_u32(sp + 12, R(10));
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[8].d / ctx->f[7].d);
                        { uint32_t ea_ = sp + 8; ctx->f[6].u = ld64(base, ea_); }
                        R(9) = R(9) ^ 0x80000000u;
                        gm_set_u32(sp + 20, R(11));
                        R(4) = R(3) + 7;
                        R(8) = R(8) ^ 0x80000000u;
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[5].d);
                        { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
                        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[6].d - ctx->f[5].d);
                        gm_set_u32(sp + 12, R(9));
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[0].d - ctx->f[5].d);
                        R(7) = R(7) ^ 0x80000000u;
                        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                        ctx->f[11].d = ctx->ps1[11] = frsp(ctx->f[6].d / ctx->f[2].d);
                        gm_set_u32(sp + 20, R(11));
                        R(6) = R(6) ^ 0x80000000u;
                        R(5) = R(5) ^ 0x80000000u;
                        R(4) = R(4) ^ 0x80000000u;
                        { uint32_t ea_ = sp + 16; ctx->f[9].u = ld64(base, ea_); }
                        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[0].d - ctx->f[5].d);
                        gm_set_u32(sp + 12, R(8));
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[4].d - ctx->f[7].d);
                        R(3) = R(3) + 8;
                        { uint32_t ea_ = sp + 8; ctx->f[12].u = ld64(base, ea_); }
                        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[9].d - ctx->f[5].d);
                        ctx->f[13].d = ctx->ps1[13] = frsp(ctx->f[10].d / ctx->f[8].d);
                        gm_set_u32(sp + 20, R(11));
                        { uint32_t ea_ = sp + 16; ctx->f[6].u = ld64(base, ea_); }
                        gm_set_u32(sp + 12, R(7));
                        gm_set_u32(sp + 20, R(11));
                        { uint32_t ea_ = sp + 16; ctx->f[10].u = ld64(base, ea_); }
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[7].d * ctx->f[3].d);
                        { uint32_t ea_ = sp + 8; ctx->f[7].u = ld64(base, ea_); }
                        ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[12].d - ctx->f[5].d);
                        gm_set_u32(sp + 20, R(11));
                        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[4].d - ctx->f[13].d);
                        { uint32_t ea_ = sp + 16; ctx->f[8].u = ld64(base, ea_); }
                        gm_set_u32(sp + 12, R(6));
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[11].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
                        { uint32_t ea_ = sp + 8; ctx->f[11].u = ld64(base, ea_); }
                        ctx->f[13].d = ctx->ps1[13] = frsp(ctx->f[7].d - ctx->f[5].d);
                        ctx->f[12].d = ctx->ps1[12] = frsp(ctx->f[6].d - ctx->f[5].d);
                        gm_set_u32(sp + 20, R(11));
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[3].d);
                        gm_set_u32(sp + 12, R(5));
                        ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[30].d / ctx->f[31].d);
                        { uint32_t ea_ = sp + 16; ctx->f[6].u = ld64(base, ea_); }
                        { uint32_t ea_ = sp + 8; ctx->f[9].u = ld64(base, ea_); }
                        gm_set_u32(sp + 12, R(4));
                        { uint32_t ea_ = sp + 8; ctx->f[7].u = ld64(base, ea_); }
                        ctx->f[12].d = ctx->ps1[12] = frsp(ctx->f[13].d / ctx->f[12].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[29].d * ctx->f[3].d);
                        ctx->f[11].d = ctx->ps1[11] = frsp(ctx->f[11].d - ctx->f[5].d);
                        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[10].d - ctx->f[5].d);
                        ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[9].d - ctx->f[5].d);
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[8].d - ctx->f[5].d);
                        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[11].d / ctx->f[10].d);
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[9].d / ctx->f[8].d);
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[7].d - ctx->f[5].d);
                        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[6].d - ctx->f[5].d);
                        ctx->f[13].d = ctx->ps1[13] = frsp(ctx->f[4].d - ctx->f[30].d);
                        ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[4].d - ctx->f[10].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[7].d / ctx->f[6].d);
                        ctx->f[12].d = ctx->ps1[12] = frsp(ctx->f[4].d - ctx->f[12].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[0].d);
                        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[13].d * ctx->f[3].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
                        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[4].d - ctx->f[8].d);
                        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[12].d * ctx->f[3].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[10].d);
                        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[9].d * ctx->f[3].d);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[8].d * ctx->f[3].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[7].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[6].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                            continue;
                        }
                        break;
                    }
                }
            }
        }
        R(6) = 0x80980000u;
        R(5) = 0x80940000u;
        R(6) = R(6) + 11044;
        R(4) = 0x80940000u;
        R(6) = R(6) + R(0);
        { uint32_t ea_ = R(5) - 15112; ctx->f[5].u = ld64(base, ea_); }
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 24);
        LFS(3, R(4) - 15116);
        R(0) = R(5) - R(3);
        R(4) = R(5) ^ 0x80000000u;
        LFS(2, R(6) + 16);
        ctx->ctr = R(0);
        if (CMPS(R(3), R(5)) < 0) {
            for (;;) {
                R(0) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                R(3) = R(3) + 1;
                gm_set_u32(sp + 20, R(4));
                { uint32_t ea_ = sp + 8; ctx->f[4].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[5].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[5].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d / ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->ctr--;
                if (!(ctx->ctr != 0)) {
                    break;
                } else {
                    GM_LOOP();
                    continue;
                }
            }
        }
    }
}

/* 0x808D0C30: the unit's static init */
static void dr_sinit(GM_CTX) {
    I2_FN(0x808D0C30u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808D0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 10944;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15152));
    R(4) = R(4) + 3456;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 48);
    NV_R(30, (R(30) + 1488));
    LFS(1, R(31) + 52);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 56);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 80, 2);
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D0CA0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(0, R(31) + 28);
        R(3) = R(3) + 11044;
        R(0) = 1;
        STFS(sp + 68, 0);
        STFS(sp + 72, 0);
        STFS(sp + 76, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        STFS(R(3) + 12, 0);
        STFS(sp + 56, 0);
        STFS(sp + 60, 0);
        STFS(sp + 64, 0);
        STFS(R(3) + 28, 0);
        STFS(R(3) + 32, 0);
        STFS(R(3) + 36, 0);
        STFS(sp + 44, 0);
        STFS(sp + 48, 0);
        STFS(sp + 52, 0);
        STFS(R(3) + 52, 0);
        STFS(R(3) + 56, 0);
        STFS(R(3) + 60, 0);
        STFS(sp + 32, 0);
        STFS(sp + 36, 0);
        STFS(sp + 40, 0);
        STFS(R(3) + 76, 0);
        STFS(R(3) + 80, 0);
        STFS(R(3) + 84, 0);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        STFS(R(3) + 100, 0);
        STFS(R(3) + 104, 0);
        STFS(R(3) + 108, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 124, 0);
        STFS(R(3) + 128, 0);
        STFS(R(3) + 132, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808D0D80: the unit's static destroy */
static void dr_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 10944;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D0DA0: daWmGhost_c build (profile WM_GHOST, 641): new daWmGhost_c */
static void gh_build(GM_CTX) {
    I2_FN(0x808D0DA0u);
    R(3) = 984;
    BL(0x808D0DB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D0DC0u, hle_fn_2_163620);
    }
}

/* 0x808D0DD0: daWmGhost_c::daWmGhost_c() */
static void gh_ctor(GM_CTX) {
    I2_FN(0x808D0DD0u);
    NV_R(29, R(3));
    BL(0x808D0DF0u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 11784;
    gm_set_u32(R(29) + 388, R(0));
    R(3) = R(29) + 396;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808D0E0Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(29) + 424;
    BL(0x808D0E14u, hle_fn_8016A2F0);
    NV_R(30, 0x80860000u);
    NV_R(31, 0x807C0000u);
    R(3) = R(29) + 436;
    R(6) = 56;
    R(4) = R(30) - 10512;
    R(5) = R(31) - 30464;
    R(7) = 6;
    BL(0x808D0E34u, __construct_array_802DC9A0);
    R(4) = 0x80170000u;
    R(5) = 0x80170000u;
    R(3) = R(29) + 772;
    R(6) = 12;
    R(4) = R(4) - 23824;
    R(5) = R(5) - 23744;
    R(7) = 3;
    BL(0x808D0E54u, __construct_array_802DC9A0);
    R(3) = R(29) + 808;
    R(4) = R(30) - 10512;
    R(5) = R(31) - 30464;
    R(6) = 56;
    R(7) = 3;
    BL(0x808D0E6Cu, __construct_array_802DC9A0);
    R(3) = R(29);
}

/* 0x808D0E90: daWmGhost_c::dtor (vtable 0x80982E08 + 0x48) */
static void gh_dtor(GM_CTX) {
    I2_FN(0x808D0E90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        NV_R(31, 0x807C0000u);
        R(5) = 56;
        R(4) = R(31) - 30464;
        R(6) = 3;
        R(3) = R(3) + 808;
        BL(0x808D0ED0u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(29) + 772;
        R(4) = R(4) - 23744;
        R(5) = 12;
        R(6) = 3;
        BL(0x808D0EE8u, __destroy_arr_802DCA98);
        R(3) = R(29) + 436;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 6;
        BL(0x808D0EFCu, __destroy_arr_802DCA98);
        R(3) = R(29) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808D0F08u, hle_fn_8016A340);
        R(3) = R(29) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808D0F14u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(29) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D0F2Cu, hle_fn_8016A340);
            R(3) = R(29) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D0F38u, hle_fn_8016A780);
            R(3) = R(29);
            R(4) = 0;
            BL(0x808D0F44u, hle_fn_800F2770);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808D0F54u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x808D0F80: daWmGhost_c::create (vtable 0x80982E08 + 0x8) */
static void gh_create(GM_CTX) {
    I2_FN(0x808D0F80u);
    NV_R(31, R(3));
    BL(0x808D0F98u, hle_fn_2_163910);
    R(3) = R(31);
    BL(0x808D0FA0u, hle_fn_2_163B00);
    R(3) = R(31);
    BL(0x808D0FA8u, hle_fn_2_163A50);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 1;
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15084);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
}

/* 0x808D0FF0: daWmGhost_c::execute (vtable 0x80982E08 + 0x20) */
static void gh_execute(GM_CTX) {
    I2_FN(0x808D0FF0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808D1018u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D1034u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808D1048u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D105Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808D1064u, hle_fn_2_163A50);
    R(3) = 1;
}

/* 0x808D1080: daWmGhost_c::draw (vtable 0x80982E08 + 0x2C) */
static void gh_draw(GM_CTX) {
    I2_FN(0x808D1080u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D109Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808D10B0: daWmGhost_c::doDelete (vtable 0x80982E08 + 0x14) */
static void gh_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D10C0: (by use) */
static void gh_163910(GM_CTX) {
    I2_FN(0x808D10C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(31, (R(31) + 11512));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808D10FCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 232;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 248;
    R(3) = R(3) + 4;
    BL(0x808D1114u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = R(31) + 248;
    BL(0x808D1124u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(24) + 424;
    R(4) = sp + 8;
    R(5) = R(24) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D1148u, hle_fn_8016A3A0);
    NV_R(27, 0x80940000u);
    NV_R(29, (R(31) + 208));
    NV_R(26, R(24));
    NV_R(28, (R(24) + 436));
    NV_R(27, (R(27) - 15080));
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = sp + 20;
        BL(0x808D1170u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(30));
        R(6) = R(24) + 396;
        R(7) = 0;
        BL(0x808D1190u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 488, R(0));
        LFS(1, R(31) - 15056);
        BL(0x808D11A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 15056);
        R(3) = R(28);
        BL(0x808D11B0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(25, (R(25) + 1));
        NV_R(28, (R(28) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 6);
        NV_R(27, (R(27) + 4));
        NV_R(26, (R(26) + 56));
        NV_R(29, (R(29) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(24) + 424;
    BL(0x808D11D4u, hle_fn_800F2A20);
    R(3) = R(24) + 396;
    BL(0x808D11DCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808D1200: (by use) */
static void gh_163a50(GM_CTX) {
    I2_FN(0x808D1200u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808D124Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808D1278u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808D1284u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808D1290u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808D129Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D12B0: (by use) */
static void gh_163b00(GM_CTX) {
    I2_FN(0x808D12B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(30, gm_u32(R(4) - 24148));
    R(4) = (uint32_t)-1;
    NV_R(29, gm_u32(R(5) - 24160));
    R(0) = 0;
    NV_R(27, R(3));
    NV_R(28, 0);
    gm_set_u32(R(3) + 980, R(4));
    gm_set_u8(R(3) + 976, R(0));
    BL(0x808D12F0u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(27);
        NV_R(28, 1);
        BL(0x808D1304u, hle_fn_800FD820);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x3u) > 0) {
            if (CMPS(R(3), 6) != 0) {
                if (CMPS(R(3), 7) != 0) {
                    if (CMPS(R(3), 0) == 0 || CMPS(R(3), 8) == 0) {
                        R(3) = R(27);
                        BL(0x808D13CCu, hle_fn_800FD880);
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = 1;
                            gm_set_u8(R(27) + 976, R(0));
                            R(3) = R(27) + 424;
                            R(4) = R(27) + 436;
                            R(12) = gm_u32(R(27) + 424);
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D13F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(3) = 0x80940000u;
                            LFS(1, R(27) + 476);
                            LFS(0, R(3) - 15052);
                            R(3) = R(27) + 436;
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                            BL(0x808D140Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                        }
                    }
                } else {
                    R(12) = gm_u32(R(27) + 424);
                    R(3) = R(27) + 424;
                    R(4) = R(27) + 436;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D13A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = 0x80940000u;
                    R(3) = R(27) + 436;
                    LFS(1, R(4) - 15056);
                    BL(0x808D13B8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 13;
                    gm_set_u32(R(27) + 980, R(0));
                }
            } else {
                R(3) = R(27);
                BL(0x808D133Cu, hle_fn_800FD880);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 14;
                    gm_set_u32(R(27) + 980, R(0));
                } else {
                    R(0) = 15;
                    gm_set_u32(R(27) + 980, R(0));
                }
                R(12) = gm_u32(R(27) + 424);
                R(3) = R(27) + 424;
                R(4) = R(27) + 548;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808D1370u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(31, 0x80940000u);
                R(3) = R(27) + 548;
                LFS(1, R(31) - 15056);
                BL(0x808D1380u, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(1, R(31) - 15056);
                R(3) = R(27) + 548;
                BL(0x808D138Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            }
        } else {
            R(12) = gm_u32(R(27) + 424);
            R(3) = R(27) + 424;
            R(4) = R(27) + 436;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D13A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80940000u;
            R(3) = R(27) + 436;
            LFS(1, R(4) - 15056);
            BL(0x808D13B8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = 13;
            gm_set_u32(R(27) + 980, R(0));
        }
        R(3) = R(27);
        BL(0x808D1414u, hle_fn_800FD960);
        if (CMPS(R(3), 0) == 0 && (R(3) = R(27), BL(0x808D1424u, hle_fn_800FD980), CMPS(R(3), 0) == 0)) {
            NV_R(28, 0);
        }
    } else {
        R(3) = R(27);
        BL(0x808D143Cu, hle_fn_800FD820);
        if (CMPS(R(3), 1) == 0) {
            R(0) = 14;
            gm_set_u32(R(27) + 980, R(0));
            R(3) = R(27) + 424;
            R(4) = 0;
            BL(0x808D1458u, hle_fn_80168520);
            R(12) = gm_u32(R(27) + 424);
            R(3) = R(27) + 424;
            R(4) = R(27) + 548;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D1470u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, 0x80940000u);
            R(3) = R(27) + 548;
            LFS(1, R(31) - 15056);
            BL(0x808D1480u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(31) - 15056);
            R(3) = R(27) + 548;
            BL(0x808D148Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(28, 2);
        }
    }
    R(4) = R(27);
    R(5) = R(28);
    R(6) = R(27) + 172;
    R(3) = 688;
    R(7) = 0;
    BL(0x808D14A8u, hle_fn_800F2A00);
    R(4) = gm_u32(R(27) + 980);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(30);
        R(5) = R(27);
        R(6) = R(29);
        R(7) = 200;
        BL(0x808D14C8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
    R(11) = sp + 32;
}

/* 0x808D14E0: daWmGhost_c::processCutsceneCommand (vtable 0x80982E08 + 0x60) */
static void gh_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D14E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 15088));
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808D151Cu, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, R(0));
        } else {
            if (CMPS(R(29), 0) != 0) {
                if (CMPS(R(28), 95) != 0) {
                    if (CMPS(R(28), 21) != 0) {
                        if (CMPS(R(28), 23) != 0) {
                            if (CMPS(R(28), 22) != 0) {
                                if (CMPS(R(28), 24) != 0) {
                                    if (CMPS(R(28), 25) == 0) {
                                        R(3) = 0x80980000u;
                                        R(3) = R(3) + 11772;
                                        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                                        BL(0x808D17A8u, hle_OSReport);
                                        R(3) = R(31) + 424;
                                        R(4) = 0;
                                        BL(0x808D17B4u, hle_fn_80168520);
                                        R(12) = gm_u32(R(31) + 424);
                                        R(3) = R(31) + 424;
                                        R(4) = R(31) + 660;
                                        R(12) = gm_u32(R(12) + 24);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808D17CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        LFS(1, R(30) + 32);
                                        R(3) = R(31) + 660;
                                        BL(0x808D17D8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                        LFS(1, R(30) + 36);
                                        R(3) = R(31) + 660;
                                        BL(0x808D17E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                    }
                                } else {
                                    R(3) = R(31) + 424;
                                    R(4) = 0;
                                    BL(0x808D174Cu, hle_fn_80168520);
                                    R(12) = gm_u32(R(31) + 424);
                                    R(3) = R(31) + 424;
                                    R(4) = R(31) + 604;
                                    R(12) = gm_u32(R(12) + 24);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808D1764u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    LFS(1, R(30) + 32);
                                    R(3) = R(31) + 604;
                                    BL(0x808D1770u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                    LFS(1, R(30) + 36);
                                    R(3) = R(31) + 604;
                                    BL(0x808D177Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                    R(3) = 0x80430000u;
                                    R(5) = R(31) + 172;
                                    R(3) = gm_u32(R(3) - 23940);
                                    R(4) = 41;
                                    R(6) = 1;
                                    BL(0x808D1794u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                }
                            } else {
                                R(3) = R(31) + 424;
                                R(4) = 0;
                                BL(0x808D16F4u, hle_fn_80168520);
                                R(12) = gm_u32(R(31) + 424);
                                R(3) = R(31) + 424;
                                R(4) = R(31) + 548;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808D170Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(1, R(30) + 32);
                                R(3) = R(31) + 548;
                                BL(0x808D1718u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                LFS(1, R(30) + 36);
                                R(3) = R(31) + 548;
                                BL(0x808D1724u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(31) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 40;
                                R(6) = 1;
                                BL(0x808D173Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        } else {
                            R(3) = R(31) + 424;
                            R(4) = 0;
                            BL(0x808D169Cu, hle_fn_80168520);
                            R(12) = gm_u32(R(31) + 424);
                            R(3) = R(31) + 424;
                            R(4) = R(31) + 492;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D16B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            LFS(1, R(30) + 32);
                            R(3) = R(31) + 492;
                            BL(0x808D16C0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            LFS(1, R(30) + 36);
                            R(3) = R(31) + 492;
                            BL(0x808D16CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(31) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 41;
                            R(6) = 1;
                            BL(0x808D16E4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    } else {
                        R(0) = gm_u8(R(31) + 976);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = R(31) + 424;
                            R(4) = 0;
                            BL(0x808D1644u, hle_fn_80168520);
                            R(12) = gm_u32(R(31) + 424);
                            R(3) = R(31) + 424;
                            R(4) = R(31) + 436;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D165Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            LFS(1, R(30) + 40);
                            R(3) = R(31) + 436;
                            BL(0x808D1668u, hle_setUpdateRate__Q23m3d6banm_cFf);
                            LFS(1, R(30) + 32);
                            R(3) = R(31) + 436;
                            BL(0x808D1674u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(31) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 39;
                            R(6) = 1;
                            BL(0x808D168Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    }
                } else {
                    R(3) = R(31);
                    BL(0x808D1574u, hle_fn_800FD800);
                    if (CMPS(R(3), 4) == 0) {
                        R(3) = R(31);
                        BL(0x808D1584u, hle_fn_800FD820);
                        if (CMPS(R(3), 4) != 0 && (R(3) = R(31), BL(0x808D1594u, hle_fn_800FD820), CMPS(R(3), 7) != 0)) {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D1610u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(31) + 976, R(0));
                            R(3) = R(31) + 424;
                            R(4) = 0;
                            BL(0x808D15B0u, hle_fn_80168520);
                            R(12) = gm_u32(R(31) + 424);
                            R(3) = R(31) + 424;
                            R(4) = R(31) + 716;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D15C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            LFS(1, R(30) + 32);
                            R(3) = R(31) + 716;
                            BL(0x808D15D4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            LFS(1, R(30) + 36);
                            R(3) = R(31) + 716;
                            BL(0x808D15E0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(31) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 41;
                            R(6) = 1;
                            BL(0x808D15F8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    } else {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D1628u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            if (CMPS(R(28), 95) != 0) {
                if (CMPS(R(28), 21) != 0) {
                    if (CMPS(R(28), 23) != 0) {
                        if (CMPS(R(28), 22) != 0) {
                            if (CMPS(R(28), 24) != 0) {
                                if (CMPS(R(28), 25) != 0) {
                                    R(0) = 1;
                                    gm_set_u8(R(31) + 313, R(0));
                                } else {
                                    R(3) = R(31) + 660;
                                    BL(0x808D18C0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(0) = 1;
                                        gm_set_u8(R(31) + 976, R(0));
                                        gm_set_u8(R(31) + 313, R(0));
                                    }
                                }
                            } else {
                                R(3) = R(31) + 604;
                                BL(0x808D189Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = 0;
                                    R(0) = 1;
                                    gm_set_u8(R(31) + 976, R(3));
                                    gm_set_u8(R(31) + 313, R(0));
                                }
                            }
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(31) + 976, R(0));
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    } else {
                        R(3) = R(31) + 492;
                        BL(0x808D1868u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0;
                            R(0) = 1;
                            gm_set_u8(R(31) + 976, R(3));
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    }
                } else {
                    R(3) = R(31) + 436;
                    BL(0x808D183Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0 || (R(0) = gm_u8(R(31) + 976), CMPS(R(0), 0) != 0)) {
                        R(0) = 1;
                        gm_set_u8(R(31) + 976, R(0));
                        gm_set_u8(R(31) + 313, R(0));
                    }
                }
            } else {
                R(3) = R(31) + 716;
                BL(0x808D1820u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, R(0));
                }
            }
        }
    }
}

/* 0x808D1900: the unit's static init */
static void gh_sinit(GM_CTX) {
    I2_FN(0x808D1900u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15088;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 44);
    R(6) = R(6) + 11528;
    LFS(1, R(5) + 48);
    LFS(0, R(5) + 52);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 6544;
    R(5) = R(5) + 1512;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D1964u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1524, R(0));
}

/* 0x808D1990: the unit's static destroy */
static void gh_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 11528;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D19B0: daWmGrid_c build (profile WM_GRID, 665): new daWmGrid_c */
static void gr_build(GM_CTX) {
    I2_FN(0x808D19B0u);
    R(3) = 356;
    BL(0x808D19C4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D19D0u, hle_fn_2_164230);
    }
}

/* 0x808D19E0: daWmGrid_c::daWmGrid_c() */
static void gr_ctor(GM_CTX) {
    I2_FN(0x808D19E0u);
    NV_R(31, R(3));
    BL(0x808D19F8u, hle_fn_800F2710);
    R(4) = 0x80980000u;
    R(3) = R(31) + 312;
    R(4) = R(4) + 12112;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808D1A0Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 340;
    BL(0x808D1A14u, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808D1A30: daWmGrid_c::dtor (vtable 0x80982F50 + 0x48) */
static void gr_dtor(GM_CTX) {
    I2_FN(0x808D1A30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 340;
        BL(0x808D1A60u, hle_fn_8016A340);
        R(3) = R(30) + 312;
        R(4) = (uint32_t)-1;
        BL(0x808D1A6Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808D1A78u, hle_fn_800F2770);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D1A88u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D1AB0: daWmGrid_c::create (vtable 0x80982F50 + 0x8) */
static void gr_create(GM_CTX) {
    R(3) = 1;
}

/* 0x808D1AC0: daWmGrid_c::execute (vtable 0x80982F50 + 0x20) */
static void gr_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x808D1AD0: daWmGrid_c::draw (vtable 0x80982F50 + 0x2C) */
static void gr_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x808D1AE0: daWmGrid_c::doDelete (vtable 0x80982F50 + 0x14) */
static void gr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D1AF0: daWmGrid_c::(by use) virtual (vtable 0x80982F50 + 0x58) */
static void gr_vf58(GM_CTX) {
    R(3) = 0;
}

/* 0x808D1B00: the unit's static init */
static void gr_sinit(GM_CTX) {
    I2_FN(0x808D1B00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 15032;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 4);
    R(6) = R(6) + 12064;
    LFS(1, R(5) + 8);
    LFS(0, R(5) + 12);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 7056;
    R(5) = R(5) + 1528;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D1B64u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1540, R(0));
}

/* 0x808D1B90: the unit's static destroy */
static void gr_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 12064;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D1BB0: daWmHanachan_c build (profile WM_HANACHAN, 685): new daWmHanachan_c */
static void hc_build(GM_CTX) {
    I2_FN(0x808D1BB0u);
    R(3) = 3840;
    BL(0x808D1BC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D1BD0u, hle_fn_2_164430);
    }
}

/* 0x808D1BE0: daWmHanachan_c::daWmHanachan_c() */
static void hc_ctor(GM_CTX) {
    I2_FN(0x808D1BE0u);
    NV_R(29, R(3));
    BL(0x808D1C00u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(29) + 392;
    R(4) = R(4) + 12504;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808D1C14u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    R(4) = 0x80170000u;
    R(5) = 0x80170000u;
    gm_set_u32(R(29) + 420, R(31));
    R(3) = R(29) + 424;
    R(4) = R(4) - 25392;
    R(5) = R(5) - 25312;
    R(6) = 64;
    R(7) = 4;
    BL(0x808D1C3Cu, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(29) + 680;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 4;
    BL(0x808D1C5Cu, __construct_array_802DC9A0);
    gm_set_u32(R(29) + 904, R(31));
    R(3) = R(29) + 908;
    BL(0x808D1C68u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, (R(29) + 972));
    R(3) = R(30);
    BL(0x808D1C74u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(4) = 0x80170000u;
    R(3) = R(3) + 5416;
    R(5) = 0x80170000u;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 1028;
    R(4) = R(4) - 23824;
    R(5) = R(5) - 23744;
    R(6) = 12;
    R(7) = 5;
    BL(0x808D1CA0u, __construct_array_802DC9A0);
    R(4) = 0x80770000u;
    R(5) = 0x80770000u;
    R(3) = R(29) + 1156;
    R(6) = 12;
    R(4) = R(4) - 2784;
    R(5) = R(5) - 3184;
    R(7) = 200;
    BL(0x808D1CC0u, __construct_array_802DC9A0);
    R(4) = 0x808D0000u;
    R(5) = 0x808D0000u;
    gm_set_u32(R(29) + 3556, R(31));
    R(3) = R(29) + 3560;
    R(4) = R(4) + 7440;
    R(5) = R(5) + 7456;
    R(6) = 56;
    R(7) = 5;
    BL(0x808D1CE4u, __construct_array_802DC9A0);
    R(3) = R(29);
}

/* 0x808D1D10: (by use) */
static void hc_164560(GM_CTX) {
}

/* 0x808D1D20: (by use) */
static void hc_164570(GM_CTX) {
    I2_FN(0x808D1D20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808D1D48u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808D1D60: daWmHanachan_c::dtor (vtable 0x809830D8 + 0x48) */
static void hc_dtor(GM_CTX) {
    I2_FN(0x808D1D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x808D0000u;
        R(5) = 56;
        R(4) = R(4) + 7456;
        R(6) = 5;
        R(3) = R(3) + 3560;
        BL(0x808D1D9Cu, __destroy_arr_802DCA98);
        R(4) = 0x80770000u;
        R(3) = R(30) + 1156;
        R(4) = R(4) - 3184;
        R(5) = 12;
        R(6) = 200;
        BL(0x808D1DB4u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(30) + 1028;
        R(4) = R(4) - 23744;
        R(5) = 12;
        R(6) = 5;
        BL(0x808D1DCCu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x3CCu; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808D1DDCu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 908;
        R(4) = (uint32_t)-1;
        BL(0x808D1DE8u, hle___dt__Q23m3d5mdl_cFv);
        R(4) = 0x807C0000u;
        R(3) = R(30) + 680;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 4;
        BL(0x808D1E00u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(30) + 424;
        R(4) = R(4) - 25312;
        R(5) = 64;
        R(6) = 4;
        BL(0x808D1E18u, __destroy_arr_802DCA98);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808D1E24u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D1E38u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D1E44u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D1E50u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D1E60u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D1E80: daWmHanachan_c::create (vtable 0x809830D8 + 0x8) */
static void hc_create(GM_CTX) {
    I2_FN(0x808D1E80u);
    NV_R(31, R(3));
    BL(0x808D1E98u, hle_fn_2_164890);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 15016);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D1EC4u, hle_fn_2_164CE0);
    R(3) = R(31);
    BL(0x808D1ECCu, hle_fn_2_164B60);
    R(3) = 1;
}

/* 0x808D1EF0: daWmHanachan_c::execute (vtable 0x809830D8 + 0x20) */
static void hc_execute(GM_CTX) {
    I2_FN(0x808D1EF0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808D1F18u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D1F34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1148);
    R(4) = 0x80940000u;
    R(4) = R(4) - 15012;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808D1F50u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    BL(0x808D1F5Cu, hle_fn_2_165840);
    R(3) = R(30);
    BL(0x808D1F64u, hle_fn_2_164AE0);
    R(3) = R(30);
    BL(0x808D1F6Cu, hle_fn_2_164B60);
    R(4) = 0x80980000u;
    R(3) = R(30);
    R(4) = R(4) + 12272;
    LFS(1, R(4) + 84);
    LFS(2, R(4) + 88);
    BL(0x808D1F84u, hle_fn_2_165970);
    R(3) = 1;
}

/* 0x808D1FA0: daWmHanachan_c::draw (vtable 0x809830D8 + 0x2C) */
static void hc_draw(GM_CTX) {
    I2_FN(0x808D1FA0u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 908);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 908;
    { ctx->lr = 0x808D1FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, (R(29) + 424));
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D1FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 64));
        if (CMPS(R(30), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(29);
    BL(0x808D2004u, hle_fn_2_165A80);
    R(3) = 1;
}

/* 0x808D2030: daWmHanachan_c::doDelete (vtable 0x809830D8 + 0x14) */
static void hc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D2040: (by use) */
static void hc_164890(GM_CTX) {
    I2_FN(0x808D2040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80370000u;
    NV_R(25, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(31, R(3));
    NV_R(25, (R(25) + 12208));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808D2084u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(25) + 176;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(25) + 200;
    R(3) = R(3) + 4;
    BL(0x808D209Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = 0x80940000u;
    gm_set_u32(R(31) + 420, R(3));
    { uint32_t ea_ = R(4) - 14944; ctx->f[31].u = ld64(base, ea_); }
    NV_R(22, R(31));
    NV_R(24, (R(31) + 424));
    NV_R(23, (R(31) + 680));
    NV_R(30, (R(25) + 64));
    NV_R(21, 0);
    NV_R(27, 0);
    NV_R(28, 0x80940000u);
    NV_R(29, 0x43300000u);
    for (;;) {
        R(3) = R(31) + 420;
        R(4) = R(25) + 200;
        BL(0x808D20D4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        NV_R(26, R(3));
        R(3) = R(24);
        R(4) = sp + 12;
        R(5) = R(31) + 392;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x808D20F8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(4) = gm_u32(R(25) + 168);
        R(3) = R(31) + 420;
        BL(0x808D2104u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(23);
        R(4) = sp + 28;
        R(5) = sp + 24;
        gm_set_u32(sp + 28, R(26));
        R(6) = R(31) + 392;
        R(7) = 0;
        BL(0x808D2124u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u8(R(22) + 732, R(27));
        R(3) = R(23);
        LFS(1, R(28) - 14952);
        BL(0x808D2134u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(0) = R(21) + 1;
        gm_set_u32(sp + 32, R(29));
        R(0) = R(0) ^ 0x80000000u;
        LFS(0, R(30) + 52);
        gm_set_u32(sp + 36, R(0));
        R(3) = R(23);
        { uint32_t ea_ = sp + 32; ctx->f[1].u = ld64(base, ea_); }
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        BL(0x808D215Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(12) = gm_u32(R(24) + 0);
        R(3) = R(24);
        R(4) = R(23);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D2174u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(24);
        BL(0x808D217Cu, hle_fn_800F2A30);
        NV_R(21, (R(21) + 1));
        NV_R(23, (R(23) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
        NV_R(22, (R(22) + 56));
        NV_R(24, (R(24) + 64));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = 0x80430000u;
    R(5) = R(25) + 216;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(25) + 240;
    R(3) = R(3) + 4;
    BL(0x808D21ACu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 904, R(3));
    R(3) = R(31) + 904;
    R(4) = R(25) + 240;
    BL(0x808D21BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 908;
    R(4) = sp + 8;
    R(5) = R(31) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D21E0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(25) + 172);
    R(3) = R(31) + 904;
    BL(0x808D21ECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(31) + 972;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(30));
    R(6) = R(31) + 392;
    R(7) = 0;
    BL(0x808D220Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = 0x80940000u;
    R(0) = 0;
    gm_set_u8(R(31) + 1024, R(0));
    R(3) = R(31) + 972;
    LFS(1, R(4) - 14952);
    BL(0x808D2224u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 972;
    LFS(1, R(4) - 14948);
    BL(0x808D2234u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(31) + 908);
    R(3) = R(31) + 908;
    R(4) = R(31) + 972;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D224Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 908;
    BL(0x808D2254u, hle_fn_800F2A30);
    R(3) = R(31) + 392;
    BL(0x808D225Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(3) = R(31);
    BL(0x808D2264u, hle_fn_2_165860);
    R(11) = sp + 96;
}

/* 0x808D2290: (by use) */
static void hc_164ae0(GM_CTX) {
    I2_FN(0x808D2290u);
    NV_R(31, (R(3) + 424));
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D22C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 64));
        if (CMPS(R(30), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(12) = gm_u32(R(29) + 908);
    R(3) = R(29) + 908;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D22ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808D2310: (by use) */
static void hc_164b60(GM_CTX) {
    I2_FN(0x808D2310u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80940000u;
    NV_R(31, R(3));
    NV_R(29, 0x80980000u);
    { uint32_t ea_ = R(4) - 14936; ctx->f[31].u = ld64(base, ea_); }
    NV_R(27, R(31));
    NV_R(26, 0);
    NV_R(29, (R(29) + 12272));
    NV_R(30, 0x43300000u);
    for (;;) {
        R(0) = cntlzw(R(26));
        R(6) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        gm_set_u32(sp + 60, R(0));
        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
        R(3) = R(31) + 124;
        gm_set_u32(sp + 56, R(30));
        R(4) = gm_u32(R(27) + 3592);
        { uint32_t ea_ = sp + 56; ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(sp + 68, R(0));
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[31].d);
        LFS(2, R(29) + 68);
        gm_set_u32(sp + 64, R(30));
        LFS(1, R(29) + 64);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d * ctx->f[3].d);
        { uint32_t ea_ = sp + 64; ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(sp + 76, R(0));
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[31].d);
        LFS(3, R(27) + 3584);
        gm_set_u32(sp + 72, R(30));
        LFS(0, R(29) + 60);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[5].d);
        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[2].d);
        { uint32_t ea_ = sp + 72; ctx->f[1].u = ld64(base, ea_); }
        LFS(2, R(27) + 3580);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
        LFS(4, R(27) + 3576);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[6].d);
        gm_set_u16(sp + 20, R(6));
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        gm_set_u16(sp + 24, R(5));
        gm_set_u16(sp + 22, R(4));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[0].d);
        STFS(sp + 28, 0);
        STFS(sp + 32, 6);
        STFS(sp + 36, 5);
        STFS(sp + 40, 1);
        STFS(sp + 44, 2);
        STFS(sp + 48, 3);
        BL(0x808D23ECu, PSMTXTrans_801C0BD0);
        R(6) = gm_u16(sp + 24);
        R(3) = R(31) + 124;
        R(7) = gm_u16(sp + 22);
        R(4) = sp + 8;
        R(0) = gm_u16(sp + 20);
        R(5) = sp + 12;
        gm_set_u16(sp + 16, R(6));
        R(6) = sp + 16;
        gm_set_u16(sp + 12, R(7));
        gm_set_u16(sp + 8, R(0));
        BL(0x808D2418u, hle_applyRotationYXZ__4mMtxFPsPsPs);
        if (CMPS(R(26), 0) == 0) {
            NV_R(28, (R(31) + 908));
        } else {
            R(0) = R(26) - 1;
            R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
            R(3) = R(31) + R(0);
            NV_R(28, (R(3) + 424));
        }
        R(3) = R(28);
        R(4) = R(31) + 124;
        BL(0x808D2444u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(28);
        R(4) = R(31) + 220;
        BL(0x808D2450u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(28);
        R(4) = 0;
        BL(0x808D245Cu, hle_calcWorld__Q23m3d5mdl_cFb);
        NV_R(26, (R(26) + 1));
        NV_R(27, (R(27) + 56));
        if (CMPS(R(26), 5) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 112;
}

/* 0x808D2490: (by use) */
static void hc_164ce0(GM_CTX) {
    I2_FN(0x808D2490u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)-16384;
    NV_R(31, R(3));
    gm_set_u16(R(3) + 258, R(0));
    BL(0x808D24B0u, hle_fn_2_165650);
    R(3) = R(31);
    BL(0x808D24B8u, hle_fn_2_165590);
    R(3) = 0x80940000u;
    R(4) = 0x80980000u;
    { uint32_t ea_ = R(3) - 14944; ctx->f[3].u = ld64(base, ea_); }
    R(0) = 5;
    R(7) = R(31);
    R(4) = R(4) + 12272;
    R(8) = 0;
    R(6) = 0;
    R(5) = 0x43300000u;
    R(3) = 1;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(7) + 3560, R(6));
        R(0) = R(8) ^ 0x80000000u;
        R(8) = R(8) + 1;
        LFS(0, R(31) + 1120);
        STFS(R(7) + 3564, 0);
        LFS(0, R(31) + 1124);
        STFS(R(7) + 3568, 0);
        LFS(0, R(31) + 1128);
        STFS(R(7) + 3572, 0);
        LFS(0, R(31) + 172);
        STFS(R(7) + 3576, 0);
        LFS(0, R(31) + 176);
        STFS(R(7) + 3580, 0);
        LFS(0, R(31) + 180);
        STFS(R(7) + 3584, 0);
        gm_set_u32(sp + 12, R(0));
        LFS(1, R(4) + 40);
        gm_set_u32(sp + 8, R(5));
        LFS(0, R(7) + 3576);
        { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(R(7) + 3576, 0);
        gm_set_u32(R(7) + 3592, R(6));
        gm_set_u8(R(7) + 3588, R(3));
        gm_set_u32(R(7) + 3596, R(6));
        gm_set_u32(R(7) + 3600, R(6));
        R(7) = R(7) + 56;
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = 0x80980000u;
    R(3) = R(31);
    LFS(0, R(4) + 12272);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    BL(0x808D2578u, hle_fn_2_165170);
}

/* 0x808D2590: (by use) */
static void hc_164de0(GM_CTX) {
    I2_FN(0x808D2590u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1148, R(31));
    BL(0x808D25B4u, hle_fn_800F6CB0);
    R(5) = 0x80980000u;
    R(4) = R(30);
    R(5) = R(5) + 12272;
    R(3) = sp + 20;
    LFS(0, R(5) + 48);
    STFS(R(30) + 268, 0);
    BL(0x808D25D0u, hle_fn_2_165740);
    LFS(1, sp + 28);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    R(4) = sp + 8;
    LFS(3, sp + 24);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(30) + 176);
    LFS(0, R(30) + 172);
    LFS(1, sp + 20);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    STFS(sp + 16, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x808D260Cu, hle_fn_800F6410);
    gm_set_u32(R(30) + 1152, R(31));
}

/* 0x808D2630: (by use) a state (the member pointer at 0x8093C55C) */
static void hc_state0(GM_CTX) {
    I2_FN(0x808D2630u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1152);
    if (CMPS(R(4), 0) == 0) {
        BL(0x808D2658u, fn_8006CC00);
        R(3) = R(30);
        BL(0x808D2660u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(1, R(30) + 1120);
        LFS(0, R(30) + 1108);
        if (((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)) && (LFS(0, R(30) + 172), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (LFS(0, R(30) + 184), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0)))) || (LFS(1, R(30) + 1120), LFS(0, R(30) + 1108), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2) && (LFS(0, R(30) + 172), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) && (LFS(0, R(30) + 184), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1))))) {
            R(4) = R(30);
            R(3) = sp + 56;
            BL(0x808D26C8u, hle_fn_2_1656D0);
            LFS(0, sp + 56);
            R(4) = R(30);
            STFS(R(30) + 172, 0);
            R(3) = sp + 44;
            LFS(0, sp + 60);
            STFS(R(30) + 176, 0);
            LFS(0, sp + 64);
            STFS(R(30) + 180, 0);
            BL(0x808D26ECu, hle_fn_2_1656D0);
            LFS(0, sp + 44);
            R(4) = R(30);
            STFS(R(30) + 184, 0);
            R(3) = sp + 32;
            LFS(0, sp + 48);
            STFS(R(30) + 188, 0);
            LFS(0, sp + 52);
            STFS(R(30) + 192, 0);
            BL(0x808D2710u, hle_fn_2_165740);
            R(4) = R(30);
            R(3) = sp + 20;
            BL(0x808D271Cu, hle_fn_2_1656D0);
            LFS(1, sp + 40);
            R(3) = R(30);
            LFS(0, sp + 28);
            R(4) = sp + 8;
            LFS(3, sp + 36);
            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
            LFS(2, sp + 24);
            LFS(1, sp + 32);
            LFS(0, sp + 20);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
            STFS(sp + 16, 4);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            BL(0x808D2758u, hle_fn_800F6410);
            R(3) = 0x80980000u;
            R(3) = R(3) + 12272;
            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 56);
            gm_set_u32(R(30) + 1152, R(0));
        }
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(3) - 24160));
        R(3) = R(31);
        BL(0x808D2778u, hle_fn_2_199480);
        if (CMPS(R(3), 1) != 0 && ((R(0) = gm_u8(R(31) + 396), CMPS(R(0), 0) == 0) || (R(3) = R(31), BL(0x808D2794u, hle_fn_2_1994A0), CMPS(R(3), 1) != 0))) {
            LFS(1, R(30) + 1108);
            LFS(0, R(30) + 1132);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 1)) || (LFS(0, R(30) + 172), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 0)))) {
                LFS(1, R(30) + 1108);
                LFS(0, R(30) + 1132);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 0)) || (LFS(0, R(30) + 172), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 1)))) {
                    return;
                }
            }
            R(3) = R(30);
            BL(0x808D27DCu, hle_fn_2_1650E0);
        }
    } else {
        if (CR_BIT(ctx, 1)) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1152, R(0));
        }
    }
}

/* 0x808D2810: (by use) */
static void hc_165060(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1148, R(0));
    hle_fn_800F6CB0(ctx, base);
}

/* 0x808D2820: (by use) a state (the member pointer at 0x8093C568) */
static void hc_state1(GM_CTX) {
    I2_FN(0x808D2820u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24160));
    R(3) = R(31);
    BL(0x808D2848u, hle_fn_2_199480);
    if (CMPS(R(3), 1) == 0 || ((R(0) = gm_u8(R(31) + 396), CMPS(R(0), 0) != 0) && (R(3) = R(31), BL(0x808D2864u, hle_fn_2_1994A0), CMPS(R(3), 1) == 0))) {
        R(3) = R(30);
        BL(0x808D2874u, hle_fn_2_164DE0);
    }
}

/* 0x808D2890: (by use) */
static void hc_1650e0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 1148, R(0));
}

/* 0x808D28A0: (by use) a state (the member pointer at 0x8093C574) */
static void hc_state2(GM_CTX) {
    I2_FN(0x808D28A0u);
    NV_R(31, R(3));
    BL(0x808D28B8u, fn_8006CC00);
    R(3) = R(31);
    BL(0x808D28C0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + 1108);
    LFS(0, R(31) + 1132);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2) || (LFS(0, R(31) + 172), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 1)))) {
        LFS(1, R(31) + 1108);
        LFS(0, R(31) + 1132);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 0)) || (LFS(0, R(31) + 172), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 0)))) {
            return;
        }
    }
    R(3) = R(31);
    BL(0x808D2904u, hle_fn_2_165060);
}

/* 0x808D2920: (by use) */
static void hc_165170(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 1148, R(0));
}

/* 0x808D2930: (by use) a state (the member pointer at 0x8093C580) */
static void hc_state3(GM_CTX) {
    I2_FN(0x808D2930u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(5) = 0x80940000u;
    R(0) = 0x43300000u;
    R(4) = 0x80980000u;
    NV_R(23, R(3));
    gm_set_u32(sp + 32, R(0));
    NV_R(25, R(23));
    { uint32_t ea_ = R(5) - 14944; ctx->f[31].u = ld64(base, ea_); }
    NV_R(26, (R(4) + 12272));
    gm_set_u32(sp + 40, R(0));
    NV_R(24, 0);
    NV_R(28, 0x80940000u);
    NV_R(27, 0x80940000u);
    NV_R(31, 3);
    NV_R(22, 0);
    NV_R(30, 2);
    NV_R(29, 1);
    for (;;) {
        R(0) = gm_u32(R(25) + 3560);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) != 0) {
                if (CMPS(R(0), 2) != 0) {
                    if (CMPS(R(0), 3) == 0) {
                        R(3) = gm_u32(R(25) + 3592);
                        R(0) = gm_u32(R(25) + 3600);
                        R(0) = R(3) + R(0);
                        gm_set_u32(R(25) + 3592, R(0));
                        LFS(1, R(25) + 3584);
                        LFS(0, R(25) + 3608);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                        STFS(R(25) + 3584, 0);
                        R(4) = gm_u8(R(25) + 3588);
                        if ((CMPS(R(4), 0) != 0 && (R(3) = gm_u32(R(25) + 3596), R(0) = gm_u32(R(25) + 3592), CMPS(R(3), R(0)) <= 0)) || (CMPS(R(4), 0) == 0 && (R(3) = gm_u32(R(25) + 3596), R(0) = gm_u32(R(25) + 3592), R(3) = R(3) + 0x10000u, R(3) = R(3) - 1, CMPS(R(3), R(0)) <= 0))) {
                            if (CMPS(R(4), 0) == 0) {
                                LFS(0, R(23) + 1116);
                                STFS(R(25) + 3584, 0);
                            }
                            R(0) = gm_u8(R(25) + 3588);
                            R(0) = cntlzw(R(0));
                            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                            gm_set_u8(R(25) + 3588, R(0));
                            gm_set_u32(R(25) + 3560, R(22));
                        }
                    }
                } else {
                    R(0) = gm_u8(R(25) + 3588);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = (uint32_t)(int16_t)gm_u16(R(26) + 72);
                        gm_set_u16(R(25) + 3612, R(4));
                        R(3) = gm_u32(R(25) + 3592);
                        R(0) = gm_u32(R(25) + 3596);
                        R(0) = R(0) - R(3);
                        R(0) = divw((int32_t)R(0), (int32_t)R(4));
                        gm_set_u32(R(25) + 3600, R(0));
                    } else {
                        R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 72);
                        LFS(0, R(26) + 80);
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 44, R(0));
                        { uint32_t ea_ = sp + 40; ctx->f[1].u = ld64(base, ea_); }
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                        { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
                        R(0) = gm_u32(sp + 60);
                        gm_set_u16(R(25) + 3612, R(0));
                        R(0) = (uint32_t)(int16_t)R(0);
                        R(3) = gm_u32(R(25) + 3596);
                        R(4) = gm_u32(R(25) + 3592);
                        R(3) = (R(3) + 0x10000u);
                        R(3) = R(3) - 1;
                        R(3) = R(3) - R(4);
                        R(0) = divw((int32_t)R(3), (int32_t)R(0));
                        gm_set_u32(R(25) + 3600, R(0));
                    }
                    gm_set_u32(R(25) + 3560, R(31));
                    R(0) = gm_u8(R(25) + 3588);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(27) - 14952);
                    } else {
                        LFS(1, R(28) - 14928);
                    }
                    R(0) = (uint32_t)(int16_t)gm_u16(R(25) + 3612);
                    LFS(0, R(26) + 76);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 36, R(0));
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
                    { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
                    STFS(R(25) + 3608, 0);
                }
            } else {
                LFS(1, R(25) + 3576);
                LFS(0, R(25) + 3604);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                STFS(R(25) + 3576, 0);
                R(0) = gm_u8(R(25) + 3588);
                if ((CMPS(R(0), 0) != 0 && (LFS(1, R(25) + 3576), LFS(0, R(25) + 3564), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) || (CMPS(R(0), 0) == 0 && (LFS(1, R(25) + 3576), LFS(0, R(25) + 3564), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))))) {
                    LFS(0, R(25) + 3564);
                    STFS(R(25) + 3576, 0);
                    gm_set_u32(R(25) + 3560, R(30));
                }
            }
        } else {
            R(0) = gm_u8(R(25) + 3588);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, R(23) + 1120);
                STFS(R(25) + 3564, 0);
                LFS(0, R(23) + 1124);
                STFS(R(25) + 3568, 0);
                LFS(0, R(23) + 1128);
                STFS(R(25) + 3572, 0);
            } else {
                LFS(0, R(23) + 1108);
                STFS(R(25) + 3564, 0);
                LFS(0, R(23) + 1112);
                STFS(R(25) + 3568, 0);
                LFS(0, R(23) + 1116);
                STFS(R(25) + 3572, 0);
            }
            LFS(0, R(25) + 3584);
            R(3) = 1;
            STFS(R(25) + 3572, 0);
            R(0) = gm_u8(R(25) + 3588);
            if (CMPS(R(0), 0) != 0) {
                R(3) = (uint32_t)-1;
            }
            R(0) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            LFS(0, R(26) + 48);
            { uint32_t ea_ = sp + 32; ctx->f[1].u = ld64(base, ea_); }
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            STFS(R(25) + 3604, 0);
            LFS(2, R(25) + 3572);
            LFS(0, R(25) + 3584);
            LFS(1, R(25) + 3564);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
            LFS(0, R(25) + 3576);
            LFS(3, R(25) + 3568);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            LFS(0, R(25) + 3580);
            STFS(sp + 28, 2);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x808D2A60u, hle_fn_801611C0);
            R(0) = (uint32_t)(int16_t)R(3);
            gm_set_u32(R(25) + 3592, R(0));
            LFS(2, R(25) + 3584);
            LFS(0, R(25) + 3572);
            LFS(1, R(25) + 3576);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
            LFS(0, R(25) + 3564);
            LFS(3, R(25) + 3580);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            LFS(0, R(25) + 3568);
            STFS(sp + 16, 2);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            BL(0x808D2A9Cu, hle_fn_801611C0);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
            R(0) = (uint32_t)(int16_t)R(3);
            gm_set_u32(R(25) + 3596, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(25) + 3588);
                if (CMPS(R(0), 0) != 0) {
                    LFS(2, R(27) - 14952);
                } else {
                    LFS(2, R(28) - 14928);
                }
                R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 58);
                R(3) = gm_u32(R(25) + 3592);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                R(0) = R(3) ^ 0x80000000u;
                { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(sp + 44, R(0));
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                { uint32_t ea_ = sp + 40; ctx->f[1].u = ld64(base, ea_); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 48; st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(sp + 52);
                gm_set_u32(R(25) + 3592, R(0));
                R(0) = gm_u8(R(25) + 3588);
                if (CMPS(R(0), 0) != 0) {
                    LFS(2, R(28) - 14928);
                } else {
                    LFS(2, R(27) - 14952);
                }
                R(0) = (uint32_t)(int16_t)gm_u16(R(26) + 58);
                R(3) = gm_u32(R(25) + 3596);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                R(0) = R(3) ^ 0x80000000u;
                { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(sp + 44, R(0));
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                { uint32_t ea_ = sp + 40; ctx->f[1].u = ld64(base, ea_); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(sp + 60);
                gm_set_u32(R(25) + 3596, R(0));
            }
            LFS(1, R(25) + 3576);
            LFS(0, R(25) + 3604);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(25) + 3576, 0);
            gm_set_u32(R(25) + 3560, R(29));
        }
        NV_R(24, (R(24) + 1));
        NV_R(25, (R(25) + 56));
        if (CMPS(R(24), 5) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 112;
}

/* 0x808D2D40: (by use) */
static void hc_165590(GM_CTX) {
    I2_FN(0x808D2D40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(4) = R(31);
    BL(0x808D2D60u, hle_fn_2_1657B0);
    LFS(0, sp + 44);
    R(4) = R(31);
    STFS(R(31) + 172, 0);
    R(3) = sp + 32;
    LFS(0, sp + 48);
    STFS(R(31) + 176, 0);
    LFS(0, sp + 52);
    STFS(R(31) + 180, 0);
    BL(0x808D2D84u, hle_fn_2_165740);
    LFS(0, sp + 32);
    R(4) = R(31);
    STFS(R(31) + 1120, 0);
    R(3) = sp + 20;
    LFS(0, sp + 36);
    STFS(R(31) + 1124, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 1128, 0);
    BL(0x808D2DA8u, hle_fn_2_1656D0);
    LFS(0, sp + 20);
    R(4) = R(31);
    STFS(R(31) + 1132, 0);
    R(3) = sp + 8;
    LFS(0, sp + 24);
    STFS(R(31) + 1136, 0);
    LFS(0, sp + 28);
    STFS(R(31) + 1140, 0);
    BL(0x808D2DCCu, hle_fn_2_1657B0);
    LFS(0, sp + 8);
    STFS(R(31) + 1108, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 1112, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 1116, 0);
}

/* 0x808D2E00: (by use) */
static void hc_165650(GM_CTX) {
    I2_FN(0x808D2E00u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(4) = R(29);
        R(3) = sp + 8;
        BL(0x808D2E30u, hle_fn_2_1656D0);
        LFS(0, sp + 8);
        NV_R(30, (R(30) + 1));
        STFS(R(31) + 1156, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 200);
        LFS(0, sp + 12);
        STFS(R(31) + 1160, 0);
        LFS(0, sp + 16);
        STFS(R(31) + 1164, 0);
        NV_R(31, (R(31) + 12));
        if (!(CR_BIT(ctx, 0))) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808D2E80: (by use) */
static void hc_1656d0(GM_CTX) {
    I2_FN(0x808D2E80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    BL(0x808D2E9Cu, hle_fn_2_1657B0);
    R(3) = 0x80980000u;
    LFS(4, sp + 16);
    R(3) = R(3) + 12272;
    LFS(3, sp + 12);
    LFS(0, R(3) + 36);
    LFS(2, R(3) + 32);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[0].d);
    LFS(1, sp + 8);
    LFS(0, R(3) + 28);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 4, 2);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 8, 4);
}

/* 0x808D2EF0: (by use) */
static void hc_165740(GM_CTX) {
    I2_FN(0x808D2EF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    BL(0x808D2F0Cu, hle_fn_2_1657B0);
    R(3) = 0x80980000u;
    LFS(4, sp + 16);
    R(3) = R(3) + 12272;
    LFS(3, sp + 12);
    LFS(0, R(3) + 24);
    LFS(2, R(3) + 20);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[0].d);
    LFS(1, sp + 8);
    LFS(0, R(3) + 16);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 4, 2);
    STFS(R(31) + 0, 0);
    STFS(R(31) + 8, 4);
}

/* 0x808D2F60: (by use) */
static void hc_1657b0(GM_CTX) {
    I2_FN(0x808D2F60u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(4) = 0x80430000u;
    R(5) = R(5) + 12464;
    NV_R(31, 0x80980000u);
    NV_R(31, (R(31) + 12272));
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) - 24180);
    BL(0x808D2F98u, hle_fn_80100270);
    R(4) = sp + 8;
    { uint32_t ea_ = R(31) + 4; psq_l(ctx, base, 1, ea_, 0, 0); }
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
    R(3) = sp + 20;
    { double a_ = frsp(ctx->f[0].d + ctx->f[1].d), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); ctx->f[2].d = a_; ctx->ps1[2] = b_; }
    { uint32_t ea_ = R(4) + 8; psq_l(ctx, base, 0, ea_, 1, 0); }
    { uint32_t ea_ = R(31) + 12; psq_l(ctx, base, 1, ea_, 1, 0); }
    { uint32_t ea_ = R(3) + 0; psq_st(ctx, base, 2, ea_, 0, 0); }
    { double a_ = frsp(ctx->f[0].d + ctx->f[1].d), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); ctx->f[2].d = a_; ctx->ps1[2] = b_; }
    LFS(1, sp + 24);
    { uint32_t ea_ = R(3) + 8; psq_st(ctx, base, 2, ea_, 1, 0); }
    LFS(2, sp + 20);
    LFS(0, sp + 28);
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
}

/* 0x808D2FF0: (by use) */
static void hc_165840(GM_CTX) {
    LFS(2, R(3) + 3576);
    LFS(1, R(3) + 3580);
    LFS(0, R(3) + 3584);
    STFS(R(3) + 172, 2);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 0);
}

/* 0x808D3010: (by use) */
static void hc_165860(GM_CTX) {
    I2_FN(0x808D3010u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(25, R(3));
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    R(3) = R(3) + 316;
    BL(0x808D3048u, hle_fn_8016A960);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80980000u);
    R(5) = R(5) + 12472;
    R(4) = R(30) + 12488;
    R(3) = R(3) + 4;
    BL(0x808D3068u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(30) + 12488;
    BL(0x808D3078u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, 0x80320000u);
    NV_R(30, R(3));
    NV_R(27, R(25));
    NV_R(28, (R(25) + 1028));
    NV_R(31, (R(31) - 17388));
    NV_R(26, 0);
    for (;;) {
        gm_set_u32(sp + 8, R(30));
        R(3) = R(28);
        R(4) = sp + 8;
        R(5) = R(25) + 316;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x808D30B0u, hle_fn_8016A3A0);
        R(3) = 12;
        BL(0x808D30B8u, __nw__FUl_802B9210);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!(CR_BIT(ctx, 2))) {
            BL(0x808D30C8u, hle___ct__Q23m3d9scnLeaf_cFv);
            gm_set_u32(R(29) + 0, R(31));
        }
        gm_set_u32(R(27) + 1088, R(29));
        R(3) = R(29);
        R(5) = R(28);
        R(4) = R(25) + 316;
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D30ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(26, (R(26) + 1));
        NV_R(27, (R(27) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(26), 5);
        NV_R(28, (R(28) + 12));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(25) + 316;
    BL(0x808D3108u, hle_fn_8016A9B0);
    R(11) = sp + 48;
}

/* 0x808D3120: (by use) */
static void hc_165970(GM_CTX) {
    I2_FN(0x808D3120u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(26, R(3));
    ctx->f[31].u = ctx->f[2].u;
    NV_R(29, R(26));
    NV_R(28, (R(3) + 1028));
    NV_R(27, 0);
    NV_R(30, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        LFS(0, R(29) + 3580);
        R(3) = R(26) + 124;
        LFS(3, R(29) + 3584);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[30].d);
        LFS(1, R(29) + 3576);
        R(0) = gm_u32(R(29) + 3592);
        STFS(sp + 28, 1);
        STFS(sp + 36, 3);
        gm_set_u16(sp + 24, R(30));
        gm_set_u16(sp + 20, R(30));
        gm_set_u16(sp + 22, R(0));
        STFS(sp + 32, 2);
        BL(0x808D3198u, PSMTXTrans_801C0BD0);
        R(7) = gm_u16(sp + 22);
        R(6) = R(30) & 0xFFFFu;
        R(0) = R(30) & 0xFFFFu;
        gm_set_u16(sp + 16, R(6));
        R(3) = R(26) + 124;
        R(4) = sp + 8;
        gm_set_u16(sp + 12, R(7));
        R(5) = sp + 12;
        R(6) = sp + 16;
        gm_set_u16(sp + 8, R(0));
        BL(0x808D31C4u, hle_applyRotationYXZ__4mMtxFPsPsPs);
        R(3) = R(28);
        R(4) = R(26) + 124;
        BL(0x808D31D0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        ctx->f[1].u = ctx->f[31].u;
        LFS(2, R(31) - 14952);
        ctx->f[3].u = ctx->f[31].u;
        R(3) = R(28);
        BL(0x808D31E4u, hle_setScale__Q23m3d5mdl_cFfff);
        R(3) = R(28);
        R(4) = 0;
        BL(0x808D31F0u, hle_calcWorld__Q23m3d5mdl_cFb);
        NV_R(27, (R(27) + 1));
        NV_R(28, (R(28) + 12));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 5);
        NV_R(29, (R(29) + 56));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x808D3230: (by use) */
static void hc_165a80(GM_CTX) {
    I2_FN(0x808D3230u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1088);
        R(4) = 129;
        R(5) = 127;
        BL(0x808D325Cu, hle_fn_8016A2A0);
        R(3) = gm_u32(R(31) + 1088);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D3278u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 4));
        if (CMPS(R(30), 5) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808D32A0: the unit's static init */
static void hc_sinit(GM_CTX) {
    I2_FN(0x808D32A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808D0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 12224;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 15016));
    R(4) = R(4) + 13264;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 92);
    NV_R(30, (R(30) + 1544));
    LFS(1, R(31) + 96);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 100);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 56, 2);
    STFS(sp + 60, 1);
    STFS(sp + 64, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D3310u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(4, R(31) + 68);
        R(3) = R(3) + 12272;
        LFS(5, R(31) + 104);
        LFS(3, R(31) + 108);
        R(0) = 1;
        LFS(2, R(31) + 112);
        LFS(1, R(31) + 116);
        LFS(0, R(31) + 120);
        STFS(sp + 44, 5);
        STFS(sp + 48, 4);
        STFS(sp + 52, 3);
        STFS(R(3) + 4, 5);
        STFS(R(3) + 8, 4);
        STFS(R(3) + 12, 3);
        STFS(sp + 32, 2);
        STFS(sp + 36, 4);
        STFS(sp + 40, 4);
        STFS(R(3) + 16, 2);
        STFS(R(3) + 20, 4);
        STFS(R(3) + 24, 4);
        STFS(sp + 20, 1);
        STFS(sp + 24, 4);
        STFS(sp + 28, 4);
        STFS(R(3) + 28, 1);
        STFS(R(3) + 32, 4);
        STFS(R(3) + 36, 4);
        STFS(sp + 8, 4);
        STFS(sp + 12, 4);
        STFS(sp + 16, 0);
        STFS(R(3) + 60, 4);
        STFS(R(3) + 64, 4);
        STFS(R(3) + 68, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808D33D0: the unit's static destroy */
static void hc_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 12224;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D33F0: daWmIsland_c build (profile WM_ISLAND, 666): new daWmIsland_c */
static void is_build(GM_CTX) {
    I2_FN(0x808D33F0u);
    R(3) = 724;
    BL(0x808D3404u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D3410u, hle_fn_2_165C70);
    }
}

/* 0x808D3420: daWmIsland_c::daWmIsland_c() */
static void is_ctor(GM_CTX) {
    I2_FN(0x808D3420u);
    NV_R(28, R(3));
    BL(0x808D3444u, hle___ct__8dActor_cFv);
    R(4) = 0x80980000u;
    R(3) = R(28) + 296;
    R(4) = R(4) + 12872;
    gm_set_u32(R(28) + 96, R(4));
    BL(0x808D3458u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(28) + 324;
    BL(0x808D3460u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(29, (R(28) + 388));
    R(3) = R(29);
    BL(0x808D346Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    NV_R(30, 0x80330000u);
    NV_R(31, 0);
    gm_set_u32(R(28) + 448, R(31));
    R(3) = R(3) + 5416;
    NV_R(30, (R(30) - 27176));
    gm_set_u32(R(29) + 0, R(3));
    R(3) = R(28) + 456;
    gm_set_u32(R(28) + 444, R(30));
    gm_set_u32(R(28) + 452, R(31));
    BL(0x808D3498u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(28) + 484, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(28) + 444, R(3));
    R(3) = R(28) + 500;
    gm_set_u32(R(28) + 488, R(30));
    gm_set_u32(R(28) + 492, R(31));
    gm_set_u32(R(28) + 496, R(31));
    BL(0x808D34BCu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(28) + 528, R(31));
    R(3) = R(3) - 27368;
    gm_set_u32(R(28) + 488, R(3));
    R(3) = R(28) + 544;
    gm_set_u32(R(28) + 532, R(30));
    gm_set_u32(R(28) + 536, R(31));
    gm_set_u32(R(28) + 540, R(31));
    BL(0x808D34E0u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(28) + 572, R(31));
    R(3) = R(3) - 27320;
    gm_set_u32(R(28) + 532, R(3));
    R(3) = R(28);
    gm_set_u32(R(28) + 576, R(31));
    gm_set_u8(R(28) + 628, R(31));
}

/* 0x808D3520: daWmIsland_c::dtor (vtable 0x80983248 + 0x48) */
static void is_dtor(GM_CTX) {
    I2_FN(0x808D3520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 532;
        BL(0x808D3550u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 488;
        R(4) = (uint32_t)-1;
        BL(0x808D355Cu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 444;
        R(4) = (uint32_t)-1;
        BL(0x808D3568u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x184u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808D3578u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 324;
        R(4) = (uint32_t)-1;
        BL(0x808D3584u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 296;
        R(4) = (uint32_t)-1;
        BL(0x808D3590u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808D359Cu, hle___dt__8dActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D35ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D35D0: daWmIsland_c::create (vtable 0x80983248 + 0x8) */
static void is_create(GM_CTX) {
    I2_FN(0x808D35D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 636, R(0));
    BL(0x808D35F8u, hle_fn_2_166480);
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(0), 8) != 0) {
        R(0) = rotl32(R(0), 13) & 0xFFFFE000u;
        gm_set_u16(R(31) + 708, R(0));
    } else {
        R(0) = 0;
        gm_set_u16(R(31) + 708, R(0));
    }
    R(0) = gm_u32(R(31) + 636);
    R(8) = 0;
    R(7) = 0x80940000u;
    R(6) = 0x80940000u;
    LFS(2, R(6) - 8172);
    R(5) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(3, R(7) - 8176);
    LFS(1, R(5) - 8168);
    R(6) = 1;
    LFS(0, R(3) - 8164);
    R(4) = 0x80940000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) - 8120);
    gm_set_u8(R(31) + 628, R(6));
    gm_set_u8(R(31) + 629, R(8));
    gm_set_u8(R(31) + 630, R(8));
    gm_set_u8(R(31) + 631, R(8));
    gm_set_u8(R(31) + 632, R(8));
    STFS(R(31) + 648, 3);
    STFS(R(31) + 652, 2);
    STFS(R(31) + 656, 1);
    gm_set_u16(R(31) + 712, R(0));
    STFS(R(31) + 668, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 8144);
        STFS(R(31) + 676, 0);
    } else {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 14880);
        STFS(R(31) + 676, 0);
    }
    NV_R(30, 0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 708);
    gm_set_u16(R(31) + 710, R(30));
    R(3) = R(31);
    LFS(1, R(31) + 648);
    R(4) = sp + 20;
    BL(0x808D36B4u, hle_fn_2_166890);
    LFS(1, sp + 28);
    R(3) = R(31);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 712);
    R(4) = sp + 8;
    BL(0x808D36C8u, hle_fn_2_166950);
    LFS(0, sp + 16);
    R(5) = 0x80940000u;
    LFS(2, R(31) + 180);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(1, R(5) - 14880);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    LFS(0, R(3) - 14876);
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) - 8118);
    R(3) = 1;
    STFS(R(31) + 660, 2);
    STFS(R(31) + 664, 2);
    STFS(R(31) + 580, 1);
    STFS(R(31) + 584, 1);
    STFS(R(31) + 588, 1);
    gm_set_u16(R(31) + 256, R(0));
    STFS(R(31) + 672, 0);
    gm_set_u32(R(31) + 640, R(30));
    gm_set_u32(R(31) + 644, R(30));
    STFS(R(31) + 680, 1);
    STFS(R(31) + 684, 1);
    STFS(R(31) + 688, 1);
    gm_set_u32(R(31) + 624, R(30));
    STFS(R(31) + 704, 1);
    gm_set_u32(R(31) + 616, R(30));
    gm_set_u32(R(31) + 620, R(30));
}

/* 0x808D3750: daWmIsland_c::execute (vtable 0x80983248 + 0x20) */
static void is_execute(GM_CTX) {
    I2_FN(0x808D3750u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 628);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 629), CMPS(R(0), 0) != 0)) {
        BL(0x808D3780u, hle_fn_2_166790);
        R(3) = R(31);
        BL(0x808D3788u, hle_fn_2_1666A0);
        R(3) = R(31);
        BL(0x808D3790u, hle_fn_2_166CD0);
        R(0) = gm_u32(R(31) + 616);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 324);
            R(3) = R(31) + 324;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D37B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(R(31) + 636);
            if (CMPS(R(0), 1) != 0) {
                if (CMPS(R(0), 5) != 0) {
                    if (CMPS(R(0), 6) != 0) {
                        if (CMPS(R(0), 7) != 0) {
                            if (CMPS(R(0), 8) == 0) {
                                R(12) = gm_u32(R(31) + 444);
                                R(3) = R(31) + 444;
                                R(12) = gm_u32(R(12) + 20);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808D3854u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        } else {
                            R(12) = gm_u32(R(31) + 488);
                            R(3) = R(31) + 488;
                            R(12) = gm_u32(R(12) + 20);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D383Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    } else {
                        R(12) = gm_u32(R(31) + 444);
                        R(3) = R(31) + 444;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D3824u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                } else {
                    R(12) = gm_u32(R(31) + 444);
                    R(3) = R(31) + 444;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D380Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(12) = gm_u32(R(31) + 444);
                R(3) = R(31) + 444;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x808D37F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(3) = 1;
}

/* 0x808D3870: daWmIsland_c::(by use) virtual (vtable 0x80983248 + 0x50) */
static void is_vf50(GM_CTX) {
    I2_FN(0x808D3870u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 628);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 629), CMPS(R(0), 0) != 0)) {
        BL(0x808D38A0u, hle_fn_2_166E00);
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D38B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808D38D0: daWmIsland_c::doDelete (vtable 0x80983248 + 0x14) */
static void is_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D38E0: (by use) */
static void is_166130(GM_CTX) {
    I2_FN(0x808D38E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(4) = 6;
    R(5) = R(5) + 12716;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 636);
    R(3) = sp + 24;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808D3918u, snprintf_802E16E8);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = R(5) + 12728;
    R(4) = sp + 24;
    R(3) = R(3) + 4;
    BL(0x808D3934u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = sp + 24;
    BL(0x808D3944u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(30) + 324;
    BL(0x808D3950u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 444;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(6) = R(30) + 296;
    R(7) = 0;
    R(8) = 1;
    BL(0x808D3974u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(30) + 444;
    R(4) = R(30) + 324;
    R(5) = sp + 16;
    R(6) = 0;
    R(7) = 4;
    BL(0x808D3990u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 324;
    LFS(1, R(31) - 14876);
    R(4) = R(30) + 444;
    BL(0x808D39A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 14876);
    R(3) = R(30) + 444;
    R(4) = 0;
    BL(0x808D39B4u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x808D39D0: (by use) */
static void is_166220(GM_CTX) {
    I2_FN(0x808D39D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(4) = 6;
    R(5) = R(5) + 12716;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 636);
    R(3) = sp + 24;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808D3A08u, snprintf_802E16E8);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = R(5) + 12728;
    R(4) = sp + 24;
    R(3) = R(3) + 4;
    BL(0x808D3A24u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = sp + 24;
    BL(0x808D3A34u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(30) + 324;
    BL(0x808D3A40u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 488;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(6) = R(30) + 296;
    R(7) = 0;
    R(8) = 1;
    BL(0x808D3A64u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(30) + 488;
    R(4) = R(30) + 324;
    R(5) = sp + 16;
    R(6) = 0;
    R(7) = 4;
    BL(0x808D3A80u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 324;
    LFS(1, R(31) - 14876);
    R(4) = R(30) + 488;
    BL(0x808D3A94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 14876);
    R(3) = R(30) + 488;
    R(4) = 0;
    BL(0x808D3AA4u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x808D3AC0: (by use) */
static void is_166310(GM_CTX) {
    I2_FN(0x808D3AC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(4) = 6;
    R(5) = R(5) + 12716;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 636);
    R(3) = sp + 24;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808D3AF8u, snprintf_802E16E8);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = R(5) + 12728;
    R(4) = sp + 24;
    R(3) = R(3) + 4;
    BL(0x808D3B14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = sp + 24;
    BL(0x808D3B24u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    R(3) = R(30) + 324;
    BL(0x808D3B30u, hle_fn_80168400);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 532;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(6) = R(30) + 296;
    R(7) = 0;
    R(8) = 1;
    BL(0x808D3B54u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(30) + 532;
    R(4) = R(30) + 324;
    R(5) = sp + 16;
    R(6) = 0;
    R(7) = 4;
    BL(0x808D3B70u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(4) = 0x80940000u;
    R(3) = R(30) + 324;
    LFS(1, R(4) - 14876);
    R(4) = R(30) + 532;
    BL(0x808D3B84u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 532;
    LFS(1, R(4) - 14880);
    R(4) = 0;
    BL(0x808D3B98u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    BL(0x808D3B9Cu, fn_800B4600);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 3) != 0) {
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 5) != 0) {
                if (CMPS(R(0), 4) != 0) {
                    R(0) = 1;
                } else {
                    R(0) = 3;
                }
            } else {
                R(0) = 8;
            }
        } else {
            R(0) = 7;
        }
    } else {
        R(0) = 2;
    }
    R(3) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 36, R(3));
    R(4) = 0x80940000u;
    { uint32_t ea_ = R(4) - 14872; ctx->f[1].u = ld64(base, ea_); }
    R(3) = R(30) + 532;
    gm_set_u32(sp + 32, R(0));
    R(4) = 0;
    { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[1].d);
    BL(0x808D3C10u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x808D3C30: (by use) */
static void is_166480(GM_CTX) {
    I2_FN(0x808D3C30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, 0x80980000u);
    NV_R(29, (R(29) + 12704));
    NV_R(28, R(3));
    R(3) = R(3) + 296;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808D3C74u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(6) = gm_u32(R(28) + 636);
    R(3) = sp + 28;
    R(5) = R(29) + 12;
    R(4) = 6;
    R(6) = R(6) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808D3C90u, snprintf_802E16E8);
    NV_R(31, 0x80430000u);
    R(5) = R(29) + 24;
    R(3) = gm_u32(R(31) - 24520);
    R(4) = sp + 28;
    R(3) = R(3) + 4;
    BL(0x808D3CA8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 24, R(3));
    R(3) = sp + 24;
    R(4) = sp + 28;
    BL(0x808D3CB8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 324;
    R(4) = sp + 16;
    R(5) = R(28) + 296;
    R(6) = 815;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D3CDCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = gm_u32(R(31) - 24520);
    R(5) = R(29) + 24;
    R(4) = R(29) + 40;
    R(3) = R(3) + 4;
    BL(0x808D3CF0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 576, R(3));
    R(3) = R(28) + 576;
    R(4) = R(29) + 48;
    BL(0x808D3D00u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 388;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 296;
    R(7) = 0;
    BL(0x808D3D24u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(28) + 388;
    R(4) = R(28) + 324;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x808D3D3Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 324;
    LFS(1, R(31) - 14876);
    R(4) = R(28) + 388;
    BL(0x808D3D50u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 14876);
    R(3) = R(28) + 388;
    BL(0x808D3D5Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(28) + 636);
    if (CMPU(R(0), 0x8u) <= 0) {
        R(3) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 12764;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x808D3D80u:
            R(3) = R(28);
            BL(0x808D3D88u, hle_fn_2_166310);
            break;
        case 0x808D3D8Cu:
            R(3) = R(28);
            BL(0x808D3D94u, hle_fn_2_166130);
            R(3) = R(28);
            BL(0x808D3D9Cu, hle_fn_2_166310);
            break;
        case 0x808D3DA0u:
            R(3) = R(28);
            BL(0x808D3DA8u, hle_fn_2_166310);
            break;
        case 0x808D3DACu:
            R(3) = R(28);
            BL(0x808D3DB4u, hle_fn_2_166310);
            break;
        case 0x808D3DB8u:
            R(3) = R(28);
            BL(0x808D3DC0u, hle_fn_2_166310);
            break;
        case 0x808D3DC4u:
            R(3) = R(28);
            BL(0x808D3DCCu, hle_fn_2_166130);
            R(3) = R(28);
            BL(0x808D3DD4u, hle_fn_2_166310);
            break;
        case 0x808D3DD8u:
            R(3) = R(28);
            BL(0x808D3DE0u, hle_fn_2_166130);
            R(3) = R(28);
            BL(0x808D3DE8u, hle_fn_2_166310);
            break;
        case 0x808D3DECu:
            R(3) = R(28);
            BL(0x808D3DF4u, hle_fn_2_166220);
            R(3) = R(28);
            BL(0x808D3DFCu, hle_fn_2_166310);
            break;
        case 0x808D3E00u:
            R(3) = R(28);
            BL(0x808D3E08u, hle_fn_2_166130);
            R(3) = R(28);
            BL(0x808D3E10u, hle_fn_2_166310);
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(28) + 324;
    R(4) = 1;
    BL(0x808D3E1Cu, SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci_800B3F50);
    R(3) = R(28) + 296;
    BL(0x808D3E24u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808D3E50: (by use) */
static void is_1666a0(GM_CTX) {
    I2_FN(0x808D3E50u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14880));
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 616);
    R(0) = gm_u32(R(3) + 620);
    if (CMPS(R(4), R(0)) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(3) + 616, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + 0);
            R(3) = R(3) + 388;
            BL(0x808D3E98u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = 2;
            gm_set_u32(R(30) + 624, R(0));
        } else {
            R(4) = 0x80980000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(4) + 12852;
            R(3) = R(3) + 576;
            R(4) = gm_u32(R(4) + R(0));
            BL(0x808D3EBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(6) = R(31) + 16;
            R(3) = R(30) + 388;
            R(4) = R(30) + 324;
            R(0) = gm_u32(R(30) + 616);
            R(5) = sp + 8;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = gm_u32(R(6) + R(0));
            BL(0x808D3EE0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, R(31) + 4);
            R(3) = R(30) + 324;
            R(4) = R(30) + 388;
            BL(0x808D3EF0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            R(0) = gm_u32(R(30) + 616);
            if (CMPS(R(0), 4) == 0) {
                LFS(1, R(31) + 0);
                R(3) = R(30) + 388;
                BL(0x808D3F08u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(0) = 0;
                gm_set_u32(R(30) + 624, R(0));
            } else {
                LFS(1, R(31) + 4);
                R(3) = R(30) + 388;
                BL(0x808D3F20u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(0) = 1;
                gm_set_u32(R(30) + 624, R(0));
            }
        }
    }
}

/* 0x808D3F40: (by use) */
static void is_166790(GM_CTX) {
    I2_FN(0x808D3F40u);
    gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + 644);
    NV_R(27, R(3));
    R(0) = gm_u32(R(3) + 640);
    if (CMPS(R(0), R(4)) != 0) {
        gm_set_u32(R(3) + 640, R(4));
        R(3) = R(3) + 324;
        BL(0x808D3F74u, hle_fn_80168400);
        NV_R(31, 0x80300000u);
        gm_set_u32(sp + 16, R(3));
        NV_R(31, (R(31) - 28688));
        NV_R(28, 0);
        for (;;) {
            R(3) = sp + 16;
            BL(0x808D4020u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
            if (CMPU(R(28), R(3)) < 0) {
                GM_LOOP();
                NV_R(30, gm_u32(R(27) + 328));
                NV_R(29, 0);
                if (CMPS(R(30), 0) != 0) {
                    gm_set_u32(sp + 8, R(31));
                    R(3) = R(30);
                    R(4) = sp + 8;
                    R(12) = gm_u32(R(30) + 0);
                    R(12) = gm_u32(R(12) + 8);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D3FB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(29, 1);
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                R(3) = sp + 20;
                if (!(CR_BIT(ctx, 2))) {
                    R(4) = R(30);
                } else {
                    R(4) = 0;
                }
                R(5) = R(28);
                BL(0x808D3FE0u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
                R(3) = sp + 20;
                R(4) = 0;
                BL(0x808D3FECu, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                gm_set_u32(sp + 12, R(3));
                if (!CR_BIT(ctx, 2) && (R(3) = sp + 12, BL(0x808D4000u, hle_fn_8023D190), CMPS(R(3), -1) != 0)) {
                    R(4) = gm_u32(R(27) + 640);
                    R(3) = sp + 12;
                    BL(0x808D4014u, fn_8023D170);
                }
                NV_R(28, (R(28) + 1));
                continue;
            }
            break;
        }
    }
    R(11) = sp + 96;
}

/* 0x808D4040: (by use) */
static void is_166890(GM_CTX) {
    I2_FN(0x808D4040u);
    gptr sp = gm_frame_sp;
    R(3) = sp + 10;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(30, R(5));
    NV_R(29, R(4));
    gm_set_u16(sp + 10, R(5));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, R(31) - 14844);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x808D4090u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(30));
    R(3) = sp + 8;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 14844);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x808D40ACu, hle_CosFIdx__Q24nw4r4mathFf);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d * ctx->f[1].d);
    R(3) = 0x80940000u;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[31].d);
    LFS(0, R(3) - 14880);
    STFS(R(29) + 4, 0);
    STFS(R(29) + 0, 1);
    STFS(R(29) + 8, 2);
}

/* 0x808D4100: (by use) */
static void is_166950(GM_CTX) {
    I2_FN(0x808D4100u);
    gptr sp = gm_frame_sp;
    R(3) = sp + 10;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14880));
    NV_R(30, R(5));
    NV_R(29, R(4));
    gm_set_u16(sp + 10, R(5));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 36);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x808D4154u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(30));
    R(3) = sp + 8;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 36);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x808D4170u, hle_CosFIdx__Q24nw4r4mathFf);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[30].d * ctx->f[31].d);
    LFS(0, R(31) + 0);
    LFS(2, R(31) + 40);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[1].d);
    STFS(R(29) + 0, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[3].d);
    STFS(R(29) + 8, 1);
    STFS(R(29) + 4, 0);
}

/* 0x808D41C0: (by use) */
static void is_166a10(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 652);
    LFS(3, R(3) + 656);
    LFS(2, R(3) + 664);
    LFS(0, R(4) - 14836);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[3].d);
    LFS(1, R(3) + 660);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d / ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[4].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[0].d);
}

/* 0x808D4200: (by use) */
static void is_166a50(GM_CTX) {
    I2_FN(0x808D4200u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 712);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, R(3) - 14844);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x808D4240u, hle_SinFIdx__Q24nw4r4mathFf);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(1, R(31) + 668);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[1].d);
}

/* 0x808D4270: (by use) */
static void is_166ac0(GM_CTX) {
    I2_FN(0x808D4270u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 5) != 0) {
            if (CMPS(R(0), 6) != 0) {
                if (CMPS(R(0), 7) != 0) {
                    if (CMPS(R(0), 8) == 0) {
                        R(4) = 0;
                        R(3) = R(3) + 444;
                        BL(0x808D4360u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi);
                        R(3) = 0x80940000u;
                        STFS(R(31) + 696, 1);
                        LFS(1, R(3) - 14880);
                        R(3) = R(31) + 444;
                        R(4) = 0;
                        BL(0x808D4378u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                    }
                } else {
                    R(4) = 0;
                    R(3) = R(3) + 488;
                    BL(0x808D4338u, hle_getUpdateRateForEntry__Q23m3d8anmClrFv);
                    R(3) = 0x80940000u;
                    STFS(R(31) + 700, 1);
                    LFS(1, R(3) - 14880);
                    R(3) = R(31) + 488;
                    R(4) = 0;
                    BL(0x808D4350u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                }
            } else {
                R(4) = 0;
                R(3) = R(3) + 444;
                BL(0x808D4310u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi);
                R(3) = 0x80940000u;
                STFS(R(31) + 696, 1);
                LFS(1, R(3) - 14880);
                R(3) = R(31) + 444;
                R(4) = 0;
                BL(0x808D4328u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
            }
        } else {
            R(4) = 0;
            R(3) = R(3) + 444;
            BL(0x808D42E8u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi);
            R(3) = 0x80940000u;
            STFS(R(31) + 696, 1);
            LFS(1, R(3) - 14880);
            R(3) = R(31) + 444;
            R(4) = 0;
            BL(0x808D4300u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        }
    } else {
        R(4) = 0;
        R(3) = R(3) + 444;
        BL(0x808D42C0u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi);
        R(3) = 0x80940000u;
        STFS(R(31) + 696, 1);
        LFS(1, R(3) - 14880);
        R(3) = R(31) + 444;
        R(4) = 0;
        BL(0x808D42D8u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    R(3) = R(31) + 388;
    BL(0x808D4380u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(3) = 0x80940000u;
    STFS(R(31) + 692, 1);
    LFS(1, R(3) - 14880);
    R(3) = R(31) + 388;
    BL(0x808D4394u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808D43B0: (by use) */
static void is_166c00(GM_CTX) {
    I2_FN(0x808D43B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 5) != 0) {
            if (CMPS(R(0), 6) != 0) {
                if (CMPS(R(0), 7) != 0) {
                    if (CMPS(R(0), 8) == 0) {
                        LFS(1, R(3) + 696);
                        R(4) = 0;
                        R(3) = R(3) + 444;
                        BL(0x808D4454u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                    }
                } else {
                    LFS(1, R(3) + 700);
                    R(4) = 0;
                    R(3) = R(3) + 488;
                    BL(0x808D4440u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
                }
            } else {
                LFS(1, R(3) + 696);
                R(4) = 0;
                R(3) = R(3) + 444;
                BL(0x808D442Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
            }
        } else {
            LFS(1, R(3) + 696);
            R(4) = 0;
            R(3) = R(3) + 444;
            BL(0x808D4418u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        }
    } else {
        LFS(1, R(3) + 696);
        R(4) = 0;
        R(3) = R(3) + 444;
        BL(0x808D4404u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    LFS(1, R(31) + 692);
    R(3) = R(31) + 388;
    BL(0x808D4460u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808D4480: (by use) */
static void is_166cd0(GM_CTX) {
    I2_FN(0x808D4480u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808D4498u, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 632);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 632, R(0));
            R(3) = R(31);
            BL(0x808D44BCu, hle_fn_2_166AC0);
        }
    } else {
        R(0) = gm_u8(R(31) + 632);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 632, R(0));
            R(3) = R(31);
            BL(0x808D44DCu, hle_fn_2_166C00);
        }
        R(4) = gm_u32(R(31) + 624);
        if (CMPS(R(4), 0) != 0) {
            R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
            gm_set_u16(sp + 8, R(3));
            gm_set_u16(sp + 10, R(5));
            gm_set_u16(sp + 12, R(0));
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(4), 2) != 0) {
                    if (CMPS(R(4), 3) == 0) {
                        if (CMPS(R(5), 0) >= 0) {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 716);
                            R(5) = R(5) + R(0);
                            if (CMPS(R(5), 0) <= 0) {
                                R(5) = 0;
                                gm_set_u32(R(31) + 624, R(5));
                            }
                        } else {
                            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 716);
                            R(5) = R(5) + R(0);
                            if (CMPS(R(5), 0) >= 0) {
                                R(5) = 0;
                                gm_set_u32(R(31) + 624, R(5));
                            }
                        }
                    }
                } else {
                    R(0) = gm_u32(R(31) + 720);
                    R(3) = 3;
                    gm_set_u32(R(31) + 624, R(3));
                    R(0) = divw((int32_t)R(5), (int32_t)R(0));
                    R(3) = (uint32_t)(int16_t)R(0);
                    R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
                    R(0) = R(3) - R(0);
                    gm_set_u16(R(31) + 716, R(0));
                }
            } else {
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 714);
                R(5) = R(5) + R(0);
            }
            R(3) = (uint32_t)(int16_t)gm_u16(sp + 8);
            R(0) = (uint32_t)(int16_t)gm_u16(sp + 12);
            gm_set_u16(sp + 10, R(5));
            gm_set_u16(R(31) + 256, R(3));
            gm_set_u16(R(31) + 258, R(5));
            gm_set_u16(R(31) + 260, R(0));
        }
    }
}

/* 0x808D45B0: (by use) */
static void is_166e00(GM_CTX) {
    I2_FN(0x808D45B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 88;
    NV_R(31, R(3));
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 708);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 710);
    R(8) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = R(5) + R(0);
    R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(5) = (uint32_t)(int16_t)R(0);
    gm_set_u16(sp + 20, R(8));
    LFS(1, R(3) + 648);
    gm_set_u16(sp + 22, R(7));
    gm_set_u16(sp + 24, R(6));
    BL(0x808D45F8u, hle_fn_2_166890);
    LFS(1, sp + 96);
    R(3) = R(31);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 712);
    R(4) = sp + 76;
    BL(0x808D460Cu, hle_fn_2_166950);
    LFS(1, R(31) + 580);
    LFS(0, R(31) + 172);
    R(0) = gm_u32(R(31) + 636);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, sp + 76);
    LFS(4, R(31) + 588);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    LFS(2, R(31) + 180);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[5].d + ctx->f[0].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[2].d);
    LFS(2, sp + 84);
    LFS(0, sp + 88);
    LFS(3, R(31) + 584);
    LFS(1, R(31) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[6].d + ctx->f[0].d);
    STFS(sp + 40, 5);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
    LFS(1, sp + 80);
    STFS(sp + 48, 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
    STFS(sp + 44, 3);
    STFS(sp + 68, 1);
    STFS(sp + 72, 2);
    STFS(sp + 64, 0);
    STFS(R(31) + 660, 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 14880);
        STFS(R(31) + 660, 0);
    }
    R(3) = R(31);
    BL(0x808D468Cu, hle_fn_2_166A10);
    LFS(3, R(31) + 228);
    R(3) = R(31) + 324;
    LFS(2, R(31) + 224);
    R(4) = sp + 52;
    LFS(0, R(31) + 220);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(sp + 60, 3);
    STFS(sp + 52, 0);
    STFS(sp + 56, 4);
    LFS(5, R(31) + 672);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d * ctx->f[5].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[5].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[5].d);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    BL(0x808D46D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(0, sp + 52);
    R(3) = R(31);
    STFS(R(31) + 604, 0);
    LFS(2, R(31) + 584);
    LFS(0, sp + 56);
    STFS(R(31) + 608, 0);
    LFS(0, sp + 60);
    STFS(R(31) + 612, 0);
    LFS(1, sp + 80);
    LFS(0, sp + 92);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    BL(0x808D470Cu, hle_fn_2_166A50);
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(0), 8) != 0) {
        LFS(3, R(31) + 580);
        LFS(0, sp + 76);
        LFS(2, sp + 88);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
        LFS(0, R(31) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(sp + 64, 0);
    } else {
        LFS(1, R(31) + 584);
        LFS(0, R(31) + 176);
        LFS(2, R(31) + 588);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(1, R(31) + 180);
        LFS(0, R(31) + 676);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[1].d);
        LFS(2, R(31) + 580);
        LFS(1, R(31) + 172);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[0].d);
        STFS(sp + 32, 4);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(sp + 36, 3);
        STFS(sp + 28, 1);
        STFS(sp + 64, 1);
        STFS(sp + 72, 3);
        STFS(sp + 68, 0);
    }
    R(3) = 0x80940000u;
    LFS(2, R(31) + 688);
    LFS(0, R(3) - 14880);
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
        cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
        LFS(1, R(31) + 684);
        LFS(0, R(31) + 680);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(31) + 684, 0);
        if (CR_BIT(ctx, 0)) {
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 0))) {
                STFS(R(31) + 684, 2);
            }
        } else {
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 1))) {
                STFS(R(31) + 684, 2);
            }
        }
        LFS(1, sp + 68);
        LFS(0, R(31) + 684);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(sp + 68, 0);
    }
    LFS(1, sp + 68);
    LFS(0, R(31) + 704);
    R(0) = gm_u8(R(31) + 631);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 68, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = 0x80940000u;
        LFS(1, sp + 72);
        LFS(0, R(3) - 14832);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(sp + 72, 0);
    }
    LFS(1, sp + 64);
    R(3) = R(31) + 124;
    LFS(2, sp + 68);
    LFS(3, sp + 72);
    BL(0x808D4820u, PSMTXTrans_801C0BD0);
    LFS(2, sp + 64);
    R(3) = R(31) + 124;
    LFS(1, sp + 68);
    R(4) = sp + 16;
    LFS(0, sp + 72);
    STFS(R(31) + 592, 2);
    R(0) = gm_u16(sp + 20);
    STFS(R(31) + 596, 1);
    STFS(R(31) + 600, 0);
    gm_set_u16(sp + 16, R(0));
    BL(0x808D484Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x808D4860u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808D4874u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 324;
    R(4) = R(31) + 124;
    BL(0x808D4880u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 324;
    R(4) = 0;
    BL(0x808D488Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D48A0: daWmItem_c build (profile WM_ITEM, 667): new daWmItem_c */
static void it_build(GM_CTX) {
    I2_FN(0x808D48A0u);
    R(3) = 528;
    BL(0x808D48B4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D48C0u, hle_fn_2_167120);
    }
}

/* 0x808D48D0: daWmItem_c::daWmItem_c() */
static void it_ctor(GM_CTX) {
    I2_FN(0x808D48D0u);
    NV_R(29, R(3));
    BL(0x808D48F0u, hle___ct__8dActor_cFv);
    R(4) = 0x80980000u;
    R(3) = R(29) + 296;
    R(4) = R(4) + 13384;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808D4904u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(29) + 324;
    BL(0x808D490Cu, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, (R(29) + 388));
    R(3) = R(30);
    BL(0x808D4918u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(4) = 0x80330000u;
    NV_R(31, 0);
    gm_set_u32(R(29) + 444, R(31));
    R(3) = R(3) + 5416;
    R(4) = R(4) - 27176;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 468;
    gm_set_u32(R(29) + 448, R(31));
    gm_set_u32(R(29) + 452, R(31));
    gm_set_u32(R(29) + 456, R(4));
    gm_set_u32(R(29) + 460, R(31));
    gm_set_u32(R(29) + 464, R(31));
    BL(0x808D4950u, hle___ct__12mAllocator_cFv);
    R(0) = gm_u32(R(29) + 4);
    R(3) = 0x80330000u;
    R(3) = R(3) - 27320;
    gm_set_u32(R(29) + 456, R(3));
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(29) + 496, R(31));
    R(3) = R(29);
    gm_set_u8(R(29) + 520, R(31));
    gm_set_u32(R(29) + 524, R(0));
}

/* 0x808D4990: daWmItem_c::dtor (vtable 0x80983448 + 0x48) */
static void it_dtor(GM_CTX) {
    I2_FN(0x808D4990u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 456;
        BL(0x808D49C0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x184u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808D49D0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 324;
        R(4) = (uint32_t)-1;
        BL(0x808D49DCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 296;
        R(4) = (uint32_t)-1;
        BL(0x808D49E8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808D49F4u, hle___dt__8dActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D4A04u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D4A20: daWmItem_c::create (vtable 0x80983448 + 0x8) */
static void it_create(GM_CTX) {
    I2_FN(0x808D4A20u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14824));
    NV_R(30, R(3));
    LFS(0, R(31) + 24);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 20);
    STFS(R(3) + 172, 2);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 2);
    STFS(R(3) + 500, 0);
    STFS(R(3) + 504, 0);
    STFS(R(3) + 508, 0);
    BL(0x808D4A68u, hle_fn_2_167480);
    R(0) = gm_u32(R(30) + 524);
    if (CMPS(R(0), 5) == 0) {
        LFS(0, R(31) + 28);
        STFS(R(30) + 220, 0);
        STFS(R(30) + 224, 0);
        STFS(R(30) + 228, 0);
    }
    R(4) = 0;
    R(0) = 2;
    R(3) = 1;
    gm_set_u8(R(30) + 520, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 521, R(4));
    gm_set_u8(R(30) + 522, R(4));
    gm_set_u8(R(30) + 523, R(4));
    gm_set_u32(R(30) + 512, R(0));
    gm_set_u32(R(30) + 516, R(0));
}

/* 0x808D4AD0: daWmItem_c::execute (vtable 0x80983448 + 0x20) */
static void it_execute(GM_CTX) {
    I2_FN(0x808D4AD0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 521), CMPS(R(0), 0) != 0)) {
        BL(0x808D4B00u, hle_fn_2_167720);
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D4B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u8(R(31) + 522, R(0));
    }
    R(3) = 1;
}

/* 0x808D4B40: daWmItem_c::(by use) virtual (vtable 0x80983448 + 0x50) */
static void it_vf50(GM_CTX) {
    I2_FN(0x808D4B40u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 522), CMPS(R(0), 0) != 0) && (R(0) = gm_u8(R(3) + 523), CMPS(R(0), 0) == 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 522, R(0));
        BL(0x808D4B84u, hle_fn_2_1677A0);
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D4B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808D4BB0: daWmItem_c::(by use) virtual (vtable 0x80983448 + 0x54) */
static void it_vf54(GM_CTX) {
    I2_FN(0x808D4BB0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + 522), CMPS(R(0), 0) != 0) && (R(0) = gm_u8(R(3) + 523), CMPS(R(0), 0) != 0)) {
        R(0) = 0;
        gm_set_u8(R(3) + 522, R(0));
        BL(0x808D4BF4u, hle_fn_2_1677A0);
        R(12) = gm_u32(R(31) + 324);
        R(3) = R(31) + 324;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D4C08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808D4C20: daWmItem_c::doDelete (vtable 0x80983448 + 0x14) */
static void it_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D4C30: (by use) */
static void it_167480(GM_CTX) {
    I2_FN(0x808D4C30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    R(4) = 0x80370000u;
    NV_R(30, 0x80980000u);
    NV_R(31, 0x80940000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(29, R(3));
    NV_R(30, (R(30) + 12992));
    NV_R(31, (R(31) - 14824));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 296;
    BL(0x808D4C7Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = sp + 40;
    R(4) = 0;
    R(5) = 100;
    BL(0x808D4C8Cu, memset_800046B4);
    R(3) = sp + 40;
    R(4) = R(30) + 292;
    R(5) = 99;
    BL(0x808D4C9Cu, strncat_802E1A68);
    R(0) = gm_u32(R(29) + 524);
    NV_R(27, (R(30) + 104));
    R(3) = sp + 40;
    R(5) = 99;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(27) + R(0));
    BL(0x808D4CB8u, strncat_802E1A68);
    R(3) = sp + 40;
    R(4) = R(30) + 300;
    R(5) = 99;
    BL(0x808D4CC8u, strncat_802E1A68);
    R(0) = gm_u32(R(29) + 524);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = sp + 40;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(27) + R(0));
    R(3) = R(3) + 4;
    BL(0x808D4CE8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(29) + 524);
    R(4) = R(30) + 152;
    gm_set_u32(R(29) + 444, R(3));
    R(3) = R(29) + 444;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808D4D04u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(29) + 524);
    NV_R(27, R(3));
    if (CMPS(R(0), 0) != 0 && CMPS(R(0), 5) != 0) {
        gm_set_u32(sp + 24, R(3));
        R(3) = R(29) + 324;
        R(4) = sp + 24;
        R(5) = R(29) + 296;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x808D4D60u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    } else {
        gm_set_u32(sp + 28, R(27));
        R(3) = R(29) + 324;
        R(4) = sp + 28;
        R(5) = R(29) + 296;
        R(6) = 35;
        R(7) = 1;
        R(8) = 0;
        BL(0x808D4D3Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    }
    R(0) = gm_u32(R(29) + 524);
    R(3) = 0x80430000u;
    R(6) = gm_u32(R(3) - 24520);
    R(3) = R(30) + 264;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(30) + 312;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    BL(0x808D4D84u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 448, R(3));
    R(3) = R(29) + 448;
    R(4) = R(30) + 328;
    BL(0x808D4D94u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(28, R(3));
    R(3) = R(29) + 388;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(27));
    R(5) = sp + 16;
    R(6) = R(29) + 296;
    R(7) = 0;
    BL(0x808D4DB8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 36, R(28));
    R(3) = R(29) + 388;
    R(4) = R(29) + 324;
    R(5) = sp + 36;
    R(6) = 0;
    BL(0x808D4DD0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(31) + 24);
    R(3) = R(29) + 324;
    R(4) = R(29) + 388;
    BL(0x808D4DE0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 524);
    if (CMPS(R(0), 0) == 0 || CMPS(R(0), 5) == 0) {
        R(3) = R(29) + 444;
        R(4) = R(30) + 344;
        BL(0x808D4E00u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(29) + 452, R(3));
        R(4) = sp + 12;
        R(5) = sp + 8;
        R(6) = R(29) + 296;
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29) + 456;
        R(7) = 0;
        R(8) = 1;
        gm_set_u32(sp + 12, R(27));
        BL(0x808D4E28u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        R(0) = gm_u32(R(29) + 524);
        LFS(31, R(31) + 16);
        if (CMPS(R(0), 5) == 0) {
            LFS(31, R(31) + 32);
        }
        R(0) = gm_u32(R(29) + 452);
        R(3) = R(29) + 456;
        gm_set_u32(sp + 32, R(0));
        R(4) = R(29) + 324;
        R(5) = sp + 32;
        R(6) = 0;
        R(7) = 1;
        BL(0x808D4E5Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(29) + 324);
        R(3) = R(29) + 324;
        R(4) = R(29) + 456;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D4E74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(29) + 456;
        R(4) = 0;
        BL(0x808D4E84u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, R(31) + 16);
        R(3) = R(29) + 456;
        R(4) = 0;
        BL(0x808D4E94u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29) + 324;
    R(4) = 1;
    BL(0x808D4EA0u, SetupTextures_Item__FPQ23m3d5mdl_ci_800B43D0);
    R(3) = R(29) + 296;
    BL(0x808D4EA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 176;
}

/* 0x808D4ED0: (by use) */
static void it_167720(GM_CTX) {
    I2_FN(0x808D4ED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 512);
    R(0) = gm_u32(R(3) + 516);
    if (CMPS(R(4), R(0)) != 0) {
        R(4) = 0x80980000u;
        gm_set_u32(R(3) + 512, R(0));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 448;
        R(4) = R(4) + 13376;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x808D4F10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 388;
        R(4) = R(31) + 324;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x808D4F28u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80940000u;
        R(3) = R(31) + 324;
        LFS(1, R(4) - 14800);
        R(4) = R(31) + 388;
        BL(0x808D4F3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
}

/* 0x808D4F50: (by use) */
static void it_1677a0(GM_CTX) {
    I2_FN(0x808D4F50u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14824));
    NV_R(30, R(3));
    LFS(0, R(31) + 36);
    R(0) = gm_u32(R(3) + 524);
    STFS(R(3) + 220, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 28);
        STFS(sp + 8, 1);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(sp + 12, 1);
        STFS(sp + 16, 1);
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 0);
    }
    LFS(1, R(3) + 220);
    R(4) = R(30) + 220;
    LFS(0, R(3) + 500);
    LFS(3, R(3) + 224);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(2, R(3) + 504);
    LFS(1, R(3) + 228);
    LFS(0, R(3) + 508);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    STFS(R(3) + 220, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    STFS(R(3) + 224, 2);
    STFS(R(3) + 228, 0);
    R(3) = R(3) + 324;
    BL(0x808D4FE8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(1, R(31) + 40);
    LFS(0, R(30) + 504);
    R(0) = gm_u8(R(30) + 523);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 180);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(3, R(30) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(sp + 20, 3);
    STFS(sp + 28, 1);
    STFS(sp + 24, 0);
    if (!(CR_BIT(ctx, 2))) {
        LFS(0, R(31) + 44);
        STFS(sp + 28, 0);
    }
    LFS(1, sp + 20);
    R(3) = R(30) + 124;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x808D5038u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 324;
    R(4) = R(30) + 124;
    BL(0x808D5044u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 324;
    R(4) = 0;
    BL(0x808D5050u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D5070: (by use) */
static void it_1678c0(GM_CTX) {
    R(5) = 0x809A0000u;
    R(6) = 0x80940000u;
    R(0) = gm_u8(R(5) + 1568);
    R(6) = R(6) - 14824;
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80980000u;
        LFS(3, R(6) + 0);
        R(3) = R(4) + 13004;
        LFS(2, R(6) + 4);
        LFS(1, R(6) + 8);
        R(0) = 1;
        LFS(0, R(6) + 12);
        STFS(R(4) + 13004, 3);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 0);
        gm_set_u8(R(5) + 1568, R(0));
    }
}

/* 0x808D50C0: daWmKiller_c build (profile WM_KILLER, 629): new daWmKiller_c */
static void ki_build(GM_CTX) {
    I2_FN(0x808D50C0u);
    R(3) = 572;
    BL(0x808D50D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D50E0u, hle_fn_2_167940);
    }
}

/* 0x808D50F0: daWmKiller_c::daWmKiller_c() */
static void ki_ctor(GM_CTX) {
    I2_FN(0x808D50F0u);
    NV_R(30, R(3));
    BL(0x808D510Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 13680;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808D5128u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(30) + 424;
    BL(0x808D5130u, hle_fn_8016A2F0);
    NV_R(31, (R(30) + 436));
    R(3) = R(31);
    BL(0x808D513Cu, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(0) = 0;
    R(3) = R(3) + 5416;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 520, R(0));
}

/* 0x808D5170: daWmKiller_c::dtor (vtable 0x80983570 + 0x48) */
static void ki_dtor(GM_CTX) {
    I2_FN(0x808D5170u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x1B4u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808D51A4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808D51B0u, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808D51BCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D51D4u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D51E0u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D51ECu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D51FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D5220: daWmKiller_c::create (vtable 0x80983570 + 0x8) */
static void ki_create(GM_CTX) {
    I2_FN(0x808D5220u);
    NV_R(31, R(3));
    BL(0x808D5238u, hle_fn_2_167D00);
    R(3) = R(31);
    BL(0x808D5240u, hle_fn_2_167EF0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14752);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D526Cu, hle_fn_2_167C40);
    R(3) = R(31);
    BL(0x808D5274u, hle_fn_2_167F80);
    R(3) = 1;
}

/* 0x808D5290: daWmKiller_c::execute (vtable 0x80983570 + 0x20) */
static void ki_execute(GM_CTX) {
    I2_FN(0x808D5290u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808D52B8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D52D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = sp + 8;
    R(4) = R(4) - 14776;
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 16);
    BL(0x808D52ECu, hle_fn_800FC5C0);
    R(6) = 0x809A0000u;
    LFS(5, sp + 8);
    R(5) = R(6) + 1640;
    LFS(4, sp + 12);
    LFS(3, sp + 16);
    R(3) = R(30);
    LFS(2, sp + 20);
    R(4) = 0;
    LFS(1, sp + 24);
    LFS(0, sp + 28);
    STFS(R(6) + 1640, 5);
    STFS(R(5) + 4, 4);
    STFS(R(5) + 8, 3);
    STFS(R(5) + 12, 2);
    STFS(R(5) + 16, 1);
    STFS(R(5) + 20, 0);
    BL(0x808D5330u, hle_fn_2_168470);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 528, R(0));
    } else {
        R(0) = gm_u8(R(30) + 528);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 528, R(0));
            R(3) = gm_u32(R(30) + 532);
            BL(0x808D5360u, hle_fn_2_169520);
        }
    }
    R(3) = R(30);
    BL(0x808D5368u, hle_fn_2_168350);
    R(4) = 0x80940000u;
    R(3) = R(30) + 424;
    LFS(0, R(4) - 14776);
    STFS(R(30) + 220, 0);
    STFS(R(30) + 224, 0);
    STFS(R(30) + 228, 0);
    R(12) = gm_u32(R(30) + 424);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D5390u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808D5398u, hle_fn_2_167F80);
    R(3) = 1;
}

/* 0x808D53C0: daWmKiller_c::draw (vtable 0x80983570 + 0x2C) */
static void ki_draw(GM_CTX) {
    I2_FN(0x808D53C0u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D53DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808D53F0: (by use) */
static void ki_167c40(GM_CTX) {
    I2_FN(0x808D53F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808D5408u, hle_fn_2_167F80);
    R(4) = R(31);
    R(3) = sp + 44;
    BL(0x808D5414u, hle_fn_2_1680C0);
    R(4) = R(31);
    R(3) = sp + 32;
    BL(0x808D5420u, hle_fn_2_168190);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0;
    gm_set_u32(R(31) + 524, R(3));
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    gm_set_u8(R(31) + 528, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(5, R(31) + 512);
        R(3) = R(31);
        LFS(4, R(31) + 508);
        R(4) = sp + 8;
        LFS(3, R(31) + 504);
        LFS(2, R(31) + 180);
        LFS(1, R(31) + 176);
        LFS(0, R(31) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d - ctx->f[2].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d - ctx->f[1].d);
        STFS(sp + 20, 3);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
        STFS(sp + 24, 4);
        STFS(sp + 28, 5);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x808D5484u, hle_fn_800F6410);
    }
}

/* 0x808D54A0: daWmKiller_c::doDelete (vtable 0x80983570 + 0x14) */
static void ki_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D54B0: (by use) */
static void ki_167d00(GM_CTX) {
    I2_FN(0x808D54B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80980000u);
    NV_R(30, (R(30) + 13504));
    NV_R(29, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808D54F0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(29) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(5) = R(30) + 120;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = R(30) + 136;
        R(3) = R(3) + 4;
        BL(0x808D5514u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(sp + 36, R(3));
        R(3) = sp + 36;
        R(4) = R(30) + 136;
        BL(0x808D5524u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        NV_R(31, R(3));
        R(3) = R(29) + 424;
        R(4) = sp + 12;
        R(5) = R(29) + 396;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x808D5548u, hle_fn_8016A3A0);
        R(4) = gm_u32(R(30) + 92);
        R(3) = sp + 36;
        BL(0x808D5554u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(29) + 436;
        R(4) = sp + 28;
        R(5) = sp + 24;
        gm_set_u32(sp + 28, R(31));
        R(6) = R(29) + 396;
        R(7) = 0;
        BL(0x808D5574u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        NV_R(31, 0x80940000u);
        R(0) = 1;
        gm_set_u8(R(29) + 488, R(0));
        R(3) = R(29) + 436;
        LFS(1, R(31) - 14748);
        BL(0x808D558Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 14748);
        R(3) = R(29) + 436;
        BL(0x808D5598u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(12) = gm_u32(R(29) + 424);
        R(3) = R(29) + 424;
        R(4) = R(29) + 436;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D55B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(5) = R(30) + 120;
            R(3) = gm_u32(R(3) - 24520);
            R(4) = R(30) + 148;
            R(3) = R(3) + 4;
            BL(0x808D55D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
            gm_set_u32(sp + 32, R(3));
            R(3) = sp + 32;
            R(4) = R(30) + 148;
            BL(0x808D55E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            NV_R(31, R(3));
            R(3) = R(29) + 424;
            R(4) = sp + 8;
            R(5) = R(29) + 396;
            R(6) = 32;
            R(7) = 1;
            R(8) = 0;
            BL(0x808D5608u, hle_fn_8016A3A0);
            R(4) = gm_u32(R(30) + 112);
            R(3) = sp + 32;
            BL(0x808D5614u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 16, R(3));
            R(3) = R(29) + 436;
            R(4) = sp + 20;
            R(5) = sp + 16;
            gm_set_u32(sp + 20, R(31));
            R(6) = R(29) + 396;
            R(7) = 0;
            BL(0x808D5634u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            NV_R(31, 0x80940000u);
            R(0) = 1;
            gm_set_u8(R(29) + 488, R(0));
            R(3) = R(29) + 436;
            LFS(1, R(31) - 14748);
            BL(0x808D564Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(31) - 14748);
            R(3) = R(29) + 436;
            BL(0x808D5658u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(12) = gm_u32(R(29) + 424);
            R(3) = R(29) + 424;
            R(4) = R(29) + 436;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D5670u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(29) + 424;
    BL(0x808D5678u, hle_fn_800F2A20);
    R(3) = R(29) + 396;
    BL(0x808D5680u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808D56A0: (by use) */
static void ki_167ef0(GM_CTX) {
    I2_FN(0x808D56A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u32(R(29) + 4);
        R(4) = R(29);
        LFS(2, R(29) + 500);
        R(6) = sp + 8;
        R(0) = rotl32(R(0), 8) & 0xFF00u;
        LFS(1, R(29) + 496);
        LFS(0, R(29) + 492);
        R(5) = R(30) | R(0);
        STFS(sp + 8, 0);
        R(3) = 630;
        R(7) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x808D56FCu, hle_fn_800F2A00);
        NV_R(30, (R(30) + 1));
        gm_set_u32(R(31) + 532, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
        NV_R(31, (R(31) + 4));
        if (!(CR_BIT(ctx, 0))) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808D5730: (by use) */
static void ki_167f80(GM_CTX) {
    I2_FN(0x808D5730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808D577Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808D57A8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808D57B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808D57C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808D57CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D57E0: daWmKiller_c::processCutsceneCommand (vtable 0x80983570 + 0x60) */
static void ki_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D57E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D581Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) != 0 && CMPS(R(30), 56) == 0) {
                R(3) = R(29);
                R(4) = 1;
                BL(0x808D5840u, hle_fn_2_168470);
                gm_set_u8(R(29) + 520, R(3));
            }
            R(0) = 1;
            gm_set_u8(R(29) + 313, R(0));
        }
    }
}

/* 0x808D5870: (by use) */
static void ki_1680c0(GM_CTX) {
    I2_FN(0x808D5870u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(4) + 424;
    BL(0x808D5898u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, 0x80980000u);
    R(3) = sp + 8;
    R(4) = R(31) + 13664;
    BL(0x808D58ACu, hle_fn_80164F00);
    R(4) = 0x80940000u;
    LFS(0, R(30) + 176);
    LFS(1, R(4) - 14744);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(3, R(30) + 180);
    LFS(2, R(30) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(29) + 0, 2);
    STFS(R(29) + 4, 0);
    STFS(R(29) + 8, 3);
    if (!(CR_BIT(ctx, 0))) {
        R(3) = sp + 12;
        R(4) = R(30) + 424;
        R(5) = R(31) + 13664;
        BL(0x808D58E8u, hle_fn_800FC4F0);
        LFS(0, sp + 12);
        STFS(R(29) + 0, 0);
        LFS(0, sp + 16);
        STFS(R(29) + 4, 0);
        LFS(0, sp + 20);
        STFS(R(29) + 8, 0);
    }
    LFS(0, R(29) + 0);
    STFS(R(30) + 492, 0);
    LFS(0, R(29) + 4);
    STFS(R(30) + 496, 0);
    LFS(0, R(29) + 8);
    STFS(R(30) + 500, 0);
}

/* 0x808D5940: (by use) */
static void ki_168190(GM_CTX) {
    I2_FN(0x808D5940u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = gm_u32(R(5) + 13564);
    R(5) = 4;
    BL(0x808D5970u, memcpy_80004364);
    R(4) = gm_u32(R(31) + 4);
    R(3) = 0x80430000u;
    R(0) = 0;
    R(5) = gm_u8(sp + 11);
    R(4) = R(4) & 0xFFu;
    gm_set_u8(sp + 12, R(0));
    R(0) = (uint32_t)(int8_t)R(4);
    R(3) = gm_u32(R(3) - 24180);
    R(0) = R(5) + R(0);
    gm_set_u8(sp + 11, R(0));
    R(5) = R(30);
    R(4) = sp + 8;
    BL(0x808D59A4u, hle_fn_801006E0);
    LFS(0, R(30) + 0);
    STFS(R(31) + 504, 0);
    LFS(0, R(30) + 4);
    STFS(R(31) + 508, 0);
    LFS(0, R(30) + 8);
    STFS(R(31) + 512, 0);
}

/* 0x808D59E0: (by use) */
static void ki_168230(GM_CTX) {
    if (CMPS(R(4), 0) < 0) {
        R(3) = 1;
    } else {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = 0;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 532);
        R(0) = gm_u32(R(3) + 432);
        if (CMPS(R(0), 2) == 0 && (R(0) = gm_u8(R(3) + 505), CMPS(R(0), 0) != 0)) {
            R(4) = 1;
        }
        R(3) = R(4);
    }
}

/* 0x808D5A30: (by use) */
static void ki_168280(GM_CTX) {
    if (CMPS(R(4), 0) >= 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = 1;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 532);
        gm_set_u8(R(3) + 516, R(4));
    }
}

/* 0x808D5A50: (by use) */
static void ki_1682a0(GM_CTX) {
    if (CMPS(R(4), 0) >= 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 532);
        gm_set_u8(R(3) + 504, R(5));
    }
}

/* 0x808D5A70: (by use) */
static void ki_1682c0(GM_CTX) {
    I2_FN(0x808D5A70u);
    R(4) = 0x80940000u;
    LFS(1, R(4) - 14740);
    NV_R(31, R(3));
    R(3) = R(3) + 436;
    BL(0x808D5A94u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 436;
    LFS(1, R(4) - 14748);
    BL(0x808D5AA4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = 0x80430000u;
    R(6) = 0x80980000u;
    R(3) = gm_u32(R(3) - 23956);
    R(5) = R(31) + 424;
    R(6) = R(6) + 13672;
    R(4) = 19;
    R(7) = 0;
    R(8) = 0;
    BL(0x808D5AC8u, hle_fn_80103310);
    R(3) = 0x80430000u;
    R(5) = R(31) + 172;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 99;
    R(6) = 1;
    BL(0x808D5AE0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
}

/* 0x808D5B00: (by use) */
static void ki_168350(GM_CTX) {
    I2_FN(0x808D5B00u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(29, R(3));
    R(3) = 629;
    BL(0x808D5B30u, hle_fn_8006C500);
    R(4) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = gm_u32(R(4) - 24160);
    NV_R(30, R(3));
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = 0x80940000u;
        NV_R(31, (uint32_t)-1);
        R(3) = R(3) - 14776;
        LFS(31, R(3) + 4);
        for (;;) {
            if (CMPS(R(30), 0) == 0) {
                break;
            } else {
                GM_LOOP();
                LFS(2, R(30) + 512);
                R(3) = sp + 20;
                LFS(1, R(30) + 508);
                R(4) = sp + 8;
                LFS(0, R(30) + 504);
                STFS(sp + 8, 0);
                STFS(sp + 12, 1);
                STFS(sp + 16, 2);
                BL(0x808D5B94u, fn_801C1650);
                BL(0x808D5B98u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                ctx->f[0].u = ctx->f[1].u & ~0x8000000000000000ull;
                ctx->f[0].d = frsp(ctx->f[0].d);
                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(30) + 4);
                    R(0) = R(0) & 0xFFu;
                    gm_set_u32(R(29) + 516, R(0));
                } else {
                    R(0) = gm_u32(R(30) + 4);
                    R(3) = gm_u32(R(29) + 516);
                    R(0) = R(0) & 0xFFu;
                    if (CMPS(R(3), R(0)) == 0) {
                        gm_set_u32(R(29) + 516, R(31));
                    }
                }
                R(4) = R(30);
                R(3) = 629;
                BL(0x808D5BE4u, hle_fn_8006C500);
                NV_R(30, R(3));
                continue;
            }
        }
    }
}

/* 0x808D5C20: (by use) */
static void ki_168470(GM_CTX) {
    I2_FN(0x808D5C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2) && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24148), BL(0x808D5C4Cu, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 56) == 0)) {
        R(3) = gm_u8(R(30) + 520);
    } else {
        R(0) = gm_u32(R(30) + 4);
        R(0) = R(0) & 0xFFu;
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            R(4) = R(30) + 296;
            R(3) = gm_u32(R(3) - 23932);
            R(3) = R(3) + 1272;
            BL(0x808D5C7Cu, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c);
        } else {
            NV_R(31, 0x80430000u);
            NV_R(30, 0);
            R(3) = gm_u32(R(31) - 24160);
            BL(0x808D5C90u, hle_fn_2_1994A0);
            if (CMPS(R(3), 23) == 0 || (R(3) = gm_u32(R(31) - 24160), BL(0x808D5CA0u, hle_fn_2_1994A0), CMPS(R(3), 37) == 0) || (R(3) = gm_u32(R(31) - 24160), BL(0x808D5CB0u, hle_fn_2_199480), CMPS(R(3), 37) == 0) || (R(3) = gm_u32(R(31) - 24160), BL(0x808D5CC0u, hle_fn_2_199480), CMPS(R(3), 23) == 0)) {
                NV_R(30, 1);
            }
            BL(0x808D5CD0u, hle_fn_2_168560);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            R(0) = 0;
            if (CR_BIT(ctx, 2) && CMPS(R(3), 0) != 0) {
                R(0) = 1;
            }
            R(3) = R(0);
        }
    }
}

/* 0x808D5D10: (by use) */
static void ki_168560(GM_CTX) {
    I2_FN(0x808D5D10u);
    R(3) = 629;
    R(4) = 0;
    BL(0x808D5D34u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(31, 0x80430000u);
    for (;;) {                                  /* (the Bullet Bills: is one in view?) */
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + 4);
        R(0) = R(0) & 0xFFu;
        if (CMPS(R(0), 1) >= 0 && (R(3) = gm_u32(R(31) - 23932), R(4) = R(30) + 296, R(3) = R(3) + 1272, BL(0x808D5D64u, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c), CMPS(R(3), 0) != 0)) {
            NV_R(29, 1);
            break;
        }
        R(4) = R(30);
        R(3) = 629;                             /* WM_KILLER */
        BL(0x808D5D80u, hle_search__7fBase_cF6ActorsP7fBase_c);
        NV_R(30, R(3));
    }
    R(3) = R(29);
}

/* 0x808D5DB0: the unit's static init */
static void ki_sinit(GM_CTX) {
    I2_FN(0x808D5DB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14776;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 40);
    R(6) = R(6) + 13520;
    LFS(1, R(5) + 44);
    LFS(0, R(5) + 48);
    R(4) = 0x808D0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 24128;
    R(5) = R(5) + 1576;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D5E14u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1588, R(0));
}

/* 0x808D5E40: the unit's static destroy */
static void ki_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 13520;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D5E60: daWmKillerBullet_c build (profile WM_KILLERBULLET, 630): new daWmKillerBullet_c */
static void kl_build(GM_CTX) {
    I2_FN(0x808D5E60u);
    R(3) = 520;
    BL(0x808D5E74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D5E80u, hle_fn_2_1686E0);
    }
}

/* 0x808D5E90: daWmKillerBullet_c::daWmKillerBullet_c() */
static void kl_ctor(GM_CTX) {
    I2_FN(0x808D5E90u);
    NV_R(31, R(3));
    BL(0x808D5EA8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 14416;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808D5EBCu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 420;
    BL(0x808D5EC4u, hle_fn_8016A2F0);
    R(0) = 0;
    gm_set_u8(R(31) + 468, R(0));
    R(3) = R(31);
}

/* 0x808D5EF0: daWmKillerBullet_c::dtor (vtable 0x80983850 + 0x48) */
static void kl_dtor(GM_CTX) {
    I2_FN(0x808D5EF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 508);
        R(4) = 0x80980000u;
        R(4) = R(4) + 14416;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D5F48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(30) + 512);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D5F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(30) + 420;
        R(4) = (uint32_t)-1;
        BL(0x808D5F78u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808D5F84u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D5F98u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D5FA4u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D5FB0u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D5FC0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D5FE0: daWmKillerBullet_c::create (vtable 0x80983850 + 0x8) */
static void kl_create(GM_CTX) {
    I2_FN(0x808D5FE0u);
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x808D5FFCu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(0) = 0;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, R(0));
        gm_set_u8(R(3) + 13, R(0));
        gm_set_u8(R(3) + 14, R(0));
        gm_set_u32(R(3) + 24, R(0));
    }
    R(5) = 0x80980000u;
    gm_set_u32(R(31) + 512, R(3));
    R(5) = R(5) + 14008;
    R(0) = (uint32_t)-1;
    R(4) = R(5) + 80;
    gm_set_u32(R(3) + 24, R(4));
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 80);
    R(4) = R(4) - 1;
    gm_set_u32(R(3) + 4, R(4));
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 82);
    gm_set_u32(R(3) + 8, R(4));
    R(3) = R(31);
    gm_set_u32(R(31) + 484, R(0));
    BL(0x808D6064u, hle_fn_2_168C50);
    R(3) = R(31);
    BL(0x808D606Cu, hle_fn_2_168960);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 64;
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14720);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D6098u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80980000u;
        R(4) = 0x80940000u;
        R(5) = R(5) + 8388;
        gm_set_u32(R(3) + 0, R(5));
        LFS(0, R(4) - 14716);
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(4) = 0x80980000u;
    gm_set_u32(R(31) + 508, R(3));
    R(4) = R(4) + 14008;
    R(0) = R(4) + 40;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(31);
    BL(0x808D60E0u, hle_fn_2_168D20);
    R(3) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 517, R(3));
    R(3) = 1;
    gm_set_u8(R(31) + 444, R(0));
}

/* 0x808D6110: (by use) */
static void kl_168960(GM_CTX) {
    I2_FN(0x808D6110u);
    NV_R(31, 0x809A0000u);
    NV_R(31, (R(31) + 1592));
    NV_R(30, R(3));
    BL(0x808D6134u, hle_fn_2_168E30);
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x808D6148u, hle_fn_2_169390);
        gm_set_u32(R(30) + 436, R(3));
        R(3) = R(30);
        BL(0x808D6154u, hle_fn_2_169470);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            R(4) = R(31) + 16;
            BL(0x808D616Cu, hle_fn_800F6410);
            LFS(0, R(31) + 28);
            R(3) = 0x80980000u;
            STFS(R(30) + 172, 0);
            R(4) = R(31) + 28;
            R(3) = R(3) + 14008;
            LFS(0, R(4) + 4);
            STFS(R(30) + 176, 0);
            LFS(0, R(4) + 8);
            STFS(R(30) + 180, 0);
            LFS(0, R(3) + 4);
            STFS(R(30) + 220, 0);
            STFS(R(30) + 224, 0);
            STFS(R(30) + 228, 0);
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(30);
                R(4) = R(31) + 16;
                BL(0x808D61B8u, hle_fn_800F6410);
                LFS(2, R(31) + 28);
                R(4) = 0x80980000u;
                STFS(R(30) + 172, 2);
                R(5) = R(31) + 28;
                R(4) = R(4) + 14008;
                R(3) = R(30);
                LFS(1, R(5) + 4);
                STFS(R(30) + 176, 1);
                LFS(0, R(5) + 8);
                STFS(R(30) + 180, 0);
                LFS(3, R(4) + 4);
                STFS(R(30) + 220, 3);
                STFS(R(30) + 224, 3);
                STFS(R(30) + 228, 3);
                R(0) = gm_u32(R(31) + 40);
                R(0) = (uint32_t)((int32_t)R(0) * 24);
                R(4) = R(4) + R(0);
                LFS(3, R(4) + 96);
                STFS(R(30) + 268, 3);
                STFS(R(30) + 492, 2);
                STFS(R(30) + 496, 1);
                STFS(R(30) + 500, 0);
                BL(0x808D6214u, hle_fn_2_169050);
            }
        }
    }
}

/* 0x808D6230: daWmKillerBullet_c::execute (vtable 0x80983850 + 0x20) */
static void kl_execute(GM_CTX) {
    I2_FN(0x808D6230u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 512);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D625Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(3) = R(31);
    BL(0x808D626Cu, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808D627Cu, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D6298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 432);
    if ((CMPS(R(0), 3) == 0 || ((R(3) = R(31), BL(0x808D62ACu, FUN_80915600__11dCsSeqMng_cFv_80915610), CMPS(R(3), 0) != 0) && (R(3) = R(31), BL(0x808D62BCu, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 56) == 0)) || (R(0) = gm_u8(R(30) + 517), CMPS(R(0), 0) != 0) || (R(3) = R(31), BL(0x808D62D8u, FUN_80915600__11dCsSeqMng_cFv_80915610), CMPS(R(3), 0) == 0)) && (R(3) = R(31), BL(0x808D62E8u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 77) != 0) && (R(3) = R(31), BL(0x808D62F8u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 76) != 0)) {
        R(0) = gm_u32(R(30) + 432);
        R(4) = 0x80940000u;
        R(4) = R(4) - 14712;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808D631Cu, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(0) = gm_u8(R(30) + 468);
    if (CMPS(R(0), 0) != 0 && (R(3) = R(31), BL(0x808D6334u, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 86) != 0)) {
        R(3) = gm_u32(R(30) + 508);
        BL(0x808D6344u, hle_fn_801037C0);
    }
    R(4) = 0x80980000u;
    R(3) = R(30);
    R(4) = R(4) + 14008;
    LFS(1, R(4) + 16);
    LFS(2, R(4) + 20);
    BL(0x808D635Cu, hle_fn_800F6910);
    R(3) = R(30);
    BL(0x808D6364u, hle_fn_2_168D20);
    R(3) = 1;
}

/* 0x808D6380: daWmKillerBullet_c::draw (vtable 0x80983850 + 0x2C) */
static void kl_draw(GM_CTX) {
    I2_FN(0x808D6380u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 432);
    if ((CMPS(R(0), 0) != 0 && CMPS(R(0), 1) != 0) || (R(0) = gm_u32(R(3) + 4), R(0) = rotl32(R(0), 16) & 0xFFFFu, CMPS(R(0), 1) == 0)) {
        { uint32_t ea_ = R(3) + 420; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D63C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        R(4) = 1;
        BL(0x808D63D4u, hle_fn_800F6920);
    }
    R(3) = 1;
}

/* 0x808D63F0: daWmKillerBullet_c::doDelete (vtable 0x80983850 + 0x14) */
static void kl_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D6400: (by use) */
static void kl_168c50(GM_CTX) {
    I2_FN(0x808D6400u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, 0x80980000u);
    NV_R(31, (R(31) + 13944));
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808D643Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 388;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 408;
    R(3) = R(3) + 4;
    BL(0x808D6454u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 408;
    BL(0x808D6464u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 420;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D6484u, hle_fn_8016A3A0);
    R(3) = R(30) + 420;
    BL(0x808D648Cu, hle_fn_800F2A30);
    R(3) = R(30) + 392;
    BL(0x808D6494u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(31) + 416;
    R(3) = R(30);
    R(6) = R(4);
    R(5) = R(31) + 432;
    R(7) = 1;
    BL(0x808D64ACu, hle_fn_800F6710);
}

/* 0x808D64D0: (by use) */
static void kl_168d20(GM_CTX) {
    I2_FN(0x808D64D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(6, R(4) - 14652);
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    LFS(0, R(3) + 228);
    LFS(4, R(3) + 224);
    LFS(5, R(3) + 220);
    STFS(sp + 52, 5);
    STFS(sp + 56, 4);
    STFS(sp + 60, 0);
    R(4) = gm_u32(R(3) + 508);
    R(3) = R(3) + 124;
    STFS(sp + 64, 1);
    LFS(7, R(4) + 12);
    STFS(sp + 68, 2);
    ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[6].d * ctx->f[7].d);
    STFS(sp + 72, 3);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d + ctx->f[7].d);
    gm_set_u16(sp + 20, R(6));
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[7].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[7].d);
    gm_set_u16(sp + 22, R(5));
    gm_set_u16(sp + 24, R(0));
    STFS(sp + 40, 6);
    STFS(sp + 44, 6);
    STFS(sp + 48, 6);
    STFS(sp + 28, 7);
    STFS(sp + 32, 7);
    STFS(sp + 36, 7);
    STFS(sp + 52, 5);
    STFS(sp + 56, 4);
    STFS(sp + 60, 0);
    BL(0x808D6578u, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808D65A4u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808D65B0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = sp + 52;
    BL(0x808D65BCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808D65C8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D65E0: (by use) */
static void kl_168e30(GM_CTX) {
    I2_FN(0x808D65E0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 484);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23956);
        BL(0x808D660Cu, hle_endEffect__18dWmEffectManager_cFi);
        R(0) = (uint32_t)-1;
        gm_set_u32(R(31) + 484, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 432, R(0));
}

/* 0x808D6630: (by use) a state (the member pointer at 0x8093C688) */
static void kl_state0(GM_CTX) {
    I2_FN(0x808D6630u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0xFFFFu;
    if (CMPS(R(0), 0) == 0 && (BL(0x808D6654u, hle_fn_2_1694D0), CMPS(R(3), 0) != 0)) {
        R(3) = R(31);
        BL(0x808D6664u, hle_fn_2_168F20);
    }
}

/* 0x808D6680: (by use) */
static void kl_168ed0(GM_CTX) {
    R(0) = 4;
    gm_set_u32(R(3) + 432, R(0));
    hle_fn_2_169DE0(ctx, base);
}

/* 0x808D6690: (by use) a state (the member pointer at 0x8093C6B8) */
static void kl_state4(GM_CTX) {
    I2_FN(0x808D6690u);
    NV_R(31, R(3));
    BL(0x808D66A8u, hle_fn_2_169ED0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808D66B8u, hle_fn_2_168F20);
    }
}

/* 0x808D66D0: (by use) */
static void kl_168f20(GM_CTX) {
    I2_FN(0x808D66D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808D66E8u, hle_fn_2_1694D0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 516, R(0));
        R(3) = R(31);
        BL(0x808D6700u, hle_fn_2_168E30);
    } else {
        R(3) = R(31);
        BL(0x808D670Cu, hle_fn_2_169470);
        R(3) = R(31);
        BL(0x808D6714u, hle_fn_2_1694E0);
        LFS(0, R(3) + 20);
        R(0) = 1;
        R(4) = gm_u32(R(31) + 484);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        gm_set_u32(R(31) + 432, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(sp + 12);
        gm_set_u32(R(31) + 440, R(0));
        if (!(CR_BIT(ctx, 0))) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23956);
            BL(0x808D6748u, hle_endEffect__18dWmEffectManager_cFi);
            R(0) = (uint32_t)-1;
            gm_set_u32(R(31) + 484, R(0));
        }
        R(3) = R(31);
        BL(0x808D6758u, hle_fn_800F6CB0);
    }
}

/* 0x808D6770: (by use) a state (the member pointer at 0x8093C694) */
static void kl_state1(GM_CTX) {
    I2_FN(0x808D6770u);
    NV_R(31, R(3));
    BL(0x808D6788u, hle_fn_2_1694D0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 516, R(0));
        R(3) = R(31);
        BL(0x808D67A0u, hle_fn_2_168E30);
    } else {
        R(3) = R(31);
        BL(0x808D67ACu, hle_fn_2_169500);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 504, R(0));
        }
        R(0) = gm_u8(R(31) + 504);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(31) + 440);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 440, R(0));
            } else {
                R(3) = R(31);
                BL(0x808D67E8u, hle_fn_2_169170);
            }
        }
    }
}

/* 0x808D6800: (by use) */
static void kl_169050(GM_CTX) {
    I2_FN(0x808D6800u);
    R(4) = 0x80980000u;
    R(6) = 0x80980000u;
    R(0) = 0;
    R(4) = R(4) + 14008;
    R(9) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = R(31) + 420;
    R(6) = R(6) + 14392;
    gm_set_u32(R(3) + 448, R(0));
    R(0) = 3;
    R(7) = R(31) + 256;
    R(8) = R(31) + 220;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 78);
    gm_set_u32(R(3) + 440, R(4));
    R(4) = 20;
    gm_set_u32(R(3) + 432, R(0));
    R(3) = gm_u32(R(9) - 23956);
    BL(0x808D6858u, hle_fn_80103410);
    gm_set_u32(R(31) + 484, R(3));
}

/* 0x808D6870: (by use) a state (the member pointer at 0x8093C6AC) */
static void kl_state3(GM_CTX) {
    I2_FN(0x808D6870u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 440);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 440, R(0));
    } else {
        BL(0x808D68A0u, fn_8006CC00);
        R(3) = R(31);
        BL(0x808D68A8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(31) + 172;
        R(4) = R(31) + 492;
        BL(0x808D68B4u, fn_801C1650);
        BL(0x808D68B8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        R(3) = 0x80980000u;
        LFS(0, R(3) + 14008);
        ctx->f[1].d = frsp(ctx->f[1].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(4) = gm_u32(R(31) + 484);
            if (CMPS(R(4), 0) >= 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23956);
                BL(0x808D68E8u, hle_endEffect__18dWmEffectManager_cFi);
                R(0) = (uint32_t)-1;
                gm_set_u32(R(31) + 484, R(0));
            }
            R(0) = 0;
            gm_set_u8(R(31) + 292, R(0));
        }
        R(3) = R(31);
        BL(0x808D6900u, hle_fn_2_1698B0);
    }
}

/* 0x808D6920: (by use) */
static void kl_169170(GM_CTX) {
    I2_FN(0x808D6920u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808D6938u, hle_fn_2_1694E0);
    LFS(0, R(3) + 12);
    R(3) = 0x80980000u;
    STFS(R(31) + 268, 0);
    R(3) = R(3) + 14008;
    R(0) = gm_u32(R(31) + 4);
    R(7) = 2;
    LFS(0, R(3) + 4);
    R(6) = 0;
    STFS(R(31) + 220, 0);
    R(0) = R(0) & 0xFFu;
    R(5) = gm_u32(R(31) + 436);
    R(3) = R(31);
    STFS(R(31) + 224, 0);
    R(4) = sp + 8;
    STFS(R(31) + 228, 0);
    gm_set_u32(R(31) + 432, R(7));
    gm_set_u8(R(31) + 444, R(6));
    gm_set_u32(R(31) + 448, R(6));
    gm_set_u32(R(31) + 460, R(6));
    gm_set_u32(R(5) + 524, R(0));
    gm_set_u8(R(31) + 504, R(6));
    R(5) = gm_u32(R(31) + 436);
    LFS(0, R(31) + 180);
    LFS(4, R(5) + 512);
    LFS(3, R(5) + 508);
    LFS(2, R(5) + 504);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[4].d - ctx->f[0].d);
    LFS(1, R(31) + 176);
    LFS(0, R(31) + 172);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
    STFS(sp + 20, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(sp + 24, 3);
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 5);
    BL(0x808D69D0u, hle_fn_800F6410);
    R(3) = gm_u32(R(31) + 436);
    BL(0x808D69D8u, hle_fn_2_1682C0);
    R(3) = 10;
    R(0) = 1;
    gm_set_u32(R(31) + 488, R(3));
    gm_set_u8(R(31) + 505, R(0));
}

/* 0x808D6A00: (by use) a state (the member pointer at 0x8093C6A0) */
static void kl_state2(GM_CTX) {
    I2_FN(0x808D6A00u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 505, R(0));
    BL(0x808D6A28u, fn_8006CC00);
    R(3) = R(31);
    BL(0x808D6A30u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(31, R(31) + 268);
    R(3) = R(31);
    BL(0x808D6A3Cu, hle_fn_2_1694E0);
    LFS(0, R(3) + 16);
    R(3) = gm_u32(R(31) + 488);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[0].d);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    STFS(R(31) + 268, 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 488, R(0));
    } else {
        R(0) = gm_u32(R(31) + 484);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 0x80430000u;
            R(6) = 0x80980000u;
            R(3) = gm_u32(R(3) - 23956);
            R(5) = R(31) + 420;
            R(6) = R(6) + 14392;
            R(7) = R(31) + 256;
            R(8) = R(31) + 220;
            R(4) = 20;
            BL(0x808D6A90u, hle_fn_80103410);
            gm_set_u32(R(31) + 484, R(3));
        }
    }
    R(3) = R(31);
    BL(0x808D6A9Cu, hle_fn_2_1695B0);
    R(4) = gm_u32(R(31) + 436);
    R(3) = R(31) + 172;
    R(4) = R(4) + 172;
    BL(0x808D6AACu, fn_801C1650);
    BL(0x808D6AB0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    R(3) = 0x80980000u;
    LFS(0, R(3) + 14008);
    ctx->f[1].d = frsp(ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        R(3) = R(31);
        BL(0x808D6AD0u, hle_fn_2_1694D0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x808D6AE0u, hle_fn_2_168E30);
        } else {
            R(3) = R(31);
            BL(0x808D6AECu, hle_fn_2_168F20);
        }
    }
    R(3) = gm_u32(R(31) + 512);
    R(0) = gm_u8(R(3) + 13);
    if (CMPS(R(0), 0) != 0) {
        R(6) = 0x80940000u;
        R(0) = 0;
        gm_set_u32(R(31) + 448, R(0));
        R(4) = 1;
        R(3) = gm_u32(R(31) + 508);
        R(5) = (uint32_t)-1;
        LFS(1, R(6) - 14716);
        BL(0x808D6B1Cu, hle_fn_801038F0);
    }
    R(3) = R(31);
    BL(0x808D6B24u, hle_fn_2_1698B0);
}

/* 0x808D6B40: (by use) */
static void kl_169390(GM_CTX) {
    I2_FN(0x808D6B40u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 629;
    BL(0x808D6B60u, hle_fn_8006C500);
    for (;;) {
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        } else {
            GM_LOOP();
            R(4) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(31) + 4);
            R(4) = R(4) & 0xFFu;
            R(0) = rotl32(R(0), 24) & 0xFFu;
            if (CMPS(R(4), R(0)) == 0) {
                return;
            } else {
                R(4) = R(3);
                R(3) = 629;
                BL(0x808D6B8Cu, hle_fn_8006C500);
                continue;
            }
        }
    }
}

/* 0x808D6BB0: (by use) */
static void kl_169400(GM_CTX) {
    I2_FN(0x808D6BB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = gm_u32(R(5) - 24160);
    R(5) = 0x80940000u;
    R(4) = gm_u32(R(3) + 436);
    LFS(3, R(6) + 172);
    LFS(0, R(4) + 172);
    R(4) = sp + 8;
    LFS(1, R(6) + 180);
    LFS(2, R(6) + 176);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d - ctx->f[0].d);
    LFS(0, R(5) - 14716);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x808D6C04u, hle_fn_800F6410);
}

/* 0x808D6C20: (by use) */
static void kl_169470(GM_CTX) {
    I2_FN(0x808D6C20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, R(4) - 14648);
    R(5) = gm_u32(R(3) + 436);
    LFS(3, R(5) + 500);
    LFS(2, R(5) + 496);
    LFS(1, R(5) + 492);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(R(3) + 172, 1);
    STFS(R(3) + 176, 2);
    STFS(R(3) + 180, 3);
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    BL(0x808D6C6Cu, hle_fn_2_169400);
}

/* 0x808D6C80: (by use) */
static void kl_1694d0(GM_CTX) {
    R(3) = gm_u32(R(3) + 436);
    R(4) = 0;
    hle_fn_2_168470(ctx, base);
}

/* 0x808D6C90: (by use) */
static void kl_1694e0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x80980000u;
    R(3) = R(3) + 14008;
    R(0) = R(0) & 0xFFu;
    R(0) = (uint32_t)((int32_t)R(0) * 24);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 84;
}

/* 0x808D6CB0: (by use) */
static void kl_169500(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(4) = 9;
    R(3) = gm_u32(R(3) + 436);
    R(5) = R(0) & 0xFFu;
    if (CMPS(R(5), 0) != 0) {
        R(4) = R(5) - 1;
    }
    hle_fn_2_168230(ctx, base);
}

/* 0x808D6CD0: (by use) */
static void kl_169520(GM_CTX) {
    I2_FN(0x808D6CD0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = gm_u32(R(30) + 436);
        R(4) = R(31);
        R(5) = 0;
        BL(0x808D6CFCu, hle_fn_2_1682A0);
        R(3) = gm_u32(R(30) + 436);
        R(4) = R(31);
        BL(0x808D6D08u, hle_fn_2_168280);
        NV_R(31, (R(31) + 1));
        if (CMPS(R(31), 10) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = gm_u32(R(30) + 436);
    R(4) = gm_u32(R(3) + 524);
    if (CMPS(R(4), 9) == 0) {
        R(4) = 0;
        R(5) = 1;
        BL(0x808D6D30u, hle_fn_2_1682A0);
    } else {
        R(4) = R(4) + 1;
        R(5) = 1;
        BL(0x808D6D40u, hle_fn_2_1682A0);
    }
}

/* 0x808D6D60: (by use) */
static void kl_1695b0(GM_CTX) {
    I2_FN(0x808D6D60u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x809A0000u);
    NV_R(30, (R(30) + 1592));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 468);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(30) + 48;
        NV_R(31, 0);
        BL(0x808D6D9Cu, hle_fn_2_169780);
        if (CMPS(R(3), 0) != 0 && (R(3) = R(29), BL(0x808D6DACu, hle_fn_2_169D70), CMPS(R(3), 0) != 0)) {
            NV_R(31, 1);
        }
        if (CMPS(R(31), 0) != 0 && (BL(0x808D6DC4u, hle_fn_801012F0), CMPS(R(3), 0) != 0)) {
            gm_set_u8(R(29) + 468, R(31));
            BL(0x808D6DD4u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0x80430000u;
                LFS(2, R(29) + 176);
                R(8) = gm_u32(R(3) - 24160);
                R(3) = 0x80430000u;
                LFS(3, R(29) + 180);
                R(7) = 0x80940000u;
                LFS(1, R(8) + 176);
                R(5) = sp + 44;
                LFS(0, R(8) + 180);
                R(4) = 15;
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[1].d);
                LFS(2, R(29) + 172);
                LFS(1, R(8) + 172);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[0].d);
                LFS(0, R(7) - 14644);
                R(6) = 0;
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
                STFS(sp + 60, 4);
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d * ctx->f[0].d);
                R(3) = gm_u32(R(3) - 23956);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[0].d);
                STFS(sp + 64, 3);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                STFS(sp + 56, 1);
                R(7) = 0;
                STFS(sp + 44, 0);
                STFS(sp + 48, 2);
                STFS(sp + 52, 5);
                BL(0x808D6E50u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                LFS(0, R(29) + 172);
                R(3) = 0x80430000u;
                STFS(R(30) + 28, 0);
                R(9) = R(30) + 28;
                R(8) = R(30) + 16;
                R(3) = gm_u32(R(3) - 24148);
                LFS(0, R(29) + 176);
                R(4) = 40;
                STFS(R(9) + 4, 0);
                R(5) = 0;
                R(6) = 0;
                R(7) = 128;
                LFS(0, R(29) + 180);
                STFS(R(9) + 8, 0);
                R(0) = gm_u32(R(29) + 4);
                R(9) = R(0) & 0xFFu;
                R(0) = rotl32(R(0), 24) & 0xFFu;
                gm_set_u32(R(30) + 40, R(9));
                gm_set_u32(R(30) + 44, R(0));
                R(9) = gm_u32(R(29) + 436);
                LFS(4, R(9) + 512);
                LFS(0, R(9) + 180);
                LFS(3, R(9) + 508);
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[4].d - ctx->f[0].d);
                LFS(2, R(9) + 504);
                LFS(1, R(9) + 176);
                LFS(0, R(9) + 172);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
                STFS(sp + 32, 2);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                STFS(sp + 36, 3);
                STFS(sp + 40, 4);
                STFS(sp + 20, 0);
                STFS(sp + 24, 1);
                STFS(sp + 28, 5);
                STFS(sp + 8, 0);
                STFS(sp + 12, 1);
                STFS(sp + 16, 5);
                STFS(R(30) + 16, 0);
                STFS(R(8) + 4, 1);
                STFS(R(8) + 8, 5);
                BL(0x808D6EF8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            } else {
                R(3) = 0x80430000u;
                R(4) = 1;
                R(3) = gm_u32(R(3) - 24160);
                BL(0x808D6F0Cu, hle_fn_80101230);
                R(3) = R(29);
                BL(0x808D6F14u, hle_fn_2_168ED0);
            }
        }
    }
}

/* 0x808D6F30: (by use) */
static void kl_169780(GM_CTX) {
    GM_FN(0x808D6F30u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 6;
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 184);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(0) = 5;
        } else {
            R(0) = 4;
        }
    } else {
        LFS(1, R(3) + 180);
        LFS(0, R(3) + 192);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
            } else {
                R(0) = 3;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    R(0) = 0;
    if (!(CR_BIT(ctx, 2))) {
        LFS(1, R(4) + 0);
        R(5) = 0x80940000u;
        LFS(0, R(4) + 12);
        R(6) = 0x80980000u;
        R(6) = R(6) + 14008;
        LFS(4, R(5) - 14644);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(0, R(6) + 8);
        LFS(2, R(6) + 12);
        ctx->f[9].d = ctx->ps1[9] = frsp(ctx->f[0].d * ctx->f[4].d);
        LFS(1, R(4) + 0);
        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[5].d * ctx->f[4].d);
        LFS(0, R(3) + 172);
        ctx->f[10].d = ctx->ps1[10] = frsp(ctx->f[2].d * ctx->f[4].d);
        LFS(3, R(4) + 8);
        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[6].d - ctx->f[1].d);
        LFS(2, R(4) + 20);
        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[0].d - ctx->f[6].d);
        STFS(sp + 8, 5);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
        LFS(1, R(4) + 4);
        LFS(0, R(4) + 16);
        ctx->f[3].u = ctx->f[8].u & ~0x8000000000000000ull;
        ctx->f[5].u = ctx->f[7].u & ~0x8000000000000000ull;
        STFS(sp + 16, 2);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
        ctx->f[0].d = frsp(ctx->f[3].d);
        STFS(sp + 20, 6);
        ctx->f[3].d = frsp(ctx->f[5].d);
        STFS(sp + 12, 1);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[4].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[9].d + ctx->f[0].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[4].d);
        STFS(sp + 28, 2);
        cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
        STFS(sp + 24, 1);
        if (CR_BIT(ctx, 0)) {
            LFS(1, R(4) + 8);
            LFS(0, R(3) + 180);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            ctx->f[2].u = ctx->f[0].u & ~0x8000000000000000ull;
            ctx->f[0].d = frsp(ctx->f[1].d);
            ctx->f[1].d = frsp(ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[10].d + ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(0) = 1;
            }
        }
    }
    R(3) = R(0);
}

/* 0x808D7060: (by use) */
static void kl_1698b0(GM_CTX) {
    I2_FN(0x808D7060u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 508);
    BL(0x808D707Cu, hle_fn_801037C0);
    R(0) = gm_u32(R(31) + 448);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        R(0) = gm_u32(R(31) + 464);
                        if (CMPS(R(0), 1) == 0) {
                            R(4) = 0x80980000u;
                            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                            R(4) = R(4) + 14008;
                            R(3) = (uint32_t)(int16_t)gm_u16(R(4) + 30);
                            R(0) = R(0) - R(3);
                            gm_set_u16(R(31) + 452, R(0));
                            R(5) = (uint32_t)(int16_t)R(0);
                            R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 32);
                            R(0) = (uint32_t)-(int32_t)R(0);
                            if (CMPS(R(5), R(0)) < 0) {
                                R(5) = R(0);
                            }
                            gm_set_u16(R(31) + 452, R(5));
                            R(3) = R(31);
                            R(4) = (uint32_t)(int16_t)R(5);
                            BL(0x808D7254u, hle_fn_2_169B50);
                            R(3) = 0x80980000u;
                            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
                            R(3) = R(3) + 14008;
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 34);
                            R(0) = (uint32_t)-(int32_t)R(0);
                            if (CMPS(R(4), R(0)) < 0) {
                                R(0) = 3;
                                gm_set_u32(R(31) + 448, R(0));
                                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 30);
                                gm_set_u16(R(31) + 454, R(0));
                            }
                        } else {
                            R(3) = 0x80980000u;
                            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                            R(3) = R(3) + 14008;
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 30);
                            R(0) = R(4) + R(0);
                            gm_set_u16(R(31) + 452, R(0));
                            R(4) = (uint32_t)(int16_t)R(0);
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 32);
                            if (CMPS(R(4), R(0)) > 0) {
                                R(4) = R(0);
                            }
                            gm_set_u16(R(31) + 452, R(4));
                            R(3) = R(31);
                            R(4) = (uint32_t)(int16_t)R(4);
                            BL(0x808D72C0u, hle_fn_2_169B50);
                            R(3) = 0x80980000u;
                            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
                            R(3) = R(3) + 14008;
                            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 34);
                            if (CMPS(R(4), R(0)) > 0) {
                                R(0) = 2;
                                gm_set_u32(R(31) + 448, R(0));
                                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 30);
                                gm_set_u16(R(31) + 454, R(0));
                            }
                        }
                    }
                } else {
                    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 454);
                    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    if (CMPS(R(3), R(0)) < 0) {
                        R(0) = (uint32_t)(int16_t)R(0);
                        R(0) = R(3) + R(0);
                        gm_set_u16(R(31) + 452, R(0));
                    } else {
                        R(0) = 0;
                        gm_set_u16(R(31) + 452, R(0));
                    }
                    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                    R(3) = R(31);
                    BL(0x808D71E8u, hle_fn_2_169B50);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = 0;
                        R(0) = 4;
                        gm_set_u32(R(31) + 464, R(3));
                        gm_set_u32(R(31) + 448, R(0));
                    }
                }
            } else {
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 454);
                R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                if (CMPS(R(3), R(0)) > 0) {
                    R(0) = (uint32_t)(int16_t)R(0);
                    R(0) = R(3) - R(0);
                    gm_set_u16(R(31) + 452, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u16(R(31) + 452, R(0));
                }
                R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                R(3) = R(31);
                BL(0x808D7190u, hle_fn_2_169B50);
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = 1;
                    R(0) = 4;
                    gm_set_u32(R(31) + 464, R(3));
                    gm_set_u32(R(31) + 448, R(0));
                }
            }
        } else {
            R(4) = 0x80980000u;
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 452);
            R(4) = R(4) + 14008;
            R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 28);
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 32);
            R(0) = R(3) + R(0);
            if (CMPS(R(0), R(4)) < 0) {
                R(4) = R(0);
            }
            gm_set_u16(R(31) + 452, R(4));
            R(3) = R(31);
            R(4) = (uint32_t)(int16_t)R(4);
            BL(0x808D7108u, hle_fn_2_169B50);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 460);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 460, R(0));
            }
            R(4) = 0x80980000u;
            R(3) = gm_u32(R(31) + 460);
            R(4) = R(4) + 14008;
            R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 36);
            if (CMPS(R(3), R(0)) > 0 && (R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 260), R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 34), CMPS(R(3), R(0)) > 0)) {
                R(0) = 2;
                gm_set_u32(R(31) + 448, R(0));
                R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 28);
                gm_set_u16(R(31) + 454, R(0));
            }
        }
    } else {
        R(4) = 0x80980000u;
        R(3) = 1;
        R(4) = R(4) + 14008;
        R(0) = 0;
        R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 26);
        gm_set_u16(R(31) + 452, R(4));
        gm_set_u32(R(31) + 448, R(3));
        gm_set_u32(R(31) + 456, R(0));
        gm_set_u32(R(31) + 460, R(0));
    }
}

/* 0x808D7300: (by use) */
static void kl_169b50(GM_CTX) {
    R(6) = gm_u32(R(3) + 456);
    R(5) = 0x10000u;
    R(0) = R(5) - 1;
    R(4) = R(6) + R(4);
    gm_set_u32(R(3) + 456, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    R(5) = 0;
    if (CR_BIT(ctx, 1)) {
        R(4) = (R(4) + 0xFFFF0000u);
        R(5) = 1;
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 456, R(0));
    }
    R(0) = gm_u32(R(3) + 456);
    gm_set_u16(R(3) + 260, R(0));
    R(3) = R(5);
}

/* 0x808D7340: daWmKillerBullet_c::processCutsceneCommand (vtable 0x80983850 + 0x60) */
static void kl_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D7340u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D737Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(30), 0) != 0) {
                if (CMPS(R(29), 86) != 0) {
                    if (CMPS(R(29), 89) != 0) {
                        if (CMPS(R(29), 154) == 0) {
                            R(3) = 0x80430000u;
                            R(3) = gm_u32(R(3) - 24148);
                            BL(0x808D7428u, hle_fn_80101630);
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) | R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            gm_set_u8(R(31) + 517, R(0));
                        }
                    } else {
                        R(0) = gm_u32(R(31) + 4);
                        R(0) = rotl32(R(0), 16) & 0xFFFFu;
                        if (CMPS(R(0), 1) == 0) {
                            R(3) = R(31);
                            BL(0x808D7400u, hle_fn_2_169DE0);
                        } else {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808D7418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                } else {
                    R(0) = gm_u8(R(31) + 468);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = 0x80940000u;
                        R(3) = gm_u32(R(31) + 508);
                        LFS(1, R(4) - 14716);
                        R(4) = 1;
                        R(5) = (uint32_t)-1;
                        BL(0x808D73CCu, hle_fn_801038F0);
                        R(3) = 0x80430000u;
                        R(5) = R(31) + 172;
                        R(3) = gm_u32(R(3) - 23940);
                        R(4) = 100;
                        R(6) = 1;
                        BL(0x808D73E4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    }
                }
            }
            if (CMPS(R(29), 86) != 0) {
                if (CMPS(R(29), 89) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, R(0));
                } else {
                    R(0) = gm_u32(R(31) + 4);
                    R(0) = rotl32(R(0), 16) & 0xFFFFu;
                    if (CMPS(R(0), 1) == 0 && (R(3) = R(31), BL(0x808D74C8u, hle_fn_2_169ED0), CMPS(R(3), 0) != 0)) {
                        R(0) = 0;
                        gm_set_u8(R(31) + 292, R(0));
                        R(3) = R(31);
                        R(12) = gm_u32(R(31) + 96);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D74ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(0) = gm_u8(R(31) + 468);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(31) + 508);
                    BL(0x808D7460u, hle_fn_801037C0);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = 0x80940000u;
                        R(3) = gm_u32(R(31) + 508);
                        LFS(1, R(4) - 14716);
                        R(4) = 0;
                        R(5) = (uint32_t)-1;
                        BL(0x808D7480u, hle_fn_801038F0);
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D7494u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D74ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808D7520: (by use) */
static void kl_169d70(GM_CTX) {
    I2_FN(0x808D7520u);
    R(4) = gm_u32(R(3) + 436);
    if (CMPS(R(4), 0) != 0) {
        R(5) = 0x80940000u;
        R(4) = R(4) + 172;
        R(5) = R(5) - 14776;
        R(3) = R(3) + 172;
        LFS(31, R(5) + 20);
        BL(0x808D7558u, fn_801C1650);
        BL(0x808D755Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x808D7590: (by use) */
static void kl_169de0(GM_CTX) {
    I2_FN(0x808D7590u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80980000u;
    R(7) = 0x80370000u;
    R(8) = R(8) + 14008;
    R(4) = sp + 16;
    R(7) = R(7) + 32224;
    NV_R(31, R(3));
    R(5) = 0;
    LFS(1, R(3) + 176);
    LFS(0, R(8) + 52);
    LFS(4, R(3) + 172);
    LFS(3, R(3) + 180);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(8) + 48);
    STFS(sp + 20, 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[2].d);
    LFS(2, R(8) + 68);
    STFS(sp + 24, 3);
    R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 64);
    STFS(sp + 16, 0);
    LFS(0, R(8) + 72);
    LFS(3, R(3) + 220);
    LFS(1, R(8) + 60);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
    BL(0x808D7604u, hle_fn_800F69F0);
    R(6) = (uint32_t)(int16_t)gm_u16(R(31) + 262);
    R(4) = 0x809A0000u;
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 264);
    R(3) = R(31);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 266);
    R(4) = R(4) + 1608;
    gm_set_u16(sp + 8, R(6));
    gm_set_u16(sp + 10, R(5));
    gm_set_u16(sp + 12, R(0));
    BL(0x808D762Cu, hle_fn_800F6410);
    R(4) = gm_u32(R(31) + 484);
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = (uint32_t)(int16_t)gm_u16(sp + 10);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 12);
    gm_set_u16(R(31) + 262, R(5));
    gm_set_u16(R(31) + 264, R(3));
    gm_set_u16(R(31) + 266, R(0));
    if (!(CR_BIT(ctx, 0))) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23956);
        BL(0x808D765Cu, hle_endEffect__18dWmEffectManager_cFi);
        R(0) = (uint32_t)-1;
        gm_set_u32(R(31) + 484, R(0));
    }
}

/* 0x808D7680: (by use) */
static void kl_169ed0(GM_CTX) {
    I2_FN(0x808D7680u);
    R(4) = 0x80980000u;
    R(5) = 1;
    R(4) = R(4) + 14008;
    NV_R(31, R(3));
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 76);
    BL(0x808D76A8u, hle_fn_800F64E0);
    R(3) = R(31);
    BL(0x808D76B0u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 468, R(0));
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        gm_set_u16(R(31) + 256, R(0));
        R(4) = 14;
        R(6) = 0;
        R(7) = 0;
        gm_set_u16(R(31) + 262, R(0));
        R(3) = gm_u32(R(3) - 23956);
        BL(0x808D76E4u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 86;
        R(6) = 1;
        BL(0x808D76FCu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x808D7720: the unit's static init */
static void kl_sinit(GM_CTX) {
    I2_FN(0x808D7720u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(6) = 0x80980000u;
    R(4) = R(4) - 14720;
    R(3) = 0x80430000u;
    LFS(2, R(4) + 80);
    R(6) = R(6) + 13960;
    LFS(1, R(4) + 84);
    NV_R(31, 0x809A0000u);
    LFS(0, R(4) + 88);
    NV_R(31, (R(31) + 1592));
    R(0) = gm_u32(R(3) - 12436);
    R(4) = 0x808D0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 30896;
    R(5) = R(31) + 0;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D778Cu, __register_global_object_8076D820);
    R(0) = gm_u8(R(31) + 72);
    R(5) = 0x80370000u;
    R(3) = 0x80370000u;
    LFS(2, R(5) + 32212);
    R(6) = R(5) + 32212;
    R(7) = 0x80430000u;
    R(4) = R(3) + 32200;
    LFS(5, R(3) + 32200);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    R(3) = R(31) + 48;
    LFS(3, R(4) + 8);
    R(5) = R(31) + 16;
    LFS(4, R(4) + 4);
    R(4) = R(31) + 28;
    R(0) = gm_u32(R(7) - 12412);
    LFS(0, R(6) + 8);
    LFS(1, R(6) + 4);
    gm_set_u32(R(31) + 12, R(0));
    STFS(R(31) + 16, 2);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 0);
    STFS(R(31) + 28, 5);
    STFS(R(4) + 4, 4);
    STFS(R(4) + 8, 3);
    STFS(R(31) + 48, 5);
    STFS(R(3) + 4, 4);
    STFS(R(3) + 8, 3);
    STFS(R(3) + 12, 5);
    STFS(R(3) + 16, 4);
    STFS(R(3) + 20, 3);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        R(0) = 1;
        R(3) = R(3) + 14008;
        gm_set_u8(R(31) + 72, R(0));
        STFS(R(3) + 84, 5);
        STFS(R(3) + 88, 4);
        STFS(R(3) + 92, 3);
        STFS(R(3) + 108, 5);
        STFS(R(3) + 112, 4);
        STFS(R(3) + 116, 3);
        STFS(R(3) + 132, 5);
        STFS(R(3) + 136, 4);
        STFS(R(3) + 140, 3);
        STFS(R(3) + 156, 5);
        STFS(R(3) + 160, 4);
        STFS(R(3) + 164, 3);
        STFS(R(3) + 180, 5);
        STFS(R(3) + 184, 4);
        STFS(R(3) + 188, 3);
        STFS(R(3) + 204, 5);
        STFS(R(3) + 208, 4);
        STFS(R(3) + 212, 3);
        STFS(R(3) + 228, 5);
        STFS(R(3) + 232, 4);
        STFS(R(3) + 236, 3);
        STFS(R(3) + 252, 5);
        STFS(R(3) + 256, 4);
        STFS(R(3) + 260, 3);
        STFS(R(3) + 276, 5);
        STFS(R(3) + 280, 4);
        STFS(R(3) + 284, 3);
        STFS(R(3) + 300, 5);
        STFS(R(3) + 304, 4);
        STFS(R(3) + 308, 3);
    }
}

/* 0x808D78B0: the unit's static destroy */
static void kl_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 13960;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

static void wa_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=wmactorsa) */

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
GM_HLE_INT (fn_2_15AC50, 0, 0) { al_build(GM_PASS); }
GM_HLE_INT (fn_2_15AC80, A(0), OBJ_SIZE) { al_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15AD40, A(0), OBJ_SIZE) { al_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15ADD0, A(0), OBJ_SIZE) { al_create(GM_PASS); }
GM_HLE_INT (fn_2_15AE40, A(0), OBJ_SIZE) { al_execute(GM_PASS); }
GM_HLE_INT (fn_2_15AEE0, A(0), OBJ_SIZE) { al_draw(GM_PASS); }
GM_HLE_INT (fn_2_15AF10, A(0), OBJ_SIZE) { al_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15AF20, A(0), OBJ_SIZE) { al_15af20(GM_PASS); }
GM_HLE_INT (fn_2_15B0E0, A(0), OBJ_SIZE) { al_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_15B190, A(0), OBJ_SIZE) { al_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15B2E0, A(0), OBJ_SIZE) { al_vf70(GM_PASS); }
GM_HLE_INT (fn_2_15B2F0, A(0), OBJ_SIZE) { al_vfF4(GM_PASS); }
GM_HLE_INT (fn_2_15B310, A(0), OBJ_SIZE) { al_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_15B320, A(0), OBJ_SIZE) { al_vfEC(GM_PASS); }
GM_HLE_INT (fn_2_15B330, A(0), OBJ_SIZE) { al_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_15B340, A(0), OBJ_SIZE) { al_vfE4(GM_PASS); }
GM_HLE_INT (fn_2_15B350, A(0), OBJ_SIZE) { al_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_15B360, A(0), OBJ_SIZE) { al_vfDC(GM_PASS); }
GM_HLE_INT (fn_2_15B370, A(0), OBJ_SIZE) { al_vfD4(GM_PASS); }
GM_HLE_INT (fn_2_15B380, A(0), OBJ_SIZE) { al_vfCC(GM_PASS); }
GM_HLE_INT (fn_2_15B390, A(0), OBJ_SIZE) { al_vfC4(GM_PASS); }
GM_HLE_INT (fn_2_15B3A0, A(0), OBJ_SIZE) { al_vfC0(GM_PASS); }
GM_HLE_INT (fn_2_15B3B0, A(0), OBJ_SIZE) { al_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_15B3C0, A(0), OBJ_SIZE) { al_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_15B3D0, A(0), OBJ_SIZE) { al_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_15B3E0, A(0), OBJ_SIZE) { al_vfAC(GM_PASS); }
GM_HLE_INT (fn_2_15B410, A(0), OBJ_SIZE) { al_vfA8(GM_PASS); }
GM_HLE_INT (fn_2_15B430, A(0), OBJ_SIZE) { al_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_15B440, A(0), OBJ_SIZE) { al_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_15B450, A(0), OBJ_SIZE) { al_vf9C(GM_PASS); }
GM_HLE_INT (fn_2_15B460, A(0), OBJ_SIZE) { al_vf98(GM_PASS); }
GM_HLE_INT (fn_2_15B470, A(0), OBJ_SIZE) { al_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_15B480, A(0), OBJ_SIZE) { al_vf78(GM_PASS); }
GM_HLE_INT (fn_2_15B490, A(0), OBJ_SIZE) { al_vf58(GM_PASS); }
GM_HLE_INT (fn_2_15B4A0, A(0), OBJ_SIZE) { al_vf74(GM_PASS); }
GM_HLE_INT (fn_2_15B4B0, 0, 0) { al_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15B540, 0, 0) { al_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15B560, 0, 0) { am_build(GM_PASS); }
GM_HLE_INT (fn_2_15B590, A(0), OBJ_SIZE) { am_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15B5E0, A(0), OBJ_SIZE) { am_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15B670, A(0), OBJ_SIZE) { am_create(GM_PASS); }
GM_HLE_INT (fn_2_15B6F0, A(0), OBJ_SIZE) { am_execute(GM_PASS); }
GM_HLE_INT (fn_2_15B770, A(0), OBJ_SIZE) { am_draw(GM_PASS); }
GM_HLE_INT (fn_2_15B780, A(0), OBJ_SIZE) { am_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15B790, A(0), OBJ_SIZE) { am_15b790(GM_PASS); }
GM_HLE_INT (fn_2_15B7A0, A(0), OBJ_SIZE) { am_state0(GM_PASS); }
GM_HLE_INT (fn_2_15B7B0, A(0), OBJ_SIZE) { am_15b7b0(GM_PASS); }
GM_HLE_INT (fn_2_15B7C0, A(0), OBJ_SIZE) { am_state1(GM_PASS); }
GM_HLE_INT (fn_2_15B800, A(0), OBJ_SIZE) { am_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15BA40, A(0), OBJ_SIZE) { am_15ba40(GM_PASS); }
GM_HLE_INT (fn_2_15BC00, A(0), OBJ_SIZE) { am_15bc00(GM_PASS); }
GM_HLE_INT (fn_2_15BD70, A(0), OBJ_SIZE) { am_15bd70(GM_PASS); }
GM_HLE_INT (fn_2_15BE50, A(0), OBJ_SIZE) { am_15be50(GM_PASS); }
GM_HLE_INT (fn_2_15BEF0, A(0), OBJ_SIZE) { am_15bef0(GM_PASS); }
GM_HLE_INT (fn_2_15BF50, A(0), OBJ_SIZE) { am_15bf50(GM_PASS); }
GM_HLE_INT (fn_2_15C0A0, A(0), OBJ_SIZE) { am_15c0a0(GM_PASS); }
GM_HLE_INT (GetActorType__14dWmDemoActor_cFv, A(0), OBJ_SIZE) { am_vf58(GM_PASS); }
GM_HLE_INT (fn_2_15C120, 0, 0) { am_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15C1B0, 0, 0) { am_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15C1D0, 0, 0) { bd_build(GM_PASS); }
GM_HLE_INT (fn_2_15C200, A(0), OBJ_SIZE) { bd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15C290, A(0), OBJ_SIZE) { bd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15C370, A(0), OBJ_SIZE) { bd_create(GM_PASS); }
GM_HLE_INT (fn_2_15C430, A(0), OBJ_SIZE) { bd_execute(GM_PASS); }
GM_HLE_INT (fn_2_15C590, A(0), OBJ_SIZE) { bd_draw(GM_PASS); }
GM_HLE_INT (fn_2_15C5C0, A(0), OBJ_SIZE) { bd_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15C5D0, A(0), OBJ_SIZE) { bd_15c5d0(GM_PASS); }
GM_HLE_INT (fn_2_15C810, A(0), OBJ_SIZE) { bd_15c810(GM_PASS); }
GM_HLE_INT (fn_2_15C8C0, A(0), OBJ_SIZE) { bd_15c8c0(GM_PASS); }
GM_HLE_INT (fn_2_15C920, A(0), OBJ_SIZE) { bd_15c920(GM_PASS); }
GM_HLE_INT (fn_2_15C930, A(0), OBJ_SIZE) { bd_state0(GM_PASS); }
GM_HLE_INT (fn_2_15C940, A(0), OBJ_SIZE) { bd_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15C990, 0, 0) { bd_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15CA20, 0, 0) { bd_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15CA40, 0, 0) { bb_build(GM_PASS); }
GM_HLE_INT (fn_2_15CA70, A(0), OBJ_SIZE) { bb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15CB50, A(0), OBJ_SIZE) { bb_15cb50(GM_PASS); }
GM_HLE_INT (fn_2_15CB90, A(0), OBJ_SIZE) { bb_15cb90(GM_PASS); }
GM_HLE_INT (fn_2_15CC00, A(0), OBJ_SIZE) { bb_15cc00(GM_PASS); }
GM_HLE_INT (fn_2_15CC70, A(0), OBJ_SIZE) { bb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15CD90, A(0), OBJ_SIZE) { bb_15cd90(GM_PASS); }
GM_HLE_INT (fn_2_15CDD0, A(0), OBJ_SIZE) { bb_create(GM_PASS); }
GM_HLE_INT (fn_2_15CED0, A(0), OBJ_SIZE) { bb_15ced0(GM_PASS); }
GM_HLE_INT (fn_2_15CFC0, A(0), OBJ_SIZE) { bb_execute(GM_PASS); }
GM_HLE_INT (fn_2_15D120, A(0), OBJ_SIZE) { bb_draw(GM_PASS); }
GM_HLE_INT (fn_2_15D1D0, A(0), OBJ_SIZE) { bb_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15D1E0, A(0), OBJ_SIZE) { bb_15d1e0(GM_PASS); }
GM_HLE_INT (fn_2_15D4A0, A(0), OBJ_SIZE) { bb_15d4a0(GM_PASS); }
GM_HLE_INT (fn_2_15D8E0, A(0), OBJ_SIZE) { bb_15d8e0(GM_PASS); }
GM_HLE_INT (fn_2_15D8F0, A(0), OBJ_SIZE) { bb_state0(GM_PASS); }
GM_HLE_INT (fn_2_15D900, A(0), OBJ_SIZE) { bb_15d900(GM_PASS); }
GM_HLE_INT (fn_2_15D910, A(0), OBJ_SIZE) { bb_15d910(GM_PASS); }
GM_HLE_INT (fn_2_15D9D0, A(0), OBJ_SIZE) { bb_state2(GM_PASS); }
GM_HLE_INT (fn_2_15DB20, A(0), OBJ_SIZE) { bb_15db20(GM_PASS); }
GM_HLE_INT (fn_2_15DC40, A(0), OBJ_SIZE) { bb_state1(GM_PASS); }
GM_HLE_INT (fn_2_15DDD0, A(0), OBJ_SIZE) { bb_15ddd0(GM_PASS); }
GM_HLE_INT (fn_2_15DE40, A(0), OBJ_SIZE) { bb_state3(GM_PASS); }
GM_HLE_INT (fn_2_15DE50, A(0), OBJ_SIZE) { bb_15de50(GM_PASS); }
GM_HLE_INT (fn_2_15DEF0, A(0), OBJ_SIZE) { bb_15def0(GM_PASS); }
GM_HLE_INT (fn_2_15E050, A(0), OBJ_SIZE) { bb_15e050(GM_PASS); }
GM_HLE_INT (fn_2_15E130, A(0), OBJ_SIZE) { bb_15e130(GM_PASS); }
GM_HLE_INT (fn_2_15E1F0, A(0), OBJ_SIZE) { bb_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15E310, A(0), OBJ_SIZE) { bb_15e310(GM_PASS); }
GM_HLE_INT (fn_2_15E410, A(0), OBJ_SIZE) { bb_15e410(GM_PASS); }
GM_HLE_INT (fn_2_15E4C0, 0, 0) { bb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15E790, 0, 0) { bb_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15E7B0, 0, 0) { cn_build(GM_PASS); }
GM_HLE_INT (fn_2_15E7E0, A(0), OBJ_SIZE) { cn_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15E840, A(0), OBJ_SIZE) { cn_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15E8E0, A(0), OBJ_SIZE) { cn_create(GM_PASS); }
GM_HLE_INT (fn_2_15E920, A(0), OBJ_SIZE) { cn_execute(GM_PASS); }
GM_HLE_INT (fn_2_15E9B0, A(0), OBJ_SIZE) { cn_draw(GM_PASS); }
GM_HLE_INT (fn_2_15E9E0, A(0), OBJ_SIZE) { cn_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15E9F0, A(0), OBJ_SIZE) { cn_15e9f0(GM_PASS); }
GM_HLE_INT (fn_2_15EA20, A(0), OBJ_SIZE) { cn_15ea20(GM_PASS); }
GM_HLE_INT (fn_2_15EAD0, A(0), OBJ_SIZE) { cn_15ead0(GM_PASS); }
GM_HLE_INT (fn_2_15EB80, A(0), OBJ_SIZE) { cn_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15EBE0, 0, 0) { cn_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15EC70, 0, 0) { cn_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15EC90, 0, 0) { cs_build(GM_PASS); }
GM_HLE_INT (fn_2_15ECC0, A(0), OBJ_SIZE) { cs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15ED50, A(0), OBJ_SIZE) { cs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15EE00, A(0), OBJ_SIZE) { cs_create(GM_PASS); }
GM_HLE_INT (fn_2_15EE70, A(0), OBJ_SIZE) { wa_selftest(GM_PASS); cs_execute(GM_PASS); }
GM_HLE_INT (fn_2_15EF20, A(0), OBJ_SIZE) { cs_draw(GM_PASS); }
GM_HLE_INT (fn_2_15EF50, A(0), OBJ_SIZE) { cs_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15EF60, A(0), OBJ_SIZE) { cs_15ef60(GM_PASS); }
GM_HLE_INT (fn_2_15F0A0, A(0), OBJ_SIZE) { cs_15f0a0(GM_PASS); }
GM_HLE_INT (fn_2_15F150, A(0), OBJ_SIZE) { cs_15f150(GM_PASS); }
GM_HLE_INT (fn_2_15F450, A(0), OBJ_SIZE) { cs_15f450(GM_PASS); }
GM_HLE_INT (fn_2_15F460, A(0), OBJ_SIZE) { cs_state0(GM_PASS); }
GM_HLE_INT (fn_2_15F470, A(0), OBJ_SIZE) { cs_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_15F860, A(0), OBJ_SIZE) { cs_15f860(GM_PASS); }
GM_HLE_INT (fn_2_15F8C0, A(0), OBJ_SIZE) { cs_15f8c0(GM_PASS); }
GM_HLE_INT (fn_2_15F920, A(0), OBJ_SIZE) { cs_15f920(GM_PASS); }
GM_HLE_INT (fn_2_15FA10, A(0), OBJ_SIZE) { cs_15fa10(GM_PASS); }
GM_HLE_INT (fn_2_15FA70, A(0), OBJ_SIZE) { cs_15fa70(GM_PASS); }
GM_HLE_INT (fn_2_15FAB0, 0, 0) { cs_sinit(GM_PASS); }
GM_HLE_INT (fn_2_15FB90, 0, 0) { cs_destroy(GM_PASS); }
GM_HLE_INT (fn_2_15FBB0, 0, 0) { cl_build(GM_PASS); }
GM_HLE_INT (fn_2_15FBE0, A(0), OBJ_SIZE) { cl_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15FC60, A(0), OBJ_SIZE) { cl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15FD50, A(0), OBJ_SIZE) { cl_create(GM_PASS); }
GM_HLE_INT (fn_2_15FE20, A(0), OBJ_SIZE) { cl_execute(GM_PASS); }
GM_HLE_INT (fn_2_15FF10, A(0), OBJ_SIZE) { cl_draw(GM_PASS); }
GM_HLE_INT (fn_2_15FF40, A(0), OBJ_SIZE) { cl_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_15FF50, A(0), OBJ_SIZE) { cl_15ff50(GM_PASS); }
GM_HLE_INT (fn_2_160080, A(0), OBJ_SIZE) { cl_160080(GM_PASS); }
GM_HLE_INT (fn_2_160130, A(0), OBJ_SIZE) { cl_160130(GM_PASS); }
GM_HLE_INT (fn_2_1601B0, A(0), OBJ_SIZE) { cl_1601b0(GM_PASS); }
GM_HLE_INT (fn_2_1601C0, A(0), OBJ_SIZE) { cl_state0(GM_PASS); }
GM_HLE_INT (fn_2_1601D0, A(0), OBJ_SIZE) { cl_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_160220, A(0), OBJ_SIZE) { cl_160220(GM_PASS); }
GM_HLE_INT (fn_2_1602B0, A(0), OBJ_SIZE) { cl_1602b0(GM_PASS); }
GM_HLE_INT (fn_2_1603C0, 0, 0) { cl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_160450, 0, 0) { cl_destroy(GM_PASS); }
GM_HLE_INT (fn_2_160470, 0, 0) { co_build(GM_PASS); }
GM_HLE_INT (fn_2_1604A0, A(0), OBJ_SIZE) { co_ctor(GM_PASS); }
GM_HLE_INT (fn_2_160530, A(0), OBJ_SIZE) { co_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1605E0, A(0), OBJ_SIZE) { co_create(GM_PASS); }
GM_HLE_INT (fn_2_160960, A(0), OBJ_SIZE) { co_execute(GM_PASS); }
GM_HLE_INT (fn_2_160A30, A(0), OBJ_SIZE) { co_draw(GM_PASS); }
GM_HLE_INT (fn_2_160A60, A(0), OBJ_SIZE) { co_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_160A70, A(0), OBJ_SIZE) { co_160a70(GM_PASS); }
GM_HLE_INT (fn_2_160E20, A(0), OBJ_SIZE) { co_160e20(GM_PASS); }
GM_HLE_INT (fn_2_160ED0, A(0), OBJ_SIZE) { co_160ed0(GM_PASS); }
GM_HLE_INT (fn_2_160F20, A(0), OBJ_SIZE) { co_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_161140, A(0), OBJ_SIZE) { co_161140(GM_PASS); }
GM_HLE_INT (fn_2_1611F0, A(0), OBJ_SIZE) { co_1611f0(GM_PASS); }
GM_HLE_INT (fn_2_161360, A(0), OBJ_SIZE) { co_161360(GM_PASS); }
GM_HLE_INT (fn_2_1613F0, A(0), OBJ_SIZE) { co_1613f0(GM_PASS); }
GM_HLE_INT (fn_2_161550, A(0), OBJ_SIZE) { co_161550(GM_PASS); }
GM_HLE_INT (fn_2_161560, A(0), OBJ_SIZE) { co_161560(GM_PASS); }
GM_HLE_INT (fn_2_1615C0, A(0), OBJ_SIZE) { co_1615c0(GM_PASS); }
GM_HLE_INT (fn_2_161760, A(0), OBJ_SIZE) { co_161760(GM_PASS); }
GM_HLE_INT (fn_2_161810, A(0), OBJ_SIZE) { co_161810(GM_PASS); }
GM_HLE_INT (fn_2_161840, A(0), OBJ_SIZE) { co_vf74(GM_PASS); }
GM_HLE_INT (fn_2_161860, 0, 0) { co_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1618F0, 0, 0) { co_destroy(GM_PASS); }
GM_HLE_INT (fn_2_161910, 0, 0) { dp_build(GM_PASS); }
GM_HLE_INT (fn_2_161940, A(0), OBJ_SIZE) { dp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_161A20, A(0), OBJ_SIZE) { dp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_161B00, A(0), OBJ_SIZE) { dp_create(GM_PASS); }
GM_HLE_INT (fn_2_161BF0, A(0), OBJ_SIZE) { dp_execute(GM_PASS); }
GM_HLE_INT (fn_2_161D10, A(0), OBJ_SIZE) { dp_draw(GM_PASS); }
GM_HLE_INT (fn_2_161D40, A(0), OBJ_SIZE) { dp_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_161D90, A(0), OBJ_SIZE) { dp_161d90(GM_PASS); }
GM_HLE_INT (fn_2_161EE0, A(0), OBJ_SIZE) { dp_161ee0(GM_PASS); }
GM_HLE_INT (fn_2_161EF0, A(0), OBJ_SIZE) { dp_161ef0(GM_PASS); }
GM_HLE_INT (fn_2_162090, A(0), OBJ_SIZE) { dp_162090(GM_PASS); }
GM_HLE_INT (fn_2_162120, A(0), OBJ_SIZE) { dp_162120(GM_PASS); }
GM_HLE_INT (fn_2_162130, A(0), OBJ_SIZE) { dp_state0(GM_PASS); }
GM_HLE_INT (fn_2_162180, A(0), OBJ_SIZE) { dp_162180(GM_PASS); }
GM_HLE_INT (fn_2_162190, 0, 0) { dp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_162260, 0, 0) { dp_destroy(GM_PASS); }
GM_HLE_INT (fn_2_162280, 0, 0) { dk_build(GM_PASS); }
GM_HLE_INT (fn_2_1622B0, A(0), OBJ_SIZE) { dk_ctor(GM_PASS); }
GM_HLE_INT (fn_2_162310, A(0), OBJ_SIZE) { dk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1623B0, A(0), OBJ_SIZE) { dk_create(GM_PASS); }
GM_HLE_INT (fn_2_1623E0, A(0), OBJ_SIZE) { dk_execute(GM_PASS); }
GM_HLE_INT (fn_2_162460, A(0), OBJ_SIZE) { dk_draw(GM_PASS); }
GM_HLE_INT (fn_2_162470, A(0), OBJ_SIZE) { dk_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_162480, A(0), OBJ_SIZE) { dk_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1624A0, 0, 0) { dk_sinit(GM_PASS); }
GM_HLE_INT (fn_2_162530, 0, 0) { dk_destroy(GM_PASS); }
GM_HLE_INT (fn_2_162550, 0, 0) { dr_build(GM_PASS); }
GM_HLE_INT (fn_2_162580, A(0), OBJ_SIZE) { dr_ctor(GM_PASS); }
GM_HLE_INT (fn_2_162620, A(0), OBJ_SIZE) { dr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1626F0, A(0), OBJ_SIZE) { dr_create(GM_PASS); }
GM_HLE_INT (fn_2_162770, A(0), OBJ_SIZE) { dr_execute(GM_PASS); }
GM_HLE_INT (fn_2_162810, A(0), OBJ_SIZE) { dr_draw(GM_PASS); }
GM_HLE_INT (fn_2_162840, A(0), OBJ_SIZE) { dr_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_162850, A(0), OBJ_SIZE) { dr_162850(GM_PASS); }
GM_HLE_INT (fn_2_162A00, A(0), OBJ_SIZE) { dr_162a00(GM_PASS); }
GM_HLE_INT (fn_2_162A10, A(0), OBJ_SIZE) { dr_162a10(GM_PASS); }
GM_HLE_INT (fn_2_162AD0, A(0), OBJ_SIZE) { dr_162ad0(GM_PASS); }
GM_HLE_INT (fn_2_162B20, A(0), OBJ_SIZE) { dr_162b20(GM_PASS); }
GM_HLE_INT (fn_2_162B30, A(0), OBJ_SIZE) { dr_state0(GM_PASS); }
GM_HLE_INT (fn_2_162B40, A(0), OBJ_SIZE) { dr_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_162BC0, A(0), OBJ_SIZE) { dr_162bc0(GM_PASS); }
GM_HLE_INT (fn_2_162D80, A(0), OBJ_SIZE) { dr_162d80(GM_PASS); }
GM_HLE_INT (fn_2_162EC0, A(0), OBJ_SIZE) { dr_162ec0(GM_PASS); }
GM_HLE_INT (fn_2_162FA0, A(0), OBJ_SIZE) { dr_162fa0(GM_PASS); }
GM_HLE_INT (fn_2_163170, A(0), OBJ_SIZE) { dr_163170(GM_PASS); }
GM_HLE_INT (fn_2_163480, 0, 0) { dr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1635D0, 0, 0) { dr_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1635F0, 0, 0) { gh_build(GM_PASS); }
GM_HLE_INT (fn_2_163620, A(0), OBJ_SIZE) { gh_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1636E0, A(0), OBJ_SIZE) { gh_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1637D0, A(0), OBJ_SIZE) { gh_create(GM_PASS); }
GM_HLE_INT (fn_2_163840, A(0), OBJ_SIZE) { gh_execute(GM_PASS); }
GM_HLE_INT (fn_2_1638D0, A(0), OBJ_SIZE) { gh_draw(GM_PASS); }
GM_HLE_INT (fn_2_163900, A(0), OBJ_SIZE) { gh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_163910, A(0), OBJ_SIZE) { gh_163910(GM_PASS); }
GM_HLE_INT (fn_2_163A50, A(0), OBJ_SIZE) { gh_163a50(GM_PASS); }
GM_HLE_INT (fn_2_163B00, A(0), OBJ_SIZE) { gh_163b00(GM_PASS); }
GM_HLE_INT (fn_2_163D30, A(0), OBJ_SIZE) { gh_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_164150, 0, 0) { gh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1641E0, 0, 0) { gh_destroy(GM_PASS); }
GM_HLE_INT (fn_2_164200, 0, 0) { gr_build(GM_PASS); }
GM_HLE_INT (fn_2_164230, A(0), OBJ_SIZE) { gr_ctor(GM_PASS); }
GM_HLE_INT (fn_2_164280, A(0), OBJ_SIZE) { gr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_164300, A(0), OBJ_SIZE) { gr_create(GM_PASS); }
GM_HLE_INT (fn_2_164310, A(0), OBJ_SIZE) { gr_execute(GM_PASS); }
GM_HLE_INT (fn_2_164320, A(0), OBJ_SIZE) { gr_draw(GM_PASS); }
GM_HLE_INT (fn_2_164330, A(0), OBJ_SIZE) { gr_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_164340, A(0), OBJ_SIZE) { gr_vf58(GM_PASS); }
GM_HLE_INT (fn_2_164350, 0, 0) { gr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1643E0, 0, 0) { gr_destroy(GM_PASS); }
GM_HLE_INT (fn_2_164400, 0, 0) { hc_build(GM_PASS); }
GM_HLE_INT (fn_2_164430, A(0), OBJ_SIZE) { hc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_164560, A(0), OBJ_SIZE) { hc_164560(GM_PASS); }
GM_HLE_INT (fn_2_164570, A(0), OBJ_SIZE) { hc_164570(GM_PASS); }
GM_HLE_INT (fn_2_1645B0, A(0), OBJ_SIZE) { hc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1646D0, A(0), OBJ_SIZE) { hc_create(GM_PASS); }
GM_HLE_INT (fn_2_164740, A(0), OBJ_SIZE) { hc_execute(GM_PASS); }
GM_HLE_INT (fn_2_1647F0, A(0), OBJ_SIZE) { hc_draw(GM_PASS); }
GM_HLE_INT (fn_2_164880, A(0), OBJ_SIZE) { hc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_164890, A(0), OBJ_SIZE) { hc_164890(GM_PASS); }
GM_HLE_INT (fn_2_164AE0, A(0), OBJ_SIZE) { hc_164ae0(GM_PASS); }
GM_HLE_INT (fn_2_164B60, A(0), OBJ_SIZE) { hc_164b60(GM_PASS); }
GM_HLE_INT (fn_2_164CE0, A(0), OBJ_SIZE) { hc_164ce0(GM_PASS); }
GM_HLE_INT (fn_2_164DE0, A(0), OBJ_SIZE) { hc_164de0(GM_PASS); }
GM_HLE_INT (fn_2_164E80, A(0), OBJ_SIZE) { hc_state0(GM_PASS); }
GM_HLE_INT (fn_2_165060, A(0), OBJ_SIZE) { hc_165060(GM_PASS); }
GM_HLE_INT (fn_2_165070, A(0), OBJ_SIZE) { hc_state1(GM_PASS); }
GM_HLE_INT (fn_2_1650E0, A(0), OBJ_SIZE) { hc_1650e0(GM_PASS); }
GM_HLE_INT (fn_2_1650F0, A(0), OBJ_SIZE) { hc_state2(GM_PASS); }
GM_HLE_INT (fn_2_165170, A(0), OBJ_SIZE) { hc_165170(GM_PASS); }
GM_HLE_INT (fn_2_165180, A(0), OBJ_SIZE) { hc_state3(GM_PASS); }
GM_HLE_INT (fn_2_165590, A(0), OBJ_SIZE) { hc_165590(GM_PASS); }
GM_HLE_INT (fn_2_165650, A(0), OBJ_SIZE) { hc_165650(GM_PASS); }
GM_HLE_INT (fn_2_1656D0, A(0), OBJ_SIZE) { hc_1656d0(GM_PASS); }
GM_HLE_INT (fn_2_165740, A(0), OBJ_SIZE) { hc_165740(GM_PASS); }
GM_HLE_INT (fn_2_1657B0, A(0), OBJ_SIZE) { hc_1657b0(GM_PASS); }
GM_HLE_INT (fn_2_165840, A(0), OBJ_SIZE) { hc_165840(GM_PASS); }
GM_HLE_INT (fn_2_165860, A(0), OBJ_SIZE) { hc_165860(GM_PASS); }
GM_HLE_INT (fn_2_165970, A(0), OBJ_SIZE) { hc_165970(GM_PASS); }
GM_HLE_INT (fn_2_165A80, A(0), OBJ_SIZE) { hc_165a80(GM_PASS); }
GM_HLE_INT (fn_2_165AF0, 0, 0) { hc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_165C20, 0, 0) { hc_destroy(GM_PASS); }
GM_HLE_INT (fn_2_165C40, 0, 0) { is_build(GM_PASS); }
GM_HLE_INT (fn_2_165C70, A(0), OBJ_SIZE) { is_ctor(GM_PASS); }
GM_HLE_INT (fn_2_165D70, A(0), OBJ_SIZE) { is_dtor(GM_PASS); }
GM_HLE_INT (fn_2_165E20, A(0), OBJ_SIZE) { is_create(GM_PASS); }
GM_HLE_INT (fn_2_165FA0, A(0), OBJ_SIZE) { is_execute(GM_PASS); }
GM_HLE_INT (fn_2_1660C0, A(0), OBJ_SIZE) { is_vf50(GM_PASS); }
GM_HLE_INT (fn_2_166120, A(0), OBJ_SIZE) { is_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_166130, A(0), OBJ_SIZE) { is_166130(GM_PASS); }
GM_HLE_INT (fn_2_166220, A(0), OBJ_SIZE) { is_166220(GM_PASS); }
GM_HLE_INT (fn_2_166310, A(0), OBJ_SIZE) { is_166310(GM_PASS); }
GM_HLE_INT (fn_2_166480, A(0), OBJ_SIZE) { is_166480(GM_PASS); }
GM_HLE_INT (fn_2_1666A0, A(0), OBJ_SIZE) { is_1666a0(GM_PASS); }
GM_HLE_INT (fn_2_166790, A(0), OBJ_SIZE) { is_166790(GM_PASS); }
GM_HLE_INT (fn_2_166890, A(0), OBJ_SIZE) { is_166890(GM_PASS); }
GM_HLE_INT (fn_2_166950, A(0), OBJ_SIZE) { is_166950(GM_PASS); }
GM_HLE_INT (fn_2_166A10, A(0), OBJ_SIZE) { is_166a10(GM_PASS); }
GM_HLE_INT (fn_2_166A50, A(0), OBJ_SIZE) { is_166a50(GM_PASS); }
GM_HLE_INT (fn_2_166AC0, A(0), OBJ_SIZE) { is_166ac0(GM_PASS); }
GM_HLE_INT (fn_2_166C00, A(0), OBJ_SIZE) { is_166c00(GM_PASS); }
GM_HLE_INT (fn_2_166CD0, A(0), OBJ_SIZE) { is_166cd0(GM_PASS); }
GM_HLE_INT (fn_2_166E00, A(0), OBJ_SIZE) { is_166e00(GM_PASS); }
GM_HLE_INT (fn_2_1670F0, 0, 0) { it_build(GM_PASS); }
GM_HLE_INT (fn_2_167120, A(0), OBJ_SIZE) { it_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1671E0, A(0), OBJ_SIZE) { it_dtor(GM_PASS); }
GM_HLE_INT (fn_2_167270, A(0), OBJ_SIZE) { it_create(GM_PASS); }
GM_HLE_INT (fn_2_167320, A(0), OBJ_SIZE) { it_execute(GM_PASS); }
GM_HLE_INT (fn_2_167390, A(0), OBJ_SIZE) { it_vf50(GM_PASS); }
GM_HLE_INT (fn_2_167400, A(0), OBJ_SIZE) { it_vf54(GM_PASS); }
GM_HLE_INT (fn_2_167470, A(0), OBJ_SIZE) { it_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_167480, A(0), OBJ_SIZE) { it_167480(GM_PASS); }
GM_HLE_INT (fn_2_167720, A(0), OBJ_SIZE) { it_167720(GM_PASS); }
GM_HLE_INT (fn_2_1677A0, A(0), OBJ_SIZE) { it_1677a0(GM_PASS); }
GM_HLE_INT (fn_2_1678C0, A(0), OBJ_SIZE) { it_1678c0(GM_PASS); }
GM_HLE_INT (fn_2_167910, 0, 0) { ki_build(GM_PASS); }
GM_HLE_INT (fn_2_167940, A(0), OBJ_SIZE) { ki_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1679C0, A(0), OBJ_SIZE) { ki_dtor(GM_PASS); }
GM_HLE_INT (fn_2_167A70, A(0), OBJ_SIZE) { ki_create(GM_PASS); }
GM_HLE_INT (fn_2_167AE0, A(0), OBJ_SIZE) { ki_execute(GM_PASS); }
GM_HLE_INT (fn_2_167C10, A(0), OBJ_SIZE) { ki_draw(GM_PASS); }
GM_HLE_INT (fn_2_167C40, A(0), OBJ_SIZE) { ki_167c40(GM_PASS); }
GM_HLE_INT (fn_2_167CF0, A(0), OBJ_SIZE) { ki_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_167D00, A(0), OBJ_SIZE) { ki_167d00(GM_PASS); }
GM_HLE_INT (fn_2_167EF0, A(0), OBJ_SIZE) { ki_167ef0(GM_PASS); }
GM_HLE_INT (fn_2_167F80, A(0), OBJ_SIZE) { ki_167f80(GM_PASS); }
GM_HLE_INT (fn_2_168030, A(0), OBJ_SIZE) { ki_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1680C0, A(0), OBJ_SIZE) { ki_1680c0(GM_PASS); }
GM_HLE_INT (fn_2_168190, A(0), OBJ_SIZE) { ki_168190(GM_PASS); }
GM_HLE_INT (fn_2_168230, A(0), OBJ_SIZE) { ki_168230(GM_PASS); }
GM_HLE_INT (fn_2_168280, A(0), OBJ_SIZE) { ki_168280(GM_PASS); }
GM_HLE_INT (fn_2_1682A0, A(0), OBJ_SIZE) { ki_1682a0(GM_PASS); }
GM_HLE_INT (fn_2_1682C0, A(0), OBJ_SIZE) { ki_1682c0(GM_PASS); }
GM_HLE_INT (fn_2_168350, A(0), OBJ_SIZE) { ki_168350(GM_PASS); }
GM_HLE_INT (fn_2_168470, A(0), OBJ_SIZE) { ki_168470(GM_PASS); }
GM_HLE_INT (fn_2_168560, A(0), OBJ_SIZE) { ki_168560(GM_PASS); }
GM_HLE_INT (fn_2_168600, 0, 0) { ki_sinit(GM_PASS); }
GM_HLE_INT (fn_2_168690, 0, 0) { ki_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1686B0, 0, 0) { kl_build(GM_PASS); }
GM_HLE_INT (fn_2_1686E0, A(0), OBJ_SIZE) { kl_ctor(GM_PASS); }
GM_HLE_INT (fn_2_168740, A(0), OBJ_SIZE) { kl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_168830, A(0), OBJ_SIZE) { kl_create(GM_PASS); }
GM_HLE_INT (fn_2_168960, A(0), OBJ_SIZE) { kl_168960(GM_PASS); }
GM_HLE_INT (fn_2_168A80, A(0), OBJ_SIZE) { kl_execute(GM_PASS); }
GM_HLE_INT (fn_2_168BD0, A(0), OBJ_SIZE) { kl_draw(GM_PASS); }
GM_HLE_INT (fn_2_168C40, A(0), OBJ_SIZE) { kl_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_168C50, A(0), OBJ_SIZE) { kl_168c50(GM_PASS); }
GM_HLE_INT (fn_2_168D20, A(0), OBJ_SIZE) { kl_168d20(GM_PASS); }
GM_HLE_INT (fn_2_168E30, A(0), OBJ_SIZE) { kl_168e30(GM_PASS); }
GM_HLE_INT (fn_2_168E80, A(0), OBJ_SIZE) { kl_state0(GM_PASS); }
GM_HLE_INT (fn_2_168ED0, A(0), OBJ_SIZE) { kl_168ed0(GM_PASS); }
GM_HLE_INT (fn_2_168EE0, A(0), OBJ_SIZE) { kl_state4(GM_PASS); }
GM_HLE_INT (fn_2_168F20, A(0), OBJ_SIZE) { kl_168f20(GM_PASS); }
GM_HLE_INT (fn_2_168FC0, A(0), OBJ_SIZE) { kl_state1(GM_PASS); }
GM_HLE_INT (fn_2_169050, A(0), OBJ_SIZE) { kl_169050(GM_PASS); }
GM_HLE_INT (fn_2_1690C0, A(0), OBJ_SIZE) { kl_state3(GM_PASS); }
GM_HLE_INT (fn_2_169170, A(0), OBJ_SIZE) { kl_169170(GM_PASS); }
GM_HLE_INT (fn_2_169250, A(0), OBJ_SIZE) { kl_state2(GM_PASS); }
GM_HLE_INT (fn_2_169390, A(0), OBJ_SIZE) { kl_169390(GM_PASS); }
GM_HLE_INT (fn_2_169400, A(0), OBJ_SIZE) { kl_169400(GM_PASS); }
GM_HLE_INT (fn_2_169470, A(0), OBJ_SIZE) { kl_169470(GM_PASS); }
GM_HLE_INT (fn_2_1694D0, A(0), OBJ_SIZE) { kl_1694d0(GM_PASS); }
GM_HLE_INT (fn_2_1694E0, A(0), OBJ_SIZE) { kl_1694e0(GM_PASS); }
GM_HLE_INT (fn_2_169500, A(0), OBJ_SIZE) { kl_169500(GM_PASS); }
GM_HLE_INT (fn_2_169520, A(0), OBJ_SIZE) { kl_169520(GM_PASS); }
GM_HLE_INT (fn_2_1695B0, A(0), OBJ_SIZE) { kl_1695b0(GM_PASS); }
GM_HLE_INT (fn_2_169780, A(0), OBJ_SIZE) { kl_169780(GM_PASS); }
GM_HLE_INT (fn_2_1698B0, A(0), OBJ_SIZE) { kl_1698b0(GM_PASS); }
GM_HLE_INT (fn_2_169B50, A(0), OBJ_SIZE) { kl_169b50(GM_PASS); }
GM_HLE_INT (fn_2_169B90, A(0), OBJ_SIZE) { kl_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_169D70, A(0), OBJ_SIZE) { kl_169d70(GM_PASS); }
GM_HLE_INT (fn_2_169DE0, A(0), OBJ_SIZE) { kl_169de0(GM_PASS); }
GM_HLE_INT (fn_2_169ED0, A(0), OBJ_SIZE) { kl_169ed0(GM_PASS); }
GM_HLE_INT (fn_2_169F70, 0, 0) { kl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16A100, 0, 0) { kl_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmactorsa)
   The functions that work on the object alone (or on a vector it is given) - the classes' small
   virtuals (their constants, their parameter nibbles, the empty ones), the flag / state setters,
   the empty states, the doDeletes, the position copies (the bubble's, the cannon's, the pipe's,
   the island's, Wiggler's), the course's mode step and its cutscene flags, the pipe's and the
   cannon's cutscene commands, the Bullet Bill bullet's angle step - over a scratch object with
   random contents; run once from the castle's execute (World 1's map has one). Not here: what
   needs the models / animations / effects, the actors' lists or the save, the creation, the
   static inits / destroys. */
#define WA_SCRATCH          0x80380000u
#define WA_SCRATCH_LEN      0x1000      /* (the largest class, Wiggler's 3,840 bytes, and a vector) */
#define WA_S_VEC            (WA_SCRATCH + 0xF20)    /* (a pointer argument: an actor whose position + 172 is read) */
static const gm_test_t wa_tests[] = {
    GM_TEST(fn_2_15AF10, 0, ""), GM_TEST(fn_2_15B2E0, 0, ""), GM_TEST(fn_2_15B2F0, 0, ""), GM_TEST(fn_2_15B310, 0, ""),
    GM_TEST(fn_2_15B320, 0, ""), GM_TEST(fn_2_15B330, 0, ""), GM_TEST(fn_2_15B340, 0, ""), GM_TEST(fn_2_15B350, 0, ""),
    GM_TEST(fn_2_15B360, 0, ""), GM_TEST(fn_2_15B380, 0, ""), GM_TEST(fn_2_15B390, 0, ""),
    GM_TEST(fn_2_15B3A0, 0, ""), GM_TEST(fn_2_15B3B0, 0, ""), GM_TEST(fn_2_15B3C0, 0, ""), GM_TEST(fn_2_15B3D0, 0, ""),
    GM_TEST(fn_2_15B3E0, 0, ""), GM_TEST(fn_2_15B410, 0, "P"), GM_TEST(fn_2_15B430, 0, ""), GM_TEST(fn_2_15B440, 0, ""),
    GM_TEST(fn_2_15B470, 0, ""), GM_TEST(fn_2_15B480, 0, ""), GM_TEST(fn_2_15B490, 0, ""), GM_TEST(fn_2_15B770, 0, ""),
    GM_TEST(fn_2_15B780, 0, ""), GM_TEST(fn_2_15B790, 0, ""), GM_TEST(fn_2_15B7A0, 0, ""), GM_TEST(fn_2_15B7B0, 0, ""),
    GM_TEST(fn_2_15C5C0, 0, ""), GM_TEST(fn_2_15C920, 0, ""), GM_TEST(fn_2_15C930, 0, ""), GM_TEST(fn_2_15D1D0, 0, ""),
    GM_TEST(fn_2_15D8E0, 0, ""), GM_TEST(fn_2_15D900, 0, ""), GM_TEST(fn_2_15DE50, 0, ""),
    GM_TEST(fn_2_15E9E0, 0, ""), GM_TEST(fn_2_15E9F0, 0, ""), GM_TEST(fn_2_15EB80, 0, "K"), GM_TEST(fn_2_15EF50, 0, ""),
    GM_TEST(fn_2_15F450, 0, ""), GM_TEST(fn_2_15F460, 0, ""), GM_TEST(fn_2_15FA70, 0, "P"), GM_TEST(fn_2_15FF40, 0, ""),
    GM_TEST(fn_2_1601B0, 0, ""), GM_TEST(fn_2_1601C0, 0, ""), GM_TEST(fn_2_160A60, 0, ""), GM_TEST(fn_2_160ED0, 0, ""),
    GM_TEST(fn_2_161810, 0, ""), GM_TEST(fn_2_161840, 0, ""), GM_TEST(fn_2_162120, 0, ""), GM_TEST(fn_2_162180, 0, ""),
    GM_TEST(fn_2_1623B0, 0, ""), GM_TEST(fn_2_162460, 0, ""), GM_TEST(fn_2_162470, 0, ""), GM_TEST(fn_2_162480, 0, "K"),
    GM_TEST(fn_2_162840, 0, ""), GM_TEST(fn_2_162B20, 0, ""), GM_TEST(fn_2_162B30, 0, ""), GM_TEST(fn_2_163900, 0, ""),
    GM_TEST(fn_2_164300, 0, ""), GM_TEST(fn_2_164310, 0, ""), GM_TEST(fn_2_164320, 0, ""), GM_TEST(fn_2_164330, 0, ""),
    GM_TEST(fn_2_164340, 0, ""), GM_TEST(fn_2_164560, 0, ""), GM_TEST(fn_2_164880, 0, ""), GM_TEST(fn_2_1650E0, 0, ""),
    GM_TEST(fn_2_165170, 0, ""), GM_TEST(fn_2_165840, 0, ""), GM_TEST(fn_2_166120, 0, ""), GM_TEST(fn_2_166A10, 0, ""),
    GM_TEST(fn_2_167470, 0, ""), GM_TEST(fn_2_167CF0, 0, ""), GM_TEST(fn_2_168C40, 0, ""), GM_TEST(fn_2_1694E0, 0, ""),
    GM_TEST(fn_2_169B50, 0, "v"),
};
static void wa_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < WA_SCRATCH_LEN; a += 4)
        gm_set_u32(WA_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    static const uint32_t fl[][2] = { { 172, 240 }, { 640, 680 }, { 920, 940 }, { 3576, 3588 }, { 0xF20 + 172, 0xF20 + 184 } };
    for (unsigned i = 0; i < sizeof fl / sizeof *fl; i++)       /* (the positions and the floats the tests read) */
        for (uint32_t a = fl[i][0]; a < fl[i][1]; a += 4)
            gm_set_f32(WA_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    gm_set_u32(WA_SCRATCH + 576, gm_rand() % 5);               /* (the course's mode) */
}
static uint32_t wa_arg(char k) {
    static const int32_t cmd[] = { -1, 0, 27, 28, 29, 30, 5 };   /* (cutscene commands: none, the castle's three, others) */
    if (k == 'P') return WA_S_VEC;
    if (k == 'K') return (uint32_t)cmd[gm_rand() % (sizeof cmd / sizeof *cmd)];
    return 0xDEADBEEFu;
}
static void wa_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmactorsa")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { WA_SCRATCH, WA_SCRATCH_LEN };
    const gm_selftest_t t = { "wmactorsa", wa_tests, (int)(sizeof wa_tests / sizeof *wa_tests), 300, r, 1, wa_randomize, wa_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
