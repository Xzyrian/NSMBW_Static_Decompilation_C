/* gm_da_wm_actors_b.c - the world map's actors in d_basesNP linked 0x808EF8E0-0x808FCB5F: the
 * units of the profiles WM_SWITCH, WM_TERESA, WM_TOGEZO, WM_TORIDE, WM_TOWER, WM_TREASURESHIP,
 * WM_YOGANPILLAR, WM_BOSS_BASE, WM_BOSS_IGGY / _KAMECK / _LARRY / _LEMMY / _LUDWIG / _MORTON /
 * _ROY / _WENDY, WM_BROS, WM_CS_W3_PALM and WM_DIRECTOR, one unit each, in that order: the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-actors-03.md). Functions that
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
#define SW_SIZE             536         /* WM_SWITCH: daWmSwitch_c, the switch */
#define TE_SIZE             1108        /* WM_TERESA: daWmTeresa_c, the Boo */
#define TG_SIZE             552         /* WM_TOGEZO: daWmTogezo_c, the Spiny */
#define TO_SIZE             728         /* WM_TORIDE: daWmToride_c, the fortress */
#define TW_SIZE             432         /* WM_TOWER: daWmTower_c, the tower */
#define TS_SIZE             460         /* WM_TREASURESHIP: daWmTreasureShip_c, the treasure ship */
#define YP_SIZE             1304        /* WM_YOGANPILLAR: daWmYoganPillar_c, the lava pillar */
#define BO_SIZE             1088        /* WM_BOSS_BASE: daWmBossBase_c, the Koopalings' base */
#define IG_SIZE             1092        /* WM_BOSS_IGGY: daWmBossIggy_c, Iggy */
#define KM_SIZE             1640        /* WM_BOSS_KAMECK: daWmBossKameck_c, Kamek */
#define LA_SIZE             1092        /* WM_BOSS_LARRY: daWmBossLarry_c, Larry */
#define LE_SIZE             1092        /* WM_BOSS_LEMMY: daWmBossLemmy_c, Lemmy */
#define LU_SIZE             1092        /* WM_BOSS_LUDWIG: daWmBossLudwig_c, Ludwig */
#define MO_SIZE             1092        /* WM_BOSS_MORTON: daWmBossMorton_c, Morton */
#define RO_SIZE             1092        /* WM_BOSS_ROY: daWmBossRoy_c, Roy */
#define WE_SIZE             1092        /* WM_BOSS_WENDY: daWmBossWendy_c, Wendy */
#define BR_SIZE             1972        /* WM_BROS: daWmBros_c, the Hammer Bro. */
#define PA_SIZE             504         /* WM_CS_W3_PALM: daWmCsW3Palm_c, World 3's cutscene palm tree */
#define DI_SIZE             468         /* WM_DIRECTOR: daWmDirector_c, the map director */
#define SW_VTABLE           0x80985CF0u
#define TE_VTABLE           0x80985F98u
#define TG_VTABLE           0x809860B0u
#define TO_VTABLE           0x809861E8u
#define TW_VTABLE           0x80986370u
#define TS_VTABLE           0x80986448u
#define YP_VTABLE           0x80986560u
#define BO_VTABLE           0x80986984u
#define IG_VTABLE           0x80986B64u
#define KM_VTABLE           0x80986DE0u
#define LA_VTABLE           0x80986F74u
#define LE_VTABLE           0x809870F4u
#define LU_VTABLE           0x80987274u
#define MO_VTABLE           0x809873ECu
#define RO_VTABLE           0x80987560u
#define WE_VTABLE           0x809876DCu
#define BR_VTABLE           0x80987930u
#define PA_VTABLE           0x80987AA8u
#define DI_VTABLE           0x80987EC8u
#define OBJ_SIZE            1972         /* (the largest: what the verify keeps) */

/* 0x808EF8E0: daWmSwitch_c build (profile WM_SWITCH, 632): new daWmSwitch_c */
static void sw_build(GM_CTX) {
    I2_FN(0x808EF8E0u);
    R(3) = 536;
    BL(0x808EF8F4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808EF900u, hle_fn_2_182160);
    }
}

/* 0x808EF910: daWmSwitch_c::daWmSwitch_c() */
static void sw_ctor(GM_CTX) {
    I2_FN(0x808EF910u);
    NV_R(29, R(3));
    BL(0x808EF930u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 23792;
    gm_set_u32(R(29) + 388, R(0));
    R(3) = R(29) + 392;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808EF94Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(29) + 420;
    BL(0x808EF954u, hle_fn_8016A2F0);
    NV_R(30, (R(29) + 432));
    R(3) = R(30);
    BL(0x808EF960u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(4) = 0x80330000u;
    NV_R(31, 0);
    gm_set_u32(R(29) + 492, R(31));
    R(3) = R(3) + 5416;
    R(4) = R(4) - 27176;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29) + 500;
    gm_set_u32(R(29) + 488, R(4));
    gm_set_u32(R(29) + 496, R(31));
    BL(0x808EF98Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 528, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(29) + 488, R(3));
    R(3) = R(29);
}

/* 0x808EF9C0: daWmSwitch_c::dtor (vtable 0x80985CF0 + 0x48) */
static void sw_dtor(GM_CTX) {
    I2_FN(0x808EF9C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 488;
        BL(0x808EF9F0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x1B0u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808EFA00u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 420;
        R(4) = (uint32_t)-1;
        BL(0x808EFA0Cu, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808EFA18u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808EFA30u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808EFA3Cu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808EFA48u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808EFA58u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808EFA80: daWmSwitch_c::create (vtable 0x80985CF0 + 0x8) */
static void sw_create(GM_CTX) {
    I2_FN(0x808EFA80u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12640));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        BL(0x808EFAB0u, hle_fn_2_1BA730);
        gm_set_u8(R(30) + 532, R(3));
    } else {
        BL(0x808EFABCu, hle_fn_2_1BA730);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(30) + 532, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 532, R(0));
        }
    }
    R(3) = R(30);
    BL(0x808EFAE0u, hle_fn_2_182590);
    R(0) = gm_u8(R(30) + 532);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + 0);
        R(3) = R(30) + 488;
        R(4) = 0;
        BL(0x808EFAFCu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(31) + 0);
        R(3) = R(30) + 432;
        BL(0x808EFB08u, hle_setUpdateRate__Q23m3d6banm_cFf);
    } else {
        LFS(1, R(31) + 4);
        R(3) = R(30) + 488;
        R(4) = 0;
        BL(0x808EFB1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(31) + 4);
        R(3) = R(30) + 432;
        BL(0x808EFB28u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    LFS(3, R(30) + 172);
    R(3) = R(30);
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 180);
    LFS(0, R(31) + 8);
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
    BL(0x808EFB50u, hle_fn_2_1827A0);
    R(3) = 1;
}

/* 0x808EFB70: daWmSwitch_c::execute (vtable 0x80985CF0 + 0x20) */
static void sw_execute(GM_CTX) {
    I2_FN(0x808EFB70u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808EFB98u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFBB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 16) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        BL(0x808EFBC4u, hle_fn_2_1BA730);
        gm_set_u8(R(30) + 532, R(3));
    } else {
        BL(0x808EFBD0u, hle_fn_2_1BA730);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(30) + 532, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 532, R(0));
        }
    }
    R(0) = gm_u8(R(30) + 532);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 488;
        R(4) = 0;
        BL(0x808EFC04u, hle_getUpdateRateForEntry__Q23m3d11anmTexSrt_cFi);
        R(3) = 0x80940000u;
        LFS(0, R(3) - 12640);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2))) {
            R(3) = 0x80430000u;
            R(6) = 0x80980000u;
            R(3) = gm_u32(R(3) - 23956);
            R(5) = R(30) + 420;
            R(6) = R(6) + 23720;
            R(4) = 35;
            R(7) = 0;
            R(8) = 0;
            BL(0x808EFC38u, hle_fn_80103310);
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 42;
            R(6) = 1;
            BL(0x808EFC50u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        }
        NV_R(31, 0x80940000u);
        R(3) = R(30) + 488;
        LFS(1, R(31) - 12640);
        R(4) = 0;
        BL(0x808EFC64u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(31) - 12640);
        R(3) = R(30) + 432;
        BL(0x808EFC70u, hle_setUpdateRate__Q23m3d6banm_cFf);
    } else {
        NV_R(31, 0x80940000u);
        R(3) = R(30) + 488;
        LFS(1, R(31) - 12636);
        R(4) = 0;
        BL(0x808EFC88u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(31) - 12636);
        R(3) = R(30) + 432;
        BL(0x808EFC94u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808EFCA8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808EFCB0u, hle_fn_2_1827A0);
    R(12) = gm_u32(R(30) + 488);
    R(3) = R(30) + 488;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFCC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 420);
    R(3) = R(30) + 420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808EFD00: daWmSwitch_c::draw (vtable 0x80985CF0 + 0x2C) */
static void sw_draw(GM_CTX) {
    I2_FN(0x808EFD00u);
    { uint32_t ea_ = R(3) + 420; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFD1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808EFD30: daWmSwitch_c::doDelete (vtable 0x80985CF0 + 0x14) */
static void sw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808EFD40: (by use) */
static void sw_182590(GM_CTX) {
    I2_FN(0x808EFD40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, 0x80980000u);
    NV_R(29, (R(29) + 23656));
    NV_R(28, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808EFD84u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 120;
    R(3) = R(3) + 4;
    BL(0x808EFD9Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(29) + 120;
    BL(0x808EFDACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 420;
    R(4) = sp + 16;
    R(5) = R(28) + 392;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808EFDD0u, hle_fn_8016A3A0);
    R(4) = gm_u32(R(29) + 96);
    R(3) = sp + 28;
    BL(0x808EFDDCu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 488;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(28) + 392;
    R(7) = 0;
    R(8) = 1;
    BL(0x808EFE00u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 420);
    R(3) = R(28) + 420;
    R(4) = R(28) + 488;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 488;
    R(4) = 1;
    R(5) = 0;
    BL(0x808EFE28u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    R(0) = gm_u8(R(28) + 532);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808EFE40u, getEntryField28__Q23m3d11anmTexSrt_cFi_80167B80);
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808EFE4Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    } else {
        R(4) = 0x80940000u;
        R(3) = R(28) + 488;
        LFS(1, R(4) - 12628);
        R(4) = 0;
        BL(0x808EFE64u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 488;
    LFS(1, R(31) - 12628);
    R(4) = 0;
    BL(0x808EFE78u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(12) = gm_u32(R(28) + 420);
    R(3) = R(28) + 420;
    R(4) = R(28) + 488;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFE90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(29) + 96);
    R(3) = sp + 28;
    BL(0x808EFE9Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(28) + 432;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(30));
    R(6) = R(28) + 392;
    R(7) = 0;
    BL(0x808EFEBCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u8(R(28) + 532);
    R(3) = 1;
    gm_set_u8(R(28) + 484, R(3));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(28) + 472);
        R(3) = R(28) + 432;
        BL(0x808EFEDCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        LFS(1, R(31) - 12628);
        R(3) = R(28) + 432;
        BL(0x808EFEECu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(4) = 0x80940000u;
    R(3) = R(28) + 432;
    LFS(1, R(4) - 12628);
    BL(0x808EFEFCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(28) + 420);
    R(3) = R(28) + 420;
    R(4) = R(28) + 432;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EFF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 420;
    BL(0x808EFF1Cu, hle_fn_800F2A20);
    R(3) = R(28) + 392;
    BL(0x808EFF24u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808EFF50: (by use) */
static void sw_1827a0(GM_CTX) {
    I2_FN(0x808EFF50u);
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
    BL(0x808EFF9Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808EFFC8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808EFFD4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808EFFE0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808EFFECu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F0000: daWmSwitch_c::processCutsceneCommand (vtable 0x80985CF0 + 0x60) */
static void sw_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F0000u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0 && CMPS(R(4), 94) == 0 && (R(0) = gm_u8(R(3) + 532), CMPS(R(0), 0) != 0)) {
            BL(0x808F0044u, hle_fn_2_1BA730);
            R(5) = 0x80430000u;
            R(4) = R(3);
            R(3) = gm_u32(R(5) - 24180);
            R(5) = 0;
            R(0) = gm_u32(R(3) + 13196);
            R(0) = (uint32_t)((int32_t)R(0) * 3064);
            R(3) = R(3) + R(0);
            R(3) = R(3) + 416;
            BL(0x808F0068u, fn_800EEFF0);
        }
        if (CMPS(R(31), 94) == 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24180);
            R(0) = gm_u32(R(3) + 13196);
            R(0) = (uint32_t)((int32_t)R(0) * 3064);
            R(3) = R(3) + R(0);
            R(3) = R(3) + 416;
            BL(0x808F008Cu, fn_800EF230);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F00A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 313, R(0));
        }
    }
}

/* 0x808F00D0: the unit's static init */
static void sw_sinit(GM_CTX) {
    I2_FN(0x808F00D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 12640;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 16);
    R(6) = R(6) + 23672;
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 24);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 352;
    R(5) = R(5) + 2864;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F0134u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 2876, R(0));
}

/* 0x808F0160: the unit's static destroy */
static void sw_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 23672;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F0180: daWmTeresa_c build (profile WM_TERESA, 688): new daWmTeresa_c */
static void te_build(GM_CTX) {
    I2_FN(0x808F0180u);
    R(3) = 1108;
    BL(0x808F0194u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F01A0u, hle_fn_2_182A00);
    }
}

/* 0x808F01B0: daWmTeresa_c::daWmTeresa_c() */
static void te_ctor(GM_CTX) {
    I2_FN(0x808F01B0u);
    NV_R(31, R(3));
    BL(0x808F01C8u, hle_fn_800F5FD0);
    R(3) = 0x80980000u;
    R(4) = 0x80980000u;
    R(3) = R(3) + 24472;
    gm_set_u32(R(31) + 96, R(3));
    R(4) = R(4) + 24584;
    gm_set_u32(R(31) + 392, R(4));
    R(3) = R(31) + 400;
    gm_set_u32(R(31) + 396, R(31));
    BL(0x808F01ECu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    R(4) = 0x80170000u;
    R(5) = 0x80170000u;
    gm_set_u32(R(31) + 428, R(0));
    R(3) = R(31) + 432;
    R(4) = R(4) - 25392;
    R(5) = R(5) - 25312;
    R(6) = 64;
    R(7) = 3;
    BL(0x808F0214u, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 624;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 3;
    BL(0x808F0234u, __construct_array_802DC9A0);
    R(4) = 0x80860000u;
    R(5) = 0x80160000u;
    R(3) = R(31) + 792;
    R(6) = 44;
    R(4) = R(4) + 1808;
    R(5) = R(5) + 24176;
    R(7) = 3;
    BL(0x808F0254u, __construct_array_802DC9A0);
    R(4) = 0x80830000u;
    R(5) = 0x80160000u;
    R(3) = R(31) + 924;
    R(6) = 44;
    R(4) = R(4) + 27680;
    R(5) = R(5) + 27248;
    R(7) = 3;
    BL(0x808F0274u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808F0290: (by use) */
static void te_182ae0(GM_CTX) {
    I2_FN(0x808F0290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808F02B8u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808F02D0: daWmTeresa_c::dtor (vtable 0x80985F98 + 0x48) */
static void te_dtor(GM_CTX) {
    I2_FN(0x808F02D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 1076);
        R(4) = 0x80980000u;
        R(4) = R(4) + 24472;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F0328u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(4) = 0x80160000u;
        R(3) = R(30) + 924;
        R(4) = R(4) + 27248;
        R(5) = 44;
        R(6) = 3;
        BL(0x808F0340u, __destroy_arr_802DCA98);
        R(4) = 0x80160000u;
        R(3) = R(30) + 792;
        R(4) = R(4) + 24176;
        R(5) = 44;
        R(6) = 3;
        BL(0x808F0358u, __destroy_arr_802DCA98);
        R(4) = 0x807C0000u;
        R(3) = R(30) + 624;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 3;
        BL(0x808F0370u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(30) + 432;
        R(4) = R(4) - 25312;
        R(5) = 64;
        R(6) = 3;
        BL(0x808F0388u, __destroy_arr_802DCA98);
        R(3) = R(30) + 400;
        R(4) = (uint32_t)-1;
        BL(0x808F0394u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F03A8u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F03B4u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F03C0u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F03D0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F03F0: daWmTeresa_c::create (vtable 0x80985F98 + 0x8) */
static void te_create(GM_CTX) {
    I2_FN(0x808F03F0u);
    NV_R(31, R(3));
    R(3) = 64;
    BL(0x808F040Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80980000u;
        R(4) = 0x80940000u;
        R(5) = R(5) + 8388;
        gm_set_u32(R(3) + 0, R(5));
        LFS(0, R(4) - 12608);
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(4) = 0x80980000u;
    gm_set_u32(R(31) + 1076, R(3));
    R(4) = R(4) + 24120;
    R(0) = R(4) + 88;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(31);
    BL(0x808F0454u, hle_fn_2_182E40);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 12604);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808F0480u, hle_fn_2_1832E0);
    R(0) = 0;
    gm_set_u8(R(31) + 1088, R(0));
    R(4) = 0x80370000u;
    R(3) = R(31);
    LFS(0, R(4) + 32200);
    R(4) = R(4) + 32200;
    STFS(R(31) + 1092, 0);
    LFS(0, R(4) + 4);
    STFS(R(31) + 1096, 0);
    LFS(0, R(4) + 8);
    STFS(R(31) + 1100, 0);
    BL(0x808F04B0u, hle_fn_2_1831E0);
    R(3) = 1;
}

/* 0x808F04D0: daWmTeresa_c::execute (vtable 0x80985F98 + 0x20) */
static void te_execute(GM_CTX) {
    I2_FN(0x808F04D0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808F04F8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F0514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1060);
    R(4) = 0x80940000u;
    R(4) = R(4) - 12600;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808F0530u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    BL(0x808F053Cu, hle_fn_2_183190);
    R(3) = R(30);
    BL(0x808F0544u, hle_fn_2_1831E0);
    R(3) = 1;
}

/* 0x808F0560: daWmTeresa_c::draw (vtable 0x80985F98 + 0x2C) */
static void te_draw(GM_CTX) {
    I2_FN(0x808F0560u);
    R(0) = gm_u32(R(3) + 1064);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                { uint32_t ea_ = R(3) + 560; R(12) = gm_u32(ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F05C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            { uint32_t ea_ = R(3) + 496; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F05B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        { uint32_t ea_ = R(3) + 432; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F059Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808F05E0: daWmTeresa_c::doDelete (vtable 0x80985F98 + 0x14) */
static void te_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808F05F0: (by use) */
static void te_182e40(GM_CTX) {
    I2_FN(0x808F05F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(27, 0x80940000u);
    NV_R(28, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(30, R(3));
    NV_R(27, (R(27) - 12608));
    NV_R(28, (R(28) + 24056));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 400;
    BL(0x808F0634u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 256;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 276;
    R(3) = R(3) + 4;
    BL(0x808F064Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    NV_R(31, (R(30) + 432));
    gm_set_u32(R(30) + 428, R(3));
    NV_R(21, R(31));
    NV_R(20, (R(28) + 192));
    NV_R(22, 0);
    for (;;) {
        R(4) = gm_u32(R(20) + 0);
        R(3) = R(30) + 428;
        BL(0x808F066Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(21);
        R(4) = sp + 8;
        R(5) = R(30) + 400;
        R(6) = 299;
        R(7) = 1;
        R(8) = 0;
        BL(0x808F068Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(21);
        BL(0x808F0694u, hle_fn_800F2A30);
        NV_R(22, (R(22) + 1));
        NV_R(21, (R(21) + 64));
        cr_cmp_s(ctx, 0, (int32_t)R(22), 3);
        NV_R(20, (R(20) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(22, R(30));
    NV_R(26, (R(28) + 192));
    NV_R(25, (R(28) + 244));
    NV_R(24, (R(30) + 624));
    NV_R(23, (R(27) + 44));
    NV_R(21, (R(30) + 792));
    NV_R(20, (R(30) + 924));
    NV_R(19, 0);
    for (;;) {
        R(4) = gm_u32(R(26) + 0);
        R(3) = R(30) + 428;
        BL(0x808F06D4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        R(4) = gm_u32(R(25) + 0);
        NV_R(29, R(3));
        R(3) = R(30) + 428;
        BL(0x808F06E4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(sp + 28, R(3));
            R(3) = R(24);
            R(4) = sp + 32;
            R(5) = sp + 28;
            gm_set_u32(sp + 32, R(29));
            R(6) = R(30) + 400;
            R(7) = 0;
            BL(0x808F070Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            R(0) = gm_u32(R(23) + 0);
            R(3) = R(24);
            gm_set_u8(R(22) + 676, R(0));
            LFS(1, R(27) + 68);
            BL(0x808F0720u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        R(4) = gm_u32(R(25) + 0);
        R(3) = R(30) + 428;
        BL(0x808F072Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(sp + 20, R(3));
            R(3) = R(21);
            R(4) = sp + 24;
            R(5) = sp + 20;
            gm_set_u32(sp + 24, R(29));
            R(6) = R(30) + 400;
            R(7) = 0;
            R(8) = 1;
            BL(0x808F0758u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
            R(4) = gm_u32(R(23) + 0);
            R(3) = R(21);
            R(5) = 0;
            BL(0x808F0768u, hle_setEntryByte34__Q23m3d8anmClrFUci);
            LFS(1, R(27) + 68);
            R(3) = R(21);
            R(4) = 0;
            BL(0x808F0778u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        }
        R(4) = gm_u32(R(25) + 0);
        R(3) = R(30) + 428;
        BL(0x808F0784u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(sp + 12, R(3));
            R(3) = R(20);
            R(4) = sp + 16;
            R(5) = sp + 12;
            gm_set_u32(sp + 16, R(29));
            R(6) = R(30) + 400;
            R(7) = 0;
            R(8) = 1;
            BL(0x808F07B0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
            R(4) = gm_u32(R(23) + 0);
            R(3) = R(20);
            R(5) = 0;
            BL(0x808F07C0u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
            LFS(1, R(27) + 68);
            R(3) = R(20);
            R(4) = 0;
            BL(0x808F07D0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        }
        NV_R(19, (R(19) + 1));
        NV_R(25, (R(25) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(19), 3);
        NV_R(24, (R(24) + 56));
        NV_R(23, (R(23) + 4));
        NV_R(22, (R(22) + 56));
        NV_R(21, (R(21) + 44));
        NV_R(20, (R(20) + 44));
        NV_R(26, (R(26) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(28, (R(28) + 244));
    NV_R(29, (R(27) + 56));
    NV_R(19, 0);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(30) + 428;
        BL(0x808F0810u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(31);
            LFS(1, R(27) + 0);
            R(0) = (uint32_t)((int32_t)R(0) * 44);
            R(4) = R(30) + R(0);
            R(4) = R(4) + 792;
            BL(0x808F0834u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(30) + 428;
        BL(0x808F0840u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(31);
            LFS(1, R(27) + 0);
            R(0) = (uint32_t)((int32_t)R(0) * 56);
            R(4) = R(30) + R(0);
            R(4) = R(4) + 624;
            BL(0x808F0864u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(30) + 428;
        BL(0x808F0870u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(31);
            LFS(1, R(27) + 0);
            R(0) = (uint32_t)((int32_t)R(0) * 44);
            R(4) = R(30) + R(0);
            R(4) = R(4) + 924;
            BL(0x808F0894u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
        NV_R(19, (R(19) + 1));
        NV_R(29, (R(29) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(19), 3);
        NV_R(31, (R(31) + 64));
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, R(30) + 776);
    R(3) = R(30) + 736;
    LFS(0, R(27) + 68);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    BL(0x808F08C0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(27) + 0);
    R(3) = R(30) + 736;
    BL(0x808F08CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 1012;
    R(4) = 0;
    BL(0x808F08D8u, getEntryField28__Q23m3d11anmTexPat_cFv_80166F60);
    LFS(0, R(27) + 68);
    R(3) = R(30) + 1012;
    R(4) = 0;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    BL(0x808F08ECu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(27) + 0);
    R(3) = R(30) + 1012;
    R(4) = 0;
    BL(0x808F08FCu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + 496;
    R(4) = R(30) + 392;
    BL(0x808F0908u, hle_fn_8016A000);
    R(3) = R(30) + 432;
    R(4) = R(30) + 392;
    BL(0x808F0914u, hle_fn_8016A000);
    R(3) = R(30) + 400;
    BL(0x808F091Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 96;
}

/* 0x808F0940: (by use) */
static void te_183190(GM_CTX) {
    I2_FN(0x808F0940u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 432);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 432;
    { ctx->lr = 0x808F0968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 792);
    R(3) = R(31) + 792;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F097Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808F0990: (by use) */
static void te_1831e0(GM_CTX) {
    I2_FN(0x808F0990u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(29, (R(3) + 432));
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 1);
    for (;;) {
        if (CMPS(R(28), 0) == 0) {
            gm_set_u8(R(27) + 1088, R(30));
        }
        R(4) = gm_u32(R(27) + 1076);
        R(3) = R(27) + 124;
        LFS(3, R(27) + 180);
        LFS(2, R(4) + 12);
        LFS(0, R(27) + 176);
        LFS(1, R(27) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
        R(5) = (uint32_t)(int16_t)gm_u16(R(27) + 256);
        R(4) = (uint32_t)(int16_t)gm_u16(R(27) + 258);
        R(0) = (uint32_t)(int16_t)gm_u16(R(27) + 260);
        STFS(sp + 28, 1);
        STFS(sp + 36, 3);
        gm_set_u16(sp + 20, R(5));
        gm_set_u16(sp + 22, R(4));
        gm_set_u16(sp + 24, R(0));
        STFS(sp + 32, 2);
        BL(0x808F0A08u, PSMTXTrans_801C0BD0);
        R(6) = gm_u16(sp + 24);
        R(3) = R(27) + 124;
        R(7) = gm_u16(sp + 22);
        R(4) = sp + 8;
        R(0) = gm_u16(sp + 20);
        R(5) = sp + 12;
        gm_set_u16(sp + 16, R(6));
        R(6) = sp + 16;
        gm_set_u16(sp + 12, R(7));
        gm_set_u16(sp + 8, R(0));
        BL(0x808F0A34u, hle_applyRotationYXZ__4mMtxFPsPsPs);
        R(3) = R(29);
        R(4) = R(27) + 124;
        BL(0x808F0A40u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(29);
        R(4) = R(27) + 220;
        BL(0x808F0A4Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808F0A58u, hle_calcWorld__Q23m3d5mdl_cFb);
        if (CMPS(R(28), 0) == 0) {
            gm_set_u8(R(27) + 1088, R(31));
        }
        NV_R(28, (R(28) + 1));
        NV_R(29, (R(29) + 64));
        if (CMPS(R(28), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x808F0A90: (by use) */
static void te_1832e0(GM_CTX) {
    I2_FN(0x808F0A90u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, 0x80980000u);
    NV_R(30, R(3));
    LFS(0, R(31) + 24120);
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    R(3) = 641;
    BL(0x808F0AC8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(0) = gm_u32(R(30) + 4);
    gm_set_u32(R(30) + 1072, R(3));
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(30);
                BL(0x808F0B68u, hle_fn_2_183400);
                R(3) = 0x80940000u;
                R(0) = 0;
                LFS(0, R(3) - 12536);
                gm_set_u8(R(30) + 292, R(0));
                STFS(sp + 8, 0);
                STFS(sp + 12, 0);
                STFS(sp + 16, 0);
                STFS(R(30) + 220, 0);
                STFS(R(30) + 224, 0);
                STFS(R(30) + 228, 0);
                gm_set_u32(R(30) + 1064, R(0));
            }
        } else {
            R(3) = R(30);
            BL(0x808F0B08u, hle_fn_2_183470);
            R(0) = 2;
            gm_set_u32(R(30) + 1064, R(0));
            R(5) = R(31) + 24120;
            R(4) = 0x80370000u;
            LFS(1, R(30) + 172);
            R(3) = R(30);
            LFS(0, R(5) + 4);
            R(4) = R(4) + 32236;
            LFS(2, R(30) + 176);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            LFS(1, R(30) + 180);
            STFS(R(30) + 172, 0);
            LFS(0, R(5) + 8);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
            STFS(R(30) + 176, 0);
            LFS(0, R(5) + 12);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(30) + 180, 0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 38);
            gm_set_u16(R(30) + 258, R(0));
            BL(0x808F0B5Cu, hle_fn_800F6410);
        }
    } else {
        R(3) = R(30);
        BL(0x808F0AF4u, hle_fn_2_183420);
        R(0) = 0;
        gm_set_u32(R(30) + 1064, R(0));
    }
}

/* 0x808F0BB0: (by use) */
static void te_183400(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1060, R(0));
}

/* 0x808F0BC0: (by use) a state (the member pointer at 0x8093CEC8) */
static void te_state0(GM_CTX) {
}

/* 0x808F0BD0: (by use) */
static void te_183420(GM_CTX) {
    I2_FN(0x808F0BD0u);
    NV_R(31, R(3));
    BL(0x808F0BE8u, hle_fn_2_1836D0);
    R(0) = 1;
    gm_set_u32(R(31) + 1060, R(0));
}

/* 0x808F0C10: (by use) a state (the member pointer at 0x8093CED4) */
static void te_state1(GM_CTX) {
    hle_fn_2_1837C0(ctx, base);
}

/* 0x808F0C20: (by use) */
static void te_183470(GM_CTX) {
    R(6) = 0x80940000u;
    R(0) = 2;
    gm_set_u32(R(3) + 1060, R(0));
    R(4) = 0;
    R(3) = gm_u32(R(3) + 1076);
    R(5) = (uint32_t)-1;
    LFS(1, R(6) - 12608);
    hle_fn_801038F0(ctx, base);
}

/* 0x808F0C40: (by use) a state (the member pointer at 0x8093CEE0) */
static void te_state2(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 24120;
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 38);
    gm_set_u16(R(3) + 258, R(0));
    R(3) = gm_u32(R(3) + 1076);
    hle_fn_801037C0(ctx, base);
}

/* 0x808F0C60: daWmTeresa_c::processCutsceneCommand (vtable 0x80985F98 + 0x60) */
static void te_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F0C60u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 137) != 0) {
                if (CMPS(R(4), 139) == 0) {
                    R(0) = gm_u32(R(3) + 4);
                    R(0) = R(0) & 0xFu;
                    if (CMPS(R(0), 2) == 0) {
                        BL(0x808F0CD4u, hle_fn_2_183BB0);
                    }
                }
            } else {
                R(0) = gm_u32(R(3) + 4);
                R(0) = R(0) & 0xFu;
                if (CMPS(R(0), 0) == 0 || CMPS(R(0), 2) == 0) {
                    R(3) = R(30);
                    BL(0x808F0CBCu, hle_fn_2_183870);
                }
            }
        }
        if (CMPS(R(31), 137) != 0) {
            if (CMPS(R(31), 139) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F0D68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(0) = gm_u32(R(30) + 4);
                R(0) = R(0) & 0xFu;
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(30);
                    BL(0x808F0D38u, hle_fn_2_183BC0);
                } else {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808F0D50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(0) & 0xFu;
            if (CMPS(R(0), 0) != 0 && CMPS(R(0), 2) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F0D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(30);
                BL(0x808F0D04u, hle_fn_2_1838B0);
            }
        }
    }
}

/* 0x808F0D80: (by use) */
static void te_1835d0(GM_CTX) {
    I2_FN(0x808F0D80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x808F0DA4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = 0x80980000u;
    R(4) = R(4) + 24340;
    BL(0x808F0DC8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + 4);
        R(0) = gm_u8(R(5) + 1088);
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(5) + 1100);
            R(3) = R(31);
            LFS(1, R(5) + 1096);
            R(4) = sp + 8;
            LFS(0, R(5) + 1092);
            STFS(sp + 8, 0);
            STFS(sp + 12, 1);
            STFS(sp + 16, 2);
            BL(0x808F0E04u, hle_fn_80241BE0);
        } else {
            R(3) = R(31);
            R(4) = sp + 32;
            BL(0x808F0E14u, hle_fn_802418B0);
            R(3) = gm_u32(R(30) + 4);
            LFS(0, sp + 32);
            STFS(R(3) + 1092, 0);
            LFS(0, sp + 36);
            STFS(R(3) + 1096, 0);
            LFS(0, sp + 40);
            STFS(R(3) + 1100, 0);
        }
        R(3) = R(31);
        R(4) = sp + 20;
        BL(0x808F0E3Cu, hle_fn_80241710);
        R(3) = 0x80940000u;
        LFS(1, sp + 20);
        LFS(0, R(3) - 12532);
        R(3) = R(31);
        R(4) = sp + 20;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 20, 0);
        BL(0x808F0E5Cu, hle_fn_80241AA0);
    }
}

/* 0x808F0E80: (by use) */
static void te_1836d0(GM_CTX) {
    I2_FN(0x808F0E80u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(0, R(4) - 12608);
    R(4) = sp + 20;
    LFS(1, R(5) - 12528);
    NV_R(30, R(3));
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    BL(0x808F0EBCu, hle_fn_800F6410);
    NV_R(31, 0x80980000u);
    R(3) = R(30);
    NV_R(31, (R(31) + 24120));
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 16);
    BL(0x808F0ED0u, hle_fn_2_183810);
    STFS(R(30) + 268, 1);
    R(5) = 0x10000u;
    R(4) = R(30);
    R(3) = sp + 8;
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 16);
    R(0) = divw((int32_t)R(5), (int32_t)R(0));
    gm_set_u16(R(30) + 1068, R(0));
    BL(0x808F0EF0u, hle_fn_2_183770);
    LFS(0, sp + 8);
    STFS(R(30) + 172, 0);
    LFS(0, sp + 12);
    STFS(R(30) + 176, 0);
    LFS(0, sp + 16);
    STFS(R(30) + 180, 0);
}

/* 0x808F0F20: (by use) */
static void te_183770(GM_CTX) {
    R(6) = gm_u32(R(4) + 1072);
    R(5) = 0x80980000u;
    R(5) = R(5) + 24120;
    LFS(0, R(6) + 172);
    STFS(R(3) + 0, 0);
    LFS(0, R(6) + 176);
    STFS(R(3) + 4, 0);
    LFS(1, R(6) + 180);
    STFS(R(3) + 8, 1);
    LFS(0, R(5) + 24);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 8, 0);
    R(4) = gm_u32(R(4) + 1072);
    LFS(0, R(5) + 20);
    LFS(1, R(4) + 176);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 4, 0);
}

/* 0x808F0F70: (by use) */
static void te_1837c0(GM_CTX) {
    I2_FN(0x808F0F70u);
    NV_R(31, R(3));
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1068);
    R(0) = R(4) + R(0);
    gm_set_u16(R(3) + 258, R(0));
    gm_set_u16(R(3) + 264, R(0));
    BL(0x808F0F9Cu, fn_8006CC00);
    R(3) = R(31);
    BL(0x808F0FA4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x808F0FC0: (by use) */
static void te_183810(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x808F0FC0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(5) = 0x80940000u;
    R(3) = R(4) ^ 0x80000000u;
    R(6) = R(6) + 24120;
    LFS(1, R(5) - 12512);
    LFS(0, R(6) + 24);
    R(4) = 0x80940000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d * ctx->f[0].d);
    R(3) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = R(4) - 12520; ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = R(3) - 12504; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->f[2].d * ctx->f[3].d;
    ctx->f[0].d = ctx->f[0].d - ctx->f[1].d;
    ctx->f[1].d = ctx->f[2].d / ctx->f[0].d;
    ctx->f[1].d = frsp(ctx->f[1].d);
}

/* 0x808F1020: (by use) */
static void te_183870(GM_CTX) {
    I2_FN(0x808F1020u);
    NV_R(31, R(3));
    BL(0x808F1038u, hle_fn_800F6CB0);
    R(3) = R(31);
    BL(0x808F1040u, hle_fn_2_183400);
    R(0) = 0;
    gm_set_u32(R(31) + 1104, R(0));
}

/* 0x808F1060: (by use) */
static void te_1838b0(GM_CTX) {
    I2_FN(0x808F1060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1104);
    if (CMPU(R(0), 0x10u) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 24352;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x808F10A0u:
            R(0) = 1;
            gm_set_u32(R(3) + 1104, R(0));
            break;
        case 0x808F10ACu:
            R(5) = 0x80980000u;
            R(6) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
            R(5) = R(5) + 24120;
            R(0) = 2;
            R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 28);
            R(4) = divw((int32_t)R(6), (int32_t)R(4));
            R(4) = (uint32_t)-(int32_t)R(4);
            gm_set_u32(R(3) + 1080, R(4));
            R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 28);
            gm_set_u32(R(3) + 1084, R(4));
            gm_set_u32(R(3) + 1104, R(0));
            break;
        case 0x808F10DCu:
            R(4) = gm_u32(R(3) + 1084);
            R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
            R(0) = gm_u32(R(3) + 1080);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(5) = R(5) + R(0);
            if (CR_BIT(ctx, 1)) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1084, R(0));
                gm_set_u16(R(3) + 258, R(5));
            } else {
                R(0) = 0;
                R(4) = 0x80980000u;
                gm_set_u16(R(3) + 258, R(0));
                R(4) = R(4) + 24120;
                R(0) = 3;
                R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 32);
                gm_set_u32(R(3) + 1084, R(4));
                gm_set_u32(R(3) + 1104, R(0));
            }
            break;
        case 0x808F1128u:
            R(4) = gm_u32(R(3) + 1084);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1084, R(0));
            } else {
                R(0) = 4;
                gm_set_u32(R(3) + 1104, R(0));
            }
            break;
        case 0x808F114Cu:
            R(4) = 0x80940000u;
            R(0) = 1;
            gm_set_u32(R(3) + 1064, R(0));
            R(3) = R(3) + 680;
            LFS(1, R(4) - 12540);
            BL(0x808F1164u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(29, 0x80940000u);
            R(3) = R(31) + 680;
            LFS(1, R(29) - 12608);
            BL(0x808F1174u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(29) - 12608);
            R(3) = R(31) + 624;
            BL(0x808F1180u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(30, 0x80980000u);
            R(3) = gm_u32(R(31) + 1076);
            NV_R(30, (R(30) + 24120));
            LFS(1, R(29) - 12608);
            R(0) = R(30) + 80;
            gm_set_u32(R(3) + 60, R(0));
            R(4) = 0;
            R(5) = (uint32_t)-1;
            R(3) = gm_u32(R(31) + 1076);
            BL(0x808F11A8u, hle_fn_801038F0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 34);
            R(3) = 0x80430000u;
            gm_set_u32(R(31) + 1084, R(0));
            R(5) = R(31) + 172;
            R(4) = 96;
            R(6) = 1;
            R(3) = gm_u32(R(3) - 23940);
            BL(0x808F11C8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(0) = 5;
            gm_set_u32(R(31) + 1104, R(0));
            break;
        case 0x808F11D4u:
            R(0) = gm_u32(R(3) + 1084);
            if (CMPS(R(0), 0) > 0) {
                R(3) = gm_u32(R(3) + 1076);
                BL(0x808F11E8u, hle_fn_801037C0);
                R(12) = gm_u32(R(31) + 496);
                R(3) = R(31) + 496;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F11FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(31) + 1084);
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 1084, R(0));
            } else {
                R(0) = 6;
                gm_set_u32(R(3) + 1104, R(0));
            }
            break;
        case 0x808F1218u:
            R(5) = gm_u32(R(3) + 1072);
            R(4) = 0x80940000u;
            LFS(0, R(4) - 12608);
            LFS(3, R(5) + 180);
            LFS(4, R(3) + 180);
            ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d - ctx->f[0].d);
            LFS(1, R(5) + 172);
            LFS(5, R(3) + 172);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[4].d);
            STFS(sp + 44, 1);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[5].d);
            STFS(sp + 52, 3);
            STFS(sp + 48, 0);
            STFS(sp + 32, 5);
            STFS(sp + 40, 4);
            STFS(sp + 36, 0);
            STFS(sp + 8, 1);
            STFS(sp + 12, 6);
            STFS(sp + 16, 2);
            BL(0x808F1268u, hle_fn_801611C0);
            R(9) = 0x80980000u;
            R(5) = (uint32_t)(int16_t)R(3);
            R(8) = R(9) + 24120;
            R(7) = 0x80370000u;
            R(0) = (uint32_t)(int16_t)gm_u16(R(8) + 28);
            R(3) = R(31);
            R(6) = gm_u32(R(31) + 1072);
            R(4) = sp + 20;
            R(0) = divw((int32_t)R(5), (int32_t)R(0));
            R(7) = R(7) + 32224;
            R(5) = 0;
            gm_set_u32(R(31) + 1080, R(0));
            R(0) = (uint32_t)(int16_t)gm_u16(R(8) + 28);
            gm_set_u32(R(31) + 1084, R(0));
            LFS(1, R(9) + 24120);
            LFS(0, R(8) + 56);
            LFS(2, R(8) + 52);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
            LFS(4, R(6) + 180);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
            LFS(5, R(6) + 176);
            LFS(0, R(6) + 172);
            STFS(sp + 20, 0);
            R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 48);
            STFS(sp + 24, 5);
            LFS(1, R(8) + 44);
            STFS(sp + 28, 4);
            BL(0x808F12D8u, hle_fn_800F69F0);
            R(0) = 7;
            gm_set_u32(R(31) + 1104, R(0));
            break;
        case 0x808F12E4u:
            R(5) = gm_u32(R(3) + 1084);
            if (CMPS(R(5), 0) > 0) {
                R(4) = gm_u32(R(3) + 1080);
                R(0) = R(5) - 1;
                R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
                R(4) = (uint32_t)(int16_t)R(4);
                gm_set_u32(R(3) + 1084, R(0));
                R(0) = R(5) + R(4);
                gm_set_u16(R(3) + 258, R(0));
            }
            R(3) = R(31);
            BL(0x808F1314u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 16;
                gm_set_u32(R(31) + 1104, R(0));
            }
            break;
        case 0x808F1328u:
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F1338u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x808F1338u:
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
}

/* 0x808F1360: (by use) */
static void te_183bb0(GM_CTX) {
    R(0) = 8;
    gm_set_u32(R(3) + 1104, R(0));
}

/* 0x808F1370: (by use) */
static void te_183bc0(GM_CTX) {
    I2_FN(0x808F1370u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1104);
    R(0) = R(4) - 8;
    if (CMPU(R(0), 0x8u) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 24420;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x808F13B4u:
            R(4) = 9;
            R(0) = 1;
            gm_set_u32(R(3) + 1104, R(4));
            gm_set_u8(R(3) + 292, R(0));
            break;
        case 0x808F13C8u:
            R(4) = R(31);
            R(3) = sp + 32;
            BL(0x808F13D4u, hle_fn_2_183770);
            R(3) = 0x80980000u;
            R(7) = 0x80370000u;
            R(5) = R(3) + 24120;
            LFS(1, R(3) + 24120);
            LFS(2, R(5) + 72);
            R(3) = R(31);
            LFS(0, R(5) + 76);
            R(4) = sp + 32;
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
            R(6) = (uint32_t)(int16_t)gm_u16(R(5) + 68);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
            LFS(1, R(5) + 64);
            R(7) = R(7) + 32224;
            R(5) = 0;
            BL(0x808F1410u, hle_fn_800F69F0);
            R(0) = 10;
            gm_set_u32(R(31) + 1104, R(0));
            break;
        case 0x808F141Cu:
            BL(0x808F1420u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x808F1430u, hle_fn_800F6CB0);
                R(3) = 0x80980000u;
                R(0) = 11;
                R(3) = R(3) + 24120;
                R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 32);
                gm_set_u32(R(31) + 1084, R(3));
                gm_set_u32(R(31) + 1104, R(0));
            }
            break;
        case 0x808F144Cu:
            R(4) = gm_u32(R(3) + 1084);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1084, R(0));
            } else {
                R(0) = 12;
                gm_set_u32(R(3) + 1104, R(0));
            }
            break;
        case 0x808F1470u:
            R(4) = 0x80940000u;
            R(0) = 1;
            gm_set_u32(R(3) + 1064, R(0));
            R(3) = R(3) + 680;
            LFS(1, R(4) - 12540);
            BL(0x808F1488u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(29, 0x80940000u);
            R(3) = R(31) + 680;
            LFS(1, R(29) - 12608);
            BL(0x808F1498u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(29) - 12608);
            R(3) = R(31) + 624;
            BL(0x808F14A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            NV_R(30, 0x80980000u);
            R(3) = gm_u32(R(31) + 1076);
            NV_R(30, (R(30) + 24120));
            LFS(1, R(29) - 12608);
            R(0) = R(30) + 80;
            gm_set_u32(R(3) + 60, R(0));
            R(4) = 0;
            R(5) = (uint32_t)-1;
            R(3) = gm_u32(R(31) + 1076);
            BL(0x808F14CCu, hle_fn_801038F0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 34);
            R(3) = 0x80430000u;
            gm_set_u32(R(31) + 1084, R(0));
            R(5) = R(31) + 172;
            R(4) = 97;
            R(6) = 1;
            R(3) = gm_u32(R(3) - 23940);
            BL(0x808F14ECu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(0) = 13;
            gm_set_u32(R(31) + 1104, R(0));
            break;
        case 0x808F14F8u:
            R(0) = gm_u32(R(3) + 1084);
            if (CMPS(R(0), 0) > 0) {
                R(3) = gm_u32(R(3) + 1076);
                BL(0x808F150Cu, hle_fn_801037C0);
                R(12) = gm_u32(R(31) + 680);
                R(3) = R(31) + 680;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F1520u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(31) + 1084);
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 1084, R(0));
            } else {
                R(0) = 14;
                gm_set_u32(R(3) + 1104, R(0));
            }
            break;
        case 0x808F153Cu:
            R(4) = 0x80940000u;
            R(0) = 0;
            gm_set_u32(R(3) + 1064, R(0));
            R(3) = R(3) + 624;
            LFS(1, R(4) - 12540);
            BL(0x808F1554u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(4) = 0x80370000u;
            R(3) = R(4) + 32212;
            LFS(0, R(4) + 32212);
            LFS(1, R(3) + 8);
            ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(0, R(3) + 4);
            ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(sp + 20, 2);
            ctx->f[1].d = frsp(ctx->f[2].d);
            ctx->f[2].d = frsp(ctx->f[3].d);
            STFS(sp + 24, 0);
            STFS(sp + 28, 3);
            BL(0x808F158Cu, hle_fn_801611C0);
            R(4) = 0x80980000u;
            R(5) = (uint32_t)(int16_t)R(3);
            R(4) = R(4) + 24120;
            R(0) = 15;
            R(3) = (uint32_t)(int16_t)gm_u16(R(4) + 30);
            R(3) = divw((int32_t)R(5), (int32_t)R(3));
            gm_set_u32(R(31) + 1080, R(3));
            R(3) = (uint32_t)(int16_t)gm_u16(R(4) + 30);
            gm_set_u32(R(31) + 1084, R(3));
            gm_set_u32(R(31) + 1104, R(0));
            break;
        case 0x808F15B8u:
            R(4) = gm_u32(R(3) + 1084);
            R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
            R(0) = gm_u32(R(3) + 1080);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(5) = R(5) + R(0);
            if (CR_BIT(ctx, 1)) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1084, R(0));
                gm_set_u16(R(3) + 258, R(5));
            } else {
                R(4) = 0x80370000u;
                R(3) = R(4) + 32212;
                LFS(0, R(4) + 32212);
                LFS(1, R(3) + 8);
                ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
                LFS(0, R(3) + 4);
                ctx->f[3].u = ctx->f[1].u ^ 0x8000000000000000ull;
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                STFS(sp + 8, 2);
                ctx->f[1].d = frsp(ctx->f[2].d);
                ctx->f[2].d = frsp(ctx->f[3].d);
                STFS(sp + 12, 0);
                STFS(sp + 16, 3);
                BL(0x808F1618u, hle_fn_801611C0);
                R(0) = 16;
                gm_set_u16(R(31) + 258, R(3));
                gm_set_u32(R(31) + 1104, R(0));
            }
            break;
        case 0x808F1628u:
            BL(0x808F162Cu, hle_fn_2_183420);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F1640u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
}

/* 0x808F1660: the unit's static init */
static void te_sinit(GM_CTX) {
    I2_FN(0x808F1660u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808F0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 24072;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12608));
    R(4) = R(4) + 5936;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 112);
    NV_R(30, (R(30) + 2880));
    LFS(1, R(31) + 116);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 120);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F16D0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(1, R(31) + 124);
        R(3) = R(3) + 24120;
        LFS(0, R(31) + 0);
        R(0) = 1;
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F1730: the unit's static destroy */
static void te_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 24072;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F1750: daWmTogezo_c build (profile WM_TOGEZO, 686): new daWmTogezo_c */
static void tg_build(GM_CTX) {
    I2_FN(0x808F1750u);
    R(3) = 552;
    BL(0x808F1764u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F1770u, hle_fn_2_183FD0);
    }
}

/* 0x808F1780: daWmTogezo_c::daWmTogezo_c() */
static void tg_ctor(GM_CTX) {
    I2_FN(0x808F1780u);
    NV_R(31, R(3));
    BL(0x808F1798u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 24752;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808F17ACu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x808F17BCu, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808F17DCu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808F1800: daWmTogezo_c::dtor (vtable 0x809860B0 + 0x48) */
static void tg_dtor(GM_CTX) {
    I2_FN(0x808F1800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 488;
        BL(0x808F183Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808F1848u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808F1854u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F1868u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F1874u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F1880u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F1890u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F18B0: daWmTogezo_c::create (vtable 0x809860B0 + 0x8) */
static void tg_create(GM_CTX) {
    I2_FN(0x808F18B0u);
    NV_R(31, R(3));
    BL(0x808F18C8u, hle_fn_2_184240);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 12456);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808F18F4u, hle_fn_2_1843B0);
    R(3) = R(31);
    R(4) = R(31) + 424;
    BL(0x808F1900u, hle_fn_2_1842F0);
    R(3) = 1;
}

/* 0x808F1920: daWmTogezo_c::execute (vtable 0x809860B0 + 0x20) */
static void tg_execute(GM_CTX) {
    I2_FN(0x808F1920u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808F1948u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F1964u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 548);
    R(4) = 0x80940000u;
    R(4) = R(4) - 12452;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808F1980u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    R(4) = R(30) + 424;
    BL(0x808F1990u, hle_fn_2_1842F0);
    R(3) = 1;
}

/* 0x808F19B0: daWmTogezo_c::draw (vtable 0x809860B0 + 0x2C) */
static void tg_draw(GM_CTX) {
    I2_FN(0x808F19B0u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F19CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F19E0: daWmTogezo_c::doDelete (vtable 0x809860B0 + 0x14) */
static void tg_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808F19F0: (by use) */
static void tg_184240(GM_CTX) {
    I2_FN(0x808F19F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808F1A24u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 24720;
    R(4) = R(31) + 24740;
    R(3) = R(3) + 4;
    BL(0x808F1A44u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 420, R(3));
    R(3) = R(30) + 420;
    R(4) = R(31) + 24740;
    BL(0x808F1A54u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 424;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F1A74u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 424;
    BL(0x808F1A7Cu, hle_fn_800F2A30);
    R(3) = R(30) + 392;
    BL(0x808F1A84u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808F1AA0: (by use) */
static void tg_1842f0(GM_CTX) {
    I2_FN(0x808F1AA0u);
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
    BL(0x808F1AF4u, PSMTXTrans_801C0BD0);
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
    BL(0x808F1B20u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x808F1B2Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + 220;
    BL(0x808F1B38u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808F1B44u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F1B60: (by use) */
static void tg_1843b0(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, R(5) - 12480);
    R(5) = 0x80430000u;
    STFS(R(3) + 220, 1);
    LFS(0, R(4) - 12440);
    STFS(R(3) + 224, 1);
    STFS(R(3) + 228, 1);
    R(4) = gm_u32(R(5) - 24160);
    LFS(1, R(4) + 172);
    STFS(R(3) + 172, 1);
    LFS(1, R(4) + 176);
    STFS(R(3) + 176, 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(1, R(4) + 180);
    STFS(R(3) + 180, 1);
    STFS(R(3) + 176, 0);
    hle_fn_2_184400(ctx, base);
}

/* 0x808F1BB0: (by use) */
static void tg_184400(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 548, R(0));
}

/* 0x808F1BC0: (by use) a state (the member pointer at 0x8093CF5C) */
static void tg_state0(GM_CTX) {
}

/* 0x808F1BD0: daWmTogezo_c::processCutsceneCommand (vtable 0x809860B0 + 0x60) */
static void tg_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F1BD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F1C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) != 0) {
                if (CMPS(R(30), 89) != 0) {
                    if (CMPS(R(30), 142) == 0) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 24160);
                        BL(0x808F1C48u, hle_fn_2_19B140);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(29);
                            BL(0x808F1C58u, hle_fn_2_184530);
                        }
                    }
                } else {
                    R(3) = R(29);
                    BL(0x808F1C38u, hle_fn_2_184530);
                }
            }
            if (CMPS(R(30), 89) != 0) {
                if (CMPS(R(30), 142) != 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808F1CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 24160);
                    BL(0x808F1C84u, hle_fn_2_19B140);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(29);
                        BL(0x808F1C94u, hle_fn_2_184620);
                    } else {
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808F1CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(3) = R(29);
                BL(0x808F1C74u, hle_fn_2_184620);
            }
        }
    }
}

/* 0x808F1CE0: (by use) */
static void tg_184530(GM_CTX) {
    I2_FN(0x808F1CE0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    R(6) = 0x80430000u;
    R(0) = 0;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12480));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 292, R(4));
    R(4) = 0x80430000u;
    gm_set_u16(R(3) + 256, R(0));
    R(5) = gm_u32(R(6) - 24160);
    LFS(2, R(5) + 172);
    STFS(R(3) + 172, 2);
    LFS(1, R(5) + 176);
    STFS(R(3) + 176, 1);
    LFS(0, R(5) + 180);
    STFS(R(3) + 180, 0);
    STFS(R(3) + 184, 2);
    STFS(R(3) + 188, 1);
    STFS(R(3) + 192, 0);
    R(3) = sp + 8;
    R(5) = gm_u32(R(6) - 24160);
    R(4) = gm_u32(R(4) - 24180);
    R(5) = gm_u32(R(5) + 556);
    BL(0x808F1D54u, hle_fn_80100200);
    LFS(2, sp + 12);
    R(7) = 0x80370000u;
    LFS(0, R(31) + 48);
    R(5) = R(31) + 0;
    LFS(3, sp + 8);
    R(3) = R(30);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[0].d);
    LFS(1, R(31) + 44);
    LFS(6, sp + 16);
    R(4) = sp + 20;
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[3].d - ctx->f[1].d);
    LFS(2, R(5) + 16);
    LFS(1, R(31) + 0);
    R(7) = R(7) + 32224;
    LFS(0, R(5) + 20);
    R(6) = 45;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    STFS(sp + 28, 6);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(1, R(5) + 8);
    STFS(sp + 20, 5);
    R(5) = 0;
    STFS(sp + 24, 4);
    BL(0x808F1DB4u, hle_fn_800F69F0);
}

/* 0x808F1DD0: (by use) */
static void tg_184620(GM_CTX) {
    I2_FN(0x808F1DD0u);
    R(4) = 2000;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x808F1DF0u, hle_fn_800F64E0);
    R(3) = R(31);
    BL(0x808F1DF8u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808F1E08u, hle_fn_800F6CB0);
        R(0) = 0;
        gm_set_u8(R(31) + 292, R(0));
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23956);
        R(4) = 14;
        R(6) = 0;
        R(7) = 0;
        BL(0x808F1E2Cu, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 86;
        R(6) = 1;
        BL(0x808F1E44u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F1E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808F1E70: the unit's static init */
static void tg_sinit(GM_CTX) {
    I2_FN(0x808F1E70u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 12480;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 52);
    R(6) = R(6) + 24672;
    LFS(1, R(5) + 56);
    LFS(0, R(5) + 60);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 7936;
    R(5) = R(5) + 2904;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F1ED4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 2916, R(0));
}

/* 0x808F1F00: the unit's static destroy */
static void tg_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 24672;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F1F20: daWmToride_c build (profile WM_TORIDE, 640): new daWmToride_c */
static void to_build(GM_CTX) {
    I2_FN(0x808F1F20u);
    R(3) = 728;
    BL(0x808F1F34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F1F40u, hle_fn_2_1847A0);
    }
}

/* 0x808F1F50: daWmToride_c::daWmToride_c() */
static void to_ctor(GM_CTX) {
    I2_FN(0x808F1F50u);
    NV_R(30, R(3));
    BL(0x808F1F6Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 25064;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 392;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808F1F88u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 420, R(31));
    R(3) = R(30) + 424;
    BL(0x808F1F98u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 436;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 4;
    BL(0x808F1FB8u, __construct_array_802DC9A0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 664, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 660, R(3));
    R(3) = R(30) + 672;
    gm_set_u32(R(30) + 668, R(31));
    BL(0x808F1FD4u, hle___ct__12mAllocator_cFv);
    R(4) = 0x80970000u;
    R(3) = R(30);
    R(4) = R(4) - 14896;
    gm_set_u32(R(30) + 660, R(4));
}

/* 0x808F2000: daWmToride_c::dtor (vtable 0x809861E8 + 0x48) */
static void to_dtor(GM_CTX) {
    I2_FN(0x808F2000u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x294u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808F2034u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 436;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 4;
        BL(0x808F204Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808F2058u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808F2064u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F207Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F2088u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F2094u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F20A4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F20C0: daWmToride_c::create (vtable 0x809861E8 + 0x8) */
static void to_create(GM_CTX) {
    I2_FN(0x808F20C0u);
    NV_R(30, R(3));
    BL(0x808F20DCu, hle_fn_2_184B50);
    R(4) = 0x80940000u;
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 176);
    R(3) = R(30);
    LFS(1, R(30) + 180);
    LFS(0, R(4) - 12416);
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
    BL(0x808F2108u, hle_fn_2_184D30);
    R(3) = R(30);
    BL(0x808F2110u, hle_fn_2_184DE0);
    NV_R(31, 0x80430000u);
    R(3) = gm_u8(R(31) - 23987);
    BL(0x808F211Cu, hle_fn_800FB2D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808F212Cu, hle_fn_800FD8A0);
        if (CMPS(R(3), 0) == 0 && (R(3) = R(30), BL(0x808F213Cu, hle_fn_2_1855C0), CMPS(R(3), 0) != 0)) {
            R(3) = R(30);
            BL(0x808F214Cu, hle_fn_800FD820);
            if (CMPS(R(3), 1) != 0) {
                R(3) = gm_u8(R(31) - 23987);
                BL(0x808F215Cu, hle_fn_2_1899F0);
                R(4) = R(30);
                R(5) = 1;
                BL(0x808F2168u, hle_fn_2_189960);
            } else {
                R(3) = gm_u8(R(31) - 23987);
                BL(0x808F2174u, hle_fn_2_1899F0);
                R(4) = R(30);
                R(5) = 2;
                BL(0x808F2180u, hle_fn_2_189960);
            }
        }
    } else {
        R(3) = R(30);
        BL(0x808F218Cu, hle_fn_800FD8A0);
        if (CMPS(R(3), 0) == 0 && (R(3) = R(30), BL(0x808F219Cu, hle_fn_2_1855C0), CMPS(R(3), 0) != 0) && (R(3) = 644, R(4) = 0, BL(0x808F21B0u, hle_search__7fBase_cF6ActorsP7fBase_c), CMPS(R(3), 0) == 0)) {
            R(3) = gm_u8(R(31) - 23987);
            BL(0x808F21C0u, hle_fn_2_1899F0);
            R(4) = R(30);
            R(5) = 2;
            BL(0x808F21CCu, hle_fn_2_189960);
        }
    }
    R(3) = 1;
}

/* 0x808F21F0: daWmToride_c::execute (vtable 0x809861E8 + 0x20) */
static void to_execute(GM_CTX) {
    I2_FN(0x808F21F0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808F221Cu, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(29) + 96);
    R(4) = R(3);
    R(3) = R(29);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F2238u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(29) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(29) + 172;
    BL(0x808F224Cu, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(12) = gm_u32(R(29) + 424);
    R(3) = R(29) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F2260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, (R(29) + 436));
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F227Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 56));
        if (CMPS(R(30), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(29);
    BL(0x808F2294u, hle_fn_2_184D30);
    R(3) = 1;
}

/* 0x808F22C0: daWmToride_c::draw (vtable 0x809861E8 + 0x2C) */
static void to_draw(GM_CTX) {
    I2_FN(0x808F22C0u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F22DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F22F0: daWmToride_c::doDelete (vtable 0x809861E8 + 0x14) */
static void to_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808F2300: (by use) */
static void to_184b50(GM_CTX) {
    I2_FN(0x808F2300u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(29, 0x80940000u);
    NV_R(30, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(22, R(3));
    NV_R(29, (R(29) - 12416));
    NV_R(30, (R(30) + 24864));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808F2344u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 144;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 160;
    R(3) = R(3) + 4;
    BL(0x808F235Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(22) + 420, R(3));
    R(3) = R(22) + 420;
    R(4) = R(30) + 160;
    BL(0x808F236Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(22) + 424;
    R(4) = sp + 8;
    R(5) = R(22) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F2390u, hle_fn_8016A3A0);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(22) + 660;
    R(4) = sp + 20;
    R(6) = R(22) + 392;
    R(5) = 8;
    R(7) = 0;
    BL(0x808F23ACu, hle_fn_80165520);
    NV_R(24, (R(22) + 436));
    NV_R(25, R(22));
    NV_R(27, R(24));
    NV_R(28, (R(30) + 128));
    NV_R(26, (R(29) + 8));
    NV_R(23, 0);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(22) + 420;
        BL(0x808F23D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(27);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(31));
        R(6) = R(22) + 392;
        R(7) = 0;
        BL(0x808F23F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(26) + 0);
        R(3) = R(27);
        gm_set_u8(R(25) + 488, R(0));
        LFS(1, R(29) + 24);
        BL(0x808F2404u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(29) + 24);
        R(3) = R(27);
        BL(0x808F2410u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(23, (R(23) + 1));
        NV_R(27, (R(27) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(26, (R(26) + 4));
        NV_R(25, (R(25) + 56));
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(22) + 604;
    BL(0x808F2434u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(3) = R(22) + 424;
    R(4) = R(22) + 604;
    R(5) = R(30) + 160;
    R(6) = 0;
    BL(0x808F2448u, fn_800DF990);
    NV_R(23, 0);
    for (;;) {
        R(3) = R(24);
        BL(0x808F2454u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
        R(4) = R(24);
        R(3) = R(22) + 424;
        R(5) = R(30) + 172;
        R(6) = 0;
        BL(0x808F2468u, fn_800DF990);
        R(4) = R(24);
        R(3) = R(22) + 424;
        R(5) = R(30) + 184;
        R(6) = 0;
        BL(0x808F247Cu, fn_800DF990);
        NV_R(23, (R(23) + 1));
        NV_R(24, (R(24) + 56));
        if (CMPS(R(23), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, R(29) + 28);
    R(3) = R(22) + 660;
    R(5) = R(22) + 604;
    R(4) = 0;
    BL(0x808F24A0u, hle_fn_801656C0);
    R(12) = gm_u32(R(22) + 424);
    R(3) = R(22) + 424;
    R(4) = R(22) + 660;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F24B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(22) + 424;
    BL(0x808F24C0u, hle_fn_800F2A20);
    R(3) = R(22) + 392;
    BL(0x808F24C8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808F24E0: (by use) */
static void to_184d30(GM_CTX) {
    I2_FN(0x808F24E0u);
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
    BL(0x808F252Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808F2558u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808F2564u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808F2570u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808F257Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F2590: (by use) */
static void to_184de0(GM_CTX) {
    I2_FN(0x808F2590u);
    R(5) = 0;
    R(4) = 0x80430000u;
    R(0) = (uint32_t)-1;
    NV_R(29, R(3));
    gm_set_u8(R(3) + 724, R(5));
    NV_R(30, gm_u32(R(4) - 24148));
    gm_set_u32(R(3) + 708, R(0));
    gm_set_u8(R(3) + 704, R(5));
    BL(0x808F25CCu, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x808F25DCu, hle_fn_800FD820);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x2u) > 0) {
            if (CMPS(R(3), 6) != 0) {
                if (CMPS(R(3), 5) != 0 && CMPS(R(3), 7) != 0) {
                    if (CMPS(R(3), 0) == 0 || CMPS(R(3), 8) == 0) {
                        R(3) = R(29);
                        BL(0x808F26F8u, hle_fn_800FD880);
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = 1;
                            gm_set_u8(R(29) + 704, R(0));
                            R(3) = R(29) + 660;
                            R(4) = 1;
                            BL(0x808F2714u, hle_fn_80165780);
                            NV_R(31, 0x80940000u);
                            R(3) = R(29) + 660;
                            LFS(1, R(31) - 12388);
                            R(5) = R(29) + 436;
                            R(4) = 1;
                            BL(0x808F272Cu, hle_fn_801656C0);
                            LFS(1, R(29) + 476);
                            R(3) = R(29) + 436;
                            LFS(0, R(31) - 12388);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                            BL(0x808F2740u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(3) = R(29);
                            BL(0x808F2748u, hle_fn_2_185460);
                        }
                    }
                } else {
                    R(3) = R(29) + 660;
                    R(4) = 1;
                    BL(0x808F26B4u, hle_fn_80165780);
                    R(4) = 0x80940000u;
                    R(3) = R(29) + 660;
                    LFS(1, R(4) - 12388);
                    R(5) = R(29) + 436;
                    R(4) = 1;
                    BL(0x808F26CCu, hle_fn_801656C0);
                    R(4) = 0x80940000u;
                    R(3) = R(29) + 436;
                    LFS(1, R(4) - 12392);
                    BL(0x808F26DCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 5;
                    gm_set_u32(R(29) + 708, R(0));
                    R(3) = R(29);
                    BL(0x808F26ECu, hle_fn_2_185460);
                }
            } else {
                R(3) = R(29);
                BL(0x808F261Cu, hle_fn_800FD880);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 6;
                    gm_set_u32(R(29) + 708, R(0));
                } else {
                    R(0) = 7;
                    gm_set_u32(R(29) + 708, R(0));
                }
                R(3) = R(29);
                BL(0x808F2640u, hle_fn_2_185460);
            }
        } else {
            R(3) = R(29);
            BL(0x808F264Cu, hle_fn_800FD920);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 26;
                gm_set_u32(R(29) + 708, R(0));
            } else {
                R(0) = 5;
                gm_set_u32(R(29) + 708, R(0));
            }
            R(3) = R(29) + 660;
            R(4) = 1;
            BL(0x808F2674u, hle_fn_80165780);
            R(4) = 0x80940000u;
            R(3) = R(29) + 660;
            LFS(1, R(4) - 12388);
            R(5) = R(29) + 436;
            R(4) = 1;
            BL(0x808F268Cu, hle_fn_801656C0);
            R(4) = 0x80940000u;
            R(3) = R(29) + 436;
            LFS(1, R(4) - 12392);
            BL(0x808F269Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(3) = R(29);
            BL(0x808F26A4u, hle_fn_2_185460);
        }
    } else {
        R(3) = R(29);
        BL(0x808F2754u, hle_fn_800FD820);
        if (CMPS(R(3), 1) == 0) {
            R(0) = 6;
            gm_set_u32(R(29) + 708, R(0));
        }
    }
    R(4) = gm_u32(R(29) + 708);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(30);
        R(5) = R(29);
        R(6) = 0;
        R(7) = 200;
        BL(0x808F2784u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
    R(3) = R(29);
    BL(0x808F278Cu, hle_fn_2_185000);
}

/* 0x808F27B0: (by use) */
static void to_185000(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 700, R(0));
}

/* 0x808F27C0: daWmToride_c::processCutsceneCommand (vtable 0x809861E8 + 0x60) */
static void to_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F27C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(29, 0x80940000u);
    NV_R(29, (R(29) - 12416));
    NV_R(28, R(5));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F27FCu, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0 && CMPS(R(31), 119) != 0 && CMPS(R(31), 120) != 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 313, R(0));
        } else {
            if (CMPS(R(28), 0) != 0) {
                if (CMPS(R(31), 44) != 0) {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(31), 15) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 13) != 0) {
                                    if (!CR_BIT(ctx, 0)) {
                                        R(3) = R(30) + 660;
                                        R(4) = 1;
                                        BL(0x808F2AB4u, hle_fn_80165780);
                                        LFS(1, R(29) + 28);
                                        R(3) = R(30) + 660;
                                        R(5) = R(30) + 548;
                                        R(4) = 1;
                                        BL(0x808F2AC8u, hle_fn_801656C0);
                                        LFS(1, R(29) + 24);
                                        R(3) = R(30) + 548;
                                        BL(0x808F2AD4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                        LFS(1, R(29) + 28);
                                        R(3) = R(30) + 548;
                                        BL(0x808F2AE0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                        R(3) = 0x80430000u;
                                        R(5) = R(30) + 172;
                                        R(3) = gm_u32(R(3) - 23940);
                                        R(4) = 33;
                                        R(6) = 1;
                                        BL(0x808F2AF8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                    }
                                } else {
                                    R(0) = gm_u8(R(30) + 704);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(3) = R(30) + 660;
                                        R(4) = 1;
                                        BL(0x808F29ACu, hle_fn_80165780);
                                        LFS(1, R(29) + 28);
                                        R(3) = R(30) + 660;
                                        R(5) = R(30) + 436;
                                        R(4) = 1;
                                        BL(0x808F29C0u, hle_fn_801656C0);
                                        LFS(1, R(29) + 32);
                                        R(3) = R(30) + 436;
                                        BL(0x808F29CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                        LFS(1, R(29) + 24);
                                        R(3) = R(30) + 436;
                                        BL(0x808F29D8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                        R(3) = 0x80430000u;
                                        R(5) = R(30) + 172;
                                        R(3) = gm_u32(R(3) - 23940);
                                        R(4) = 32;
                                        R(6) = 1;
                                        BL(0x808F29F0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 17) < 0) {
                                    R(3) = R(30) + 660;
                                    R(4) = 1;
                                    BL(0x808F2A60u, hle_fn_80165780);
                                    LFS(1, R(29) + 28);
                                    R(3) = R(30) + 660;
                                    R(5) = R(30) + 492;
                                    R(4) = 1;
                                    BL(0x808F2A74u, hle_fn_801656C0);
                                    LFS(1, R(29) + 24);
                                    R(3) = R(30) + 492;
                                    BL(0x808F2A80u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                    LFS(1, R(29) + 28);
                                    R(3) = R(30) + 492;
                                    BL(0x808F2A8Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                    R(3) = 0x80430000u;
                                    R(5) = R(30) + 172;
                                    R(3) = gm_u32(R(3) - 23940);
                                    R(4) = 34;
                                    R(6) = 1;
                                    BL(0x808F2AA4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                }
                            }
                        } else {
                            R(0) = gm_u8(R(30) + 704);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(30) + 660;
                                R(4) = 1;
                                BL(0x808F2A0Cu, hle_fn_80165780);
                                LFS(1, R(29) + 28);
                                R(3) = R(30) + 660;
                                R(5) = R(30) + 436;
                                R(4) = 1;
                                BL(0x808F2A20u, hle_fn_801656C0);
                                LFS(1, R(29) + 32);
                                R(3) = R(30) + 436;
                                BL(0x808F2A2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                LFS(1, R(29) + 24);
                                R(3) = R(30) + 436;
                                BL(0x808F2A38u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(30) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 32;
                                R(6) = 1;
                                BL(0x808F2A50u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        }
                    } else {
                        if (CMPS(R(31), 119) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 95) == 0) {
                                    R(3) = R(30);
                                    BL(0x808F28E0u, hle_fn_800FD800);
                                    if (CMPS(R(3), 4) == 0) {
                                        R(3) = R(30);
                                        BL(0x808F28F0u, hle_fn_800FD820);
                                        if (CMPS(R(3), 4) != 0 && (R(3) = R(30), BL(0x808F2900u, hle_fn_800FD820), CMPS(R(3), 7) != 0)) {
                                            R(12) = gm_u32(R(30) + 96);
                                            R(3) = R(30);
                                            R(12) = gm_u32(R(12) + 104);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x808F2978u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        } else {
                                            R(0) = 0;
                                            gm_set_u8(R(30) + 704, R(0));
                                            R(3) = R(30) + 660;
                                            R(4) = 1;
                                            BL(0x808F291Cu, hle_fn_80165780);
                                            LFS(1, R(29) + 28);
                                            R(3) = R(30) + 660;
                                            R(5) = R(30) + 492;
                                            R(4) = 1;
                                            BL(0x808F2930u, hle_fn_801656C0);
                                            LFS(1, R(29) + 24);
                                            R(3) = R(30) + 492;
                                            BL(0x808F293Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                            LFS(1, R(29) + 28);
                                            R(3) = R(30) + 492;
                                            BL(0x808F2948u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                            R(3) = 0x80430000u;
                                            R(5) = R(30) + 172;
                                            R(3) = gm_u32(R(3) - 23940);
                                            R(4) = 34;
                                            R(6) = 1;
                                            BL(0x808F2960u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                        }
                                    } else {
                                        R(12) = gm_u32(R(30) + 96);
                                        R(3) = R(30);
                                        R(12) = gm_u32(R(12) + 104);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808F2990u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 121) < 0) {
                                    R(3) = 0x80430000u;
                                    R(4) = 7;
                                    R(5) = gm_u32(R(3) - 23932);
                                    R(3) = R(30) + 172;
                                    R(0) = 0;
                                    gm_set_u32(R(5) + 1540, R(4));
                                    gm_set_u32(R(5) + 1524, R(3));
                                    gm_set_u32(R(5) + 1520, R(0));
                                    gm_set_u8(R(5) + 1572, R(0));
                                    gm_set_u32(R(5) + 1544, R(0));
                                }
                            }
                        } else {
                            R(3) = 0x80430000u;
                            R(4) = 2;
                            R(5) = gm_u32(R(3) - 23932);
                            R(3) = R(30) + 172;
                            R(0) = 0;
                            gm_set_u32(R(5) + 1540, R(4));
                            gm_set_u32(R(5) + 1524, R(3));
                            gm_set_u32(R(5) + 1520, R(0));
                            gm_set_u8(R(5) + 1572, R(0));
                            gm_set_u32(R(5) + 1544, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x808F2B04u, hle_fn_2_1855C0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u8(R(3) - 23987);
                        BL(0x808F2B18u, hle_fn_2_1899F0);
                        R(4) = R(30);
                        R(5) = 3;
                        BL(0x808F2B24u, hle_fn_2_189960);
                    }
                }
            }
            R(0) = R(31) - 119;
            if (CMPU(R(0), 0x1u) > 0) {
                if (CMPS(R(31), 13) != 0 && CMPS(R(31), 15) != 0) {
                    if (CMPS(R(31), 95) != 0 && CMPS(R(31), 16) != 0) {
                        if (CMPS(R(31), 14) != 0) {
                            R(0) = 1;
                            gm_set_u8(R(30) + 313, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(30) + 704, R(0));
                            gm_set_u8(R(30) + 313, R(0));
                        }
                    } else {
                        R(3) = R(30) + 492;
                        BL(0x808F2BBCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0;
                            R(0) = 1;
                            gm_set_u8(R(30) + 704, R(3));
                            gm_set_u8(R(30) + 313, R(0));
                        }
                    }
                } else {
                    R(3) = R(30) + 436;
                    BL(0x808F2B90u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0 || (R(0) = gm_u8(R(30) + 704), CMPS(R(0), 0) != 0)) {
                        R(0) = 1;
                        gm_set_u8(R(30) + 704, R(0));
                        gm_set_u8(R(30) + 313, R(0));
                    }
                }
            } else {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23932);
                R(0) = gm_u32(R(3) + 1524);
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808F2B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808F2C10: (by use) */
static void to_185460(GM_CTX) {
    I2_FN(0x808F2C10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 724);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 724, R(0));
        R(3) = R(3) + 424;
        BL(0x808F2C40u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(4) = 0x80980000u;
        R(3) = sp + 8;
        R(4) = R(4) + 25352;
        BL(0x808F2C54u, hle_fn_80164F00);
        R(4) = R(3);
        R(3) = R(31) + 424;
        R(5) = R(31) + 712;
        BL(0x808F2C64u, hle_fn_80168230);
        R(5) = gm_u32(R(31) + 4);
        R(4) = R(31);
        R(6) = R(31) + 712;
        R(3) = 669;
        R(7) = 0;
        BL(0x808F2C7Cu, hle_fn_800F2A00);
    }
}

/* 0x808F2C90: (by use) */
static void to_1854e0(GM_CTX) {
    I2_FN(0x808F2C90u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 640;
    BL(0x808F2CB0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    R(4) = R(31);
    BL(0x808F2CB8u, hle_fn_2_185520);
}

/* 0x808F2CD0: (by use) */
static void to_185520(GM_CTX) {
    I2_FN(0x808F2CD0u);
    R(5) = 0x80940000u;
    LFS(1, R(5) - 12392);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 604;
    BL(0x808F2CFCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 604;
    LFS(1, R(4) - 12388);
    BL(0x808F2D0Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    if (CMPS(R(31), 0) != 0) {
        R(3) = 0x80430000u;
        R(5) = R(30) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 73;
        R(6) = 1;
        BL(0x808F2D2Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    }
    R(3) = 0x80430000u;
    R(6) = 0x80980000u;
    R(3) = gm_u32(R(3) - 23956);
    R(5) = R(30) + 424;
    R(6) = R(6) + 25024;
    R(4) = 41;
    R(7) = 0;
    R(8) = 0;
    BL(0x808F2D50u, hle_fn_80103310);
}

/* 0x808F2D70: (by use) */
static void to_1855c0(GM_CTX) {
    I2_FN(0x808F2D70u);
    R(3) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, gm_u8(R(3) - 23987));
    if ((CMPS(R(30), 7) == 0 && (R(3) = R(30), R(4) = 37, BL(0x808F2DA4u, hle_IsCourseClear__6dWmLibFii), CMPS(R(3), 0) == 0)) || CMPS(R(30), 7) != 0) {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x808F2DE0: the unit's static init */
static void to_sinit(GM_CTX) {
    I2_FN(0x808F2DE0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 12416;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 36);
    R(6) = R(6) + 24880;
    LFS(1, R(5) + 40);
    LFS(0, R(5) + 44);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 11888;
    R(5) = R(5) + 2920;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F2E44u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 2932, R(0));
}

/* 0x808F2E70: the unit's static destroy */
static void to_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 24880;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F2E90: daWmTower_c build (profile WM_TOWER, 627): new daWmTower_c */
static void tw_build(GM_CTX) {
    I2_FN(0x808F2E90u);
    R(3) = 432;
    BL(0x808F2EA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F2EB0u, hle_fn_2_185710);
    }
}

/* 0x808F2EC0: daWmTower_c::daWmTower_c() */
static void tw_ctor(GM_CTX) {
    I2_FN(0x808F2EC0u);
    NV_R(31, R(3));
    BL(0x808F2ED8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 25456;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808F2EF4u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 420;
    BL(0x808F2EFCu, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808F2F20: daWmTower_c::dtor (vtable 0x80986370 + 0x48) */
static void tw_dtor(GM_CTX) {
    I2_FN(0x808F2F20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 420;
        BL(0x808F2F50u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808F2F5Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F2F74u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F2F80u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F2F8Cu, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F2F9Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F2FC0: daWmTower_c::create (vtable 0x80986370 + 0x8) */
static void tw_create(GM_CTX) {
    I2_FN(0x808F2FC0u);
    NV_R(31, R(3));
    BL(0x808F2FD8u, hle_fn_2_185930);
    R(3) = R(31);
    BL(0x808F2FE0u, hle_fn_2_1859E0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 1;
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 12368);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
}

/* 0x808F3020: daWmTower_c::execute (vtable 0x80986370 + 0x20) */
static void tw_execute(GM_CTX) {
    I2_FN(0x808F3020u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808F3048u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F3064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808F3078u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808F3080u, hle_fn_2_1859E0);
    R(3) = 1;
}

/* 0x808F30A0: daWmTower_c::draw (vtable 0x80986370 + 0x2C) */
static void tw_draw(GM_CTX) {
    I2_FN(0x808F30A0u);
    { uint32_t ea_ = R(3) + 420; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F30BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F30D0: daWmTower_c::doDelete (vtable 0x80986370 + 0x14) */
static void tw_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808F30E0: (by use) */
static void tw_185930(GM_CTX) {
    I2_FN(0x808F30E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808F3114u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 25424;
    R(4) = R(31) + 25440;
    R(3) = R(3) + 4;
    BL(0x808F3134u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 25440;
    BL(0x808F3144u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 420;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F3164u, hle_fn_8016A3A0);
    R(3) = R(30) + 420;
    BL(0x808F316Cu, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808F3174u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808F3190: (by use) */
static void tw_1859e0(GM_CTX) {
    I2_FN(0x808F3190u);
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
    BL(0x808F31DCu, PSMTXTrans_801C0BD0);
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
    BL(0x808F3208u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808F3214u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808F3220u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808F322Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F3240: the unit's static init */
static void tw_sinit(GM_CTX) {
    I2_FN(0x808F3240u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 12368;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 4);
    R(6) = R(6) + 25376;
    LFS(1, R(5) + 8);
    LFS(0, R(5) + 12);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 13008;
    R(5) = R(5) + 2936;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F32A4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 2948, R(0));
}

/* 0x808F32D0: the unit's static destroy */
static void tw_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 25376;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F32F0: daWmTreasureShip_c build (profile WM_TREASURESHIP, 663): new daWmTreasureShip_c */
static void ts_build(GM_CTX) {
    I2_FN(0x808F32F0u);
    R(3) = 460;
    BL(0x808F3304u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F3310u, hle_fn_2_185B70);
    }
}

/* 0x808F3320: daWmTreasureShip_c::daWmTreasureShip_c() */
static void ts_ctor(GM_CTX) {
    I2_FN(0x808F3320u);
    NV_R(31, R(3));
    BL(0x808F3338u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 388;
    R(4) = R(4) + 25672;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808F334Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 416;
    BL(0x808F3354u, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808F3370: daWmTreasureShip_c::dtor (vtable 0x80986448 + 0x48) */
static void ts_dtor(GM_CTX) {
    I2_FN(0x808F3370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 416;
        BL(0x808F33A0u, hle_fn_8016A340);
        R(3) = R(30) + 388;
        R(4) = (uint32_t)-1;
        BL(0x808F33ACu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F33C0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F33CCu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F33D8u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F33E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F3410: daWmTreasureShip_c::create (vtable 0x80986448 + 0x8) */
static void ts_create(GM_CTX) {
    I2_FN(0x808F3410u);
    NV_R(31, R(3));
    BL(0x808F3428u, hle_fn_2_185D80);
    R(3) = R(31);
    BL(0x808F3430u, hle_fn_2_186260);
    R(3) = 1;
}

/* 0x808F3450: daWmTreasureShip_c::execute (vtable 0x80986448 + 0x20) */
static void ts_execute(GM_CTX) {
    I2_FN(0x808F3450u);
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(0, R(5) - 12352);
    NV_R(30, R(3));
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808F348Cu, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F34A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 416);
    R(3) = R(30) + 416;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F34BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F34C4u, hle_fn_2_185E30);
    R(3) = 1;
}

/* 0x808F34E0: daWmTreasureShip_c::draw (vtable 0x80986448 + 0x2C) */
static void ts_draw(GM_CTX) {
    I2_FN(0x808F34E0u);
    R(0) = gm_u8(R(3) + 428);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 416; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F3508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808F3520: daWmTreasureShip_c::doDelete (vtable 0x80986448 + 0x14) */
static void ts_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808F3530: (by use) */
static void ts_185d80(GM_CTX) {
    I2_FN(0x808F3530u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 388;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808F3564u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 25640;
    R(4) = R(31) + 25656;
    R(3) = R(3) + 4;
    BL(0x808F3584u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 25656;
    BL(0x808F3594u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 416;
    R(4) = sp + 8;
    R(5) = R(30) + 388;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F35B4u, hle_fn_8016A3A0);
    R(3) = R(30) + 416;
    BL(0x808F35BCu, hle_fn_800F2A20);
    R(3) = R(30) + 388;
    BL(0x808F35C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808F35E0: (by use) */
static void ts_185e30(GM_CTX) {
    I2_FN(0x808F35E0u);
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
    BL(0x808F362Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808F3658u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 416;
    R(4) = R(31) + 124;
    BL(0x808F3664u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 416;
    R(4) = R(31) + 220;
    BL(0x808F3670u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 416;
    R(4) = 0;
    BL(0x808F367Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F3690: daWmTreasureShip_c::processCutsceneCommand (vtable 0x80986448 + 0x60) */
static void ts_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F3690u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            R(6) = 0x80430000u;
            R(5) = 0x80430000u;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 33);
            NV_R(31, gm_u32(R(6) - 24180));
            NV_R(30, gm_u32(R(5) - 24708));
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(4), 34) != 0) {
                    if (CMPS(R(4), 4) == 0) {
                        R(0) = gm_u8(R(3) + 429);
                        if (CMPS(R(0), 0) != 0) {
                            BL(0x808F3788u, hle_fn_2_186170);
                        }
                    }
                } else {
                    BL(0x808F3774u, hle_fn_2_186050);
                }
            } else {
                R(4) = 1;
                R(0) = 16384;
                gm_set_u8(R(3) + 428, R(4));
                R(4) = 0;
                gm_set_u16(R(3) + 258, R(0));
                R(3) = 662;
                BL(0x808F370Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                R(5) = gm_u32(R(3) + 436);
                R(4) = R(31);
                gm_set_u32(R(28) + 452, R(5));
                R(3) = sp + 8;
                BL(0x808F3720u, hle_fn_80100200);
                LFS(2, sp + 8);
                R(4) = 0x80940000u;
                STFS(R(28) + 440, 2);
                R(3) = 0x80430000u;
                LFS(0, R(4) - 12348);
                R(0) = 0;
                LFS(1, sp + 12);
                STFS(R(28) + 444, 1);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                R(4) = gm_u32(R(28) + 452);
                LFS(1, sp + 16);
                STFS(R(28) + 448, 1);
                STFS(R(28) + 172, 2);
                STFS(R(28) + 180, 1);
                STFS(R(28) + 176, 0);
                gm_set_u32(R(30) + 892, R(4));
                R(3) = gm_u8(R(3) - 23986);
                gm_set_u32(R(30) + 888, R(3));
                gm_set_u8(R(28) + 429, R(0));
            }
        }
        if (CMPS(R(29), 34) != 0) {
            if (CMPS(R(29), 4) != 0) {
                R(0) = 1;
                gm_set_u8(R(28) + 313, R(0));
            } else {
                R(0) = gm_u8(R(28) + 429);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(28) + 313, R(0));
                } else {
                    R(3) = R(28);
                    BL(0x808F37C8u, hle_fn_2_186210);
                }
            }
        } else {
            R(3) = R(28);
            BL(0x808F37A4u, hle_fn_2_186060);
        }
    }
}

/* 0x808F3800: (by use) */
static void ts_186050(GM_CTX) {
    R(0) = 5;
    gm_set_u32(R(3) + 432, R(0));
}

/* 0x808F3810: (by use) */
static void ts_186060(GM_CTX) {
    I2_FN(0x808F3810u);
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12352));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 432);
    R(6) = gm_u32(R(4) - 23932);
    if (CMPS(R(0), 5) != 0) {
        if (CMPS(R(0), 6) != 0) {
            if (CMPS(R(0), 7) == 0) {
                R(0) = gm_u32(R(6) + 1524);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(3) + 313, R(0));
                }
            }
        } else {
            R(4) = gm_u32(R(3) + 456);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 456, R(0));
            }
            R(0) = gm_u32(R(3) + 456);
            if (CMPS(R(0), 0) == 0) {
                R(5) = 7;
                gm_set_u32(R(6) + 1540, R(5));
                R(4) = R(3) + 172;
                R(0) = 0;
                gm_set_u32(R(6) + 1524, R(4));
                gm_set_u32(R(6) + 1520, R(0));
                gm_set_u8(R(6) + 1572, R(0));
                gm_set_u32(R(6) + 1544, R(0));
                gm_set_u32(R(3) + 432, R(5));
            }
        }
    } else {
        LFS(1, R(3) + 444);
        R(3) = R(3) + 176;
        LFS(2, R(31) + 8);
        LFS(3, R(31) + 12);
        LFS(4, R(31) + 16);
        BL(0x808F3870u, hle_fn_8015F140);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        LFS(0, R(31) + 20);
        ctx->f[1].d = frsp(ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(3) = 60;
            R(0) = 6;
            gm_set_u32(R(30) + 456, R(3));
            gm_set_u32(R(30) + 432, R(0));
        }
    }
}

/* 0x808F3920: (by use) */
static void ts_186170(GM_CTX) {
    I2_FN(0x808F3920u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(4) - 24180));
    R(4) = 0;
    NV_R(31, gm_u32(R(3) - 24708));
    R(5) = gm_u32(R(29) + 452);
    R(3) = R(30);
    BL(0x808F395Cu, hle_fn_2_172AB0);
    gm_set_u32(R(29) + 436, R(3));
    R(5) = R(3);
    R(4) = R(30);
    R(3) = sp + 8;
    BL(0x808F3970u, hle_fn_80100200);
    LFS(0, sp + 8);
    R(3) = 0x80430000u;
    STFS(R(29) + 440, 0);
    R(0) = 0;
    R(4) = gm_u32(R(29) + 436);
    LFS(0, sp + 12);
    STFS(R(29) + 444, 0);
    LFS(0, sp + 16);
    STFS(R(29) + 448, 0);
    gm_set_u32(R(31) + 892, R(4));
    R(3) = gm_u8(R(3) - 23986);
    gm_set_u32(R(31) + 888, R(3));
    gm_set_u32(R(29) + 432, R(0));
}

/* 0x808F39C0: (by use) */
static void ts_186210(GM_CTX) {
    R(4) = gm_u32(R(3) + 436);
    R(0) = 1;
    LFS(2, R(3) + 440);
    LFS(1, R(3) + 444);
    LFS(0, R(3) + 448);
    gm_set_u32(R(3) + 452, R(4));
    STFS(R(3) + 172, 2);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 0);
    gm_set_u8(R(3) + 313, R(0));
}

/* 0x808F39F0: (by use) */
static void ts_186240(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = (uint32_t)-1;
    R(0) = rotl32(R(0), 16) & 0xFFu;
    if (CMPU(R(0), 0xFFu) != 0) {
        R(3) = R(0);
    }
}

/* 0x808F3A10: (by use) */
static void ts_186260(GM_CTX) {
    I2_FN(0x808F3A10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24180));
    BL(0x808F3A34u, hle_fn_2_186240);
    if (CMPS(R(3), -1) == 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 429, R(0));
        gm_set_u8(R(30) + 428, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 429, R(0));
        R(3) = R(30);
        gm_set_u8(R(30) + 428, R(0));
        BL(0x808F3A60u, hle_fn_2_186240);
        R(5) = R(3);
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x808F3A70u, hle_fn_80100200);
        LFS(0, sp + 8);
        R(4) = 0x80940000u;
        STFS(R(30) + 172, 0);
        R(3) = R(30);
        LFS(0, R(4) - 12328);
        LFS(1, sp + 12);
        STFS(R(30) + 176, 1);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(1, sp + 16);
        STFS(R(30) + 180, 1);
        STFS(R(30) + 176, 0);
        BL(0x808F3AA0u, hle_fn_2_186240);
        gm_set_u32(R(30) + 452, R(3));
    }
    R(3) = 0x80940000u;
    LFS(3, R(30) + 172);
    LFS(2, R(30) + 176);
    R(0) = 16384;
    LFS(1, R(30) + 180);
    LFS(0, R(3) - 12324);
    gm_set_u16(R(30) + 258, R(0));
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
}

/* 0x808F3AF0: the unit's static init */
static void ts_sinit(GM_CTX) {
    I2_FN(0x808F3AF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 12352;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 32);
    R(6) = R(6) + 25592;
    LFS(1, R(5) + 36);
    LFS(0, R(5) + 40);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 15232;
    R(5) = R(5) + 2952;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F3B54u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 2964, R(0));
}

/* 0x808F3B80: the unit's static destroy */
static void ts_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 25592;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F3BA0: daWmYoganPillar_c build (profile WM_YOGANPILLAR, 681): new daWmYoganPillar_c */
static void yp_build(GM_CTX) {
    I2_FN(0x808F3BA0u);
    R(3) = 1304;
    BL(0x808F3BB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F3BC0u, hle_fn_2_186420);
    }
}

/* 0x808F3BD0: daWmYoganPillar_c::daWmYoganPillar_c() */
static void yp_ctor(GM_CTX) {
    I2_FN(0x808F3BD0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    BL(0x808F3BECu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 25952;
    gm_set_u32(R(27) + 388, R(0));
    R(3) = R(27) + 396;
    gm_set_u32(R(27) + 96, R(4));
    BL(0x808F3C08u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(27) + 424, R(30));
    R(3) = R(27) + 428;
    BL(0x808F3C18u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, (R(27) + 492));
    R(3) = R(31);
    BL(0x808F3C24u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80950000u;
    R(4) = 0x80330000u;
    R(3) = R(3) + 5416;
    gm_set_u32(R(31) + 0, R(3));
    R(4) = R(4) - 27176;
    gm_set_u32(R(27) + 548, R(30));
    R(3) = R(27) + 564;
    gm_set_u32(R(27) + 552, R(4));
    gm_set_u32(R(27) + 556, R(30));
    gm_set_u32(R(27) + 560, R(30));
    BL(0x808F3C50u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    R(10) = 0x80980000u;
    R(9) = 0x80940000u;
    R(8) = 0x80980000u;
    R(7) = 0x80980000u;
    R(3) = R(3) - 27272;
    R(10) = R(10) + 26120;
    R(9) = R(9) - 6488;
    R(8) = R(8) + 26168;
    R(7) = R(7) + 26192;
    R(6) = 0x809A0000u;
    gm_set_u32(R(27) + 552, R(3));
    R(5) = R(27) + 616;
    R(4) = R(27) + 612;
    gm_set_u32(R(27) + 592, R(30));
    R(3) = R(27) + 632;
    R(6) = R(6) + 3000;
    gm_set_u32(R(27) + 608, R(10));
    gm_set_u32(R(27) + 612, R(9));
    gm_set_u32(R(27) + 616, R(8));
    gm_set_u32(R(27) + 620, R(7));
    gm_set_u32(R(27) + 624, R(27));
    gm_set_u32(R(27) + 628, R(30));
    BL(0x808F3CB0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = 0x80980000u;
    NV_R(29, (R(27) + 700));
    R(3) = R(3) + 26072;
    gm_set_u32(R(27) + 608, R(3));
    R(3) = R(29);
    BL(0x808F3CC8u, hle___ct__Q23EGG6EffectFv);
    NV_R(31, 0x80330000u);
    NV_R(28, (R(27) + 996));
    NV_R(31, (R(31) - 26280));
    gm_set_u32(R(29) + 0, R(31));
    R(3) = R(28);
    gm_set_u32(R(29) + 276, R(30));
    gm_set_u32(R(29) + 280, R(30));
    gm_set_u8(R(29) + 284, R(30));
    gm_set_u8(R(29) + 285, R(30));
    gm_set_u32(R(29) + 288, R(30));
    gm_set_u32(R(29) + 292, R(30));
    BL(0x808F3CF8u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(28) + 0, R(31));
    R(11) = sp + 32;
    R(3) = R(27);
    gm_set_u32(R(28) + 276, R(30));
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u8(R(28) + 284, R(30));
    gm_set_u8(R(28) + 285, R(30));
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(28) + 292, R(30));
}

/* 0x808F3D30: (by use) */
static void yp_186580(GM_CTX) {
    I2_FN(0x808F3D30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808F3D58u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808F3D70: (by use) */
static void yp_1865c0(GM_CTX) {
    I2_FN(0x808F3D70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808F3D98u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808F3DB0: (by use) */
static void yp_186600(GM_CTX) {
    I2_FN(0x808F3DB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808F3DE4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F3DF4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808F3E10: (by use) */
static void yp_186660(GM_CTX) {
    I2_FN(0x808F3E10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (!(CR_BIT(ctx, 2))) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                BL(0x808F3E48u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F3E58u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808F3E80: daWmYoganPillar_c::dtor (vtable 0x80986560 + 0x48) */
static void yp_dtor(GM_CTX) {
    I2_FN(0x808F3E80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 692);
        R(4) = 0x80980000u;
        R(4) = R(4) + 25952;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F3EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(29) + 696);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F3F00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3E4u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x808F3F1Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808F3F30u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x2BCu; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x808F3F4Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x808F3F60u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(0) = a_ + 0x260u; ctx->xer_ca = R(0) < a_; }
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 0;
                BL(0x808F3F7Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
        R(3) = R(29) + 552;
        R(4) = (uint32_t)-1;
        BL(0x808F3F88u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x1ECu; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808F3F98u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808F3FA4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808F3FB0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(29) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F3FC8u, hle_fn_8016A340);
            R(3) = R(29) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F3FD4u, hle_fn_8016A780);
            R(3) = R(29);
            R(4) = 0;
            BL(0x808F3FE0u, hle_fn_800F2770);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808F3FF0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x808F4010: daWmYoganPillar_c::create (vtable 0x80986560 + 0x8) */
static void yp_create(GM_CTX) {
    I2_FN(0x808F4010u);
    NV_R(31, R(3));
    NV_R(29, 0x80940000u);
    NV_R(29, (R(29) - 12304));
    BL(0x808F4038u, hle_fn_2_186BD0);
    LFS(3, R(31) + 172);
    R(3) = R(31);
    LFS(2, R(31) + 176);
    LFS(1, R(31) + 180);
    LFS(0, R(29) + 120);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808F4060u, hle_fn_2_186AE0);
    R(3) = gm_u32(R(31) + 4);
    NV_R(30, 0);
    LFS(1, R(31) + 172);
    R(0) = R(29) + 0;
    R(3) = rotl32(R(3), 2) & 0x3FCu;
    LFS(0, R(31) + 180);
    R(4) = R(0) + R(3);
    STFS(R(31) + 596, 1);
    LFS(2, R(4) + 36);
    R(3) = 28;
    LFS(1, R(4) + 108);
    STFS(R(31) + 604, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[1].d);
    gm_set_u8(R(31) + 1301, R(30));
    STFS(R(31) + 176, 0);
    STFS(R(31) + 600, 0);
    BL(0x808F40A4u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(30));
        gm_set_u32(R(3) + 8, R(30));
        gm_set_u8(R(3) + 12, R(30));
        gm_set_u8(R(3) + 13, R(30));
        gm_set_u8(R(3) + 14, R(30));
        gm_set_u32(R(3) + 24, R(30));
    }
    R(4) = gm_u32(R(31) + 4);
    R(0) = R(29) + 0;
    gm_set_u32(R(31) + 692, R(3));
    R(4) = rotl32(R(4), 2) & 0x3FCu;
    R(5) = R(0) + R(4);
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    gm_set_u32(R(3) + 24, R(5));
    R(4) = R(4) - 1;
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    R(3) = 64;
    BL(0x808F4104u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80980000u;
        LFS(0, R(29) + 124);
        R(4) = R(4) + 8388;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(4) = gm_u32(R(31) + 4);
    R(5) = R(29) + 0;
    gm_set_u32(R(31) + 696, R(3));
    R(0) = 0;
    R(4) = rotl32(R(4), 3) & 0x7F8u;
    R(4) = R(5) + R(4);
    R(4) = R(4) + 12;
    gm_set_u32(R(3) + 60, R(4));
    R(3) = 1;
    gm_set_u32(R(31) + 1296, R(0));
    gm_set_u8(R(31) + 1292, R(0));
    gm_set_u8(R(31) + 1300, R(0));
}

/* 0x808F4180: daWmYoganPillar_c::execute (vtable 0x80986560 + 0x20) */
static void yp_execute(GM_CTX) {
    I2_FN(0x808F4180u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 692);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F41ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F41B4u, hle_fn_2_187210);
    R(3) = R(30);
    BL(0x808F41BCu, hle_fn_2_187280);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(0, R(30) + 600);
    R(3) = R(3) - 12304;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(3) = R(3) + R(0);
    NV_R(31, gm_u32(R(4) - 24148));
    LFS(1, R(3) + 72);
    R(3) = R(30) + 608;
    STFS(R(30) + 220, 1);
    STFS(R(30) + 228, 1);
    STFS(R(30) + 176, 0);
    R(12) = gm_u32(R(30) + 608);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F4200u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808F4208u, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808F4218u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F4234u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 552);
    R(3) = R(30) + 552;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F4248u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F425Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F4264u, hle_fn_2_186AE0);
    R(3) = 1;
}

/* 0x808F4280: (by use) */
static void yp_186ad0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4290: (by use) */
static void yp_186ae0(GM_CTX) {
    I2_FN(0x808F4290u);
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
    BL(0x808F42DCu, PSMTXTrans_801C0BD0);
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
    BL(0x808F4308u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808F4314u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808F4320u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808F4340: daWmYoganPillar_c::finalUpdate (vtable 0x80986560 + 0x5C) */
static void yp_finalUpdate(GM_CTX) {
}

/* 0x808F4350: daWmYoganPillar_c::draw (vtable 0x80986560 + 0x2C) */
static void yp_draw(GM_CTX) {
    I2_FN(0x808F4350u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F436Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F4380: (by use) */
static void yp_186bd0(GM_CTX) {
    I2_FN(0x808F4380u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808F43B8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80980000u);
    R(5) = R(5) + 25848;
    R(4) = R(30) + 25864;
    R(3) = R(3) + 4;
    BL(0x808F43D8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 424, R(3));
    R(3) = R(29) + 424;
    R(4) = R(30) + 25864;
    BL(0x808F43E8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 428;
    R(4) = sp + 16;
    R(5) = R(29) + 396;
    R(6) = 39;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F440Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 424;
    R(4) = R(30) + 25864;
    BL(0x808F4418u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 548, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 396;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 552;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x808F4440u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 548);
    R(3) = R(29) + 552;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 428;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x808F4460u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 428;
    LFS(1, R(4) - 12176);
    R(4) = R(29) + 552;
    BL(0x808F4474u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 428;
    BL(0x808F447Cu, hle_fn_800F2A20);
    R(3) = R(29) + 396;
    BL(0x808F4484u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808F44A0: (by use) */
static void yp_186cf0(GM_CTX) {
    I2_FN(0x808F44A0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 692);
    BL(0x808F44C0u, hle_fn_80102E00);
    R(3) = gm_u32(R(30) + 696);
    R(4) = 0;
    R(5) = (uint32_t)-1;
    BL(0x808F44D0u, hle_fn_801038F0);
    R(0) = gm_u32(R(30) + 4);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12304));
    R(3) = gm_u32(R(30) + 696);
    R(0) = rotl32(R(0), 3) & 0x7F8u;
    R(4) = R(31) + R(0);
    LFS(1, R(4) + 12);
    BL(0x808F44F0u, hle_fn_80103A10);
    R(0) = gm_u32(R(30) + 4);
    R(3) = gm_u32(R(30) + 696);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(31) + R(0);
    LFS(1, R(4) + 48);
    BL(0x808F4508u, hle_fn_80103A20);
    R(0) = 1;
    gm_set_u32(R(30) + 1296, R(0));
}

/* 0x808F4530: (by use) */
static void yp_186d80(GM_CTX) {
    I2_FN(0x808F4530u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12304));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1301);
    gm_set_u32(sp + 24, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(sp + 32, R(4));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 4);
        NV_R(29, (R(31) + 0));
        LFS(1, R(3) + 600);
        NV_R(28, rotl32(R(0), 2) & 0x3FCu);
        R(4) = R(29) + R(28);
        LFS(0, R(4) + 36);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = gm_u32(R(3) + 692);
            BL(0x808F45A0u, hle_fn_80102E00);
            R(3) = R(29) + R(28);
            LFS(0, R(30) + 600);
            LFS(2, R(3) + 108);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d / ctx->f[1].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            STFS(R(30) + 600, 0);
        } else {
            STFS(R(3) + 600, 0);
        }
    }
    R(3) = gm_u32(R(30) + 696);
    BL(0x808F45C8u, hle_fn_801037C0);
    LFS(0, R(30) + 228);
    R(3) = R(30) + 428;
    LFS(1, R(30) + 224);
    R(4) = sp + 8;
    LFS(2, R(30) + 220);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(5) = gm_u32(R(30) + 696);
    LFS(0, R(5) + 12);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 12, 0);
    BL(0x808F45FCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = gm_u32(R(30) + 696);
    R(0) = gm_u8(R(3) + 20);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(30) + 1296);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 1296, R(0));
    }
    R(0) = gm_u8(R(30) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 1292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(30) + 696);
            R(0) = 0;
            LFS(2, R(31) + 132);
            LFS(1, R(3) + 56);
            LFS(0, R(3) + 52);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(30) + 4);
                NV_R(29, (R(31) + 0));
                R(0) = rotl32(R(0), 3) & 0x7F8u;
                R(4) = R(29) + R(0);
                LFS(1, R(4) + 12);
                BL(0x808F4680u, hle_fn_80103A10);
                R(0) = gm_u32(R(30) + 4);
                R(3) = 0;
                gm_set_u8(R(30) + 1300, R(3));
                R(0) = rotl32(R(0), 2) & 0x3FCu;
                R(3) = gm_u32(R(30) + 696);
                R(4) = R(29) + R(0);
                LFS(1, R(4) + 60);
                BL(0x808F46A0u, hle_fn_80103A20);
            }
        } else {
            R(3) = gm_u32(R(30) + 696);
            R(0) = 0;
            LFS(2, R(31) + 136);
            LFS(1, R(3) + 56);
            LFS(0, R(3) + 52);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(30) + 4);
                NV_R(29, (R(31) + 0));
                R(0) = rotl32(R(0), 3) & 0x7F8u;
                R(4) = R(29) + R(0);
                LFS(1, R(4) + 12);
                BL(0x808F46F4u, hle_fn_80103A10);
                R(0) = gm_u32(R(30) + 4);
                R(3) = 0;
                gm_set_u8(R(30) + 1300, R(3));
                R(0) = rotl32(R(0), 2) & 0x3FCu;
                R(3) = gm_u32(R(30) + 696);
                R(4) = R(29) + R(0);
                LFS(1, R(4) + 48);
                BL(0x808F4714u, hle_fn_80103A20);
            }
        }
    }
    R(0) = gm_u8(R(30) + 1300);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(30) + 1292);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(30) + 4);
            R(4) = R(31) + 0;
            R(0) = gm_u32(R(30) + 1296);
            R(3) = rotl32(R(5), 2) & 0x3FCu;
            { uint32_t ea_ = R(31) + 144; ctx->f[2].u = ld64(base, ea_); }
            R(3) = R(4) + R(3);
            R(0) = R(0) ^ 0x80000000u;
            R(3) = gm_u32(R(3) + 84);
            R(4) = R(5) & 0xFFu;
            gm_set_u32(sp + 36, R(0));
            R(0) = R(3) ^ 0x80000000u;
            LFS(3, R(31) + 132);
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
            { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 2))) {
                R(3) = gm_u32(R(30) + 696);
                R(0) = 0;
                LFS(1, R(3) + 56);
                LFS(0, R(3) + 52);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d), CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                    R(0) = 1;
                }
                if (CMPS(R(0), 0) != 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    NV_R(29, (R(31) + 0));
                    R(5) = R(29) + R(0);
                    LFS(1, R(31) + 140);
                    LFS(2, R(5) + 60);
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, R(5) + 48);
                    R(4) = R(29) + R(0);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
                    LFS(0, R(4) + 12);
                    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d * ctx->f[1].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
                    BL(0x808F47E0u, hle_fn_80103A10);
                    R(0) = gm_u32(R(30) + 4);
                    R(6) = 0;
                    R(5) = 1;
                    gm_set_u32(R(30) + 1296, R(6));
                    R(0) = rotl32(R(0), 2) & 0x3FCu;
                    R(3) = gm_u32(R(30) + 696);
                    R(4) = R(29) + R(0);
                    gm_set_u8(R(30) + 1292, R(6));
                    LFS(0, R(4) + 48);
                    gm_set_u8(R(30) + 1300, R(5));
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
                    BL(0x808F4810u, hle_fn_80103A20);
                }
            }
        } else {
            R(5) = gm_u32(R(30) + 4);
            R(4) = R(31) + 0;
            R(0) = gm_u32(R(30) + 1296);
            R(3) = rotl32(R(5), 2) & 0x3FCu;
            { uint32_t ea_ = R(31) + 144; ctx->f[2].u = ld64(base, ea_); }
            R(3) = R(4) + R(3);
            R(0) = R(0) ^ 0x80000000u;
            R(3) = gm_u32(R(3) + 96);
            R(4) = R(5) & 0xFFu;
            gm_set_u32(sp + 36, R(0));
            R(0) = R(3) ^ 0x80000000u;
            LFS(3, R(31) + 136);
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 32; ctx->f[0].u = ld64(base, ea_); }
            { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 2))) {
                R(3) = gm_u32(R(30) + 696);
                R(0) = 0;
                LFS(1, R(3) + 56);
                LFS(0, R(3) + 52);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d), CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                    R(0) = 1;
                }
                if (CMPS(R(0), 0) != 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    NV_R(29, (R(31) + 0));
                    R(5) = R(29) + R(0);
                    LFS(1, R(31) + 140);
                    LFS(2, R(5) + 60);
                    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                    LFS(0, R(5) + 48);
                    R(4) = R(29) + R(0);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
                    LFS(0, R(4) + 12);
                    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d * ctx->f[1].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
                    BL(0x808F48C8u, hle_fn_80103A10);
                    R(0) = gm_u32(R(30) + 4);
                    R(5) = 1;
                    R(3) = 0;
                    gm_set_u32(R(30) + 1296, R(3));
                    R(0) = rotl32(R(0), 2) & 0x3FCu;
                    R(3) = gm_u32(R(30) + 696);
                    R(4) = R(29) + R(0);
                    gm_set_u8(R(30) + 1292, R(5));
                    LFS(0, R(4) + 48);
                    gm_set_u8(R(30) + 1300, R(5));
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
                    BL(0x808F48F8u, hle_fn_80103A20);
                }
            }
        }
    }
}

/* 0x808F4920: (by use) */
static void yp_187170(GM_CTX) {
}

/* 0x808F4930: (by use) */
static void yp_187180(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(4) = 0x80940000u;
    R(4) = R(4) - 12304;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(5) = R(4) + R(0);
    R(4) = R(3) + 220;
    LFS(0, R(5) + 48);
    STFS(R(3) + 224, 0);
    R(3) = R(3) + 428;
    hle_setScale__Q23m3d5mdl_cFP7Point3d(ctx, base);
}

/* 0x808F4960: (by use) */
static void yp_1871b0(GM_CTX) {
    R(4) = gm_u32(R(3) + 692);
    R(0) = gm_u8(R(4) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80940000u;
        R(0) = 1;
        LFS(0, R(4) - 12180);
        R(4) = 0x809A0000u;
        gm_set_u8(R(3) + 1301, R(0));
        R(4) = R(4) + 3064;
        STFS(R(3) + 224, 0);
        { uint32_t ea_ = R(3) + 608; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
}

/* 0x808F499C: (by use) */
static void yp_1871ec(GM_CTX) {
}

/* 0x808F49A0: (by use) */
static void yp_1871f0(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F49B0: (by use) */
static void yp_187200(GM_CTX) {
}

/* 0x808F49C0: (by use) */
static void yp_187210(GM_CTX) {
    I2_FN(0x808F49C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(5) = R(5) + 25880;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31) + 428;
    BL(0x808F49E8u, hle_fn_800FC4F0);
    R(12) = gm_u32(R(31) + 700);
    R(4) = 0x80980000u;
    R(3) = R(31) + 700;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) + 25896;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808F4A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808F4A30: (by use) */
static void yp_187280(GM_CTX) {
    I2_FN(0x808F4A30u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(5) = R(5) + 25912;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31) + 428;
    BL(0x808F4A58u, hle_fn_800FC4F0);
    R(12) = gm_u32(R(31) + 996);
    R(4) = 0x80980000u;
    R(3) = R(31) + 996;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) + 25928;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808F4A84u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808F4AA0: daWmYoganPillar_c::processCutsceneCommand (vtable 0x80986560 + 0x60) */
static void yp_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F4AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && (BL(0x808F4AC0u, hle_fn_800F60E0), CMPS(R(3), 0) == 0)) {
        R(0) = 1;
        gm_set_u8(R(31) + 313, R(0));
    }
}

/* 0x808F4AF0: (by use) */
static void yp_187340(GM_CTX) {
    I2_FN(0x808F4AF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F4B20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x808F4B50: (by use) */
static void yp_1873a0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x808F4B60: (by use) */
static void yp_1873b0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4B80: (by use) */
static void yp_1873d0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4BA0: (by use) */
static void yp_1873f0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4BC0: (by use) */
static void yp_187410(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4BD0: (by use) */
static void yp_187420(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4BE0: (by use) */
static void yp_187430(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4BF0: (by use) */
static void yp_187440(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4C00: (by use) */
static void yp_187450(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4C10: (by use) */
static void yp_187460(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4C20: (by use) */
static void yp_187470(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808F4CC0: the unit's static init */
static void yp_sinit(GM_CTX) {
    I2_FN(0x808F4CC0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80980000u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 12304;
    R(3) = 0x80430000u;
    NV_R(29, (R(29) + 25784));
    LFS(2, R(4) + 152);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 156);
    LFS(0, R(4) + 160);
    NV_R(28, 0x809A0000u);
    R(0) = gm_u32(R(3) - 12436);
    NV_R(28, (R(28) + 2968));
    R(4) = 0x808F0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 20192;
    R(5) = R(28) + 0;
    STFS(sp + 80, 2);
    R(3) = 0;
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F4D34u, __register_global_object_8076D820);
    R(7) = R(29) + 720;
    R(6) = R(29) + 732;
    R(5) = R(29) + 744;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(3) - 12412));
    R(4) = R(29) + 792;
    NV_R(27, gm_u32(R(29) + 720));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 732);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 744);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x808F4DA0u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80980000u);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, (R(30) + 26656));
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x808F0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 20224;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808F4E08u, __register_global_object_8076D820);
    R(3) = R(29) + 756;
    R(6) = R(29) + 768;
    R(5) = R(29) + 780;
    NV_R(27, gm_u32(R(29) + 756));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 768);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 780);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x808F4E68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 20224;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 80;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808F4EC4u, __register_global_object_8076D820);
    R(11) = sp + 128;
}

/* 0x808F4EE0: the unit's static destroy */
static void yp_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 25800;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F4FF0: daWmBossBase_c build (profile WM_BOSS_BASE, 645): new daWmBossBase_c */
static void bo_build(GM_CTX) {
    I2_FN(0x808F4FF0u);
    R(3) = 1088;
    BL(0x808F5004u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F5010u, hle_fn_2_187870);
    }
}

/* 0x808F5020: daWmBossBase_c::daWmBossBase_c() */
static void bo_ctor(GM_CTX) {
    I2_FN(0x808F5020u);
    NV_R(30, R(3));
    BL(0x808F503Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(30) + 388;
    R(4) = R(4) + 27012;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808F5050u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 416, R(31));
    R(3) = R(30) + 420;
    BL(0x808F5060u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 484;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 6;
    BL(0x808F5080u, __construct_array_802DC9A0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 928, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 924, R(3));
    R(3) = R(30) + 936;
    gm_set_u32(R(30) + 932, R(31));
    BL(0x808F509Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80940000u;
    R(4) = 0x80970000u;
    LFS(0, R(3) - 12136);
    R(5) = R(30) + 1016;
    R(3) = R(30) + 1028;
    R(4) = R(4) - 14896;
    cr_cmp_u(ctx, 0, R(5), R(3));
    gm_set_u32(R(30) + 1004, R(31));
    gm_set_u32(R(30) + 924, R(4));
    STFS(R(30) + 1008, 0);
    STFS(R(30) + 1012, 0);
    if (CR_BIT(ctx, 0) && (R(3) = R(3) + 11, R(0) = 12, R(3) = R(3) - R(5), R(3) = divwu(R(3), R(0)), ctx->ctr = R(3), CR_BIT(ctx, 0))) {
        for (;;) {
            gm_set_u32(R(5) + 0, R(31));
            STFS(R(5) + 4, 0);
            STFS(R(5) + 8, 0);
            R(5) = R(5) + 12;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    R(4) = 0x80980000u;
    gm_set_u32(R(30) + 1032, R(30));
    R(4) = R(4) + 27192;
    R(3) = R(30);
    gm_set_u32(R(30) + 1028, R(4));
}

/* 0x808F5130: (by use) */
static void bo_187980(GM_CTX) {
    I2_FN(0x808F5130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x808F5158u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x808F5170: daWmBossBase_c::dtor (vtable 0x80986984 + 0x48) */
static void bo_dtor(GM_CTX) {
    I2_FN(0x808F5170u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 1064);
        R(4) = 0x80980000u;
        R(4) = R(4) + 27012;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F51C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x39Cu; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808F51D8u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 484;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 6;
        BL(0x808F51F0u, __destroy_arr_802DCA98);
        R(3) = R(30) + 420;
        R(4) = (uint32_t)-1;
        BL(0x808F51FCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 388;
        R(4) = (uint32_t)-1;
        BL(0x808F5208u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808F521Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808F5228u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808F5234u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F5244u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F5260: daWmBossBase_c::create (vtable 0x80986984 + 0x8) */
static void bo_create(GM_CTX) {
    I2_FN(0x808F5260u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 148);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5290u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F5298u, hle_fn_2_187F70);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 120);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F52ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F52B4u, hle_fn_2_1881C0);
    LFS(2, R(30) + 172);
    R(3) = R(30);
    LFS(1, R(30) + 176);
    LFS(0, R(30) + 180);
    STFS(R(30) + 296, 2);
    STFS(R(30) + 300, 1);
    STFS(R(30) + 304, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 172);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F52E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    STFS(R(30) + 308, 1);
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 144);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F52F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 4);
    R(3) = gm_u32(R(30) + 1056);
    R(0) = R(0) & 0xFFu;
    LFS(0, R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(30) + 220, 0);
    STFS(R(30) + 224, 0);
    STFS(R(30) + 228, 0);
    if (!CR_BIT(ctx, 2) && CMPS(R(0), 3) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x808F53C0u, hle_fn_2_1889C0);
            LFS(0, sp + 8);
            STFS(R(30) + 172, 0);
            LFS(0, R(31) + 4);
            LFS(1, sp + 12);
            STFS(R(30) + 176, 1);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
            LFS(0, R(31) + 8);
            LFS(2, sp + 16);
            STFS(R(30) + 180, 2);
            STFS(R(30) + 176, 1);
            STFS(R(30) + 220, 0);
            STFS(R(30) + 224, 0);
            STFS(R(30) + 228, 0);
        } else {
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(31) + 8);
                STFS(R(30) + 220, 0);
                STFS(R(30) + 224, 0);
                STFS(R(30) + 228, 0);
            }
        }
    } else {
        R(4) = R(30);
        R(3) = sp + 32;
        BL(0x808F5330u, hle_fn_2_1889C0);
        LFS(0, sp + 32);
        R(3) = R(30);
        STFS(R(30) + 172, 0);
        LFS(0, sp + 36);
        STFS(R(30) + 176, 0);
        LFS(0, sp + 40);
        STFS(R(30) + 180, 0);
        R(12) = gm_u32(R(30) + 96);
        R(12) = gm_u32(R(12) + 136);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F535Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, R(30) + 176);
        R(3) = 0x80430000u;
        LFS(3, R(30) + 180);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[0].d + ctx->f[1].d);
        LFS(0, R(30) + 172);
        STFS(R(30) + 176, 5);
        R(3) = gm_u32(R(3) - 24160);
        LFS(4, R(3) + 180);
        LFS(2, R(3) + 176);
        LFS(1, R(3) + 172);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[5].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 28, 3);
        STFS(sp + 20, 0);
        STFS(sp + 24, 2);
        STFS(R(30) + 988, 0);
        STFS(R(30) + 992, 2);
        STFS(R(30) + 996, 3);
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 168);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808F542Cu, hle_fn_2_1882C0);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + 0);
    R(0) = 6;
    STFS(R(30) + 964, 0);
    R(3) = 28;
    STFS(R(30) + 1076, 0);
    gm_set_u32(R(30) + 1000, R(0));
    BL(0x808F545Cu, __nw__FUl_802B9210);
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
    R(4) = gm_u32(R(30) + 1056);
    gm_set_u32(R(30) + 1064, R(3));
    R(5) = R(4) + 38;
    gm_set_u32(R(3) + 24, R(5));
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 38);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u32(R(3) + 8, R(0));
    R(3) = 1;
}

/* 0x808F54D0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x94) */
static void bo_vf94(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1080, R(0));
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F54E0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x78) */
static void bo_vf78(GM_CTX) {
}

/* 0x808F54F0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0xAC) */
static void bo_vfAC(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, R(3) - 12132);
}

/* 0x808F5500: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x90) */
static void bo_vf90(GM_CTX) {
}

/* 0x808F5510: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x88) */
static void bo_vf88(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, R(3) - 12136);
}

/* 0x808F5520: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0xA8) */
static void bo_vfA8(GM_CTX) {
}

/* 0x808F5530: daWmBossBase_c::execute (vtable 0x80986984 + 0x20) */
static void bo_execute(GM_CTX) {
    I2_FN(0x808F5530u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1064);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F555Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 1064);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(30) + 524);
        BL(0x808F5574u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(30) + 484;
        BL(0x808F557Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 176);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F5590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x808F5598u, hle_fn_2_18A150);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 820);
        R(4) = 0x80940000u;
        R(4) = R(4) - 12124;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808F55BCu, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 0) >= 0 && CMPS(R(0), 4) <= 0) {
        R(3) = R(31);
        BL(0x808F55E4u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F5600u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 420);
    R(3) = R(30) + 420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 116);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5628u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F5650: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0xB0) */
static void bo_vfB0(GM_CTX) {
}

/* 0x808F5660: daWmBossBase_c::draw (vtable 0x80986984 + 0x2C) */
static void bo_draw(GM_CTX) {
    I2_FN(0x808F5660u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 420);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 420;
    { ctx->lr = 0x808F5688u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 112);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F569Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808F56A8u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808F56C0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x70) */
static void bo_vf70(GM_CTX) {
    R(3) = 1;
}

/* 0x808F56D0: daWmBossBase_c::doDelete (vtable 0x80986984 + 0x14) */
static void bo_doDelete(GM_CTX) {
    I2_FN(0x808F56D0u);
    NV_R(31, R(3));
    BL(0x808F56E8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 408);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 420);
        R(3) = R(31) + 420;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F5708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808F5720: (by use) */
static void bo_187f70(GM_CTX) {
    I2_FN(0x808F5720u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, R(3));
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 388;
    BL(0x808F5754u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80980000u;
    NV_R(25, gm_u32(R(31) + 1084));
    R(3) = R(3) + 26776;
    BL(0x808F5764u, strlen_802DC69C);
    NV_R(29, R(3));
    R(3) = R(25);
    BL(0x808F5770u, strlen_802DC69C);
    R(4) = R(3) + R(29);
    R(5) = 0x80980000u;
    R(6) = R(25);
    R(3) = sp + 32;
    R(4) = R(4) + 1;
    R(5) = R(5) + 26788;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808F5790u, snprintf_802E16E8);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + 1084);
    R(3) = gm_u32(R(3) - 24520);
    R(5) = sp + 32;
    R(3) = R(3) + 4;
    BL(0x808F57A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 416, R(3));
    R(3) = R(31) + 416;
    R(4) = gm_u32(R(31) + 1084);
    BL(0x808F57B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 420;
    R(4) = sp + 8;
    R(5) = R(31) + 388;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F57DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(26, 0x80940000u);
    NV_R(25, R(31));
    NV_R(27, (R(31) + 484));
    NV_R(24, 0);
    NV_R(26, (R(26) - 12088));
    NV_R(28, 0);
    NV_R(30, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(31) + 1080);
        R(3) = R(31) + 416;
        R(4) = gm_u32(R(4) + R(28));
        BL(0x808F5808u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(sp + 24, R(3));
            R(3) = R(27);
            R(4) = sp + 28;
            R(5) = sp + 24;
            gm_set_u32(sp + 28, R(29));
            R(6) = R(31) + 388;
            R(7) = 0;
            BL(0x808F5830u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            R(0) = gm_u32(R(26) + 0);
            R(3) = R(27);
            gm_set_u8(R(25) + 536, R(0));
            LFS(1, R(30) - 12064);
            BL(0x808F5844u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        NV_R(24, (R(24) + 1));
        NV_R(27, (R(27) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(24), 5);
        NV_R(26, (R(26) + 4));
        NV_R(25, (R(25) + 56));
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = gm_u32(R(31) + 1080);
    R(3) = R(31) + 416;
    R(4) = gm_u32(R(4) + 0);
    BL(0x808F5870u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(sp + 16, R(3));
        R(3) = R(31) + 764;
        R(4) = sp + 20;
        R(5) = sp + 16;
        gm_set_u32(sp + 20, R(29));
        R(6) = R(31) + 388;
        R(7) = 0;
        BL(0x808F5898u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(4) = 0x80940000u;
        R(0) = 1;
        gm_set_u8(R(31) + 816, R(0));
        R(3) = R(31) + 764;
        LFS(1, R(4) - 12064);
        BL(0x808F58B0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    gm_set_u32(sp + 12, R(29));
    R(3) = R(31) + 924;
    R(4) = sp + 12;
    R(6) = R(31) + 388;
    R(5) = 8;
    R(7) = 0;
    BL(0x808F58CCu, hle_fn_80165520);
    NV_R(30, 0x80940000u);
    R(3) = R(31);
    LFS(1, R(30) - 12064);
    R(4) = 3;
    BL(0x808F58E0u, hle_fn_2_189A60);
    LFS(1, R(30) - 12064);
    R(3) = R(31);
    R(4) = 0;
    BL(0x808F58F0u, hle_fn_2_189A60);
    R(3) = R(31);
    BL(0x808F58F8u, hle_fn_2_189B40);
    R(3) = R(31) + 420;
    R(4) = R(31) + 1028;
    BL(0x808F5904u, hle_fn_8016A000);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 420);
    R(3) = R(31) + 420;
    R(4) = R(31) + 924;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 420;
    BL(0x808F5938u, hle_fn_800F2A40);
    R(3) = R(31) + 388;
    BL(0x808F5940u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 320;
}

/* 0x808F5960: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x7C) */
static void bo_vf7C(GM_CTX) {
}

/* 0x808F5970: (by use) */
static void bo_1881c0(GM_CTX) {
    R(4) = 0x80980000u;
    R(5) = 0x80980000u;
    R(4) = R(4) + 26804;
    R(7) = 1;
    R(6) = R(4);
    R(5) = R(5) + 26824;
    hle_fn_800F6710(ctx, base);
}

/* 0x808F5990: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x74) */
static void bo_vf74(GM_CTX) {
    I2_FN(0x808F5990u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x808F59D8u, hle_fn_2_189B40);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x808F59ECu, PSMTXTrans_801C0BD0);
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
    BL(0x808F5A18u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808F5A24u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808F5A30u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808F5A3Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(4) = gm_u32(R(31) + 1056);
    R(3) = R(31);
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 8);
    BL(0x808F5A50u, hle_fn_800F6910);
}

/* 0x808F5A70: (by use) */
static void bo_1882c0(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 820, R(4));
    gm_set_u8(R(3) + 1052, R(0));
}

/* 0x808F5A90: (by use) a state (the member pointer at 0x8093D0A4) */
static void bo_state0(GM_CTX) {
    I2_FN(0x808F5A90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80370000u;
    NV_R(31, R(3));
    R(6) = gm_u32(R(4) - 24160);
    R(4) = R(5) + 32236;
    LFS(1, R(3) + 180);
    LFS(3, R(6) + 180);
    LFS(2, R(6) + 176);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[1].d);
    LFS(0, R(3) + 176);
    LFS(1, R(6) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(0, R(3) + 172);
    STFS(R(3) + 984, 3);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 980, 2);
    STFS(R(3) + 976, 1);
    LFS(0, R(5) + 32236);
    STFS(R(3) + 988, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 992, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 996, 0);
    R(3) = R(3) + 976;
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    BL(0x808F5B10u, PSVECMag_801C14C0);
    R(3) = 0x80940000u;
    LFS(0, R(3) - 12064);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 12132);
        STFS(R(31) + 996, 0);
    }
    R(3) = R(31);
    R(4) = R(31) + 988;
    BL(0x808F5B38u, hle_fn_800F6410);
    R(3) = R(31);
    BL(0x808F5B40u, hle_fn_2_1883B0);
}

/* 0x808F5B60: (by use) */
static void bo_1883b0(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 820, R(0));
}

/* 0x808F5B70: (by use) a state (the member pointer at 0x8093D0B0) */
static void bo_state1(GM_CTX) {
    I2_FN(0x808F5B70u);
    NV_R(31, R(3));
    BL(0x808F5B88u, hle_fn_2_18A150);
    if (CMPS(R(3), 0) != 0 && (R(3) = gm_u32(R(31) + 1064), R(0) = gm_u8(R(3) + 13), CMPS(R(0), 0) != 0)) {
        R(3) = R(31);
        BL(0x808F5BA8u, hle_fn_2_188410);
    }
}

/* 0x808F5BC0: (by use) */
static void bo_188410(GM_CTX) {
    I2_FN(0x808F5BC0u);
    R(0) = 2;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 820, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(31) + 1048, R(0));
    gm_set_u32(R(31) + 828, R(0));
    gm_set_u8(R(31) + 1052, R(0));
}

/* 0x808F5C10: (by use) a state (the member pointer at 0x8093D0BC) */
static void bo_state2(GM_CTX) {
    I2_FN(0x808F5C10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F5C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808F5C44u, hle_fn_2_1883B0);
        R(0) = 1;
        gm_set_u8(R(31) + 1052, R(0));
    }
}

/* 0x808F5C60: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0xA0) */
static void bo_vfA0(GM_CTX) {
    I2_FN(0x808F5C60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 292);
    if (CMPS(R(0), 0) == 0) {
        BL(0x808F5C84u, hle_fn_2_1883B0);
    } else {
        LFS(0, R(3) + 180);
        R(5) = 0x80940000u;
        LFS(1, R(3) + 176);
        R(4) = sp + 8;
        LFS(2, R(3) + 172);
        R(6) = 0;
        STFS(sp + 8, 2);
        LFS(2, R(5) - 12064);
        STFS(sp + 12, 1);
        ctx->f[3].u = ctx->f[2].u;
        STFS(sp + 16, 0);
        R(5) = gm_u32(R(3) + 1056);
        LFS(0, R(5) + 24);
        LFS(1, R(5) + 28);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[0].u); }
        R(5) = gm_u32(sp + 28);
        BL(0x808F5CD0u, hle_fn_2_188A30);
        R(3) = R(31);
        BL(0x808F5CD8u, hle_fn_2_188B90);
    }
}

/* 0x808F5CF0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0xA4) */
static void bo_vfA4(GM_CTX) {
    I2_FN(0x808F5CF0u);
    NV_R(31, R(3));
    BL(0x808F5D08u, hle_fn_2_188B90);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 1048);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 1048, R(0));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + 96);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F5D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(31) + 1052, R(0));
        } else {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x808F5D70: daWmBossBase_c::processCutsceneCommand (vtable 0x80986984 + 0x60) */
static void bo_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F5D70u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 12136));
    NV_R(29, R(4));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 42) != 0) {
                if (CMPS(R(4), 45) != 0) {
                    if (CMPS(R(4), 58) != 0) {
                        if (CMPS(R(4), 59) != 0) {
                            if (CMPS(R(4), 118) == 0) {
                                R(0) = gm_u32(R(3) + 4);
                                R(0) = R(0) & 0xFFu;
                                if (CMPS(R(0), 3) != 0 && CMPS(R(0), 4) != 0) {
                                    R(3) = 0x80430000u;
                                    R(5) = R(31) + 172;
                                    R(3) = gm_u32(R(3) - 23940);
                                    R(4) = 79;
                                    R(6) = 1;
                                    BL(0x808F600Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                }
                            }
                        } else {
                            R(0) = gm_u32(R(3) + 4);
                            R(0) = R(0) & 0xFFu;
                            if (CMPS(R(0), 2) == 0) {
                                R(4) = R(31);
                                R(3) = sp + 20;
                                BL(0x808F5F38u, hle_fn_2_1889C0);
                                R(12) = gm_u32(R(31) + 96);
                                R(3) = R(31);
                                LFS(2, sp + 20);
                                R(12) = gm_u32(R(12) + 136);
                                LFS(1, sp + 24);
                                LFS(0, sp + 28);
                                STFS(sp + 80, 2);
                                STFS(sp + 84, 1);
                                STFS(sp + 88, 0);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808F5F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(0, sp + 84);
                                R(3) = R(31);
                                LFS(2, sp + 88);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                LFS(1, sp + 80);
                                STFS(sp + 8, 1);
                                STFS(sp + 12, 0);
                                STFS(sp + 16, 2);
                                R(12) = gm_u32(R(31) + 96);
                                STFS(sp + 84, 0);
                                R(12) = gm_u32(R(12) + 140);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808F5F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(1, R(30) + 88);
                                R(5) = R(3);
                                LFS(2, R(30) + 80);
                                R(3) = R(31);
                                LFS(3, R(30) + 72);
                                R(4) = sp + 8;
                                R(6) = 0;
                                BL(0x808F5FB8u, hle_fn_2_188A30);
                                R(3) = 1;
                                BL(0x808F5FC0u, hle_fn_2_1854E0);
                                R(3) = 0x80430000u;
                                R(5) = R(31) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 80;
                                R(6) = 1;
                                BL(0x808F5FD8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        }
                    } else {
                        R(0) = gm_u32(R(3) + 4);
                        R(0) = R(0) & 0xFFu;
                        if (CMPS(R(0), 3) != 0 && CMPS(R(0), 4) != 0) {
                            R(4) = R(31);
                            R(3) = sp + 44;
                            BL(0x808F5EACu, hle_fn_2_1889C0);
                            LFS(1, sp + 48);
                            R(3) = R(31);
                            LFS(0, R(30) + 4);
                            R(4) = sp + 32;
                            LFS(5, sp + 44);
                            R(5) = 15;
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                            LFS(4, sp + 52);
                            STFS(sp + 80, 5);
                            R(6) = 1;
                            LFS(1, R(30) + 84);
                            STFS(sp + 88, 4);
                            LFS(2, R(30) + 72);
                            STFS(sp + 84, 0);
                            LFS(3, R(30) + 80);
                            STFS(sp + 32, 5);
                            STFS(sp + 36, 0);
                            STFS(sp + 40, 4);
                            BL(0x808F5EF8u, hle_fn_2_188A30);
                            R(0) = 10;
                            gm_set_u32(R(31) + 1060, R(0));
                        } else {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808F5F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                } else {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 152);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808F5E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(3) + 292, R(0));
                R(4) = R(31);
                R(3) = sp + 68;
                BL(0x808F5DE8u, hle_fn_2_1889C0);
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                LFS(2, sp + 68);
                R(12) = gm_u32(R(12) + 136);
                LFS(1, sp + 72);
                LFS(0, sp + 76);
                STFS(sp + 80, 2);
                STFS(sp + 84, 1);
                STFS(sp + 88, 0);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F5E14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                LFS(0, sp + 84);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(5) = R(31) + 172;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                R(4) = 78;
                R(6) = 1;
                STFS(sp + 84, 0);
                BL(0x808F5E38u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                LFS(0, sp + 88);
                R(3) = R(31);
                LFS(2, sp + 84);
                R(4) = sp + 56;
                LFS(1, sp + 80);
                R(5) = 45;
                STFS(sp + 56, 1);
                R(6) = 0;
                LFS(1, R(30) + 76);
                STFS(sp + 60, 2);
                LFS(2, R(30) + 80);
                STFS(sp + 64, 0);
                LFS(3, R(30) + 72);
                BL(0x808F5E70u, hle_fn_2_188A30);
            }
        }
        if (CMPS(R(29), 42) != 0) {
            if (CMPS(R(29), 45) != 0) {
                if (CMPS(R(29), 58) != 0) {
                    if (CMPS(R(29), 59) != 0) {
                        if (CMPS(R(29), 136) != 0) {
                            R(0) = 1;
                            gm_set_u8(R(31) + 313, R(0));
                        } else {
                            R(0) = gm_u32(R(31) + 820);
                            if (CMPS(R(0), 1) == 0) {
                                R(12) = gm_u32(R(31) + 96);
                                R(3) = R(31);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808F6134u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    } else {
                        R(3) = R(31);
                        BL(0x808F6100u, hle_fn_2_188B90);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = 1;
                            gm_set_u8(R(31) + 313, R(0));
                        }
                    }
                } else {
                    R(3) = R(31);
                    BL(0x808F60B4u, hle_fn_2_188B90);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(31) + 313, R(0));
                    }
                    R(0) = gm_u32(R(31) + 1060);
                    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(R(31) + 4), R(0) = R(0) & 0xFFu, CMPS(R(0), 3) != 0)) {
                        R(3) = 1;
                        BL(0x808F60E8u, hle_fn_2_1854E0);
                    }
                    R(3) = gm_u32(R(31) + 1060);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(31) + 1060, R(0));
                }
            } else {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 156);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F60A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(3) = R(31);
            BL(0x808F6040u, hle_fn_2_189940);
            if (CMPS(R(3), 0) != 0 && (R(3) = R(31), BL(0x808F6050u, hle_fn_2_188B90), CMPS(R(3), 0) != 0)) {
                R(7) = gm_u32(R(31) + 1056);
                R(3) = R(31) + 258;
                R(4) = 0;
                R(5) = (uint32_t)(int16_t)gm_u16(R(7) + 32);
                R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 34);
                R(7) = (uint32_t)(int16_t)gm_u16(R(7) + 36);
                BL(0x808F6074u, hle_fn_8015F200);
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
                R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u16(R(31) + 264, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, R(0));
                }
            }
        }
    }
}

/* 0x808F6160: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x8C) */
static void bo_vf8C(GM_CTX) {
    R(3) = 15;
}

/* 0x808F6170: (by use) */
static void bo_1889c0(GM_CTX) {
    I2_FN(0x808F6170u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 640;
    BL(0x808F6194u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    R(3) = R(3) + 424;
    BL(0x808F61A0u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80980000u;
    R(3) = sp + 8;
    R(4) = R(4) + 25352;
    BL(0x808F61B4u, hle_fn_80164F00);
    R(4) = R(3);
    R(5) = R(30);
    R(3) = R(31) + 424;
    BL(0x808F61C4u, hle_fn_80168230);
}

/* 0x808F61E0: (by use) */
static void bo_188a30(GM_CTX) {
    I2_FN(0x808F61E0u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[2].u;
    NV_R(31, R(6));
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(0, R(4) + 8);
    LFS(2, R(4) + 4);
    LFS(3, R(4) + 0);
    R(4) = sp + 20;
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    BL(0x808F623Cu, hle_fn_800F6320);
    R(4) = 0x80940000u;
    R(3) = R(29);
    LFS(1, R(4) - 12052);
    R(4) = 3;
    BL(0x808F6250u, hle_fn_2_189A60);
    LFS(1, R(30) + 0);
    LFS(0, R(29) + 172);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)) && (LFS(1, R(30) + 8), LFS(0, R(29) + 180), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)))) {
        R(4) = 0x80370000u;
        R(3) = R(29);
        R(4) = R(4) + 32236;
        BL(0x808F6280u, hle_fn_800F6410);
    } else {
        LFS(1, R(30) + 8);
        R(3) = R(29);
        LFS(0, R(29) + 180);
        R(4) = sp + 8;
        LFS(3, R(30) + 4);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(2, R(29) + 176);
        LFS(1, R(30) + 0);
        LFS(0, R(29) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(sp + 16, 4);
        BL(0x808F62C0u, hle_fn_800F6410);
    }
    R(0) = gm_u32(R(29) + 820);
    gm_set_u32(R(29) + 972, R(31));
    if (CMPS(R(0), 2) != 0) {
        R(3) = 0x80430000u;
        R(5) = R(29) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 72;
        R(6) = 1;
        BL(0x808F62E8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    }
    STFS(R(29) + 964, 30);
    R(0) = 0;
    STFS(R(29) + 968, 31);
    LFS(0, R(30) + 0);
    STFS(R(29) + 1036, 0);
    LFS(0, R(30) + 4);
    STFS(R(29) + 1040, 0);
    LFS(0, R(30) + 8);
    STFS(R(29) + 1044, 0);
    gm_set_u32(R(29) + 824, R(0));
}

/* 0x808F6340: (by use) */
static void bo_188b90(GM_CTX) {
    I2_FN(0x808F6340u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(30, R(3));
    NV_R(29, 0);
    BL(0x808F6374u, hle_fn_800F6390);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 0);
        NV_R(29, 1);
        STFS(R(30) + 268, 0);
        STFS(R(30) + 276, 0);
        STFS(R(30) + 236, 0);
        STFS(R(30) + 280, 0);
    }
    R(0) = gm_u32(R(30) + 824);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) == 0) {
                    R(3) = 1;
                    return;
                }
            } else {
                R(0) = gm_u8(R(30) + 1052);
                if ((CMPS(R(0), 0) != 0 && (R(3) = R(30), R(4) = 4, BL(0x808F65F4u, hle_fn_2_189D40), CMPS(R(3), 0) != 0)) || (R(0) = gm_u8(R(30) + 1052), CMPS(R(0), 0) == 0)) {
                    LFS(1, R(31) + 84);
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x808F6618u, hle_fn_2_189A60);
                    R(0) = 3;
                    gm_set_u32(R(30) + 824, R(0));
                }
            }
        } else {
            R(0) = gm_u32(R(30) + 972);
            /* (+0x3CC == 1: close enough while +0x33C is set - or +0x33C clear: the scale step) */
            if (CMPS(R(0), 1) == 0
                    && ((R(0) = gm_u32(R(30) + 828), CMPS(R(0), 0) != 0
                         && (R(4) = 0x80980000u, R(3) = R(30) + 1036, LFS(31, R(4) + 8864), R(4) = R(30) + 172,
                             BL(0x808F6480u, fn_801C1650), BL(0x808F6484u, sqrt__Q23EGG7Math_f_Ff_802BE470),
                             cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0)))
                        || (R(0) = gm_u32(R(30) + 828), CMPS(R(0), 0) == 0))) {
                LFS(3, R(31) + 92);
                LFS(2, R(30) + 964);
                LFS(1, R(31) + 80);
                LFS(0, R(30) + 968);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                R(3) = gm_u32(R(30) + 1056);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[0].d);
                STFS(R(30) + 964, 1);
                LFS(0, R(3) + 4);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(R(30) + 220, 0);
                STFS(R(30) + 224, 0);
                STFS(R(30) + 228, 0);
            }
            R(0) = gm_u32(R(30) + 828);
            if (CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(30) + 860), CMPS(R(0), 9) == 0)) {
                R(5) = 0x80980000u;
                R(3) = R(30) + 1036;
                R(5) = R(5) + 8864;
                R(4) = R(30) + 172;
                LFS(31, R(5) + 20);
                BL(0x808F6500u, fn_801C1650);
                BL(0x808F6504u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                    LFS(1, R(31) + 72);
                    LFS(2, R(31) + 0);
                    BL(0x808F6518u, hle_fn_2_15F8C0);
                }
            }
            if (CMPS(R(29), 0) != 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24148);
                BL(0x808F652Cu, hle_GetCutName__11dCsSeqMng_cFv);
                if (CMPS(R(3), 42) == 0) {
                    R(3) = 1;
                    BL(0x808F653Cu, hle_fn_2_1854E0);
                }
                R(0) = gm_u8(R(30) + 1052);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(30) + 820);
                    if (CMPS(R(0), 2) == 0) {
                        R(3) = 0;
                        BL(0x808F655Cu, hle_fn_2_1854E0);
                    }
                    LFS(1, R(31) + 84);
                    R(3) = R(30);
                    R(4) = 4;
                    BL(0x808F656Cu, hle_fn_2_189A60);
                } else {
                    R(4) = gm_u32(R(30) + 820);
                    { uint32_t a_ = R(4); R(3) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
                    R(0) = R(4) - 2;
                    R(0) = R(3) | R(0);
                    R(3) = rotl32(R(0), 1) & 0x1u;
                    BL(0x808F6588u, hle_fn_2_1854E0);
                }
                R(0) = gm_u32(R(30) + 828);
                R(3) = 2;
                gm_set_u32(R(30) + 824, R(3));
                if ((CMPS(R(0), 0) == 0 || (R(0) = gm_u32(R(30) + 860), CMPS(R(0), 9) != 0)) && (R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 23987), CMPU(R(0), 0x7u) != 0)) {
                    R(3) = 0x80430000u;
                    R(7) = 0x809A0000u;
                    R(3) = gm_u32(R(3) - 23956);
                    R(5) = R(30) + 172;
                    R(6) = R(30) + 256;
                    R(7) = R(7) + 3128;
                    R(4) = 23;
                    BL(0x808F65D8u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                }
            }
        }
    } else {
        R(0) = gm_u32(R(30) + 972);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(30) + 828);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 0x80980000u;
                R(3) = R(30) + 1036;
                LFS(31, R(4) + 8864);
                R(4) = R(30) + 172;
                BL(0x808F63E8u, fn_801C1650);
                BL(0x808F63ECu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), !CR_BIT(ctx, 0))) {
                    R(0) = gm_u32(R(30) + 828);
                    if (CMPS(R(0), 0) == 0) {
                        LFS(3, R(31) + 92);
                        LFS(2, R(30) + 964);
                        LFS(1, R(31) + 80);
                        LFS(0, R(30) + 968);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                        R(3) = gm_u32(R(30) + 1056);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[0].d);
                        STFS(R(30) + 964, 1);
                        LFS(0, R(3) + 4);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                        STFS(R(30) + 220, 0);
                        STFS(R(30) + 224, 0);
                        STFS(R(30) + 228, 0);
                    }
                } else {
                    LFS(3, R(31) + 92);
                    LFS(2, R(30) + 964);
                    LFS(1, R(31) + 80);
                    LFS(0, R(30) + 968);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                    R(3) = gm_u32(R(30) + 1056);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[0].d);
                    STFS(R(30) + 964, 1);
                    LFS(0, R(3) + 4);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                    STFS(R(30) + 220, 0);
                    STFS(R(30) + 224, 0);
                    STFS(R(30) + 228, 0);
                }
            } else {
                R(0) = gm_u32(R(30) + 828);
                if (CMPS(R(0), 0) == 0) {
                    LFS(3, R(31) + 92);
                    LFS(2, R(30) + 964);
                    LFS(1, R(31) + 80);
                    LFS(0, R(30) + 968);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                    R(3) = gm_u32(R(30) + 1056);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[0].d);
                    STFS(R(30) + 964, 1);
                    LFS(0, R(3) + 4);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                    STFS(R(30) + 220, 0);
                    STFS(R(30) + 224, 0);
                    STFS(R(30) + 228, 0);
                }
            }
        }
        LFS(1, R(30) + 176);
        LFS(0, R(30) + 188);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(0) = 1;
            gm_set_u32(R(30) + 824, R(0));
        }
    }
    R(3) = 0;
}

/* 0x808F6660: (by use) */
static void bo_188eb0(GM_CTX) {
    I2_FN(0x808F6660u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 860);
    NV_R(29, gm_u32(R(4) - 24180));
    if (CMPU(R(0), 0xBu) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 26840;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x808F66B0u:
            LFS(1, R(31) + 84);
            R(4) = 2;
            BL(0x808F66BCu, hle_fn_2_189A60);
            R(0) = 1;
            gm_set_u32(R(30) + 860, R(0));
            break;
        case 0x808F66C8u:
            R(4) = 2;
            BL(0x808F66D0u, hle_fn_2_189D40);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u32(R(30) + 860, R(0));
            }
            break;
        case 0x808F66E4u:
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 81;
            R(6) = 1;
            BL(0x808F66FCu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(3) = 1;
            BL(0x808F6704u, hle_fn_2_1854E0);
            R(5) = gm_u32(R(30) + 832);
            R(4) = R(29);
            R(3) = sp + 128;
            BL(0x808F6714u, hle_fn_80100200);
            LFS(4, sp + 128);
            R(3) = R(30);
            LFS(1, sp + 132);
            R(4) = sp + 116;
            LFS(0, sp + 136);
            R(6) = 0;
            STFS(sp + 140, 4);
            LFS(2, R(31) + 96);
            STFS(sp + 144, 1);
            LFS(3, R(31) + 72);
            STFS(sp + 148, 0);
            STFS(sp + 116, 4);
            STFS(sp + 120, 1);
            STFS(sp + 124, 0);
            R(5) = gm_u32(R(30) + 1056);
            LFS(0, R(5) + 16);
            LFS(1, R(5) + 20);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 152; st64(base, ea_, ctx->f[0].u); }
            R(5) = gm_u32(sp + 156);
            BL(0x808F6768u, hle_fn_2_188A30);
            R(3) = 626;
            R(4) = 0;
            BL(0x808F6774u, hle_search__7fBase_cF6ActorsP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(30) + 828, R(3));
            if (!(CR_BIT(ctx, 2))) {
                R(4) = R(3);
                R(3) = sp + 104;
                BL(0x808F678Cu, hle_fn_2_15FA70);
                LFS(2, sp + 104);
                R(4) = 0x80430000u;
                LFS(1, sp + 108);
                R(3) = sp + 92;
                LFS(0, sp + 112);
                STFS(sp + 140, 2);
                R(4) = gm_u32(R(4) - 24160);
                STFS(sp + 144, 1);
                STFS(sp + 148, 0);
                R(4) = gm_u32(R(4) + 668);
                R(12) = gm_u32(R(4) + 4);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F67C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 132);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F67D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(6) = R(3);
                R(3) = R(30);
                R(5) = sp + 92;
                R(4) = 2;
                BL(0x808F67ECu, hle_fn_2_189870);
            }
            R(0) = 3;
            gm_set_u32(R(30) + 860, R(0));
            break;
        case 0x808F67F8u:
            BL(0x808F67FCu, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 1068);
                R(0) = R(3) + 1;
                gm_set_u32(R(30) + 1068, R(0));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(30) + R(0);
                R(0) = gm_u32(R(3) + 832);
                if (CMPS(R(0), 0) < 0) {
                    R(0) = 8;
                    gm_set_u32(R(30) + 860, R(0));
                } else {
                    R(0) = 4;
                    gm_set_u32(R(30) + 860, R(0));
                }
            }
            break;
        case 0x808F683Cu:
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 82;
            R(6) = 1;
            BL(0x808F6854u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(0) = gm_u32(R(30) + 1068);
            R(4) = R(29);
            R(3) = sp + 80;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(30) + R(0);
            R(5) = gm_u32(R(5) + 832);
            BL(0x808F6870u, hle_fn_80100200);
            LFS(4, sp + 80);
            R(3) = R(30);
            LFS(1, sp + 84);
            R(4) = sp + 68;
            LFS(0, sp + 88);
            R(6) = 0;
            STFS(sp + 140, 4);
            LFS(2, R(31) + 72);
            STFS(sp + 144, 1);
            ctx->f[3].u = ctx->f[2].u;
            STFS(sp + 148, 0);
            STFS(sp + 68, 4);
            STFS(sp + 72, 1);
            STFS(sp + 76, 0);
            R(5) = gm_u32(R(30) + 1056);
            LFS(0, R(5) + 16);
            LFS(1, R(5) + 20);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 152; st64(base, ea_, ctx->f[0].u); }
            R(5) = gm_u32(sp + 156);
            BL(0x808F68C4u, hle_fn_2_188A30);
            R(0) = 3;
            gm_set_u32(R(30) + 860, R(0));
            break;
        case 0x808F68D0u:
            BL(0x808F68D4u, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(30) + 840);
                if (CMPS(R(0), 0) < 0) {
                    R(0) = 8;
                    gm_set_u32(R(30) + 860, R(0));
                } else {
                    R(0) = 6;
                    gm_set_u32(R(30) + 860, R(0));
                }
            }
            break;
        case 0x808F6900u:
            R(3) = 0x80430000u;
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 82;
            R(6) = 1;
            BL(0x808F6918u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(5) = gm_u32(R(30) + 840);
            R(4) = R(29);
            R(3) = sp + 56;
            BL(0x808F6928u, hle_fn_80100200);
            LFS(4, sp + 56);
            R(3) = R(30);
            LFS(1, sp + 60);
            R(4) = sp + 44;
            LFS(0, sp + 64);
            R(6) = 0;
            STFS(sp + 140, 4);
            LFS(2, R(31) + 72);
            STFS(sp + 144, 1);
            ctx->f[3].u = ctx->f[2].u;
            STFS(sp + 148, 0);
            STFS(sp + 44, 4);
            STFS(sp + 48, 1);
            STFS(sp + 52, 0);
            R(5) = gm_u32(R(30) + 1056);
            LFS(0, R(5) + 16);
            LFS(1, R(5) + 20);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 152; st64(base, ea_, ctx->f[0].u); }
            R(5) = gm_u32(sp + 156);
            BL(0x808F697Cu, hle_fn_2_188A30);
            R(0) = 7;
            gm_set_u32(R(30) + 860, R(0));
            break;
        case 0x808F6988u:
            BL(0x808F698Cu, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 8;
                gm_set_u32(R(30) + 860, R(0));
            }
            break;
        case 0x808F69A0u:
            R(3) = 0x80430000u;
            R(0) = gm_u8(R(3) - 23987);
            if (CMPU(R(0), 0x7u) == 0) {
                R(3) = 644;
                R(4) = 0;
                BL(0x808F69BCu, hle_search__7fBase_cF6ActorsP7fBase_c);
                if (CMPS(R(3), 0) != 0) {
                    LFS(2, R(3) + 180);
                    LFS(1, R(3) + 176);
                    LFS(0, R(3) + 172);
                    STFS(sp + 32, 0);
                    STFS(sp + 36, 1);
                    STFS(sp + 40, 2);
                    STFS(sp + 140, 0);
                    STFS(sp + 144, 1);
                    STFS(sp + 148, 2);
                }
            } else {
                R(3) = 626;
                R(4) = 0;
                BL(0x808F69F8u, hle_search__7fBase_cF6ActorsP7fBase_c);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                gm_set_u32(R(30) + 828, R(3));
                if (!(CR_BIT(ctx, 2))) {
                    R(4) = R(3);
                    R(3) = sp + 20;
                    BL(0x808F6A10u, hle_fn_2_15FA70);
                    LFS(2, sp + 20);
                    LFS(1, sp + 24);
                    LFS(0, sp + 28);
                    STFS(sp + 140, 2);
                    STFS(sp + 144, 1);
                    STFS(sp + 148, 0);
                } else {
                    R(3) = 0;
                    R(0) = 11;
                    gm_set_u8(R(30) + 292, R(3));
                    gm_set_u32(R(30) + 860, R(0));
                }
            }
            R(0) = gm_u8(R(30) + 292);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 83;
                R(6) = 1;
                BL(0x808F6A60u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = gm_u32(R(30) + 1056);
                LFS(2, sp + 144);
                LFS(0, R(30) + 176);
                LFS(1, R(3) + 20);
                LFS(3, R(3) + 16);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[3].d);
                if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 1))) {
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[3].d);
                }
                R(0) = 0;
                gm_set_u8(R(30) + 1052, R(0));
                R(5) = 0x80980000u;
                R(3) = R(30);
                LFS(0, sp + 148);
                R(5) = R(5) + 8864;
                LFS(2, sp + 144);
                R(4) = sp + 8;
                LFS(3, sp + 140);
                R(6) = 1;
                STFS(sp + 8, 3);
                LFS(3, R(5) + 4);
                STFS(sp + 12, 2);
                LFS(2, R(31) + 72);
                STFS(sp + 16, 0);
                R(5) = gm_u32(R(30) + 1056);
                LFS(0, R(5) + 16);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 152; st64(base, ea_, ctx->f[0].u); }
                R(5) = gm_u32(sp + 156);
                BL(0x808F6AE0u, hle_fn_2_188A30);
                R(0) = 9;
                gm_set_u32(R(30) + 860, R(0));
            }
            break;
        case 0x808F6AECu:
            BL(0x808F6AF0u, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0 && (R(0) = 0, gm_set_u8(R(30) + 292, R(0)), R(3) = R(30), BL(0x808F6B08u, hle_fn_2_189940), CMPS(R(3), 0) != 0)) {
                R(3) = 60;
                R(0) = 10;
                gm_set_u32(R(30) + 876, R(3));
                gm_set_u32(R(30) + 860, R(0));
            }
            break;
        case 0x808F6B24u:
            R(4) = gm_u32(R(3) + 876);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 876, R(0));
            }
            R(0) = gm_u32(R(3) + 876);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 132);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F6B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(6) = R(3);
                R(3) = R(30);
                R(5) = sp + 140;
                R(4) = 1;
                BL(0x808F6B6Cu, hle_fn_2_189870);
                R(0) = 11;
                gm_set_u32(R(30) + 860, R(0));
            }
            break;
        case 0x808F6B78u:
            BL(0x808F6B7Cu, hle_fn_2_189940);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 313, R(0));
            }
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
}

/* 0x808F6BB0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x84) */
static void bo_vf84(GM_CTX) {
    R(3) = 0;
}

/* 0x808F6BC0: (by use) */
static void bo_189410(GM_CTX) {
    I2_FN(0x808F6BC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 12136));
    R(0) = gm_u32(R(3) + 860);
    NV_R(29, gm_u32(R(4) - 24180));
    if (CMPU(R(0), 0x10u) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 26888;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x808F6C10u:
            LFS(1, R(30) + 84);
            R(4) = 2;
            BL(0x808F6C1Cu, hle_fn_2_189A60);
            R(0) = 1;
            gm_set_u32(R(31) + 860, R(0));
            break;
        case 0x808F6C28u:
            R(4) = 2;
            BL(0x808F6C30u, hle_fn_2_189D40);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u32(R(31) + 860, R(0));
            }
            break;
        case 0x808F6C44u:
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 81;
            R(6) = 1;
            BL(0x808F6C5Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(3) = 1;
            BL(0x808F6C64u, hle_fn_2_1854E0);
            R(5) = gm_u32(R(31) + 832);
            R(4) = R(29);
            R(3) = sp + 32;
            BL(0x808F6C74u, hle_fn_80100200);
            LFS(0, sp + 32);
            R(3) = R(31);
            LFS(1, sp + 36);
            R(4) = sp + 20;
            LFS(4, sp + 40);
            R(6) = 0;
            STFS(sp + 20, 0);
            LFS(2, R(30) + 96);
            STFS(sp + 24, 1);
            LFS(3, R(30) + 72);
            STFS(sp + 28, 4);
            R(5) = gm_u32(R(31) + 1056);
            STFS(sp + 44, 0);
            LFS(0, R(5) + 16);
            STFS(sp + 48, 1);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            LFS(1, R(5) + 20);
            STFS(sp + 52, 4);
            { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
            R(5) = gm_u32(sp + 60);
            BL(0x808F6CC8u, hle_fn_2_188A30);
            R(0) = 3;
            gm_set_u32(R(31) + 860, R(0));
            break;
        case 0x808F6CD4u:
            BL(0x808F6CD8u, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(7) = 0x809A0000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(31) + 172;
                R(6) = R(31) + 256;
                R(7) = R(7) + 3128;
                R(4) = 23;
                BL(0x808F6D00u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(0) = 16;
                gm_set_u32(R(31) + 860, R(0));
            }
            break;
        case 0x808F6D0Cu:
            BL(0x808F6D10u, hle_fn_2_189940);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 12;
                gm_set_u32(R(31) + 860, R(0));
            }
            break;
        case 0x808F6D24u:
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 83;
            R(6) = 1;
            BL(0x808F6D3Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            LFS(1, R(31) + 180);
            R(0) = 0;
            LFS(0, R(30) + 100);
            R(3) = R(31);
            LFS(6, R(31) + 172);
            R(4) = sp + 8;
            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
            LFS(5, R(31) + 176);
            gm_set_u8(R(31) + 1052, R(0));
            R(6) = 1;
            LFS(1, R(30) + 104);
            STFS(sp + 8, 6);
            LFS(2, R(30) + 72);
            STFS(sp + 12, 5);
            LFS(3, R(30) + 96);
            STFS(sp + 16, 4);
            R(5) = gm_u32(R(31) + 1056);
            STFS(sp + 44, 6);
            LFS(0, R(5) + 16);
            STFS(sp + 48, 5);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            LFS(1, R(5) + 20);
            STFS(sp + 52, 4);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
            R(5) = gm_u32(sp + 60);
            BL(0x808F6DA8u, hle_fn_2_188A30);
            R(0) = 13;
            gm_set_u32(R(31) + 860, R(0));
            break;
        case 0x808F6DB4u:
            BL(0x808F6DB8u, hle_fn_2_188B90);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(31) + 292, R(0));
                R(3) = 0x80430000u;
                R(5) = R(31) + 172;
                R(3) = gm_u32(R(3) - 23956);
                R(4) = 24;
                R(6) = 0;
                R(7) = 0;
                BL(0x808F6DE4u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(0) = 11;
                gm_set_u32(R(31) + 860, R(0));
            }
            break;
        case 0x808F6DF0u:
            BL(0x808F6DF4u, hle_fn_2_189940);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(31) + 313, R(0));
            }
            break;
        case 0x808F6E04u:
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
}

/* 0x808F6E20: (by use) */
static void bo_189670(GM_CTX) {
    I2_FN(0x808F6E20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 860);
    NV_R(30, gm_u32(R(4) - 24180));
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 14) != 0) {
                        if (CMPS(R(0), 15) != 0) {
                            if (CMPS(R(0), 11) == 0) {
                                BL(0x808F6FF0u, hle_fn_2_189940);
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = 1;
                                    gm_set_u8(R(29) + 313, R(0));
                                }
                            }
                        } else {
                            LFS(1, R(31) + 72);
                            R(4) = R(3) + 884;
                            R(3) = R(3) + 172;
                            BL(0x808F6FBCu, hle_fn_80160D10);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = 0;
                                gm_set_u8(R(29) + 292, R(0));
                                R(3) = R(29);
                                R(5) = sp + 32;
                                R(4) = 1;
                                R(6) = 0;
                                BL(0x808F6FE0u, hle_fn_2_189870);
                                R(0) = 11;
                                gm_set_u32(R(29) + 860, R(0));
                            }
                        }
                    } else {
                        LFS(1, R(3) + 176);
                        R(4) = 0;
                        LFS(0, R(31) + 108);
                        R(0) = 15;
                        LFS(2, R(3) + 172);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                        LFS(1, R(3) + 180);
                        gm_set_u16(R(3) + 258, R(4));
                        gm_set_u16(R(3) + 264, R(4));
                        STFS(R(3) + 884, 2);
                        STFS(R(3) + 892, 1);
                        STFS(R(3) + 888, 0);
                        gm_set_u32(R(3) + 860, R(0));
                    }
                } else {
                    BL(0x808F6F50u, hle_fn_2_188B90);
                    if (CMPS(R(3), 0) != 0 && (R(3) = R(29), BL(0x808F6F60u, hle_fn_2_189940), CMPS(R(3), 0) != 0)) {
                        R(0) = 14;
                        gm_set_u32(R(29) + 860, R(0));
                    }
                }
            } else {
                R(3) = 1;
                BL(0x808F6EC8u, hle_fn_2_1854E0);
                R(5) = gm_u32(R(29) + 832);
                R(4) = R(30);
                R(3) = sp + 20;
                BL(0x808F6ED8u, hle_fn_80100200);
                LFS(4, sp + 20);
                R(3) = R(29);
                LFS(1, sp + 24);
                R(4) = sp + 8;
                LFS(0, sp + 28);
                R(6) = 0;
                STFS(sp + 32, 4);
                LFS(2, R(31) + 96);
                STFS(sp + 36, 1);
                LFS(3, R(31) + 72);
                STFS(sp + 40, 0);
                STFS(sp + 8, 4);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                R(5) = gm_u32(R(29) + 1056);
                LFS(0, R(5) + 16);
                LFS(1, R(5) + 20);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 48; st64(base, ea_, ctx->f[0].u); }
                R(5) = gm_u32(sp + 52);
                BL(0x808F6F2Cu, hle_fn_2_188A30);
                R(3) = R(29);
                R(5) = sp + 32;
                R(4) = 0;
                R(6) = 0;
                BL(0x808F6F40u, hle_fn_2_189870);
                R(0) = 3;
                gm_set_u32(R(29) + 860, R(0));
            }
        } else {
            R(4) = 2;
            BL(0x808F6EACu, hle_fn_2_189D40);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u32(R(29) + 860, R(0));
            }
        }
    } else {
        LFS(1, R(31) + 84);
        R(4) = 2;
        BL(0x808F6E98u, hle_fn_2_189A60);
        R(0) = 1;
        gm_set_u32(R(29) + 860, R(0));
    }
}

/* 0x808F7020: (by use) */
static void bo_189870(GM_CTX) {
    R(7) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    R(8) = gm_u32(R(7) - 23932);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 0) != 0) {
            if (CMPS(R(4), 1) == 0) {
                R(0) = 7;
                gm_set_u32(R(8) + 1540, R(0));
                R(3) = R(3) + 864;
                gm_set_u32(R(8) + 1524, R(3));
                R(0) = 0;
                gm_set_u32(R(8) + 1520, R(0));
                gm_set_u8(R(8) + 1572, R(0));
                gm_set_u32(R(8) + 1544, R(0));
                gm_set_u32(R(8) + 1820, R(0));
            }
        } else {
            LFS(2, R(5) + 0);
            R(6) = 6;
            LFS(1, R(5) + 4);
            R(4) = R(3) + 864;
            LFS(0, R(5) + 8);
            R(0) = 0;
            STFS(R(3) + 864, 2);
            R(5) = gm_u32(R(3) + 0);
            STFS(R(3) + 868, 1);
            STFS(R(3) + 872, 0);
            gm_set_u32(R(8) + 1540, R(6));
            gm_set_u32(R(8) + 1524, R(4));
            gm_set_u32(R(8) + 1520, R(5));
            gm_set_u8(R(8) + 1572, R(0));
            gm_set_u32(R(8) + 1544, R(0));
        }
    } else {
        LFS(2, R(5) + 0);
        R(7) = 2;
        LFS(1, R(5) + 4);
        R(4) = R(3) + 864;
        LFS(0, R(5) + 8);
        R(0) = 0;
        STFS(R(3) + 864, 2);
        R(5) = gm_u32(R(3) + 0);
        STFS(R(3) + 868, 1);
        STFS(R(3) + 872, 0);
        gm_set_u32(R(8) + 1540, R(7));
        gm_set_u32(R(8) + 1524, R(4));
        gm_set_u32(R(8) + 1520, R(5));
        gm_set_u8(R(8) + 1572, R(0));
        gm_set_u32(R(8) + 1544, R(0));
        gm_set_u32(R(8) + 1820, R(6));
    }
}

/* 0x808F70F0: (by use) */
static void bo_189940(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23932);
    R(0) = gm_u32(R(3) + 1524);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808F7110: (by use) */
static void bo_189960(GM_CTX) {
    if (CMPU(R(3), 0x7u) <= 0) {
        R(6) = 0x80980000u;
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(6) = R(6) + 26956;
        R(6) = gm_u32(R(6) + R(0));
        ctx->ctr = R(6);
        switch (ctx->ctr) {
        case 0x808F7130u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18B490(ctx, base);
            return;
        case 0x808F713Cu:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18BD10(ctx, base);
            return;
        case 0x808F7148u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18BF40(ctx, base);
            return;
        case 0x808F7154u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18A280(ctx, base);
            return;
        case 0x808F7160u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18B6B0(ctx, base);
            return;
        case 0x808F716Cu:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18BAF0(ctx, base);
            return;
        case 0x808F7178u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18B8D0(ctx, base);
            return;
        case 0x808F7184u:
            R(3) = R(4);
            R(4) = R(5);
            hle_fn_2_18A620(ctx, base);
            return;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x808F71A0: (by use) */
static void bo_1899f0(GM_CTX) {
    GM_FRAME(48); GM_NV_KEEP;   /* (the PowerPC code makes its 48-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x808F71A0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    { uint32_t ea_ = R(4) + -12024; R(12) = gm_u32(ea_); R(4) = ea_; }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(11) = gm_u32(R(4) + 4);
    R(10) = gm_u32(R(4) + 8);
    R(3) = sp + 8;
    R(9) = gm_u32(R(4) + 12);
    R(8) = gm_u32(R(4) + 16);
    R(7) = gm_u32(R(4) + 20);
    R(6) = gm_u32(R(4) + 24);
    R(5) = gm_u32(R(4) + 28);
    R(4) = gm_u32(R(4) + 32);
    gm_set_u32(sp + 8, R(12));
    gm_set_u32(sp + 12, R(11));
    gm_set_u32(sp + 16, R(10));
    gm_set_u32(sp + 20, R(9));
    gm_set_u32(sp + 24, R(8));
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(5));
    gm_set_u32(sp + 40, R(4));
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x808F7210: (by use) */
static void bo_189a60(GM_CTX) {
    I2_FN(0x808F7210u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + 1080);
    R(3) = R(3) + 416;
    R(4) = gm_u32(R(5) + R(0));
    BL(0x808F7258u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) == 0) {
        NV_R(30, 5);
    }
    R(0) = gm_u32(R(29) + 1004);
    if (CMPS(R(30), R(0)) != 0) {
        LFS(0, R(31) + 0);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 2))) {
            LFS(31, R(31) + 72);
        }
        LFS(3, R(31) + 72);
        R(0) = (uint32_t)((int32_t)R(30) * 56);
        LFS(2, R(31) + 148);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d / ctx->f[31].d);
        R(4) = gm_u32(R(29) + 1004);
        LFS(1, R(31) + 0);
        R(3) = R(29) + R(0);
        gm_set_u32(R(29) + 1016, R(4));
        R(3) = R(3) + 484;
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d / ctx->f[31].d);
        STFS(R(29) + 1020, 3);
        gm_set_u32(sp + 8, R(30));
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        gm_set_u32(R(29) + 1004, R(30));
        STFS(R(29) + 1024, 2);
        STFS(R(29) + 1008, 1);
        STFS(R(29) + 1012, 0);
        BL(0x808F72CCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
}

/* 0x808F72F0: (by use) */
static void bo_189b40(GM_CTX) {
    I2_FN(0x808F72F0u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(4) = R(31);
        R(3) = R(29) + 924;
        BL(0x808F732Cu, hle_fn_80165780);
        NV_R(31, (R(31) + 1));
        if (CMPS(R(31), 2) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(30, R(4) - 12064);
    NV_R(31, R(29));
    LFS(31, R(3) - 12136);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 1004);
        R(0) = (uint32_t)((int32_t)R(0) * 56);
        R(3) = R(29) + R(0);
        { uint32_t ea_ = R(3) + 484; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F736Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 1008);
        LFS(0, R(31) + 1012);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(31) + 1008, 0);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d), CR_BIT(ctx, 1))) {
            STFS(R(31) + 1008, 30);
        }
        LFS(0, R(31) + 1008);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
            STFS(R(31) + 1008, 31);
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 12));
        if (CMPS(R(30), 2) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(29) + 1004);
    R(3) = R(29) + 924;
    LFS(1, R(29) + 1008);
    R(4) = 0;
    R(0) = (uint32_t)((int32_t)R(0) * 56);
    R(5) = R(29) + R(0);
    R(5) = R(5) + 484;
    BL(0x808F73C8u, hle_fn_801656C0);
    R(0) = gm_u32(R(29) + 1016);
    R(3) = R(29) + 924;
    LFS(1, R(29) + 1020);
    R(4) = 1;
    R(0) = (uint32_t)((int32_t)R(0) * 56);
    R(5) = R(29) + R(0);
    R(5) = R(5) + 484;
    BL(0x808F73E8u, hle_fn_801656C0);
}

/* 0x808F7420: (by use) */
static void bo_189c70(GM_CTX) {
    I2_FN(0x808F7420u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24148);
    BL(0x808F7438u, hle_GetCutName__11dCsSeqMng_cFv);
    R(9) = 0x80940000u;
    R(0) = 2;
    R(9) = R(9) - 11984;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(8) = gm_u32(R(9) + 0);
        R(7) = R(8) - R(3);
        R(8) = gm_u32(R(9) + 4);
        R(6) = cntlzw(R(7));
        R(5) = rotl32(R(6), 27) & 0x7FFFFFFu;
        R(7) = R(8) - R(3);
        R(4) = R(4) | R(5);
        R(8) = gm_u32(R(9) + 8);
        R(0) = (uint32_t)-(int32_t)R(4);
        R(6) = cntlzw(R(7));
        R(0) = R(0) | R(4);
        R(7) = R(8) - R(3);
        R(5) = rotl32(R(6), 27) & 0x7FFFFFFu;
        R(8) = gm_u32(R(9) + 12);
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(6) = cntlzw(R(7));
        R(4) = R(4) | R(5);
        R(7) = R(8) - R(3);
        R(0) = (uint32_t)-(int32_t)R(4);
        R(5) = rotl32(R(6), 27) & 0x7FFFFFFu;
        R(0) = R(0) | R(4);
        R(6) = cntlzw(R(7));
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(9) = R(9) + 16;
        R(4) = R(4) | R(5);
        R(5) = rotl32(R(6), 27) & 0x7FFFFFFu;
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) | R(4);
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(4) = R(4) | R(5);
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) | R(4);
        R(4) = rotl32(R(0), 1) & 0x1u;
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(4);
}

/* 0x808F74F0: (by use) */
static void bo_189d40(GM_CTX) {
    I2_FN(0x808F74F0u);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1080);
    R(3) = R(3) + 416;
    R(4) = gm_u32(R(5) + R(0));
    BL(0x808F7520u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 5);
    }
    R(0) = (uint32_t)((int32_t)R(31) * 56);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 484;
    BL(0x808F753Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
}

/* 0x808F7560: (by use) */
static void bo_189db0(GM_CTX) {
    I2_FN(0x808F7560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(30, 0x80980000u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    R(3) = R(6);
    NV_R(30, (R(30) + 26712));
    BL(0x808F7594u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(31, R(3));
    R(3) = gm_u32(R(26) + 4);
    BL(0x808F75A0u, hle_fn_2_189C70);
    if (CMPS(R(3), 0) == 0) {
        NV_R(29, gm_u32(R(31) + 8));
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(31) + R(29);
        } else {
            R(3) = 0;
        }
        R(4) = R(30) + 276;
        BL(0x808F75C8u, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(0) = cntlzw(R(3));
        NV_R(28, rotl32(R(0), 27) & 0x7FFFFFFu);
        if (!(CR_BIT(ctx, 2))) {
            R(3) = R(31) + R(29);
        } else {
            R(3) = 0;
        }
        R(4) = R(30) + 284;
        BL(0x808F75ECu, hle_strcmp);
        if (CMPS(R(3), 0) == 0 || CMPS(R(28), 0) != 0) {
            R(3) = gm_u32(R(26) + 4);
            BL(0x808F7604u, hle_fn_2_18A050);
            R(3) = gm_u32(R(26) + 4);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 128);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F7618u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = (uint32_t)(int16_t)R(3);
            R(0) = 0x43300000u;
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(3));
            R(4) = 0x80940000u;
            R(5) = 0x80430000u;
            gm_set_u32(sp + 32, R(0));
            R(3) = R(27);
            { uint32_t ea_ = R(4) - 11944; ctx->f[2].u = ld64(base, ea_); }
            R(4) = sp + 20;
            { uint32_t ea_ = sp + 32; ctx->f[1].u = ld64(base, ea_); }
            LFS(0, R(5) - 9000);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            R(5) = gm_u32(R(26) + 4);
            LFS(2, R(5) + 1076);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[2].d - ctx->f[0].d);
            BL(0x808F7660u, hle_fn_80241710);
            if (CMPS(R(28), 0) != 0) {
                ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
                STFS(sp + 24, 0);
            } else {
                STFS(sp + 24, 31);
            }
            R(3) = R(27);
            R(4) = sp + 20;
            BL(0x808F7684u, hle_fn_80241AA0);
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(3) - 23987);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 8);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31) + R(0);
        } else {
            R(3) = 0;
        }
        R(4) = R(30) + 292;
        BL(0x808F76B4u, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(27);
            R(4) = sp + 8;
            BL(0x808F76C8u, hle_fn_80241710);
            R(3) = 0x80940000u;
            LFS(1, sp + 8);
            LFS(0, R(3) - 11952);
            R(3) = R(27);
            R(4) = sp + 8;
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            STFS(sp + 8, 0);
            BL(0x808F76E8u, hle_fn_80241AA0);
        }
    }
    R(11) = sp + 64;
}

/* 0x808F7710: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x80) */
static void bo_vf80(GM_CTX) {
    R(3) = 0;
}

/* 0x808F7720: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x98) */
static void bo_vf98(GM_CTX) {
    I2_FN(0x808F7720u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(27, R(3));
    NV_R(29, gm_u32(R(4) - 24180));
    R(3) = 626;
    R(4) = 0;
    BL(0x808F774Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, 0x80940000u);
    gm_set_u32(R(27) + 828, R(3));
    NV_R(30, R(27));
    NV_R(28, 0);
    NV_R(31, (R(31) - 11936));
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(29);
        BL(0x808F776Cu, hle_fn_80100390);
        NV_R(28, (R(28) + 1));
        gm_set_u32(R(30) + 832, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(28), 7);
        NV_R(31, (R(31) + 4));
        NV_R(30, (R(30) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(27) + 832);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 8;
        gm_set_u32(R(27) + 860, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(27) + 860, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(27) + 1068, R(0));
    R(11) = sp + 32;
    gm_set_u32(R(27) + 880, R(0));
}

/* 0x808F77D0: daWmBossBase_c::(by use) virtual (vtable 0x80986984 + 0x9C) */
static void bo_vf9C(GM_CTX) {
    R(0) = gm_u32(R(3) + 880);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                hle_fn_2_189670(ctx, base);
            }
        } else {
            hle_fn_2_189410(ctx, base);
        }
    } else {
        hle_fn_2_188EB0(ctx, base);
    }
}

/* 0x808F77FC: (by use) */
static void bo_18a04c(GM_CTX) {
}

/* 0x808F7800: (by use) */
static void bo_18a050(GM_CTX) {
    I2_FN(0x808F7800u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(3) + 180);
    LFS(2, R(4) + 180);
    LFS(1, R(4) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(0, R(3) + 172);
    LFS(3, R(4) + 176);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(0, R(3) + 176);
    STFS(sp + 16, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x808F785Cu, hle_fn_801611C0);
    R(3) = (uint32_t)(int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    R(3) = 0x80430000u;
    { uint32_t ea_ = R(31) + 192; ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(0));
    LFS(1, R(3) - 9000);
    { uint32_t ea_ = sp + 24; ctx->f[2].u = ld64(base, ea_); }
    LFS(0, R(31) + 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    STFS(R(30) + 1072, 1);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) && (LFS(0, R(31) + 228), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
        STFS(R(30) + 1072, 0);
    }
    LFS(1, R(30) + 1072);
    LFS(0, R(31) + 0);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)) && (LFS(0, R(31) + 184), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)))) {
        STFS(R(30) + 1072, 0);
    }
    LFS(3, R(31) + 92);
    LFS(2, R(30) + 1076);
    LFS(1, R(31) + 80);
    LFS(0, R(30) + 1072);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(30) + 1076, 0);
}

/* 0x808F7900: (by use) */
static void bo_18a150(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 3;
    R(4) = R(4) - 11904;
    hle_fn_800F6D60(ctx, base);
}

/* 0x808F7910: the unit's static init */
static void bo_sinit(GM_CTX) {
    I2_FN(0x808F7910u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808F0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 26728;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 12136));
    R(4) = R(4) + 31168;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 244);
    NV_R(30, (R(30) + 3112));
    LFS(1, R(31) + 248);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 252);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F7980u, __register_global_object_8076D820);
    LFS(0, R(31) + 256);
    R(3) = R(30) + 16;
    R(4) = 0x80430000u;
    STFS(R(30) + 16, 0);
    R(0) = gm_u32(R(4) - 12412);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    gm_set_u32(R(30) + 12, R(0));
}

/* 0x808F79C0: the unit's static destroy */
static void bo_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 26728;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F79E0: daWmBossIggy_c build (profile WM_BOSS_IGGY, 649): new daWmBossIggy_c */
static void ig_build(GM_CTX) {
    I2_FN(0x808F79E0u);
    R(3) = 1092;
    BL(0x808F79F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F7A08u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 27492;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F7A30: (by use) */
static void ig_18a280(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 649;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 649;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F7A60: daWmBossIggy_c::(by use) virtual (vtable 0x80986B64 + 0x94) */
static void ig_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 27448;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 27476);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F7A80: daWmBossIggy_c::(by use) virtual (vtable 0x80986B64 + 0x84) */
static void ig_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 27352;
    R(3) = R(3) + 44;
}

/* 0x808F7A90: daWmBossIggy_c::(by use) virtual (vtable 0x80986B64 + 0x90) */
static void ig_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 27352;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F7AA0: daWmBossIggy_c::dtor (vtable 0x80986B64 + 0x48) */
static void ig_dtor(GM_CTX) {
    I2_FN(0x808F7AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F7ACCu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F7ADCu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F7B00: the unit's static init */
static void ig_sinit(GM_CTX) {
    I2_FN(0x808F7B00u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808F0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 27312;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11864));
    R(4) = R(4) + 31712;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3144));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F7B70u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 27352;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 27352, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F7BE0: the unit's static destroy */
static void ig_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 27312;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F7C00: daWmBossKameck_c build (profile WM_BOSS_KAMECK, 653): new daWmBossKameck_c */
static void km_build(GM_CTX) {
    I2_FN(0x808F7C00u);
    R(3) = 1640;
    BL(0x808F7C20u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F7C30u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        NV_R(30, 0x80860000u);
        R(3) = R(3) + 28128;
        NV_R(31, 0x807C0000u);
        gm_set_u32(R(29) + 96, R(3));
        R(3) = R(29) + 1100;
        R(4) = R(30) - 10512;
        R(5) = R(31) - 30464;
        R(6) = 56;
        R(7) = 2;
        BL(0x808F7C5Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 1212;
        R(4) = R(30) - 10512;
        R(5) = R(31) - 30464;
        R(6) = 56;
        R(7) = 3;
        BL(0x808F7C74u, __construct_array_802DC9A0);
        R(3) = R(29) + 1380;
        R(4) = R(30) - 10512;
        R(5) = R(31) - 30464;
        R(6) = 56;
        R(7) = 3;
        BL(0x808F7C8Cu, __construct_array_802DC9A0);
        R(0) = 0;
        gm_set_u32(R(29) + 1548, R(0));
        R(3) = R(29) + 1552;
        BL(0x808F7C9Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(29);
}

/* 0x808F7CC0: daWmBossKameck_c::dtor (vtable 0x80986DE0 + 0x48) */
static void km_dtor(GM_CTX) {
    I2_FN(0x808F7CC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 1092);
        R(4) = 0x80980000u;
        R(4) = R(4) + 28128;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F7D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(29) + 1636);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F7D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29) + 1552;
        R(4) = (uint32_t)-1;
        BL(0x808F7D4Cu, hle___dt__Q23m3d5mdl_cFv);
        NV_R(31, 0x807C0000u);
        R(3) = R(29) + 1380;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 3;
        BL(0x808F7D64u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1212;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 3;
        BL(0x808F7D78u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1100;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 2;
        BL(0x808F7D8Cu, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808F7D98u, hle_fn_2_1879C0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808F7DA8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x808F7DD0: (by use) */
static void km_18a620(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 653;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 653;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F7E00: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x94) */
static void km_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 27824;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 27896);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F7E20: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0xA8) */
static void km_vfA8(GM_CTX) {
    I2_FN(0x808F7E20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 3) == 0) {
        R(3) = 640;
        R(4) = 0;
        BL(0x808F7E50u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(0, R(3) + 172);
        R(4) = 0x80370000u;
        STFS(R(31) + 172, 0);
        R(4) = R(4) + 32236;
        LFS(0, R(3) + 176);
        STFS(R(31) + 176, 0);
        LFS(0, R(3) + 180);
        R(3) = R(31);
        STFS(R(31) + 180, 0);
        BL(0x808F7E78u, hle_fn_800F6410);
        R(4) = 0x80940000u;
        R(3) = R(31);
        LFS(1, R(4) - 11792);
        R(4) = 0;
        ctx->f[2].u = ctx->f[1].u;
        ctx->f[3].u = ctx->f[1].u;
        BL(0x808F7E94u, hle_fn_2_18B0B0);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 116);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F7EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 1624);
        R(4) = 0x80370000u;
        STFS(R(31) + 220, 1);
        R(3) = R(4) + 32200;
        STFS(R(31) + 224, 1);
        STFS(R(31) + 228, 1);
        LFS(0, R(4) + 32200);
        STFS(R(31) + 172, 0);
        LFS(0, R(3) + 4);
        STFS(R(31) + 176, 0);
        LFS(0, R(3) + 8);
        STFS(sp + 20, 1);
        STFS(sp + 24, 1);
        STFS(sp + 28, 1);
        STFS(R(31) + 180, 0);
    } else {
        if (CMPS(R(0), 4) == 0) {
            R(3) = 644;
            R(4) = 0;
            BL(0x808F7EFCu, hle_search__7fBase_cF6ActorsP7fBase_c);
            R(4) = 0x80370000u;
            LFS(4, R(31) + 1624);
            LFS(0, R(4) + 32200);
            R(5) = R(4) + 32200;
            STFS(R(31) + 172, 0);
            R(3) = 0x80940000u;
            LFS(2, R(3) - 11792);
            R(4) = 0x80940000u;
            LFS(0, R(5) + 4);
            R(3) = R(31);
            STFS(R(31) + 176, 0);
            ctx->f[3].u = ctx->f[2].u;
            LFS(1, R(4) - 11788);
            R(4) = 1;
            LFS(0, R(5) + 8);
            STFS(R(31) + 180, 0);
            STFS(sp + 8, 4);
            STFS(sp + 12, 4);
            STFS(sp + 16, 4);
            STFS(R(31) + 220, 4);
            STFS(R(31) + 224, 4);
            STFS(R(31) + 228, 4);
            BL(0x808F7F58u, hle_fn_2_18B0B0);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x808F7F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808F7F80: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x7C) */
static void km_vf7C(GM_CTX) {
    I2_FN(0x808F7F80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, 0x80980000u);
    R(6) = gm_u32(R(4) - 24520);
    NV_R(30, (R(30) + 27672));
    NV_R(28, 0x80940000u);
    NV_R(31, R(3));
    NV_R(28, (R(28) - 11816));
    R(5) = R(30) + 360;
    R(4) = R(30) + 380;
    R(3) = R(6) + 4;
    BL(0x808F7FC0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1548, R(3));
    R(3) = R(31) + 1548;
    R(4) = R(30) + 388;
    BL(0x808F7FD0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(4) = sp + 8;
    R(5) = R(31) + 388;
    R(6) = 32;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1552;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F7FF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(26, R(31));
    NV_R(23, (R(30) + 208));
    NV_R(24, (R(31) + 1100));
    NV_R(25, (R(28) + 32));
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(23) + 0);
        R(3) = R(31) + 1548;
        BL(0x808F8014u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(sp + 36);
            R(4) = sp + 32;
            gm_set_u32(sp + 28, R(3));
            R(3) = R(24);
            R(5) = sp + 28;
            R(6) = R(31) + 388;
            gm_set_u32(sp + 32, R(0));
            R(7) = 0;
            BL(0x808F8040u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            R(0) = gm_u32(R(25) + 0);
            R(3) = R(24);
            gm_set_u8(R(26) + 1152, R(0));
            LFS(1, R(28) + 24);
            BL(0x808F8054u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(28) + 40);
            R(3) = R(24);
            BL(0x808F8060u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        NV_R(27, (R(27) + 1));
        NV_R(24, (R(24) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 2);
        NV_R(25, (R(25) + 4));
        NV_R(26, (R(26) + 56));
        NV_R(23, (R(23) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, R(28) + 24);
    R(3) = R(31) + 1552;
    R(4) = R(31) + 1100;
    BL(0x808F808Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 420;
    BL(0x808F8094u, hle_fn_80168400);
    gm_set_u32(sp + 36, R(3));
    R(3) = sp + 36;
    R(4) = R(30) + 408;
    BL(0x808F80A4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 20);
        R(0) = R(0) & 0xFFFFFEFFu;
        gm_set_u32(R(3) + 20, R(0));
    }
    R(3) = sp + 36;
    R(4) = R(30) + 424;
    BL(0x808F80C4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 20);
        R(0) = R(0) & 0xFFFFFEFFu;
        gm_set_u32(R(3) + 20, R(0));
    }
    R(3) = R(31) + 416;
    R(4) = R(30) + 380;
    BL(0x808F80E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(29, R(3));
    R(3) = R(31) + 1548;
    R(4) = R(30) + 388;
    BL(0x808F80F4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(25, R(31));
    NV_R(27, (R(30) + 264));
    NV_R(24, (R(30) + 336));
    NV_R(26, (R(31) + 1212));
    NV_R(23, (R(31) + 1380));
    NV_R(22, 0);
    NV_R(30, 1);
    for (;;) {
        R(4) = gm_u32(R(27) + 0);
        R(3) = R(31) + 416;
        BL(0x808F8120u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(sp + 20, R(3));
            R(3) = R(26);
            R(4) = sp + 24;
            R(5) = sp + 20;
            gm_set_u32(sp + 24, R(29));
            R(6) = R(31) + 388;
            R(7) = 0;
            BL(0x808F8148u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            gm_set_u8(R(25) + 1264, R(30));
            R(3) = R(26);
            LFS(1, R(28) + 24);
            BL(0x808F8158u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(28) + 24);
            R(3) = R(26);
            BL(0x808F8164u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        R(4) = gm_u32(R(24) + 0);
        R(3) = R(31) + 1548;
        BL(0x808F8170u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(sp + 36);
            R(4) = sp + 16;
            gm_set_u32(sp + 12, R(3));
            R(3) = R(23);
            R(5) = sp + 12;
            R(6) = R(31) + 388;
            gm_set_u32(sp + 16, R(0));
            R(7) = 0;
            BL(0x808F819Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            gm_set_u8(R(25) + 1432, R(30));
            R(3) = R(23);
            LFS(1, R(28) + 24);
            BL(0x808F81ACu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            LFS(1, R(28) + 24);
            R(3) = R(23);
            BL(0x808F81B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        NV_R(22, (R(22) + 1));
        NV_R(26, (R(26) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(22), 3);
        NV_R(25, (R(25) + 56));
        NV_R(24, (R(24) + 4));
        NV_R(23, (R(23) + 56));
        NV_R(27, (R(27) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(31) + 1552;
    BL(0x808F81E0u, hle_fn_800F2A40);
    R(11) = sp + 80;
}

/* 0x808F8200: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x80) */
static void km_vf80(GM_CTX) {
    GM_FN(0x808F8200u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80980000u;
    R(5) = R(5) + 27724;
    R(4) = 0x43300000u;
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x80940000u;
    R(5) = (uint32_t)(int16_t)gm_u16(R(5) + 44);
    R(6) = R(0) & 0xFFu;
    gm_set_u32(sp + 8, R(4));
    R(0) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = R(3) - 11768; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 3);
    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
    if (CR_BIT(ctx, 2) || CMPS(R(6), 4) == 0) {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 11792);
    }
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(sp + 12);
}

/* 0x808F8270: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x74) */
static void km_vf74(GM_CTX) {
    I2_FN(0x808F8270u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1552);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1552;
    { ctx->lr = 0x808F8298u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 96);
    R(6) = 0x80370000u;
    R(4) = gm_u32(R(31) + 1636);
    R(5) = R(6) + 32200;
    R(12) = gm_u32(R(12) + 128);
    R(3) = R(31);
    LFS(0, R(31) + 180);
    LFS(1, R(31) + 176);
    LFS(2, R(31) + 172);
    R(8) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(7) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    LFS(3, R(5) + 8);
    LFS(4, R(6) + 32200);
    LFS(5, R(4) + 12);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    gm_set_u16(sp + 20, R(8));
    gm_set_u16(sp + 22, R(7));
    gm_set_u16(sp + 24, R(0));
    STFS(sp + 28, 4);
    STFS(sp + 36, 3);
    STFS(sp + 32, 5);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F8300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 22);
    R(0) = R(0) + R(3);
    gm_set_u16(sp + 22, R(0));
    R(3) = R(31);
    BL(0x808F8314u, hle_fn_2_189B40);
    R(3) = R(31) + 484;
    BL(0x808F831Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = R(31) + 1100;
    BL(0x808F8324u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31) + 124;
    BL(0x808F832Cu, hle_fn_802BE540);
    LFS(1, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(3, sp + 48);
    BL(0x808F8340u, PSMTXTrans_801C0BD0);
    LFS(1, sp + 28);
    R(3) = sp + 56;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x808F8354u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x808F8364u, PSMTXConcat_801C0540);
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
    BL(0x808F8390u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808F839Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808F83A8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808F83B4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1552;
    R(4) = R(31) + 124;
    BL(0x808F83C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1552;
    R(4) = R(31) + 220;
    BL(0x808F83CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1552;
    R(4) = 0;
    BL(0x808F83D8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(4) = 0x80980000u;
    R(3) = R(31);
    R(4) = R(4) + 27724;
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 8);
    BL(0x808F83F0u, hle_fn_800F6910);
}

/* 0x808F8410: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x78) */
static void km_vf78(GM_CTX) {
    I2_FN(0x808F8410u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 96;
    BL(0x808F842Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        BL(0x808F843Cu, fn_4_509B0_80B6D400);
    }
    R(0) = gm_u32(R(31) + 4);
    R(4) = 0x80980000u;
    R(4) = R(4) + 27724;
    gm_set_u32(R(31) + 1092, R(3));
    R(0) = R(0) & 0xFFu;
    LFS(0, R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    STFS(R(31) + 1624, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80370000u;
        R(4) = R(31);
        R(3) = R(5) + 32200;
        LFS(2, R(5) + 32200);
        LFS(0, R(3) + 8);
        R(6) = sp + 8;
        LFS(1, R(3) + 4);
        R(3) = 676;
        STFS(sp + 8, 2);
        R(5) = 0;
        R(7) = 0;
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x808F8498u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 1096, R(3));
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 1096, R(0));
    }
    R(3) = 64;
    BL(0x808F84B0u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80980000u;
        R(4) = 0x80940000u;
        R(5) = R(5) + 8388;
        gm_set_u32(R(3) + 0, R(5));
        LFS(0, R(4) - 11792);
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(4) = 0x80980000u;
    gm_set_u32(R(31) + 1636, R(3));
    R(4) = R(4) + 27724;
    R(0) = 0;
    R(4) = R(4) + 52;
    gm_set_u32(R(3) + 60, R(4));
    gm_set_u8(R(31) + 1628, R(0));
}

/* 0x808F8510: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x98) */
static void km_vf98(GM_CTX) {
    R(3) = gm_u32(R(3) + 1092);
    fn_4_50AF0_80B6D540(ctx, base);
}

/* 0x808F8520: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x9C) */
static void km_vf9C(GM_CTX) {
    I2_FN(0x808F8520u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1092);
    BL(0x808F853Cu, fn_4_50B40_80B6D590);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(31) + 1632);
        R(3) = gm_u32(R(3) - 23956);
        BL(0x808F8554u, hle_endEffect__18dWmEffectManager_cFi);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F8568u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808F8580: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0xA0) */
static void km_vfA0(GM_CTX) {
    R(4) = 0x80940000u;
    R(3) = gm_u32(R(3) + 1636);
    LFS(1, R(4) - 11792);
    R(4) = 1;
    R(5) = (uint32_t)-1;
    hle_fn_801038F0(ctx, base);
}

/* 0x808F85A0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0xA4) */
static void km_vfA4(GM_CTX) {
    R(3) = gm_u32(R(3) + 1636);
    hle_fn_801037C0(ctx, base);
}

/* 0x808F85B0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x70) */
static void km_vf70(GM_CTX) {
    I2_FN(0x808F85B0u);
    { uint32_t ea_ = R(3) + 1552; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F85CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F85E0: daWmBossKameck_c::processCutsceneCommand (vtable 0x80986DE0 + 0x60) */
static void km_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F85E0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x808F8608u, hle_fn_2_1885C0);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F861Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0 && CMPS(R(30), -1) != 0 && (CMPS(R(30), 104) != 0 || (R(0) = gm_u8(R(29) + 1628), CMPS(R(0), 0) == 0))) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F8654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(31), 0) != 0) {
            if (CMPS(R(30), 99) != 0) {
                if (CMPS(R(30), 100) != 0) {
                    if (CMPS(R(30), 104) != 0) {
                        if (CMPS(R(30), 105) != 0) {
                            if (CMPS(R(30), 101) == 0) {
                                R(3) = gm_u32(R(29) + 1092);
                                BL(0x808F86CCu, fn_4_51700_80B6E150);
                            }
                        } else {
                            R(3) = gm_u32(R(29) + 1092);
                            BL(0x808F86C0u, fn_4_511A0_80B6DBF0);
                        }
                    } else {
                        R(3) = gm_u32(R(29) + 1092);
                        BL(0x808F86B4u, fn_4_510E0_80B6DB30);
                    }
                } else {
                    R(3) = gm_u32(R(29) + 1092);
                    BL(0x808F86A8u, fn_4_51050_80B6DAA0);
                }
            } else {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808F869Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        if (CMPS(R(30), 99) != 0) {
            if (CMPS(R(30), 100) != 0) {
                if (CMPS(R(30), 104) != 0) {
                    if (CMPS(R(30), 105) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(29) + 313, R(0));
                    } else {
                        R(3) = gm_u32(R(29) + 1092);
                        BL(0x808F875Cu, fn_4_511B0_80B6DC00);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0x80430000u;
                            R(4) = gm_u32(R(29) + 1632);
                            R(3) = gm_u32(R(3) - 23956);
                            BL(0x808F8774u, hle_endEffect__18dWmEffectManager_cFi);
                            R(12) = gm_u32(R(29) + 96);
                            R(3) = R(29);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808F8788u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                } else {
                    R(0) = gm_u8(R(29) + 1628);
                    if (CMPS(R(0), 0) == 0 && (R(3) = gm_u32(R(29) + 1092), BL(0x808F872Cu, fn_4_510F0_80B6DB40), CMPS(R(3), 0) != 0)) {
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808F8748u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = 1;
                        gm_set_u8(R(29) + 1628, R(0));
                    }
                }
            } else {
                R(3) = gm_u32(R(29) + 1092);
                BL(0x808F86F8u, fn_4_510D0_80B6DB20);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808F8714u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808F87B0: (by use) */
static void km_18b000(GM_CTX) {
    I2_FN(0x808F87B0u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    NV_R(31, 0x80940000u);
    LFS(1, R(31) - 11788);
    R(4) = rotl32(R(0), 1) & 0x1u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x808F87E8u, hle_fn_2_189A60);
    R(4) = 0x80980000u;
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 27880;
    R(3) = R(29) + 1548;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808F8800u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = (uint32_t)((int32_t)R(30) * 56);
        gm_set_u32(sp + 8, R(3));
        R(4) = R(29) + 1552;
        R(5) = sp + 8;
        R(3) = R(29) + R(0);
        R(6) = 0;
        NV_R(30, (R(3) + 1100));
        R(3) = R(30);
        BL(0x808F882Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) - 11788);
        R(4) = R(30);
        R(3) = R(29) + 1552;
        BL(0x808F883Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    }
}

/* 0x808F8860: (by use) */
static void km_18b0b0(GM_CTX) {
    I2_FN(0x808F8860u);
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    ctx->f[1].u = ctx->f[30].u;
    NV_R(31, (uint32_t)((int32_t)R(4) * 56));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + R(31);
    NV_R(30, (R(3) + 1212));
    R(3) = R(30);
    BL(0x808F88C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30);
    BL(0x808F88CCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 420;
    R(4) = 0;
    BL(0x808F88D8u, hle_fn_80168520);
    ctx->f[1].u = ctx->f[29].u;
    R(4) = R(30);
    R(3) = R(28) + 420;
    BL(0x808F88E8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + R(31);
    ctx->f[1].u = ctx->f[30].u;
    NV_R(30, (R(3) + 1380));
    R(3) = R(30);
    BL(0x808F88FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30);
    BL(0x808F8908u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 1552;
    R(4) = 0;
    BL(0x808F8914u, hle_fn_80168520);
    ctx->f[1].u = ctx->f[29].u;
    R(4) = R(30);
    R(3) = R(28) + 1552;
    BL(0x808F8924u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = 0x80940000u;
    LFS(0, R(3) - 11792);
    if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        R(3) = 0x80430000u;
        R(6) = 0x80980000u;
        R(3) = gm_u32(R(3) - 23956);
        R(5) = R(28) + 1552;
        R(6) = R(6) + 28108;
        R(4) = 25;
        R(7) = 0;
        R(8) = 0;
        BL(0x808F8958u, hle_fn_80103410);
        gm_set_u32(R(28) + 1632, R(3));
    }
    R(3) = gm_u32(R(28) + 1096);
    if (CMPS(R(3), 0) != 0) {
        ctx->f[1].u = ctx->f[29].u;
        R(4) = R(29) - 1;
        ctx->f[2].u = ctx->f[30].u;
        ctx->f[3].u = ctx->f[31].u;
        BL(0x808F897Cu, hle_fn_2_176B60);
    }
}

/* 0x808F89C0: (by use) */
static void km_18b210(GM_CTX) {
    I2_FN(0x808F89C0u);
    NV_R(31, 1);
    NV_R(29, (uint32_t)((int32_t)R(4) * 56));
    NV_R(28, R(3));
    R(3) = R(3) + R(29);
    NV_R(30, (R(3) + 1212));
    R(3) = R(30);
    BL(0x808F8A00u, hle_getUpdateRate__Q23m3d6banm_cFv);
    R(3) = 0x80940000u;
    LFS(0, R(3) - 11792);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), !CR_BIT(ctx, 2))) {
        R(4) = R(28) + R(29);
        R(3) = R(30);
        LFS(31, R(4) + 1252);
        BL(0x808F8A20u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80940000u;
        LFS(0, R(3) - 11776);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x808F8A70: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0xB0) */
static void km_vfB0(GM_CTX) {
    I2_FN(0x808F8A70u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1140);
    R(3) = gm_u32(R(3) + 1064);
    BL(0x808F8A90u, hle_getAnmRate__12dWmBgmSync_cFf);
    R(3) = R(31) + 1100;
    BL(0x808F8A98u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808F8AB0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0xAC) */
static void km_vfAC(GM_CTX) {
    R(3) = 0x80940000u;
    LFS(1, R(3) - 11760);
}

/* 0x808F8AC0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x8C) */
static void km_vf8C(GM_CTX) {
    R(3) = 17;
}

/* 0x808F8AD0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x88) */
static void km_vf88(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 27724;
    LFS(1, R(3) + 48);
}

/* 0x808F8AE0: daWmBossKameck_c::(by use) virtual (vtable 0x80986DE0 + 0x90) */
static void km_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 27724;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F8AF0: the unit's static init */
static void km_sinit(GM_CTX) {
    I2_FN(0x808F8AF0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 27688;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11816));
    R(4) = R(4) - 29744;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 60);
    NV_R(30, (R(30) + 3168));
    LFS(1, R(31) + 64);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 68);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F8B60u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 27724;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 27724, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F8BD0: the unit's static destroy */
static void km_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 27688;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F8BF0: daWmBossLarry_c build (profile WM_BOSS_LARRY, 646): new daWmBossLarry_c */
static void la_build(GM_CTX) {
    I2_FN(0x808F8BF0u);
    R(3) = 1092;
    BL(0x808F8C08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F8C18u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 28532;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F8C40: (by use) */
static void la_18b490(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 646;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 646;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F8C70: daWmBossLarry_c::(by use) virtual (vtable 0x80986F74 + 0x94) */
static void la_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 28488;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 28516);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F8C90: daWmBossLarry_c::(by use) virtual (vtable 0x80986F74 + 0x84) */
static void la_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 28392;
    R(3) = R(3) + 44;
}

/* 0x808F8CA0: daWmBossLarry_c::(by use) virtual (vtable 0x80986F74 + 0x90) */
static void la_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 28392;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F8CB0: daWmBossLarry_c::dtor (vtable 0x80986F74 + 0x48) */
static void la_dtor(GM_CTX) {
    I2_FN(0x808F8CB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F8CDCu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F8CECu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F8D10: the unit's static init */
static void la_sinit(GM_CTX) {
    I2_FN(0x808F8D10u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 28352;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11744));
    R(4) = R(4) - 29200;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3192));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F8D80u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 28392;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 28392, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F8DF0: the unit's static destroy */
static void la_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 28352;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F8E10: daWmBossLemmy_c build (profile WM_BOSS_LEMMY, 650): new daWmBossLemmy_c */
static void le_build(GM_CTX) {
    I2_FN(0x808F8E10u);
    R(3) = 1092;
    BL(0x808F8E28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F8E38u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 28916;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F8E60: (by use) */
static void le_18b6b0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 650;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 650;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F8E90: daWmBossLemmy_c::(by use) virtual (vtable 0x809870F4 + 0x94) */
static void le_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 28872;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 28900);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F8EB0: daWmBossLemmy_c::(by use) virtual (vtable 0x809870F4 + 0x84) */
static void le_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 28768;
    R(3) = R(3) + 44;
}

/* 0x808F8EC0: daWmBossLemmy_c::(by use) virtual (vtable 0x809870F4 + 0x90) */
static void le_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 28768;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F8ED0: daWmBossLemmy_c::dtor (vtable 0x809870F4 + 0x48) */
static void le_dtor(GM_CTX) {
    I2_FN(0x808F8ED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F8EFCu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F8F0Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F8F30: the unit's static init */
static void le_sinit(GM_CTX) {
    I2_FN(0x808F8F30u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 28728;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11696));
    R(4) = R(4) - 28656;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3216));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F8FA0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 28768;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 28768, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F9010: the unit's static destroy */
static void le_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 28728;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F9030: daWmBossLudwig_c build (profile WM_BOSS_LUDWIG, 652): new daWmBossLudwig_c */
static void lu_build(GM_CTX) {
    I2_FN(0x808F9030u);
    R(3) = 1092;
    BL(0x808F9048u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F9058u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 29300;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F9080: (by use) */
static void lu_18b8d0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 652;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 652;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F90B0: daWmBossLudwig_c::(by use) virtual (vtable 0x80987274 + 0x94) */
static void lu_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 29256;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 29284);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F90D0: daWmBossLudwig_c::(by use) virtual (vtable 0x80987274 + 0x84) */
static void lu_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 29152;
    R(3) = R(3) + 44;
}

/* 0x808F90E0: daWmBossLudwig_c::(by use) virtual (vtable 0x80987274 + 0x90) */
static void lu_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 29152;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F90F0: daWmBossLudwig_c::dtor (vtable 0x80987274 + 0x48) */
static void lu_dtor(GM_CTX) {
    I2_FN(0x808F90F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F911Cu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F912Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F9150: the unit's static init */
static void lu_sinit(GM_CTX) {
    I2_FN(0x808F9150u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 29112;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11648));
    R(4) = R(4) - 28112;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3240));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F91C0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 29152;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 29152, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F9230: the unit's static destroy */
static void lu_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 29112;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F9250: daWmBossMorton_c build (profile WM_BOSS_MORTON, 651): new daWmBossMorton_c */
static void mo_build(GM_CTX) {
    I2_FN(0x808F9250u);
    R(3) = 1092;
    BL(0x808F9268u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F9278u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 29676;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F92A0: (by use) */
static void mo_18baf0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 651;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 651;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F92D0: daWmBossMorton_c::(by use) virtual (vtable 0x809873EC + 0x94) */
static void mo_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 29632;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 29660);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F92F0: daWmBossMorton_c::(by use) virtual (vtable 0x809873EC + 0x84) */
static void mo_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 29536;
    R(3) = R(3) + 44;
}

/* 0x808F9300: daWmBossMorton_c::(by use) virtual (vtable 0x809873EC + 0x90) */
static void mo_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 29536;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F9310: daWmBossMorton_c::dtor (vtable 0x809873EC + 0x48) */
static void mo_dtor(GM_CTX) {
    I2_FN(0x808F9310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F933Cu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F934Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F9370: the unit's static init */
static void mo_sinit(GM_CTX) {
    I2_FN(0x808F9370u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 29496;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11600));
    R(4) = R(4) - 27568;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3264));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F93E0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 29536;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 29536, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F9450: the unit's static destroy */
static void mo_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 29496;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F9470: daWmBossRoy_c build (profile WM_BOSS_ROY, 647): new daWmBossRoy_c */
static void ro_build(GM_CTX) {
    I2_FN(0x808F9470u);
    R(3) = 1092;
    BL(0x808F9488u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F9498u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 30048;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F94C0: (by use) */
static void ro_18bd10(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 647;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 647;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F94F0: daWmBossRoy_c::(by use) virtual (vtable 0x80987560 + 0x94) */
static void ro_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 30008;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 30032);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F9510: daWmBossRoy_c::(by use) virtual (vtable 0x80987560 + 0x80) */
static void ro_vf80(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 29908;
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 56);
}

/* 0x808F9520: daWmBossRoy_c::(by use) virtual (vtable 0x80987560 + 0x84) */
static void ro_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 29908;
    R(3) = R(3) + 44;
}

/* 0x808F9530: daWmBossRoy_c::(by use) virtual (vtable 0x80987560 + 0x90) */
static void ro_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 29908;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F9540: daWmBossRoy_c::dtor (vtable 0x80987560 + 0x48) */
static void ro_dtor(GM_CTX) {
    I2_FN(0x808F9540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F956Cu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F957Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F95A0: the unit's static init */
static void ro_sinit(GM_CTX) {
    I2_FN(0x808F95A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 29872;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11552));
    R(4) = R(4) - 27008;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3288));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F9610u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 29908;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 29908, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F9680: the unit's static destroy */
static void ro_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 29872;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F96A0: daWmBossWendy_c build (profile WM_BOSS_WENDY, 648): new daWmBossWendy_c */
static void we_build(GM_CTX) {
    I2_FN(0x808F96A0u);
    R(3) = 1092;
    BL(0x808F96B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808F96C8u, hle_fn_2_187870);
        R(3) = 0x80980000u;
        R(3) = R(3) + 30428;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808F96F0: (by use) */
static void we_18bf40(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(4);
    if (CR_BIT(ctx, 2)) {
        R(3) = 648;
        R(5) = 0;
        R(6) = 0;
        hle_fn_800F29F0(ctx, base);
    } else {
        R(4) = R(3);
        R(3) = 648;
        R(6) = 0;
        R(7) = 0;
        hle_fn_800F2A00(ctx, base);
    }
}

/* 0x808F9720: daWmBossWendy_c::(by use) virtual (vtable 0x809876DC + 0x94) */
static void we_vf94(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 30384;
    gm_set_u32(R(3) + 1080, R(5));
    R(0) = gm_u32(R(4) + 30412);
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x808F9740: daWmBossWendy_c::(by use) virtual (vtable 0x809876DC + 0x84) */
static void we_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 30288;
    R(3) = R(3) + 44;
}

/* 0x808F9750: daWmBossWendy_c::(by use) virtual (vtable 0x809876DC + 0x90) */
static void we_vf90(GM_CTX) {
    R(4) = 0x80980000u;
    R(4) = R(4) + 30288;
    gm_set_u32(R(3) + 1056, R(4));
}

/* 0x808F9760: daWmBossWendy_c::dtor (vtable 0x809876DC + 0x48) */
static void we_dtor(GM_CTX) {
    I2_FN(0x808F9760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x808F978Cu, hle_fn_2_1879C0), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x808F979Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808F97C0: the unit's static init */
static void we_sinit(GM_CTX) {
    I2_FN(0x808F97C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 30248;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11504));
    R(4) = R(4) - 26464;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 32);
    NV_R(30, (R(30) + 3312));
    LFS(1, R(31) + 36);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 40);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808F9830u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80980000u;
        LFS(5, R(31) + 0);
        R(3) = R(4) + 30288;
        LFS(4, R(31) + 4);
        LFS(3, R(31) + 8);
        R(0) = 1;
        LFS(2, R(31) + 12);
        LFS(1, R(31) + 16);
        LFS(0, R(31) + 20);
        STFS(R(4) + 30288, 5);
        STFS(R(3) + 4, 4);
        STFS(R(3) + 8, 3);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 1);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x808F98A0: the unit's static destroy */
static void we_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 30248;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808F98C0: daWmBros_c build (profile WM_BROS, 658): new daWmBros_c */
static void br_build(GM_CTX) {
    I2_FN(0x808F98C0u);
    R(3) = 1972;
    BL(0x808F98D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808F98E0u, hle_fn_2_18C140);
    }
}

/* 0x808F98F0: daWmBros_c::daWmBros_c() */
static void br_ctor(GM_CTX) {
    I2_FN(0x808F98F0u);
    NV_R(30, R(3));
    BL(0x808F990Cu, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(30) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808F9920u, hle_fn_800F6F40);
    R(4) = 0x80980000u;
    R(3) = R(30) + 1768;
    R(4) = R(4) + 31024;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808F9934u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(30) + 1796;
    BL(0x808F993Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = 0x80330000u;
    NV_R(31, 0);
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 1860, R(3));
    R(3) = R(30) + 1872;
    gm_set_u32(R(30) + 1864, R(31));
    gm_set_u32(R(30) + 1868, R(31));
    BL(0x808F995Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    R(4) = 0x80860000u;
    R(3) = R(3) - 27320;
    R(5) = 0x807C0000u;
    gm_set_u32(R(30) + 1860, R(3));
    R(3) = R(30) + 1904;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    gm_set_u32(R(30) + 1900, R(31));
    R(6) = 56;
    R(7) = 1;
    BL(0x808F998Cu, __construct_array_802DC9A0);
    R(3) = R(30);
}

/* 0x808F99B0: daWmBros_c::dtor (vtable 0x80987930 + 0x48) */
static void br_dtor(GM_CTX) {
    I2_FN(0x808F99B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 1904;
        BL(0x808F99ECu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1860;
        R(4) = (uint32_t)-1;
        BL(0x808F99F8u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1796;
        R(4) = (uint32_t)-1;
        BL(0x808F9A04u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1768;
        R(4) = (uint32_t)-1;
        BL(0x808F9A10u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808F9A1Cu, hle_fn_800F74A0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808F9A2Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808F9A50: daWmBros_c::create (vtable 0x80987930 + 0x8) */
static void br_create(GM_CTX) {
    I2_FN(0x808F9A50u);
    NV_R(31, R(3));
    BL(0x808F9A68u, hle_fn_2_18C3E0);
    R(3) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(0, R(3) - 11332);
    R(4) = 0x80940000u;
    LFS(2, R(31) + 176);
    R(4) = R(4) - 11440;
    LFS(1, R(31) + 180);
    R(3) = R(31);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    gm_set_u32(R(31) + 1728, R(4));
    BL(0x808F9AA0u, hle_fn_2_18C5B0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F9AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808F9AD0: daWmBros_c::draw (vtable 0x80987930 + 0x2C) */
static void br_draw(GM_CTX) {
    I2_FN(0x808F9AD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1796);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1796;
    { ctx->lr = 0x808F9AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808F9B04u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808F9B20: daWmBros_c::doDelete (vtable 0x80987930 + 0x14) */
static void br_doDelete(GM_CTX) {
    I2_FN(0x808F9B20u);
    NV_R(31, R(3));
    BL(0x808F9B38u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1788);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1904);
        R(3) = R(31) + 1904;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F9B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1796);
        R(3) = R(31) + 1796;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808F9B6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808F9B90: (by use) */
static void br_18c3e0(GM_CTX) {
    I2_FN(0x808F9B90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(27, 0x80940000u);
    NV_R(28, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(25, R(3));
    NV_R(27, (R(27) - 11456));
    NV_R(28, (R(28) + 30608));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1768;
    BL(0x808F9BD4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 356;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 372;
    R(3) = R(3) + 4;
    BL(0x808F9BECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(28) + 372;
    BL(0x808F9BFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(25) + 1796;
    R(4) = sp + 8;
    R(5) = R(25) + 1768;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808F9C20u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(28) + 340);
    NV_R(26, (R(25) + 1904));
    NV_R(31, (R(27) + 16));
    R(3) = sp + 28;
    NV_R(30, 0);
    BL(0x808F9C38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(26);
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(29));
    R(6) = R(25) + 1768;
    R(7) = 0;
    BL(0x808F9C58u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u8(R(25) + 1956, R(30));
    R(3) = R(26);
    LFS(1, R(31) + 100);
    BL(0x808F9C68u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(28) + 352);
    R(3) = sp + 28;
    BL(0x808F9C74u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(25) + 1860;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(29));
    R(6) = R(25) + 1768;
    R(7) = 0;
    R(8) = 1;
    BL(0x808F9C98u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(25) + 1860;
    R(4) = 1;
    R(5) = 0;
    BL(0x808F9CA8u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, R(27) + 128);
    R(3) = R(25) + 1860;
    R(4) = 0;
    BL(0x808F9CB8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(27) + 132);
    R(3) = R(25) + 1860;
    R(4) = 0;
    BL(0x808F9CC8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(12) = gm_u32(R(25) + 1796);
    R(3) = R(25) + 1796;
    R(4) = R(26);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F9CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(25) + 1796);
    R(3) = R(25) + 1796;
    R(4) = R(25) + 1860;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808F9CF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(25) + 1796;
    BL(0x808F9D00u, hle_fn_800F2A30);
    R(3) = R(25) + 1768;
    BL(0x808F9D08u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(28) + 380;
    R(3) = R(25);
    R(6) = R(4);
    R(5) = R(28) + 400;
    R(7) = 1;
    BL(0x808F9D20u, hle_fn_800F6710);
    R(11) = sp + 64;
}

/* 0x808F9D40: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xC8) */
static void br_vfC8(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(5) = R(5) - 11440;
    LFS(1, R(4) - 11320);
    LFS(2, R(5) + 12);
    R(4) = R(3) + 1796;
    LFS(3, R(5) + 8);
    hle_fn_800F8820(ctx, base);
}

/* 0x808F9D60: (by use) */
static void br_18c5b0(GM_CTX) {
    I2_FN(0x808F9D60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) >= 0 && CMPS(R(0), 1) <= 0) {
        R(4) = 0x80980000u;
        R(5) = 22;
        R(4) = R(4) + 30840;
        R(6) = 1;
        BL(0x808F9D9Cu, hle_fn_800F7560);
    }
    R(3) = R(31);
    BL(0x808F9DA4u, hle_fn_800F78E0);
}

/* 0x808F9DC0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x7C) */
static void br_vf7C(GM_CTX) {
    I2_FN(0x808F9DC0u);
    R(4) = 0x80940000u;
    LFS(1, R(4) - 11440);
    NV_R(31, R(3));
    BL(0x808F9DE0u, hle_fn_800F7CA0);
    R(0) = gm_u32(R(31) + 1760);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23956);
        R(4) = 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x808F9E08u, hle_fn_80103420);
        gm_set_u32(R(31) + 1760, R(3));
    }
}

/* 0x808F9E20: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x80) */
static void br_vf80(GM_CTX) {
    I2_FN(0x808F9E20u);
    NV_R(30, R(3));
    BL(0x808F9E3Cu, hle_fn_800F7DA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(30);
        BL(0x808F9E50u, hle_fn_800F8AD0);
        R(3) = R(30);
        BL(0x808F9E58u, hle_fn_800F8A80);
    }
    R(3) = R(31);
}

/* 0x808F9E80: daWmBros_c::processCutsceneCommand (vtable 0x80987930 + 0x60) */
static void br_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808F9E80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x808F9EA0u, hle_fn_800F8230);
    if (CMPS(R(3), 0) == 0 && CMPS(R(31), -1) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 313, R(0));
    }
}

/* 0x808F9ED0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xC0) */
static void br_vfC0(GM_CTX) {
    I2_FN(0x808F9ED0u);
    NV_R(31, 0x80980000u);
    NV_R(31, (R(31) + 30840));
    NV_R(28, 0);
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x80320000u;
    R(3) = R(3) - 16644;
    R(0) = rotl32(R(0), 30) & 0x3Cu;
    NV_R(29, gm_u32(R(3) + R(0)));
    for (;;) {
        NV_R(30, gm_u32(R(31) + 0));
        R(3) = R(30);
        BL(0x808F9F18u, strlen_802DC69C);
        R(5) = R(3);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x808F9F28u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            return;
        } else {
            NV_R(28, (R(28) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPS(R(28), 22) >= 0) {
                R(3) = (uint32_t)-1;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808F9F70: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xC4) */
static void br_vfC4(GM_CTX) {
    I2_FN(0x808F9F70u);
    R(3) = 0x80980000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + 30840;
    NV_R(31, 0x80320000u);
    NV_R(31, (R(31) - 16644));
    NV_R(28, 0);
    NV_R(29, gm_u32(R(3) + R(0)));
    for (;;) {
        NV_R(30, gm_u32(R(31) + 0));
        R(3) = R(30);
        BL(0x808F9FB4u, strlen_802DC69C);
        R(5) = R(3);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x808F9FC4u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(28);
            return;
        } else {
            NV_R(28, (R(28) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPS(R(28), 9) >= 0) {
                R(3) = (uint32_t)-1;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808FA010: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x78) */
static void br_vf78(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 11440;
    LFS(1, R(3) + 16);
}

/* 0x808FA020: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x8C) */
static void br_vf8C(GM_CTX) {
    I2_FN(0x808FA020u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(4) = 0x80940000u;
    R(6) = R(6) - 11440;
    LFS(0, R(4) - 11316);
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(2, R(6) + 80);
    R(5) = R(6) + 56;
    LFS(3, R(3) + 176);
    LFS(1, R(3) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(3, R(3) + 180);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    STFS(sp + 16, 3);
    LFS(1, R(6) + 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    BL(0x808FA078u, hle_fn_800F85F0);
    R(0) = 1;
    gm_set_u8(R(31) + 1968, R(0));
}

/* 0x808FA0A0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x90) */
static void br_vf90(GM_CTX) {
    R(4) = 2000;
    hle_fn_800F8680(ctx, base);
}

/* 0x808FA0B0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x84) */
static void br_vf84(GM_CTX) {
    I2_FN(0x808FA0B0u);
    NV_R(31, R(3));
    BL(0x808FA0C8u, hle_fn_800F84C0);
    R(0) = 1;
    gm_set_u32(R(31) + 1736, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 1740, R(0));
    gm_set_u8(R(31) + 1968, R(0));
    BL(0x808FA0E0u, hle_fn_800F8AD0);
}

/* 0x808FA100: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0x88) */
static void br_vf88(GM_CTX) {
    I2_FN(0x808FA100u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x808FA12Cu, hle_fn_800F8540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1740);
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(30);
                            BL(0x808FA348u, hle_fn_800F7AB0);
                            NV_R(31, 1);
                        }
                    } else {
                        NV_R(29, 0x80940000u);
                        R(3) = R(30);
                        LFS(0, R(29) - 11440);
                        STFS(R(30) + 268, 0);
                        BL(0x808FA2D0u, fn_8006CC00);
                        R(3) = R(30);
                        BL(0x808FA2D8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                        R(4) = 0x80430000u;
                        R(3) = R(30);
                        R(7) = gm_u32(R(4) - 24160);
                        R(4) = R(30) + 172;
                        R(5) = sp + 20;
                        R(6) = (uint32_t)-1;
                        LFS(0, R(7) + 180);
                        LFS(1, R(7) + 176);
                        LFS(2, R(7) + 172);
                        STFS(sp + 20, 2);
                        STFS(sp + 24, 1);
                        STFS(sp + 28, 0);
                        BL(0x808FA30Cu, hle_fn_800F6CD0);
                        R(3) = sp + 20;
                        R(4) = R(30) + 172;
                        BL(0x808FA318u, fn_801C1650);
                        BL(0x808FA31Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        R(3) = R(29) - 11440;
                        LFS(0, R(3) + 32);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = R(30);
                            BL(0x808FA334u, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x808FA264u, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(5) = R(30) + 172;
                        R(3) = gm_u32(R(3) - 23956);
                        R(4) = 12;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x808FA288u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(3) = gm_u32(R(30) + 1736);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            R(3) = 2;
                            gm_set_u32(R(30) + 1740, R(3));
                            gm_set_u32(R(30) + 1736, R(0));
                        } else {
                            R(3) = R(30);
                            BL(0x808FA2B0u, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                }
            } else {
                R(0) = gm_u32(R(30) + 1756);
                if (CMPS(R(0), 0) < 0) {
                    R(3) = 0x80430000u;
                    R(5) = R(30) + 172;
                    R(3) = gm_u32(R(3) - 23940);
                    R(4) = 100;
                    R(6) = 1;
                    BL(0x808FA1C4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) + 1756);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1756, R(0));
                }
                R(6) = 0x80940000u;
                R(7) = 0x80370000u;
                R(6) = R(6) - 11440;
                R(3) = R(30);
                LFS(1, R(6) + 48);
                R(4) = R(30) + 172;
                LFS(3, R(6) + 4);
                R(7) = R(7) + 32224;
                LFS(0, R(6) + 52);
                R(5) = 0;
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[3].d);
                LFS(1, R(6) + 40);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
                R(6) = 20;
                BL(0x808FA20Cu, hle_fn_800F69F0);
                R(3) = 0x80430000u;
                LFS(0, R(30) + 180);
                R(5) = gm_u32(R(3) - 24160);
                R(3) = R(30);
                LFS(2, R(30) + 176);
                R(4) = sp + 8;
                LFS(4, R(5) + 180);
                LFS(3, R(5) + 176);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d - ctx->f[0].d);
                LFS(1, R(5) + 172);
                LFS(0, R(30) + 172);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                STFS(sp + 12, 2);
                STFS(sp + 8, 0);
                STFS(sp + 16, 4);
                BL(0x808FA250u, hle_fn_800F6410);
                R(0) = 3;
                gm_set_u32(R(30) + 1740, R(0));
            }
        } else {
            R(3) = R(30) + 1904;
            BL(0x808FA16Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
            NV_R(29, 0x80940000u);
            R(3) = R(30) + 1904;
            NV_R(29, (R(29) - 11440));
            LFS(0, R(29) + 28);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].u = ctx->f[31].u;
            BL(0x808FA188u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 24);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
                gm_set_u32(R(30) + 1740, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* 0x808FA380: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xA0) */
static void br_vfA0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1748);
    R(5) = 10;
    R(4) = 800;
    gm_set_u32(R(3) + 1724, R(5));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u16(R(3) + 1960, R(4));
    gm_set_u32(R(3) + 1964, R(0));
    hle_fn_800F8AD0(ctx, base);
}

/* 0x808FA3A0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xA4) */
static void br_vfA4(GM_CTX) {
    I2_FN(0x808FA3A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1724);
    if (CMPS(R(0), 0) > 0) {
        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1960);
        R(5) = 1;
        BL(0x808FA3CCu, hle_fn_800F64C0);
        R(3) = gm_u32(R(31) + 1724);
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1724, R(0));
    } else {
        R(0) = gm_u32(R(3) + 1964);
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 1964, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        } else {
            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1960);
            R(4) = 10;
            gm_set_u32(R(3) + 1724, R(4));
            R(0) = (uint32_t)-(int32_t)R(0);
            gm_set_u16(R(3) + 1960, R(0));
        }
    }
    R(3) = 0;
}

/* 0x808FA420: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xB0) */
static void br_vfB0(GM_CTX) {
    R(3) = (uint32_t)-8000;
}

/* 0x808FA430: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xB4) */
static void br_vfB4(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 11440;
    LFS(1, R(3) + 84);
}

/* 0x808FA440: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xB8) */
static void br_vfB8(GM_CTX) {
    R(3) = R(3) + 1904;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x808FA450: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xCC) */
static void br_vfCC(GM_CTX) {
}

/* 0x808FA460: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xD4) */
static void br_vfD4(GM_CTX) {
    I2_FN(0x808FA460u);
    R(4) = 0;
    NV_R(29, R(3));
    R(3) = 658;
    BL(0x808FA488u, hle_fn_8006C500);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x808FA494u, hle_fn_800F8B80);
    NV_R(30, R(3));
    for (;;) {
        if (CMPS(R(31), 0) != 0) {
            GM_LOOP();
            if (CMPU(R(31), R(29)) != 0) {
                R(3) = R(31);
                BL(0x808FA4ACu, hle_fn_800F8B80);
                R(3) = R(30) &R(3);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                NV_R(30, rotl32(R(0), 1) & 0x1u);
            }
            R(4) = R(31);
            R(3) = 658;
            BL(0x808FA4C8u, hle_fn_8006C500);
            NV_R(31, R(3));
            continue;
        }
        break;
    }
    R(3) = R(30);
}

/* 0x808FA500: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xD8) */
static void br_vfD8(GM_CTX) {
    I2_FN(0x808FA500u);
    R(4) = 0x809A0000u;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 3352);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(4) + 3352, R(0));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FA544u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, (uint32_t)(int16_t)R(3));
        R(3) = 100;
        BL(0x808FA550u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(31) - R(3);
        R(3) = R(31) | ~R(3);
        R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
        R(0) = R(3) - R(0);
        NV_R(31, rotl32(R(0), 1) & 0x1u);
    } else {
        R(3) = 658;
        R(4) = 0;
        BL(0x808FA574u, hle_fn_8006C500);
        for (;;) {
            if (CMPS(R(3), 0) != 0) {
                GM_LOOP();
                if (CMPU(R(3), R(30)) != 0 && (R(4) = gm_u32(R(30) + 1676), R(0) = gm_u32(R(3) + 1676), CMPS(R(4), R(0)) != 0)) {
                    NV_R(31, 1);
                }
                R(4) = R(3);
                R(3) = 658;
                BL(0x808FA5A0u, hle_fn_8006C500);
                continue;
            }
            break;
        }
    }
    R(0) = gm_u32(R(30) + 1732);
    R(3) = 0;
    if (CMPS(R(0), 4) == 0 && CMPS(R(31), 0) != 0) {
        R(3) = 1;
    }
}

/* 0x808FA5E0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xE0) */
static void br_vfE0(GM_CTX) {
    R(3) = 50;
}

/* 0x808FA5F0: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xF0) */
static void br_vfF0(GM_CTX) {
    I2_FN(0x808FA5F0u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1944);
    R(3) = gm_u32(R(3) + 1744);
    BL(0x808FA610u, hle_getAnmRate__12dWmBgmSync_cFf);
    R(3) = R(31) + 1904;
    BL(0x808FA618u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x808FA630: (by use) */
static void br_18ce80(GM_CTX) {
    R(5) = 0x80980000u;
    R(0) = 11;
    R(6) = 0;
    R(5) = R(5) + 30840;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {                                  /* (the table's names, two a pass: the r3-th starting with 'F') */
        R(4) = gm_u32(R(5) + 0);
        R(0) = gm_u8(R(4) + 0);
        if (CMPS(R(0), 70) == 0) R(3) = R(3) - 1;
        if (CMPS(R(3), 0) < 0) break;
        R(4) = gm_u32(R(5) + 4);
        R(6) = R(6) + 1;
        R(0) = gm_u8(R(4) + 0);
        if (CMPS(R(0), 70) == 0) R(3) = R(3) - 1;
        if (CMPS(R(3), 0) < 0) break;
        R(5) = R(5) + 8;
        R(6) = R(6) + 1;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = 0x80980000u;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + 30840;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x808FA6B0: (by use) */
static void br_18cf00(GM_CTX) {
    I2_FN(0x808FA6B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80980000u);
    NV_R(27, R(3));
    NV_R(31, (R(31) + 30840));
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        NV_R(30, gm_u32(R(31) + 0));
        R(4) = R(27);
        R(5) = 4;
        R(3) = R(30);
        BL(0x808FA6ECu, hle_strncmp);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(30) + 0);
            if (CMPS(R(0), 70) == 0) {
                NV_R(29, (R(29) + 1));
            }
            NV_R(28, (R(28) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPU(R(28), 0x16u) < 0) {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x808FA730: (by use) */
static void br_18cf80(GM_CTX) {
    I2_FN(0x808FA730u);
    R(4) = 0x80430000u;
    NV_R(31, gm_u32(R(4) - 24180));
    BL(0x808FA74Cu, hle_fn_2_18CE80);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x808FA758u, hle_fn_801002C0);
}

/* 0x808FA770: (by use) */
static void br_18cfc0(GM_CTX) {
    I2_FN(0x808FA770u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x808FA790u, hle_fn_2_18CF80);
    if (CMPS(R(3), R(31)) == 0) {
        R(3) = 1;
    } else {
        R(4) = 0x80430000u;
        R(3) = 0x10000u;
        R(5) = gm_u32(R(4) - 24180);
        R(0) = R(3) + 25880;
        R(4) = R(31);
        R(3) = gm_u32(R(5) + 13196);
        R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(5) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808FA7C8u, hle_fn_800F56B0);
        BL(0x808FA7CCu, hle_fn_2_18CF00);
        if (CMPS(R(3), 6) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) - R(30);
            BL(0x808FA7E4u, abs_802DE514);
            if (CMPS(R(3), 2) >= 0 && CMPS(R(3), 5) != 0) {
                R(3) = 0;
            } else {
                R(3) = 1;
            }
        }
    }
}

/* 0x808FA820: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xE8) */
static void br_vfE8(GM_CTX) {
    R(3) = 0;
}

/* 0x808FA830: daWmBros_c::(by use) virtual (vtable 0x80987930 + 0xEC) */
static void br_vfEC(GM_CTX) {
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u8(R(3) + 3352, R(0));
}

/* 0x808FA840: the unit's static init */
static void br_sinit(GM_CTX) {
    I2_FN(0x808FA840u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 11456;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 144);
    R(6) = R(6) + 30624;
    LFS(1, R(5) + 148);
    LFS(0, R(5) + 152);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 22320;
    R(5) = R(5) + 3336;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FA8A4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3348, R(0));
}

/* 0x808FA8D0: the unit's static destroy */
static void br_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 30624;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808FA8F0: daWmCsW3Palm_c build (profile WM_CS_W3_PALM, 668): new daWmCsW3Palm_c */
static void pa_build(GM_CTX) {
    I2_FN(0x808FA8F0u);
    R(3) = 504;
    BL(0x808FA904u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FA910u, hle_fn_2_18D170);
    }
}

/* 0x808FA920: daWmCsW3Palm_c::daWmCsW3Palm_c() */
static void pa_ctor(GM_CTX) {
    I2_FN(0x808FA920u);
    NV_R(30, R(3));
    BL(0x808FA93Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 31400;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808FA958u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(30) + 424, R(0));
    R(3) = R(30) + 428;
    BL(0x808FA968u, hle_fn_8016A2F0);
    NV_R(31, (R(30) + 440));
    R(3) = R(31);
    BL(0x808FA974u, hle___ct__Q23m3d6fanm_cFv);
    R(4) = 0x80950000u;
    R(3) = R(30);
    R(4) = R(4) + 5416;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x808FA9A0: daWmCsW3Palm_c::dtor (vtable 0x80987AA8 + 0x48) */
static void pa_dtor(GM_CTX) {
    I2_FN(0x808FA9A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 500);
        R(4) = 0x80980000u;
        R(4) = R(4) + 31400;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808FA9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x1B8u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808FAA08u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808FAA14u, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808FAA20u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808FAA38u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808FAA44u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808FAA50u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808FAA60u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808FAA80: daWmCsW3Palm_c::create (vtable 0x80987AA8 + 0x8) */
static void pa_create(GM_CTX) {
    I2_FN(0x808FAA80u);
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x808FAA9Cu, __nw__FUl_802B9210);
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
    gm_set_u32(R(31) + 500, R(3));
    R(4) = 0x80940000u;
    R(5) = R(4) - 11296;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) - 11296);
    gm_set_u32(R(3) + 24, R(5));
    R(4) = R(4) - 1;
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(0));
    R(3) = R(31);
    BL(0x808FAAF8u, hle_fn_2_18D440);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 11292);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808FAB24u, hle_fn_2_18D5F0);
    R(3) = 1;
}

/* 0x808FAB40: daWmCsW3Palm_c::execute (vtable 0x80987AA8 + 0x20) */
static void pa_execute(GM_CTX) {
    I2_FN(0x808FAB40u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 500);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FAB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u8(R(31) + 313, R(0));
    R(3) = R(31);
    BL(0x808FAB78u, hle_fn_2_18D6A0);
    R(3) = R(31);
    BL(0x808FAB80u, hle_fn_2_18D5F0);
    R(12) = gm_u32(R(31) + 428);
    R(3) = R(31) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FAB94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FABB0: daWmCsW3Palm_c::draw (vtable 0x80987AA8 + 0x2C) */
static void pa_draw(GM_CTX) {
    I2_FN(0x808FABB0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FABCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FABE0: daWmCsW3Palm_c::doDelete (vtable 0x80987AA8 + 0x14) */
static void pa_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808FABF0: (by use) */
static void pa_18d440(GM_CTX) {
    I2_FN(0x808FABF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80980000u);
    NV_R(30, (R(30) + 31296));
    NV_R(29, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808FAC30u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(31, 0x80430000u);
    R(0) = 0;
    R(5) = gm_u8(R(31) - 23987);
    gm_set_u32(sp + 20, R(0));
    if (CMPU(R(5), 0x1u) == 0) {
        R(3) = sp + 24;
        R(4) = R(30) + 64;
        R(5) = R(5) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x808FAC5Cu, sprintf_802E17DC);
        R(3) = 0x80430000u;
        R(5) = R(30) + 72;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = sp + 24;
        R(3) = R(3) + 4;
        BL(0x808FAC74u, hle__Z19RetrieveFileFromArcPvPcS0_);
        R(5) = gm_u8(R(31) - 23987);
        R(4) = R(30) + 88;
        gm_set_u32(sp + 20, R(3));
        R(3) = sp + 24;
        R(5) = R(5) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x808FAC90u, sprintf_802E17DC);
        R(3) = sp + 20;
        R(4) = sp + 24;
        BL(0x808FAC9Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, R(3));
    } else {
        R(3) = sp + 24;
        R(4) = R(30) + 88;
        R(5) = R(5) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x808FACB8u, sprintf_802E17DC);
        R(3) = 0x80430000u;
        R(5) = R(30) + 72;
        R(3) = gm_u32(R(3) - 24520);
        R(4) = sp + 24;
        R(3) = R(3) + 4;
        BL(0x808FACD0u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(sp + 20, R(3));
        R(3) = sp + 20;
        R(4) = sp + 24;
        BL(0x808FACE0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, R(3));
    }
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29) + 428;
    R(4) = sp + 8;
    R(5) = R(29) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FAD04u, hle_fn_8016A3A0);
    R(3) = R(29) + 428;
    BL(0x808FAD0Cu, fn_800F2A10);
    R(3) = sp + 20;
    R(4) = sp + 24;
    BL(0x808FAD18u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 440;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 396;
    R(7) = 0;
    BL(0x808FAD38u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = 0x80940000u;
    R(0) = 0;
    gm_set_u8(R(29) + 492, R(0));
    R(3) = R(29) + 440;
    LFS(1, R(4) - 11288);
    BL(0x808FAD50u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(29) + 440;
    LFS(1, R(4) - 11284);
    BL(0x808FAD60u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(29) + 428);
    R(3) = R(29) + 428;
    R(4) = R(29) + 440;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FAD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 396;
    BL(0x808FAD80u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808FADA0: (by use) */
static void pa_18d5f0(GM_CTX) {
    I2_FN(0x808FADA0u);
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
    BL(0x808FADECu, PSMTXTrans_801C0BD0);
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
    BL(0x808FAE18u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808FAE24u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808FAE30u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808FAE3Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808FAE50: (by use) */
static void pa_18d6a0(GM_CTX) {
    I2_FN(0x808FAE50u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 500);
    R(0) = gm_u8(R(4) + 12);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(3) + 480);
        R(3) = R(4);
        BL(0x808FAE80u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(31) + 440;
        BL(0x808FAE88u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x808FAEA0: the unit's static init */
static void pa_sinit(GM_CTX) {
    I2_FN(0x808FAEA0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 11296;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 16);
    R(6) = R(6) + 31312;
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 24);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 20688;
    R(5) = R(5) + 3360;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FAF04u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3372, R(0));
}

/* 0x808FAF30: the unit's static destroy */
static void pa_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 31312;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808FAF50: daWmDirector_c build (profile WM_DIRECTOR, 664): new daWmDirector_c */
static void di_build(GM_CTX) {
    I2_FN(0x808FAF50u);
    R(3) = 468;
    BL(0x808FAF64u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FAF70u, hle_fn_2_18D7D0);
    }
}

/* 0x808FAF80: daWmDirector_c::daWmDirector_c() */
static void di_ctor(GM_CTX) {
    I2_FN(0x808FAF80u);
    NV_R(31, R(3));
    BL(0x808FAF98u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 32456;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808FAFACu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u8(R(31) + 464, R(0));
    R(3) = R(31);
}

/* 0x808FAFD0: daWmDirector_c::dtor (vtable 0x80987EC8 + 0x48) */
static void di_dtor(GM_CTX) {
    I2_FN(0x808FAFD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x80980000u;
        R(4) = R(4) + 32456;
        gm_set_u32(R(3) + 96, R(4));
        R(3) = gm_u32(R(3) + 448);
        BL(0x808FB008u, fn_80014A20);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808FB014u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808FB028u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808FB034u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808FB040u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808FB050u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808FB070: daWmDirector_c::create (vtable 0x80987EC8 + 0x8) */
static void di_create(GM_CTX) {
    I2_FN(0x808FB070u);
    NV_R(31, R(3));
    BL(0x808FB088u, hle_fn_2_18DA60);
    R(0) = 0;
    gm_set_u8(R(31) + 424, R(0));
    R(3) = 1;
}

/* 0x808FB0B0: daWmDirector_c::execute (vtable 0x80987EC8 + 0x20) */
static void di_execute(GM_CTX) {
    I2_FN(0x808FB0B0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808FB0D8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FB0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 428);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 428, R(0));
    } else {
        if (CR_BIT(ctx, 2) && (R(0) = gm_u8(R(30) + 424), CMPU(R(0), 0x1u) == 0)) {
            R(3) = 0x80430000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) - 24708);
            R(0) = 0;
            gm_set_u8(R(3) + 916, R(4));
            gm_set_u8(R(30) + 424, R(0));
        }
    }
    R(3) = 1;
}

/* 0x808FB150: daWmDirector_c::draw (vtable 0x80987EC8 + 0x2C) */
static void di_draw(GM_CTX) {
    I2_FN(0x808FB150u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 424);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(3) + 448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FB184u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(0) = gm_u8(R(3) + 916);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(31) + 448);
        R(3) = gm_u32(R(31) + 452);
        R(0) = gm_u32(R(4) + 8);
        gm_set_u32(R(3) + 8, R(0));
        R(3) = gm_u32(R(31) + 452);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FB1BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 444);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x808FB1DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x808FB200: daWmDirector_c::doDelete (vtable 0x80987EC8 + 0x14) */
static void di_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808FB210: (by use) */
static void di_18da60(GM_CTX) {
    I2_FN(0x808FB210u);
    R(6) = 0x80980000u;
    R(4) = 0x80430000u;
    R(6) = R(6) + 31732;
    R(7) = 32;
    R(8) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) - 20976);
    R(4) = (uint32_t)-1;
    BL(0x808FB24Cu, hle_fn_8016A960);
    R(3) = 12;
    BL(0x808FB254u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FB260u, fn_80014970);
    }
    gm_set_u32(R(30) + 448, R(3));
    R(4) = R(30) + 392;
    R(5) = (uint32_t)-1;
    R(6) = 130;
    BL(0x808FB274u, fn_80014A30);
    R(3) = 12;
    BL(0x808FB27Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FB288u, fn_80014B30);
    }
    gm_set_u32(R(30) + 452, R(3));
    R(4) = R(30) + 392;
    BL(0x808FB294u, fn_80014BE0);
    R(3) = 8;
    BL(0x808FB29Cu, __nw__FUl_802B9210);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x808FB2ACu, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = 0x80310000u;
        R(3) = R(3) + 5676;
        gm_set_u32(R(31) + 0, R(3));
    }
    gm_set_u32(R(30) + 444, R(31));
    R(3) = R(31);
    R(4) = R(30) + 392;
    R(5) = (uint32_t)-1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 128;
    R(7) = (uint32_t)-1;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FB2E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 392;
    BL(0x808FB2E8u, hle_fn_8016A9B0);
}

/* 0x808FB300: daWmDirector_c::processCutsceneCommand (vtable 0x80987EC8 + 0x60) */
static void di_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808FB300u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(30, R(3));
    NV_R(31, R(4));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0 && (NV_R(28, 0x80430000u), cr_cmp_u(ctx, 0, R(4), 0xA8u), NV_R(27, gm_u32(R(28) - 24148)), !CR_BIT(ctx, 1))) {
            R(5) = 0x80980000u;
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(5) = R(5) + 31760;
            R(5) = gm_u32(R(5) + R(0));
            ctx->ctr = R(5);
            switch (ctx->ctr) {
            case 0x808FB354u:
                R(3) = 0x809A0000u;
                R(3) = gm_u32(R(3) + 9112);
                BL(0x808FB360u, hle_fn_2_1C3A20);
                break;
            case 0x808FB364u:
                BL(0x808FB368u, hle_fn_800FC810);
                if (CMPS(R(3), 0) == 0 && (BL(0x808FB374u, hle_fn_800FC830), CMPS(R(3), 0) == 0)) {
                    R(3) = R(27);
                    BL(0x808FB384u, hle_fn_80101630);
                    gm_set_u32(R(30) + 420, R(3));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(30) + 420, R(0));
                }
                break;
            case 0x808FB398u:
                BL(0x808FB39Cu, hle_fn_800FCB50);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    BL(0x808FB3ACu, hle_fn_80101630);
                    gm_set_u32(R(30) + 420, R(3));
                } else {
                    R(0) = 0;
                    gm_set_u32(R(30) + 420, R(0));
                }
                break;
            case 0x808FB3C0u:
                R(3) = R(27);
                BL(0x808FB3C8u, hle_fn_80101630);
                gm_set_u32(R(30) + 420, R(3));
                break;
            case 0x808FB3D0u:
                R(3) = 0x80430000u;
                R(0) = 0;
                gm_set_u8(R(3) - 30916, R(0));
                R(3) = R(27);
                BL(0x808FB3E4u, hle_fn_80101630);
                BL(0x808FB3E8u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                R(3) = 60;
                BL(0x808FB3F0u, startFadeIn__8dFader_cFUs_800B0A20);
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                R(4) = gm_u32(R(4) - 24160);
                BL(0x808FB400u, hle_fn_80100D90);
                R(3) = 0x80430000u;
                LFS(0, sp + 16);
                R(3) = gm_u32(R(3) - 25552);
                R(0) = 1;
                STFS(R(3) + 436, 0);
                LFS(0, sp + 20);
                STFS(R(3) + 440, 0);
                gm_set_u8(R(3) + 450, R(0));
                break;
            case 0x808FB424u:
                R(3) = 0x80430000u;
                R(0) = 0;
                gm_set_u8(R(3) - 30916, R(0));
                R(3) = R(27);
                BL(0x808FB438u, hle_fn_80101630);
                BL(0x808FB43Cu, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                R(3) = 60;
                BL(0x808FB444u, startFadeIn__8dFader_cFUs_800B0A20);
                R(3) = 0x80430000u;
                R(4) = 0x80940000u;
                R(3) = gm_u32(R(3) - 25552);
                R(0) = 1;
                LFS(0, R(4) - 11256);
                STFS(R(3) + 436, 0);
                STFS(R(3) + 440, 0);
                STFS(sp + 8, 0);
                STFS(sp + 12, 0);
                gm_set_u8(R(3) + 450, R(0));
                break;
            case 0x808FB470u:
                R(3) = 0x80430000u;
                R(0) = 0;
                gm_set_u8(R(3) - 30916, R(0));
                R(3) = R(27);
                BL(0x808FB484u, hle_fn_80101630);
                R(4) = R(3);
                R(3) = R(30);
                BL(0x808FB490u, hle_fn_2_18E7B0);
                BL(0x808FB494u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                R(3) = 60;
                BL(0x808FB49Cu, startFadeOut__8dFader_cFUs_800B0A90);
                break;
            case 0x808FB4A0u:
                R(3) = 0x80430000u;
                R(0) = 0;
                gm_set_u8(R(3) - 30916, R(0));
                R(3) = R(27);
                BL(0x808FB4B4u, hle_fn_80101630);
                R(4) = R(3);
                R(3) = R(30);
                BL(0x808FB4C0u, hle_fn_2_18E7B0);
                BL(0x808FB4C4u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                R(3) = 60;
                BL(0x808FB4CCu, startFadeOut__8dFader_cFUs_800B0A90);
                break;
            case 0x808FB4D0u:
                BL(0x808FB4D4u, hle_fn_2_18E590);
                break;
            case 0x808FB4D8u:
                R(3) = 7;
                BL(0x808FB4E0u, hle_fn_800FC970);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(30);
                    BL(0x808FB4F0u, hle_fn_2_18E6A0);
                } else {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808FB508u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                break;
            case 0x808FB50Cu:
                R(4) = 0x80430000u;
                R(4) = gm_u32(R(4) - 24708);
                R(0) = gm_u32(R(4) + 84);
                if (CMPS(R(0), 21) != 0 && CMPS(R(0), 23) != 0 && CMPS(R(0), 37) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808FB540u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(3) = R(30);
                    BL(0x808FB54Cu, hle_fn_2_18EA20);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(30);
                        BL(0x808FB55Cu, hle_fn_2_18E6A0);
                    } else {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808FB574u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
                break;
            case 0x808FB578u:
                R(3) = 0x80430000u;
                R(4) = (uint32_t)-1;
                R(3) = gm_u32(R(3) - 24512);
                BL(0x808FB588u, hle_getSaveGame__10dSaveMng_cFSc);
                R(4) = 0x80430000u;
                R(5) = 1;
                R(4) = gm_u8(R(4) - 23987);
                BL(0x808FB598u, hle_fn_800CE360);
                break;
            case 0x808FB59Cu:
                R(3) = 0x80430000u;
                R(0) = gm_u8(R(3) - 24164);
                if (CMPS(R(0), 0) == 0 && (R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 24163), CMPS(R(0), 0) == 0)) {
                    R(3) = 0x80430000u;
                    R(4) = (uint32_t)-1;
                    R(3) = gm_u32(R(3) - 24512);
                    BL(0x808FB5CCu, hle_getSaveGame__10dSaveMng_cFSc);
                    R(0) = 0;
                    gm_set_u32(R(30) + 436, R(0));
                    R(4) = 0x80430000u;
                    NV_R(28, 0x80430000u);
                    NV_R(29, gm_u32(R(4) - 23984));
                    NV_R(26, R(3));
                    R(4) = gm_u8(R(28) - 23987);
                    BL(0x808FB5ECu, hle_fn_800CE190);
                    if (CMPS(R(29), R(3)) < 0) {
                        NV_R(27, gm_u8(R(28) - 23987));
                        R(3) = R(27);
                        BL(0x808FB600u, hle_fn_800FC390);
                        NV_R(29, R(3));
                        R(3) = R(26);
                        R(4) = R(27);
                        BL(0x808FB610u, hle_fn_800CE190);
                        if (CMPS(R(3), R(29)) >= 0) {
                            R(0) = gm_u8(R(28) - 23987);
                            if (CMPU(R(0), 0x8u) == 0) {
                                R(4) = 0x809A0000u;
                                R(3) = 1;
                                R(4) = gm_u32(R(4) + 9112);
                                R(0) = 14;
                                gm_set_u8(R(4) + 1351, R(3));
                                gm_set_u32(R(4) + 1372, R(0));
                            } else {
                                R(3) = 7;
                                BL(0x808FB648u, hle_fn_800FC970);
                                if (CMPS(R(3), 0) != 0) {
                                    R(4) = 0x809A0000u;
                                    R(3) = 1;
                                    R(4) = gm_u32(R(4) + 9112);
                                    R(0) = 8;
                                    gm_set_u8(R(4) + 1351, R(3));
                                    gm_set_u32(R(4) + 1372, R(0));
                                } else {
                                    R(4) = 0x809A0000u;
                                    R(3) = 1;
                                    R(4) = gm_u32(R(4) + 9112);
                                    R(0) = 7;
                                    gm_set_u8(R(4) + 1351, R(3));
                                    gm_set_u32(R(4) + 1372, R(0));
                                }
                            }
                            R(3) = 0x80430000u;
                            R(5) = R(30) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 117;
                            R(6) = 1;
                            BL(0x808FB69Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            R(3) = R(30);
                            BL(0x808FB6A4u, hle_fn_2_18E560);
                        } else {
                            BL(0x808FB6ACu, hle_fn_2_1BADF0);
                        }
                    }
                }
                break;
            case 0x808FB6B0u:
                R(4) = 0x809A0000u;
                NV_R(28, gm_u32(R(4) + 9112));
                BL(0x808FB6BCu, hle_fn_2_18E560);
                R(5) = 1;
                gm_set_u8(R(28) + 1342, R(5));
                R(3) = gm_u32(R(28) + 1332);
                R(4) = gm_u8(R(28) + 1350);
                R(0) = gm_u8(R(3) + 597);
                R(0) = R(4) | R(0);
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u8(R(28) + 1349, R(5));
                }
                break;
            case 0x808FB6E0u:
                R(4) = 0x809A0000u;
                R(5) = 0x80430000u;
                NV_R(29, 1);
                gm_set_u16(R(5) - 24162, R(29));
                NV_R(28, gm_u32(R(4) + 9112));
                BL(0x808FB6F8u, hle_fn_2_18E560);
                gm_set_u8(R(28) + 1352, R(29));
                R(3) = gm_u32(R(28) + 1332);
                R(4) = gm_u8(R(28) + 1350);
                R(0) = gm_u8(R(3) + 597);
                R(0) = R(4) | R(0);
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u8(R(28) + 1349, R(29));
                }
                break;
            case 0x808FB718u:
                R(4) = 0x809A0000u;
                NV_R(28, gm_u32(R(4) + 9112));
                BL(0x808FB724u, hle_fn_2_18E560);
                R(5) = 1;
                gm_set_u8(R(28) + 1343, R(5));
                R(3) = gm_u32(R(28) + 1332);
                R(4) = gm_u8(R(28) + 1350);
                R(0) = gm_u8(R(3) + 597);
                R(0) = R(4) | R(0);
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u8(R(28) + 1349, R(5));
                }
                break;
            case 0x808FB748u:
                R(3) = 0x809A0000u;
                R(4) = 0x80980000u;
                R(3) = gm_u32(R(3) + 9112);
                R(0) = 0;
                gm_set_u8(R(4) + 31716, R(0));
                R(0) = 1;
                gm_set_u8(R(3) + 1290, R(0));
                break;
            case 0x808FB768u:
                R(4) = 0x809A0000u;
                R(3) = 0x80980000u;
                R(0) = 1;
                gm_set_u8(R(3) + 31716, R(0));
                R(3) = gm_u32(R(4) + 9112);
                R(0) = 0;
                gm_set_u8(R(3) + 1290, R(0));
                R(3) = gm_u32(R(4) + 9112);
                BL(0x808FB78Cu, hle_fn_2_1C38B0);
                break;
            case 0x808FB790u:
                BL(0x808FB794u, hle_fn_2_16AF80);
                break;
            case 0x808FB798u:
                R(3) = R(27);
                BL(0x808FB7A0u, hle_fn_80101630);
                R(4) = R(3);
                R(3) = R(30);
                BL(0x808FB7ACu, hle_fn_2_18E7E0);
                break;
            case 0x808FB7B0u:
                BL(0x808FB7B4u, _Z32CheckIfContinueShouldBeActivatedv_800B52F0);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(28) - 24148);
                    BL(0x808FB7C4u, hle_fn_80101630);
                    R(4) = R(3);
                    R(3) = R(30);
                    BL(0x808FB7D0u, hle_fn_2_18E7F0);
                }
                break;
            case 0x808FB7D4u:
                BL(0x808FB7D8u, hle_fn_2_18E830);
                break;
            case 0x808FB7DCu:
                BL(0x808FB7E0u, hle_fn_2_18EBA0);
                break;
            case 0x808FB7E4u:
                BL(0x808FB7E8u, hle_fn_2_18EF40);
                break;
            case 0x808FB7ECu:
                R(0) = 0;
                gm_set_u32(R(3) + 440, R(0));
                BL(0x808FB7F8u, hle_fn_2_18F080);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 24708);
                    R(0) = gm_u8(R(3) + 896);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = 60;
                        gm_set_u32(R(30) + 440, R(0));
                    } else {
                        R(0) = 1;
                        gm_set_u32(R(30) + 440, R(0));
                    }
                } else {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808FB840u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                break;
            case 0x808FB844u:
                R(3) = 0x80430000u;
                R(4) = 0x80430000u;
                R(0) = gm_u8(R(3) - 23987);
                R(5) = (uint32_t)-1;
                R(3) = gm_u32(R(4) - 24708);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                gm_set_u32(R(3) + 112, R(5));
                break;
            case 0x808FB868u:
                R(0) = 30;
                gm_set_u32(R(3) + 440, R(0));
                break;
            case 0x808FB874u:
                R(0) = 0;
                gm_set_u32(R(3) + 420, R(0));
                BL(0x808FB880u, _Z32CheckIfContinueShouldBeActivatedv_800B52F0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    BL(0x808FB890u, hle_fn_80101630);
                    gm_set_u32(R(30) + 420, R(3));
                }
                break;
            case 0x808FB898u:
                BL(0x808FB89Cu, hle_fn_2_18F1B0);
                break;
            case 0x808FB89Cu:
                break;
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
            }
        }
        if (CMPS(R(31), 121) != 0) {
            if (CR_BIT(ctx, 0)) {
                if (CMPS(R(31), 82) != 0) {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(31), 9) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 0) != 0) {
                                    if (!(CR_BIT(ctx, 0))) {
                                        if (CMPS(R(31), 8) < 0) {
                                            R(0) = 1;
                                            gm_set_u8(R(30) + 313, R(0));
                                        } else {
                                            R(3) = 0x80430000u;
                                            R(3) = gm_u32(R(3) - 23488);
                                            R(12) = gm_u32(R(3) + 0);
                                            R(12) = gm_u32(R(12) + 16);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x808FB9D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            R(0) = R(3) - 1;
                                            R(0) = cntlzw(R(0));
                                            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                                            if (CMPS(R(0), 0) != 0) {
                                                R(3) = 0x80430000u;
                                                R(0) = 1;
                                                gm_set_u8(R(3) - 30916, R(0));
                                                gm_set_u8(R(30) + 313, R(0));
                                            }
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    R(3) = gm_u32(R(30) + 420);
                                    if (CMPS(R(3), 0) > 0) {
                                        R(0) = R(3) - 1;
                                        gm_set_u32(R(30) + 420, R(0));
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 80) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(31), 79) < 0) {
                                            R(0) = 1;
                                            gm_set_u8(R(30) + 313, R(0));
                                        } else {
                                            R(12) = gm_u32(R(30) + 96);
                                            R(3) = R(30);
                                            R(12) = gm_u32(R(12) + 100);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x808FBA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            if (CMPS(R(3), 0) == 0) {
                                                R(3) = R(30);
                                                BL(0x808FBA78u, hle_fn_2_18E6C0);
                                            }
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    R(12) = gm_u32(R(30) + 96);
                                    R(3) = R(30);
                                    R(12) = gm_u32(R(12) + 100);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FBA40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(30);
                                        BL(0x808FBA50u, hle_fn_2_18E5B0);
                                    }
                                }
                            }
                        } else {
                            R(3) = 0x80430000u;
                            R(3) = gm_u32(R(3) - 23488);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808FBA0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = cntlzw(R(3));
                            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = 0x80430000u;
                                R(0) = 1;
                                gm_set_u8(R(3) - 30916, R(0));
                                gm_set_u8(R(30) + 313, R(0));
                            }
                        }
                    } else {
                        if (CMPS(R(31), 111) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 92) != 0) {
                                    if (CR_BIT(ctx, 0) && CMPS(R(31), 84) < 0) {
                                        R(12) = gm_u32(R(30) + 96);
                                        R(3) = R(30);
                                        R(12) = gm_u32(R(12) + 100);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808FBA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        if (CMPS(R(3), 0) == 0) {
                                            R(3) = R(30);
                                            BL(0x808FBA78u, hle_fn_2_18E6C0);
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    BL(0x808FBAECu, hle_checkWalkPlayers__12daWmPlayer_cFv);
                                    if (CMPS(R(3), 0) == 0) {
                                        R(12) = gm_u32(R(30) + 96);
                                        R(3) = R(30);
                                        R(12) = gm_u32(R(12) + 104);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808FBB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 116) != 0) {
                                    R(0) = 1;
                                    gm_set_u8(R(30) + 313, R(0));
                                } else {
                                    R(3) = 0x80430000u;
                                    R(3) = gm_u32(R(3) - 23488);
                                    R(12) = gm_u32(R(3) + 0);
                                    R(12) = gm_u32(R(12) + 16);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FB9D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = R(3) - 1;
                                    R(0) = cntlzw(R(0));
                                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                                    if (CMPS(R(0), 0) != 0) {
                                        R(3) = 0x80430000u;
                                        R(0) = 1;
                                        gm_set_u8(R(3) - 30916, R(0));
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                }
                            }
                        } else {
                            R(3) = 0x80430000u;
                            R(0) = gm_u8(R(3) - 24164);
                            if (CMPS(R(0), 0) == 0 && (R(3) = 0x80430000u, R(0) = gm_u8(R(3) - 24163), CMPS(R(0), 0) == 0)) {
                                R(3) = 0x809A0000u;
                                R(3) = gm_u32(R(3) + 9112);
                                R(0) = gm_u8(R(3) + 1351);
                                if (CMPS(R(0), 0) == 0) {
                                    R(3) = R(30);
                                    BL(0x808FBAD0u, hle_fn_2_18E570);
                                    R(12) = gm_u32(R(30) + 96);
                                    R(3) = R(30);
                                    R(12) = gm_u32(R(12) + 104);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FBAE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                            } else {
                                R(12) = gm_u32(R(30) + 96);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808FBAB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    }
                } else {
                    R(3) = gm_u32(R(30) + 420);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(30) + 420, R(0));
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(30) + 313, R(0));
                    }
                }
            } else {
                if (CMPS(R(31), 153) != 0) {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(31), 133) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 124) != 0) {
                                    if (!(CR_BIT(ctx, 0))) {
                                        if (CMPS(R(31), 132) < 0) {
                                            R(0) = 1;
                                            gm_set_u8(R(30) + 313, R(0));
                                        } else {
                                            R(3) = 0x809A0000u;
                                            R(3) = gm_u32(R(3) + 9112);
                                            R(0) = gm_u8(R(3) + 1352);
                                            if (CMPS(R(0), 0) == 0) {
                                                R(3) = 0x80430000u;
                                                R(0) = 0;
                                                gm_set_u16(R(3) - 24162, R(0));
                                                R(3) = R(30);
                                                BL(0x808FBB68u, hle_fn_2_18E570);
                                                R(12) = gm_u32(R(30) + 96);
                                                R(3) = R(30);
                                                R(12) = gm_u32(R(12) + 104);
                                                ctx->ctr = R(12);
                                                { ctx->lr = 0x808FBB7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            }
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    R(3) = 0x809A0000u;
                                    R(3) = gm_u32(R(3) + 9112);
                                    R(0) = gm_u8(R(3) + 1342);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(3) = R(30);
                                        BL(0x808FBB28u, hle_fn_2_18E570);
                                        R(12) = gm_u32(R(30) + 96);
                                        R(3) = R(30);
                                        R(12) = gm_u32(R(12) + 104);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808FBB3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 150) != 0) {
                                    R(0) = 1;
                                    gm_set_u8(R(30) + 313, R(0));
                                } else {
                                    R(12) = gm_u32(R(30) + 96);
                                    R(3) = R(30);
                                    R(12) = gm_u32(R(12) + 100);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FBBC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(30);
                                        BL(0x808FBBD8u, hle_fn_2_18E880);
                                    }
                                }
                            }
                        } else {
                            R(3) = 0x809A0000u;
                            R(3) = gm_u32(R(3) + 9112);
                            R(0) = gm_u8(R(3) + 1343);
                            if (CMPS(R(0), 0) == 0) {
                                R(3) = R(30);
                                BL(0x808FBB9Cu, hle_fn_2_18E570);
                                R(12) = gm_u32(R(30) + 96);
                                R(3) = R(30);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808FBBB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        }
                    } else {
                        if (CMPS(R(31), 165) != 0) {
                            if (CR_BIT(ctx, 0)) {
                                if (CMPS(R(31), 157) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(31), 156) < 0) {
                                            R(0) = 1;
                                            gm_set_u8(R(30) + 313, R(0));
                                        } else {
                                            R(3) = R(30);
                                            BL(0x808FBBE4u, hle_fn_2_18EBF0);
                                            if (CMPS(R(3), 0) != 0) {
                                                R(12) = gm_u32(R(30) + 96);
                                                R(3) = R(30);
                                                R(12) = gm_u32(R(12) + 104);
                                                ctx->ctr = R(12);
                                                { ctx->lr = 0x808FBC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            }
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    R(3) = R(30);
                                    BL(0x808FBC0Cu, hle_fn_2_18EFC0);
                                    if (CMPS(R(3), 0) != 0) {
                                        R(12) = gm_u32(R(30) + 96);
                                        R(3) = R(30);
                                        R(12) = gm_u32(R(12) + 104);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x808FBC28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            } else {
                                if (CMPS(R(31), 168) != 0) {
                                    if (CR_BIT(ctx, 0)) {
                                        if (CMPS(R(31), 167) < 0) {
                                            R(3) = gm_u32(R(30) + 420);
                                            if (CMPS(R(3), 0) > 0) {
                                                R(0) = R(3) - 1;
                                                gm_set_u32(R(30) + 420, R(0));
                                            } else {
                                                R(0) = 1;
                                                gm_set_u8(R(30) + 313, R(0));
                                            }
                                        } else {
                                            R(3) = gm_u32(R(30) + 440);
                                            if (CMPS(R(3), 1) > 0) {
                                                R(0) = R(3) - 1;
                                                gm_set_u32(R(30) + 440, R(0));
                                            } else {
                                                if (CMPS(R(3), 0) > 0) {
                                                    R(0) = R(3) - 1;
                                                    gm_set_u32(R(30) + 440, R(0));
                                                    R(3) = R(30);
                                                    BL(0x808FBCB8u, hle_fn_2_18F0B0);
                                                } else {
                                                    R(12) = gm_u32(R(30) + 96);
                                                    R(3) = R(30);
                                                    R(12) = gm_u32(R(12) + 100);
                                                    ctx->ctr = R(12);
                                                    { ctx->lr = 0x808FBCD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                                    if (CMPS(R(3), 0) == 0) {
                                                        R(3) = R(30);
                                                        BL(0x808FBCE0u, hle_fn_2_18F0D0);
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        R(0) = 1;
                                        gm_set_u8(R(30) + 313, R(0));
                                    }
                                } else {
                                    R(3) = R(30);
                                    BL(0x808FBCECu, hle_fn_2_18F230);
                                }
                            }
                        } else {
                            R(3) = gm_u32(R(30) + 440);
                            if (CMPS(R(3), 1) > 0) {
                                R(0) = R(3) - 1;
                                gm_set_u32(R(30) + 440, R(0));
                            } else {
                                if (CMPS(R(3), 0) > 0) {
                                    R(0) = R(3) - 1;
                                    gm_set_u32(R(30) + 440, R(0));
                                    R(3) = R(30);
                                    BL(0x808FBC5Cu, hle_fn_2_18E830);
                                } else {
                                    R(12) = gm_u32(R(30) + 96);
                                    R(3) = R(30);
                                    R(12) = gm_u32(R(12) + 100);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FBC74u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(30);
                                        BL(0x808FBC84u, hle_fn_2_18E880);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    R(3) = gm_u32(R(30) + 420);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(30) + 420, R(0));
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(30) + 313, R(0));
                    }
                }
            }
        } else {
            R(3) = gm_u32(R(30) + 420);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 420, R(0));
            } else {
                R(0) = 1;
                gm_set_u8(R(30) + 313, R(0));
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x808FBD10: (by use) */
static void di_18e560(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 424, R(0));
    gm_set_u32(R(3) + 428, R(0));
}

/* 0x808FBD20: (by use) */
static void di_18e570(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 424, R(0));
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 916, R(0));
}

/* 0x808FBD40: (by use) */
static void di_18e590(GM_CTX) {
    R(4) = 10;
    R(0) = 0;
    gm_set_u32(R(3) + 436, R(4));
    gm_set_u8(R(3) + 432, R(0));
}

/* 0x808FBD60: (by use) */
static void di_18e5b0(GM_CTX) {
    I2_FN(0x808FBD60u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 436);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 436, R(0));
    } else {
        R(0) = gm_u8(R(3) + 432);
        if (CMPS(R(0), 0) == 0) {
            BL(0x808FBDA0u, _Z32CheckIfContinueShouldBeActivatedv_800B52F0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 5;
                R(3) = gm_u32(R(3) - 23384);
                BL(0x808FBDB8u, fn_8019CA00);
                R(3) = 0x809A0000u;
                NV_R(31, 1);
                R(4) = gm_u32(R(3) + 9112);
                R(3) = R(30);
                gm_set_u8(R(4) + 1345, R(31));
                BL(0x808FBDD0u, hle_fn_2_18E560);
                gm_set_u8(R(30) + 432, R(31));
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808FBDECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(3) = 0x809A0000u;
            R(3) = gm_u32(R(3) + 9112);
            R(0) = gm_u8(R(3) + 1345);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23384);
                BL(0x808FBE10u, hle_fn_8019CC70);
                R(3) = R(30);
                BL(0x808FBE18u, hle_fn_2_18E570);
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808FBE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x808FBE50: (by use) */
static void di_18e6a0(GM_CTX) {
    R(4) = 10;
    R(0) = 0;
    gm_set_u32(R(3) + 436, R(4));
    gm_set_u8(R(3) + 432, R(0));
}

/* 0x808FBE70: (by use) */
static void di_18e6c0(GM_CTX) {
    I2_FN(0x808FBE70u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 436);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 436, R(0));
    } else {
        R(0) = gm_u8(R(3) + 432);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            NV_R(31, gm_u32(R(3) - 24148));
            R(3) = R(31);
            BL(0x808FBEBCu, hle_fn_80101630);
            if ((CMPS(R(3), 0) != 0 && (BL(0x808FBEC8u, hle_fn_2_1713D0), R(0) = R(3) & 0xFFu, CMPS(R(0), 0) != 0)) || (R(3) = R(31), BL(0x808FBED8u, hle_fn_80101630), CMPS(R(3), 0) == 0)) {
                R(3) = 0x809A0000u;
                NV_R(31, 1);
                R(4) = gm_u32(R(3) + 9112);
                R(3) = R(30);
                gm_set_u8(R(4) + 1346, R(31));
                BL(0x808FBEF8u, hle_fn_2_18E560);
                gm_set_u8(R(30) + 432, R(31));
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808FBF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(4) = 0x809A0000u;
            R(4) = gm_u32(R(4) + 9112);
            R(0) = gm_u8(R(4) + 1346);
            if (CMPS(R(0), 0) == 0) {
                BL(0x808FBF30u, hle_fn_2_18E570);
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808FBF44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x808FBF60: (by use) */
static void di_18e7b0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(3) = 1;
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 2) == 0) {
            R(3) = 2;
        }
    } else {
        R(3) = 4;
    }
}

/* 0x808FBF90: (by use) */
static void di_18e7e0(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    fn_8019BC30(ctx, base);
}

/* 0x808FBFA0: (by use) */
static void di_18e7f0(GM_CTX) {
    I2_FN(0x808FBFA0u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x808FBFB8u, fn_8019BC20);
    BL(0x808FBFBCu, hle_isPlayerStarMode__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FBFC8u, hle_fn_80101110);
    }
}

/* 0x808FBFE0: (by use) */
static void di_18e830(GM_CTX) {
    R(5) = 0;
    R(0) = 2;
    gm_set_u32(R(3) + 456, R(5));
    R(4) = 0x80430000u;
    gm_set_u32(R(3) + 460, R(0));
    R(0) = gm_u8(R(4) - 24164);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 460, R(0));
    } else {
        R(4) = 0x80430000u;
        R(0) = gm_u8(R(4) - 24163);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(3) + 460, R(5));
        } else {
            R(0) = 6;
            gm_set_u32(R(3) + 456, R(0));
        }
    }
}

/* 0x808FC030: (by use) */
static void di_18e880(GM_CTX) {
    I2_FN(0x808FC030u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 456);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) != 0) {
                            if (CMPS(R(0), 6) == 0) {
                                R(12) = gm_u32(R(3) + 96);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808FC1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                        } else {
                            R(4) = 0x809A0000u;
                            R(4) = gm_u32(R(4) + 9112);
                            R(0) = gm_u8(R(4) + 1351);
                            if (CMPS(R(0), 0) == 0) {
                                BL(0x808FC190u, hle_fn_2_18E570);
                                BL(0x808FC194u, hle_fn_2_19BBC0);
                                R(0) = 6;
                                gm_set_u32(R(31) + 456, R(0));
                            }
                        }
                    } else {
                        R(0) = gm_u32(R(3) + 460);
                        if (CMPS(R(0), 0) == 0) {
                            R(5) = 0x809A0000u;
                            R(4) = 1;
                            R(5) = gm_u32(R(5) + 9112);
                            R(0) = 14;
                            gm_set_u8(R(5) + 1351, R(4));
                            gm_set_u32(R(5) + 1372, R(0));
                        } else {
                            R(5) = 0x809A0000u;
                            R(4) = 1;
                            R(5) = gm_u32(R(5) + 9112);
                            R(0) = 21;
                            gm_set_u8(R(5) + 1351, R(4));
                            gm_set_u32(R(5) + 1372, R(0));
                        }
                        R(0) = 5;
                        gm_set_u32(R(3) + 456, R(0));
                    }
                } else {
                    R(4) = gm_u32(R(3) + 436);
                    if (CMPS(R(4), 0) > 0) {
                        R(0) = R(4) - 1;
                        gm_set_u32(R(3) + 436, R(0));
                    } else {
                        BL(0x808FC120u, hle_fn_2_18E560);
                        R(0) = 4;
                        gm_set_u32(R(31) + 456, R(0));
                    }
                }
            } else {
                BL(0x808FC0E8u, hle_fn_2_19BC20);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 90;
                    R(0) = 3;
                    gm_set_u32(R(31) + 436, R(3));
                    gm_set_u32(R(31) + 456, R(0));
                }
            }
        } else {
            R(0) = gm_u32(R(3) + 460);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(5) = R(31) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 118;
                R(6) = 1;
                BL(0x808FC0B4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            } else {
                R(3) = 0x80430000u;
                R(5) = R(31) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 119;
                R(6) = 1;
                BL(0x808FC0D0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            R(3) = gm_u32(R(31) + 460);
            BL(0x808FC0D8u, hle_fn_2_19BAF0);
            R(0) = 2;
            gm_set_u32(R(31) + 456, R(0));
        }
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 456, R(0));
    }
}

/* 0x808FC1D0: (by use) */
static void di_18ea20(GM_CTX) {
    I2_FN(0x808FC1D0u);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(R(31) - 24708);
    NV_R(29, gm_u32(R(3) + 84));
    NV_R(30, gm_u32(R(3) + 80));
    R(4) = R(29);
    R(3) = R(30);
    BL(0x808FC204u, hle_IsCourseFirstClear__6dWmLibFii);
    R(3) = R(30);
    R(4) = R(29);
    BL(0x808FC210u, hle_IsCourseClear__6dWmLibFii);
    if (CMPS(R(30), 7) == 0 && CMPS(R(29), 23) == 0) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x808FC22Cu, hle_IsCourseFirstClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0 || (R(3) = R(30), R(4) = R(29), BL(0x808FC248u, hle_IsCourseClear__6dWmLibFii), R(4) = gm_u32(R(31) - 24708), cr_cmp_s(ctx, 0, (int32_t)R(3), 0), R(0) = gm_u8(R(4) + 109), !CR_BIT(ctx, 2) && CMPS(R(0), 0) == 0)) {
            R(3) = 1;
            return;
        }
    } else {
        R(3) = 7;
        BL(0x808FC270u, hle_fn_800FC970);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            return;
        } else {
            if ((CMPS(R(29), 23) == 0 && (BL(0x808FC28Cu, hle_fn_800FC0A0), CMPS(R(3), 0) != 0) && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u32(R(3) + 96), CMPS(R(0), 2) == 0)) || ((CMPS(R(29), 37) == 0 && CMPS(R(30), 7) == 0 && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u32(R(3) + 96), CMPS(R(0), 2) == 0)) || (R(3) = R(30), R(4) = R(29), BL(0x808FC2E8u, hle_IsCourseFirstClear__6dWmLibFii), CMPS(R(3), 0) != 0 || (R(3) = R(30), R(4) = R(29), BL(0x808FC304u, hle_IsCourseClear__6dWmLibFii), R(4) = 0x80430000u, cr_cmp_s(ctx, 0, (int32_t)R(3), 0), R(3) = gm_u32(R(4) - 24708), R(0) = gm_u8(R(3) + 109), !CR_BIT(ctx, 2) && CMPS(R(0), 0) == 0)))) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x808FC350: (by use) */
static void di_18eba0(GM_CTX) {
    I2_FN(0x808FC350u);
    NV_R(31, R(3));
    BL(0x808FC368u, hle_fn_2_18ECD0);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 464, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = 10;
        R(0) = 0;
        gm_set_u32(R(31) + 436, R(3));
        gm_set_u8(R(31) + 432, R(0));
    }
}

/* 0x808FC3A0: (by use) */
static void di_18ebf0(GM_CTX) {
    I2_FN(0x808FC3A0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 464);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 436);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 436, R(0));
        } else {
            R(0) = gm_u8(R(3) + 432);
            if (CMPS(R(0), 0) == 0) {
                BL(0x808FC3F0u, hle_fn_2_18EDC0);
                if (CMPS(R(3), 0) == 0) {
                    R(4) = 0x809A0000u;
                    R(3) = 1;
                    R(4) = gm_u32(R(4) + 9112);
                    R(0) = 18;
                    gm_set_u8(R(4) + 1351, R(3));
                    gm_set_u32(R(4) + 1372, R(0));
                } else {
                    R(4) = 0x809A0000u;
                    R(3) = 1;
                    R(4) = gm_u32(R(4) + 9112);
                    R(0) = 28;
                    gm_set_u8(R(4) + 1351, R(3));
                    gm_set_u32(R(4) + 1372, R(0));
                }
                R(3) = R(30);
                BL(0x808FC434u, hle_fn_2_18E560);
                R(0) = 1;
                gm_set_u8(R(30) + 432, R(0));
            } else {
                R(4) = 0x809A0000u;
                R(4) = gm_u32(R(4) + 9112);
                R(0) = gm_u8(R(4) + 1351);
                if (CMPS(R(0), 0) == 0) {
                    BL(0x808FC458u, hle_fn_2_18E570);
                    NV_R(31, 1);
                }
            }
        }
    } else {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x808FC480: (by use) */
static void di_18ecd0(GM_CTX) {
    I2_FN(0x808FC480u);
    NV_R(30, 0);
    NV_R(29, R(3));
    BL(0x808FC4A4u, hle_fn_800FD2E0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        NV_R(31, gm_u32(R(3) + 84));
        R(3) = R(31);
        BL(0x808FC4C0u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        R(0) = R(3) - 4;
        R(3) = R(31);
        R(0) = cntlzw(R(0));
        NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
        BL(0x808FC4D4u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        R(0) = R(3) - 9;
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        if (!CR_BIT(ctx, 2) || CMPS(R(0), 0) != 0) {
            BL(0x808FC4F4u, hle_fn_800FBF30);
            if (CMPS(R(3), 0) > 0) {
                R(3) = R(29);
                BL(0x808FC504u, hle_fn_2_18EDC0);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0x80430000u;
                    R(0) = gm_u8(R(3) - 23974);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = 1;
                        gm_set_u8(R(3) - 23974, R(0));
                        NV_R(30, 1);
                    }
                } else {
                    R(3) = 0x80430000u;
                    R(0) = gm_u8(R(3) - 23972);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = 1;
                        gm_set_u8(R(3) - 23972, R(0));
                        NV_R(30, 1);
                    }
                }
            } else {
                NV_R(30, 1);
            }
        }
    }
    R(3) = R(30);
}

/* 0x808FC570: (by use) */
static void di_18edc0(GM_CTX) {
    I2_FN(0x808FC570u);
    gptr sp = gm_frame_sp;
    BL(0x808FC590u, hle_fn_800FD2E0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        NV_R(30, gm_u32(R(3) + 84));
        R(3) = R(30);
        BL(0x808FC5ACu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        R(0) = R(3) - 4;
        R(3) = R(30);
        R(0) = cntlzw(R(0));
        NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
        BL(0x808FC5C0u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        R(0) = R(3) - 9;
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = cntlzw(R(0));
        NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
        if (!CR_BIT(ctx, 2) || CMPS(R(29), 0) != 0) {
            if (CMPS(R(31), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = R(30);
                R(3) = gm_u8(R(3) - 23987);
                R(5) = sp + 12;
                BL(0x808FC5F8u, hle_fn_800F9370);
                R(3) = 0x80430000u;
                R(4) = sp + 12;
                R(3) = gm_u32(R(3) - 24180);
                R(6) = 0;
                R(5) = gm_u32(R(3) + 13196);
                BL(0x808FC610u, hle_fn_801005C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                gm_set_u32(sp + 8, R(3));
                if (!(CR_BIT(ctx, 2))) {
                    R(3) = sp + 8;
                    BL(0x808FC624u, fn_800DFD20);
                    NV_R(30, R(3));
                    NV_R(28, 0);
                    NV_R(31, 0x80980000u);
                    for (;;) {                  /* (the files of the list: one whose name starts with the 12 characters?) */
                        if (CMPS(R(28), R(30)) >= 0) break;
                        GM_LOOP();
                        R(4) = R(28);
                        R(3) = sp + 8;
                        BL(0x808FC640u, fn_800DFDD0);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(3) + 8);
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = R(3) + R(0);
                            } else {
                                R(3) = 0;
                            }
                            R(4) = R(31) + 32436;
                            R(5) = 12;
                            BL(0x808FC66Cu, hle_strncmp);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = 1;
                                return;
                            }
                        }
                        NV_R(28, R(28) + 1);
                    }
                } else {
                    R(3) = 0;
                    return;
                }
            }
            if (CMPS(R(29), 0) != 0 && ((R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24708), R(0) = gm_u32(R(3) + 92), CMPS(R(0), 3) == 0) || CMPS(R(0), 6) == 0)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x808FC6F0: (by use) */
static void di_18ef40(GM_CTX) {
    I2_FN(0x808FC6F0u);
    R(4) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) - 23976);
    if (CMPS(R(0), 0) != 0 && (BL(0x808FC720u, hle_fn_800FD2E0), CMPS(R(3), 0) == 0)) {
        NV_R(31, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    gm_set_u8(R(30) + 464, R(31));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = 60;
        R(0) = 0;
        gm_set_u32(R(30) + 436, R(3));
        gm_set_u8(R(30) + 432, R(0));
    }
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u8(R(3) - 23976, R(0));
}

/* 0x808FC770: (by use) */
static void di_18efc0(GM_CTX) {
    I2_FN(0x808FC770u);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 464);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 436);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 436, R(0));
        } else {
            R(0) = gm_u8(R(3) + 432);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0x809A0000u;
                NV_R(31, 1);
                R(4) = gm_u32(R(4) + 9112);
                R(0) = 17;
                gm_set_u8(R(4) + 1351, R(31));
                gm_set_u32(R(4) + 1372, R(0));
                BL(0x808FC7DCu, hle_fn_2_18E560);
                gm_set_u8(R(29) + 432, R(31));
            } else {
                R(4) = 0x809A0000u;
                R(4) = gm_u32(R(4) + 9112);
                R(0) = gm_u8(R(4) + 1351);
                if (CMPS(R(0), 0) == 0) {
                    BL(0x808FC7FCu, hle_fn_2_18E570);
                    NV_R(30, 1);
                }
            }
        }
    } else {
        NV_R(30, 1);
    }
    R(3) = R(30);
}

/* 0x808FC830: (by use) */
static void di_18f080(GM_CTX) {
    I2_FN(0x808FC830u);
    R(3) = 2;
    R(4) = 3;
    BL(0x808FC848u, hle_IsCourseOmoteClear__6dWmLibFii);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808FC860: (by use) */
static void di_18f0b0(GM_CTX) {
    R(4) = 10;
    R(0) = 0;
    gm_set_u32(R(3) + 436, R(4));
    gm_set_u8(R(3) + 432, R(0));
}

/* 0x808FC880: (by use) */
static void di_18f0d0(GM_CTX) {
    I2_FN(0x808FC880u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 436);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 436, R(0));
    } else {
        R(0) = gm_u8(R(3) + 432);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24708);
            R(0) = gm_u8(R(3) + 896);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 0x809A0000u;
                R(3) = 1;
                R(4) = gm_u32(R(4) + 9112);
                R(0) = 23;
                gm_set_u8(R(4) + 1351, R(3));
                gm_set_u32(R(4) + 1372, R(0));
            } else {
                R(4) = 0x809A0000u;
                R(3) = 1;
                R(4) = gm_u32(R(4) + 9112);
                R(0) = 24;
                gm_set_u8(R(4) + 1351, R(3));
                gm_set_u32(R(4) + 1372, R(0));
            }
            R(3) = R(31);
            BL(0x808FC908u, hle_fn_2_18E560);
            R(0) = 1;
            gm_set_u8(R(31) + 432, R(0));
        } else {
            R(4) = 0x809A0000u;
            R(4) = gm_u32(R(4) + 9112);
            R(0) = gm_u8(R(4) + 1351);
            if (CMPS(R(0), 0) == 0) {
                BL(0x808FC92Cu, hle_fn_2_18E570);
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808FC940u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x808FC960: (by use) */
static void di_18f1b0(GM_CTX) {
    I2_FN(0x808FC960u);
    NV_R(31, R(3));
    R(3) = 7;
    BL(0x808FC97Cu, hle_fn_800FC970);
    if (CMPS(R(3), 0) == 0 && (R(3) = 0, R(4) = 40, BL(0x808FC990u, hle_IsCourseFirstClear__6dWmLibFii), CMPS(R(3), 0) != 0)) {
        R(3) = 30;
        R(0) = 0;
        gm_set_u32(R(31) + 436, R(3));
        gm_set_u8(R(31) + 432, R(0));
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FC9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808FC9E0: (by use) */
static void di_18f230(GM_CTX) {
    I2_FN(0x808FC9E0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FCA08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 436);
        if (CMPS(R(3), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 436, R(0));
        } else {
            R(0) = gm_u8(R(30) + 432);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x809A0000u;
                NV_R(31, 1);
                R(4) = gm_u32(R(3) + 9112);
                R(0) = 27;
                R(3) = R(30);
                gm_set_u8(R(4) + 1351, R(31));
                gm_set_u32(R(4) + 1372, R(0));
                BL(0x808FCA54u, hle_fn_2_18E560);
                gm_set_u8(R(30) + 432, R(31));
            } else {
                R(3) = 0x809A0000u;
                R(3) = gm_u32(R(3) + 9112);
                R(0) = gm_u8(R(3) + 1351);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(30);
                    BL(0x808FCA78u, hle_fn_2_18E570);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808FCA8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808FCAB0: the unit's static init */
static void di_sinit(GM_CTX) {
    I2_FN(0x808FCAB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 11264;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 12);
    R(6) = R(6) + 31680;
    LFS(1, R(5) + 16);
    LFS(0, R(5) + 20);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 13504;
    R(5) = R(5) + 3376;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FCB14u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3388, R(0));
}

/* 0x808FCB40: the unit's static destroy */
static void di_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 31680;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

static void wb_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=wmactorsb) */

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
GM_HLE_INT (fn_2_182130, 0, 0) { sw_build(GM_PASS); }
GM_HLE_INT (fn_2_182160, A(0), OBJ_SIZE) { sw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_182210, A(0), OBJ_SIZE) { sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1822D0, A(0), OBJ_SIZE) { sw_create(GM_PASS); }
GM_HLE_INT (fn_2_1823C0, A(0), OBJ_SIZE) { sw_execute(GM_PASS); }
GM_HLE_INT (fn_2_182550, A(0), OBJ_SIZE) { sw_draw(GM_PASS); }
GM_HLE_INT (fn_2_182580, A(0), OBJ_SIZE) { sw_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_182590, A(0), OBJ_SIZE) { sw_182590(GM_PASS); }
GM_HLE_INT (fn_2_1827A0, A(0), OBJ_SIZE) { sw_1827a0(GM_PASS); }
GM_HLE_INT (fn_2_182850, A(0), OBJ_SIZE) { sw_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_182920, 0, 0) { sw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1829B0, 0, 0) { sw_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1829D0, 0, 0) { te_build(GM_PASS); }
GM_HLE_INT (fn_2_182A00, A(0), OBJ_SIZE) { te_ctor(GM_PASS); }
GM_HLE_INT (fn_2_182AE0, A(0), OBJ_SIZE) { te_182ae0(GM_PASS); }
GM_HLE_INT (fn_2_182B20, A(0), OBJ_SIZE) { te_dtor(GM_PASS); }
GM_HLE_INT (fn_2_182C40, A(0), OBJ_SIZE) { te_create(GM_PASS); }
GM_HLE_INT (fn_2_182D20, A(0), OBJ_SIZE) { te_execute(GM_PASS); }
GM_HLE_INT (fn_2_182DB0, A(0), OBJ_SIZE) { te_draw(GM_PASS); }
GM_HLE_INT (fn_2_182E30, A(0), OBJ_SIZE) { te_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_182E40, A(0), OBJ_SIZE) { te_182e40(GM_PASS); }
GM_HLE_INT (fn_2_183190, A(0), OBJ_SIZE) { te_183190(GM_PASS); }
GM_HLE_INT (fn_2_1831E0, A(0), OBJ_SIZE) { te_1831e0(GM_PASS); }
GM_HLE_INT (fn_2_1832E0, A(0), OBJ_SIZE) { te_1832e0(GM_PASS); }
GM_HLE_INT (fn_2_183400, A(0), OBJ_SIZE) { te_183400(GM_PASS); }
GM_HLE_INT (fn_2_183410, A(0), OBJ_SIZE) { te_state0(GM_PASS); }
GM_HLE_INT (fn_2_183420, A(0), OBJ_SIZE) { te_183420(GM_PASS); }
GM_HLE_INT (fn_2_183460, A(0), OBJ_SIZE) { te_state1(GM_PASS); }
GM_HLE_INT (fn_2_183470, A(0), OBJ_SIZE) { te_183470(GM_PASS); }
GM_HLE_INT (fn_2_183490, A(0), OBJ_SIZE) { te_state2(GM_PASS); }
GM_HLE_INT (fn_2_1834B0, A(0), OBJ_SIZE) { te_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1835D0, A(0), OBJ_SIZE) { te_1835d0(GM_PASS); }
GM_HLE_INT (fn_2_1836D0, A(0), OBJ_SIZE) { te_1836d0(GM_PASS); }
GM_HLE_INT (fn_2_183770, A(0), OBJ_SIZE) { te_183770(GM_PASS); }
GM_HLE_INT (fn_2_1837C0, A(0), OBJ_SIZE) { te_1837c0(GM_PASS); }
GM_HLE_INT (fn_2_183810, A(0), OBJ_SIZE) { te_183810(GM_PASS); }
GM_HLE_INT (fn_2_183870, A(0), OBJ_SIZE) { te_183870(GM_PASS); }
GM_HLE_INT (fn_2_1838B0, A(0), OBJ_SIZE) { te_1838b0(GM_PASS); }
GM_HLE_INT (fn_2_183BB0, A(0), OBJ_SIZE) { te_183bb0(GM_PASS); }
GM_HLE_INT (fn_2_183BC0, A(0), OBJ_SIZE) { te_183bc0(GM_PASS); }
GM_HLE_INT (fn_2_183EB0, 0, 0) { te_sinit(GM_PASS); }
GM_HLE_INT (fn_2_183F80, 0, 0) { te_destroy(GM_PASS); }
GM_HLE_INT (fn_2_183FA0, 0, 0) { tg_build(GM_PASS); }
GM_HLE_INT (fn_2_183FD0, A(0), OBJ_SIZE) { tg_ctor(GM_PASS); }
GM_HLE_INT (fn_2_184050, A(0), OBJ_SIZE) { tg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_184100, A(0), OBJ_SIZE) { tg_create(GM_PASS); }
GM_HLE_INT (fn_2_184170, A(0), OBJ_SIZE) { tg_execute(GM_PASS); }
GM_HLE_INT (fn_2_184200, A(0), OBJ_SIZE) { tg_draw(GM_PASS); }
GM_HLE_INT (fn_2_184230, A(0), OBJ_SIZE) { tg_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_184240, A(0), OBJ_SIZE) { tg_184240(GM_PASS); }
GM_HLE_INT (fn_2_1842F0, A(0), OBJ_SIZE) { tg_1842f0(GM_PASS); }
GM_HLE_INT (fn_2_1843B0, A(0), OBJ_SIZE) { tg_1843b0(GM_PASS); }
GM_HLE_INT (fn_2_184400, A(0), OBJ_SIZE) { tg_184400(GM_PASS); }
GM_HLE_INT (fn_2_184410, A(0), OBJ_SIZE) { tg_state0(GM_PASS); }
GM_HLE_INT (fn_2_184420, A(0), OBJ_SIZE) { tg_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_184530, A(0), OBJ_SIZE) { tg_184530(GM_PASS); }
GM_HLE_INT (fn_2_184620, A(0), OBJ_SIZE) { tg_184620(GM_PASS); }
GM_HLE_INT (fn_2_1846C0, 0, 0) { tg_sinit(GM_PASS); }
GM_HLE_INT (fn_2_184750, 0, 0) { tg_destroy(GM_PASS); }
GM_HLE_INT (fn_2_184770, 0, 0) { to_build(GM_PASS); }
GM_HLE_INT (fn_2_1847A0, A(0), OBJ_SIZE) { to_ctor(GM_PASS); }
GM_HLE_INT (fn_2_184850, A(0), OBJ_SIZE) { to_dtor(GM_PASS); }
GM_HLE_INT (fn_2_184910, A(0), OBJ_SIZE) { to_create(GM_PASS); }
GM_HLE_INT (fn_2_184A40, A(0), OBJ_SIZE) { wb_selftest(GM_PASS); to_execute(GM_PASS); }
GM_HLE_INT (fn_2_184B10, A(0), OBJ_SIZE) { to_draw(GM_PASS); }
GM_HLE_INT (fn_2_184B40, A(0), OBJ_SIZE) { to_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_184B50, A(0), OBJ_SIZE) { to_184b50(GM_PASS); }
GM_HLE_INT (fn_2_184D30, A(0), OBJ_SIZE) { to_184d30(GM_PASS); }
GM_HLE_INT (fn_2_184DE0, A(0), OBJ_SIZE) { to_184de0(GM_PASS); }
GM_HLE_INT (fn_2_185000, A(0), OBJ_SIZE) { to_185000(GM_PASS); }
GM_HLE_INT (fn_2_185010, A(0), OBJ_SIZE) { to_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_185460, A(0), OBJ_SIZE) { to_185460(GM_PASS); }
GM_HLE_INT (fn_2_1854E0, A(0), OBJ_SIZE) { to_1854e0(GM_PASS); }
GM_HLE_INT (fn_2_185520, A(0), OBJ_SIZE) { to_185520(GM_PASS); }
GM_HLE_INT (fn_2_1855C0, A(0), OBJ_SIZE) { to_1855c0(GM_PASS); }
GM_HLE_INT (fn_2_185630, 0, 0) { to_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1856C0, 0, 0) { to_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1856E0, 0, 0) { tw_build(GM_PASS); }
GM_HLE_INT (fn_2_185710, A(0), OBJ_SIZE) { tw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_185770, A(0), OBJ_SIZE) { tw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_185810, A(0), OBJ_SIZE) { tw_create(GM_PASS); }
GM_HLE_INT (fn_2_185870, A(0), OBJ_SIZE) { tw_execute(GM_PASS); }
GM_HLE_INT (fn_2_1858F0, A(0), OBJ_SIZE) { tw_draw(GM_PASS); }
GM_HLE_INT (fn_2_185920, A(0), OBJ_SIZE) { tw_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_185930, A(0), OBJ_SIZE) { tw_185930(GM_PASS); }
GM_HLE_INT (fn_2_1859E0, A(0), OBJ_SIZE) { tw_1859e0(GM_PASS); }
GM_HLE_INT (fn_2_185A90, 0, 0) { tw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_185B20, 0, 0) { tw_destroy(GM_PASS); }
GM_HLE_INT (fn_2_185B40, 0, 0) { ts_build(GM_PASS); }
GM_HLE_INT (fn_2_185B70, A(0), OBJ_SIZE) { ts_ctor(GM_PASS); }
GM_HLE_INT (fn_2_185BC0, A(0), OBJ_SIZE) { ts_dtor(GM_PASS); }
GM_HLE_INT (fn_2_185C60, A(0), OBJ_SIZE) { ts_create(GM_PASS); }
GM_HLE_INT (fn_2_185CA0, A(0), OBJ_SIZE) { ts_execute(GM_PASS); }
GM_HLE_INT (fn_2_185D30, A(0), OBJ_SIZE) { ts_draw(GM_PASS); }
GM_HLE_INT (fn_2_185D70, A(0), OBJ_SIZE) { ts_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_185D80, A(0), OBJ_SIZE) { ts_185d80(GM_PASS); }
GM_HLE_INT (fn_2_185E30, A(0), OBJ_SIZE) { ts_185e30(GM_PASS); }
GM_HLE_INT (fn_2_185EE0, A(0), OBJ_SIZE) { ts_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_186050, A(0), OBJ_SIZE) { ts_186050(GM_PASS); }
GM_HLE_INT (fn_2_186060, A(0), OBJ_SIZE) { ts_186060(GM_PASS); }
GM_HLE_INT (fn_2_186170, A(0), OBJ_SIZE) { ts_186170(GM_PASS); }
GM_HLE_INT (fn_2_186210, A(0), OBJ_SIZE) { ts_186210(GM_PASS); }
GM_HLE_INT (fn_2_186240, A(0), OBJ_SIZE) { ts_186240(GM_PASS); }
GM_HLE_INT (fn_2_186260, A(0), OBJ_SIZE) { ts_186260(GM_PASS); }
GM_HLE_INT (fn_2_186340, 0, 0) { ts_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1863D0, 0, 0) { ts_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1863F0, 0, 0) { yp_build(GM_PASS); }
GM_HLE_INT (fn_2_186420, A(0), OBJ_SIZE) { yp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_186580, A(0), OBJ_SIZE) { yp_186580(GM_PASS); }
GM_HLE_INT (fn_2_1865C0, A(0), OBJ_SIZE) { yp_1865c0(GM_PASS); }
GM_HLE_INT (fn_2_186600, A(0), OBJ_SIZE) { yp_186600(GM_PASS); }
GM_HLE_INT (fn_2_186660, A(0), OBJ_SIZE) { yp_186660(GM_PASS); }
GM_HLE_INT (fn_2_1866D0, A(0), OBJ_SIZE) { yp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_186860, A(0), OBJ_SIZE) { yp_create(GM_PASS); }
GM_HLE_INT (fn_2_1869D0, A(0), OBJ_SIZE) { yp_execute(GM_PASS); }
GM_HLE_INT (fn_2_186AD0, A(0), OBJ_SIZE) { yp_186ad0(GM_PASS); }
GM_HLE_INT (fn_2_186AE0, A(0), OBJ_SIZE) { yp_186ae0(GM_PASS); }
GM_HLE_INT (fn_2_186B90, A(0), OBJ_SIZE) { yp_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_186BA0, A(0), OBJ_SIZE) { yp_draw(GM_PASS); }
GM_HLE_INT (fn_2_186BD0, A(0), OBJ_SIZE) { yp_186bd0(GM_PASS); }
GM_HLE_INT (fn_2_186CF0, A(0), OBJ_SIZE) { yp_186cf0(GM_PASS); }
GM_HLE_INT (fn_2_186D80, A(0), OBJ_SIZE) { yp_186d80(GM_PASS); }
GM_HLE_INT (fn_2_187170, A(0), OBJ_SIZE) { yp_187170(GM_PASS); }
GM_HLE_INT (fn_2_187180, A(0), OBJ_SIZE) { yp_187180(GM_PASS); }
GM_HLE_INT (fn_2_1871B0, A(0), OBJ_SIZE) { yp_1871b0(GM_PASS); }
GM_HLE_INT (fn_2_1871EC, A(0), OBJ_SIZE) { yp_1871ec(GM_PASS); }
GM_HLE_INT (fn_2_1871F0, A(0), OBJ_SIZE) { yp_1871f0(GM_PASS); }
GM_HLE_INT (fn_2_187200, A(0), OBJ_SIZE) { yp_187200(GM_PASS); }
GM_HLE_INT (fn_2_187210, A(0), OBJ_SIZE) { yp_187210(GM_PASS); }
GM_HLE_INT (fn_2_187280, A(0), OBJ_SIZE) { yp_187280(GM_PASS); }
GM_HLE_INT (fn_2_1872F0, A(0), OBJ_SIZE) { yp_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_187340, A(0), OBJ_SIZE) { yp_187340(GM_PASS); }
GM_HLE_INT (fn_2_1873A0, A(0), OBJ_SIZE) { yp_1873a0(GM_PASS); }
GM_HLE_INT (fn_2_1873B0, A(0), OBJ_SIZE) { yp_1873b0(GM_PASS); }
GM_HLE_INT (fn_2_1873D0, A(0), OBJ_SIZE) { yp_1873d0(GM_PASS); }
GM_HLE_INT (fn_2_1873F0, A(0), OBJ_SIZE) { yp_1873f0(GM_PASS); }
GM_HLE_INT (fn_2_187410, A(0), OBJ_SIZE) { yp_187410(GM_PASS); }
GM_HLE_INT (fn_2_187420, A(0), OBJ_SIZE) { yp_187420(GM_PASS); }
GM_HLE_INT (fn_2_187430, A(0), OBJ_SIZE) { yp_187430(GM_PASS); }
GM_HLE_INT (fn_2_187440, A(0), OBJ_SIZE) { yp_187440(GM_PASS); }
GM_HLE_INT (fn_2_187450, A(0), OBJ_SIZE) { yp_187450(GM_PASS); }
GM_HLE_INT (fn_2_187460, A(0), OBJ_SIZE) { yp_187460(GM_PASS); }
GM_HLE_INT (fn_2_187470, A(0), OBJ_SIZE) { yp_187470(GM_PASS); }
GM_HLE_INT (fn_2_187510, 0, 0) { yp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_187730, 0, 0) { yp_destroy(GM_PASS); }
GM_HLE_INT (fn_2_187840, 0, 0) { bo_build(GM_PASS); }
GM_HLE_INT (fn_2_187870, A(0), OBJ_SIZE) { bo_ctor(GM_PASS); }
GM_HLE_INT (fn_2_187980, A(0), OBJ_SIZE) { bo_187980(GM_PASS); }
GM_HLE_INT (fn_2_1879C0, A(0), OBJ_SIZE) { bo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_187AB0, A(0), OBJ_SIZE) { bo_create(GM_PASS); }
GM_HLE_INT (fn_2_187D20, A(0), OBJ_SIZE) { bo_vf94(GM_PASS); }
GM_HLE_INT (fn_2_187D30, A(0), OBJ_SIZE) { bo_vf78(GM_PASS); }
GM_HLE_INT (fn_2_187D40, A(0), OBJ_SIZE) { bo_vfAC(GM_PASS); }
GM_HLE_INT (fn_2_187D50, A(0), OBJ_SIZE) { bo_vf90(GM_PASS); }
GM_HLE_INT (fn_2_187D60, A(0), OBJ_SIZE) { bo_vf88(GM_PASS); }
GM_HLE_INT (fn_2_187D70, A(0), OBJ_SIZE) { bo_vfA8(GM_PASS); }
GM_HLE_INT (fn_2_187D80, A(0), OBJ_SIZE) { bo_execute(GM_PASS); }
GM_HLE_INT (fn_2_187EA0, A(0), OBJ_SIZE) { bo_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_187EB0, A(0), OBJ_SIZE) { bo_draw(GM_PASS); }
GM_HLE_INT (fn_2_187F10, A(0), OBJ_SIZE) { bo_vf70(GM_PASS); }
GM_HLE_INT (fn_2_187F20, A(0), OBJ_SIZE) { bo_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_187F70, A(0), OBJ_SIZE) { bo_187f70(GM_PASS); }
GM_HLE_INT (fn_2_1881B0, A(0), OBJ_SIZE) { bo_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_1881C0, A(0), OBJ_SIZE) { bo_1881c0(GM_PASS); }
GM_HLE_INT (fn_2_1881E0, A(0), OBJ_SIZE) { bo_vf74(GM_PASS); }
GM_HLE_INT (fn_2_1882C0, A(0), OBJ_SIZE) { bo_1882c0(GM_PASS); }
GM_HLE_INT (fn_2_1882E0, A(0), OBJ_SIZE) { bo_state0(GM_PASS); }
GM_HLE_INT (fn_2_1883B0, A(0), OBJ_SIZE) { bo_1883b0(GM_PASS); }
GM_HLE_INT (fn_2_1883C0, A(0), OBJ_SIZE) { bo_state1(GM_PASS); }
GM_HLE_INT (fn_2_188410, A(0), OBJ_SIZE) { bo_188410(GM_PASS); }
GM_HLE_INT (fn_2_188460, A(0), OBJ_SIZE) { bo_state2(GM_PASS); }
GM_HLE_INT (fn_2_1884B0, A(0), OBJ_SIZE) { bo_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_188540, A(0), OBJ_SIZE) { bo_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_1885C0, A(0), OBJ_SIZE) { bo_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1889B0, A(0), OBJ_SIZE) { bo_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_1889C0, A(0), OBJ_SIZE) { bo_1889c0(GM_PASS); }
GM_HLE_INT (fn_2_188A30, A(0), OBJ_SIZE) { bo_188a30(GM_PASS); }
GM_HLE_INT (fn_2_188B90, A(0), OBJ_SIZE) { bo_188b90(GM_PASS); }
GM_HLE_INT (fn_2_188EB0, A(0), OBJ_SIZE) { bo_188eb0(GM_PASS); }
GM_HLE_INT (fn_2_189400, A(0), OBJ_SIZE) { bo_vf84(GM_PASS); }
GM_HLE_INT (fn_2_189410, A(0), OBJ_SIZE) { bo_189410(GM_PASS); }
GM_HLE_INT (fn_2_189670, A(0), OBJ_SIZE) { bo_189670(GM_PASS); }
GM_HLE_INT (fn_2_189870, A(0), OBJ_SIZE) { bo_189870(GM_PASS); }
GM_HLE_INT (fn_2_189940, A(0), OBJ_SIZE) { bo_189940(GM_PASS); }
GM_HLE_INT (fn_2_189960, A(0), OBJ_SIZE) { bo_189960(GM_PASS); }
GM_HLE_INT (fn_2_1899F0, A(0), OBJ_SIZE) { bo_1899f0(GM_PASS); }
GM_HLE_INT (fn_2_189A60, A(0), OBJ_SIZE) { bo_189a60(GM_PASS); }
GM_HLE_INT (fn_2_189B40, A(0), OBJ_SIZE) { bo_189b40(GM_PASS); }
GM_HLE_INT (fn_2_189C70, A(0), OBJ_SIZE) { bo_189c70(GM_PASS); }
GM_HLE_INT (fn_2_189D40, A(0), OBJ_SIZE) { bo_189d40(GM_PASS); }
GM_HLE_INT (fn_2_189DB0, A(0), OBJ_SIZE) { bo_189db0(GM_PASS); }
GM_HLE_INT (fn_2_189F60, A(0), OBJ_SIZE) { bo_vf80(GM_PASS); }
GM_HLE_INT (fn_2_189F70, A(0), OBJ_SIZE) { bo_vf98(GM_PASS); }
GM_HLE_INT (fn_2_18A020, A(0), OBJ_SIZE) { bo_vf9C(GM_PASS); }
GM_HLE_INT (fn_2_18A04C, A(0), OBJ_SIZE) { bo_18a04c(GM_PASS); }
GM_HLE_INT (fn_2_18A050, A(0), OBJ_SIZE) { bo_18a050(GM_PASS); }
GM_HLE_INT (fn_2_18A150, A(0), OBJ_SIZE) { bo_18a150(GM_PASS); }
GM_HLE_INT (fn_2_18A160, 0, 0) { bo_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18A210, 0, 0) { bo_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18A230, 0, 0) { ig_build(GM_PASS); }
GM_HLE_INT (fn_2_18A280, A(0), OBJ_SIZE) { ig_18a280(GM_PASS); }
GM_HLE_INT (fn_2_18A2B0, A(0), OBJ_SIZE) { ig_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18A2D0, A(0), OBJ_SIZE) { ig_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18A2E0, A(0), OBJ_SIZE) { ig_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18A2F0, A(0), OBJ_SIZE) { ig_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18A350, 0, 0) { ig_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18A430, 0, 0) { ig_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18A450, 0, 0) { km_build(GM_PASS); }
GM_HLE_INT (fn_2_18A510, A(0), OBJ_SIZE) { km_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18A620, A(0), OBJ_SIZE) { km_18a620(GM_PASS); }
GM_HLE_INT (fn_2_18A650, A(0), OBJ_SIZE) { km_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18A670, A(0), OBJ_SIZE) { km_vfA8(GM_PASS); }
GM_HLE_INT (fn_2_18A7D0, A(0), OBJ_SIZE) { km_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_18AA50, A(0), OBJ_SIZE) { km_vf80(GM_PASS); }
GM_HLE_INT (fn_2_18AAC0, A(0), OBJ_SIZE) { km_vf74(GM_PASS); }
GM_HLE_INT (fn_2_18AC60, A(0), OBJ_SIZE) { km_vf78(GM_PASS); }
GM_HLE_INT (fn_2_18AD60, A(0), OBJ_SIZE) { km_vf98(GM_PASS); }
GM_HLE_INT (fn_2_18AD70, A(0), OBJ_SIZE) { km_vf9C(GM_PASS); }
GM_HLE_INT (fn_2_18ADD0, A(0), OBJ_SIZE) { km_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_18ADF0, A(0), OBJ_SIZE) { km_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_18AE00, A(0), OBJ_SIZE) { km_vf70(GM_PASS); }
GM_HLE_INT (fn_2_18AE30, A(0), OBJ_SIZE) { km_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_18B000, A(0), OBJ_SIZE) { km_18b000(GM_PASS); }
GM_HLE_INT (fn_2_18B0B0, A(0), OBJ_SIZE) { km_18b0b0(GM_PASS); }
GM_HLE_INT (fn_2_18B210, A(0), OBJ_SIZE) { km_18b210(GM_PASS); }
GM_HLE_INT (fn_2_18B2C0, A(0), OBJ_SIZE) { km_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_18B300, A(0), OBJ_SIZE) { km_vfAC(GM_PASS); }
GM_HLE_INT (fn_2_18B310, A(0), OBJ_SIZE) { km_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_18B320, A(0), OBJ_SIZE) { km_vf88(GM_PASS); }
GM_HLE_INT (fn_2_18B330, A(0), OBJ_SIZE) { km_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18B340, 0, 0) { km_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18B420, 0, 0) { km_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18B440, 0, 0) { la_build(GM_PASS); }
GM_HLE_INT (fn_2_18B490, A(0), OBJ_SIZE) { la_18b490(GM_PASS); }
GM_HLE_INT (fn_2_18B4C0, A(0), OBJ_SIZE) { la_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18B4E0, A(0), OBJ_SIZE) { la_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18B4F0, A(0), OBJ_SIZE) { la_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18B500, A(0), OBJ_SIZE) { la_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18B560, 0, 0) { la_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18B640, 0, 0) { la_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18B660, 0, 0) { le_build(GM_PASS); }
GM_HLE_INT (fn_2_18B6B0, A(0), OBJ_SIZE) { le_18b6b0(GM_PASS); }
GM_HLE_INT (fn_2_18B6E0, A(0), OBJ_SIZE) { le_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18B700, A(0), OBJ_SIZE) { le_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18B710, A(0), OBJ_SIZE) { le_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18B720, A(0), OBJ_SIZE) { le_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18B780, 0, 0) { le_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18B860, 0, 0) { le_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18B880, 0, 0) { lu_build(GM_PASS); }
GM_HLE_INT (fn_2_18B8D0, A(0), OBJ_SIZE) { lu_18b8d0(GM_PASS); }
GM_HLE_INT (fn_2_18B900, A(0), OBJ_SIZE) { lu_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18B920, A(0), OBJ_SIZE) { lu_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18B930, A(0), OBJ_SIZE) { lu_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18B940, A(0), OBJ_SIZE) { lu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18B9A0, 0, 0) { lu_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18BA80, 0, 0) { lu_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18BAA0, 0, 0) { mo_build(GM_PASS); }
GM_HLE_INT (fn_2_18BAF0, A(0), OBJ_SIZE) { mo_18baf0(GM_PASS); }
GM_HLE_INT (fn_2_18BB20, A(0), OBJ_SIZE) { mo_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18BB40, A(0), OBJ_SIZE) { mo_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18BB50, A(0), OBJ_SIZE) { mo_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18BB60, A(0), OBJ_SIZE) { mo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18BBC0, 0, 0) { mo_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18BCA0, 0, 0) { mo_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18BCC0, 0, 0) { ro_build(GM_PASS); }
GM_HLE_INT (fn_2_18BD10, A(0), OBJ_SIZE) { ro_18bd10(GM_PASS); }
GM_HLE_INT (fn_2_18BD40, A(0), OBJ_SIZE) { ro_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18BD60, A(0), OBJ_SIZE) { ro_vf80(GM_PASS); }
GM_HLE_INT (fn_2_18BD70, A(0), OBJ_SIZE) { ro_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18BD80, A(0), OBJ_SIZE) { ro_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18BD90, A(0), OBJ_SIZE) { ro_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18BDF0, 0, 0) { ro_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18BED0, 0, 0) { ro_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18BEF0, 0, 0) { we_build(GM_PASS); }
GM_HLE_INT (fn_2_18BF40, A(0), OBJ_SIZE) { we_18bf40(GM_PASS); }
GM_HLE_INT (fn_2_18BF70, A(0), OBJ_SIZE) { we_vf94(GM_PASS); }
GM_HLE_INT (fn_2_18BF90, A(0), OBJ_SIZE) { we_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18BFA0, A(0), OBJ_SIZE) { we_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18BFB0, A(0), OBJ_SIZE) { we_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18C010, 0, 0) { we_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18C0F0, 0, 0) { we_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18C110, 0, 0) { br_build(GM_PASS); }
GM_HLE_INT (fn_2_18C140, A(0), OBJ_SIZE) { br_ctor(GM_PASS); }
GM_HLE_INT (fn_2_18C200, A(0), OBJ_SIZE) { br_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18C2A0, A(0), OBJ_SIZE) { br_create(GM_PASS); }
GM_HLE_INT (fn_2_18C320, A(0), OBJ_SIZE) { br_draw(GM_PASS); }
GM_HLE_INT (fn_2_18C370, A(0), OBJ_SIZE) { br_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_18C3E0, A(0), OBJ_SIZE) { br_18c3e0(GM_PASS); }
GM_HLE_INT (fn_2_18C590, A(0), OBJ_SIZE) { br_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_18C5B0, A(0), OBJ_SIZE) { br_18c5b0(GM_PASS); }
GM_HLE_INT (fn_2_18C610, A(0), OBJ_SIZE) { br_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_18C670, A(0), OBJ_SIZE) { br_vf80(GM_PASS); }
GM_HLE_INT (fn_2_18C6D0, A(0), OBJ_SIZE) { br_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_18C720, A(0), OBJ_SIZE) { br_vfC0(GM_PASS); }
GM_HLE_INT (fn_2_18C7C0, A(0), OBJ_SIZE) { br_vfC4(GM_PASS); }
GM_HLE_INT (fn_2_18C860, A(0), OBJ_SIZE) { br_vf78(GM_PASS); }
GM_HLE_INT (fn_2_18C870, A(0), OBJ_SIZE) { br_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_18C8F0, A(0), OBJ_SIZE) { br_vf90(GM_PASS); }
GM_HLE_INT (fn_2_18C900, A(0), OBJ_SIZE) { br_vf84(GM_PASS); }
GM_HLE_INT (fn_2_18C950, A(0), OBJ_SIZE) { br_vf88(GM_PASS); }
GM_HLE_INT (fn_2_18CBD0, A(0), OBJ_SIZE) { br_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_18CBF0, A(0), OBJ_SIZE) { br_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_18CC70, A(0), OBJ_SIZE) { br_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_18CC80, A(0), OBJ_SIZE) { br_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_18CC90, A(0), OBJ_SIZE) { br_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_18CCA0, A(0), OBJ_SIZE) { br_vfCC(GM_PASS); }
GM_HLE_INT (fn_2_18CCB0, A(0), OBJ_SIZE) { br_vfD4(GM_PASS); }
GM_HLE_INT (fn_2_18CD50, A(0), OBJ_SIZE) { br_vfD8(GM_PASS); }
GM_HLE_INT (fn_2_18CE30, A(0), OBJ_SIZE) { br_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_18CE40, A(0), OBJ_SIZE) { br_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_18CE80, A(0), OBJ_SIZE) { br_18ce80(GM_PASS); }
GM_HLE_INT (fn_2_18CF00, A(0), OBJ_SIZE) { br_18cf00(GM_PASS); }
GM_HLE_INT (fn_2_18CF80, A(0), OBJ_SIZE) { br_18cf80(GM_PASS); }
GM_HLE_INT (fn_2_18CFC0, A(0), OBJ_SIZE) { br_18cfc0(GM_PASS); }
GM_HLE_INT (fn_2_18D070, A(0), OBJ_SIZE) { br_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_18D080, A(0), OBJ_SIZE) { br_vfEC(GM_PASS); }
GM_HLE_INT (fn_2_18D090, 0, 0) { br_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18D120, 0, 0) { br_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18D140, 0, 0) { pa_build(GM_PASS); }
GM_HLE_INT (fn_2_18D170, A(0), OBJ_SIZE) { pa_ctor(GM_PASS); }
GM_HLE_INT (fn_2_18D1F0, A(0), OBJ_SIZE) { pa_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18D2D0, A(0), OBJ_SIZE) { pa_create(GM_PASS); }
GM_HLE_INT (fn_2_18D390, A(0), OBJ_SIZE) { pa_execute(GM_PASS); }
GM_HLE_INT (fn_2_18D400, A(0), OBJ_SIZE) { pa_draw(GM_PASS); }
GM_HLE_INT (fn_2_18D430, A(0), OBJ_SIZE) { pa_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_18D440, A(0), OBJ_SIZE) { pa_18d440(GM_PASS); }
GM_HLE_INT (fn_2_18D5F0, A(0), OBJ_SIZE) { pa_18d5f0(GM_PASS); }
GM_HLE_INT (fn_2_18D6A0, A(0), OBJ_SIZE) { pa_18d6a0(GM_PASS); }
GM_HLE_INT (fn_2_18D6F0, 0, 0) { pa_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18D780, 0, 0) { pa_destroy(GM_PASS); }
GM_HLE_INT (fn_2_18D7A0, 0, 0) { di_build(GM_PASS); }
GM_HLE_INT (fn_2_18D7D0, A(0), OBJ_SIZE) { di_ctor(GM_PASS); }
GM_HLE_INT (fn_2_18D820, A(0), OBJ_SIZE) { di_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18D8C0, A(0), OBJ_SIZE) { di_create(GM_PASS); }
GM_HLE_INT (fn_2_18D900, A(0), OBJ_SIZE) { di_execute(GM_PASS); }
GM_HLE_INT (fn_2_18D9A0, A(0), OBJ_SIZE) { di_draw(GM_PASS); }
GM_HLE_INT (fn_2_18DA50, A(0), OBJ_SIZE) { di_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_18DA60, A(0), OBJ_SIZE) { di_18da60(GM_PASS); }
GM_HLE_INT (fn_2_18DB50, A(0), OBJ_SIZE) { di_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_18E560, A(0), OBJ_SIZE) { di_18e560(GM_PASS); }
GM_HLE_INT (fn_2_18E570, A(0), OBJ_SIZE) { di_18e570(GM_PASS); }
GM_HLE_INT (fn_2_18E590, A(0), OBJ_SIZE) { di_18e590(GM_PASS); }
GM_HLE_INT (fn_2_18E5B0, A(0), OBJ_SIZE) { di_18e5b0(GM_PASS); }
GM_HLE_INT (fn_2_18E6A0, A(0), OBJ_SIZE) { di_18e6a0(GM_PASS); }
GM_HLE_INT (fn_2_18E6C0, A(0), OBJ_SIZE) { di_18e6c0(GM_PASS); }
GM_HLE_INT (fn_2_18E7B0, A(0), OBJ_SIZE) { di_18e7b0(GM_PASS); }
GM_HLE_INT (fn_2_18E7E0, A(0), OBJ_SIZE) { di_18e7e0(GM_PASS); }
GM_HLE_INT (fn_2_18E7F0, A(0), OBJ_SIZE) { di_18e7f0(GM_PASS); }
GM_HLE_INT (fn_2_18E830, A(0), OBJ_SIZE) { di_18e830(GM_PASS); }
GM_HLE_INT (fn_2_18E880, A(0), OBJ_SIZE) { di_18e880(GM_PASS); }
GM_HLE_INT (fn_2_18EA20, A(0), OBJ_SIZE) { di_18ea20(GM_PASS); }
GM_HLE_INT (fn_2_18EBA0, A(0), OBJ_SIZE) { di_18eba0(GM_PASS); }
GM_HLE_INT (fn_2_18EBF0, A(0), OBJ_SIZE) { di_18ebf0(GM_PASS); }
GM_HLE_INT (fn_2_18ECD0, A(0), OBJ_SIZE) { di_18ecd0(GM_PASS); }
GM_HLE_INT (fn_2_18EDC0, A(0), OBJ_SIZE) { di_18edc0(GM_PASS); }
GM_HLE_INT (fn_2_18EF40, A(0), OBJ_SIZE) { di_18ef40(GM_PASS); }
GM_HLE_INT (fn_2_18EFC0, A(0), OBJ_SIZE) { di_18efc0(GM_PASS); }
GM_HLE_INT (fn_2_18F080, A(0), OBJ_SIZE) { di_18f080(GM_PASS); }
GM_HLE_INT (fn_2_18F0B0, A(0), OBJ_SIZE) { di_18f0b0(GM_PASS); }
GM_HLE_INT (fn_2_18F0D0, A(0), OBJ_SIZE) { di_18f0d0(GM_PASS); }
GM_HLE_INT (fn_2_18F1B0, A(0), OBJ_SIZE) { di_18f1b0(GM_PASS); }
GM_HLE_INT (fn_2_18F230, A(0), OBJ_SIZE) { di_18f230(GM_PASS); }
GM_HLE_INT (fn_2_18F300, 0, 0) { di_sinit(GM_PASS); }
GM_HLE_INT (fn_2_18F390, 0, 0) { di_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmactorsb)
   The functions that work on the object alone (or on a pointer they are given) - the classes'
   small virtuals (the Koopalings' resource names and tables, their constants, the empty ones), the
   flag / state setters, the empty states, the doDeletes, the treasure ship's position copy and its
   parameter's nibble, the Hammer Bro.'s table pick, the director's mode setters - over a scratch
   object with random contents; run once from the fortress's execute (World 1's map has one). Not
   here: what needs the models / animations / effects, the actors' lists or the save's writes, the
   creation, the static inits / destroys. */
#define WB_SCRATCH          0x80380000u
#define WB_SCRATCH_LEN      0x900       /* (the largest class, Kamek's 1,640 bytes and the Hammer Bro.'s 1,972) */
#define WB_S_PTR            (WB_SCRATCH + 0x880)    /* (a pointer argument: a word to clear) */
static const gm_test_t wb_tests[] = {
    GM_TEST(fn_2_182580, 0, ""), GM_TEST(fn_2_182E30, 0, ""), GM_TEST(fn_2_183400, 0, ""), GM_TEST(fn_2_183410, 0, ""),
    GM_TEST(fn_2_183BB0, 0, ""), GM_TEST(fn_2_184230, 0, ""), GM_TEST(fn_2_184400, 0, ""), GM_TEST(fn_2_184410, 0, ""),
    GM_TEST(fn_2_184B40, 0, ""), GM_TEST(fn_2_185000, 0, ""), GM_TEST(fn_2_185920, 0, ""), GM_TEST(fn_2_185D70, 0, ""),
    GM_TEST(fn_2_186050, 0, ""), GM_TEST(fn_2_186210, 0, ""), GM_TEST(fn_2_186240, 0, ""), GM_TEST(fn_2_186B90, 0, ""),
    GM_TEST(fn_2_187170, 0, ""), GM_TEST(fn_2_1871EC, 0, ""), GM_TEST(fn_2_187200, 0, ""), GM_TEST(fn_2_1873A0, 0, "P"),
    GM_TEST(fn_2_187D20, 0, ""), GM_TEST(fn_2_187D30, 0, ""), GM_TEST(fn_2_187D40, 0, ""), GM_TEST(fn_2_187D50, 0, ""),
    GM_TEST(fn_2_187D60, 0, ""), GM_TEST(fn_2_187D70, 0, ""), GM_TEST(fn_2_187EA0, 0, ""), GM_TEST(fn_2_187F10, 0, ""),
    GM_TEST(fn_2_1881B0, 0, ""), GM_TEST(fn_2_1882C0, 0, ""), GM_TEST(fn_2_1883B0, 0, ""), GM_TEST(fn_2_1889B0, 0, ""),
    GM_TEST(fn_2_189400, 0, ""), GM_TEST(fn_2_189940, 0, ""), GM_TEST(fn_2_189F60, 0, ""), GM_TEST(fn_2_18A04C, 0, ""),
    GM_TEST(fn_2_18A2B0, 0, ""), GM_TEST(fn_2_18A2D0, 0, ""), GM_TEST(fn_2_18A2E0, 0, ""), GM_TEST(fn_2_18A650, 0, ""),
    GM_TEST(fn_2_18B300, 0, ""), GM_TEST(fn_2_18B310, 0, ""), GM_TEST(fn_2_18B320, 0, ""), GM_TEST(fn_2_18B330, 0, ""),
    GM_TEST(fn_2_18B4C0, 0, ""), GM_TEST(fn_2_18B4E0, 0, ""), GM_TEST(fn_2_18B4F0, 0, ""), GM_TEST(fn_2_18B6E0, 0, ""),
    GM_TEST(fn_2_18B700, 0, ""), GM_TEST(fn_2_18B710, 0, ""), GM_TEST(fn_2_18B900, 0, ""), GM_TEST(fn_2_18B920, 0, ""),
    GM_TEST(fn_2_18B930, 0, ""), GM_TEST(fn_2_18BB20, 0, ""), GM_TEST(fn_2_18BB40, 0, ""), GM_TEST(fn_2_18BB50, 0, ""),
    GM_TEST(fn_2_18BD40, 0, ""), GM_TEST(fn_2_18BD60, 0, ""), GM_TEST(fn_2_18BD70, 0, ""), GM_TEST(fn_2_18BD80, 0, ""),
    GM_TEST(fn_2_18BF70, 0, ""), GM_TEST(fn_2_18BF90, 0, ""), GM_TEST(fn_2_18BFA0, 0, ""), GM_TEST(fn_2_18C860, 0, ""),
    GM_TEST(fn_2_18CC70, 0, ""), GM_TEST(fn_2_18CC80, 0, ""), GM_TEST(fn_2_18CCA0, 0, ""), GM_TEST(fn_2_18CE30, 0, ""),
    GM_TEST(fn_2_18CE80, 0, "k"), GM_TEST(fn_2_18D070, 0, ""), GM_TEST(fn_2_18D430, 0, ""), GM_TEST(fn_2_18DA50, 0, ""),
    GM_TEST(fn_2_18E560, 0, ""), GM_TEST(fn_2_18E590, 0, ""), GM_TEST(fn_2_18E6A0, 0, ""), GM_TEST(fn_2_18E7B0, 0, "k"),
    GM_TEST(fn_2_18F0B0, 0, ""), GM_TEST(fn_2_18E830, 0, ""),
};
static void wb_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < WB_SCRATCH_LEN; a += 4)
        gm_set_u32(WB_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t a = 172; a < 240; a += 4)                     /* (the position, the floats near it) */
        gm_set_f32(WB_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    for (uint32_t a = 436; a < 452; a += 4)                     /* (the treasure ship's saved position) */
        gm_set_f32(WB_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
}
static uint32_t wb_arg(char k) {
    return k == 'P' ? WB_S_PTR : 0xDEADBEEFu;
}
static void wb_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmactorsb")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { WB_SCRATCH, WB_SCRATCH_LEN };
    const gm_selftest_t t = { "wmactorsb", wb_tests, (int)(sizeof wb_tests / sizeof *wb_tests), 300, r, 1, wb_randomize, wb_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
