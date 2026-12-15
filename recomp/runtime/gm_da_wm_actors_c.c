/* gm_da_wm_actors_c.c - the world map's last actors and the stage actors after them, in d_basesNP
 * linked 0x808FCB60-0x8091579F: the units of the profiles WM_IBARA, WM_JUGEM, WM_KOOPA_CASTLE,
 * WM_KURIBO, WM_PAKKUN, WM_PAKKUNHEAD, (the rest of) WM_PLAYER, WM_PUKU, WM_SURRENDER,
 * YOGAN_INTERMITTENT, AC_YOSHI_EGG, YOSHI_FIRE, AC_ENDING_MAIN, ZOOM_PIPE, ZOOM_PIPE_DOWN, CAMERA and
 * WM_CS_SEQ_MNG, one unit each, in that order: the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-actors-04.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is built by its profile (the WM_ ones are world-map actors: dWmActor_c /
 * dWmDemoActor_c); WM_PLAYER's other functions are in gm_da_wm_player.c. The class names are
 * made from the profile names (dProf_getName) - there is no upstream source. The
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
#define IB_SIZE             708         /* WM_IBARA: daWmIbara_c, the thorns (World 5) */
#define JU_SIZE             2052        /* WM_JUGEM: daWmJugem_c, Lakitu */
#define KC_SIZE             648         /* WM_KOOPA_CASTLE: daWmKoopaCastle_c, Bowser's castle */
#define KU_SIZE             1984        /* WM_KURIBO: daWmKuribo_c, the Goomba */
#define PK_SIZE             2160        /* WM_PAKKUN: daWmPakkun_c, the Piranha Plant */
#define PH_SIZE             852         /* WM_PAKKUNHEAD: daWmPakkunHead_c, the Piranha Plant's head */
#define PL_SIZE             780         /* WM_PLAYER: daWmPlayer_c, the players on the map (the rest of gm_da_wm_player.c) */
#define PU_SIZE             1948        /* WM_PUKU: daWmPuku_c, the Cheep Cheep */
#define SU_SIZE             608         /* WM_SURRENDER: daWmSurrender_c, the white flag */
#define YI_SIZE             2704        /* YOGAN_INTERMITTENT: daYoganIntermittent_c, the intermittent lava */
#define YE_SIZE             1552        /* AC_YOSHI_EGG: daYoshiEgg_c, Yoshi's egg */
#define YF_SIZE             1280        /* YOSHI_FIRE: daYoshiFire_c, Yoshi's fire */
#define EM_SIZE             1048        /* AC_ENDING_MAIN: daEndingMain_c, the ending */
#define ZP_SIZE             1504        /* ZOOM_PIPE: daZoomPipe_c, the zoom pipe */
#define ZD_SIZE             1504        /* ZOOM_PIPE_DOWN: daZoomPipeDown_c, the zoom pipe down */
#define CA_SIZE             900         /* CAMERA: dCamera_c, the stage camera (the profile CAMERA) */
#define CQ_SIZE             468         /* WM_CS_SEQ_MNG: daWmCsSeqMng_c, the world map's cutscene sequence manager */
#define IB_VTABLE           0x80988288u
#define JU_VTABLE           0x80988440u
#define KC_VTABLE           0x80988600u
#define KU_VTABLE           0x80988800u
#define PK_VTABLE           0x809889E0u
#define PH_VTABLE           0x80988C68u
#define PL_VTABLE           0x80989408u
#define PU_VTABLE           0x80989660u
#define SU_VTABLE           0x80989808u
#define YI_VTABLE           0x80989960u
#define YE_VTABLE           0x80989DD0u
#define YF_VTABLE           0x8098A29Cu
#define EM_VTABLE           0x8098A4D0u
#define ZP_VTABLE           0x8098A764u
#define ZD_VTABLE           0x8098A844u
#define CA_VTABLE           0x8098A930u
#define CQ_VTABLE           0x8098A9F0u
#define OBJ_SIZE            2704         /* (the largest: what the verify keeps) */

/* 0x808FCB60: daWmIbara_c build (profile WM_IBARA, 624): new daWmIbara_c */
static void ib_build(GM_CTX) {
    I2_FN(0x808FCB60u);
    R(3) = 708;
    BL(0x808FCB74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FCB80u, hle_fn_2_18F3E0);
    }
}

/* 0x808FCB90: daWmIbara_c::daWmIbara_c() */
static void ib_ctor(GM_CTX) {
    I2_FN(0x808FCB90u);
    NV_R(29, R(3));
    BL(0x808FCBB0u, hle_fn_800F5FD0);
    R(4) = 0x80990000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) - 32120;
    gm_set_u32(R(29) + 388, R(0));
    R(3) = R(29) + 392;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808FCBCCu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(29) + 420;
    BL(0x808FCBD4u, hle_fn_8016A2F0);
    NV_R(30, (R(29) + 432));
    R(3) = R(30);
    BL(0x808FCBE0u, hle___ct__Q23m3d6fanm_cFv);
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
    BL(0x808FCC0Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(29) + 528, R(31));
    R(3) = R(3) - 27272;
    gm_set_u32(R(29) + 488, R(3));
    R(3) = R(29);
}

/* 0x808FCC40: daWmIbara_c::dtor (vtable 0x80988288 + 0x48) */
static void ib_dtor(GM_CTX) {
    I2_FN(0x808FCC40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 488;
        BL(0x808FCC70u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x1B0u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808FCC80u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 420;
        R(4) = (uint32_t)-1;
        BL(0x808FCC8Cu, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808FCC98u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808FCCB0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808FCCBCu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808FCCC8u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808FCCD8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808FCD00: daWmIbara_c::create (vtable 0x80988288 + 0x8) */
static void ib_create(GM_CTX) {
    I2_FN(0x808FCD00u);
    R(0) = (uint32_t)-1;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 540, R(0));
    gm_set_u32(R(3) + 544, R(0));
    gm_set_u32(R(3) + 548, R(0));
    gm_set_u32(R(3) + 552, R(0));
    gm_set_u32(R(3) + 556, R(0));
    gm_set_u32(R(3) + 560, R(0));
    gm_set_u32(R(3) + 564, R(0));
    gm_set_u32(R(3) + 568, R(0));
    gm_set_u32(R(3) + 572, R(0));
    gm_set_u32(R(3) + 576, R(0));
    gm_set_u32(R(3) + 580, R(0));
    gm_set_u32(R(3) + 584, R(0));
    gm_set_u32(R(3) + 588, R(0));
    gm_set_u32(R(3) + 592, R(0));
    gm_set_u32(R(3) + 596, R(0));
    gm_set_u32(R(3) + 600, R(0));
    gm_set_u32(R(3) + 604, R(0));
    BL(0x808FCD60u, hle_fn_2_18FB60);
    R(3) = R(31);
    BL(0x808FCD68u, hle_fn_2_18FE10);
    R(3) = R(31);
    BL(0x808FCD70u, hle_fn_2_18F760);
    R(3) = R(31);
    BL(0x808FCD78u, hle_fn_2_1900C0);
    R(3) = R(31) + 420;
    R(4) = (uint32_t)-1;
    R(5) = 129;
    BL(0x808FCD88u, hle_fn_8016A2A0);
    R(3) = R(31);
    BL(0x808FCD90u, hle_fn_2_18F9B0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 1;
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 11236);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
}

/* 0x808FCDD0: daWmIbara_c::execute (vtable 0x80988288 + 0x20) */
static void ib_execute(GM_CTX) {
    I2_FN(0x808FCDD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(4) - 24148));
    R(3) = R(30);
    BL(0x808FCDFCu, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(29) + 96);
    R(4) = R(3);
    R(3) = R(29);
    R(5) = gm_u8(R(30) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FCE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x808FCE20u, hle_fn_2_18F9B0);
    NV_R(31, gm_u32(R(29) + 492));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(4) = 0x80300000u;
        R(3) = R(31);
        R(4) = R(4) - 31144;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FCE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(12) = gm_u32(R(29) + 488);
        R(3) = R(29) + 488;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FCE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x808FCE94u, hle_fn_2_190160);
    R(12) = gm_u32(R(29) + 420);
    R(3) = R(29) + 420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FCEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FCED0: daWmIbara_c::draw (vtable 0x80988288 + 0x2C) */
static void ib_draw(GM_CTX) {
    I2_FN(0x808FCED0u);
    { uint32_t ea_ = R(3) + 420; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FCEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FCF00: daWmIbara_c::doDelete (vtable 0x80988288 + 0x14) */
static void ib_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808FCF10: (by use) */
static void ib_18f760(GM_CTX) {
    I2_FN(0x808FCF10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80980000u);
    NV_R(30, (R(30) + 32568));
    NV_R(28, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x808FCF54u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 168;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 184;
    R(3) = R(3) + 4;
    BL(0x808FCF6Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(30) + 192;
    BL(0x808FCF7Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 420;
    R(4) = sp + 16;
    R(5) = R(28) + 392;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FCFA0u, hle_fn_8016A3A0);
    R(0) = gm_u32(R(28) + 532);
    NV_R(30, (R(30) + 144));
    R(3) = sp + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(30) + R(0));
    BL(0x808FCFB8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(28) + 432;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(29));
    R(6) = R(28) + 392;
    R(7) = 0;
    BL(0x808FCFD8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(12) = gm_u32(R(28) + 420);
    R(3) = R(28) + 420;
    R(4) = R(28) + 432;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FCFF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(0) = 1;
    gm_set_u8(R(28) + 484, R(0));
    R(3) = R(28) + 432;
    LFS(1, R(31) - 11236);
    BL(0x808FD008u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 11236);
    R(3) = R(28) + 432;
    BL(0x808FD014u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(0) = gm_u32(R(28) + 532);
    R(3) = sp + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(30) + R(0));
    BL(0x808FD028u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 488;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(29));
    R(6) = R(28) + 392;
    R(7) = 0;
    R(8) = 1;
    BL(0x808FD04Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 420);
    R(3) = R(28) + 420;
    R(4) = R(28) + 488;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FD064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 488;
    R(4) = 1;
    R(5) = 0;
    BL(0x808FD074u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) - 11236);
    R(3) = R(28) + 488;
    R(4) = 0;
    BL(0x808FD084u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(31) - 11236);
    R(3) = R(28) + 488;
    R(4) = 0;
    BL(0x808FD094u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(0) = gm_u32(R(28) + 532);
    R(3) = sp + 28;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(30) + R(0));
    BL(0x808FD0A8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u8(R(28) + 536);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 432;
        BL(0x808FD0C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 432;
        BL(0x808FD0CCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808FD0DCu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808FD0ECu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    } else {
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 432;
        BL(0x808FD0FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(28) + 472);
        R(3) = R(28) + 432;
        BL(0x808FD108u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        LFS(1, R(31) - 11236);
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808FD118u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
        LFS(1, R(28) + 472);
        R(3) = R(28) + 488;
        R(4) = 0;
        BL(0x808FD128u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    }
    R(3) = R(28) + 420;
    BL(0x808FD130u, fn_800F2A10);
    R(3) = R(28) + 392;
    BL(0x808FD138u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808FD160: (by use) */
static void ib_18f9b0(GM_CTX) {
    I2_FN(0x808FD160u);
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
    BL(0x808FD1ACu, PSMTXTrans_801C0BD0);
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
    BL(0x808FD1D8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808FD1E4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808FD1F0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808FD1FCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808FD210: daWmIbara_c::processCutsceneCommand (vtable 0x80988288 + 0x60) */
static void ib_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808FD210u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0 && CMPS(R(4), 4) == 0) {
            NV_R(31, 0x80940000u);
            R(4) = 0;
            LFS(1, R(31) - 11232);
            R(3) = R(3) + 488;
            BL(0x808FD25Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
            LFS(1, R(31) - 11232);
            R(3) = R(29) + 432;
            BL(0x808FD268u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = R(29);
            BL(0x808FD270u, hle_fn_2_18FF90);
            R(3) = R(29) + 432;
            BL(0x808FD278u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(4) = 0x80940000u;
                R(3) = 0x80430000u;
                LFS(0, R(4) - 11236);
                R(5) = sp + 8;
                STFS(sp + 8, 0);
                R(4) = 110;
                R(3) = gm_u32(R(3) - 23940);
                R(6) = 1;
                STFS(sp + 12, 0);
                STFS(sp + 16, 0);
                BL(0x808FD2ACu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
        }
        if (CMPS(R(30), 4) == 0) {
            R(3) = R(29) + 488;
            R(4) = 0;
            BL(0x808FD2C0u, hle_isEntryAnimationDone__Q23m3d11anmTexSrt_cFi);
            if (CMPS(R(3), 0) != 0 && (R(3) = R(29) + 432, BL(0x808FD2D0u, hle_isAnimationDone__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
                R(3) = R(29);
                BL(0x808FD2E0u, hle_fn_2_190040);
                R(0) = 1;
                gm_set_u8(R(29) + 313, R(0));
            }
        } else {
            R(0) = 1;
            gm_set_u8(R(29) + 313, R(0));
        }
    }
}

/* 0x808FD310: (by use) */
static void ib_18fb60(GM_CTX) {
    I2_FN(0x808FD310u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    NV_R(30, 0x80980000u);
    NV_R(29, gm_u32(R(3) - 24708));
    NV_R(30, (R(30) + 32568));
    BL(0x808FD338u, hle_fn_2_1713D0);
    R(0) = gm_u32(R(29) + 84);
    NV_R(28, R(3) & 0xFFu);
    NV_R(27, R(0) & 0xFFu);
    R(3) = R(27);
    BL(0x808FD34Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    NV_R(26, gm_u32(R(29) + 96));
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(28);
    BL(0x808FD360u, hle_fn_800BBC70);
    NV_R(25, R(3));
    R(3) = R(28);
    R(4) = R(27);
    R(5) = sp + 8;
    BL(0x808FD374u, hle_fn_800F9370);
    R(0) = R(31) - 4;
    if (CMPU(R(0), 0x1u) > 0) {
        if (CMPS(R(31), 7) != 0) {
            R(3) = sp + 8;
            R(4) = R(30) + 204;
            BL(0x808FD3E0u, hle_strcmp);
            if ((CMPS(R(3), 0) != 0 && (R(3) = sp + 8, R(4) = R(30) + 212, BL(0x808FD3F4u, hle_strcmp), CMPS(R(3), 0) != 0)) || CMPS(R(26), 1) != 0) {
                R(3) = sp + 8;
                R(4) = R(30) + 220;
                BL(0x808FD478u, hle_strcmp);
                if ((CMPS(R(3), 0) != 0 && (R(3) = sp + 8, R(4) = R(30) + 228, BL(0x808FD48Cu, hle_strcmp), CMPS(R(3), 0) != 0)) || CMPS(R(26), 1) != 0) {
                    R(0) = R(26) - 1;
                    if (CMPU(R(0), 0x4u) > 0) {
                        if (CMPS(R(26), 0) == 0) {
                            R(3) = R(29);
                            R(4) = R(28);
                            R(5) = R(25);
                            BL(0x808FD528u, hle_fn_800BBC60);
                            R(3) = R(29);
                            R(4) = R(28);
                            R(5) = R(25);
                            BL(0x808FD538u, hle_fn_800BBC50);
                        }
                    } else {
                        R(3) = R(29);
                        R(4) = R(28);
                        R(5) = R(25);
                        BL(0x808FD54Cu, hle_fn_800BBC60);
                        if (CMPS(R(25), 1) != 0) {
                            if (CMPS(R(25), 2) != 0) {
                                if (CMPS(R(25), 3) == 0) {
                                    R(3) = R(29);
                                    R(4) = R(28);
                                    R(5) = 1;
                                    BL(0x808FD5A0u, hle_fn_800BBC50);
                                }
                            } else {
                                R(3) = R(29);
                                R(4) = R(28);
                                R(5) = 3;
                                BL(0x808FD58Cu, hle_fn_800BBC50);
                            }
                        } else {
                            R(3) = R(29);
                            R(4) = R(28);
                            R(5) = 2;
                            BL(0x808FD578u, hle_fn_800BBC50);
                        }
                    }
                } else {
                    R(3) = R(29);
                    R(4) = R(28);
                    R(5) = R(25);
                    BL(0x808FD4ACu, hle_fn_800BBC60);
                    if (CMPS(R(25), 1) != 0) {
                        if (CMPS(R(25), 2) != 0) {
                            if (CMPS(R(25), 3) == 0) {
                                R(3) = R(29);
                                R(4) = R(28);
                                R(5) = 2;
                                BL(0x808FD500u, hle_fn_800BBC50);
                            }
                        } else {
                            R(3) = R(29);
                            R(4) = R(28);
                            R(5) = 3;
                            BL(0x808FD4ECu, hle_fn_800BBC50);
                        }
                    } else {
                        R(3) = R(29);
                        R(4) = R(28);
                        R(5) = 3;
                        BL(0x808FD4D8u, hle_fn_800BBC50);
                    }
                }
            } else {
                R(3) = R(29);
                R(4) = R(28);
                R(5) = R(25);
                BL(0x808FD414u, hle_fn_800BBC60);
                if (CMPS(R(25), 1) != 0) {
                    if (CMPS(R(25), 2) != 0) {
                        if (CMPS(R(25), 3) == 0) {
                            R(3) = R(29);
                            R(4) = R(28);
                            R(5) = 1;
                            BL(0x808FD468u, hle_fn_800BBC50);
                        }
                    } else {
                        R(3) = R(29);
                        R(4) = R(28);
                        R(5) = 3;
                        BL(0x808FD454u, hle_fn_800BBC50);
                    }
                } else {
                    R(3) = R(29);
                    R(4) = R(28);
                    R(5) = 3;
                    BL(0x808FD440u, hle_fn_800BBC50);
                }
            }
        } else {
            R(3) = R(29);
            R(4) = R(28);
            R(5) = R(25);
            BL(0x808FD3C0u, hle_fn_800BBC60);
            R(3) = R(29);
            R(4) = R(28);
            R(5) = R(25);
            BL(0x808FD3D0u, hle_fn_800BBC50);
        }
    } else {
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(25);
        BL(0x808FD39Cu, hle_fn_800BBC60);
        R(3) = R(29);
        R(4) = R(28);
        R(5) = R(25);
        BL(0x808FD3ACu, hle_fn_800BBC50);
    }
    R(11) = sp + 48;
}

/* 0x808FD5C0: (by use) */
static void ib_18fe10(GM_CTX) {
    I2_FN(0x808FD5C0u);
    NV_R(28, R(3));
    BL(0x808FD5E4u, hle_fn_2_1713D0);
    R(4) = 0x80430000u;
    NV_R(29, R(3) & 0xFFu);
    NV_R(30, gm_u32(R(4) - 24708));
    R(0) = 5;
    R(4) = R(29);
    gm_set_u32(R(28) + 532, R(0));
    R(3) = R(30);
    BL(0x808FD604u, hle_fn_800BBC80);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(29);
    BL(0x808FD614u, hle_fn_800BBC70);
    if (CMPS(R(31), R(3)) == 0) {
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 2) != 0) {
                if (CMPS(R(3), 3) != 0) {
                    R(3) = R(30);
                    R(4) = R(29);
                    R(5) = 1;
                    BL(0x808FD66Cu, hle_fn_800BBC60);
                    R(3) = R(30);
                    R(4) = R(29);
                    R(5) = 2;
                    BL(0x808FD67Cu, hle_fn_800BBC50);
                    R(0) = 0;
                    gm_set_u32(R(28) + 532, R(0));
                } else {
                    R(0) = 1;
                    gm_set_u32(R(28) + 532, R(0));
                }
            } else {
                R(0) = 0;
                gm_set_u32(R(28) + 532, R(0));
            }
        } else {
            R(0) = 3;
            gm_set_u32(R(28) + 532, R(0));
        }
        R(0) = 0;
        gm_set_u8(R(28) + 536, R(0));
    } else {
        if (CMPS(R(31), 1) == 0 && CMPS(R(3), 2) == 0) {
            R(0) = 0;
            gm_set_u32(R(28) + 532, R(0));
        } else {
            if (CMPS(R(31), 1) == 0 && CMPS(R(3), 3) == 0) {
                R(0) = 1;
                gm_set_u32(R(28) + 532, R(0));
            } else {
                if (CMPS(R(31), 2) == 0 && CMPS(R(3), 3) == 0) {
                    R(0) = 2;
                    gm_set_u32(R(28) + 532, R(0));
                } else {
                    if (CMPS(R(31), 3) == 0 && CMPS(R(3), 1) == 0) {
                        R(0) = 3;
                        gm_set_u32(R(28) + 532, R(0));
                    } else {
                        if (CMPS(R(31), 3) == 0 && CMPS(R(3), 2) == 0) {
                            R(0) = 4;
                            gm_set_u32(R(28) + 532, R(0));
                        }
                    }
                }
            }
        }
        R(0) = 1;
        gm_set_u8(R(28) + 536, R(0));
    }
}

/* 0x808FD740: (by use) */
static void ib_18ff90(GM_CTX) {
    I2_FN(0x808FD740u);
    gptr sp = gm_frame_sp;
    NV_R(24, R(3));
    NV_R(29, 0x80990000u);
    NV_R(27, R(24));
    NV_R(25, 0);
    NV_R(29, (R(29) - 32560));
    NV_R(28, 0);
    NV_R(30, 0x80990000u);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(24) + 532);
        R(4) = R(30) - 32220;
        R(0) = (uint32_t)((int32_t)R(0) * 68);
        R(0) = R(28) + R(0);
        NV_R(26, gm_u32(R(29) + R(0)));
        R(3) = R(26);
        BL(0x808FD790u, hle_strcmp);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) - 23956);
            R(6) = R(26);
            R(5) = R(24) + 420;
            R(4) = 45;
            R(7) = 0;
            R(8) = 0;
            BL(0x808FD7B4u, hle_fn_80103410);
            NV_R(25, (R(25) + 1));
            gm_set_u32(R(27) + 540, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(25), 17);
            NV_R(28, (R(28) + 4));
            NV_R(27, (R(27) + 4));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x808FD7F0: (by use) */
static void ib_190040(GM_CTX) {
    I2_FN(0x808FD7F0u);
    NV_R(31, (uint32_t)-1);
    NV_R(30, 0x80430000u);
    NV_R(29, R(3));
    NV_R(28, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + 540);
        if (CMPS(R(4), 0) >= 0) {
            R(3) = gm_u32(R(30) - 23956);
            BL(0x808FD830u, hle_endEffect__18dWmEffectManager_cFi);
            gm_set_u32(R(29) + 540, R(31));
        }
        NV_R(28, (R(28) + 1));
        NV_R(29, (R(29) + 4));
        if (CMPS(R(28), 17) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808FD870: (by use) */
static void ib_1900c0(GM_CTX) {
    I2_FN(0x808FD870u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(29, 0x80990000u);
    NV_R(28, R(26));
    NV_R(27, 0);
    NV_R(29, (R(29) - 32208));
    NV_R(30, 0x80990000u);
    NV_R(31, (uint32_t)-1);
    for (;;) {
        R(3) = gm_u32(R(29) + 0);
        R(4) = R(30) - 32220;
        BL(0x808FD8ACu, hle_strcmp);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(28) + 608, R(31));
        } else {
            R(3) = R(26) + 420;
            BL(0x808FD8C4u, hle_fn_80168400);
            gm_set_u32(sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = gm_u32(R(29) + 0);
            BL(0x808FD8D4u, hle_fn_80164F00);
            gm_set_u32(R(28) + 608, R(3));
        }
        NV_R(27, (R(27) + 1));
        NV_R(28, (R(28) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 21);
        NV_R(29, (R(29) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 48;
}

/* 0x808FD910: (by use) */
static void ib_190160(GM_CTX) {
    I2_FN(0x808FD910u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(5) = 0x80430000u;
    R(4) = 0x80940000u;
    NV_R(27, R(3));
    NV_R(29, gm_u32(R(5) - 23932));
    LFS(31, R(4) - 11228);
    NV_R(30, R(27));
    NV_R(28, 0);
    for (;;) {
        R(5) = gm_u32(R(30) + 608);
        if (CMPS(R(5), 0) >= 0) {
            R(3) = sp + 12;
            R(4) = R(27) + 420;
            BL(0x808FD960u, hle_getModelNodePos__6dWmLibFPCQ23m3d6bmdl_ci);
            LFS(2, sp + 12);
            R(3) = R(27) + 420;
            LFS(1, sp + 16);
            LFS(0, sp + 20);
            STFS(sp + 24, 2);
            STFS(sp + 28, 1);
            STFS(sp + 32, 0);
            STFS(R(27) + 692, 2);
            STFS(R(27) + 696, 1);
            STFS(R(27) + 700, 0);
            STFS(R(27) + 704, 31);
            BL(0x808FD990u, hle_fn_80168400);
            gm_set_u32(sp + 8, R(3));
            R(3) = sp + 8;
            R(4) = gm_u32(R(30) + 608);
            BL(0x808FD9A0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            NV_R(31, R(3));
            R(3) = R(29) + 1272;
            R(4) = R(27) + 692;
            BL(0x808FD9B0u, hle_CheckClipSphere__13dWmViewClip_cFPC9mSphere_c);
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
            NV_R(28, (R(28) + 1));
            NV_R(30, (R(30) + 4));
            if (CMPS(R(28), 21) < 0) {
                GM_LOOP();
                continue;
            }
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x808FDA20: the unit's static init */
static void ib_sinit(GM_CTX) {
    I2_FN(0x808FDA20u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 11240;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 16);
    R(6) = R(6) + 32584;
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 24);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 9552;
    R(5) = R(5) + 3392;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FDA84u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3404, R(0));
}

/* 0x808FDAB0: the unit's static destroy */
static void ib_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 32584;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808FDAD0: daWmJugem_c build (profile WM_JUGEM, 659): new daWmJugem_c */
static void ju_build(GM_CTX) {
    I2_FN(0x808FDAD0u);
    R(3) = 2052;
    BL(0x808FDAE4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FDAF0u, hle_fn_2_190350);
    }
}

/* 0x808FDB00: daWmJugem_c::daWmJugem_c() */
static void ju_ctor(GM_CTX) {
    I2_FN(0x808FDB00u);
    NV_R(29, R(3));
    BL(0x808FDB20u, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(29) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808FDB34u, hle_fn_800F6F40);
    R(4) = 0x80990000u;
    R(3) = R(29) + 1768;
    R(4) = R(4) - 31680;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x808FDB48u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0x80860000u);
    NV_R(31, 0x807C0000u);
    R(3) = R(29) + 1796;
    R(6) = 56;
    R(4) = R(30) - 10512;
    R(5) = R(31) - 30464;
    R(7) = 1;
    BL(0x808FDB68u, __construct_array_802DC9A0);
    R(3) = R(29) + 1852;
    BL(0x808FDB70u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1916;
    BL(0x808FDB78u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1980;
    R(4) = R(30) - 10512;
    R(5) = R(31) - 30464;
    R(6) = 56;
    R(7) = 1;
    BL(0x808FDB90u, __construct_array_802DC9A0);
    R(4) = 0x80940000u;
    R(3) = R(29);
    LFS(0, R(4) - 11064);
    STFS(R(29) + 2044, 0);
}

/* 0x808FDBC0: daWmJugem_c::dtor (vtable 0x80988440 + 0x48) */
static void ju_dtor(GM_CTX) {
    I2_FN(0x808FDBC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 2036);
        R(4) = 0x80990000u;
        R(4) = R(4) - 31680;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808FDC1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = gm_u32(R(29) + 2040);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808FDC40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(31, 0x807C0000u);
        R(3) = R(29) + 1980;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 1;
        BL(0x808FDC58u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1916;
        R(4) = (uint32_t)-1;
        BL(0x808FDC64u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1852;
        R(4) = (uint32_t)-1;
        BL(0x808FDC70u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1796;
        R(4) = R(31) - 30464;
        R(5) = 56;
        R(6) = 1;
        BL(0x808FDC84u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1768;
        R(4) = (uint32_t)-1;
        BL(0x808FDC90u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x808FDC9Cu, hle_fn_800F74A0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808FDCACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x808FDCD0: daWmJugem_c::create (vtable 0x80988440 + 0x8) */
static void ju_create(GM_CTX) {
    I2_FN(0x808FDCD0u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11208));
    NV_R(30, R(3));
    BL(0x808FDCF4u, hle_fn_2_190720);
    LFS(3, R(30) + 172);
    R(0) = R(31) + 24;
    LFS(2, R(30) + 176);
    R(3) = 64;
    LFS(1, R(30) + 180);
    LFS(0, R(31) + 148);
    STFS(R(30) + 296, 3);
    STFS(R(30) + 300, 2);
    STFS(R(30) + 304, 1);
    STFS(R(30) + 308, 0);
    gm_set_u32(R(30) + 1728, R(0));
    BL(0x808FDD24u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80980000u;
        LFS(0, R(31) + 144);
        R(4) = R(4) + 8388;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    gm_set_u32(R(30) + 2036, R(3));
    R(4) = R(31) + 24;
    R(0) = R(4) + 104;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = 64;
    BL(0x808FDD64u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80980000u;
        LFS(0, R(31) + 144);
        R(4) = R(4) + 8388;
        gm_set_u32(R(3) + 0, R(4));
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    gm_set_u32(R(30) + 2040, R(3));
    R(4) = R(31) + 24;
    R(0) = R(4) + 104;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(30);
    BL(0x808FDDA4u, hle_fn_2_190AC0);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FDDB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FDDE0: daWmJugem_c::draw (vtable 0x80988440 + 0x2C) */
static void ju_draw(GM_CTX) {
    I2_FN(0x808FDDE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1852);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1852;
    { ctx->lr = 0x808FDE08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1916);
    R(3) = R(31) + 1916;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FDE1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808FDE28u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808FDE40: daWmJugem_c::doDelete (vtable 0x80988440 + 0x14) */
static void ju_doDelete(GM_CTX) {
    I2_FN(0x808FDE40u);
    NV_R(31, R(3));
    BL(0x808FDE58u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1788);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1796);
        R(3) = R(31) + 1796;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FDE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1852);
        R(3) = R(31) + 1852;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FDE8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1980);
        R(3) = R(31) + 1980;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FDEA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1916);
        R(3) = R(31) + 1916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FDEB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808FDED0: (by use) */
static void ju_190720(GM_CTX) {
    I2_FN(0x808FDED0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(27, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(23, R(3));
    NV_R(27, (R(27) - 31856));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1768;
    BL(0x808FDF0Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(27) + 96;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(27) + 112;
    R(3) = R(3) + 4;
    BL(0x808FDF24u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 32, R(3));
    R(3) = sp + 32;
    R(4) = R(27) + 112;
    BL(0x808FDF34u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(28, R(3));
    R(3) = R(23) + 1852;
    R(4) = sp + 12;
    R(5) = R(23) + 1768;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FDF58u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = sp + 32;
    R(4) = R(27) + 120;
    BL(0x808FDF64u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(23) + 1916;
    R(4) = sp + 8;
    R(5) = R(23) + 1768;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FDF88u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(27) + 72);
    NV_R(26, (R(23) + 1796));
    NV_R(25, (R(27) + 88));
    NV_R(24, (R(23) + 1980));
    R(3) = sp + 32;
    NV_R(30, 0);
    NV_R(31, 0x80940000u);
    BL(0x808FDFA8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(26);
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(28));
    R(6) = R(23) + 1768;
    R(7) = 0;
    BL(0x808FDFC8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u8(R(23) + 1848, R(30));
    R(3) = R(26);
    LFS(1, R(31) - 11056);
    BL(0x808FDFD8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(25) + 0);
    R(3) = sp + 32;
    BL(0x808FDFE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(24);
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(29));
    R(6) = R(23) + 1768;
    R(7) = 0;
    BL(0x808FE004u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u8(R(23) + 2032, R(30));
    R(3) = R(24);
    LFS(1, R(31) - 11056);
    BL(0x808FE014u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(23) + 1852);
    R(3) = R(23) + 1852;
    R(4) = R(26);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FE02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(23) + 1916);
    R(3) = R(23) + 1916;
    R(4) = R(24);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FE044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(23) + 1852;
    BL(0x808FE04Cu, hle_fn_800F2A30);
    R(3) = R(23) + 1916;
    BL(0x808FE054u, hle_fn_800F2A30);
    R(3) = R(23) + 1768;
    BL(0x808FE05Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(27) + 128;
    R(3) = R(23);
    R(6) = R(4);
    R(5) = R(27) + 144;
    R(7) = 1;
    BL(0x808FE074u, hle_fn_800F6710);
    R(11) = sp + 80;
}

/* 0x808FE090: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xC8) */
static void ju_vfC8(GM_CTX) {
    I2_FN(0x808FE090u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 11208));
    NV_R(29, R(3));
    R(3) = gm_u32(R(4) - 24148);
    BL(0x808FE0C0u, hle_GetCutName__11dCsSeqMng_cFv);
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    if (CMPU(R(0), 0x1u) != 0 && (R(0) = gm_u32(R(29) + 1732), CMPS(R(0), 2) != 0)) {
        R(3) = gm_u32(R(29) + 2036);
        BL(0x808FE0E4u, hle_fn_801037C0);
        R(3) = gm_u32(R(29) + 2040);
        BL(0x808FE0ECu, hle_fn_801037C0);
    }
    R(12) = gm_u32(R(29) + 1852);
    R(3) = R(29) + 1852;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FE100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1916);
    R(3) = R(29) + 1916;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FE114u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(29) + 2036);
    NV_R(31, (R(30) + 24));
    R(3) = gm_u32(R(29) + 2040);
    R(5) = 0x80370000u;
    LFS(0, R(4) + 12);
    R(4) = R(5) + 32200;
    LFS(1, R(3) + 12);
    R(3) = R(29) + 124;
    LFS(7, R(4) + 8);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(30) + 160);
    LFS(5, R(30) + 156);
    LFS(0, R(29) + 2044);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d * ctx->f[4].d);
    LFS(6, R(29) + 176);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d * ctx->f[0].d);
    LFS(0, R(31) + 100);
    LFS(3, R(29) + 180);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[6].d + ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d + ctx->f[4].d);
    LFS(4, R(5) + 32200);
    LFS(1, R(29) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(29) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(29) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 260);
    STFS(sp + 40, 1);
    STFS(sp + 48, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    STFS(sp + 28, 4);
    STFS(sp + 36, 7);
    STFS(sp + 32, 0);
    STFS(R(29) + 2044, 0);
    STFS(sp + 44, 2);
    BL(0x808FE1A4u, PSMTXTrans_801C0BD0);
    LFS(1, sp + 28);
    R(3) = sp + 56;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x808FE1B8u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x808FE1C8u, PSMTXConcat_801C0540);
    R(6) = gm_u16(sp + 24);
    R(3) = R(29) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x808FE1F4u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(29) + 1852;
    R(4) = R(29) + 124;
    BL(0x808FE200u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1852;
    R(4) = R(29) + 220;
    BL(0x808FE20Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1852;
    R(4) = 0;
    BL(0x808FE218u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(29) + 1916;
    R(4) = R(29) + 124;
    BL(0x808FE224u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1916;
    R(4) = R(29) + 220;
    BL(0x808FE230u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1916;
    R(4) = 0;
    BL(0x808FE23Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(1, R(31) + 12);
    R(3) = R(29);
    LFS(2, R(31) + 8);
    BL(0x808FE24Cu, hle_fn_800F6910);
}

/* 0x808FE270: (by use) */
static void ju_190ac0(GM_CTX) {
    I2_FN(0x808FE270u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80320000u;
        R(5) = (uint32_t)-1;
        R(4) = R(4) - 16644;
        R(6) = 1;
        BL(0x808FE2A4u, hle_fn_800F7560);
    }
    R(3) = R(31);
    BL(0x808FE2ACu, hle_fn_800F78E0);
}

/* 0x808FE2C0: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x7C) */
static void ju_vf7C(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(4) - 11184);
    hle_fn_800F7CA0(ctx, base);
}

/* 0x808FE2D0: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x80) */
static void ju_vf80(GM_CTX) {
    hle_fn_800F7DA0(ctx, base);
}

/* 0x808FE2E0: daWmJugem_c::processCutsceneCommand (vtable 0x80988440 + 0x60) */
static void ju_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808FE2E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x808FE300u, hle_fn_800F8230);
    if (CMPS(R(3), 0) == 0 && CMPS(R(31), -1) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 313, R(0));
    }
}

/* 0x808FE330: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x78) */
static void ju_vf78(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 11184;
    LFS(1, R(3) + 16);
}

/* 0x808FE340: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x84) */
static void ju_vf84(GM_CTX) {
    I2_FN(0x808FE340u);
    NV_R(31, R(3));
    BL(0x808FE358u, hle_fn_800F84C0);
    R(0) = 1;
    gm_set_u32(R(31) + 1736, R(0));
    gm_set_u32(R(31) + 1740, R(0));
}

/* 0x808FE380: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x88) */
static void ju_vf88(GM_CTX) {
    I2_FN(0x808FE380u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x808FE3ACu, hle_fn_800F8540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1740);
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(30);
                            BL(0x808FE5ACu, hle_fn_800F7AB0);
                            NV_R(31, 1);
                        }
                    } else {
                        NV_R(29, 0x80940000u);
                        R(3) = R(30);
                        LFS(0, R(29) - 11184);
                        STFS(R(30) + 268, 0);
                        BL(0x808FE534u, fn_8006CC00);
                        R(3) = R(30);
                        BL(0x808FE53Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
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
                        BL(0x808FE570u, hle_fn_800F6CD0);
                        R(3) = sp + 20;
                        R(4) = R(30) + 172;
                        BL(0x808FE57Cu, fn_801C1650);
                        BL(0x808FE580u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        R(3) = R(29) - 11184;
                        LFS(0, R(3) + 32);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = R(30);
                            BL(0x808FE598u, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x808FE4E4u, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(30) + 1736);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            R(3) = 2;
                            gm_set_u32(R(30) + 1740, R(3));
                            gm_set_u32(R(30) + 1736, R(0));
                        } else {
                            R(3) = R(30);
                            BL(0x808FE514u, hle_fn_800F6CB0);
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
                    BL(0x808FE444u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) + 1756);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1756, R(0));
                }
                R(6) = 0x80940000u;
                R(7) = 0x80370000u;
                R(6) = R(6) - 11184;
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
                R(6) = 25;
                BL(0x808FE48Cu, hle_fn_800F69F0);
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
                BL(0x808FE4D0u, hle_fn_800F6410);
                R(0) = 3;
                gm_set_u32(R(30) + 1740, R(0));
            }
        } else {
            R(3) = R(30) + 1796;
            BL(0x808FE3ECu, hle_getUpdateRate__Q23m3d6banm_cFv);
            NV_R(29, 0x80940000u);
            R(3) = R(30) + 1796;
            NV_R(29, (R(29) - 11184));
            LFS(0, R(29) + 28);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].u = ctx->f[31].u;
            BL(0x808FE408u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 24);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
                gm_set_u32(R(30) + 1740, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* 0x808FE5E0: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x8C) */
static void ju_vf8C(GM_CTX) {
    I2_FN(0x808FE5E0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(4) = 0x80940000u;
    R(6) = R(6) - 11184;
    LFS(0, R(4) - 11044);
    R(4) = sp + 8;
    LFS(3, R(3) + 176);
    R(5) = R(6) + 56;
    LFS(2, R(6) + 80);
    LFS(1, R(3) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(3, R(3) + 180);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    STFS(sp + 16, 3);
    LFS(1, R(6) + 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    BL(0x808FE630u, hle_fn_800F85F0);
}

/* 0x808FE640: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0x90) */
static void ju_vf90(GM_CTX) {
    R(4) = 2000;
    hle_fn_800F8680(ctx, base);
}

/* 0x808FE650: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xA0) */
static void ju_vfA0(GM_CTX) {
    R(6) = 0x80940000u;
    R(5) = gm_u32(R(3) + 2036);
    R(6) = R(6) - 11184;
    R(4) = 0x80940000u;
    R(0) = R(6) + 112;
    gm_set_u32(R(5) + 60, R(0));
    LFS(1, R(4) - 11064);
    R(4) = 1;
    R(3) = gm_u32(R(3) + 2036);
    R(5) = (uint32_t)-1;
    hle_fn_801038F0(ctx, base);
}

/* 0x808FE680: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xA4) */
static void ju_vfA4(GM_CTX) {
    I2_FN(0x808FE680u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 2036);
    BL(0x808FE69Cu, hle_fn_801037C0);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80940000u;
        R(4) = gm_u32(R(31) + 2036);
        R(5) = R(5) - 11184;
        R(3) = 1;
        R(0) = R(5) + 104;
        gm_set_u32(R(4) + 60, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x808FE6E0: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xB0) */
static void ju_vfB0(GM_CTX) {
    R(3) = (uint32_t)-6000;
}

/* 0x808FE6F0: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xB4) */
static void ju_vfB4(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 11184;
    LFS(1, R(3) + 84);
}

/* 0x808FE700: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xB8) */
static void ju_vfB8(GM_CTX) {
    R(3) = R(3) + 1796;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x808FE710: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xF0) */
static void ju_vfF0(GM_CTX) {
    I2_FN(0x808FE710u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1836);
    R(3) = gm_u32(R(3) + 1744);
    BL(0x808FE738u, hle_getAnmRate__12dWmBgmSync_cFf);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(31) + 1796;
    BL(0x808FE744u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 1836);
    R(4) = 2;
    R(3) = gm_u32(R(31) + 2040);
    R(5) = 1;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d / ctx->f[31].d);
    BL(0x808FE75Cu, hle_fn_801038F0);
}

/* 0x808FE780: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xE8) */
static void ju_vfE8(GM_CTX) {
    R(3) = 0;
}

/* 0x808FE790: daWmJugem_c::(by use) virtual (vtable 0x80988440 + 0xE0) */
static void ju_vfE0(GM_CTX) {
    R(3) = 50;
}

/* 0x808FE7A0: the unit's static init */
static void ju_sinit(GM_CTX) {
    I2_FN(0x808FE7A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 11208;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 168);
    R(6) = R(6) - 31840;
    LFS(1, R(5) + 172);
    LFS(0, R(5) + 176);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 6096;
    R(5) = R(5) + 3408;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FE804u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3420, R(0));
}

/* 0x808FE830: the unit's static destroy */
static void ju_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 31840;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808FE850: daWmKoopaCastle_c build (profile WM_KOOPA_CASTLE, 670): new daWmKoopaCastle_c */
static void kc_build(GM_CTX) {
    I2_FN(0x808FE850u);
    R(3) = 648;
    BL(0x808FE864u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FE870u, hle_fn_2_1910D0);
    }
}

/* 0x808FE880: daWmKoopaCastle_c::daWmKoopaCastle_c() */
static void kc_ctor(GM_CTX) {
    I2_FN(0x808FE880u);
    NV_R(30, R(3));
    BL(0x808FE89Cu, hle_fn_800F5FD0);
    R(4) = 0x80990000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) - 31232;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808FE8B8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 424, R(31));
    R(3) = R(30) + 428;
    BL(0x808FE8C8u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 440;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 3;
    BL(0x808FE8E8u, __construct_array_802DC9A0);
    gm_set_u8(R(30) + 644, R(31));
    R(3) = R(30);
}

/* 0x808FE910: daWmKoopaCastle_c::dtor (vtable 0x80988600 + 0x48) */
static void kc_dtor(GM_CTX) {
    I2_FN(0x808FE910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 3;
        R(3) = R(3) + 440;
        BL(0x808FE94Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x808FE958u, hle_fn_8016A340);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x808FE964u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808FE97Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808FE988u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808FE994u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808FE9A4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808FE9C0: daWmKoopaCastle_c::create (vtable 0x80988600 + 0x8) */
static void kc_create(GM_CTX) {
    I2_FN(0x808FE9C0u);
    NV_R(31, R(3));
    BL(0x808FE9D8u, hle_fn_2_1913B0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 11024);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808FEA04u, hle_fn_2_1914F0);
    R(3) = R(31);
    BL(0x808FEA0Cu, hle_fn_2_1915A0);
    R(3) = 1;
}

/* 0x808FEA30: daWmKoopaCastle_c::execute (vtable 0x80988600 + 0x20) */
static void kc_execute(GM_CTX) {
    I2_FN(0x808FEA30u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808FEA58u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FEA74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 612);
    R(4) = 0x80940000u;
    R(4) = R(4) - 11020;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x808FEA90u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808FEAA8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FEABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808FEAC4u, hle_fn_2_1914F0);
    R(4) = 0x809A0000u;
    R(3) = 1;
    LFS(0, R(4) + 3440);
    R(4) = R(4) + 3440;
    STFS(R(30) + 620, 0);
    LFS(0, R(4) + 4);
    STFS(R(30) + 624, 0);
    LFS(0, R(4) + 8);
    STFS(R(30) + 628, 0);
    LFS(0, R(4) + 12);
    STFS(R(30) + 632, 0);
    LFS(0, R(4) + 16);
    STFS(R(30) + 636, 0);
    LFS(0, R(4) + 20);
    STFS(R(30) + 640, 0);
}

/* 0x808FEB20: daWmKoopaCastle_c::draw (vtable 0x80988600 + 0x2C) */
static void kc_draw(GM_CTX) {
    I2_FN(0x808FEB20u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FEB3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808FEB50: daWmKoopaCastle_c::doDelete (vtable 0x80988600 + 0x14) */
static void kc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808FEB60: (by use) */
static void kc_1913b0(GM_CTX) {
    I2_FN(0x808FEB60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(31, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(31, (R(31) - 31408));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808FEB9Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 136;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 152;
    R(3) = R(3) + 4;
    BL(0x808FEBB4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 424, R(3));
    R(3) = R(24) + 424;
    R(4) = R(31) + 152;
    BL(0x808FEBC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(24) + 428;
    R(4) = sp + 8;
    R(5) = R(24) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FEBE8u, hle_fn_8016A3A0);
    NV_R(27, 0x80940000u);
    NV_R(29, (R(31) + 124));
    NV_R(26, R(24));
    NV_R(28, (R(24) + 440));
    NV_R(27, (R(27) - 11008));
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(24) + 424;
        BL(0x808FEC10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(30));
        R(6) = R(24) + 396;
        R(7) = 0;
        BL(0x808FEC30u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 492, R(0));
        LFS(1, R(31) - 10996);
        BL(0x808FEC44u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 10996);
        R(3) = R(28);
        BL(0x808FEC50u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(25, (R(25) + 1));
        NV_R(28, (R(28) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 3);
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
    BL(0x808FEC74u, hle_fn_800F2A20);
    R(3) = R(24) + 396;
    BL(0x808FEC7Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808FECA0: (by use) */
static void kc_1914f0(GM_CTX) {
    I2_FN(0x808FECA0u);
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
    BL(0x808FECECu, PSMTXTrans_801C0BD0);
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
    BL(0x808FED18u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808FED24u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808FED30u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808FED3Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808FED50: (by use) */
static void kc_1915a0(GM_CTX) {
    I2_FN(0x808FED50u);
    R(6) = 0;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = (uint32_t)-1;
    NV_R(29, R(3));
    gm_set_u8(R(3) + 617, R(6));
    NV_R(31, gm_u32(R(5) - 24148));
    NV_R(30, gm_u32(R(4) - 24160));
    gm_set_u32(R(3) + 608, R(0));
    gm_set_u8(R(3) + 616, R(6));
    BL(0x808FED94u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x808FEDA4u, hle_fn_800FD820);
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x2u) > 0) {
            if (CMPS(R(3), 6) != 0) {
                if (CMPS(R(3), 5) != 0 && CMPS(R(3), 7) != 0) {
                    if (CMPS(R(3), 0) == 0 || CMPS(R(3), 8) == 0) {
                        R(3) = R(29);
                        BL(0x808FEE8Cu, hle_fn_800FD880);
                        if (CMPS(R(3), 0) == 0) {
                            R(0) = 1;
                            gm_set_u8(R(29) + 616, R(0));
                            R(3) = R(29) + 428;
                            R(4) = R(29) + 440;
                            R(12) = gm_u32(R(29) + 428);
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808FEEB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(3) = 0x80940000u;
                            LFS(1, R(29) + 480);
                            LFS(0, R(3) - 10992);
                            R(3) = R(29) + 440;
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                            BL(0x808FEECCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(3) = R(29);
                            BL(0x808FEED4u, hle_fn_2_191B40);
                        }
                    }
                } else {
                    R(12) = gm_u32(R(29) + 428);
                    R(3) = R(29) + 428;
                    R(4) = R(29) + 440;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808FEE60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = 0x80940000u;
                    R(3) = R(29) + 440;
                    LFS(1, R(4) - 10996);
                    BL(0x808FEE70u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 9;
                    gm_set_u32(R(29) + 608, R(0));
                    R(3) = R(29);
                    BL(0x808FEE80u, hle_fn_2_191B40);
                }
            } else {
                R(3) = R(29);
                BL(0x808FEDE4u, hle_fn_800FD880);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 10;
                    gm_set_u32(R(29) + 608, R(0));
                } else {
                    R(0) = 11;
                    gm_set_u32(R(29) + 608, R(0));
                }
                R(3) = R(29);
                BL(0x808FEE08u, hle_fn_2_191B40);
            }
        } else {
            R(12) = gm_u32(R(29) + 428);
            R(3) = R(29) + 428;
            R(4) = R(29) + 440;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808FEE24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80940000u;
            R(3) = R(29) + 440;
            LFS(1, R(4) - 10996);
            BL(0x808FEE34u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(0) = 9;
            gm_set_u32(R(29) + 608, R(0));
            R(3) = R(29);
            BL(0x808FEE44u, hle_fn_2_191B40);
        }
    } else {
        R(3) = R(29);
        BL(0x808FEEE0u, hle_fn_800FD820);
        if (CMPS(R(3), 1) == 0) {
            R(0) = 10;
            gm_set_u32(R(29) + 608, R(0));
        }
    }
    R(4) = gm_u32(R(29) + 608);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        R(7) = 200;
        BL(0x808FEF10u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
    R(3) = R(29);
    BL(0x808FEF18u, hle_fn_2_191790);
}

/* 0x808FEF40: (by use) */
static void kc_191790(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 612, R(0));
}

/* 0x808FEF50: (by use) a state (the member pointer at 0x8093D4F4) */
static void kc_state0(GM_CTX) {
}

/* 0x808FEF60: daWmKoopaCastle_c::processCutsceneCommand (vtable 0x80988600 + 0x60) */
static void kc_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808FEF60u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 131) != 0) {
                if (CMPS(R(4), 95) != 0) {
                    if (CMPS(R(4), 17) != 0) {
                        if (CMPS(R(4), 19) != 0) {
                            if (CMPS(R(4), 20) != 0) {
                                if (CMPS(R(4), 18) == 0) {
                                    R(4) = 0;
                                    R(3) = R(3) + 428;
                                    BL(0x808FF1E4u, hle_fn_80168520);
                                    R(12) = gm_u32(R(30) + 428);
                                    R(3) = R(30) + 428;
                                    R(4) = R(30) + 552;
                                    R(12) = gm_u32(R(12) + 24);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x808FF1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(4) = 0x80940000u;
                                    R(3) = R(30) + 552;
                                    LFS(1, R(4) - 10996);
                                    BL(0x808FF20Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                    R(4) = 0x80940000u;
                                    R(3) = R(30) + 552;
                                    LFS(1, R(4) - 10992);
                                    BL(0x808FF21Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                    R(3) = 0x80430000u;
                                    R(5) = R(30) + 172;
                                    R(3) = gm_u32(R(3) - 23940);
                                    R(4) = 47;
                                    R(6) = 1;
                                    BL(0x808FF234u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                                }
                            } else {
                                R(4) = 0;
                                R(3) = R(3) + 428;
                                BL(0x808FF184u, hle_fn_80168520);
                                R(12) = gm_u32(R(30) + 428);
                                R(3) = R(30) + 428;
                                R(4) = R(30) + 496;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808FF19Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(4) = 0x80940000u;
                                R(3) = R(30) + 496;
                                LFS(1, R(4) - 10996);
                                BL(0x808FF1ACu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                R(4) = 0x80940000u;
                                R(3) = R(30) + 496;
                                LFS(1, R(4) - 10992);
                                BL(0x808FF1BCu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(30) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 48;
                                R(6) = 1;
                                BL(0x808FF1D4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        } else {
                            R(0) = gm_u8(R(3) + 616);
                            if (CMPS(R(0), 0) == 0) {
                                R(4) = 0;
                                R(3) = R(3) + 428;
                                BL(0x808FF124u, hle_fn_80168520);
                                R(12) = gm_u32(R(30) + 428);
                                R(3) = R(30) + 428;
                                R(4) = R(30) + 440;
                                R(12) = gm_u32(R(12) + 24);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808FF13Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(4) = 0x80940000u;
                                R(3) = R(30) + 440;
                                LFS(1, R(4) - 10996);
                                BL(0x808FF14Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                R(4) = 0x80940000u;
                                R(3) = R(30) + 440;
                                LFS(1, R(4) - 10992);
                                BL(0x808FF15Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 0x80430000u;
                                R(5) = R(30) + 172;
                                R(3) = gm_u32(R(3) - 23940);
                                R(4) = 46;
                                R(6) = 1;
                                BL(0x808FF174u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                            }
                        }
                    } else {
                        R(0) = gm_u8(R(3) + 616);
                        if (CMPS(R(0), 0) == 0) {
                            R(4) = 0;
                            R(3) = R(3) + 428;
                            BL(0x808FF0B8u, hle_fn_80168520);
                            R(12) = gm_u32(R(30) + 428);
                            R(3) = R(30) + 428;
                            R(4) = R(30) + 440;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808FF0D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(4) = 0x80940000u;
                            R(3) = R(30) + 440;
                            LFS(1, R(4) - 10996);
                            BL(0x808FF0E0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(4) = 0x80940000u;
                            R(3) = R(30) + 440;
                            LFS(1, R(4) - 10992);
                            BL(0x808FF0F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(30) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 46;
                            R(6) = 1;
                            BL(0x808FF108u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    }
                } else {
                    BL(0x808FEFD0u, hle_fn_800F60E0);
                    if (CMPS(R(3), 0) != 0 && (R(3) = R(30), BL(0x808FEFE0u, hle_fn_800FD800), CMPS(R(3), 4) == 0)) {
                        R(3) = R(30);
                        BL(0x808FEFF0u, hle_fn_800FD820);
                        if (CMPS(R(3), 4) != 0 && (R(3) = R(30), BL(0x808FF000u, hle_fn_800FD820), CMPS(R(3), 7) != 0)) {
                            R(12) = gm_u32(R(30) + 96);
                            R(3) = R(30);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808FF084u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            R(0) = 0;
                            gm_set_u8(R(30) + 616, R(0));
                            R(3) = R(30) + 428;
                            R(4) = 0;
                            BL(0x808FF01Cu, hle_fn_80168520);
                            R(12) = gm_u32(R(30) + 428);
                            R(3) = R(30) + 428;
                            R(4) = R(30) + 496;
                            R(12) = gm_u32(R(12) + 24);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808FF034u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(4) = 0x80940000u;
                            R(3) = R(30) + 496;
                            LFS(1, R(4) - 10996);
                            BL(0x808FF044u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(4) = 0x80940000u;
                            R(3) = R(30) + 496;
                            LFS(1, R(4) - 10992);
                            BL(0x808FF054u, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = 0x80430000u;
                            R(5) = R(30) + 172;
                            R(3) = gm_u32(R(3) - 23940);
                            R(4) = 48;
                            R(6) = 1;
                            BL(0x808FF06Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        }
                    } else {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808FF09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(3) + 644, R(0));
            }
        }
        if (CMPS(R(31), 17) != 0 && CMPS(R(31), 19) != 0) {
            if (CMPS(R(31), 20) != 0) {
                if (CMPS(R(31), 18) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(30) + 313, R(0));
                } else {
                    R(3) = R(30) + 552;
                    BL(0x808FF2B0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(30) + 616, R(0));
                        gm_set_u8(R(30) + 313, R(0));
                    }
                }
            } else {
                R(3) = R(30) + 496;
                BL(0x808FF28Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0;
                    R(0) = 1;
                    gm_set_u8(R(30) + 616, R(3));
                    gm_set_u8(R(30) + 313, R(0));
                }
            }
        } else {
            R(3) = R(30) + 440;
            BL(0x808FF260u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0 || (R(0) = gm_u8(R(30) + 616), CMPS(R(0), 0) != 0)) {
                R(0) = 1;
                gm_set_u8(R(30) + 616, R(0));
                gm_set_u8(R(30) + 313, R(0));
            }
        }
    }
}

/* 0x808FF2F0: (by use) */
static void kc_191b40(GM_CTX) {
    I2_FN(0x808FF2F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 617);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 617, R(0));
        R(5) = 0x80990000u;
        R(3) = sp + 8;
        R(5) = R(5) - 31240;
        R(4) = R(31) + 428;
        BL(0x808FF32Cu, hle_fn_800FC4F0);
        LFS(2, sp + 8);
        R(4) = R(31);
        LFS(1, sp + 12);
        R(6) = sp + 20;
        LFS(0, sp + 16);
        R(3) = 669;
        STFS(sp + 20, 2);
        R(7) = 0;
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        R(5) = gm_u32(R(31) + 4);
        BL(0x808FF35Cu, hle_fn_800F2A00);
    }
}

/* 0x808FF370: (by use) */
static void kc_191bc0(GM_CTX) {
    I2_FN(0x808FF370u);
    R(3) = 670;
    R(4) = 0;
    BL(0x808FF388u, hle_search__7fBase_cF6ActorsP7fBase_c);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(3) + 644);
    } else {
        R(3) = 0;
    }
}

/* 0x808FF3B0: the unit's static init */
static void kc_sinit(GM_CTX) {
    I2_FN(0x808FF3B0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80990000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) - 31392;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 11024));
    R(4) = R(4) - 2912;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 36);
    NV_R(30, (R(30) + 3424));
    LFS(1, R(31) + 40);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 44);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808FF420u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 40);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 28);
        R(3) = R(30) + 16;
        LFS(0, R(31) + 52);
        R(0) = 1;
        LFS(1, R(31) + 48);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        STFS(R(30) + 16, 2);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        STFS(sp + 8, 2);
        STFS(sp + 12, 2);
        STFS(sp + 16, 0);
        STFS(R(3) + 12, 2);
        STFS(R(3) + 16, 2);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(30) + 40, R(0));
    }
}

/* 0x808FF4A0: the unit's static destroy */
static void kc_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 31392;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808FF4C0: daWmKuribo_c build (profile WM_KURIBO, 655): new daWmKuribo_c */
static void ku_build(GM_CTX) {
    I2_FN(0x808FF4C0u);
    R(3) = 1984;
    BL(0x808FF4D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808FF4E0u, hle_fn_2_191D40);
    }
}

/* 0x808FF4F0: daWmKuribo_c::daWmKuribo_c() */
static void ku_ctor(GM_CTX) {
    I2_FN(0x808FF4F0u);
    NV_R(30, R(3));
    BL(0x808FF50Cu, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(30) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808FF520u, hle_fn_800F6F40);
    R(4) = 0x80990000u;
    R(3) = R(30) + 1768;
    R(4) = R(4) - 30720;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808FF534u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(30) + 1796;
    BL(0x808FF53Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = 0x80330000u;
    NV_R(31, 0);
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 1860, R(3));
    R(3) = R(30) + 1872;
    gm_set_u32(R(30) + 1864, R(31));
    gm_set_u32(R(30) + 1868, R(31));
    BL(0x808FF55Cu, hle___ct__12mAllocator_cFv);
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
    BL(0x808FF58Cu, __construct_array_802DC9A0);
    R(3) = R(30);
}

/* 0x808FF5B0: daWmKuribo_c::dtor (vtable 0x80988800 + 0x48) */
static void ku_dtor(GM_CTX) {
    I2_FN(0x808FF5B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 1904;
        BL(0x808FF5ECu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1860;
        R(4) = (uint32_t)-1;
        BL(0x808FF5F8u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1796;
        R(4) = (uint32_t)-1;
        BL(0x808FF604u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1768;
        R(4) = (uint32_t)-1;
        BL(0x808FF610u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808FF61Cu, hle_fn_800F74A0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808FF62Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808FF650: daWmKuribo_c::create (vtable 0x80988800 + 0x8) */
static void ku_create(GM_CTX) {
    I2_FN(0x808FF650u);
    NV_R(31, R(3));
    BL(0x808FF668u, hle_fn_2_191FF0);
    R(3) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(0, R(3) - 10780);
    R(4) = 0x80940000u;
    LFS(2, R(31) + 176);
    R(4) = R(4) - 10952;
    LFS(1, R(31) + 180);
    R(3) = R(31);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    gm_set_u32(R(31) + 1728, R(4));
    BL(0x808FF6A0u, hle_fn_2_192200);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FF6B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(31) + 1740, R(0));
    R(3) = 1;
    gm_set_u8(R(31) + 1960, R(0));
}

/* 0x808FF6E0: daWmKuribo_c::draw (vtable 0x80988800 + 0x2C) */
static void ku_draw(GM_CTX) {
    I2_FN(0x808FF6E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1796);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1796;
    { ctx->lr = 0x808FF708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808FF714u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808FF730: daWmKuribo_c::doDelete (vtable 0x80988800 + 0x14) */
static void ku_doDelete(GM_CTX) {
    I2_FN(0x808FF730u);
    NV_R(31, R(3));
    BL(0x808FF748u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1788);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1904);
        R(3) = R(31) + 1904;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FF768u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1796);
        R(3) = R(31) + 1796;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808FF77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808FF7A0: (by use) */
static void ku_191ff0(GM_CTX) {
    I2_FN(0x808FF7A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(26, R(3));
    NV_R(28, (R(28) - 30968));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1768;
    BL(0x808FF7DCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 80;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 100;
    R(3) = R(3) + 4;
    BL(0x808FF7F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(28) + 100;
    BL(0x808FF804u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(26) + 1796;
    R(4) = sp + 8;
    R(5) = R(26) + 1768;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x808FF828u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(28) + 72);
    NV_R(27, (R(26) + 1904));
    R(3) = sp + 28;
    NV_R(30, 0);
    NV_R(31, 0x80940000u);
    BL(0x808FF840u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(27);
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(29));
    R(6) = R(26) + 1768;
    R(7) = 0;
    BL(0x808FF860u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u8(R(26) + 1956, R(30));
    R(3) = R(27);
    LFS(1, R(31) - 10776);
    BL(0x808FF870u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = gm_u32(R(28) + 76);
    R(3) = sp + 28;
    BL(0x808FF87Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(26) + 1860;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(29));
    R(6) = R(26) + 1768;
    R(7) = 0;
    R(8) = 1;
    BL(0x808FF8A0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(26) + 1860;
    R(4) = 0;
    R(5) = 0;
    BL(0x808FF8B0u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, R(31) - 10776);
    R(3) = R(26) + 1860;
    R(4) = 0;
    BL(0x808FF8C0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(12) = gm_u32(R(26) + 1796);
    R(3) = R(26) + 1796;
    R(4) = R(27);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FF8D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(26) + 1796);
    R(3) = R(26) + 1796;
    R(4) = R(26) + 1860;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808FF8F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26);
    BL(0x808FF8F8u, hle_fn_800F87E0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80940000u;
        R(3) = R(27);
        LFS(1, R(4) - 10772);
        BL(0x808FF910u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(26) + 1796;
    BL(0x808FF918u, hle_fn_800F2A30);
    R(3) = R(26) + 1768;
    BL(0x808FF920u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(28) + 108;
    R(3) = R(26);
    R(6) = R(4);
    R(5) = R(28) + 128;
    R(7) = 1;
    BL(0x808FF938u, hle_fn_800F6710);
    R(11) = sp + 64;
}

/* 0x808FF950: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xC8) */
static void ku_vfC8(GM_CTX) {
    I2_FN(0x808FF950u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1860);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1860;
    { ctx->lr = 0x808FF978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    R(4) = R(4) - 10952;
    LFS(1, R(3) - 10768);
    LFS(2, R(4) + 12);
    R(3) = R(31);
    LFS(3, R(4) + 8);
    R(4) = R(31) + 1796;
    BL(0x808FF99Cu, hle_fn_800F8820);
}

/* 0x808FF9B0: (by use) */
static void ku_192200(GM_CTX) {
    I2_FN(0x808FF9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 16) & 0xFFu;
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80990000u;
        R(3) = gm_u32(R(3) - 24180);
        R(4) = R(4) - 30824;
        R(5) = R(31) + 172;
        BL(0x808FF9ECu, hle_fn_801006E0);
        R(3) = 0x80940000u;
        R(0) = (uint32_t)-1;
        LFS(0, R(3) - 10764);
        R(3) = 0;
        gm_set_u8(R(31) + 1752, R(3));
        gm_set_u32(R(31) + 1756, R(0));
        gm_set_u32(R(31) + 1760, R(0));
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(31) + 220, 0);
        STFS(R(31) + 224, 0);
        STFS(R(31) + 228, 0);
    } else {
        R(0) = R(4) & 0xFu;
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(4) = 0x80320000u;
                R(5) = (uint32_t)-1;
                R(4) = R(4) - 16608;
                R(6) = 1;
                BL(0x808FFA64u, hle_fn_800F7560);
            }
        } else {
            R(4) = 0x80320000u;
            R(5) = (uint32_t)-1;
            R(4) = R(4) - 16644;
            R(6) = 0;
            BL(0x808FFA4Cu, hle_fn_800F7560);
        }
    }
    R(3) = R(31);
    BL(0x808FFA6Cu, hle_fn_800F78E0);
}

/* 0x808FFA80: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x7C) */
static void ku_vf7C(GM_CTX) {
    I2_FN(0x808FFA80u);
    R(4) = 0x80940000u;
    LFS(1, R(4) - 10952);
    NV_R(31, R(3));
    BL(0x808FFAA0u, hle_fn_800F7CA0);
    R(0) = gm_u32(R(31) + 1760);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0x80430000u;
        R(6) = 0x80990000u;
        R(3) = gm_u32(R(3) - 23956);
        R(5) = R(31) + 1796;
        R(6) = R(6) - 30816;
        R(4) = 2;
        R(7) = 0;
        R(8) = 0;
        BL(0x808FFAD0u, hle_fn_80103410);
        gm_set_u32(R(31) + 1760, R(3));
    }
}

/* 0x808FFAF0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x80) */
static void ku_vf80(GM_CTX) {
    I2_FN(0x808FFAF0u);
    NV_R(30, R(3));
    BL(0x808FFB0Cu, hle_fn_800F7DA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(30);
        BL(0x808FFB20u, hle_fn_800F8AD0);
        R(3) = R(30);
        BL(0x808FFB28u, hle_fn_800F8A80);
    }
    R(3) = R(31);
}

/* 0x808FFB50: daWmKuribo_c::processCutsceneCommand (vtable 0x80988800 + 0x60) */
static void ku_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808FFB50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x808FFB70u, hle_fn_800F8230);
    if (CMPS(R(3), 0) == 0 && CMPS(R(31), -1) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 313, R(0));
    }
}

/* 0x808FFBA0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x78) */
static void ku_vf78(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 10952;
    LFS(1, R(3) + 16);
}

/* 0x808FFBB0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x84) */
static void ku_vf84(GM_CTX) {
    I2_FN(0x808FFBB0u);
    NV_R(30, R(3));
    BL(0x808FFBCCu, hle_fn_800F84C0);
    NV_R(31, 1);
    R(0) = 2;
    gm_set_u32(R(30) + 1736, R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + 1740, R(0));
    BL(0x808FFBE4u, hle_fn_800F8AD0);
    gm_set_u8(R(30) + 1960, R(31));
}

/* 0x808FFC00: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x88) */
static void ku_vf88(GM_CTX) {
    I2_FN(0x808FFC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x808FFC2Cu, hle_fn_800F8540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1740);
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(30);
                            BL(0x808FFE48u, hle_fn_800F7AB0);
                            NV_R(31, 1);
                        }
                    } else {
                        NV_R(29, 0x80940000u);
                        R(3) = R(30);
                        LFS(0, R(29) - 10952);
                        STFS(R(30) + 268, 0);
                        BL(0x808FFDD0u, fn_8006CC00);
                        R(3) = R(30);
                        BL(0x808FFDD8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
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
                        BL(0x808FFE0Cu, hle_fn_800F6CD0);
                        R(3) = sp + 20;
                        R(4) = R(30) + 172;
                        BL(0x808FFE18u, fn_801C1650);
                        BL(0x808FFE1Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        R(3) = R(29) - 10952;
                        LFS(0, R(3) + 32);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = R(30);
                            BL(0x808FFE34u, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x808FFD64u, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(5) = R(30) + 172;
                        R(3) = gm_u32(R(3) - 23956);
                        R(4) = 12;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x808FFD88u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(3) = gm_u32(R(30) + 1736);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            R(3) = 2;
                            gm_set_u32(R(30) + 1740, R(3));
                            gm_set_u32(R(30) + 1736, R(0));
                        } else {
                            R(3) = R(30);
                            BL(0x808FFDB0u, hle_fn_800F6CB0);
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
                    BL(0x808FFCC4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) + 1756);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1756, R(0));
                }
                R(6) = 0x80940000u;
                R(7) = 0x80370000u;
                R(6) = R(6) - 10952;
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
                BL(0x808FFD0Cu, hle_fn_800F69F0);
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
                BL(0x808FFD50u, hle_fn_800F6410);
                R(0) = 3;
                gm_set_u32(R(30) + 1740, R(0));
            }
        } else {
            R(3) = R(30) + 1904;
            BL(0x808FFC6Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
            NV_R(29, 0x80940000u);
            R(3) = R(30) + 1904;
            NV_R(29, (R(29) - 10952));
            LFS(0, R(29) + 28);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].u = ctx->f[31].u;
            BL(0x808FFC88u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 24);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
                gm_set_u32(R(30) + 1740, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* 0x808FFE80: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x8C) */
static void ku_vf8C(GM_CTX) {
    I2_FN(0x808FFE80u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(4) = 0x80940000u;
    R(6) = R(6) - 10952;
    LFS(0, R(4) - 10760);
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
    BL(0x808FFED8u, hle_fn_800F85F0);
    R(0) = 1;
    gm_set_u8(R(31) + 1960, R(0));
}

/* 0x808FFF00: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0x90) */
static void ku_vf90(GM_CTX) {
    R(4) = 2000;
    hle_fn_800F8680(ctx, base);
}

/* 0x808FFF10: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xCC) */
static void ku_vfCC(GM_CTX) {
}

/* 0x808FFF20: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xA0) */
static void ku_vfA0(GM_CTX) {
    I2_FN(0x808FFF20u);
    R(6) = 0x80940000u;
    R(7) = 0x80370000u;
    R(6) = R(6) - 10952;
    LFS(1, R(6) + 48);
    R(4) = R(3) + 172;
    LFS(3, R(6) + 4);
    R(7) = R(7) + 32224;
    NV_R(31, R(3));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[3].d);
    LFS(0, R(6) + 52);
    LFS(1, R(6) + 40);
    R(5) = 0;
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
    R(6) = 20;
    BL(0x808FFF6Cu, hle_fn_800F69F0);
    R(0) = 1;
    gm_set_u32(R(31) + 1748, R(0));
    R(3) = R(31);
    gm_set_u8(R(31) + 1960, R(0));
    BL(0x808FFF80u, hle_fn_800F8AD0);
}

/* 0x808FFFA0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xA4) */
static void ku_vfA4(GM_CTX) {
    I2_FN(0x808FFFA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1748);
    if (CMPS(R(0), 0) > 0) {
        BL(0x808FFFC4u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            R(5) = R(31) + 172;
            R(3) = gm_u32(R(3) - 23956);
            R(4) = 12;
            R(6) = 0;
            R(7) = 0;
            BL(0x808FFFE8u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(0) = gm_u32(R(31) + 1748);
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 1748, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(31) + 1960, R(0));
                R(3) = 1;
                return;
            } else {
                R(6) = 0x80940000u;
                R(7) = 0x80370000u;
                R(6) = R(6) - 10952;
                R(3) = R(31);
                LFS(1, R(6) + 48);
                R(4) = R(31) + 172;
                LFS(3, R(6) + 4);
                R(7) = R(7) + 32224;
                LFS(0, R(6) + 52);
                R(5) = 0;
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[3].d);
                LFS(1, R(6) + 40);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
                R(6) = 20;
                BL(0x80900044u, hle_fn_800F69F0);
            }
        }
        R(3) = 0;
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 1960, R(0));
        R(3) = 1;
    }
}

/* 0x80900070: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xB0) */
static void ku_vfB0(GM_CTX) {
    R(3) = 0;
}

/* 0x80900080: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xB4) */
static void ku_vfB4(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 10952;
    LFS(1, R(3) + 84);
}

/* 0x80900090: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xB8) */
static void ku_vfB8(GM_CTX) {
    R(3) = R(3) + 1904;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x809000A0: (by use) */
static void ku_1928f0(GM_CTX) {
}

/* 0x809000B0: (by use) */
static void ku_192900(GM_CTX) {
    I2_FN(0x809000B0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1964);
    NV_R(30, 0x80940000u);
    NV_R(31, 0x80990000u);
    NV_R(28, R(3));
    cr_cmp_u(ctx, 0, R(0), 0xFu);
    NV_R(30, (R(30) - 10968));
    NV_R(31, (R(31) - 30968));
    NV_R(29, 0);
    if (!(CR_BIT(ctx, 1))) {
        R(4) = 0x80990000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) - 30788;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x80900100u:
            LFS(0, R(3) + 180);
            R(4) = 0x80430000u;
            LFS(1, R(3) + 176);
            R(5) = R(31) + 164;
            LFS(2, R(3) + 172);
            R(3) = sp + 32;
            STFS(sp + 68, 2);
            R(4) = gm_u32(R(4) - 24180);
            STFS(sp + 72, 1);
            STFS(sp + 76, 0);
            BL(0x8090012Cu, hle_fn_80100270);
            R(5) = R(30) + 16;
            LFS(3, sp + 40);
            LFS(2, R(5) + 112);
            R(7) = 0x80370000u;
            LFS(1, R(5) + 4);
            R(3) = R(28);
            LFS(0, R(5) + 116);
            R(4) = sp + 68;
            STFS(sp + 76, 3);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
            LFS(1, R(5) + 104);
            R(7) = R(7) + 32224;
            R(5) = 0;
            R(6) = 20;
            BL(0x8090016Cu, hle_fn_800F69F0);
            R(3) = 0x80430000u;
            R(5) = R(28) + 172;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 101;
            R(6) = 1;
            BL(0x80900184u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(0) = 1;
            gm_set_u32(R(28) + 1964, R(0));
            break;
        case 0x80900190u:
            BL(0x80900194u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 90;
                gm_set_u32(R(28) + 1968, R(0));
                R(3) = 0x80430000u;
                R(5) = R(28) + 172;
                R(3) = gm_u32(R(3) - 23956);
                R(4) = 12;
                R(6) = 0;
                R(7) = 0;
                BL(0x809001C0u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(0) = 2;
                gm_set_u32(R(28) + 1964, R(0));
            }
            break;
        case 0x809001CCu:
            R(4) = gm_u32(R(3) + 1968);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1968, R(0));
            } else {
                R(3) = 0x80430000u;
                R(5) = R(28) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 102;
                R(6) = 1;
                BL(0x809001FCu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = (uint32_t)(int16_t)gm_u16(R(28) + 258);
                R(4) = 5;
                R(0) = 3;
                gm_set_u32(R(28) + 1968, R(4));
                { uint32_t a_ = R(3); R(3) = 0x3FFFu - a_; ctx->xer_ca = 0x3FFFu >= a_; }
                R(3) = divw((int32_t)R(3), (int32_t)R(4));
                gm_set_u32(R(28) + 1964, R(0));
                gm_set_u32(R(28) + 1972, R(3));
            }
            break;
        case 0x80900220u:
            R(5) = gm_u32(R(3) + 1968);
            if (CMPS(R(5), 0) > 0) {
                R(4) = gm_u32(R(3) + 1972);
                R(0) = R(5) - 1;
                R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
                R(4) = (uint32_t)(int16_t)R(4);
                gm_set_u32(R(3) + 1968, R(0));
                R(0) = R(5) + R(4);
                gm_set_u16(R(3) + 258, R(0));
            } else {
                R(4) = 45;
                R(0) = 4;
                gm_set_u32(R(3) + 1968, R(4));
                gm_set_u32(R(3) + 1964, R(0));
            }
            break;
        case 0x80900260u:
            R(4) = gm_u32(R(3) + 1968);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1968, R(0));
            } else {
                R(3) = 0x80430000u;
                R(5) = R(28) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 102;
                R(6) = 1;
                BL(0x80900290u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = (uint32_t)(int16_t)gm_u16(R(28) + 258);
                R(4) = 8;
                R(0) = 5;
                gm_set_u32(R(28) + 1968, R(4));
                { uint32_t a_ = R(3); R(3) = 0xFFFFC001u - a_; ctx->xer_ca = 0xFFFFC001u >= a_; }
                R(3) = divw((int32_t)R(3), (int32_t)R(4));
                gm_set_u32(R(28) + 1964, R(0));
                gm_set_u32(R(28) + 1972, R(3));
            }
            break;
        case 0x809002B4u:
            R(5) = gm_u32(R(3) + 1968);
            if (CMPS(R(5), 0) > 0) {
                R(4) = gm_u32(R(3) + 1972);
                R(0) = R(5) - 1;
                R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
                R(4) = (uint32_t)(int16_t)R(4);
                gm_set_u32(R(3) + 1968, R(0));
                R(0) = R(5) + R(4);
                gm_set_u16(R(3) + 258, R(0));
            } else {
                R(4) = 60;
                R(0) = 6;
                gm_set_u32(R(3) + 1968, R(4));
                gm_set_u32(R(3) + 1964, R(0));
            }
            break;
        case 0x809002F4u:
            R(4) = gm_u32(R(3) + 1968);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1968, R(0));
            } else {
                R(0) = gm_u32(R(3) + 1756);
                if (CMPS(R(0), 0) < 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(4) = 0x80430000u;
                    NV_R(27, gm_u32(R(4) - 23940));
                    R(12) = gm_u32(R(12) + 208);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80900330u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                    R(3) = R(27);
                    R(6) = R(28) + 172;
                    R(5) = 0;
                    R(7) = 1;
                    R(8) = 1;
                    BL(0x8090034Cu, hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii);
                    gm_set_u32(R(28) + 1756, R(3));
                }
                R(0) = gm_u32(R(28) + 1760);
                if (CMPS(R(0), 0) < 0) {
                    R(3) = 0x80430000u;
                    R(5) = R(28) + 1796;
                    R(3) = gm_u32(R(3) - 23956);
                    R(6) = R(31) + 152;
                    R(4) = 2;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x8090037Cu, hle_fn_80103410);
                    gm_set_u32(R(28) + 1760, R(3));
                }
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 180);
                ctx->ctr = R(12);
                { ctx->lr = 0x80900394u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(28) + 1904;
                BL(0x8090039Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(0, R(30) + 196);
                R(3) = R(28);
                LFS(1, R(30) + 16);
                STFS(R(28) + 268, 1);
                STFS(R(28) + 276, 0);
                STFS(R(28) + 280, 0);
                BL(0x809003B8u, fn_8006CC00);
                R(3) = R(28);
                BL(0x809003C0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                R(4) = 0x80370000u;
                R(3) = R(28);
                R(5) = R(4) + 32212;
                LFS(0, R(4) + 32212);
                LFS(1, R(5) + 4);
                R(4) = sp + 20;
                LFS(2, R(5) + 8);
                ctx->f[3].u = ctx->f[0].u ^ 0x8000000000000000ull;
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                ctx->f[0].u = ctx->f[2].u ^ 0x8000000000000000ull;
                STFS(sp + 20, 3);
                STFS(sp + 24, 1);
                STFS(sp + 28, 0);
                BL(0x809003F8u, hle_fn_800F6410);
                R(3) = 0x80430000u;
                R(4) = R(31) + 172;
                R(3) = gm_u32(R(3) - 24180);
                R(5) = sp + 56;
                BL(0x8090040Cu, hle_fn_801006E0);
                LFS(1, R(30) + 212);
                LFS(0, sp + 56);
                LFS(2, R(28) + 172);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    R(3) = R(28);
                    BL(0x8090042Cu, hle_fn_800F8A80);
                    R(3) = R(28);
                    BL(0x80900434u, hle_fn_800F8AD0);
                    R(3) = R(28);
                    BL(0x8090043Cu, hle_fn_800F6CB0);
                    LFS(1, R(30) + 192);
                    R(3) = R(28) + 1904;
                    BL(0x80900448u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    R(3) = 10;
                    R(0) = 14;
                    gm_set_u32(R(28) + 1968, R(3));
                    gm_set_u32(R(28) + 1964, R(0));
                }
            }
            break;
        case 0x8090045Cu:
            R(4) = gm_u32(R(3) + 1968);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1968, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = R(31) + 172;
                R(3) = gm_u32(R(3) - 24180);
                R(5) = sp + 44;
                BL(0x80900488u, hle_fn_801006E0);
                R(3) = 0x80370000u;
                NV_R(30, (R(30) + 16));
                R(4) = R(3) + 32212;
                LFS(0, R(3) + 32212);
                LFS(1, R(4) + 8);
                R(3) = R(28);
                LFS(3, R(4) + 4);
                ctx->f[6].u = ctx->f[0].u ^ 0x8000000000000000ull;
                ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(2, R(30) + 132);
                LFS(1, R(30) + 4);
                ctx->f[5].u = ctx->f[3].u ^ 0x8000000000000000ull;
                LFS(0, R(30) + 136);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(sp + 8, 6);
                LFS(1, R(30) + 124);
                R(4) = sp + 44;
                STFS(sp + 12, 5);
                R(7) = sp + 8;
                STFS(sp + 16, 4);
                R(5) = 0;
                R(6) = 20;
                BL(0x809004E8u, hle_fn_800F69F0);
                R(3) = 0x80430000u;
                R(5) = R(28) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 104;
                R(6) = 1;
                BL(0x80900500u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = R(28);
                BL(0x80900508u, hle_fn_2_192DC0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(28);
                    BL(0x80900518u, hle_fn_2_192DC0);
                    R(4) = R(31) + 172;
                    R(5) = R(30) + 120;
                    BL(0x80900524u, hle_fn_2_16D0D0);
                }
                R(0) = 15;
                gm_set_u32(R(28) + 1964, R(0));
            }
            break;
        case 0x80900530u:
            BL(0x80900534u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(28) + 292, R(0));
                R(3) = R(28);
                BL(0x8090054Cu, hle_Delete__7fBase_cFv);
                NV_R(29, 1);
            }
            break;
        case 0x80900550u:
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(11) = sp + 112;
    R(3) = R(29);
}

/* 0x80900570: (by use) */
static void ku_192dc0(GM_CTX) {
    hle_GetObjectParent(ctx, base);
}

/* 0x80900580: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xF0) */
static void ku_vfF0(GM_CTX) {
    I2_FN(0x80900580u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1944);
    R(3) = gm_u32(R(3) + 1744);
    BL(0x809005A0u, hle_getAnmRate__12dWmBgmSync_cFf);
    R(3) = R(31) + 1904;
    BL(0x809005A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809005C0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xE8) */
static void ku_vfE8(GM_CTX) {
    R(3) = 0;
}

/* 0x809005D0: daWmKuribo_c::(by use) virtual (vtable 0x80988800 + 0xE0) */
static void ku_vfE0(GM_CTX) {
    R(3) = 50;
}

/* 0x809005E0: the unit's static init */
static void ku_sinit(GM_CTX) {
    I2_FN(0x809005E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 10968;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 216);
    R(6) = R(6) - 30952;
    LFS(1, R(5) + 220);
    LFS(0, R(5) + 224);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 1648;
    R(5) = R(5) + 3472;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80900644u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3484, R(0));
}

/* 0x80900670: the unit's static destroy */
static void ku_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 30952;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x80900690: daWmPakkun_c build (profile WM_PAKKUN, 657): new daWmPakkun_c */
static void pk_build(GM_CTX) {
    I2_FN(0x80900690u);
    R(3) = 2160;
    BL(0x809006A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809006B0u, hle_fn_2_192F10);
    }
}

/* 0x809006C0: daWmPakkun_c::daWmPakkun_c() */
static void pk_ctor(GM_CTX) {
    I2_FN(0x809006C0u);
    NV_R(31, R(3));
    BL(0x809006D8u, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(31) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x809006ECu, hle_fn_800F6F40);
    R(3) = 0x80990000u;
    R(4) = 0x80990000u;
    R(3) = R(3) - 30240;
    gm_set_u32(R(31) + 96, R(3));
    R(4) = R(4) - 29992;
    gm_set_u32(R(31) + 1768, R(4));
    R(3) = R(31) + 1776;
    gm_set_u32(R(31) + 1772, R(31));
    BL(0x80900710u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 1804;
    BL(0x80900718u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 1868;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 5;
    BL(0x80900738u, __construct_array_802DC9A0);
    R(0) = 0;
    gm_set_u32(R(31) + 2148, R(0));
    R(3) = R(31);
}

/* 0x80900760: (by use) */
static void pk_192fb0(GM_CTX) {
    I2_FN(0x80900760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80900788u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x809007A0: daWmPakkun_c::dtor (vtable 0x809889E0 + 0x48) */
static void pk_dtor(GM_CTX) {
    I2_FN(0x809007A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 5;
        R(3) = R(3) + 1868;
        BL(0x809007DCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1804;
        R(4) = (uint32_t)-1;
        BL(0x809007E8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1776;
        R(4) = (uint32_t)-1;
        BL(0x809007F4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80900800u, hle_fn_800F74A0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80900810u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80900830: daWmPakkun_c::create (vtable 0x809889E0 + 0x8) */
static void pk_create(GM_CTX) {
    I2_FN(0x80900830u);
    NV_R(31, R(3));
    BL(0x80900848u, hle_fn_2_1931D0);
    R(5) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31) + 1804;
    LFS(1, R(31) + 180);
    R(4) = R(31) + 1768;
    LFS(0, R(5) - 10592);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x80900878u, hle_fn_8016A000);
    R(4) = 0x80940000u;
    R(3) = R(31);
    R(4) = R(4) - 10696;
    gm_set_u32(R(31) + 1728, R(4));
    BL(0x8090088Cu, hle_fn_2_193350);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x809008A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809008C0: daWmPakkun_c::draw (vtable 0x809889E0 + 0x2C) */
static void pk_draw(GM_CTX) {
    I2_FN(0x809008C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1804);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1804;
    { ctx->lr = 0x809008E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x809008F4u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x80900910: daWmPakkun_c::doDelete (vtable 0x809889E0 + 0x14) */
static void pk_doDelete(GM_CTX) {
    I2_FN(0x80900910u);
    NV_R(31, R(3));
    BL(0x80900928u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1796);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1868);
        R(3) = R(31) + 1868;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80900948u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1804);
        R(3) = R(31) + 1804;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090095Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80900980: (by use) */
static void pk_1931d0(GM_CTX) {
    I2_FN(0x80900980u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(29, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(23, R(3));
    NV_R(29, (R(29) - 30448));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1776;
    BL(0x809009BCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(29) + 128;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(29) + 152;
    R(3) = R(3) + 4;
    BL(0x809009D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(23) + 2148, R(3));
    R(3) = R(23) + 2148;
    R(4) = R(29) + 152;
    BL(0x809009E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(23) + 1804;
    R(4) = sp + 8;
    R(5) = R(23) + 1776;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80900A08u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(26, 0x80940000u);
    NV_R(25, R(23));
    NV_R(28, (R(29) + 108));
    NV_R(27, (R(23) + 1868));
    NV_R(26, (R(26) - 10720));
    NV_R(24, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(23) + 2148;
        BL(0x80900A30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(27);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(30));
        R(6) = R(23) + 1776;
        R(7) = 0;
        BL(0x80900A50u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(26) + 0);
        R(3) = R(27);
        gm_set_u8(R(25) + 1920, R(0));
        LFS(1, R(31) - 10588);
        BL(0x80900A64u, hle_setUpdateRate__Q23m3d6banm_cFf);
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
    R(12) = gm_u32(R(23) + 1804);
    R(3) = R(23) + 1804;
    R(4) = R(23) + 1868;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80900A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(23) + 1804;
    BL(0x80900AA0u, hle_fn_800F2A30);
    R(3) = R(23) + 1776;
    BL(0x80900AA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(29) + 164;
    R(3) = R(23);
    R(6) = R(4);
    R(5) = R(29) + 184;
    R(7) = 1;
    BL(0x80900AC0u, hle_fn_800F6710);
    R(11) = sp + 64;
}

/* 0x80900AE0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xC8) */
static void pk_vfC8(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(5) = R(5) - 10696;
    LFS(1, R(4) - 10584);
    LFS(2, R(5) + 12);
    R(4) = R(3) + 1804;
    LFS(3, R(5) + 8);
    hle_fn_800F8820(ctx, base);
}

/* 0x80900B00: (by use) */
static void pk_193350(GM_CTX) {
    I2_FN(0x80900B00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                R(4) = 0x80320000u;
                R(5) = (uint32_t)-1;
                R(4) = R(4) - 16572;
                R(6) = 0;
                BL(0x80900B78u, hle_fn_800F7560);
            }
        } else {
            R(4) = 0x80320000u;
            R(5) = (uint32_t)-1;
            R(4) = R(4) - 16608;
            R(6) = 1;
            BL(0x80900B60u, hle_fn_800F7560);
        }
    } else {
        R(4) = 0x80320000u;
        R(5) = (uint32_t)-1;
        R(4) = R(4) - 16644;
        R(6) = 0;
        BL(0x80900B48u, hle_fn_800F7560);
    }
    R(3) = R(31);
    BL(0x80900B80u, hle_fn_800F78E0);
}

/* 0x80900BA0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x7C) */
static void pk_vf7C(GM_CTX) {
    I2_FN(0x80900BA0u);
    R(4) = 0x80940000u;
    LFS(1, R(4) - 10696);
    NV_R(31, R(3));
    BL(0x80900BC0u, hle_fn_800F7CA0);
    R(0) = gm_u32(R(31) + 1760);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23956);
        R(4) = 9;
        R(6) = 0;
        R(7) = 0;
        BL(0x80900BE8u, hle_fn_80103420);
        gm_set_u32(R(31) + 1760, R(3));
    }
}

/* 0x80900C00: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x80) */
static void pk_vf80(GM_CTX) {
    I2_FN(0x80900C00u);
    NV_R(30, R(3));
    BL(0x80900C1Cu, hle_fn_800F7DA0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = R(30);
        BL(0x80900C30u, hle_fn_800F8AD0);
        R(3) = R(30);
        BL(0x80900C38u, hle_fn_800F8A80);
    }
    R(3) = R(31);
}

/* 0x80900C60: daWmPakkun_c::processCutsceneCommand (vtable 0x809889E0 + 0x60) */
static void pk_processCutsceneCommand(GM_CTX) {
    I2_FN(0x80900C60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80900C80u, hle_fn_800F8230);
    if (CMPS(R(3), 0) == 0 && CMPS(R(31), -1) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + 313, R(0));
    }
}

/* 0x80900CB0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x78) */
static void pk_vf78(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 10696;
    LFS(1, R(3) + 16);
}

/* 0x80900CC0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x84) */
static void pk_vf84(GM_CTX) {
    I2_FN(0x80900CC0u);
    NV_R(31, R(3));
    BL(0x80900CD8u, hle_fn_800F84C0);
    R(0) = 1;
    gm_set_u32(R(31) + 1736, R(0));
    gm_set_u32(R(31) + 1740, R(0));
}

/* 0x80900D00: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x88) */
static void pk_vf88(GM_CTX) {
    I2_FN(0x80900D00u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x80900D2Cu, hle_fn_800F8540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1740);
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(30);
                            BL(0x80900F2Cu, hle_fn_800F7AB0);
                            NV_R(31, 1);
                        }
                    } else {
                        NV_R(29, 0x80940000u);
                        R(3) = R(30);
                        LFS(0, R(29) - 10696);
                        STFS(R(30) + 268, 0);
                        BL(0x80900EB4u, fn_8006CC00);
                        R(3) = R(30);
                        BL(0x80900EBCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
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
                        BL(0x80900EF0u, hle_fn_800F6CD0);
                        R(3) = sp + 20;
                        R(4) = R(30) + 172;
                        BL(0x80900EFCu, fn_801C1650);
                        BL(0x80900F00u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        R(3) = R(29) - 10696;
                        LFS(0, R(3) + 32);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = R(30);
                            BL(0x80900F18u, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x80900E64u, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(30) + 1736);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            R(3) = 2;
                            gm_set_u32(R(30) + 1740, R(3));
                            gm_set_u32(R(30) + 1736, R(0));
                        } else {
                            R(3) = R(30);
                            BL(0x80900E94u, hle_fn_800F6CB0);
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
                    BL(0x80900DC4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) + 1756);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1756, R(0));
                }
                R(6) = 0x80940000u;
                R(7) = 0x80370000u;
                R(6) = R(6) - 10696;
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
                BL(0x80900E0Cu, hle_fn_800F69F0);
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
                BL(0x80900E50u, hle_fn_800F6410);
                R(0) = 3;
                gm_set_u32(R(30) + 1740, R(0));
            }
        } else {
            R(3) = R(30) + 1868;
            BL(0x80900D6Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
            NV_R(29, 0x80940000u);
            R(3) = R(30) + 1868;
            NV_R(29, (R(29) - 10696));
            LFS(0, R(29) + 28);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].u = ctx->f[31].u;
            BL(0x80900D88u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 24);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
                gm_set_u32(R(30) + 1740, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* 0x80900F60: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x8C) */
static void pk_vf8C(GM_CTX) {
    I2_FN(0x80900F60u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 10736));
    NV_R(30, R(3));
    R(3) = R(3) + 1804;
    BL(0x80900F8Cu, hle_fn_80168520);
    R(12) = gm_u32(R(30) + 1804);
    R(3) = R(30) + 1804;
    R(4) = R(30) + 2092;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80900FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 156);
    R(3) = R(30) + 2092;
    BL(0x80900FB0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) + 148);
    R(3) = R(30) + 2092;
    BL(0x80900FBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(6) = R(31) + 40;
    LFS(3, R(30) + 176);
    LFS(0, R(31) + 160);
    R(3) = R(30);
    LFS(2, R(6) + 80);
    R(4) = sp + 8;
    LFS(1, R(30) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(3, R(30) + 180);
    R(5) = R(6) + 56;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    STFS(sp + 16, 3);
    LFS(1, R(6) + 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    BL(0x80900FFCu, hle_fn_800F85F0);
}

/* 0x80901020: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0x90) */
static void pk_vf90(GM_CTX) {
    R(4) = 1000;
    hle_fn_800F8680(ctx, base);
}

/* 0x80901030: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xB0) */
static void pk_vfB0(GM_CTX) {
    R(3) = (uint32_t)-11833;
}

/* 0x80901040: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xB4) */
static void pk_vfB4(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 10696;
    LFS(1, R(3) + 84);
}

/* 0x80901050: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xB8) */
static void pk_vfB8(GM_CTX) {
    R(3) = R(3) + 1868;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x80901060: (by use) */
static void pk_1938b0(GM_CTX) {
    R(3) = 0x80940000u;
    R(3) = R(3) - 10696;
    LFS(1, R(3) + 100);
}

/* 0x80901070: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xA0) */
static void pk_vfA0(GM_CTX) {
    I2_FN(0x80901070u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 1804;
    BL(0x80901094u, hle_fn_80168520);
    R(12) = gm_u32(R(30) + 1804);
    R(3) = R(30) + 1804;
    R(4) = R(30) + 1924;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809010ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 1924;
    LFS(1, R(31) - 10580);
    BL(0x809010BCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1924;
    LFS(1, R(4) - 10588);
    BL(0x809010CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 10580);
    R(3) = R(30) + 2036;
    BL(0x809010D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809010F0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xA4) */
static void pk_vfA4(GM_CTX) {
    I2_FN(0x809010F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 10736));
    NV_R(30, R(3));
    R(3) = R(3) + 1924;
    BL(0x80901118u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80990000u;
        R(3) = R(30) + 2148;
        R(4) = gm_u32(R(4) - 30340);
        BL(0x80901130u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1868;
        R(4) = R(30) + 1804;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80901148u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) + 164);
        R(3) = R(30) + 1804;
        R(4) = R(30) + 1868;
        BL(0x80901158u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(31) + 148);
        R(3) = R(30) + 1868;
        BL(0x80901164u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) + 156);
        R(3) = R(30) + 1868;
        BL(0x80901170u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 240);
        ctx->ctr = R(12);
        { ctx->lr = 0x80901184u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x809011B0: (by use) */
static void pk_193a00(GM_CTX) {
    I2_FN(0x809011B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x809011D4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = 0x80990000u;
    R(4) = R(4) - 30248;
    BL(0x809011F8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x8090120Cu, hle_fn_80241710);
        R(3) = gm_u32(R(30) + 4);
        BL(0x80901214u, hle_fn_2_1938B0);
        LFS(0, sp + 8);
        R(3) = R(31);
        R(4) = sp + 8;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(sp + 8, 0);
        BL(0x8090122Cu, hle_fn_80241AA0);
    }
}

/* 0x80901250: (by use) */
static void pk_193aa0(GM_CTX) {
    I2_FN(0x80901250u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 657;
    BL(0x80901270u, hle_search__7fBase_cF6ActorsP7fBase_c);
    for (;;) {
        if (CMPS(R(3), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) & 0xFu;
            if (CMPS(R(31), R(0)) != 0) {
                R(4) = R(3);
                R(3) = 657;
                BL(0x80901290u, hle_search__7fBase_cF6ActorsP7fBase_c);
                continue;
            } else {
                break;
            }
        }
    }
}

/* 0x809012B0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xF0) */
static void pk_vfF0(GM_CTX) {
    I2_FN(0x809012B0u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1908);
    R(3) = gm_u32(R(3) + 1744);
    BL(0x809012D0u, hle_getAnmRate__12dWmBgmSync_cFf);
    R(3) = R(31) + 1868;
    BL(0x809012D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x809012F0: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xE8) */
static void pk_vfE8(GM_CTX) {
    R(3) = 0;
}

/* 0x80901300: daWmPakkun_c::(by use) virtual (vtable 0x809889E0 + 0xE0) */
static void pk_vfE0(GM_CTX) {
    R(3) = 50;
}

/* 0x80901310: the unit's static init */
static void pk_sinit(GM_CTX) {
    I2_FN(0x80901310u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 10736;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 168);
    R(6) = R(6) - 30432;
    LFS(1, R(5) + 172);
    LFS(0, R(5) + 176);
    R(4) = 0x80900000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 5024;
    R(5) = R(5) + 3488;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80901374u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3500, R(0));
}

/* 0x809013A0: the unit's static destroy */
static void pk_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 30432;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x809013C0: daWmPakkunHead_c build (profile WM_PAKKUNHEAD, 672): new daWmPakkunHead_c */
static void ph_build(GM_CTX) {
    I2_FN(0x809013C0u);
    R(3) = 852;
    BL(0x809013D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809013E0u, hle_fn_2_193C40);
    }
}

/* 0x809013F0: daWmPakkunHead_c::daWmPakkunHead_c() */
static void ph_ctor(GM_CTX) {
    I2_FN(0x809013F0u);
    NV_R(29, R(3));
    BL(0x80901410u, hle_fn_800F5FD0);
    R(4) = 0x80990000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) - 29592;
    gm_set_u32(R(29) + 388, R(0));
    R(3) = R(29) + 396;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x8090142Cu, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(29) + 424, R(30));
    R(3) = R(29) + 428;
    BL(0x8090143Cu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(29) + 492;
    BL(0x80901444u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(29) + 556;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 3;
    BL(0x80901464u, __construct_array_802DC9A0);
    NV_R(31, 0x80330000u);
    gm_set_u32(R(29) + 728, R(30));
    NV_R(31, (R(31) - 27176));
    R(3) = R(29) + 736;
    gm_set_u32(R(29) + 724, R(31));
    gm_set_u32(R(29) + 732, R(30));
    BL(0x80901480u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80970000u;
    gm_set_u32(R(29) + 764, R(31));
    R(3) = R(3) - 14896;
    gm_set_u32(R(29) + 724, R(3));
    R(3) = R(29) + 776;
    gm_set_u32(R(29) + 768, R(30));
    gm_set_u32(R(29) + 772, R(30));
    BL(0x809014A0u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    R(4) = 0x80990000u;
    R(3) = R(3) - 27272;
    gm_set_u32(R(29) + 764, R(3));
    R(4) = R(4) - 29472;
    gm_set_u32(R(29) + 804, R(30));
    R(3) = R(29);
    gm_set_u32(R(29) + 840, R(4));
    gm_set_u32(R(29) + 844, R(29));
}

/* 0x809014E0: (by use) */
static void ph_193d30(GM_CTX) {
    I2_FN(0x809014E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80901508u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x80901520: daWmPakkunHead_c::dtor (vtable 0x80988C68 + 0x48) */
static void ph_dtor(GM_CTX) {
    I2_FN(0x80901520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 848);
        R(4) = 0x80990000u;
        R(4) = R(4) - 29592;
        gm_set_u32(R(3) + 96, R(4));
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80901578u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(30) + 764;
        R(4) = (uint32_t)-1;
        BL(0x80901584u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x2D4u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80901594u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 556;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 3;
        BL(0x809015ACu, __destroy_arr_802DCA98);
        R(3) = R(30) + 492;
        R(4) = (uint32_t)-1;
        BL(0x809015B8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 428;
        R(4) = (uint32_t)-1;
        BL(0x809015C4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 396;
        R(4) = (uint32_t)-1;
        BL(0x809015D0u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x809015E8u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x809015F4u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80901600u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80901610u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80901630: daWmPakkunHead_c::create (vtable 0x80988C68 + 0x8) */
static void ph_create(GM_CTX) {
    I2_FN(0x80901630u);
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x8090164Cu, __nw__FUl_802B9210);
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
    R(5) = 0x80990000u;
    gm_set_u32(R(31) + 848, R(3));
    R(5) = R(5) - 29828;
    R(0) = R(5) + 88;
    gm_set_u32(R(3) + 24, R(0));
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 88);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 4, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 90);
    gm_set_u32(R(3) + 8, R(0));
    R(3) = R(31);
    BL(0x809016ACu, hle_fn_2_194070);
    R(5) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31) + 428;
    LFS(1, R(31) + 180);
    R(4) = R(31) + 840;
    LFS(0, R(5) - 10548);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x809016DCu, hle_fn_8016A000);
    R(3) = R(31) + 492;
    R(4) = R(31) + 840;
    BL(0x809016E8u, hle_fn_8016A000);
    R(3) = R(31);
    BL(0x809016F0u, hle_fn_2_194420);
    R(3) = R(31);
    R(4) = R(31) + 428;
    BL(0x809016FCu, hle_fn_2_194360);
    R(3) = 1;
}

/* 0x80901720: daWmPakkunHead_c::execute (vtable 0x80988C68 + 0x20) */
static void ph_execute(GM_CTX) {
    I2_FN(0x80901720u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 848);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090174Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(3) = R(31);
    BL(0x8090175Cu, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 812);
    R(4) = 0x80940000u;
    R(4) = R(4) - 10544;
    R(3) = R(30);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80901794u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = R(30);
    BL(0x809017A0u, hle_fn_2_194510);
    R(3) = R(30);
    BL(0x809017A8u, hle_fn_2_1942E0);
    R(0) = 1;
    gm_set_u8(R(30) + 832, R(0));
    R(3) = R(30);
    R(4) = R(30) + 428;
    BL(0x809017BCu, hle_fn_2_194360);
    R(3) = 1;
}

/* 0x809017E0: daWmPakkunHead_c::draw (vtable 0x80988C68 + 0x2C) */
static void ph_draw(GM_CTX) {
    I2_FN(0x809017E0u);
    { uint32_t ea_ = R(3) + 428; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809017FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80901810: daWmPakkunHead_c::doDelete (vtable 0x80988C68 + 0x14) */
static void ph_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80901820: (by use) */
static void ph_194070(GM_CTX) {
    I2_FN(0x80901820u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(29, 0x80940000u);
    NV_R(30, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(22, R(3));
    NV_R(29, (R(29) - 10552));
    NV_R(30, (R(30) - 29920));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x80901864u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 256;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 272;
    R(3) = R(3) + 4;
    BL(0x8090187Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(22) + 424, R(3));
    R(3) = R(22) + 424;
    R(4) = R(30) + 272;
    BL(0x8090188Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(22) + 428;
    R(4) = sp + 12;
    R(5) = R(22) + 396;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x809018B0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(22) + 492;
    R(4) = sp + 8;
    R(5) = R(22) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x809018D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(25, R(22));
    NV_R(28, (R(30) + 212));
    NV_R(27, (R(22) + 556));
    NV_R(26, (R(29) + 20));
    NV_R(24, (R(30) + 244));
    NV_R(23, 0);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(22) + 424;
        BL(0x809018F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(27);
        R(4) = sp + 32;
        R(5) = sp + 28;
        gm_set_u32(sp + 32, R(31));
        R(6) = R(22) + 396;
        R(7) = 0;
        BL(0x80901914u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(26) + 0);
        R(3) = R(27);
        gm_set_u8(R(25) + 608, R(0));
        LFS(1, R(29) + 32);
        BL(0x80901928u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(29) + 32);
        R(3) = R(27);
        BL(0x80901934u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(0) = gm_u32(R(24) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            BL(0x80901948u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
            R(5) = gm_u32(R(24) + 0);
            R(4) = R(27);
            R(3) = R(22) + 428;
            R(6) = 1;
            BL(0x8090195Cu, fn_800DF990);
        }
        NV_R(23, (R(23) + 1));
        NV_R(27, (R(27) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(23), 3);
        NV_R(26, (R(26) + 4));
        NV_R(25, (R(25) + 56));
        NV_R(24, (R(24) + 4));
        NV_R(28, (R(28) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(22) + 424;
    R(4) = R(30) + 272;
    BL(0x80901988u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(22) + 764;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(22) + 396;
    R(7) = 0;
    R(8) = 1;
    BL(0x809019ACu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(22) + 764;
    R(4) = 0;
    R(5) = 0;
    BL(0x809019BCu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(29) + 36);
    R(3) = R(22) + 764;
    R(4) = 0;
    BL(0x809019CCu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    LFS(1, R(29) + 32);
    R(3) = R(22) + 764;
    R(4) = 0;
    BL(0x809019DCu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(22) + 724;
    R(4) = sp + 16;
    R(6) = R(22) + 396;
    R(5) = 8;
    R(7) = 0;
    BL(0x809019F8u, hle_fn_80165520);
    LFS(1, R(29) + 36);
    R(3) = R(22) + 724;
    R(5) = R(22) + 556;
    R(4) = 0;
    BL(0x80901A0Cu, hle_fn_801656C0);
    LFS(1, R(29) + 36);
    R(3) = R(22) + 724;
    R(5) = R(22) + 668;
    R(4) = 2;
    BL(0x80901A20u, hle_fn_801656C0);
    R(12) = gm_u32(R(22) + 428);
    R(3) = R(22) + 428;
    R(4) = R(22) + 724;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(22) + 428);
    R(3) = R(22) + 428;
    R(4) = R(22) + 764;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901A50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(22) + 492);
    R(3) = R(22) + 492;
    R(4) = R(22) + 612;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901A68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(22) + 428;
    BL(0x80901A70u, hle_fn_800F2A20);
    R(3) = R(22) + 396;
    BL(0x80901A78u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80901A90: (by use) */
static void ph_1942e0(GM_CTX) {
    I2_FN(0x80901A90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 428);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 428;
    { ctx->lr = 0x80901AB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 556);
    R(3) = R(31) + 556;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 668);
    R(3) = R(31) + 668;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 764);
    R(3) = R(31) + 764;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901AF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80901B10: (by use) */
static void ph_194360(GM_CTX) {
    I2_FN(0x80901B10u);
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
    BL(0x80901B64u, PSMTXTrans_801C0BD0);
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
    BL(0x80901B90u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31);
    R(4) = R(30) + 124;
    BL(0x80901B9Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31);
    R(4) = R(30) + 220;
    BL(0x80901BA8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80901BB4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80901BD0: (by use) */
static void ph_194420(GM_CTX) {
    I2_FN(0x80901BD0u);
    NV_R(31, R(3));
    BL(0x80901BE8u, hle_fn_2_194510);
    R(3) = R(31);
    BL(0x80901BF0u, hle_fn_2_1945B0);
    R(4) = 0x80990000u;
    R(3) = R(31);
    LFS(0, R(4) - 29828);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    BL(0x80901C0Cu, hle_fn_2_194470);
}

/* 0x80901C20: (by use) */
static void ph_194470(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 812, R(0));
}

/* 0x80901C30: (by use) a state (the member pointer at 0x8093D6D0) */
static void ph_state0(GM_CTX) {
}

/* 0x80901C40: daWmPakkunHead_c::processCutsceneCommand (vtable 0x80988C68 + 0x60) */
static void ph_processCutsceneCommand(GM_CTX) {
    I2_FN(0x80901C40u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0 && CMPS(R(4), 2) == 0) {
            BL(0x80901C78u, hle_fn_2_194780);
        }
        if (CMPS(R(31), 2) == 0) {
            R(3) = R(30);
            BL(0x80901C88u, hle_fn_2_194860);
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x80901CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80901CC0: (by use) */
static void ph_194510(GM_CTX) {
    I2_FN(0x80901CC0u);
    R(4) = 0x80990000u;
    R(4) = R(4) - 29620;
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 4);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24180);
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    NV_R(31, R(5) & 0xFFu);
    R(4) = gm_u32(R(4) + R(0));
    R(5) = R(30) + 172;
    BL(0x80901D00u, hle_fn_801006E0);
    R(0) = (uint32_t)((int32_t)R(31) * 28);
    R(3) = 0x80990000u;
    LFS(3, R(30) + 172);
    R(3) = R(3) - 29828;
    LFS(2, R(30) + 176);
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 4);
    LFS(1, R(30) + 180);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(R(30) + 172, 0);
    LFS(0, R(3) + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(30) + 176, 0);
    LFS(0, R(3) + 12);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(30) + 180, 0);
}

/* 0x80901D60: (by use) */
static void ph_1945b0(GM_CTX) {
    I2_FN(0x80901D60u);
    R(4) = 0x80990000u;
    R(4) = R(4) - 29852;
    NV_R(28, R(3));
    R(5) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    NV_R(31, R(5) & 0xFFu);
    R(3) = gm_u32(R(4) + R(0));
    BL(0x80901DACu, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    R(4) = R(4) - 10552;
    LFS(31, R(5) - 10520);
    R(0) = gm_u8(R(4) + R(31));
    R(4) = 0x80430000u;
    ctx->f[30].u = ctx->f[31].u;
    NV_R(30, gm_u32(R(4) - 24708));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 0) == 0) {
            NV_R(31, 0x80430000u);
            R(4) = R(29);
            R(3) = gm_u8(R(31) - 23987);
            BL(0x80901E40u, hle_IsCourseUraClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0 && (R(3) = gm_u8(R(31) - 23987), R(4) = R(29), R(5) = gm_u32(R(30) + 68), BL(0x80901E58u, hle_IsCourseFirstUraClear__6dWmLibFiii), CMPS(R(3), 0) == 0)) {
                R(3) = R(28);
                BL(0x80901E68u, hle_fn_2_194AE0);
                ctx->f[31].u = ctx->f[1].u;
                R(3) = R(28);
                BL(0x80901E74u, hle_fn_2_194AD0);
                ctx->f[30].u = ctx->f[1].u;
            }
        }
    } else {
        NV_R(31, 0x80430000u);
        R(4) = R(29);
        R(3) = gm_u8(R(31) - 23987);
        BL(0x80901DF4u, hle_IsCourseOmoteClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0 && (R(3) = gm_u8(R(31) - 23987), R(4) = R(29), R(5) = gm_u32(R(30) + 68), BL(0x80901E0Cu, hle_IsCourseFirstOmoteClear__6dWmLibFiii), CMPS(R(3), 0) == 0)) {
            R(3) = R(28);
            BL(0x80901E1Cu, hle_fn_2_194AE0);
            ctx->f[31].u = ctx->f[1].u;
            R(3) = R(28);
            BL(0x80901E28u, hle_fn_2_194AD0);
            ctx->f[30].u = ctx->f[1].u;
        }
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 612;
    BL(0x80901E84u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    NV_R(31, 0x80940000u);
    R(3) = R(28) + 612;
    LFS(1, R(31) - 10520);
    BL(0x80901E94u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(28) + 492);
    R(3) = R(28) + 492;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80901EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(28) + 832, R(0));
    R(3) = R(28);
    R(4) = R(28) + 492;
    BL(0x80901EBCu, hle_fn_2_194360);
    ctx->f[1].u = ctx->f[31].u;
    R(0) = 1;
    gm_set_u8(R(28) + 832, R(0));
    R(3) = R(28) + 556;
    BL(0x80901ED0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(31) - 10520);
    R(3) = R(28) + 556;
    BL(0x80901EDCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 10520);
    R(3) = R(28) + 668;
    BL(0x80901EE8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(28) + 668;
    BL(0x80901EF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80901F30: (by use) */
static void ph_194780(GM_CTX) {
    I2_FN(0x80901F30u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + 4);
    R(4) = 0x80990000u;
    R(4) = R(4) - 29852;
    NV_R(31, R(3));
    R(0) = rotl32(R(5), 2) & 0x3FCu;
    NV_R(30, R(5) & 0xFFu);
    R(3) = gm_u32(R(4) + R(0));
    BL(0x80901F64u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    R(4) = 0x80940000u;
    R(5) = 0x80430000u;
    R(4) = R(4) - 10552;
    NV_R(29, gm_u32(R(5) - 24708));
    NV_R(28, gm_u8(R(4) + R(30)));
    R(0) = 0;
    gm_set_u32(R(31) + 836, R(0));
    NV_R(27, R(3));
    if ((CMPS(R(28), 0) != 0 && (R(3) = 0x80430000u, R(5) = gm_u32(R(29) + 68), R(3) = gm_u8(R(3) - 23987), R(4) = R(27), BL(0x80901FA0u, hle_IsCourseFirstOmoteClear__6dWmLibFiii), CMPS(R(3), 0) != 0)) || (CMPS(R(28), 0) == 0 && (R(3) = 0x80430000u, R(5) = gm_u32(R(29) + 68), R(3) = gm_u8(R(3) - 23987), R(4) = R(27), BL(0x80901FC4u, hle_IsCourseFirstUraClear__6dWmLibFiii), CMPS(R(3), 0) != 0))) {
        R(3) = (uint32_t)((int32_t)R(30) * 28);
        R(4) = 0x80990000u;
        R(0) = 1;
        R(4) = R(4) - 29828;
        R(3) = R(4) + R(3);
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 24);
        gm_set_u32(R(31) + 816, R(3));
        gm_set_u32(R(31) + 836, R(0));
    }
    R(11) = sp + 32;
}

/* 0x80902010: (by use) */
static void ph_194860(GM_CTX) {
    I2_FN(0x80902010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 836);
    R(0) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) & 0xFFu;
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 1) != 0) {
            if (CMPS(R(4), 2) != 0) {
                if (CMPS(R(4), 3) != 0) {
                    if (CMPS(R(4), 4) == 0) {
                        R(4) = 0x80940000u;
                        R(3) = R(3) + 556;
                        LFS(1, R(4) - 10520);
                        BL(0x809021E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(3) = R(31);
                        BL(0x809021ECu, hle_fn_2_194AD0);
                        R(3) = R(31) + 668;
                        BL(0x809021F4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80902208u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                } else {
                    R(5) = gm_u32(R(3) + 816);
                    if (CMPS(R(5), 0) > 0) {
                        R(0) = (uint32_t)((int32_t)R(0) * 28);
                        R(4) = 0x80990000u;
                        R(6) = R(5) - 1;
                        gm_set_u32(R(3) + 816, R(6));
                        R(4) = R(4) - 29828;
                        NV_R(29, R(4) + R(0));
                        R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 28);
                        if (CMPS(R(6), R(0)) <= 0) {
                            R(4) = 0x43300000u;
                            R(5) = R(0) ^ 0x80000000u;
                            R(0) = R(6) ^ 0x80000000u;
                            R(6) = 0x80940000u;
                            gm_set_u32(sp + 12, R(5));
                            NV_R(30, 0x80940000u);
                            { uint32_t ea_ = R(6) - 10512; ctx->f[5].u = ld64(base, ea_); }
                            R(3) = R(3) + 556;
                            gm_set_u32(sp + 8, R(4));
                            LFS(1, R(30) - 10516);
                            { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(sp + 20, R(0));
                            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[5].d);
                            LFS(0, R(29) + 16);
                            gm_set_u32(sp + 16, R(4));
                            { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                            gm_set_u32(sp + 28, R(5));
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[5].d);
                            gm_set_u32(sp + 24, R(4));
                            { uint32_t ea_ = sp + 24; ctx->f[2].u = ld64(base, ea_); }
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
                            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[5].d);
                            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d / ctx->f[2].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
                            BL(0x8090219Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                            R(3) = R(31);
                            BL(0x809021A4u, hle_fn_2_194AD0);
                            LFS(2, R(30) - 10516);
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[31].d * ctx->f[1].d);
                            LFS(0, R(29) + 16);
                            R(3) = R(31) + 668;
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[31].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[3].d);
                            BL(0x809021C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        }
                    } else {
                        R(0) = 4;
                        gm_set_u32(R(3) + 836, R(0));
                    }
                }
            } else {
                NV_R(28, (uint32_t)((int32_t)R(0) * 28));
                NV_R(30, 0x80990000u);
                R(3) = R(3) + 556;
                NV_R(30, (R(30) - 29828));
                NV_R(29, R(30) + R(28));
                LFS(1, R(29) + 16);
                BL(0x809020C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(1, R(29) + 16);
                R(3) = R(31) + 668;
                BL(0x809020D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(7) = (uint32_t)(int16_t)gm_u16(R(29) + 24);
                R(3) = 0x80430000u;
                R(0) = (uint32_t)(int16_t)gm_u16(R(29) + 26);
                R(5) = R(31) + 172;
                R(4) = 62;
                R(6) = 1;
                R(0) = R(0) - R(7);
                gm_set_u32(R(31) + 816, R(0));
                R(3) = gm_u32(R(3) - 23940);
                BL(0x809020F8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(0) = 3;
                gm_set_u32(R(31) + 836, R(0));
            }
        } else {
            R(4) = gm_u32(R(3) + 816);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 816, R(0));
            } else {
                R(0) = 2;
                gm_set_u32(R(3) + 836, R(0));
            }
        }
        R(3) = R(31) + 556;
        BL(0x80902210u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(31) + 612;
        BL(0x80902218u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(4) = 0x80940000u;
        R(3) = R(31) + 612;
        LFS(1, R(4) - 10520);
        BL(0x80902228u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(12) = gm_u32(R(31) + 492);
        R(3) = R(31) + 492;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090223Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 832, R(0));
        R(3) = R(31);
        R(4) = R(31) + 492;
        BL(0x80902250u, hle_fn_2_194360);
        R(0) = 1;
        gm_set_u8(R(31) + 832, R(0));
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x80902080u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80902280: (by use) */
static void ph_194ad0(GM_CTX) {
    LFS(1, R(3) + 708);
    R(3) = gm_u32(R(3) + 848);
    hle_getAnmRate__12dWmBgmSync_cFf(ctx, base);
}

/* 0x80902290: (by use) */
static void ph_194ae0(GM_CTX) {
    GM_FN(0x80902290u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x43300000u;
    R(5) = 0x80990000u;
    R(4) = 0x80940000u;
    R(0) = R(0) & 0xFFu;
    { uint32_t ea_ = R(4) - 10512; ctx->f[3].u = ld64(base, ea_); }
    R(0) = (uint32_t)((int32_t)R(0) * 28);
    R(5) = R(5) - 29828;
    gm_set_u32(sp + 8, R(3));
    R(7) = R(5) + R(0);
    gm_set_u32(sp + 16, R(3));
    R(8) = (uint32_t)(int16_t)gm_u16(R(7) + 28);
    R(3) = 0;
    R(6) = (uint32_t)(int16_t)gm_u16(R(7) + 24);
    R(4) = R(8) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    R(5) = (uint32_t)(int16_t)gm_u16(R(7) + 26);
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
                R(5) = 0x80990000u;
                R(4) = R(7) + 7;
                R(5) = R(5) - 29828;
                R(6) = 0x80940000u;
                R(8) = R(5) + R(0);
                R(4) = rotl32(R(4), 29) & 0x1FFFFFFFu;
                R(9) = (uint32_t)(int16_t)gm_u16(R(8) + 28);
                R(5) = 0x80940000u;
                { uint32_t ea_ = R(6) - 10512; ctx->f[5].u = ld64(base, ea_); }
                R(11) = R(9) ^ 0x80000000u;
                LFS(4, R(5) - 10516);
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
        R(6) = 0x80990000u;
        R(5) = 0x80940000u;
        R(6) = R(6) - 29828;
        R(4) = 0x80940000u;
        R(6) = R(6) + R(0);
        { uint32_t ea_ = R(5) - 10512; ctx->f[5].u = ld64(base, ea_); }
        R(5) = (uint32_t)(int16_t)gm_u16(R(6) + 28);
        LFS(3, R(4) - 10516);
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

/* 0x809025A0: (by use) */
static void ph_194df0(GM_CTX) {
    I2_FN(0x809025A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x809025C4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = 0x80990000u;
    R(4) = R(4) - 29608;
    BL(0x809025E8u, hle_strcmp);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + 4);
        R(0) = gm_u8(R(5) + 832);
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(5) + 828);
            R(3) = R(31);
            LFS(1, R(5) + 824);
            R(4) = sp + 8;
            LFS(0, R(5) + 820);
            STFS(sp + 8, 0);
            STFS(sp + 12, 1);
            STFS(sp + 16, 2);
            BL(0x80902624u, hle_fn_80241BE0);
        } else {
            R(3) = R(31);
            R(4) = sp + 20;
            BL(0x80902634u, hle_fn_802418B0);
            R(3) = gm_u32(R(30) + 4);
            LFS(0, sp + 20);
            STFS(R(3) + 820, 0);
            LFS(0, sp + 24);
            STFS(R(3) + 824, 0);
            LFS(0, sp + 28);
            STFS(R(3) + 828, 0);
        }
    }
}

/* 0x80902670: the unit's static init */
static void ph_sinit(GM_CTX) {
    I2_FN(0x80902670u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80990000u;
    R(4) = 0x80900000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) - 29904;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 10552));
    R(4) = R(4) + 10112;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 48);
    NV_R(30, (R(30) + 3504));
    LFS(1, R(31) + 52);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 56);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x809026E0u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80990000u;
        LFS(2, R(31) + 32);
        R(3) = R(3) - 29828;
        LFS(1, R(31) + 60);
        LFS(0, R(31) + 64);
        R(0) = 1;
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 2);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 2);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 2);
        STFS(R(3) + 32, 2);
        STFS(R(3) + 36, 1);
        STFS(R(3) + 40, 2);
        STFS(sp + 8, 2);
        STFS(sp + 12, 0);
        STFS(sp + 16, 2);
        STFS(R(3) + 60, 2);
        STFS(R(3) + 64, 0);
        STFS(R(3) + 68, 2);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x80902780: the unit's static destroy */
static void ph_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 29904;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x809027A0: daWmPlayer_c build (profile WM_PLAYER, 660): new daWmPlayer_c */
static void pl_build(GM_CTX) {
    I2_FN(0x809027A0u);
    R(3) = 780;
    BL(0x809027B4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809027C0u, hle_fn_2_195020);
    }
}

/* 0x8090CE20: (by use) */
static void pl_19f670(GM_CTX) {
    I2_FN(0x8090CE20u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(8) = 0x809A0000u;
    NV_R(31, gm_u32(R(7) - 24708));
    NV_R(23, 0x80350000u);
    NV_R(22, 0x80350000u);
    NV_R(26, 0x80350000u);
    NV_R(21, gm_u32(R(8) + 9112));
    NV_R(19, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(24, R(31));
    NV_R(23, (R(23) + 20048));
    NV_R(22, (R(22) + 20064));
    NV_R(26, (R(26) + 20080));
    NV_R(20, 0);
    NV_R(25, 1);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(24) + 900);
        if (CMPS(R(0), 3) == 0) {
            gm_set_u32(R(23) + 0, R(25));
            R(3) = R(21);
            R(4) = R(20);
            BL(0x8090CE98u, hle_fn_2_1C3A40);
            R(0) = gm_u32(R(22) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(26) + R(0), R(3));
        } else {
            gm_set_u32(R(23) + 0, R(27));
        }
        NV_R(20, (R(20) + 1));
        NV_R(23, (R(23) + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(20), 4);
        NV_R(22, (R(22) + 4));
        NV_R(24, (R(24) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(19);
    BL(0x8090CECCu, hle_fn_2_199DF0);
    gm_set_u32(R(31) + 80, R(28));
    R(0) = 0;
    gm_set_u32(R(31) + 84, R(29));
    gm_set_u8(R(31) + 109, R(0));
    gm_set_u8(sp + 9, R(28));
    gm_set_u8(sp + 8, R(29));
    BL(0x8090CEE8u, hle_CheckIfSinglePlayer);
    if (CMPS(R(3), 0) == 0) {
        R(5) = 0x80430000u;
        R(0) = gm_u8(sp + 9);
        R(3) = gm_u32(R(5) - 24708);
        R(6) = 1;
        R(4) = 42;
        R(3) = R(3) + R(0);
        gm_set_u8(R(3) + 937, R(6));
        R(3) = gm_u32(R(5) - 24708);
        R(0) = gm_u8(sp + 9);
        R(3) = R(3) + R(0);
        gm_set_u8(R(3) + 917, R(4));
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = sp + 9;
    R(6) = sp + 8;
    BL(0x8090CF30u, hle_fn_800FD120);
    R(3) = gm_u8(sp + 9);
    R(4) = 0;
    R(0) = gm_u8(sp + 8);
    gm_set_u32(sp + 24, R(4));
    gm_set_u8(sp + 23, R(4));
    gm_set_u8(sp + 22, R(4));
    gm_set_u8(sp + 21, R(30));
    gm_set_u8(sp + 28, R(28));
    gm_set_u8(sp + 29, R(29));
    gm_set_u8(sp + 30, R(3));
    gm_set_u8(sp + 31, R(0));
    BL(0x8090CF60u, hle_fn_2_1BADF0);
    R(3) = R(31);
    R(4) = sp + 16;
    BL(0x8090CF6Cu, hle_startGame__7dInfo_cFRCQ27dInfo_c15StartGameInfo_s);
    R(11) = sp + 96;
    R(3) = 1;
}

/* 0x8090CF90: (by use) */
static void pl_19f7e0(GM_CTX) {
    R(5) = R(4);
    R(4) = gm_u32(R(3) + 556);
    hle_fn_2_19F7F0(ctx, base);
}

/* 0x8090CFA0: (by use) */
static void pl_19f7f0(GM_CTX) {
    I2_FN(0x8090CFA0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(29, gm_u32(R(7) - 24180));
    NV_R(27, R(3));
    NV_R(30, gm_u32(R(6) - 24708));
    NV_R(28, R(5));
    R(3) = R(29);
    R(5) = sp + 16;
    BL(0x8090CFD8u, hle_fn_80100030);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = R(4) - 23992;
    R(5) = 5;
    R(4) = sp + 16;
    BL(0x8090CFF0u, strncpy_802E19F8);
    R(3) = 255;
    gm_set_u32(R(30) + 80, R(3));
    R(0) = 0;
    R(4) = R(29);
    gm_set_u32(R(30) + 84, R(3));
    R(3) = sp + 36;
    gm_set_u32(R(30) + 96, R(0));
    R(5) = gm_u32(R(27) + 556);
    BL(0x8090D014u, hle_fn_80100200);
    LFS(0, sp + 44);
    R(4) = R(27);
    LFS(1, sp + 40);
    R(3) = sp + 8;
    LFS(2, sp + 36);
    R(5) = sp + 24;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x8090D03Cu, hle_fn_80100DA0);
    R(3) = 0x80430000u;
    LFS(0, sp + 8);
    R(4) = gm_u32(R(3) - 25552);
    R(0) = 1;
    R(3) = 5;
    STFS(R(4) + 436, 0);
    LFS(0, sp + 12);
    STFS(R(4) + 440, 0);
    gm_set_u8(R(4) + 450, R(0));
    BL(0x8090D064u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(3) = 60;
    BL(0x8090D06Cu, startFadeIn__8dFader_cFUs_800B0A20);
    R(3) = 0x80430000u;
    R(4) = R(31) & 0xFFu;
    R(3) = gm_u8(R(3) - 23987);
    R(5) = R(28) & 0xFFu;
    BL(0x8090D080u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
    R(11) = sp + 80;
}

/* 0x8090D0A0: (by use) */
static void pl_19f8f0(GM_CTX) {
    I2_FN(0x8090D0A0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80430000u);
    R(7) = 0x80940000u;
    R(0) = gm_u32(R(30) - 24708);
    NV_R(29, rotl32(R(4), 2) & 0x3FCu);
    { uint32_t ea_ = R(7) + -9988; R(6) = gm_u32(ea_); R(7) = ea_; }
    NV_R(27, R(4));
    R(3) = R(0) + R(29);
    gm_set_u32(sp + 8, R(6));
    NV_R(28, gm_u32(R(3) + 112));
    R(5) = gm_u32(R(7) + 4);
    R(0) = gm_u32(R(7) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 0)) {
        NV_R(31, (sp + 8));
        for (;;) {
            R(3) = 3;
            BL(0x8090D0FCu, hle_rndInt__8dGameComFUl);
            R(4) = gm_u32(R(30) - 24708);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            NV_R(28, gm_u32(R(31) + R(0)));
            R(0) = gm_u32(R(4) + 88);
            if (CMPS(R(28), R(0)) == 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = R(4) + R(29);
        gm_set_u32(R(3) + 112, R(28));
    }
    NV_R(30, (sp + 8));
    NV_R(29, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(27);
        BL(0x8090D130u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
            R(3) = sp + 8;
            NV_R(28, gm_u32(R(3) + R(0)));
            R(11) = sp + 48;
            R(3) = R(28) & 0xFFu;
            return;
        } else {
            NV_R(29, (R(29) + 1));
            NV_R(30, (R(30) + 4));
            if (CMPS(R(29), 3) >= 0) {
                R(11) = sp + 48;
                R(3) = R(28) & 0xFFu;
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x8090D180: the unit's static init */
static void pl_sinit(GM_CTX) {
    I2_FN(0x8090D180u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 10480;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 504);
    R(6) = R(6) - 29240;
    LFS(1, R(5) + 508);
    LFS(0, R(5) + 512);
    R(4) = 0x80910000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 11760;
    R(5) = R(5) + 3528;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8090D1E4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3540, R(0));
}

/* 0x8090D210: the unit's static destroy */
static void pl_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 29240;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8090D230: daWmPuku_c build (profile WM_PUKU, 656): new daWmPuku_c */
static void pu_build(GM_CTX) {
    I2_FN(0x8090D230u);
    R(3) = 1948;
    BL(0x8090D244u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8090D250u, hle_fn_2_19FAB0);
    }
}

/* 0x8090D260: daWmPuku_c::daWmPuku_c() */
static void pu_ctor(GM_CTX) {
    I2_FN(0x8090D260u);
    NV_R(31, R(3));
    BL(0x8090D278u, hle_fn_800F5FD0);
    R(4) = 0x80320000u;
    R(3) = R(31) + 388;
    R(4) = R(4) - 16536;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x8090D28Cu, hle_fn_800F6F40);
    R(4) = 0x80990000u;
    R(3) = R(31) + 1768;
    R(4) = R(4) - 27040;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x8090D2A0u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 1796;
    BL(0x8090D2A8u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 1860;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x8090D2C8u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x8090D2E0: daWmPuku_c::dtor (vtable 0x80989660 + 0x48) */
static void pu_dtor(GM_CTX) {
    I2_FN(0x8090D2E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 1860;
        BL(0x8090D31Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1796;
        R(4) = (uint32_t)-1;
        BL(0x8090D328u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1768;
        R(4) = (uint32_t)-1;
        BL(0x8090D334u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8090D340u, hle_fn_800F74A0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8090D350u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8090D370: daWmPuku_c::create (vtable 0x80989660 + 0x8) */
static void pu_create(GM_CTX) {
    I2_FN(0x8090D370u);
    NV_R(31, R(3));
    BL(0x8090D388u, hle_fn_2_19FD00);
    R(3) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(0, R(3) - 9944);
    R(4) = 0x80990000u;
    LFS(2, R(31) + 176);
    R(4) = R(4) - 27440;
    LFS(1, R(31) + 180);
    R(3) = R(31);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    gm_set_u32(R(31) + 1728, R(4));
    BL(0x8090D3C0u, hle_fn_2_19FF70);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 200);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090D3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8090D3F0: daWmPuku_c::draw (vtable 0x80989660 + 0x2C) */
static void pu_draw(GM_CTX) {
    I2_FN(0x8090D3F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1796);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1796;
    { ctx->lr = 0x8090D418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x8090D424u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x8090D440: daWmPuku_c::doDelete (vtable 0x80989660 + 0x14) */
static void pu_doDelete(GM_CTX) {
    I2_FN(0x8090D440u);
    NV_R(31, R(3));
    BL(0x8090D458u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1788);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1860);
        R(3) = R(31) + 1860;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090D478u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1796);
        R(3) = R(31) + 1796;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090D48Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x8090D4B0: (by use) */
static void pu_19fd00(GM_CTX) {
    I2_FN(0x8090D4B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(26, R(3));
    NV_R(28, (R(28) - 27504));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1768;
    BL(0x8090D4ECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 384;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 400;
    R(3) = R(3) + 4;
    BL(0x8090D504u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(3) = sp + 20;
    R(4) = R(28) + 400;
    BL(0x8090D514u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(26) + 1796;
    R(4) = sp + 8;
    R(5) = R(26) + 1768;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8090D538u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(4) = gm_u32(R(28) + 380);
    NV_R(27, (R(26) + 1860));
    R(3) = sp + 20;
    NV_R(30, 0);
    NV_R(31, 0x80940000u);
    BL(0x8090D550u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(29));
    R(6) = R(26) + 1768;
    R(7) = 0;
    BL(0x8090D570u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u8(R(26) + 1912, R(30));
    R(3) = R(27);
    LFS(1, R(31) - 9940);
    BL(0x8090D580u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(26) + 1796);
    R(3) = R(26) + 1796;
    R(4) = R(27);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090D598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26) + 1796;
    BL(0x8090D5A0u, hle_fn_800F2A30);
    R(3) = R(26) + 1768;
    BL(0x8090D5A8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(28) + 408;
    R(3) = R(26);
    R(6) = R(4);
    R(5) = R(28) + 424;
    R(7) = 1;
    BL(0x8090D5C0u, hle_fn_800F6710);
    R(11) = sp + 48;
}

/* 0x8090D5E0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xC8) */
static void pu_vfC8(GM_CTX) {
    I2_FN(0x8090D5E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1796);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1796;
    { ctx->lr = 0x8090D614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    LFS(3, R(30) + 180);
    LFS(31, R(31) - 9936);
    R(3) = R(30) + 124;
    LFS(0, R(30) + 176);
    LFS(1, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[31].d);
    R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
    STFS(sp + 40, 1);
    STFS(sp + 48, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    STFS(sp + 44, 2);
    BL(0x8090D658u, PSMTXTrans_801C0BD0);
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
    BL(0x8090D684u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = sp + 56;
    ctx->f[0].u = ctx->f[31].u ^ 0x8000000000000000ull;
    STFS(sp + 28, 1);
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[2].d = frsp(ctx->f[0].d);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    BL(0x8090D6A8u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x8090D6B8u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1796;
    R(4) = R(30) + 124;
    BL(0x8090D6C4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1796;
    R(4) = R(30) + 220;
    BL(0x8090D6D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1796;
    R(4) = 0;
    BL(0x8090D6DCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(4) = 0x80990000u;
    R(3) = 0x80940000u;
    R(4) = R(4) - 27440;
    LFS(3, R(3) - 9932);
    LFS(2, R(4) + 8);
    R(3) = R(30);
    LFS(1, R(4) + 12);
    ctx->f[4].u = ctx->f[2].u;
    BL(0x8090D700u, hle_fn_800F6810);
}

/* 0x8090D720: (by use) */
static void pu_19ff70(GM_CTX) {
    I2_FN(0x8090D720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = 0x80320000u;
            R(5) = (uint32_t)-1;
            R(4) = R(4) - 16608;
            R(6) = 0;
            BL(0x8090D778u, hle_fn_800F7560);
        }
    } else {
        R(4) = 0x80320000u;
        R(5) = (uint32_t)-1;
        R(4) = R(4) - 16644;
        R(6) = 0;
        BL(0x8090D760u, hle_fn_800F7560);
    }
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u8(R(3) - 23987);
    BL(0x8090D788u, hle_getEnemyRevivalCount__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(3) = sp + 80;
        BL(0x8090D79Cu, hle_fn_800F8130);
        LFS(0, sp + 80);
        R(4) = R(31);
        STFS(R(31) + 172, 0);
        R(3) = sp + 68;
        R(5) = gm_u32(R(31) + 1672);
        LFS(0, sp + 84);
        STFS(R(31) + 176, 0);
        LFS(0, sp + 88);
        STFS(R(31) + 180, 0);
        R(12) = gm_u32(R(31) + 96);
        R(5) = gm_u32(R(5) + 4);
        R(12) = gm_u32(R(12) + 172);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090D7D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 172);
        R(3) = 0x80990000u;
        LFS(0, sp + 68);
        R(3) = R(3) - 27440;
        LFS(2, R(31) + 176);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(1, R(31) + 180);
        STFS(R(31) + 172, 3);
        LFS(0, sp + 72);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
        STFS(R(31) + 176, 2);
        LFS(0, sp + 76);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(R(31) + 180, 1);
        LFS(0, R(3) + 100);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
        STFS(R(31) + 172, 0);
        LFS(0, R(3) + 104);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
        STFS(R(31) + 176, 0);
        LFS(0, R(3) + 108);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(31) + 180, 0);
    }
    R(3) = R(31) + 388;
    R(4) = 0;
    BL(0x8090D83Cu, hle_fn_800F71A0);
    R(4) = R(31);
    R(3) = sp + 56;
    BL(0x8090D848u, hle_fn_800F8050);
    R(3) = R(31) + 388;
    R(4) = 0;
    BL(0x8090D854u, hle_fn_800F7270);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(31);
    R(5) = gm_u32(R(3) + 4);
    R(3) = sp + 44;
    R(12) = gm_u32(R(12) + 172);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090D870u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, sp + 64);
    R(4) = 0x80990000u;
    LFS(0, sp + 52);
    R(4) = R(4) - 27440;
    LFS(2, sp + 60);
    R(3) = R(31);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d - ctx->f[0].d);
    LFS(1, sp + 48);
    LFS(0, R(4) + 184);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(1, R(4) + 180);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[4].d + ctx->f[0].d);
    LFS(3, sp + 56);
    LFS(2, sp + 44);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[1].d);
    LFS(0, R(4) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    STFS(sp + 36, 5);
    STFS(R(31) + 1932, 6);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(31) + 1928, 1);
    STFS(R(31) + 1924, 0);
    R(12) = gm_u32(R(31) + 96);
    STFS(sp + 32, 2);
    R(12) = gm_u32(R(12) + 192);
    STFS(sp + 40, 4);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 6);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090D8ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = R(31) + 388;
    BL(0x8090D8F8u, hle_fn_800F71A0);
    LFS(1, R(31) + 1932);
    R(3) = R(31);
    LFS(0, R(31) + 180);
    R(4) = sp + 8;
    LFS(3, R(31) + 1928);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(31) + 176);
    LFS(1, R(31) + 1924);
    LFS(0, R(31) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 16, 4);
    BL(0x8090D934u, hle_fn_800F6410);
    R(3) = R(31);
    BL(0x8090D93Cu, hle_fn_800F78E0);
}

/* 0x8090D950: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x7C) */
static void pu_vf7C(GM_CTX) {
    I2_FN(0x8090D950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 56;
    R(4) = R(31);
    BL(0x8090D970u, hle_fn_800F8050);
    R(8) = 0x80990000u;
    R(7) = 0x80370000u;
    R(8) = R(8) - 27440;
    R(3) = R(31);
    LFS(2, R(8) + 124);
    R(4) = sp + 56;
    LFS(1, R(8) + 4);
    R(7) = R(7) + 32224;
    LFS(0, R(8) + 128);
    R(5) = 0;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 120);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(1, R(8) + 116);
    BL(0x8090D9ACu, hle_fn_800F69F0);
    LFS(1, sp + 56);
    R(0) = 0;
    LFS(0, R(31) + 172);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)) || (LFS(1, sp + 60), LFS(0, R(31) + 176), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2))) || (LFS(1, sp + 64), LFS(0, R(31) + 180), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)))) {
        R(0) = 1;
    }
    if (CMPS(R(0), 0) != 0) {
        LFS(1, sp + 64);
        R(3) = R(31);
        LFS(0, R(31) + 180);
        R(4) = sp + 44;
        LFS(3, sp + 60);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(2, R(31) + 176);
        LFS(0, R(31) + 172);
        LFS(1, sp + 56);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
        STFS(sp + 52, 4);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 48, 2);
        STFS(sp + 44, 0);
        BL(0x8090DA28u, hle_fn_800F6410);
        LFS(2, sp + 64);
        LFS(0, R(31) + 180);
        LFS(1, sp + 56);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
        LFS(0, R(31) + 172);
        LFS(3, sp + 60);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(0, R(31) + 176);
        STFS(sp + 40, 2);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        BL(0x8090DA5Cu, hle_fn_801611C0);
        gm_set_u16(R(31) + 1714, R(3));
    } else {
        LFS(1, R(31) + 1932);
        R(3) = R(31);
        LFS(0, R(31) + 180);
        R(4) = sp + 20;
        LFS(3, R(31) + 1928);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(2, R(31) + 176);
        LFS(1, R(31) + 1924);
        LFS(0, R(31) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 24, 2);
        STFS(sp + 20, 0);
        STFS(sp + 28, 4);
        BL(0x8090DAA0u, hle_fn_800F6410);
        LFS(2, R(31) + 1932);
        LFS(0, R(31) + 180);
        LFS(1, R(31) + 1924);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
        LFS(0, R(31) + 172);
        LFS(3, R(31) + 1928);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
        LFS(0, R(31) + 176);
        STFS(sp + 16, 2);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        BL(0x8090DAD4u, hle_fn_801611C0);
        gm_set_u16(R(31) + 1714, R(3));
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(3) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    gm_set_u16(R(31) + 1712, R(0));
}

/* 0x8090DB00: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x80) */
static void pu_vf80(GM_CTX) {
    I2_FN(0x8090DB00u);
    NV_R(30, R(3));
    BL(0x8090DB1Cu, hle_fn_800F6AB0);
    R(0) = gm_u32(R(30) + 1916);
    NV_R(31, 0);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) == 0) {
                    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 1714);
                    R(3) = R(30) + 264;
                    R(5) = 10;
                    R(6) = 8192;
                    R(7) = 1024;
                    BL(0x8090DCF8u, hle_fn_8015F200);
                    R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 1714);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 264);
                    R(5) = (uint32_t)(int16_t)gm_u16(R(30) + 262);
                    R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 264);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 266);
                    gm_set_u16(R(30) + 256, R(5));
                    gm_set_u16(R(30) + 258, R(4));
                    gm_set_u16(R(30) + 260, R(0));
                    if (CR_BIT(ctx, 2)) {
                        NV_R(31, 1);
                    }
                }
            } else {
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 1712);
                R(3) = R(30) + 256;
                R(5) = 10;
                R(6) = 8192;
                R(7) = 1024;
                BL(0x8090DC2Cu, hle_fn_8015F200);
                R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 1712);
                R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
                if (CMPS(R(3), R(0)) == 0) {
                    R(3) = R(30);
                    R(4) = 1;
                    BL(0x8090DC48u, hle_fn_800F8980);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 188);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8090DC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                        gm_set_u8(R(30) + 1764, R(31));
                        BL(0x8090DC70u, hle_isPlayerStarMode__12daWmPlayer_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0x80430000u;
                            R(4) = R(30);
                            R(3) = gm_u32(R(3) - 24160);
                            BL(0x8090DC88u, hle_setEnemyDieByStar__12daWmPlayer_cFP10dWmEnemy_c);
                        } else {
                            R(4) = 0x80430000u;
                            R(3) = 0x80430000u;
                            R(6) = gm_u32(R(4) - 24160);
                            R(5) = R(30);
                            R(4) = 41;
                            R(7) = 128;
                            gm_set_u8(R(6) + 764, R(31));
                            R(6) = 0;
                            R(3) = gm_u32(R(3) - 24148);
                            BL(0x8090DCB4u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                        }
                        R(3) = 1;
                        return;
                    } else {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 176);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8090DCD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = 3;
                        gm_set_u16(R(30) + 1714, R(3));
                        gm_set_u32(R(30) + 1916, R(0));
                    }
                }
            }
        } else {
            R(3) = R(30);
            BL(0x8090DB9Cu, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(6) = 0x80990000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 1796;
                R(6) = R(6) - 27064;
                R(4) = 13;
                R(7) = 0;
                R(8) = 0;
                BL(0x8090DBC8u, hle_fn_80103310);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 90;
                R(6) = 1;
                BL(0x8090DBE0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(0) = 2;
                gm_set_u32(R(30) + 1916, R(0));
            }
            LFS(1, R(30) + 176);
            LFS(0, R(30) + 188);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(3) = 0x80990000u;
                R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 256);
                R(3) = R(3) - 27440;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 172);
                R(0) = R(4) + R(0);
                gm_set_u16(R(30) + 256, R(0));
            }
        }
    } else {
        R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 1714);
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 264);
        if (CMPS(R(4), R(0)) != 0) {
            R(3) = R(30) + 264;
            R(5) = 10;
            R(6) = 8192;
            R(7) = 1024;
            BL(0x8090DB6Cu, hle_fn_8015F200);
            R(4) = (uint32_t)(int16_t)gm_u16(R(30) + 262);
            R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 264);
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 266);
            gm_set_u16(R(30) + 256, R(4));
            gm_set_u16(R(30) + 258, R(3));
            gm_set_u16(R(30) + 260, R(0));
        } else {
            R(0) = 1;
            gm_set_u32(R(30) + 1916, R(0));
        }
    }
    R(3) = R(31);
}

/* 0x8090DD40: daWmPuku_c::processCutsceneCommand (vtable 0x80989660 + 0x60) */
static void pu_processCutsceneCommand(GM_CTX) {
    I2_FN(0x8090DD40u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8090DD68u, hle_fn_800F8230);
    if (CMPS(R(3), 0) == 0 && CMPS(R(30), -1) != 0) {
        if (CMPS(R(31), 0) != 0 && CMPS(R(30), 91) == 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8090DD94u, hle_fn_2_1A0AB0);
        }
        if (CMPS(R(30), 91) == 0) {
            R(3) = R(29);
            BL(0x8090DDA4u, hle_fn_2_1A0C10);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x8090DDC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(0) = 1;
            gm_set_u8(R(29) + 313, R(0));
        }
    }
}

/* 0x8090DDF0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xAC) */
static void pu_vfAC(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(5) * 12);
    R(4) = 0x80990000u;
    R(4) = R(4) - 27440;
    R(4) = R(4) + R(0);
    LFS(0, R(4) + 196);
    LFS(1, R(4) + 192);
    LFS(2, R(4) + 188);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
}

/* 0x8090DE20: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x78) */
static void pu_vf78(GM_CTX) {
    R(3) = 0x80990000u;
    R(3) = R(3) - 27440;
    LFS(1, R(3) + 16);
}

/* 0x8090DE30: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x84) */
static void pu_vf84(GM_CTX) {
    I2_FN(0x8090DE30u);
    NV_R(31, R(3));
    BL(0x8090DE48u, hle_fn_800F84C0);
    R(0) = 1;
    gm_set_u32(R(31) + 1736, R(0));
    gm_set_u32(R(31) + 1740, R(0));
}

/* 0x8090DE70: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x88) */
static void pu_vf88(GM_CTX) {
    I2_FN(0x8090DE70u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x8090DE9Cu, hle_fn_800F8540);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1740);
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) != 0) {
                        if (CMPS(R(0), 5) == 0) {
                            R(3) = R(30);
                            BL(0x8090E0C0u, hle_fn_800F7AB0);
                            NV_R(31, 1);
                        }
                    } else {
                        NV_R(29, 0x80990000u);
                        R(3) = R(30);
                        LFS(0, R(29) - 27440);
                        STFS(R(30) + 268, 0);
                        BL(0x8090E048u, fn_8006CC00);
                        R(3) = R(30);
                        BL(0x8090E050u, hle_UpdateObjectPosBasedOnSpeedValues_real);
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
                        BL(0x8090E084u, hle_fn_800F6CD0);
                        R(3) = sp + 20;
                        R(4) = R(30) + 172;
                        BL(0x8090E090u, fn_801C1650);
                        BL(0x8090E094u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                        R(3) = R(29) - 27440;
                        LFS(0, R(3) + 32);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                            R(3) = R(30);
                            BL(0x8090E0ACu, hle_fn_800F6CB0);
                            R(0) = 5;
                            gm_set_u32(R(30) + 1740, R(0));
                        }
                    }
                } else {
                    R(3) = R(30);
                    BL(0x8090DFD4u, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(6) = 0x80990000u;
                        R(3) = gm_u32(R(3) - 23956);
                        R(5) = R(30) + 1796;
                        R(6) = R(6) - 27064;
                        R(4) = 13;
                        R(7) = 0;
                        R(8) = 0;
                        BL(0x8090E000u, hle_fn_80103310);
                        R(3) = gm_u32(R(30) + 1736);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            R(3) = 2;
                            gm_set_u32(R(30) + 1740, R(3));
                            gm_set_u32(R(30) + 1736, R(0));
                        } else {
                            R(3) = R(30);
                            BL(0x8090E028u, hle_fn_800F6CB0);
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
                    BL(0x8090DF34u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) + 1756);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 1756, R(0));
                }
                R(8) = 0x80990000u;
                R(7) = 0x80370000u;
                R(8) = R(8) - 27440;
                R(3) = R(30);
                LFS(2, R(8) + 48);
                R(4) = R(30) + 172;
                LFS(1, R(8) + 4);
                R(7) = R(7) + 32224;
                LFS(0, R(8) + 52);
                R(5) = 0;
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
                R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 44);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
                LFS(1, R(8) + 40);
                BL(0x8090DF7Cu, hle_fn_800F69F0);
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
                BL(0x8090DFC0u, hle_fn_800F6410);
                R(0) = 3;
                gm_set_u32(R(30) + 1740, R(0));
            }
        } else {
            R(3) = R(30) + 1860;
            BL(0x8090DEDCu, hle_getUpdateRate__Q23m3d6banm_cFv);
            NV_R(29, 0x80990000u);
            R(3) = R(30) + 1860;
            NV_R(29, (R(29) - 27440));
            LFS(0, R(29) + 28);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d + ctx->f[0].d);
            ctx->f[1].u = ctx->f[31].u;
            BL(0x8090DEF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(0, R(29) + 24);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 2;
                gm_set_u32(R(30) + 1740, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* 0x8090E0F0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x8C) */
static void pu_vf8C(GM_CTX) {
    I2_FN(0x8090E0F0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80990000u;
    R(4) = 0x80940000u;
    R(6) = R(6) - 27440;
    LFS(0, R(4) - 9928);
    R(4) = sp + 8;
    LFS(3, R(3) + 176);
    R(5) = R(6) + 56;
    LFS(2, R(6) + 80);
    LFS(1, R(3) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    LFS(3, R(3) + 180);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    STFS(sp + 16, 3);
    LFS(1, R(6) + 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    BL(0x8090E140u, hle_fn_800F85F0);
}

/* 0x8090E150: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x90) */
static void pu_vf90(GM_CTX) {
    R(4) = 0x80990000u;
    R(4) = R(4) - 27440;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 76);
    hle_fn_800F8680(ctx, base);
}

/* 0x8090E160: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x98) */
static void pu_vf98(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1940, R(0));
}

/* 0x8090E170: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0x9C) */
static void pu_vf9C(GM_CTX) {
    I2_FN(0x8090E170u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1940);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        NV_R(31, 1);
                    }
                } else {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 144);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8090E228u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 4;
                        gm_set_u32(R(30) + 1940, R(0));
                    }
                }
            } else {
                R(3) = 0x80430000u;
                R(4) = 1;
                R(3) = gm_u32(R(3) - 24160);
                BL(0x8090E1F8u, hle_fn_80101230);
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 140);
                ctx->ctr = R(12);
                { ctx->lr = 0x8090E20Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 3;
                gm_set_u32(R(30) + 1940, R(0));
            }
        } else {
            BL(0x8090E1D4u, hle_fn_2_1A0C10);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 2;
                gm_set_u32(R(30) + 1940, R(0));
            }
        }
    } else {
        R(4) = 1;
        BL(0x8090E1C4u, hle_fn_2_1A0AB0);
        R(0) = 1;
        gm_set_u32(R(30) + 1940, R(0));
    }
    R(3) = R(31);
}

/* 0x8090E260: (by use) */
static void pu_1a0ab0(GM_CTX) {
    I2_FN(0x8090E260u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    R(3) = sp + 32;
    BL(0x8090E288u, hle_fn_800F8130);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(30);
    R(5) = gm_u32(R(30) + 1672);
    R(3) = sp + 20;
    R(12) = gm_u32(R(12) + 172);
    R(5) = gm_u32(R(5) + 4);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090E2A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(3, sp + 32);
    R(3) = 0x80990000u;
    LFS(0, sp + 20);
    R(3) = R(3) - 27440;
    LFS(2, sp + 36);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[3].d - ctx->f[0].d);
    LFS(1, sp + 24);
    LFS(4, sp + 40);
    R(5) = R(3) + 132;
    LFS(3, sp + 28);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d - ctx->f[1].d);
    LFS(0, R(3) + 100);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
    LFS(1, R(3) + 104);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[6].d + ctx->f[0].d);
    LFS(0, R(3) + 108);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(5) = R(3) + 152;
    }
    R(3) = 0x80990000u;
    R(7) = 0x80370000u;
    R(3) = R(3) - 27440;
    LFS(2, R(5) + 12);
    LFS(1, R(3) + 4);
    R(3) = R(30);
    LFS(0, R(5) + 16);
    R(4) = sp + 32;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    R(6) = (uint32_t)(int16_t)gm_u16(R(5) + 8);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(1, R(5) + 4);
    R(7) = R(7) + 32224;
    R(5) = 0;
    BL(0x8090E344u, hle_fn_800F69F0);
    LFS(1, sp + 40);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    R(4) = sp + 8;
    LFS(3, sp + 36);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(30) + 176);
    LFS(0, R(30) + 172);
    LFS(1, sp + 32);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    STFS(sp + 16, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x8090E380u, hle_fn_800F6410);
    R(3) = 0x80430000u;
    R(6) = 0x80990000u;
    R(3) = gm_u32(R(3) - 23956);
    R(5) = R(30) + 1796;
    R(6) = R(6) - 27052;
    R(4) = 16;
    R(7) = 0;
    R(8) = 0;
    BL(0x8090E3A4u, hle_fn_80103410);
    gm_set_u32(R(30) + 1920, R(3));
}

/* 0x8090E3C0: (by use) */
static void pu_1a0c10(GM_CTX) {
    I2_FN(0x8090E3C0u);
    NV_R(31, R(3));
    BL(0x8090E3D8u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(31) + 1920);
        R(3) = gm_u32(R(3) - 23956);
        BL(0x8090E3F0u, hle_endEffect__18dWmEffectManager_cFi);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8090E410: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xA0) */
static void pu_vfA0(GM_CTX) {
    I2_FN(0x8090E410u);
    R(8) = 0x80990000u;
    R(7) = 0x80370000u;
    R(8) = R(8) - 27440;
    R(4) = R(3) + 172;
    R(7) = R(7) + 32224;
    NV_R(31, R(3));
    R(5) = 0;
    LFS(2, R(8) + 48);
    LFS(1, R(8) + 4);
    LFS(0, R(8) + 52);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 44);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(1, R(8) + 40);
    BL(0x8090E45Cu, hle_fn_800F69F0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090E470u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(0) = 1;
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(31) + 258, R(3));
    gm_set_u16(R(31) + 1712, R(5));
    gm_set_u16(R(31) + 1714, R(3));
    gm_set_u16(R(31) + 1716, R(4));
    gm_set_u8(R(31) + 1936, R(0));
}

/* 0x8090E4B0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xA4) */
static void pu_vfA4(GM_CTX) {
    I2_FN(0x8090E4B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1748);
    if (CMPS(R(0), 0) > 0) {
        BL(0x8090E4D4u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 1936);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0x80430000u;
                R(6) = 0x80990000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(31) + 1796;
                R(6) = R(6) - 27064;
                R(4) = 13;
                R(7) = 0;
                R(8) = 0;
                BL(0x8090E50Cu, hle_fn_80103310);
                R(3) = 0x80430000u;
                R(5) = R(31) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 90;
                R(6) = 1;
                BL(0x8090E524u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(0) = 0;
                gm_set_u8(R(31) + 1936, R(0));
            }
            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 1712);
            R(3) = R(31) + 256;
            R(5) = 10;
            R(6) = 8192;
            R(7) = 1024;
            BL(0x8090E544u, hle_fn_8015F200);
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 1712);
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
            if (CMPS(R(3), R(0)) == 0) {
                R(3) = gm_u32(R(31) + 1748);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1748, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(8) = 0x80990000u;
                    R(7) = 0x80370000u;
                    R(8) = R(8) - 27440;
                    R(3) = R(31);
                    LFS(2, R(8) + 48);
                    R(4) = R(31) + 172;
                    LFS(1, R(8) + 4);
                    R(7) = R(7) + 32224;
                    LFS(0, R(8) + 52);
                    R(5) = 0;
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
                    R(6) = (uint32_t)(int16_t)gm_u16(R(8) + 44);
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
                    LFS(1, R(8) + 40);
                    BL(0x8090E5A0u, hle_fn_800F69F0);
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 176);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8090E5B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u16(R(31) + 258, R(3));
                    gm_set_u8(R(31) + 1936, R(0));
                } else {
                    R(0) = 1;
                    gm_set_u8(R(31) + 1936, R(0));
                    R(3) = 1;
                    return;
                }
            }
        } else {
            LFS(1, R(31) + 176);
            LFS(0, R(31) + 188);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(3) = 0x80990000u;
                R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
                R(3) = R(3) - 27440;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 172);
                R(0) = R(4) + R(0);
                gm_set_u16(R(31) + 256, R(0));
            }
        }
    }
    R(3) = 0;
}

/* 0x8090E620: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xB0) */
static void pu_vfB0(GM_CTX) {
    I2_FN(0x8090E620u);
    gptr sp = gm_frame_sp;
    LFS(2, R(3) + 1932);
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 1924);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(0, R(3) + 172);
    LFS(3, R(3) + 1928);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(0, R(3) + 176);
    STFS(sp + 16, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x8090E660u, hle_fn_801611C0);
    R(3) = (uint32_t)(int16_t)R(3);
}

/* 0x8090E680: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xB4) */
static void pu_vfB4(GM_CTX) {
    R(3) = 0x80990000u;
    R(3) = R(3) - 27440;
    LFS(1, R(3) + 84);
}

/* 0x8090E690: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xB8) */
static void pu_vfB8(GM_CTX) {
    R(3) = R(3) + 1860;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x8090E6A0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xDC) */
static void pu_vfDC(GM_CTX) {
    I2_FN(0x8090E6A0u);
    NV_R(29, R(3));
    R(3) = 100;
    BL(0x8090E6C4u, hle_rndInt__8dGameComFUl);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(31), 0) >= 0) {
            GM_LOOP();
            R(3) = 100;
            BL(0x8090E6D8u, hle_rndInt__8dGameComFUl);
            NV_R(30, R(3));
            NV_R(31, (R(31) - 1));
            continue;
        }
        break;
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090E6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)(int16_t)R(3);
    R(3) = rotl32(R(30), 1) & 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(30)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
}

/* 0x8090E730: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xE4) */
static void pu_vfE4(GM_CTX) {
    R(3) = 0x80990000u;
    R(3) = R(3) - 27440;
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 94);
}

/* 0x8090E740: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xF0) */
static void pu_vfF0(GM_CTX) {
    I2_FN(0x8090E740u);
    NV_R(31, R(3));
    LFS(1, R(3) + 1900);
    R(3) = gm_u32(R(3) + 1744);
    BL(0x8090E760u, hle_getAnmRate__12dWmBgmSync_cFf);
    R(3) = R(31) + 1860;
    BL(0x8090E768u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x8090E780: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xBC) */
static void pu_vfBC(GM_CTX) {
    R(0) = gm_u8(R(3) + 1764);
    R(5) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = gm_u32(R(3) + 1672);
        R(6) = gm_u32(R(4) - 24160);
        R(4) = 0;
        R(0) = gm_u32(R(3) + 8);
        R(3) = gm_u32(R(6) + 556);
        if (CMPS(R(3), R(0)) == 0 && (R(0) = gm_u8(R(6) + 396), CMPS(R(0), 0) == 0)) {
            R(4) = 1;
        }
        if (CMPS(R(4), 0) != 0) {
            R(5) = 1;
        }
    }
    R(3) = R(5);
}

/* 0x8090E7E0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xE8) */
static void pu_vfE8(GM_CTX) {
    R(3) = 0x80990000u;
    R(3) = R(3) - 27440;
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 92);
}

/* 0x8090E7F0: daWmPuku_c::(by use) virtual (vtable 0x80989660 + 0xE0) */
static void pu_vfE0(GM_CTX) {
    R(3) = 0x80990000u;
    R(3) = R(3) - 27440;
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + 96);
}

/* 0x8090E800: the unit's static init */
static void pu_sinit(GM_CTX) {
    I2_FN(0x8090E800u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80990000u;
    R(4) = 0x80910000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) - 27488;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9960));
    R(4) = R(4) - 5648;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 36);
    NV_R(30, (R(30) + 3600));
    LFS(1, R(31) + 40);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 44);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 152, 2);
    STFS(sp + 156, 1);
    STFS(sp + 160, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8090E870u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80990000u;
        LFS(7, R(31) + 24);
        R(3) = R(3) - 27440;
        LFS(3, R(31) + 60);
        LFS(2, R(31) + 64);
        R(0) = 1;
        LFS(6, R(31) + 48);
        LFS(5, R(31) + 52);
        LFS(4, R(31) + 56);
        LFS(1, R(31) + 68);
        LFS(0, R(31) + 72);
        STFS(sp + 140, 7);
        STFS(sp + 144, 6);
        STFS(sp + 148, 7);
        STFS(R(3) + 100, 7);
        STFS(R(3) + 104, 6);
        STFS(R(3) + 108, 7);
        STFS(sp + 128, 5);
        STFS(sp + 132, 7);
        STFS(sp + 136, 4);
        STFS(R(3) + 176, 5);
        STFS(R(3) + 180, 7);
        STFS(R(3) + 184, 4);
        STFS(sp + 116, 7);
        STFS(sp + 120, 3);
        STFS(sp + 124, 2);
        STFS(R(3) + 188, 7);
        STFS(R(3) + 192, 3);
        STFS(R(3) + 196, 2);
        STFS(sp + 104, 1);
        STFS(sp + 108, 3);
        STFS(sp + 112, 0);
        STFS(R(3) + 200, 1);
        STFS(R(3) + 204, 3);
        STFS(R(3) + 208, 0);
        STFS(sp + 92, 7);
        STFS(sp + 96, 3);
        STFS(sp + 100, 2);
        STFS(R(3) + 212, 7);
        STFS(R(3) + 216, 3);
        STFS(R(3) + 220, 2);
        STFS(sp + 80, 7);
        STFS(sp + 84, 7);
        STFS(sp + 88, 7);
        STFS(R(3) + 224, 7);
        STFS(R(3) + 228, 7);
        STFS(R(3) + 232, 7);
        STFS(sp + 68, 7);
        STFS(sp + 72, 7);
        STFS(sp + 76, 7);
        STFS(R(3) + 236, 7);
        STFS(R(3) + 240, 7);
        STFS(R(3) + 244, 7);
        STFS(sp + 56, 7);
        STFS(sp + 60, 7);
        STFS(sp + 64, 7);
        STFS(R(3) + 248, 7);
        STFS(R(3) + 252, 7);
        STFS(R(3) + 256, 7);
        STFS(sp + 44, 7);
        STFS(sp + 48, 7);
        STFS(sp + 52, 7);
        STFS(R(3) + 260, 7);
        STFS(R(3) + 264, 7);
        STFS(R(3) + 268, 7);
        STFS(sp + 32, 7);
        STFS(sp + 36, 7);
        STFS(sp + 40, 7);
        STFS(R(3) + 272, 7);
        STFS(R(3) + 276, 7);
        STFS(R(3) + 280, 7);
        STFS(sp + 20, 7);
        STFS(sp + 24, 7);
        STFS(sp + 28, 7);
        STFS(R(3) + 284, 7);
        STFS(R(3) + 288, 7);
        STFS(R(3) + 292, 7);
        STFS(sp + 8, 7);
        STFS(sp + 12, 7);
        STFS(sp + 16, 7);
        STFS(R(3) + 296, 7);
        STFS(R(3) + 300, 7);
        STFS(R(3) + 304, 7);
        gm_set_u8(R(30) + 16, R(0));
    }
}

/* 0x8090E9F0: the unit's static destroy */
static void pu_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 27488;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8090EA10: daWmSurrender_c build (profile WM_SURRENDER, 669): new daWmSurrender_c */
static void su_build(GM_CTX) {
    I2_FN(0x8090EA10u);
    R(3) = 608;
    BL(0x8090EA24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8090EA30u, hle_fn_2_1A1290);
    }
}

/* 0x8090EA40: daWmSurrender_c::daWmSurrender_c() */
static void su_ctor(GM_CTX) {
    I2_FN(0x8090EA40u);
    NV_R(31, R(3));
    BL(0x8090EA58u, hle_fn_800F5FD0);
    R(4) = 0x80990000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) - 26616;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x8090EA74u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x8090EA84u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 2;
    BL(0x8090EAA4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x8090EAC0: daWmSurrender_c::dtor (vtable 0x80989808 + 0x48) */
static void su_dtor(GM_CTX) {
    I2_FN(0x8090EAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 2;
        R(3) = R(3) + 488;
        BL(0x8090EAFCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x8090EB08u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x8090EB14u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x8090EB2Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x8090EB38u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8090EB44u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8090EB54u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8090EB70: daWmSurrender_c::create (vtable 0x80989808 + 0x8) */
static void su_create(GM_CTX) {
    I2_FN(0x8090EB70u);
    NV_R(31, R(3));
    BL(0x8090EB88u, hle_fn_2_1A14F0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 9872);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x8090EBB4u, hle_fn_2_1A16D0);
    R(3) = R(31) + 424;
    R(4) = (uint32_t)-1;
    R(5) = 129;
    BL(0x8090EBC4u, hle_fn_8016A2A0);
    R(3) = 1;
}

/* 0x8090EBE0: daWmSurrender_c::execute (vtable 0x80989808 + 0x20) */
static void su_execute(GM_CTX) {
    I2_FN(0x8090EBE0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x8090EC08u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090EC24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8090EC2Cu, hle_fn_2_1A16D0);
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090EC40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8090EC60: daWmSurrender_c::draw (vtable 0x80989808 + 0x2C) */
static void su_draw(GM_CTX) {
    I2_FN(0x8090EC60u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090EC7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8090EC90: daWmSurrender_c::doDelete (vtable 0x80989808 + 0x14) */
static void su_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8090ECA0: (by use) */
static void su_1a14f0(GM_CTX) {
    I2_FN(0x8090ECA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(29, 0x80940000u);
    NV_R(30, 0x80990000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(29, (R(29) - 9880));
    NV_R(30, (R(30) - 26768));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x8090ECE4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 112;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 128;
    R(3) = R(3) + 4;
    BL(0x8090ECFCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 420, R(3));
    R(3) = R(24) + 420;
    R(4) = R(30) + 128;
    BL(0x8090ED0Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(24) + 424;
    R(4) = sp + 8;
    R(5) = R(24) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8090ED30u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(24) + 424;
    BL(0x8090ED38u, hle_fn_800F2A20);
    NV_R(26, R(24));
    NV_R(30, (R(30) + 104));
    NV_R(28, (R(24) + 488));
    NV_R(27, (R(29) + 0));
    NV_R(25, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(24) + 420;
        BL(0x8090ED58u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(31));
        R(6) = R(24) + 392;
        R(7) = 0;
        BL(0x8090ED78u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 540, R(0));
        LFS(1, R(29) + 12);
        BL(0x8090ED8Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        NV_R(25, (R(25) + 1));
        NV_R(28, (R(28) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 2);
        NV_R(27, (R(27) + 4));
        NV_R(26, (R(26) + 56));
        NV_R(30, (R(30) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(24);
    BL(0x8090EDB0u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(24);
        BL(0x8090EDC0u, hle_fn_2_1A1780);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + 12);
            R(3) = R(24) + 488;
            BL(0x8090EDD4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(29) + 12);
            R(3) = R(24) + 488;
            BL(0x8090EDE0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(12) = gm_u32(R(24) + 424);
            R(3) = R(24) + 424;
            R(4) = R(24) + 488;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090EDF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(24) + 600, R(0));
        } else {
            LFS(1, R(29) + 16);
            R(3) = R(24) + 544;
            BL(0x8090EE10u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(29) + 12);
            R(3) = R(24) + 544;
            BL(0x8090EE1Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            R(12) = gm_u32(R(24) + 424);
            R(3) = R(24) + 424;
            R(4) = R(24) + 544;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090EE34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(R(24) + 600, R(0));
        }
    }
    R(3) = R(24);
    BL(0x8090EE44u, hle_fn_800FD800);
    if (CMPS(R(3), 4) == 0) {
        R(0) = 0;
        gm_set_u8(R(24) + 292, R(0));
    }
    R(3) = R(24) + 392;
    BL(0x8090EE5Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x8090EE80: (by use) */
static void su_1a16d0(GM_CTX) {
    I2_FN(0x8090EE80u);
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
    BL(0x8090EECCu, PSMTXTrans_801C0BD0);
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
    BL(0x8090EEF8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x8090EF04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x8090EF10u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x8090EF1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8090EF30: (by use) */
static void su_1a1780(GM_CTX) {
    I2_FN(0x8090EF30u);
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x8090EF50u, hle_fn_800FD840);
    if (CMPS(R(3), 0) != 0 && (R(3) = R(30), BL(0x8090EF60u, hle_fn_800FD820), CMPS(R(3), 2) == 0) && (R(3) = R(30), BL(0x8090EF70u, hle_fn_800FD860), CMPS(R(3), 0) == 0)) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    BL(0x8090EF84u, hle_fn_800FD8E0);
    if (CMPS(R(3), 0) != 0 && (R(3) = R(30), BL(0x8090EF94u, hle_fn_800FD960), CMPS(R(3), 0) == 0)) {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x8090EFC0: daWmSurrender_c::processCutsceneCommand (vtable 0x80989808 + 0x60) */
static void su_processCutsceneCommand(GM_CTX) {
    I2_FN(0x8090EFC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 17) != 0) {
                if (CMPS(R(4), 13) == 0) {
                    R(0) = gm_u8(R(3) + 600);
                    if (CMPS(R(0), 0) != 0) {
                        BL(0x8090F03Cu, hle_fn_2_1A1970);
                    } else {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8090F050u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                R(3) = 644;
                R(4) = 0;
                BL(0x8090F00Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = 60;
                    gm_set_u32(R(30) + 604, R(0));
                } else {
                    R(0) = 1;
                    gm_set_u32(R(30) + 604, R(0));
                }
            }
        }
        if (CMPS(R(31), 17) != 0) {
            if (CMPS(R(31), 13) != 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 313, R(0));
            } else {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x8090F0D4u, hle_fn_2_1A1A10);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8090F0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            R(3) = gm_u32(R(30) + 604);
            if (CMPS(R(3), 1) == 0) {
                R(3) = R(30);
                BL(0x8090F078u, hle_fn_2_1A1970);
                R(3) = gm_u32(R(30) + 604);
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 604, R(0));
            } else {
                if (CMPS(R(3), 0) > 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(30) + 604, R(0));
                } else {
                    R(3) = R(30);
                    R(4) = R(31);
                    BL(0x8090F0A8u, hle_fn_2_1A1A10);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8090F0C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x8090F120: (by use) */
static void su_1a1970(GM_CTX) {
    I2_FN(0x8090F120u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80990000u;
        R(3) = R(3) + 420;
        R(4) = gm_u32(R(4) - 26664);
        BL(0x8090F150u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + 488;
        R(4) = R(31) + 424;
        R(5) = sp + 8;
        R(6) = 1;
        BL(0x8090F168u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80940000u;
        R(3) = R(31) + 424;
        LFS(1, R(4) - 9860);
        R(4) = R(31) + 488;
        BL(0x8090F17Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80940000u;
        R(3) = R(31) + 488;
        LFS(1, R(4) - 9864);
        BL(0x8090F18Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = 0x80430000u;
        R(5) = R(31) + 172;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 35;
        R(6) = 1;
        BL(0x8090F1A4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    }
}

/* 0x8090F1C0: (by use) */
static void su_1a1a10(GM_CTX) {
    I2_FN(0x8090F1C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 488;
        BL(0x8090F1F0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80990000u;
            R(3) = R(30) + 420;
            R(4) = R(4) - 26664;
            R(4) = gm_u32(R(4) + 4);
            BL(0x8090F20Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 544;
            R(4) = R(30) + 424;
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x8090F224u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            R(4) = 0x80940000u;
            R(3) = R(30) + 424;
            LFS(1, R(4) - 9860);
            R(4) = R(30) + 544;
            BL(0x8090F238u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            R(4) = 0x80940000u;
            R(3) = R(30) + 544;
            LFS(1, R(4) - 9864);
            BL(0x8090F248u, hle_setUpdateRate__Q23m3d6banm_cFf);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 13);
            R(3) = 1;
            R(0) = 0;
            gm_set_u8(R(30) + 313, R(3));
            gm_set_u8(R(30) + 600, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(6) = 0x80990000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 424;
                R(6) = R(6) - 26624;
                R(4) = 39;
                R(7) = 0;
                R(8) = 0;
                BL(0x8090F284u, hle_fn_80103310);
            } else {
                R(3) = 0x80430000u;
                R(6) = 0x80990000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 424;
                R(6) = R(6) - 26624;
                R(4) = 40;
                R(7) = 0;
                R(8) = 0;
                BL(0x8090F2ACu, hle_fn_80103310);
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8090F2E0: the unit's static init */
static void su_sinit(GM_CTX) {
    I2_FN(0x8090F2E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 9880;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 24);
    R(6) = R(6) - 26752;
    LFS(1, R(5) + 28);
    LFS(0, R(5) + 32);
    R(4) = 0x80910000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 3216;
    R(5) = R(5) + 3624;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8090F344u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 3636, R(0));
}

/* 0x8090F370: the unit's static destroy */
static void su_destroy(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 26752;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x8090F390: daYoganIntermittent_c build (profile YOGAN_INTERMITTENT, 322): new daYoganIntermittent_c */
static void yi_build(GM_CTX) {
    I2_FN(0x8090F390u);
    gptr sp = gm_frame_sp;
    R(3) = 2704;
    BL(0x8090F3ACu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x8090F3BCu, __ct__13dActorState_cFv_80066FC0);
        R(4) = 0x80990000u;
        R(3) = R(29) + 976;
        R(4) = R(4) - 26272;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8090F3D0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x8090F3E0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, (R(29) + 1072));
        R(3) = R(27);
        BL(0x8090F3ECu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80950000u;
        R(4) = 0x80330000u;
        R(3) = R(3) + 5416;
        gm_set_u32(R(27) + 0, R(3));
        R(4) = R(4) - 27176;
        gm_set_u32(R(29) + 1128, R(30));
        R(3) = R(29) + 1144;
        gm_set_u32(R(29) + 1132, R(4));
        gm_set_u32(R(29) + 1136, R(30));
        gm_set_u32(R(29) + 1140, R(30));
        BL(0x8090F418u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(28, (R(29) + 1220));
        R(3) = R(3) - 27272;
        gm_set_u32(R(29) + 1132, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1172, R(30));
        BL(0x8090F434u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(27, (R(29) + 1516));
        NV_R(31, (R(31) - 26280));
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x8090F464u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, (R(29) + 1812));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x8090F48Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        NV_R(27, (R(29) + 2108));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x8090F4B4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, (R(29) + 2404));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x8090F4DCu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x8090F520: daYoganIntermittent_c::create (vtable 0x80989960 + 0x8) */
static void yi_create(GM_CTX) {
    I2_FN(0x8090F520u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9840));
    NV_R(30, R(3));
    BL(0x8090F544u, hle_fn_2_1A1EA0);
    LFS(2, R(31) + 128);
    R(4) = R(30);
    LFS(0, R(30) + 176);
    R(3) = R(30) + 328;
    LFS(3, R(31) + 124);
    R(5) = R(31) + 88;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[2].d);
    LFS(0, R(31) + 132);
    STFS(R(30) + 220, 3);
    STFS(R(30) + 224, 3);
    STFS(R(30) + 228, 3);
    STFS(R(30) + 1216, 2);
    STFS(R(30) + 176, 1);
    STFS(R(30) + 180, 0);
    BL(0x8090F580u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x8090F588u, hle_ActivePhysics_AddToList);
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    LFS(3, R(31) + 136);
    R(3) = R(30) + 1132;
    LFS(1, R(5) - 17656);
    R(4) = 0;
    LFS(2, R(31) + 140);
    R(5) = 0;
    LFS(0, R(6) - 17652);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    BL(0x8090F5C8u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(31) + 124);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1132;
    BL(0x8090F5D8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 4);
    LFS(0, R(31) + 136);
    R(0) = R(0) & 0x1u;
    STFS(R(30) + 1184, 0);
    if (CMPS(R(0), 1) == 0) {
        LFS(0, R(31) + 144);
        R(4) = 0x809A0000u;
        STFS(R(30) + 224, 0);
        R(3) = R(30) + 916;
        R(4) = R(4) + 3912;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090F614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 3656;
        ctx->ctr = R(12);
        { ctx->lr = 0x8090F634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x8090F650: (by use) */
static void yi_1a1ea0(GM_CTX) {
    I2_FN(0x8090F650u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80990000u);
    NV_R(30, (R(30) - 26352));
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x8090F690u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 36;
    R(3) = R(3) + 4;
    BL(0x8090F6A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) + 36;
    BL(0x8090F6B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8090F6DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1004;
    R(4) = R(30) + 48;
    BL(0x8090F6E8u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1128, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1132;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8090F710u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 976;
    BL(0x8090F718u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8090F740: daYoganIntermittent_c::execute (vtable 0x80989960 + 0x20) */
static void yi_execute(GM_CTX) {
    I2_FN(0x8090F740u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8090F770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1132);
    R(3) = R(29) + 1132;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090F784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, 0x80940000u);
    R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 258);
    LFS(1, R(30) - 9692);
    R(4) = 0x80990000u;
    LFS(0, R(29) + 176);
    R(0) = R(3) + 512;
    NV_R(31, 0x80940000u);
    gm_set_u16(R(29) + 258, R(0));
    LFS(2, R(29) + 172);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, R(31) - 9688);
    R(3) = R(29) + 1812;
    STFS(sp + 20, 2);
    R(4) = R(4) - 25368;
    R(6) = sp + 20;
    STFS(sp + 24, 1);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 28, 0);
    R(12) = gm_u32(R(29) + 1812);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090F7E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 2108);
    R(4) = 0x80990000u;
    R(3) = R(29) + 2108;
    R(6) = sp + 20;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25388;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8090F810u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) - 9692);
    R(4) = 0x80990000u;
    LFS(0, R(29) + 176);
    R(3) = R(29) + 2404;
    LFS(2, R(29) + 172);
    R(4) = R(4) - 25348;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, R(31) - 9688);
    STFS(sp + 8, 2);
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    R(8) = 0;
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(29) + 2404);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090F85Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8090F864u, hle_fn_2_1A2200);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8090F870u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x8090F890: daYoganIntermittent_c::draw (vtable 0x80989960 + 0x2C) */
static void yi_draw(GM_CTX) {
    I2_FN(0x8090F890u);
    { uint32_t ea_ = R(3) + 1008; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090F8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8090F8C0: daYoganIntermittent_c::(by use) virtual (vtable 0x80989960 + 0x38) */
static void yi_vf38(GM_CTX) {
}

/* 0x8090F8D0: daYoganIntermittent_c::doDelete (vtable 0x80989960 + 0x14) */
static void yi_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8090F8E0: (by use) a state (the member pointer at 0x8093DA00) */
static void yi_state0(GM_CTX) {
    I2_FN(0x8090F8E0u);
    NV_R(31, gm_u32(R(4) + 4));
    R(4) = R(3);
    R(3) = gm_u8(R(31) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = gm_u32(R(4) + 4);
        R(5) = 8;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090F928u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if (CMPU(R(3), 0x3u) == 0 && (R(3) = gm_u16(R(31) + 8), R(3) = R(3) + 0x10000u, R(0) = R(3) - 133, R(0) = R(0) & 0xFFFFu, CMPU(R(0), 0x1u) <= 0) && (R(0) = gm_u32(R(31) + 1516), CMPS(R(0), 0) < 0)) {
            R(3) = 0x80AD0000u;
            R(5) = 0x80940000u;
            R(0) = gm_u32(R(3) - 6824);
            R(3) = R(31) + 1472;
            gm_set_u32(R(31) + 1516, R(0));
            R(4) = 0;
            LFS(1, R(5) - 9704);
            BL(0x8090F978u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(12) = gm_u32(R(31) + 96);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 10952;
            ctx->ctr = R(12);
            { ctx->lr = 0x8090F994u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8090F9B0: (by use) */
static void yi_1a2200(GM_CTX) {
    I2_FN(0x8090F9B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x8090FA04u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8090FA18u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8090FA2Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8090FA40u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8090FA54u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8090FA60u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 220;
    BL(0x8090FA6Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8090FA78u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x8090FA80u, hle_fn_2_1A2330);
}

/* 0x8090FAA0: (by use) */
static void yi_1a22f0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + 1176);
    R(4) = R(4) - 9840;
    LFS(2, R(4) + 160);
    LFS(1, R(4) + 136);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(4) + 164);
    LFS(2, R(4) + 156);
    STFS(R(3) + 356, 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[3].d);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 368, 1);
}

/* 0x8090FAE0: (by use) */
static void yi_1a2330(GM_CTX) {
    I2_FN(0x8090FAE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8090FAFCu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80990000u;
    R(3) = sp + 8;
    R(4) = R(4) - 26288;
    BL(0x8090FB10u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x8090FB30u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1196;
    BL(0x8090FB3Cu, hle_fn_8016F130);
    LFS(1, R(31) + 1200);
    R(3) = 0x80940000u;
    LFS(0, R(31) + 176);
    LFS(2, R(3) - 9672);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(31) + 1204, 2);
    STFS(R(31) + 1176, 0);
}

/* 0x8090FB70: (by use) */
static void yi_1a23c0(GM_CTX) {
    LFS(2, R(3) + 1184);
    LFS(1, R(3) + 1192);
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        LFS(0, R(3) + 1188);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
        STFS(R(3) + 1184, 0);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1))) {
            STFS(R(3) + 1184, 1);
        }
    } else {
        if (CR_BIT(ctx, 1) && (LFS(0, R(3) + 1188), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d), STFS(R(3) + 1184, 0), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0)))) {
            STFS(R(3) + 1184, 1);
        }
    }
}

/* 0x8090FBC0: (by use) */
static void yi_1a2410(GM_CTX) {
    I2_FN(0x8090FBC0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8090FBDCu, hle_removeFromList__13ActivePhysicsFv);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(0, R(3) - 9704);
    R(0) = 60;
    LFS(1, R(4) - 9668);
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 0);
    STFS(R(31) + 224, 0);
    gm_set_u32(R(31) + 1180, R(0));
}

/* 0x8090FC20: (by use) */
static void yi_1a2470(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base);
}

/* 0x8090FC30: (by use) */
static void yi_1a2480(GM_CTX) {
    I2_FN(0x8090FC30u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1180);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1180, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(R(4) - 25248));
        R(4) = R(30) + 172;
        BL(0x8090FC6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 777;
        R(6) = 0;
        BL(0x8090FC80u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(30) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 3784;
        ctx->ctr = R(12);
        { ctx->lr = 0x8090FC9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8090FCC0: (by use) */
static void yi_1a2510(GM_CTX) {
    I2_FN(0x8090FCC0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8090FCDCu, hle_removeFromList__13ActivePhysicsFv);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(0, R(3) - 9704);
    R(3) = 150;
    LFS(1, R(4) - 9668);
    R(0) = 0;
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 0);
    STFS(R(31) + 224, 0);
    gm_set_u32(R(31) + 1180, R(3));
    gm_set_u16(R(31) + 1208, R(0));
}

/* 0x8090FD20: (by use) */
static void yi_1a2570(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base);
}

/* 0x8090FD30: (by use) */
static void yi_1a2580(GM_CTX) {
    I2_FN(0x8090FD30u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1180);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1180, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(R(4) - 25248));
        R(4) = R(30) + 172;
        BL(0x8090FD6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 777;
        R(6) = 0;
        BL(0x8090FD80u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(30) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 3784;
        ctx->ctr = R(12);
        { ctx->lr = 0x8090FD9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8090FDC0: (by use) */
static void yi_1a2610(GM_CTX) {
    I2_FN(0x8090FDC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    R(4) = R(4) - 26304;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9840));
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x8090FDF0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1128, R(3));
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1132;
    R(7) = 0;
    BL(0x8090FE10u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(31) + 124);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1132;
    BL(0x8090FE20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) + 0);
    LFS(0, R(31) + 136);
    STFS(R(30) + 1192, 1);
    STFS(R(30) + 1184, 1);
    STFS(R(30) + 224, 0);
}

/* 0x8090FE50: (by use) */
static void yi_1a26a0(GM_CTX) {
}

/* 0x8090FE60: (by use) */
static void yi_1a26b0(GM_CTX) {
    I2_FN(0x8090FE60u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 9840;
    LFS(2, R(4) + 36);
    NV_R(31, R(3));
    LFS(1, R(3) + 224);
    LFS(0, R(3) + 1184);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 224, 0);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 224, 2);
        R(4) = 0x809A0000u;
        R(4) = R(4) + 3848;
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090FEB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x8090FEC0u, hle_fn_2_1A22F0);
}

/* 0x8090FEE0: (by use) */
static void yi_1a2730(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 24) & 0x7u;
    if (CMPS(R(0), 0) == 0) {
        R(0) = 3;
        gm_set_u32(R(3) + 1212, R(0));
    } else {
        gm_set_u32(R(3) + 1212, R(0));
    }
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(5) = R(5) - 9840;
    LFS(0, R(4) - 9704);
    LFS(1, R(5) + 4);
    R(4) = 180;
    R(0) = 1;
    gm_set_u32(R(3) + 1180, R(4));
    STFS(R(3) + 1188, 1);
    STFS(R(3) + 1192, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x8090FF30: (by use) */
static void yi_1a2780(GM_CTX) {
}

/* 0x8090FF40: (by use) */
static void yi_1a2790(GM_CTX) {
    I2_FN(0x8090FF40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    R(6) = R(3) + 1196;
    R(4) = R(4) - 25408;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1220);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 1220;
    { ctx->lr = 0x8090FF94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1516);
    R(4) = 0x80990000u;
    R(3) = R(30) + 1516;
    R(6) = R(30) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25428;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8090FFC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(30) + 224);
    R(3) = R(30);
    LFS(30, R(30) + 1184);
    BL(0x8090FFD0u, hle_fn_2_1A23C0);
    R(3) = 0x80940000u;
    LFS(1, R(30) + 224);
    LFS(2, R(30) + 1184);
    LFS(0, R(3) - 9704);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    STFS(R(30) + 224, 1);
    if (CR_BIT(ctx, 2)) {
        if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(3) = 0x80940000u;
            LFS(0, R(3) - 9840);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(30) + 1192, 0);
        } else {
            if (CR_BIT(ctx, 0)) {
                R(6) = gm_u32(R(30) + 1212);
                R(5) = 0x80430000u;
                R(3) = sp + 8;
                R(4) = R(30) + 172;
                R(0) = R(6) - 1;
                gm_set_u32(R(30) + 1212, R(0));
                NV_R(31, gm_u32(R(5) - 25248));
                BL(0x80910030u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 777;
                R(6) = 0;
                BL(0x80910044u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                R(3) = 0x80940000u;
                LFS(0, R(3) - 9840);
                STFS(R(30) + 1192, 0);
            }
        }
    }
    R(3) = 0x80940000u;
    R(3) = R(3) - 9840;
    LFS(1, R(3) + 36);
    if (((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 0)) && (LFS(0, R(30) + 224), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) || ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 1)) && (LFS(0, R(30) + 224), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)))) {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 9704);
        STFS(R(30) + 1192, 0);
    }
    R(0) = gm_u32(R(30) + 1212);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(30) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 3912;
        ctx->ctr = R(12);
        { ctx->lr = 0x809100D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80910100: (by use) */
static void yi_1a2950(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(5) = R(5) - 9840;
    R(0) = 1;
    LFS(1, R(5) + 8);
    LFS(0, R(4) - 9664);
    LFS(2, R(5) + 12);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(R(3) + 1188, 2);
    STFS(R(3) + 1192, 1);
    STFS(R(3) + 1184, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80910140: (by use) */
static void yi_1a2990(GM_CTX) {
}

/* 0x80910150: (by use) */
static void yi_1a29a0(GM_CTX) {
    I2_FN(0x80910150u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9840));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x8091018Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(R(3) - 25248));
    R(3) = sp + 8;
    R(4) = R(28) + 172;
    BL(0x809101A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 778;
    R(7) = 0;
    BL(0x809101BCu, fn_80199390);
    R(12) = gm_u32(R(28) + 1220);
    R(4) = 0x80990000u;
    R(3) = R(28) + 1220;
    R(6) = R(28) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25408;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809101E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1516);
    R(4) = 0x80990000u;
    R(3) = R(28) + 1516;
    R(6) = R(28) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25428;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80910214u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x8091021Cu, hle_fn_2_1A23C0);
    LFS(1, R(28) + 224);
    R(3) = R(31) + 56;
    LFS(0, R(28) + 1184);
    R(0) = gm_u32(R(28) + 4);
    R(4) = gm_u32(R(28) + 864);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(0) = rotl32(R(0), 22) & 0x1Cu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    STFS(R(28) + 224, 1);
    LFS(2, R(3) + R(0));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(4), 2) == 0) {
            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[2].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                STFS(R(28) + 224, 2);
                R(4) = 0x809A0000u;
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(28) + 916);
                R(4) = R(4) + 3976;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x809102B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    } else {
        LFS(0, R(31) + 180);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31) + 0;
            R(0) = 2;
            LFS(1, R(3) + 24);
            LFS(0, R(3) + 8);
            gm_set_u32(R(28) + 864, R(0));
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            STFS(R(28) + 1192, 0);
        }
    }
    R(3) = R(28);
    BL(0x809102BCu, hle_fn_2_1A22F0);
}

/* 0x809102E0: (by use) */
static void yi_1a2b30(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 28) & 0x7u;
    if (CMPS(R(0), 0) == 0) {
        R(0) = 3;
        gm_set_u32(R(3) + 1212, R(0));
    } else {
        gm_set_u32(R(3) + 1212, R(0));
    }
    R(4) = 0x80940000u;
    R(5) = 240;
    LFS(0, R(4) - 9704);
    R(0) = 1;
    gm_set_u32(R(3) + 1180, R(5));
    STFS(R(3) + 1192, 0);
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80910320: (by use) */
static void yi_1a2b70(GM_CTX) {
}

/* 0x80910330: (by use) */
static void yi_1a2b80(GM_CTX) {
    I2_FN(0x80910330u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9840));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1008);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1008;
    { ctx->lr = 0x8091037Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1220);
    R(4) = 0x80990000u;
    R(3) = R(28) + 1220;
    R(6) = R(28) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25408;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809103A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1516);
    R(4) = 0x80990000u;
    R(3) = R(28) + 1516;
    R(6) = R(28) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25428;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809103D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(R(28) + 0));
    NV_R(29, gm_u32(R(3) - 25248));
    R(3) = sp + 8;
    R(4) = R(28) + 172;
    BL(0x809103ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 8;
    R(4) = 778;
    R(7) = 0;
    BL(0x80910404u, fn_80199390);
    LFS(31, R(28) + 224);
    R(3) = R(28);
    LFS(30, R(28) + 1184);
    BL(0x80910414u, hle_fn_2_1A23C0);
    LFS(1, R(28) + 224);
    LFS(2, R(28) + 1184);
    LFS(0, R(31) + 136);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    STFS(R(28) + 224, 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 0;
        cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d);
        LFS(1, R(3) + 24);
        if (CR_BIT(ctx, 1)) {
            ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(0, R(3) + 8);
            R(3) = gm_u32(R(28) + 1212);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            R(0) = R(3) - 1;
            gm_set_u32(R(28) + 1212, R(0));
            STFS(R(28) + 1192, 0);
        } else {
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(3) + 8);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                STFS(R(28) + 1192, 0);
            }
        }
    }
    R(0) = gm_u32(R(28) + 4);
    R(3) = R(31) + 56;
    R(0) = rotl32(R(0), 22) & 0x1Cu;
    LFS(1, R(3) + R(0));
    if (((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 0)) && (LFS(0, R(28) + 224), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) || ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[1].d), CR_BIT(ctx, 1)) && (LFS(0, R(28) + 224), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)))) {
        LFS(0, R(31) + 136);
        STFS(R(28) + 1192, 0);
    }
    R(0) = gm_u32(R(28) + 1212);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(28) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 4040;
        ctx->ctr = R(12);
        { ctx->lr = 0x809104ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28);
    BL(0x809104F4u, hle_fn_2_1A22F0);
}

/* 0x80910530: (by use) */
static void yi_1a2d80(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    R(4) = R(4) - 9840;
    LFS(2, R(5) - 9704);
    LFS(0, R(4) + 16);
    LFS(1, R(4) + 20);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    STFS(R(3) + 1184, 2);
    STFS(R(3) + 1188, 1);
    STFS(R(3) + 1192, 0);
}

/* 0x80910560: (by use) */
static void yi_1a2db0(GM_CTX) {
}

/* 0x80910570: (by use) */
static void yi_1a2dc0(GM_CTX) {
    I2_FN(0x80910570u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    R(6) = R(3) + 1196;
    R(4) = R(4) - 25408;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1220);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 1220;
    { ctx->lr = 0x809105B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1516);
    R(4) = 0x80990000u;
    R(3) = R(29) + 1516;
    R(6) = R(29) + 1196;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(4) - 25428;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x809105E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(R(3) - 25248));
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x809105FCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 778;
    R(7) = 0;
    BL(0x80910614u, fn_80199390);
    R(3) = R(29);
    BL(0x8091061Cu, hle_fn_2_1A23C0);
    LFS(1, R(29) + 224);
    R(3) = R(29);
    LFS(0, R(29) + 1184);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(29) + 224, 0);
    BL(0x80910634u, hle_fn_2_1A22F0);
    R(3) = 0x80940000u;
    LFS(1, R(29) + 224);
    LFS(0, R(3) - 9704);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + 224, 0);
        R(4) = 0x809A0000u;
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(29) + 916);
        R(4) = R(4) + 3720;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091066Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80910690: daYoganIntermittent_c::dtor (vtable 0x80989960 + 0x48) */
static void yi_dtor(GM_CTX) {
    I2_FN(0x80910690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x964u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x809106D4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809106E8u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x83Cu; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80910704u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80910718u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x714u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80910734u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80910748u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x5ECu; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80910764u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80910778u, hle___dt__Q23EGG6EffectFv);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x4C4u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80910794u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x809107A8u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + 1132;
        R(4) = (uint32_t)-1;
        BL(0x809107B4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x809107C4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1008;
        R(4) = (uint32_t)-1;
        BL(0x809107D0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = (uint32_t)-1;
        BL(0x809107DCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x809107E8u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x809107F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80910820: (by use) */
static void yi_1a3070(GM_CTX) {
    I2_FN(0x80910820u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80990000u);
    NV_R(28, 0x809A0000u);
    NV_R(29, (R(29) - 26352));
    R(3) = R(29) + 328;
    NV_R(27, gm_u32(R(29) + 328));
    R(6) = R(29) + 340;
    R(5) = R(29) + 352;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, (R(28) + 3640));
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 580;
    R(10) = gm_u32(R(29) + 340);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 352);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x809108A4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80990000u);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, (R(30) - 25480));
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80910000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 3472;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091090Cu, __register_global_object_8076D820);
    R(3) = R(29) + 364;
    R(6) = R(29) + 376;
    R(5) = R(29) + 388;
    NV_R(27, gm_u32(R(29) + 364));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 620;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 376);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 388);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x8091096Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 3472;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809109C8u, __register_global_object_8076D820);
    R(3) = R(29) + 400;
    R(6) = R(29) + 412;
    R(5) = R(29) + 424;
    NV_R(27, gm_u32(R(29) + 400));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 656;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 412);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 424);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80910A28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 3472;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80910A84u, __register_global_object_8076D820);
    R(3) = R(29) + 436;
    R(6) = R(29) + 448;
    R(5) = R(29) + 460;
    NV_R(27, gm_u32(R(29) + 436));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 448);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 460);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80910AE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 3472;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80910B40u, __register_global_object_8076D820);
    R(3) = R(29) + 472;
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 472));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 744;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 484);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 496);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80910BA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 3472;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80910BFCu, __register_global_object_8076D820);
    R(3) = R(29) + 508;
    R(6) = R(29) + 520;
    R(5) = R(29) + 532;
    NV_R(27, gm_u32(R(29) + 508));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 788;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 520);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 532);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80910C5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 3472;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80910CB8u, __register_global_object_8076D820);
    R(3) = R(29) + 544;
    R(6) = R(29) + 556;
    R(5) = R(29) + 568;
    NV_R(27, gm_u32(R(29) + 544));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 828;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 556);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 568);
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
    BL(0x80910D18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 3472;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 384;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80910D74u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x80910F10: daYoshiEgg_c build (profile AC_YOSHI_EGG, 330): new daYoshiEgg_c */
static void ye_build(GM_CTX) {
    I2_FN(0x80910F10u);
    R(3) = 1552;
    BL(0x80910F30u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80910F40u, hle___ct__5dEn_cFv);
        R(4) = 0x80990000u;
        R(3) = R(30) + 1316;
        R(4) = R(4) - 25136;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80910F54u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80910F64u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, (R(30) + 1412));
        R(3) = R(29);
        BL(0x80910F70u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80950000u;
        R(4) = 0x80330000u;
        R(3) = R(3) + 5416;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = R(4) - 27176;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80910F9Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 27320;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80910FD0: daYoshiEgg_c::create (vtable 0x80989DD0 + 0x8) */
static void ye_create(GM_CTX) {
    I2_FN(0x80910FD0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 911);
    NV_R(31, 0x809A0000u);
    NV_R(29, 0x80940000u);
    NV_R(30, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(31, (R(31) + 4088));
    NV_R(29, (R(29) - 9648));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 80);
        STFS(R(3) + 180, 0);
    } else {
        LFS(0, R(29) + 84);
        STFS(R(3) + 180, 0);
    }
    NV_R(28, gm_u32(R(3) + 4));
    R(4) = R(29) + 64;
    LFS(4, R(29) + 88);
    R(0) = 0;
    LFS(3, R(29) + 92);
    R(8) = R(28) & 0xFu;
    LFS(7, R(4) + 4);
    R(7) = rotl32(R(28), 20) & 0xFu;
    LFS(8, R(29) + 64);
    R(6) = rotl32(R(28), 8) & 0xFu;
    LFS(5, R(4) + 12);
    R(5) = rotl32(R(28), 4) & 0x7u;
    LFS(6, R(4) + 8);
    R(4) = rotl32(R(28), 16) & 0xFu;
    LFS(2, R(29) + 96);
    NV_R(27, rotl32(R(28), 28) & 0xFFu);
    LFS(1, R(29) + 100);
    LFS(0, R(29) + 104);
    gm_set_u32(R(3) + 1528, R(8));
    gm_set_u32(R(3) + 1532, R(7));
    gm_set_u32(R(3) + 1520, R(6));
    gm_set_u32(R(3) + 1524, R(5));
    gm_set_u32(R(3) + 1544, R(4));
    STFS(R(3) + 208, 4);
    STFS(R(3) + 212, 3);
    STFS(R(3) + 216, 4);
    STFS(R(3) + 800, 8);
    STFS(R(3) + 804, 7);
    STFS(R(3) + 792, 6);
    STFS(R(3) + 796, 5);
    gm_set_u8(R(3) + 877, R(0));
    STFS(R(3) + 244, 2);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 252, 4);
    STFS(R(3) + 276, 0);
    R(3) = R(30);
    BL(0x809110ACu, hle_fn_2_1A3BE0);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = R(29) + 20;
    R(6) = R(29) + 32;
    R(7) = R(29) + 48;
    BL(0x809110C4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(30) + 1532);
    LFS(0, R(29) + 96);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(30) + 220, 0);
    STFS(R(30) + 224, 0);
    STFS(R(30) + 228, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u8(R(30) + 911);
        if (CMPU(R(0), 0x1u) != 0) {
            LFS(0, R(29) + 108);
            STFS(R(30) + 180, 0);
        }
        cr_cmp_u(ctx, 0, R(27), 0x3u);
        R(0) = 8;
        gm_set_u32(R(30) + 1536, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1520);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = rotl32(R(28), 1) & 0x1u;
                gm_set_u8(R(30) + 840, R(0));
                R(3) = R(30);
                R(4) = R(31) + 208;
                R(12) = gm_u32(R(30) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80911130u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(4) = R(31) + 80;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8091114Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(0) = gm_u32(R(30) + 1520);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = rotl32(R(28), 1) & 0x1u;
                gm_set_u8(R(30) + 840, R(0));
                R(3) = R(30);
                R(4) = R(31) + 144;
                R(12) = gm_u32(R(30) + 96);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8091117Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(4) = R(31) + 16;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80911198u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    } else {
        R(0) = gm_u32(R(30) + 288);
        R(3) = R(30);
        R(4) = rotl32(R(28), 12) & 0xFu;
        R(0) = R(0) | 0x10u;
        gm_set_u32(R(30) + 288, R(0));
        BL(0x809111B4u, hle_fn_2_1A3F50);
        gm_set_u8(R(30) + 840, R(27));
        R(3) = R(30);
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(30) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x809111D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x809111F0: daYoshiEgg_c::execute (vtable 0x80989DD0 + 0x20) */
static void ye_execute(GM_CTX) {
    I2_FN(0x809111F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80911218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80911220u, hle_fn_2_1A3AE0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8091122Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80911250: daYoshiEgg_c::draw (vtable 0x80989DD0 + 0x2C) */
static void ye_draw(GM_CTX) {
    I2_FN(0x80911250u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091126Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80911280: daYoshiEgg_c::doDelete (vtable 0x80989DD0 + 0x14) */
static void ye_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80911290: (by use) */
static void ye_1a3ae0(GM_CTX) {
    I2_FN(0x80911290u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x809112E4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x809112F8u, PSMTXTrans_801C0BD0);
    LFS(1, R(31) + 220);
    R(3) = sp + 40;
    LFS(2, R(31) + 224);
    LFS(3, R(31) + 228);
    BL(0x8091130Cu, PSMTXScale_801C0C60);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8091131Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80911330u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80911344u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80911358u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80911364u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80911370u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80911390: (by use) */
static void ye_1a3be0(GM_CTX) {
    I2_FN(0x80911390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    NV_R(28, 0x80990000u);
    NV_R(29, 0x80940000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(27, R(3));
    NV_R(28, (R(28) - 25320));
    NV_R(29, (R(29) - 9648));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x809113DCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(28) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 36;
    R(3) = R(3) + 4;
    BL(0x809113F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1344, R(3));
    R(3) = R(27) + 1344;
    R(4) = R(28) + 36;
    BL(0x80911404u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1348;
    R(4) = sp + 24;
    R(5) = R(27) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80911428u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1348;
    BL(0x80911430u, hle_oneSetupType__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 48;
    BL(0x8091143Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80911460u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(27) + 1412;
    R(4) = R(27) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x80911478u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 96);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1412;
    BL(0x80911488u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27) + 1344;
    R(4) = R(28) + 36;
    BL(0x80911494u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(27) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x809114BCu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(27) + 1316;
    BL(0x809114C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(5) = gm_u32(R(27) + 1528);
    R(4) = R(29) + 112;
    R(0) = gm_u32(R(27) + 1468);
    R(3) = R(27) + 1472;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 28, R(0));
    LFS(31, R(4) + R(5));
    R(4) = R(27) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x809114F4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1348);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091150Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(27) + 1472;
    R(4) = 0;
    BL(0x8091151Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(29) + 88);
    R(3) = R(27) + 1472;
    R(4) = 0;
    BL(0x8091152Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(11) = sp + 64;
}

/* 0x80911550: (by use) */
static void ye_1a3da0(GM_CTX) {
    I2_FN(0x80911550u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80990000u;
    R(5) = R(5) - 25244;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80911588u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80940000u;
    gm_set_u32(sp + 8, R(3));
    R(4) = R(4) - 9520;
    R(3) = R(29) + 1412;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    BL(0x809115A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 1348;
    LFS(1, R(31) - 9552);
    R(4) = R(29) + 1412;
    BL(0x809115BCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(31) - 9552);
    R(3) = R(29) + 1412;
    BL(0x809115C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 1516, R(30));
}

/* 0x809115F0: (by use) */
static void ye_1a3e40(GM_CTX) {
    R(0) = gm_u8(R(3) + 911);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80940000u;
        LFS(1, R(3) - 9508);
    } else {
        R(3) = 0x80940000u;
        LFS(1, R(3) - 9504);
    }
}

/* 0x80911620: (by use) */
static void ye_1a3e70(GM_CTX) {
    I2_FN(0x80911620u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(8) = 0x80990000u;
    R(8) = R(8) - 25152;
    LFS(0, R(4) - 9556);
    R(5) = sp + 8;
    LFS(2, R(3) + 176);
    R(4) = 0;
    LFS(1, R(3) + 180);
    R(6) = 0;
    LFS(3, R(3) + 172);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(sp + 8, 3);
    R(7) = 0;
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    R(0) = gm_u32(R(3) + 1528);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(8) + R(0));
    BL(0x80911678u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80911690: (by use) */
static void ye_1a3ee0(GM_CTX) {
    I2_FN(0x80911690u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809116A8u, hle_fn_2_1A3E70);
    LFS(0, R(31) + 180);
    R(4) = 0x80940000u;
    LFS(1, R(31) + 176);
    R(4) = R(4) - 9496;
    LFS(2, R(31) + 172);
    R(3) = sp + 8;
    STFS(sp + 8, 2);
    R(5) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(31) + 1528);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x809116E0u, hle_createYoshi__9daPyMng_cFR7mVec3_ciP7dAcPy_c);
    R(3) = R(31);
    BL(0x809116E8u, hle_Delete__7fBase_cFv);
}

/* 0x80911700: (by use) */
static void ye_1a3f50(GM_CTX) {
    I2_FN(0x80911700u);
    cr_cmp_u(ctx, 0, R(4), 0xFu);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 8;
        gm_set_u32(R(3) + 1536, R(0));
    } else {
        R(5) = gm_u32(R(3) + 1544);
        if (CMPS(R(5), 0) == 0) {
            R(3) = R(4);
            BL(0x8091173Cu, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(3) + 4240);
                R(4) = 0;
                R(3) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(3), 1) == 0) {
                    R(4) = 1;
                } else {
                    if (CMPS(R(3), 2) == 0) {
                        R(4) = 2;
                    } else {
                        if (CMPS(R(3), 6) == 0) {
                            R(4) = 3;
                        } else {
                            R(0) = R(3) - 4;
                            R(0) = R(0) & 0xFFu;
                            if (CMPU(R(0), 0x1u) <= 0) {
                                R(4) = 4;
                            }
                        }
                    }
                }
                R(3) = 0x80940000u;
                R(0) = rotl32(R(4), 2) & 0x3FCu;
                R(3) = R(3) - 9480;
                R(0) = gm_u32(R(3) + R(0));
                gm_set_u32(R(31) + 1536, R(0));
            } else {
                R(0) = 8;
                gm_set_u32(R(31) + 1536, R(0));
            }
        } else {
            cr_cmp_u(ctx, 0, R(5), 0x3u);
            R(6) = 0;
            if (!(CR_BIT(ctx, 1))) {
                R(0) = 1;
                gm_set_u32(R(3) + 1540, R(0));
            } else {
                if (CMPU(R(5), 0x5u) <= 0) {
                    R(6) = 0;
                } else {
                    R(0) = 8;
                    { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    { uint64_t t_ = (uint64_t)(R(5)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
                    R(4) = R(5) - R(0);
                    R(6) = R(4) + 2;
                }
            }
            R(4) = 0x80940000u;
            R(0) = rotl32(R(6), 2) & 0x3FCu;
            R(4) = R(4) - 9460;
            R(0) = gm_u32(R(4) + R(0));
            gm_set_u32(R(3) + 1536, R(0));
        }
    }
}

/* 0x80911820: (by use) */
static void ye_1a4070(GM_CTX) {
    I2_FN(0x80911820u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(3) = 60;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(4) + 1536);
    R(4) = R(0) | 0x4000000u;
    BL(0x80911864u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80911880: (by use) */
static void ye_1a40d0(GM_CTX) {
    I2_FN(0x80911880u);
    NV_R(31, R(3));
    BL(0x80911898u, hle_fn_2_1A3E70);
    R(3) = R(31);
    BL(0x809118A0u, hle_fn_2_1A4070);
    R(3) = R(31);
    BL(0x809118A8u, hle_Delete__7fBase_cFv);
}

/* 0x809118C0: (by use) */
static void ye_1a4110(GM_CTX) {
    I2_FN(0x809118C0u);
    NV_R(31, R(3));
    BL(0x809118D8u, hle_fn_2_1A3E70);
    R(3) = 0x80430000u;
    R(6) = gm_u8(R(31) + 911);
    R(3) = gm_u32(R(3) - 25280);
    R(4) = R(31) + 172;
    R(5) = 5;
    BL(0x809118F0u, fn_80066740);
    R(3) = R(31);
    BL(0x809118F8u, hle_Delete__7fBase_cFv);
}

/* 0x80911910: (by use) */
static void ye_1a4160(GM_CTX) {
    R(4) = 1;
    R(0) = 13;
    gm_set_u8(R(3) + 1550, R(4));
    R(4) = 0;
    gm_set_u16(R(3) + 1548, R(0));
    hle_fn_2_1A3DA0(ctx, base);
}

/* 0x80911930: (by use) */
static void ye_1a4180(GM_CTX) {
}

/* 0x80911940: (by use) */
static void ye_1a4190(GM_CTX) {
    I2_FN(0x80911940u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80911968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x80911970u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80911980u, hle_fn_2_1A3E40);
        STFS(R(31) + 180, 1);
        R(3) = R(31);
        R(4) = 2;
        BL(0x80911990u, hle_fn_2_1A3DA0);
        R(12) = gm_u32(R(31) + 96);
        R(4) = 0x809A0000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = R(4) + 4424;
        ctx->ctr = R(12);
        { ctx->lr = 0x809119ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809119C0: (by use) */
static void ye_1a4210(GM_CTX) {
    R(4) = 1;
    R(0) = 13;
    gm_set_u8(R(3) + 1550, R(4));
    R(4) = 1;
    gm_set_u16(R(3) + 1548, R(0));
    hle_fn_2_1A3DA0(ctx, base);
}

/* 0x809119E0: (by use) */
static void ye_1a4230(GM_CTX) {
}

/* 0x809119F0: (by use) */
static void ye_1a4240(GM_CTX) {
    I2_FN(0x809119F0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80911A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80911A24u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80911A2Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u16(R(30) + 1548);
    R(4) = 0;
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u16(R(30) + 1548, R(0));
    }
    R(0) = gm_u16(R(30) + 1548);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x80911A58u, hle_fn_2_1A3E40);
        STFS(R(30) + 180, 1);
        R(4) = 1;
    }
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(30);
        BL(0x80911A70u, hle_SomeStrangeModification);
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        NV_R(31, R(3));
        if (!(CR_BIT(ctx, 2))) {
            R(4) = 0x80940000u;
            R(3) = R(30);
            LFS(0, R(4) - 9560);
            R(4) = 2;
            STFS(R(30) + 236, 0);
            STFS(R(30) + 232, 0);
            BL(0x80911A98u, hle_fn_2_1A3DA0);
            R(12) = gm_u32(R(30) + 96);
            R(4) = 0x809A0000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 4424;
            ctx->ctr = R(12);
            { ctx->lr = 0x80911AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = R(31) & 0x2u;
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80940000u;
            LFS(0, R(3) - 9448);
            STFS(R(30) + 236, 0);
        }
    }
}

/* 0x80911AE0: (by use) */
static void ye_1a4330(GM_CTX) {
    I2_FN(0x80911AE0u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9648));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 220);
        BL(0x80911B1Cu, hle_fn_800B2F10);
        LFS(0, R(31) + 216);
        R(0) = gm_u8(R(30) + 840);
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d + ctx->f[1].d);
        if (CMPS(R(0), 0) != 0) {
            ctx->f[31].u = ctx->f[31].u ^ 0x8000000000000000ull;
        }
        LFS(1, R(31) + 228);
        BL(0x80911B3Cu, hle_fn_800B2F10);
        LFS(2, R(31) + 224);
        LFS(0, R(31) + 88);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(30) + 232, 31);
        STFS(R(30) + 236, 1);
        STFS(R(30) + 240, 0);
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(4) = R(31) + 208;
        LFS(1, R(31) + 232);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + 88);
        LFS(2, R(4) + R(0));
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 1);
        STFS(R(3) + 240, 0);
    }
    R(3) = 1;
    R(0) = 13;
    gm_set_u8(R(30) + 1550, R(3));
    R(3) = R(30);
    R(4) = 1;
    gm_set_u16(R(30) + 1548, R(0));
    BL(0x80911B98u, hle_fn_2_1A3DA0);
}

/* 0x80911BC0: (by use) */
static void ye_1a4410(GM_CTX) {
}

/* 0x80911BD0: (by use) */
static void ye_1a4420(GM_CTX) {
    hle_fn_2_1A4240(ctx, base);
}

/* 0x80911BE0: (by use) */
static void ye_1a4430(GM_CTX) {
    I2_FN(0x80911BE0u);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9648));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(31) + 220);
        BL(0x80911C14u, hle_fn_800B2F10);
        LFS(0, R(31) + 216);
        R(0) = gm_u8(R(30) + 840);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[1].d);
        if (CMPS(R(0), 0) != 0) {
            ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        }
        LFS(1, R(31) + 248);
        LFS(0, R(31) + 88);
        STFS(R(30) + 232, 2);
        STFS(R(30) + 236, 1);
        STFS(R(30) + 240, 0);
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(4) = R(31) + 240;
        LFS(1, R(31) + 248);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + 88);
        LFS(2, R(4) + R(0));
        STFS(R(3) + 232, 2);
        STFS(R(3) + 236, 1);
        STFS(R(3) + 240, 0);
    }
    R(3) = 1;
    R(0) = 13;
    gm_set_u8(R(30) + 1550, R(3));
    R(3) = R(30);
    R(4) = 1;
    gm_set_u16(R(30) + 1548, R(0));
    BL(0x80911C84u, hle_fn_2_1A3DA0);
}

/* 0x80911CA0: (by use) */
static void ye_1a44f0(GM_CTX) {
}

/* 0x80911CB0: (by use) */
static void ye_1a4500(GM_CTX) {
    hle_fn_2_1A4240(ctx, base);
}

/* 0x80911CC0: (by use) */
static void ye_1a4510(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    R(6) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(5) - 9392;
    LFS(1, R(5) + R(0));
    R(0) = 0;
    LFS(0, R(4) - 9384);
    R(4) = 1;
    gm_set_u8(R(3) + 1550, R(6));
    STFS(R(3) + 232, 1);
    STFS(R(3) + 236, 0);
    gm_set_u8(R(3) + 1551, R(0));
    hle_fn_2_1A3DA0(ctx, base);
}

/* 0x80911D00: (by use) */
static void ye_1a4550(GM_CTX) {
}

/* 0x80911D10: (by use) */
static void ye_1a4560(GM_CTX) {
    I2_FN(0x80911D10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80911D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80911D40u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80911D48u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80911D50u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u8(R(31) + 1551);
        if (CMPS(R(4), 0) == 0) {
            R(3) = 0x80940000u;
            R(0) = R(4) + 1;
            LFS(0, R(3) - 9384);
            STFS(R(31) + 236, 0);
            gm_set_u8(R(31) + 1551, R(0));
        } else {
            R(4) = 0x80940000u;
            R(3) = R(31);
            LFS(0, R(4) - 9560);
            R(4) = 2;
            STFS(R(31) + 236, 0);
            STFS(R(31) + 232, 0);
            BL(0x80911D98u, hle_fn_2_1A3DA0);
            R(12) = gm_u32(R(31) + 96);
            R(4) = 0x809A0000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 4424;
            ctx->ctr = R(12);
            { ctx->lr = 0x80911DB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80911DD0: (by use) */
static void ye_1a4620(GM_CTX) {
    I2_FN(0x80911DD0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(R(4) - 25248));
    R(4) = R(5) + 172;
    BL(0x80911DF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 606;
    R(6) = 0;
    BL(0x80911E0Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80911E20: (by use) */
static void ye_1a4670(GM_CTX) {
}

/* 0x80911E30: (by use) */
static void ye_1a4680(GM_CTX) {
    I2_FN(0x80911E30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80911E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80911E60u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80911E68u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80911E70u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u8(R(31) + 1551);
        if (CMPS(R(4), 0) == 0) {
            R(3) = 0x80940000u;
            R(0) = R(4) + 1;
            LFS(0, R(3) - 9384);
            STFS(R(31) + 236, 0);
            gm_set_u8(R(31) + 1551, R(0));
        } else {
            R(3) = 0x80940000u;
            LFS(0, R(3) - 9560);
            STFS(R(31) + 236, 0);
            STFS(R(31) + 232, 0);
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80911EB4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1532);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80911ED0u, hle_fn_2_1A3EE0);
        } else {
            R(0) = gm_u32(R(31) + 1540);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                BL(0x80911EE8u, hle_fn_2_1A40D0);
            } else {
                R(3) = R(31);
                BL(0x80911EF4u, hle_fn_2_1A4110);
            }
        }
    }
}

/* 0x80911F10: daYoshiEgg_c::(by use) virtual (vtable 0x80989DD0 + 0x150) */
static void ye_vf150(GM_CTX) {
    R(3) = 0;
}

/* 0x80911F20: daYoshiEgg_c::(by use) virtual (vtable 0x80989DD0 + 0x64) */
static void ye_vf64(GM_CTX) {
}

/* 0x80911F30: daYoshiEgg_c::dtor (vtable 0x80989DD0 + 0x48) */
static void ye_dtor(GM_CTX) {
    I2_FN(0x80911F30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 1472;
        BL(0x80911F60u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x80911F70u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = (uint32_t)-1;
        BL(0x80911F7Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = (uint32_t)-1;
        BL(0x80911F88u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80911F94u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80911FA4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80911FC0: (by use) */
static void ye_1a4810(GM_CTX) {
    I2_FN(0x80911FC0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80990000u);
    NV_R(29, 0x809A0000u);
    NV_R(28, (R(28) - 25320));
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(R(28) + 848));
    R(6) = R(28) + 860;
    R(5) = R(28) + 872;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, (R(29) + 4088));
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1064;
    R(10) = gm_u32(R(28) + 860);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 872);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80912044u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80990000u);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, (R(30) - 24052));
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80910000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 9328;
    R(10) = gm_u32(sp + 200);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809120ACu, __register_global_object_8076D820);
    R(3) = R(28) + 884;
    R(6) = R(28) + 896;
    R(5) = R(28) + 908;
    NV_R(27, gm_u32(R(28) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 908);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x8091210Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 9328;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80912168u, __register_global_object_8076D820);
    R(3) = R(28) + 920;
    R(6) = R(28) + 932;
    R(5) = R(28) + 944;
    NV_R(27, gm_u32(R(28) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 944);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x809121C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 9328;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80912224u, __register_global_object_8076D820);
    R(3) = R(28) + 956;
    R(6) = R(28) + 968;
    R(5) = R(28) + 980;
    NV_R(27, gm_u32(R(28) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1164;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 980);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80912284u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 9328;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809122E0u, __register_global_object_8076D820);
    R(3) = R(28) + 992;
    R(6) = R(28) + 1004;
    R(5) = R(28) + 1016;
    NV_R(27, gm_u32(R(28) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1200;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1016);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80912340u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 9328;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091239Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1028;
    R(6) = R(28) + 1040;
    R(5) = R(28) + 1052;
    NV_R(27, gm_u32(R(28) + 1028));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1232;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1040);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1052);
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
    BL(0x809123FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 9328;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 320;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80912458u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x809125F0: daYoshiFire_c build (profile YOSHI_FIRE, 19): new daYoshiFire_c */
static void yf_build(GM_CTX) {
    I2_FN(0x809125F0u);
    R(3) = 1280;
    BL(0x80912610u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80912620u, hle___ct__13dStageActor_cFv);
        R(4) = 0x80990000u;
        R(3) = R(30) + 916;
        R(4) = R(4) - 23908;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80912634u, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80310000u;
        R(3) = 0x80940000u;
        R(4) = R(4) + 30816;
        gm_set_u32(R(30) + 944, R(4));
        LFS(0, R(3) - 9376);
        NV_R(29, (R(30) + 980));
        STFS(R(30) + 960, 0);
        NV_R(31, 0);
        R(3) = R(29);
        gm_set_u32(R(30) + 964, R(31));
        gm_set_u32(R(30) + 968, R(31));
        BL(0x80912664u, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 26280;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x809126B0: daYoshiFire_c::create (vtable 0x8098A29C + 0x8) */
static void yf_create(GM_CTX) {
    I2_FN(0x809126B0u);
    R(6) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9376));
    NV_R(30, R(3));
    R(5) = R(31) + 4;
    R(0) = gm_u32(R(3) + 4);
    R(4) = rotl32(R(0), 28) & 0xFu;
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(3) + 909, R(4));
    R(4) = R(30);
    gm_set_u32(R(3) + 972, R(0));
    R(6) = gm_u32(R(6) - 24120);
    R(0) = gm_u8(R(6) + 4623);
    gm_set_u8(R(3) + 841, R(0));
    R(3) = R(3) + 328;
    BL(0x80912704u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + 972);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(0) = 21;
            gm_set_u8(R(30) + 373, R(0));
        }
    } else {
        R(0) = 20;
        gm_set_u8(R(30) + 373, R(0));
    }
    LFS(2, R(31) + 0);
    R(0) = 0;
    LFS(1, R(31) + 40);
    R(3) = R(30) + 944;
    LFS(0, R(31) + 44);
    R(4) = R(30) + 916;
    gm_set_u32(R(30) + 976, R(0));
    R(5) = 2;
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 808, 0);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + 944);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x80912778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x809127A0: daYoshiFire_c::(by use) virtual (vtable 0x8098A29C + 0x38) */
static void yf_vf38(GM_CTX) {
}

/* 0x809127B0: daYoshiFire_c::doDelete (vtable 0x8098A29C + 0x14) */
static void yf_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x809127C0: daYoshiFire_c::execute (vtable 0x8098A29C + 0x20) */
static void yf_execute(GM_CTX) {
    I2_FN(0x809127C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 1) == 0) {
        BL(0x809127E4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(4) = 0x80940000u;
        LFS(3, R(31) + 180);
        LFS(2, R(31) + 176);
        R(3) = R(31) + 944;
        LFS(1, R(31) + 172);
        LFS(0, R(4) - 9328);
        STFS(R(31) + 948, 1);
        STFS(R(31) + 952, 2);
        STFS(R(31) + 956, 3);
        STFS(R(31) + 960, 0);
        R(12) = gm_u32(R(31) + 944);
        STFS(sp + 8, 1);
        R(12) = gm_u32(R(12) + 12);
        STFS(sp + 12, 2);
        STFS(sp + 16, 3);
        ctx->ctr = R(12);
        { ctx->lr = 0x80912828u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 972);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) == 0) {
                R(12) = gm_u32(R(31) + 980);
                R(4) = 0x80990000u;
                R(3) = R(31) + 980;
                R(6) = R(31) + 172;
                R(12) = gm_u32(R(12) + 160);
                R(4) = R(4) - 23968;
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x8091289Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(12) = gm_u32(R(31) + 980);
            R(4) = 0x80990000u;
            R(3) = R(31) + 980;
            R(6) = R(31) + 172;
            R(12) = gm_u32(R(12) + 160);
            R(4) = R(4) - 23984;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x8091286Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x809128A8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x809128C0: (by use) a state (the member pointer at 0x8093DB7C) */
static void yf_state0(GM_CTX) {
    I2_FN(0x809128C0u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 161);
    NV_R(30, gm_u32(R(4) + 4));
    R(0) = R(0) | 0x2u;
    NV_R(29, gm_u32(R(3) + 4));
    gm_set_u8(R(3) + 161, R(0));
    R(3) = gm_u8(R(30) + 908);
    R(0) = R(3) + 255;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091291Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 96);
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        NV_R(31, (uint32_t)(int8_t)R(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80912938u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(0), R(31)) == 0) {
            R(0) = gm_u16(R(28) + 152);
            R(0) = R(0) & 0xFFFEu;
            gm_set_u16(R(28) + 152, R(0));
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x8091296Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u16(R(28) + 152);
                R(0) = R(0) & 0xFFFEu;
                gm_set_u16(R(28) + 152, R(0));
            } else {
                R(0) = gm_u32(R(30) + 4240);
                if (CMPS(R(0), 3) != 0) {
                    R(3) = R(29);
                    BL(0x80912998u, hle_fn_2_1A52F0);
                }
            }
        }
    }
}

/* 0x809129C0: daYoshiFire_c::(by use) virtual (vtable 0x8098A29C + 0x8C) */
static void yf_vf8C(GM_CTX) {
    I2_FN(0x809129C0u);
    R(0) = 1;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9376));
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(3) + 976, R(0));
    R(3) = R(3) + 328;
    BL(0x809129F8u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80912A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    gm_set_u8(R(29) + 909, R(0));
    R(4) = R(30);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    { ctx->lr = 0x80912A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(29) + 176);
    LFS(1, R(31) + 52);
    LFS(0, R(31) + 56);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    STFS(R(29) + 180, 0);
    STFS(R(29) + 176, 1);
    R(0) = gm_u8(R(30) + 840);
    gm_set_u8(R(29) + 840, R(0));
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 60);
        STFS(R(29) + 232, 0);
    } else {
        LFS(0, R(31) + 64);
        STFS(R(29) + 232, 0);
    }
    LFS(2, R(30) + 268);
    R(3) = 1;
    LFS(1, R(31) + 68);
    LFS(0, R(29) + 232);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(29) + 232, 0);
}

/* 0x80912AA0: (by use) */
static void yf_1a52f0(GM_CTX) {
    I2_FN(0x80912AA0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 972);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80990000u;
            R(5) = R(30) + 172;
            R(3) = R(3) - 23928;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80912B34u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(R(4) - 25248));
            R(4) = R(30) + 172;
            BL(0x80912B48u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 617;
            R(6) = 0;
            BL(0x80912B5Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
    } else {
        R(3) = 0x80990000u;
        R(5) = R(30) + 172;
        R(3) = R(3) - 23948;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80912AECu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(R(4) - 25248));
        R(4) = R(30) + 172;
        BL(0x80912B00u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 614;
        R(6) = 0;
        BL(0x80912B14u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(3) = R(30) + 328;
    BL(0x80912B64u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(30);
    BL(0x80912B6Cu, hle_Delete__7fBase_cFv);
}

/* 0x80912B90: daYoshiFire_c::draw (vtable 0x8098A29C + 0x2C) */
static void yf_draw(GM_CTX) {
    I2_FN(0x80912B90u);
    R(0) = gm_u32(R(3) + 976);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 944; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80912BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80912BD0: daYoshiFire_c::dtor (vtable 0x8098A29C + 0x48) */
static void yf_dtor(GM_CTX) {
    I2_FN(0x80912BD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80912C14u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80912C28u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + 916;
        R(4) = (uint32_t)-1;
        BL(0x80912C34u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80912C40u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80912C50u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80912C70: daEndingMain_c build (profile AC_ENDING_MAIN, 38): new daEndingMain_c */
static void em_build(GM_CTX) {
    I2_FN(0x80912C70u);
    R(3) = 1048;
    BL(0x80912C88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80912C98u, __ct__13dActorState_cFv_80066FC0);
        R(4) = 0x80990000u;
        R(3) = R(31) + 980;
        R(4) = R(4) - 23344;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80912CACu, hle___ct__Q24dDvd8loader_cFv);
    }
    R(3) = R(31);
}

/* 0x80912CD0: daEndingMain_c::create (vtable 0x8098A4D0 + 0x8) */
static void em_create(GM_CTX) {
    I2_FN(0x80912CD0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80912CECu, hle_fn_800B45F0);
    R(0) = R(3);
    R(4) = 0x80990000u;
    R(6) = 0x80430000u;
    R(3) = R(30) + 980;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(4) - 23384;
    R(4) = gm_u32(R(4) + R(0));
    R(5) = 0;
    R(6) = gm_u32(R(6) - 23476);
    BL(0x80912D14u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = 0x80430000u;
        R(4) = (uint32_t)-1;
        R(3) = gm_u32(R(3) - 24512);
        BL(0x80912D38u, hle_getSaveGame__10dSaveMng_cFSc);
        R(4) = 8;
        R(5) = 1;
        BL(0x80912D44u, hle_fn_800CE350);
        R(0) = R(3) & 0xFFu;
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(30) + 1032, R(0));
        }
        gm_set_u32(R(30) + 1000, R(31));
        R(3) = 0x43300000u;
        R(7) = 0x80940000u;
        R(6) = 0x80940000u;
        R(8) = gm_u32(R(31) + 0);
        R(5) = 0x80940000u;
        gm_set_u32(sp + 8, R(3));
        R(0) = R(31) + 4;
        R(4) = 0x809A0000u;
        { uint32_t ea_ = R(7) - 9256; ctx->f[3].u = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(8));
        R(3) = R(30) + 916;
        LFS(1, R(6) - 9264);
        R(4) = R(4) + 4488;
        { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
        LFS(0, R(5) - 9260);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
        gm_set_u32(R(30) + 1024, R(8));
        gm_set_u32(R(30) + 1000, R(0));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
        STFS(R(30) + 1016, 0);
        STFS(R(30) + 236, 0);
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80912DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80912DE0: daEndingMain_c::execute (vtable 0x8098A4D0 + 0x20) */
static void em_execute(GM_CTX) {
    I2_FN(0x80912DE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80912E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80912E10u, hle_fn_2_1A58E0);
    R(0) = gm_u32(R(31) + 1036);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80912E24u, hle_fn_2_1A56D0);
    }
    R(3) = 1;
}

/* 0x80912E40: daEndingMain_c::draw (vtable 0x8098A4D0 + 0x2C) */
static void em_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80912E50: daEndingMain_c::doDelete (vtable 0x8098A4D0 + 0x14) */
static void em_doDelete(GM_CTX) {
    I2_FN(0x80912E50u);
    R(3) = R(3) + 980;
    BL(0x80912E64u, unload__12dDvdLoader_cFv_8008F310);
    R(3) = 1;
}

/* 0x80912E80: (by use) */
static void em_1a56d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1032);
    if (CMPS(R(0), 0) != 0 && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24752), R(3) = gm_u32(R(3) + 4), R(0) = gm_u32(R(3) + 28), R(0) = R(0) & 0x10u, CMPS(R(0), 0) != 0)) {
        R(3) = 8;
        R(4) = 3;
        R(5) = 2;
        R(6) = 1;
        hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e(ctx, base);
    }
}

/* 0x80912EB8: (by use) */
static void em_1a5708(GM_CTX) {
}

/* 0x80912EC0: (by use) */
static void em_1a5710(GM_CTX) {
    I2_FN(0x80912EC0u);
    gptr sp = gm_frame_sp;
    R(6) = R(4);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1000);
    R(5) = gm_u32(R(5) + 0);
    R(0) = rotl32(R(5), 4) & 0xFu;
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = 0x80940000u;
        LFS(2, R(4) + 4);
        LFS(0, R(3) - 9248);
        R(6) = sp + 8;
        LFS(1, R(4) + 8);
        R(3) = 619;
        LFS(3, R(4) + 0);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        STFS(sp + 8, 3);
        R(4) = R(31);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        BL(0x80912F28u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    } else {
        R(4) = R(31);
        R(3) = 521;
        R(7) = 0;
        R(8) = 0;
        BL(0x80912F40u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1028);
            gm_set_u32(R(3) + 2052, R(0));
        }
    }
}

/* 0x80912F70: (by use) */
static void em_1a57c0(GM_CTX) {
    I2_FN(0x80912F70u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80940000u;
    R(7) = R(7) - 9296;
    NV_R(29, R(3));
    R(6) = gm_u32(R(3) + 1000);
    R(4) = gm_u32(R(6) + 0);
    R(0) = (R(4) + 0x10000u);
    if (CMPU(R(0), 0xFFFFu) == 0) {
        R(0) = R(6) + 4;
        gm_set_u32(R(3) + 1000, R(0));
    } else {
        R(4) = 0x80430000u;
        R(5) = 0x43300000u;
        R(8) = gm_u32(R(4) - 25088);
        R(4) = R(6) + 4;
        LFS(0, R(3) + 1008);
        R(0) = R(4) + 4;
        LFS(1, R(8) + 60);
        NV_R(30, 0);
        LFS(2, R(8) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        LFS(3, R(7) + 52);
        LFS(4, R(8) + 56);
        gm_set_u32(sp + 24, R(5));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[2].d);
        { uint32_t ea_ = R(7) + 40; ctx->f[2].u = ld64(base, ea_); }
        LFS(0, R(7) + 56);
        LFS(31, R(7) + 32);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
        STFS(sp + 12, 1);
        R(5) = gm_u32(R(6) + 0);
        gm_set_u32(sp + 28, R(5));
        { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
        STFS(sp + 16, 0);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[0].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[4].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
        STFS(sp + 8, 0);
        gm_set_u32(R(3) + 1000, R(4));
        NV_R(31, gm_u32(R(6) + 4));
        gm_set_u32(R(3) + 1000, R(0));
        for (;;) {
            if (CMPS(R(30), R(31)) >= 0) {
                break;
            } else {
                GM_LOOP();
                R(3) = R(29);
                R(4) = sp + 8;
                BL(0x80913048u, hle_fn_2_1A5710);
                LFS(0, sp + 8);
                NV_R(30, (R(30) + 1));
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
                STFS(sp + 8, 0);
                R(3) = gm_u32(R(29) + 1000);
                R(0) = R(3) + 4;
                gm_set_u32(R(29) + 1000, R(0));
                continue;
            }
        }
    }
}

/* 0x80913090: (by use) */
static void em_1a58e0(GM_CTX) {
    I2_FN(0x80913090u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1040);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        BL(0x80913144u, fn_8006A220);
                        R(0) = R(3) & 0x10u;
                        if (CMPS(R(0), 0) != 0) {
                            BL(0x80913150u, hle_fn_800B5250);
                            R(0) = 5;
                            gm_set_u32(R(31) + 1040, R(0));
                        }
                    }
                } else {
                    BL(0x80913128u, fn_8006A220);
                    R(0) = R(3) & 0x8u;
                    if (CMPS(R(0), 0) != 0) {
                        BL(0x80913134u, hle_fn_800B5220);
                        R(0) = 4;
                        gm_set_u32(R(31) + 1040, R(0));
                    }
                }
            } else {
                BL(0x8091310Cu, fn_8006A220);
                R(0) = R(3) & 0x4u;
                if (CMPS(R(0), 0) != 0) {
                    BL(0x80913118u, hle_fn_800B51F0);
                    R(0) = 3;
                    gm_set_u32(R(31) + 1040, R(0));
                }
            }
        } else {
            BL(0x809130F0u, fn_8006A220);
            R(0) = R(3) & 0x2u;
            if (CMPS(R(0), 0) != 0) {
                BL(0x809130FCu, hle_fn_800B51C0);
                R(0) = 2;
                gm_set_u32(R(31) + 1040, R(0));
            }
        }
    } else {
        BL(0x809130D8u, fn_8006A220);
        R(0) = R(3) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 1040, R(0));
        }
    }
}

/* 0x80913170: (by use) */
static void em_1a59c0(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x80913170) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, R(4) - 9288);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(3) + 1020, R(0));
}

/* 0x809131A0: (by use) */
static void em_1a59f0(GM_CTX) {
}

/* 0x809131B0: (by use) */
static void em_1a5a00(GM_CTX) {
    I2_FN(0x809131B0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1020);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1020, R(0));
    }
    R(0) = gm_u32(R(3) + 1020);
    if (CMPS(R(0), 8) == 0) {
        BL(0x809131E8u, hle_fn_800B5150);
    }
    R(0) = gm_u32(R(31) + 1020);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(4) = 0x809A0000u;
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 4552;
        ctx->ctr = R(12);
        { ctx->lr = 0x80913210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80913230: (by use) */
static void em_1a5a80(GM_CTX) {
}

/* 0x80913240: (by use) */
static void em_1a5a90(GM_CTX) {
}

/* 0x80913250: (by use) */
static void em_1a5aa0(GM_CTX) {
    I2_FN(0x80913250u);
    R(4) = 0x80940000u;
    LFS(0, R(4) - 9264);
    NV_R(31, R(3));
    LFS(2, R(3) + 1008);
    LFS(1, R(3) + 236);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    STFS(R(3) + 1008, 1);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(R(3) + 1008, 0);
        BL(0x80913294u, hle_fn_2_1A57C0);
        R(3) = gm_u32(R(31) + 1028);
        R(0) = gm_u32(R(31) + 1024);
        R(3) = R(3) + 1;
        gm_set_u32(R(31) + 1028, R(3));
        if (CMPS(R(3), R(0)) >= 0) {
            R(12) = gm_u32(R(31) + 916);
            R(4) = 0x809A0000u;
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) + 4616;
            ctx->ctr = R(12);
            { ctx->lr = 0x809132C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809132E0: (by use) */
static void em_1a5b30(GM_CTX) {
}

/* 0x809132F0: (by use) */
static void em_1a5b40(GM_CTX) {
}

/* 0x80913300: (by use) */
static void em_1a5b50(GM_CTX) {
    R(0) = gm_u32(R(3) + 1040);
    if (CMPS(R(0), 5) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(4) = 0x809A0000u;
        R(4) = R(4) + 4680;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
}

/* 0x80913324: (by use) */
static void em_1a5b74(GM_CTX) {
}

/* 0x80913330: (by use) */
static void em_1a5b80(GM_CTX) {
    R(0) = 180;
    gm_set_u32(R(3) + 1020, R(0));
}

/* 0x80913340: (by use) */
static void em_1a5b90(GM_CTX) {
}

/* 0x80913350: (by use) */
static void em_1a5ba0(GM_CTX) {
    I2_FN(0x80913350u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1020);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1020, R(0));
    }
    R(0) = gm_u32(R(3) + 1020);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 8;
        R(4) = 3;
        R(5) = 2;
        R(6) = 1;
        BL(0x80913398u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        R(0) = 1;
        gm_set_u32(R(31) + 1036, R(0));
        R(4) = 0x809A0000u;
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(31) + 916);
        R(4) = R(4) + 4744;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x809133BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809133D0: (by use) */
static void em_1a5c20(GM_CTX) {
}

/* 0x809133E0: (by use) */
static void em_1a5c30(GM_CTX) {
}

/* 0x809133F0: (by use) */
static void em_1a5c40(GM_CTX) {
}

/* 0x80913400: daEndingMain_c::dtor (vtable 0x8098A4D0 + 0x48) */
static void em_dtor(GM_CTX) {
    I2_FN(0x80913400u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 980;
        BL(0x80913430u, hle___dt__Q24dDvd8loader_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8091343Cu, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091344Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80913470: (by use) */
static void em_1a5cc0(GM_CTX) {
    I2_FN(0x80913470u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80990000u);
    NV_R(28, 0x809A0000u);
    NV_R(29, (R(29) - 23696));
    R(3) = R(29) + 576;
    NV_R(27, gm_u32(R(29) + 576));
    R(6) = R(29) + 588;
    R(5) = R(29) + 600;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, (R(28) + 4472));
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 756;
    R(10) = gm_u32(R(29) + 588);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 600);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x809134F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80990000u);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, (R(30) - 22752));
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80910000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 14448;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091355Cu, __register_global_object_8076D820);
    R(3) = R(29) + 612;
    R(6) = R(29) + 624;
    R(5) = R(29) + 636;
    NV_R(27, gm_u32(R(29) + 612));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 796;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 624);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 636);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x809135BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 14448;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80913618u, __register_global_object_8076D820);
    R(3) = R(29) + 648;
    R(6) = R(29) + 660;
    R(5) = R(29) + 672;
    NV_R(27, gm_u32(R(29) + 648));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 832;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 660);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 672);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80913678u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 14448;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809136D4u, __register_global_object_8076D820);
    R(3) = R(29) + 684;
    R(6) = R(29) + 696;
    R(5) = R(29) + 708;
    NV_R(27, gm_u32(R(29) + 684));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 872;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 696);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 708);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80913734u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 14448;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80913790u, __register_global_object_8076D820);
    R(3) = R(29) + 720;
    R(6) = R(29) + 732;
    R(5) = R(29) + 744;
    NV_R(27, gm_u32(R(29) + 720));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 912;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 732);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 744);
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
    BL(0x809137F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 14448;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 256;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091384Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x809139F0: daZoomPipe_c build (profile ZOOM_PIPE, 578): new daZoomPipe_c */
static void zp_build(GM_CTX) {
    I2_FN(0x809139F0u);
    R(3) = 1504;
    BL(0x80913A08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80913A18u, hle___ct__13dStageActor_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 916;
        R(4) = R(4) + 31344;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80913A2Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = R(4) - 25392;
        R(5) = R(5) - 25312;
        R(6) = 64;
        R(7) = 2;
        BL(0x80913A54u, __construct_array_802DC9A0);
        R(4) = 0x80830000u;
        R(5) = 0x80160000u;
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = R(4) + 27680;
        R(5) = R(5) + 27248;
        R(7) = 2;
        BL(0x80913A74u, __construct_array_802DC9A0);
        R(4) = 0x80860000u;
        R(5) = 0x80160000u;
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = R(4) + 1696;
        R(5) = R(5) + 30368;
        R(7) = 2;
        BL(0x80913A94u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x80913A9Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = 0x80990000u;
        R(3) = R(3) - 22684;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80913AC0: daZoomPipe_c::create (vtable 0x8098A764 + 0x8) */
static void zp_create(GM_CTX) {
    I2_FN(0x80913AC0u);
    R(4) = 2;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9232));
    NV_R(30, R(3));
    BL(0x80913AE8u, fn_80063F80);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80913B30: daZoomPipe_c::dtor (vtable 0x8098A764 + 0x48) */
static void zp_dtor(GM_CTX) {
    I2_FN(0x80913B30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)-1;
            R(3) = R(3) + 1252;
            BL(0x80913B68u, hle___dt__9dBg_ctr_cFv);
            R(4) = 0x80160000u;
            R(3) = R(30) + 1164;
            R(4) = R(4) + 30368;
            R(5) = 44;
            R(6) = 2;
            BL(0x80913B80u, __destroy_arr_802DCA98);
            R(4) = 0x80160000u;
            R(3) = R(30) + 1076;
            R(4) = R(4) + 27248;
            R(5) = 44;
            R(6) = 2;
            BL(0x80913B98u, __destroy_arr_802DCA98);
            R(4) = 0x80170000u;
            R(3) = R(30) + 948;
            R(4) = R(4) - 25312;
            R(5) = 64;
            R(6) = 2;
            BL(0x80913BB0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = (uint32_t)-1;
            BL(0x80913BBCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80913BC8u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80913BD8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80913C00: daZoomPipeDown_c build (profile ZOOM_PIPE_DOWN, 579): new daZoomPipeDown_c */
static void zd_build(GM_CTX) {
    I2_FN(0x80913C00u);
    R(3) = 1504;
    BL(0x80913C18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80913C28u, hle___ct__13dStageActor_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 916;
        R(4) = R(4) + 31344;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80913C3Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = R(4) - 25392;
        R(5) = R(5) - 25312;
        R(6) = 64;
        R(7) = 2;
        BL(0x80913C64u, __construct_array_802DC9A0);
        R(4) = 0x80830000u;
        R(5) = 0x80160000u;
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = R(4) + 27680;
        R(5) = R(5) + 27248;
        R(7) = 2;
        BL(0x80913C84u, __construct_array_802DC9A0);
        R(4) = 0x80860000u;
        R(5) = 0x80160000u;
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = R(4) + 1696;
        R(5) = R(5) + 30368;
        R(7) = 2;
        BL(0x80913CA4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x80913CACu, hle___ct__9dBg_ctr_cFv);
        R(3) = 0x80990000u;
        R(3) = R(3) - 22460;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80913CD0: daZoomPipeDown_c::create (vtable 0x8098A844 + 0x8) */
static void zd_create(GM_CTX) {
    I2_FN(0x80913CD0u);
    R(4) = 3;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9216));
    NV_R(30, R(3));
    BL(0x80913CF8u, fn_80063F80);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80913D40: daZoomPipeDown_c::dtor (vtable 0x8098A844 + 0x48) */
static void zd_dtor(GM_CTX) {
    I2_FN(0x80913D40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)-1;
            R(3) = R(3) + 1252;
            BL(0x80913D78u, hle___dt__9dBg_ctr_cFv);
            R(4) = 0x80160000u;
            R(3) = R(30) + 1164;
            R(4) = R(4) + 30368;
            R(5) = 44;
            R(6) = 2;
            BL(0x80913D90u, __destroy_arr_802DCA98);
            R(4) = 0x80160000u;
            R(3) = R(30) + 1076;
            R(4) = R(4) + 27248;
            R(5) = 44;
            R(6) = 2;
            BL(0x80913DA8u, __destroy_arr_802DCA98);
            R(4) = 0x80170000u;
            R(3) = R(30) + 948;
            R(4) = R(4) - 25312;
            R(5) = 64;
            R(6) = 2;
            BL(0x80913DC0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = (uint32_t)-1;
            BL(0x80913DCCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80913DD8u, hle___dt__13dStageActor_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80913DE8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80913E10: (by use) */
static void zd_1a6660(GM_CTX) {
    R(4) = 0x80990000u;
    R(4) = R(4) - 22240;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x80913E20: (by use) */
static void zd_1a6670(GM_CTX) {
    I2_FN(0x80913E20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80913E48u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* 0x80913E60: dCamera_c build (profile CAMERA, 18): new dCamera_c */
static void ca_build(GM_CTX) {
    I2_FN(0x80913E60u);
    R(3) = 900;
    BL(0x80913E74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80913E80u, hle_fn_2_1A66E0);
    }
}

/* 0x80913E90: dCamera_c::dCamera_c() */
static void ca_ctor(GM_CTX) {
    I2_FN(0x80913E90u);
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 9200));
    NV_R(29, R(3));
    BL(0x80913EB8u, __ct__7dBase_cFv_8006C420);
    R(4) = 0x80990000u;
    R(3) = R(29) + 112;
    R(4) = R(4) - 22224;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x80913ECCu, hle___ct__Q23EGG6ScreenFv);
    LFS(2, R(30) + 0);
    NV_R(31, 0x80350000u);
    LFS(1, R(30) + 4);
    NV_R(31, (R(31) + 120));
    LFS(0, R(30) + 8);
    R(3) = R(29) + 384;
    gm_set_u32(R(29) + 248, R(31));
    STFS(R(29) + 348, 2);
    STFS(R(29) + 352, 1);
    STFS(R(29) + 356, 2);
    STFS(R(29) + 360, 2);
    STFS(R(29) + 364, 2);
    STFS(R(29) + 368, 2);
    STFS(R(29) + 372, 2);
    STFS(R(29) + 376, 0);
    STFS(R(29) + 380, 2);
    BL(0x80913F10u, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(30) + 0);
    R(3) = R(29) + 616;
    LFS(1, R(30) + 4);
    LFS(0, R(30) + 8);
    gm_set_u32(R(29) + 480, R(31));
    STFS(R(29) + 580, 2);
    STFS(R(29) + 584, 1);
    STFS(R(29) + 588, 2);
    STFS(R(29) + 592, 2);
    STFS(R(29) + 596, 2);
    STFS(R(29) + 600, 2);
    STFS(R(29) + 604, 2);
    STFS(R(29) + 608, 0);
    STFS(R(29) + 612, 2);
    BL(0x80913F4Cu, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(3, R(30) + 0);
    R(3) = R(29);
    LFS(1, R(30) + 8);
    LFS(0, R(30) + 12);
    LFS(2, R(30) + 4);
    gm_set_u32(R(29) + 712, R(31));
    STFS(R(29) + 812, 3);
    STFS(R(29) + 816, 2);
    STFS(R(29) + 820, 3);
    STFS(R(29) + 824, 3);
    STFS(R(29) + 828, 3);
    STFS(R(29) + 832, 3);
    STFS(R(29) + 836, 3);
    STFS(R(29) + 840, 1);
    STFS(R(29) + 844, 3);
    STFS(R(29) + 852, 3);
    STFS(R(29) + 856, 3);
    STFS(R(29) + 860, 1);
    STFS(R(29) + 876, 3);
    STFS(R(29) + 880, 1);
    STFS(R(29) + 884, 3);
    STFS(R(29) + 456, 1);
    STFS(R(29) + 460, 0);
    STFS(R(29) + 688, 1);
    STFS(R(29) + 692, 0);
}

/* 0x80913FD0: dCamera_c::create (vtable 0x8098A930 + 0x8) */
static void ca_create(GM_CTX) {
    I2_FN(0x80913FD0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(5) = 0x80350000u;
    R(8) = 0x80940000u;
    R(8) = R(8) - 9200;
    R(0) = 0;
    R(4) = 0x80430000u;
    R(5) = R(5) + 1248;
    { uint32_t ea_ = R(8) + 24; ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(3) + 112, R(0));
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 116);
    R(4) = gm_u32(R(4) - 20728);
    gm_set_u32(sp + 8, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(9) = (uint32_t)((int32_t)R(4) * 12);
    R(4) = gm_u16(R(3) + 164);
    gm_set_u32(sp + 16, R(6));
    LFS(1, R(8) + 8);
    R(0) = R(4) | 0x1u;
    R(7) = R(5) + R(9);
    R(5) = gm_u16(R(5) + R(9));
    R(7) = gm_u16(R(7) + 2);
    gm_set_u32(sp + 12, R(7));
    gm_set_u32(sp + 20, R(5));
    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[3].d);
    LFS(0, R(8) + 12);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
    gm_set_u16(R(3) + 164, R(0));
    STFS(R(3) + 124, 4);
    STFS(R(3) + 120, 2);
    STFS(R(3) + 136, 1);
    STFS(R(3) + 140, 0);
    if (!(CR_BIT(ctx, 2))) {
        R(4) = R(0) | 0x1u;
        R(0) = 1;
        gm_set_u16(R(3) + 164, R(4));
        gm_set_u32(R(3) + 116, R(0));
    }
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 848, R(0));
    R(3) = R(31);
    LFS(1, R(8) + 16);
    BL(0x80914090u, hle_fn_2_1A6A00);
    R(3) = gm_u32(R(31) + 848);
    R(4) = R(31);
    BL(0x8091409Cu, hle_fn_80101940);
    R(3) = R(31);
    BL(0x809140A4u, hle_fn_2_1A6AC0);
    R(3) = R(31);
    BL(0x809140ACu, hle_fn_2_1A6D70);
    R(3) = 1;
}

/* 0x809140D0: dCamera_c::doDelete (vtable 0x8098A930 + 0x14) */
static void ca_doDelete(GM_CTX) {
    I2_FN(0x809140D0u);
    R(4) = 0;
    R(3) = gm_u32(R(3) + 848);
    BL(0x809140E8u, hle_fn_80101940);
    R(3) = 1;
}

/* 0x80914100: dCamera_c::execute (vtable 0x8098A930 + 0x20) */
static void ca_execute(GM_CTX) {
    I2_FN(0x80914100u);
    R(4) = 0x80940000u;
    LFS(1, R(4) - 9184);
    NV_R(31, R(3));
    BL(0x80914120u, hle_fn_2_1A6A00);
    R(3) = R(31);
    BL(0x80914128u, hle_fn_2_1A6AC0);
    R(3) = R(31);
    BL(0x80914130u, hle_fn_2_1A6D70);
    R(3) = 1;
}

/* 0x80914150: dCamera_c::draw (vtable 0x8098A930 + 0x2C) */
static void ca_draw(GM_CTX) {
    I2_FN(0x80914150u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 848);
    BL(0x8091416Cu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    BL(0x80914174u, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(0) = gm_u8(R(3) + 24);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80914184u, hle_VIGetNextField);
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x80914190u, SetViewportJitter__Q34nw4r3g3d6CameraFUi_80253E20);
    }
    R(3) = R(31);
    BL(0x80914198u, hle_fn_2_1A6D70);
    R(3) = 1;
}

/* 0x809141B0: (by use) */
static void ca_1a6a00(GM_CTX) {
    GM_FN(0x809141B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = gm_u32(R(4) - 25088);
    R(4) = 0x80940000u;
    R(7) = gm_u32(R(5) - 24568);
    R(5) = 0x80940000u;
    LFS(0, R(6) + 68);
    LFS(2, R(6) + 60);
    LFS(4, R(5) - 9200);
    ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(3, R(4) - 9168);
    LFS(2, R(7) + 44);
    ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[4].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    LFS(8, R(6) + 64);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[5].d);
    LFS(7, R(6) + 56);
    LFS(5, R(7) + 40);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[8].d);
    STFS(sp + 16, 4);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[7].d + ctx->f[5].d);
    STFS(R(3) + 872, 4);
    STFS(R(3) + 868, 1);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    STFS(R(3) + 856, 1);
    STFS(R(3) + 864, 2);
    STFS(R(3) + 852, 2);
    STFS(R(3) + 860, 6);
    LFS(0, R(6) + 64);
    LFS(4, R(6) + 56);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    STFS(sp + 12, 1);
    STFS(sp + 8, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d + ctx->f[0].d);
    STFS(R(3) + 888, 0);
    LFS(0, R(6) + 68);
    LFS(1, R(6) + 60);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    STFS(R(3) + 896, 6);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 892, 0);
}

/* 0x80914270: (by use) */
static void ca_1a6ac0(GM_CTX) {
    I2_FN(0x80914270u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 9200));
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(4) - 25088));
    LFS(8, R(3) + 852);
    LFS(7, R(3) + 856);
    LFS(6, R(3) + 860);
    LFS(5, R(3) + 864);
    LFS(4, R(3) + 868);
    LFS(3, R(3) + 872);
    LFS(2, R(3) + 876);
    LFS(1, R(3) + 880);
    LFS(0, R(3) + 884);
    STFS(R(3) + 348, 8);
    STFS(R(3) + 352, 7);
    STFS(R(3) + 356, 6);
    STFS(R(3) + 360, 5);
    STFS(R(3) + 364, 4);
    STFS(R(3) + 368, 3);
    STFS(R(3) + 372, 2);
    STFS(R(3) + 376, 1);
    STFS(R(3) + 380, 0);
    { uint32_t ea_ = R(3) + 248; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80914314u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 64);
    R(3) = R(29) + 112;
    LFS(2, R(30) + 68);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(1, R(31) + 32);
    LFS(5, R(31) + 8);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d * ctx->f[2].d);
    LFS(6, R(31) + 12);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[30].u = ctx->f[31].u ^ 0x8000000000000000ull;
    ctx->f[28].u = ctx->f[29].u ^ 0x8000000000000000ull;
    ctx->f[1].u = ctx->f[31].u;
    ctx->f[2].u = ctx->f[30].u;
    ctx->f[3].u = ctx->f[29].u;
    ctx->f[4].u = ctx->f[28].u;
    BL(0x80914354u, hle_ResetOrthographic__Q23EGG7FrustumFffffff);
    BL(0x80914358u, hle_GetSomeSizeRelatedBULLSHIT__Fv);
    ctx->f[1].u = ctx->f[31].u;
    gm_set_u32(sp + 12, R(4));
    ctx->f[2].u = ctx->f[30].u;
    ctx->f[3].u = ctx->f[29].u;
    gm_set_u32(sp + 8, R(3));
    ctx->f[4].u = ctx->f[28].u;
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 24;
    gm_set_u32(sp + 20, R(4));
    BL(0x80914380u, hle_CalculateSomethingAboutRatio__Fffff);
    BL(0x80914384u, hle_CalculateSomethingElseAboutRatio__Fv);
    R(0) = gm_u16(R(29) + 164);
    R(3) = R(29) + 480;
    LFS(0, sp + 16);
    LFS(5, sp + 20);
    R(0) = R(0) | 0x1u;
    STFS(R(29) + 180, 1);
    LFS(4, R(31) + 0);
    STFS(R(29) + 120, 0);
    LFS(0, R(31) + 36);
    gm_set_u16(R(29) + 164, R(0));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[0].d);
    LFS(2, R(29) + 876);
    STFS(R(29) + 124, 5);
    LFS(1, R(29) + 880);
    LFS(0, sp + 24);
    STFS(R(29) + 152, 0);
    LFS(0, R(29) + 884);
    LFS(5, sp + 28);
    STFS(R(29) + 156, 5);
    LFS(5, sp + 32);
    STFS(R(29) + 160, 5);
    STFS(R(29) + 580, 4);
    STFS(R(29) + 584, 4);
    STFS(R(29) + 588, 4);
    STFS(R(29) + 592, 4);
    STFS(R(29) + 596, 4);
    STFS(R(29) + 600, 3);
    STFS(R(29) + 604, 2);
    STFS(R(29) + 608, 1);
    STFS(R(29) + 612, 0);
    R(12) = gm_u32(R(29) + 480);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091440Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    LFS(2, R(31) + 0);
    LFS(1, R(3) - 24336);
    R(3) = R(29) + 384;
    ctx->f[3].u = ctx->f[2].u;
    ctx->f[4].u = ctx->f[1].u;
    BL(0x80914428u, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(5) = 0x809A0000u;
    R(0) = gm_u8(R(5) + 4808);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x809A0000u;
        LFS(2, R(31) + 40);
        R(3) = R(4) + 4812;
        LFS(1, R(31) + 44);
        LFS(0, R(31) + 0);
        R(0) = 1;
        STFS(R(4) + 4812, 2);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(5) + 4808, R(0));
    }
    R(3) = 0x809A0000u;
    LFS(2, R(29) + 876);
    R(4) = R(3) + 4812;
    LFS(6, R(3) + 4812);
    LFS(4, R(4) + 8);
    R(3) = R(29) + 712;
    LFS(0, R(31) + 36);
    LFS(5, R(4) + 4);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[0].d);
    LFS(1, R(29) + 880);
    LFS(0, R(29) + 884);
    STFS(R(29) + 812, 6);
    STFS(R(29) + 816, 5);
    STFS(R(29) + 820, 4);
    STFS(R(29) + 824, 6);
    STFS(R(29) + 828, 5);
    STFS(R(29) + 832, 3);
    STFS(R(29) + 836, 2);
    STFS(R(29) + 840, 1);
    STFS(R(29) + 844, 0);
    R(12) = gm_u32(R(29) + 712);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x809144C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    LFS(2, R(31) + 0);
    LFS(1, R(3) - 24336);
    R(3) = R(29) + 616;
    ctx->f[3].u = ctx->f[2].u;
    ctx->f[4].u = ctx->f[1].u;
    BL(0x809144DCu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
}

/* 0x80914520: (by use) */
static void ca_1a6d70(GM_CTX) {
    I2_FN(0x80914520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 848);
    BL(0x8091453Cu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(31) + 248;
    R(4) = sp + 16;
    BL(0x8091454Cu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    R(0) = gm_u32(sp + 16);
    R(3) = R(31) + 112;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(12) = gm_u32(R(31) + 168);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091456Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    BL(0x80914574u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + 384;
    R(4) = sp + 12;
    R(12) = gm_u32(R(31) + 384);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80914590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 480;
    R(4) = sp + 12;
    BL(0x8091459Cu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    R(3) = 2;
    BL(0x809145A4u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(31) + 616;
    R(4) = sp + 12;
    R(12) = gm_u32(R(31) + 616);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x809145C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 712;
    R(4) = sp + 12;
    BL(0x809145CCu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x809145E0: dCamera_c::dtor (vtable 0x8098A930 + 0x48) */
static void ca_dtor(GM_CTX) {
    I2_FN(0x809145E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x8091460Cu, __dt__7dBase_cFv_8006C490), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x8091461Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80914640: (by use) */
static void ca_1a6e90(GM_CTX) {
    I2_FN(0x80914640u);
    NV_R(31, 0x809A0000u);
    R(3) = R(31) + 4804;
    BL(0x8091465Cu, hle_fn_2_1A6660);
    R(4) = 0x80910000u;
    R(5) = 0x809A0000u;
    R(3) = R(31) + 4804;
    R(4) = R(4) + 15904;
    R(5) = R(5) + 4792;
    BL(0x80914674u, __register_global_object_8076D820);
}

/* 0x80914690: daWmCsSeqMng_c build (profile WM_CS_SEQ_MNG, 621): new daWmCsSeqMng_c */
static void cq_build(GM_CTX) {
    I2_FN(0x80914690u);
    R(3) = 468;
    BL(0x809146A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809146B0u, hle_fn_2_1A6F10);
    }
}

/* 0x809146C0: daWmCsSeqMng_c::daWmCsSeqMng_c() */
static void cq_ctor(GM_CTX) {
    I2_FN(0x809146C0u);
    NV_R(31, R(3));
    BL(0x809146D8u, hle_fn_800F2710);
    R(4) = 0x80990000u;
    R(3) = R(31) + 312;
    R(4) = R(4) - 22032;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x809146ECu, __ct__16dHeapAllocator_cFv_80069020);
    R(4) = 0x80430000u;
    R(3) = R(31);
    gm_set_u32(R(4) - 24148, R(31));
}

/* 0x80914710: daWmCsSeqMng_c::dtor (vtable 0x8098A9F0 + 0x48) */
static void cq_dtor(GM_CTX) {
    I2_FN(0x80914710u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(R(4) - 24148, R(0));
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 312;
        BL(0x8091474Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80914758u, hle_fn_800F2770);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80914768u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80914790: daWmCsSeqMng_c::create (vtable 0x8098A9F0 + 0x8) */
static void cq_create(GM_CTX) {
    I2_FN(0x80914790u);
    R(6) = 0x80990000u;
    R(4) = 0x80430000u;
    R(6) = R(6) - 22072;
    R(7) = 32;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 312;
    R(5) = gm_u32(R(4) - 20976);
    R(4) = 4096;
    BL(0x809147C8u, hle_fn_8016A960);
    R(3) = R(31);
    BL(0x809147D0u, hle_fn_2_1A70A0);
    R(3) = R(31) + 312;
    BL(0x809147D8u, hle_fn_8016A9B0);
    R(3) = R(31);
    BL(0x809147E0u, hle_fn_2_1A7100);
    R(3) = R(31);
    BL(0x809147E8u, hle_fn_2_1A7430);
    R(3) = 1;
}

/* 0x80914800: daWmCsSeqMng_c::doDelete (vtable 0x8098A9F0 + 0x14) */
static void cq_doDelete(GM_CTX) {
    I2_FN(0x80914800u);
    NV_R(31, R(3));
    BL(0x80914818u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 332);
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = R(31) + 312;
        BL(0x8091482Cu, hle_fn_8016A880);
    }
    R(3) = 1;
}

/* 0x80914850: (by use) */
static void cq_1a70a0(GM_CTX) {
    R(3) = 1;
}

/* 0x80914860: daWmCsSeqMng_c::execute (vtable 0x8098A9F0 + 0x20) */
static void cq_execute(GM_CTX) {
    I2_FN(0x80914860u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 9068;
    R(0) = gm_u32(R(3) + 340);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80914884u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 1;
}

/* 0x809148A0: daWmCsSeqMng_c::draw (vtable 0x8098A9F0 + 0x2C) */
static void cq_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x809148B0: (by use) */
static void cq_1a7100(GM_CTX) {
    I2_FN(0x809148B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = 664;
    R(4) = R(30);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809148E0u, hle_fn_800F2A00);
    gm_set_u32(R(30) + 460, R(3));
    NV_R(26, (R(30) + 360));
    NV_R(27, 0);
    for (;;) {
        R(3) = R(26);
        BL(0x809148F4u, hle_fn_80101670);
        NV_R(27, (R(27) + 1));
        NV_R(26, (R(26) + 16));
        if (CMPS(R(27), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = 0x80430000u;
    R(5) = 0;
    R(3) = gm_u32(R(4) - 24708);
    R(0) = (uint32_t)-1;
    NV_R(28, 0x80430000u);
    gm_set_u8(R(3) + 916, R(5));
    gm_set_u32(R(30) + 352, R(5));
    gm_set_u32(R(30) + 424, R(0));
    gm_set_u32(R(30) + 428, R(5));
    gm_set_u32(R(30) + 432, R(5));
    NV_R(27, gm_u32(R(4) - 24708));
    R(3) = gm_u8(R(28) - 23987);
    BL(0x80914938u, hle_fn_800FB2D0);
    R(0) = gm_u32(R(27) + 84);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, gm_u8(R(4) - 28603));
    NV_R(25, R(0) & 0xFFu);
    R(5) = R(5) - 23992;
    NV_R(31, 38);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) - 23987);
        NV_R(25, 0);
        if (CMPS(R(0), 0) == 0 || ((BL(0x80914970u, hle_fn_800FC370), CMPS(R(3), 0) == 0) && (NV_R(26, gm_u8(R(28) - 23987)), BL(0x80914980u, hle_fn_800FBF30), CMPS(R(3), R(26)) < 0))) {
            R(5) = 0x80940000u;
            R(3) = 0x80940000u;
            LFS(0, R(3) - 8980);
            R(4) = R(30);
            LFS(1, R(5) - 8984);
            R(6) = sp + 8;
            STFS(sp + 8, 1);
            R(3) = 644;
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            BL(0x809149BCu, hle_fn_800F2A00);
            NV_R(25, R(3));
        }
        if (CMPS(R(25), 0) == 0) {
            R(0) = gm_u32(R(27) + 880);
            if (CMPS(R(0), 0) >= 0 && CMPS(R(0), 1) <= 0) {
                NV_R(31, 45);
            } else {
                if (CMPS(R(0), 3) == 0) {
                    NV_R(31, 46);
                }
            }
        } else {
            R(0) = gm_u32(R(27) + 880);
            if (CMPS(R(0), 0) >= 0 && CMPS(R(0), 1) <= 0) {
                NV_R(31, 21);
            } else {
                if (CMPS(R(0), 2) != 0) {
                    if (CMPS(R(0), 3) == 0) {
                        NV_R(31, 24);
                    }
                } else {
                    NV_R(31, 23);
                }
            }
            R(3) = 0x80430000u;
            R(0) = gm_u8(R(3) - 23987);
            if (CMPS(R(0), 0) == 0) {
                NV_R(31, 52);
            }
        }
    } else {
        R(0) = gm_u32(R(27) + 880);
        if (CMPS(R(0), 3) == 0) {
            NV_R(31, 25);
        } else {
            if (CMPS(R(0), 1) == 0) {
                NV_R(31, 22);
            } else {
                R(0) = gm_u8(R(5) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(31, 38);
                } else {
                    if (CMPU(R(26), 0xFFu) == 0) {
                        NV_R(31, 38);
                    } else {
                        R(0) = gm_u8(R(28) - 23987);
                        if (CMPU(R(26), R(0)) != 0) {
                            NV_R(31, 38);
                        } else {
                            R(3) = R(25);
                            BL(0x80914AB0u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 11);
                            NV_R(28, R(3));
                            if (!(CR_BIT(ctx, 2))) {
                                R(5) = gm_u32(R(27) + 68);
                                R(3) = R(26);
                                R(4) = R(25);
                                BL(0x80914ACCu, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
                                cr_cmp_s(ctx, 0, (int32_t)R(28), 5);
                                NV_R(29, R(3));
                                NV_R(31, 38);
                                if (!(CR_BIT(ctx, 2))) {
                                    if (CMPS(R(28), 7) != 0) {
                                        R(3) = R(26);
                                        R(4) = R(25);
                                        BL(0x80914B2Cu, hle_IsCourseUraOtasukeClearSimple__6dWmLibFii);
                                        if (CMPS(R(3), 0) != 0 && (R(5) = gm_u32(R(27) + 68), R(3) = R(26), R(4) = R(25), BL(0x80914B44u, hle_IsCourseFirstUraClear__6dWmLibFiii), CMPS(R(3), 0) != 0)) {
                                            NV_R(31, 0);
                                        } else {
                                            R(0) = R(29) - 2;
                                            if (CMPU(R(0), 0x2u) > 0) {
                                                if (CMPS(R(29), 1) != 0 && CMPS(R(29), 6) != 0) {
                                                    if (CMPS(R(29), 5) != 0 && CMPS(R(29), 7) != 0) {
                                                        if (CMPS(R(29), 0) == 0) {
                                                            NV_R(31, 38);
                                                        }
                                                    } else {
                                                        NV_R(31, 0);
                                                    }
                                                } else {
                                                    NV_R(31, 1);
                                                }
                                            } else {
                                                NV_R(31, 0);
                                            }
                                        }
                                    }
                                } else {
                                    R(0) = R(3) - 2;
                                    if (CMPU(R(0), 0x3u) > 0) {
                                        if (CMPS(R(3), 1) != 0 && CMPS(R(3), 6) != 0) {
                                            if (CMPS(R(3), 7) == 0) {
                                                NV_R(31, 2);
                                            }
                                        } else {
                                            NV_R(31, 3);
                                        }
                                    } else {
                                        NV_R(31, 2);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (CMPS(R(31), 53) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        R(6) = 0;
        R(7) = 128;
        BL(0x80914BC8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
    R(11) = sp + 64;
}

/* 0x80914BE0: (by use) */
static void cq_1a7430(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 340, R(0));
}

/* 0x80914BF0: (by use) a state (the member pointer at 0x8093DC94) */
static void cq_state0(GM_CTX) {
    I2_FN(0x80914BF0u);
    R(4) = 0;
    R(5) = (uint32_t)-1;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 360);
    if (CMPS(R(0), 0) >= 0 && (R(0) = gm_u32(R(3) + 364), CMPS(R(0), R(4)) > 0)) {
        R(4) = R(0);
        R(5) = 0;
    }
    R(0) = gm_u32(R(3) + 376);
    if (CMPS(R(0), 0) >= 0 && (R(0) = gm_u32(R(3) + 380), CMPS(R(0), R(4)) > 0)) {
        R(4) = R(0);
        R(5) = 1;
    }
    R(0) = gm_u32(R(3) + 392);
    if (CMPS(R(0), 0) >= 0 && (R(0) = gm_u32(R(3) + 396), CMPS(R(0), R(4)) > 0)) {
        R(4) = R(0);
        R(5) = 2;
    }
    R(0) = gm_u32(R(3) + 408);
    if (CMPS(R(0), 0) >= 0 && (R(0) = gm_u32(R(3) + 412), CMPS(R(0), R(4)) > 0)) {
        R(5) = 3;
    }
    if (CMPS(R(5), 0) >= 0) {
        R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
        R(4) = R(3) + R(0);
        R(0) = gm_u32(R(4) + 360);
        R(5) = R(4) + 360;
        gm_set_u32(R(3) + 424, R(0));
        R(0) = gm_u32(R(4) + 368);
        gm_set_u32(R(3) + 428, R(0));
        R(0) = gm_u32(R(4) + 372);
        gm_set_u32(R(3) + 432, R(0));
        R(3) = R(5);
        BL(0x80914CC0u, hle_fn_80101670);
        R(3) = R(30);
        BL(0x80914CC8u, hle_fn_2_1A7740);
    } else {
        R(0) = 0;
        R(4) = (uint32_t)-1;
        gm_set_u32(R(3) + 424, R(4));
        R(4) = 0x80430000u;
        gm_set_u32(R(3) + 428, R(0));
        gm_set_u32(R(3) + 432, R(0));
        NV_R(31, gm_u32(R(4) - 24160));
        BL(0x80914CECu, hle_checkWalkPlayers__12daWmPlayer_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x80914CFCu, hle_fn_2_1A77A0);
        } else {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(5) = gm_u32(R(3) - 23452);
            R(3) = 0;
            R(0) = gm_u32(R(4) - 24752);
            R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 28);
            R(4) = R(4) & 0x2u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 601);
                R(3) = 1;
                R(4) = R(4) | 0x1u;
                gm_set_u8(R(31) + 601, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 28);
            R(4) = R(4) & 0x1u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 601);
                R(3) = 1;
                R(4) = R(4) | 0x2u;
                gm_set_u8(R(31) + 601, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 28);
            R(4) = R(4) & 0x8u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 601);
                R(3) = 1;
                R(4) = R(4) | 0x4u;
                gm_set_u8(R(31) + 601, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 28);
            R(4) = R(4) & 0x4u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 601);
                R(3) = 1;
                R(4) = R(4) | 0x8u;
                gm_set_u8(R(31) + 601, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 28);
            R(4) = R(4) & 0x100u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 601);
                R(3) = 1;
                R(4) = R(4) | 0x10u;
                gm_set_u8(R(31) + 601, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x2u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 600);
                R(3) = 1;
                R(4) = R(4) | 0x1u;
                gm_set_u8(R(31) + 600, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x1u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 600);
                R(3) = 1;
                R(4) = R(4) | 0x2u;
                gm_set_u8(R(31) + 600, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x8u;
            if (CMPS(R(4), 0) != 0) {
                R(4) = gm_u8(R(31) + 600);
                R(3) = 1;
                R(4) = R(4) | 0x4u;
                gm_set_u8(R(31) + 600, R(4));
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0x4u;
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(31) + 600);
                R(3) = 1;
                R(0) = R(0) | 0x8u;
                gm_set_u8(R(31) + 600, R(0));
            }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x80914ECCu, hle_fn_2_1A77A0);
            }
        }
    }
}

/* 0x80914EF0: (by use) */
static void cq_1a7740(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(3) + 357, R(4));
    gm_set_u32(R(3) + 340, R(0));
    hle_fn_2_1A7760(ctx, base);
}

/* 0x80914F10: (by use) a state (the member pointer at 0x8093DCA0) */
static void cq_state1(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(4) - 24160);
    if (CMPS(R(0), 0) != 0 && (R(4) = 0x80430000u, R(0) = gm_u32(R(4) - 24180), CMPS(R(0), 0) != 0) && (R(4) = 0x80430000u, R(0) = gm_u32(R(4) - 23932), CMPS(R(0), 0) != 0)) {
        hle_fn_2_1A7BD0(ctx, base);
    }
}

/* 0x80914F44: (by use) */
static void cq_1a7794(GM_CTX) {
}

/* 0x80914F50: (by use) */
static void cq_1a77a0(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 340, R(0));
}

/* 0x80914F60: (by use) a state (the member pointer at 0x8093DCAC) */
static void cq_state2(GM_CTX) {
    I2_FN(0x80914F60u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) - 23452);
    R(0) = gm_u32(R(5) - 24752);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(6) - 24160);
    R(4) = R(0) + R(4);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 20);
    R(4) = R(4) & 0x2u;
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u8(R(3) + 600);
        R(4) = R(4) | 0x1u;
        gm_set_u8(R(3) + 600, R(4));
    }
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 23452);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) + R(4);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 20);
    R(4) = R(4) & 0x1u;
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u8(R(3) + 600);
        R(4) = R(4) | 0x2u;
        gm_set_u8(R(3) + 600, R(4));
    }
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 23452);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) + R(4);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 20);
    R(4) = R(4) & 0x8u;
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u8(R(3) + 600);
        R(4) = R(4) | 0x4u;
        gm_set_u8(R(3) + 600, R(4));
    }
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 23452);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) + R(4);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 20);
    R(0) = R(0) & 0x4u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 600);
        R(0) = R(0) | 0x8u;
        gm_set_u8(R(3) + 600, R(0));
    }
    BL(0x80915040u, hle_checkWalkPlayers__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80915050u, hle_fn_2_1A7430);
    }
    NV_R(30, R(31));
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 360);
        if (CMPS(R(0), 0) >= 0) {
            R(3) = R(31);
            BL(0x8091506Cu, hle_fn_2_1A7430);
        }
        NV_R(29, (R(29) + 1));
        NV_R(30, (R(30) + 16));
        if (CMPS(R(29), 4) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x809150A0: (by use) */
static void cq_1a78f0(GM_CTX) {
    R(0) = 3;
    gm_set_u32(R(3) + 340, R(0));
    R(3) = gm_u32(R(3) + 460);
    hle_fn_2_18E560(ctx, base);
}

/* 0x809150B0: (by use) a state (the member pointer at 0x8093DCB8) */
static void cq_state3(GM_CTX) {
    I2_FN(0x809150B0u);
    R(4) = 0x809A0000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) + 9112);
    R(0) = gm_u8(R(4) + 1342);
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u8(R(4) + 1343), CMPS(R(0), 0) == 0)) {
        R(3) = gm_u32(R(3) + 460);
        BL(0x809150ECu, hle_fn_2_18E570);
        R(3) = R(31);
        BL(0x809150F4u, hle_fn_2_1A7430);
    }
}

/* 0x80915110: (by use) a state (the member pointer at 0x8093DCC4) */
static void cq_state4(GM_CTX) {
    hle_fn_2_1A78F0(ctx, base);
}

/* 0x80915120: (by use) a state (the member pointer at 0x8093DCD0) */
static void cq_state5(GM_CTX) {
    I2_FN(0x80915120u);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 444);
    R(5) = gm_u32(R(5) - 24752);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(6) = gm_u32(R(4) - 23932);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) == 0) {
                    R(0) = gm_u32(R(6) + 1524);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = 8;
                        gm_set_u32(R(6) + 1540, R(0));
                        R(0) = R(3) + 448;
                        R(4) = 0;
                        gm_set_u32(R(6) + 1524, R(0));
                        R(0) = 1;
                        gm_set_u32(R(6) + 1520, R(4));
                        gm_set_u8(R(6) + 1572, R(4));
                        gm_set_u32(R(6) + 1544, R(4));
                        gm_set_u32(R(3) + 444, R(0));
                    }
                }
            } else {
                R(0) = gm_u32(R(6) + 1524);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 444, R(0));
                }
            }
        } else {
            R(0) = gm_u32(R(6) + 1524);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 0;
                gm_set_u32(R(3) + 444, R(0));
                BL(0x80915260u, hle_fn_2_1A7430);
            }
        }
    } else {
        R(4) = 0x80430000u;
        R(0) = gm_u32(R(4) - 23452);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(4) + 28);
        R(0) = R(4) & 0x800u;
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 436);
            R(0) = gm_u32(R(3) + 440);
            if (CMPS(R(4), R(0)) == 0) {
                R(0) = 8;
                gm_set_u32(R(6) + 1540, R(0));
                R(0) = R(3) + 448;
                R(4) = 0;
                gm_set_u32(R(6) + 1524, R(0));
                R(0) = 1;
                gm_set_u32(R(6) + 1520, R(4));
                gm_set_u8(R(6) + 1572, R(4));
                gm_set_u32(R(6) + 1544, R(4));
                gm_set_u32(R(3) + 444, R(0));
            } else {
                gm_set_u32(R(3) + 440, R(4));
                BL(0x809151D0u, hle_fn_2_1A7B20);
                R(0) = 3;
                gm_set_u32(R(31) + 444, R(0));
            }
        } else {
            R(0) = gm_u32(R(3) + 440);
            if (CMPS(R(0), 0) == 0) {
                R(0) = R(4) & 0x2u;
                if (CMPS(R(0), 0) != 0 || (R(0) = R(4) & 0x4u, CMPS(R(0), 0) != 0)) {
                    R(4) = 2;
                    R(0) = 1;
                    gm_set_u32(R(3) + 444, R(4));
                    gm_set_u32(R(3) + 440, R(0));
                    R(3) = R(31);
                    BL(0x80915210u, hle_fn_2_1A7B20);
                }
            } else {
                if (CMPS(R(0), 1) == 0 && ((R(0) = R(4) & 0x1u, CMPS(R(0), 0) != 0) || (R(0) = R(4) & 0x8u, CMPS(R(0), 0) != 0))) {
                    R(4) = 2;
                    R(0) = 0;
                    gm_set_u32(R(3) + 444, R(4));
                    gm_set_u32(R(3) + 440, R(0));
                    R(3) = R(31);
                    BL(0x80915244u, hle_fn_2_1A7B20);
                }
            }
        }
    }
}

/* 0x809152D0: (by use) */
static void cq_1a7b20(GM_CTX) {
    I2_FN(0x809152D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80990000u;
    R(6) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = R(5) - 22040;
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(30, gm_u32(R(4) - 24180));
    R(4) = 8;
    NV_R(31, gm_u32(R(6) - 23932));
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80915314u, snprintf_802E16E8);
    R(0) = gm_u32(R(29) + 440);
    R(3) = R(30);
    R(6) = gm_u8(sp + 14);
    R(4) = sp + 8;
    R(0) = (uint32_t)(int8_t)R(0);
    R(5) = R(29) + 448;
    R(0) = R(6) + R(0);
    gm_set_u8(sp + 14, R(0));
    BL(0x80915338u, hle_fn_801006E0);
    R(0) = 4;
    gm_set_u32(R(31) + 1540, R(0));
    R(3) = R(29) + 448;
    gm_set_u32(R(31) + 1524, R(3));
    R(0) = 0;
    gm_set_u32(R(31) + 1520, R(0));
    gm_set_u8(R(31) + 1572, R(0));
    gm_set_u32(R(31) + 1544, R(0));
}

/* 0x80915380: (by use) */
static void cq_1a7bd0(GM_CTX) {
    I2_FN(0x80915380u);
    NV_R(31, R(3));
    BL(0x80915398u, hle_fn_2_1A7D40);
    R(0) = 6;
    gm_set_u32(R(31) + 340, R(0));
}

/* 0x809153C0: (by use) a state (the member pointer at 0x8093DCDC) */
static void cq_state6(GM_CTX) {
    I2_FN(0x809153C0u);
    NV_R(31, R(3));
    BL(0x809153D8u, hle_fn_2_1A7DF0);
    R(3) = R(31);
    BL(0x809153E0u, hle_fn_2_1A7D90);
}

/* 0x80915400: (by use) */
static void cq_1a7c50(GM_CTX) {
    I2_FN(0x80915400u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80915420u, hle_fn_800F6020);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2) && (R(3) = gm_u32(sp + 8), CMPS(R(3), 0) != 0)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 100);
            ctx->ctr = R(12);
            { ctx->lr = 0x80915448u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
        }
        if (CMPS(R(31), 0) == 0) {
            R(3) = 1;
            return;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x80915480: (by use) */
static void cq_1a7cd0(GM_CTX) {
    I2_FN(0x80915480u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x809154A0u, hle_fn_800F6020);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2) && (R(3) = gm_u32(sp + 8), CMPS(R(3), 0) != 0)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x809154C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        if (CMPS(R(31), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x809154F0: (by use) */
static void cq_1a7d40(GM_CTX) {
    I2_FN(0x809154F0u);
    R(0) = 0;
    NV_R(31, 1);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 344, R(0));
    gm_set_u32(R(3) + 348, R(0));
    gm_set_u8(R(3) + 356, R(31));
    BL(0x80915520u, hle_fn_2_1A7CD0);
    gm_set_u8(R(30) + 357, R(31));
}

/* 0x80915540: (by use) */
static void cq_1a7d90(GM_CTX) {
    I2_FN(0x80915540u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 344);
    R(0) = gm_u32(R(3) + 348);
    if (CMPS(R(4), R(0)) != 0) {
        BL(0x80915568u, hle_GetCutName__11dCsSeqMng_cFv);
        R(3) = R(31);
        BL(0x80915570u, hle_fn_2_1A7CD0);
        R(0) = gm_u32(R(31) + 344);
        R(3) = 1;
        gm_set_u8(R(31) + 356, R(3));
        gm_set_u32(R(31) + 348, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + 356, R(0));
    }
}

/* 0x809155A0: (by use) */
static void cq_1a7df0(GM_CTX) {
    I2_FN(0x809155A0u);
    NV_R(31, R(3));
    BL(0x809155B8u, hle_GetCutName__11dCsSeqMng_cFv);
    if (CMPS(R(3), 5) != 0) {
        if (CMPS(R(3), 39) != 0) {
            R(3) = R(31);
            BL(0x809155E0u, hle_fn_2_1A7C50);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(31) + 344);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 344, R(0));
            }
        }
    } else {
        R(3) = R(31);
        BL(0x809155D4u, hle_fn_2_1A7430);
    }
}

/* 0x80915610: dCsSeqMng_c: is a cutscene playing? (GetCutName() != -1; FUN_80915600__11dCsSeqMng_cFv) */
static void cq_isCutPlaying(GM_CTX) {
    I2_FN(0x80915610u);
    BL(0x80915620u, hle_GetCutName__11dCsSeqMng_cFv);
    { uint32_t a_ = R(3); R(4) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
    R(0) = R(3) + 1;
    R(0) = R(4) | R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80915640: (by use) */
static void cq_1a7e90(GM_CTX) {
    R(0) = gm_u32(R(3) + 360);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = 1;
    } else {
        R(0) = gm_u32(R(3) + 376);
        if (CMPS(R(0), 0) >= 0) {
            R(3) = 1;
        } else {
            R(3) = R(3) + 32;
            R(0) = gm_u32(R(3) + 360);
            if (CMPS(R(0), 0) >= 0) {
                R(3) = 1;
            } else {
                R(0) = gm_u32(R(3) + 376);
                if (CMPS(R(0), 0) >= 0) {
                    R(3) = 1;
                } else {
                    R(3) = 0;
                }
            }
        }
    }
}

/* 0x809156A0: (by use) */
static void cq_1a7ef0(GM_CTX) {
    I2_FN(0x809156A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80990000u;
    R(5) = R(5) - 9152;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 180);
    R(6) = R(6) - 22128;
    LFS(1, R(5) + 184);
    LFS(0, R(5) + 188);
    R(4) = 0x80910000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 22320;
    R(5) = R(5) + 4824;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80915704u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 4836, R(0));
}

/* 0x80915730: (by use) */
static void cq_1a7f80(GM_CTX) {
    R(3) = 0x80990000u;
    R(4) = 0x80770000u;
    R(3) = R(3) - 22128;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x80915750: (by use) */
static void cq_1a7fa0(GM_CTX) {
    R(4) = 0x80990000u;
    R(4) = R(4) - 21928;
    gm_set_u32(R(3) + 0, R(4));
}

/* 0x80915760: (by use) */
static void cq_1a7fb0(GM_CTX) {
    I2_FN(0x80915760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80915788u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

static void wc_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=wmactorsc) */

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
GM_HLE_INT (fn_2_18F3B0, 0, 0) { ib_build(GM_PASS); }
GM_HLE_INT (fn_2_18F3E0, A(0), OBJ_SIZE) { ib_ctor(GM_PASS); }
GM_HLE_INT (fn_2_18F490, A(0), OBJ_SIZE) { ib_dtor(GM_PASS); }
GM_HLE_INT (fn_2_18F550, A(0), OBJ_SIZE) { ib_create(GM_PASS); }
GM_HLE_INT (fn_2_18F620, A(0), OBJ_SIZE) { ib_execute(GM_PASS); }
GM_HLE_INT (fn_2_18F720, A(0), OBJ_SIZE) { ib_draw(GM_PASS); }
GM_HLE_INT (fn_2_18F750, A(0), OBJ_SIZE) { ib_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_18F760, A(0), OBJ_SIZE) { ib_18f760(GM_PASS); }
GM_HLE_INT (fn_2_18F9B0, A(0), OBJ_SIZE) { ib_18f9b0(GM_PASS); }
GM_HLE_INT (fn_2_18FA60, A(0), OBJ_SIZE) { ib_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_18FB60, A(0), OBJ_SIZE) { ib_18fb60(GM_PASS); }
GM_HLE_INT (fn_2_18FE10, A(0), OBJ_SIZE) { ib_18fe10(GM_PASS); }
GM_HLE_INT (fn_2_18FF90, A(0), OBJ_SIZE) { ib_18ff90(GM_PASS); }
GM_HLE_INT (fn_2_190040, A(0), OBJ_SIZE) { ib_190040(GM_PASS); }
GM_HLE_INT (fn_2_1900C0, A(0), OBJ_SIZE) { ib_1900c0(GM_PASS); }
GM_HLE_INT (fn_2_190160, A(0), OBJ_SIZE) { ib_190160(GM_PASS); }
GM_HLE_INT (fn_2_190270, 0, 0) { ib_sinit(GM_PASS); }
GM_HLE_INT (fn_2_190300, 0, 0) { ib_destroy(GM_PASS); }
GM_HLE_INT (fn_2_190320, 0, 0) { ju_build(GM_PASS); }
GM_HLE_INT (fn_2_190350, A(0), OBJ_SIZE) { ju_ctor(GM_PASS); }
GM_HLE_INT (fn_2_190410, A(0), OBJ_SIZE) { ju_dtor(GM_PASS); }
GM_HLE_INT (fn_2_190520, A(0), OBJ_SIZE) { ju_create(GM_PASS); }
GM_HLE_INT (fn_2_190630, A(0), OBJ_SIZE) { ju_draw(GM_PASS); }
GM_HLE_INT (fn_2_190690, A(0), OBJ_SIZE) { ju_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_190720, A(0), OBJ_SIZE) { ju_190720(GM_PASS); }
GM_HLE_INT (fn_2_1908E0, A(0), OBJ_SIZE) { ju_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_190AC0, A(0), OBJ_SIZE) { ju_190ac0(GM_PASS); }
GM_HLE_INT (fn_2_190B10, A(0), OBJ_SIZE) { ju_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_190B20, A(0), OBJ_SIZE) { ju_vf80(GM_PASS); }
GM_HLE_INT (fn_2_190B30, A(0), OBJ_SIZE) { ju_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_190B80, A(0), OBJ_SIZE) { ju_vf78(GM_PASS); }
GM_HLE_INT (fn_2_190B90, A(0), OBJ_SIZE) { ju_vf84(GM_PASS); }
GM_HLE_INT (fn_2_190BD0, A(0), OBJ_SIZE) { ju_vf88(GM_PASS); }
GM_HLE_INT (fn_2_190E30, A(0), OBJ_SIZE) { ju_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_190E90, A(0), OBJ_SIZE) { ju_vf90(GM_PASS); }
GM_HLE_INT (fn_2_190EA0, A(0), OBJ_SIZE) { ju_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_190ED0, A(0), OBJ_SIZE) { ju_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_190F30, A(0), OBJ_SIZE) { ju_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_190F40, A(0), OBJ_SIZE) { ju_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_190F50, A(0), OBJ_SIZE) { ju_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_190F60, A(0), OBJ_SIZE) { ju_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_190FD0, A(0), OBJ_SIZE) { ju_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_190FE0, A(0), OBJ_SIZE) { ju_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_190FF0, 0, 0) { ju_sinit(GM_PASS); }
GM_HLE_INT (fn_2_191080, 0, 0) { ju_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1910A0, 0, 0) { kc_build(GM_PASS); }
GM_HLE_INT (fn_2_1910D0, A(0), OBJ_SIZE) { kc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_191160, A(0), OBJ_SIZE) { kc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_191210, A(0), OBJ_SIZE) { kc_create(GM_PASS); }
GM_HLE_INT (fn_2_191280, A(0), OBJ_SIZE) { kc_execute(GM_PASS); }
GM_HLE_INT (fn_2_191370, A(0), OBJ_SIZE) { kc_draw(GM_PASS); }
GM_HLE_INT (fn_2_1913A0, A(0), OBJ_SIZE) { kc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1913B0, A(0), OBJ_SIZE) { kc_1913b0(GM_PASS); }
GM_HLE_INT (fn_2_1914F0, A(0), OBJ_SIZE) { kc_1914f0(GM_PASS); }
GM_HLE_INT (fn_2_1915A0, A(0), OBJ_SIZE) { kc_1915a0(GM_PASS); }
GM_HLE_INT (fn_2_191790, A(0), OBJ_SIZE) { kc_191790(GM_PASS); }
GM_HLE_INT (fn_2_1917A0, A(0), OBJ_SIZE) { kc_state0(GM_PASS); }
GM_HLE_INT (fn_2_1917B0, A(0), OBJ_SIZE) { kc_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_191B40, A(0), OBJ_SIZE) { kc_191b40(GM_PASS); }
GM_HLE_INT (fn_2_191BC0, A(0), OBJ_SIZE) { kc_191bc0(GM_PASS); }
GM_HLE_INT (fn_2_191C00, 0, 0) { kc_sinit(GM_PASS); }
GM_HLE_INT (fn_2_191CF0, 0, 0) { kc_destroy(GM_PASS); }
GM_HLE_INT (fn_2_191D10, 0, 0) { ku_build(GM_PASS); }
GM_HLE_INT (fn_2_191D40, A(0), OBJ_SIZE) { ku_ctor(GM_PASS); }
GM_HLE_INT (fn_2_191E00, A(0), OBJ_SIZE) { ku_dtor(GM_PASS); }
GM_HLE_INT (fn_2_191EA0, A(0), OBJ_SIZE) { ku_create(GM_PASS); }
GM_HLE_INT (fn_2_191F30, A(0), OBJ_SIZE) { ku_draw(GM_PASS); }
GM_HLE_INT (fn_2_191F80, A(0), OBJ_SIZE) { ku_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_191FF0, A(0), OBJ_SIZE) { ku_191ff0(GM_PASS); }
GM_HLE_INT (fn_2_1921A0, A(0), OBJ_SIZE) { ku_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_192200, A(0), OBJ_SIZE) { ku_192200(GM_PASS); }
GM_HLE_INT (fn_2_1922D0, A(0), OBJ_SIZE) { ku_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_192340, A(0), OBJ_SIZE) { ku_vf80(GM_PASS); }
GM_HLE_INT (fn_2_1923A0, A(0), OBJ_SIZE) { ku_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1923F0, A(0), OBJ_SIZE) { ku_vf78(GM_PASS); }
GM_HLE_INT (fn_2_192400, A(0), OBJ_SIZE) { ku_vf84(GM_PASS); }
GM_HLE_INT (fn_2_192450, A(0), OBJ_SIZE) { ku_vf88(GM_PASS); }
GM_HLE_INT (fn_2_1926D0, A(0), OBJ_SIZE) { ku_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_192750, A(0), OBJ_SIZE) { ku_vf90(GM_PASS); }
GM_HLE_INT (fn_2_192760, A(0), OBJ_SIZE) { ku_vfCC(GM_PASS); }
GM_HLE_INT (fn_2_192770, A(0), OBJ_SIZE) { ku_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_1927F0, A(0), OBJ_SIZE) { ku_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_1928C0, A(0), OBJ_SIZE) { ku_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_1928D0, A(0), OBJ_SIZE) { ku_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_1928E0, A(0), OBJ_SIZE) { ku_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_1928F0, A(0), OBJ_SIZE) { ku_1928f0(GM_PASS); }
GM_HLE_INT (fn_2_192900, A(0), OBJ_SIZE) { ku_192900(GM_PASS); }
GM_HLE_INT (fn_2_192DC0, A(0), OBJ_SIZE) { ku_192dc0(GM_PASS); }
GM_HLE_INT (fn_2_192DD0, A(0), OBJ_SIZE) { ku_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_192E10, A(0), OBJ_SIZE) { ku_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_192E20, A(0), OBJ_SIZE) { ku_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_192E30, 0, 0) { ku_sinit(GM_PASS); }
GM_HLE_INT (fn_2_192EC0, 0, 0) { ku_destroy(GM_PASS); }
GM_HLE_INT (fn_2_192EE0, 0, 0) { pk_build(GM_PASS); }
GM_HLE_INT (fn_2_192F10, A(0), OBJ_SIZE) { pk_ctor(GM_PASS); }
GM_HLE_INT (fn_2_192FB0, A(0), OBJ_SIZE) { pk_192fb0(GM_PASS); }
GM_HLE_INT (fn_2_192FF0, A(0), OBJ_SIZE) { pk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_193080, A(0), OBJ_SIZE) { pk_create(GM_PASS); }
GM_HLE_INT (fn_2_193110, A(0), OBJ_SIZE) { pk_draw(GM_PASS); }
GM_HLE_INT (fn_2_193160, A(0), OBJ_SIZE) { pk_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1931D0, A(0), OBJ_SIZE) { pk_1931d0(GM_PASS); }
GM_HLE_INT (fn_2_193330, A(0), OBJ_SIZE) { pk_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_193350, A(0), OBJ_SIZE) { pk_193350(GM_PASS); }
GM_HLE_INT (fn_2_1933F0, A(0), OBJ_SIZE) { pk_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_193450, A(0), OBJ_SIZE) { pk_vf80(GM_PASS); }
GM_HLE_INT (fn_2_1934B0, A(0), OBJ_SIZE) { pk_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_193500, A(0), OBJ_SIZE) { pk_vf78(GM_PASS); }
GM_HLE_INT (fn_2_193510, A(0), OBJ_SIZE) { pk_vf84(GM_PASS); }
GM_HLE_INT (fn_2_193550, A(0), OBJ_SIZE) { pk_vf88(GM_PASS); }
GM_HLE_INT (fn_2_1937B0, A(0), OBJ_SIZE) { pk_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_193870, A(0), OBJ_SIZE) { pk_vf90(GM_PASS); }
GM_HLE_INT (fn_2_193880, A(0), OBJ_SIZE) { pk_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_193890, A(0), OBJ_SIZE) { pk_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_1938A0, A(0), OBJ_SIZE) { pk_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_1938B0, A(0), OBJ_SIZE) { pk_1938b0(GM_PASS); }
GM_HLE_INT (fn_2_1938C0, A(0), OBJ_SIZE) { pk_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_193940, A(0), OBJ_SIZE) { pk_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_193A00, A(0), OBJ_SIZE) { pk_193a00(GM_PASS); }
GM_HLE_INT (fn_2_193AA0, A(0), OBJ_SIZE) { pk_193aa0(GM_PASS); }
GM_HLE_INT (fn_2_193B00, A(0), OBJ_SIZE) { pk_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_193B40, A(0), OBJ_SIZE) { pk_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_193B50, A(0), OBJ_SIZE) { pk_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_193B60, 0, 0) { pk_sinit(GM_PASS); }
GM_HLE_INT (fn_2_193BF0, 0, 0) { pk_destroy(GM_PASS); }
GM_HLE_INT (fn_2_193C10, 0, 0) { ph_build(GM_PASS); }
GM_HLE_INT (fn_2_193C40, A(0), OBJ_SIZE) { ph_ctor(GM_PASS); }
GM_HLE_INT (fn_2_193D30, A(0), OBJ_SIZE) { ph_193d30(GM_PASS); }
GM_HLE_INT (fn_2_193D70, A(0), OBJ_SIZE) { ph_dtor(GM_PASS); }
GM_HLE_INT (fn_2_193E80, A(0), OBJ_SIZE) { ph_create(GM_PASS); }
GM_HLE_INT (fn_2_193F70, A(0), OBJ_SIZE) { ph_execute(GM_PASS); }
GM_HLE_INT (fn_2_194030, A(0), OBJ_SIZE) { ph_draw(GM_PASS); }
GM_HLE_INT (fn_2_194060, A(0), OBJ_SIZE) { ph_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_194070, A(0), OBJ_SIZE) { ph_194070(GM_PASS); }
GM_HLE_INT (fn_2_1942E0, A(0), OBJ_SIZE) { ph_1942e0(GM_PASS); }
GM_HLE_INT (fn_2_194360, A(0), OBJ_SIZE) { ph_194360(GM_PASS); }
GM_HLE_INT (fn_2_194420, A(0), OBJ_SIZE) { ph_194420(GM_PASS); }
GM_HLE_INT (fn_2_194470, A(0), OBJ_SIZE) { ph_194470(GM_PASS); }
GM_HLE_INT (fn_2_194480, A(0), OBJ_SIZE) { ph_state0(GM_PASS); }
GM_HLE_INT (fn_2_194490, A(0), OBJ_SIZE) { ph_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_194510, A(0), OBJ_SIZE) { ph_194510(GM_PASS); }
GM_HLE_INT (fn_2_1945B0, A(0), OBJ_SIZE) { ph_1945b0(GM_PASS); }
GM_HLE_INT (fn_2_194780, A(0), OBJ_SIZE) { ph_194780(GM_PASS); }
GM_HLE_INT (fn_2_194860, A(0), OBJ_SIZE) { ph_194860(GM_PASS); }
GM_HLE_INT (fn_2_194AD0, A(0), OBJ_SIZE) { ph_194ad0(GM_PASS); }
GM_HLE_INT (fn_2_194AE0, A(0), OBJ_SIZE) { ph_194ae0(GM_PASS); }
GM_HLE_INT (fn_2_194DF0, A(0), OBJ_SIZE) { ph_194df0(GM_PASS); }
GM_HLE_INT (fn_2_194EC0, 0, 0) { ph_sinit(GM_PASS); }
GM_HLE_INT (fn_2_194FD0, 0, 0) { ph_destroy(GM_PASS); }
GM_HLE_INT (fn_2_194FF0, 0, 0) { pl_build(GM_PASS); }
GM_HLE_INT (fn_2_19F670, A(0), OBJ_SIZE) { pl_19f670(GM_PASS); }
GM_HLE_INT (fn_2_19F7E0, A(0), OBJ_SIZE) { pl_19f7e0(GM_PASS); }
GM_HLE_INT (fn_2_19F7F0, A(0), OBJ_SIZE) { pl_19f7f0(GM_PASS); }
GM_HLE_INT (fn_2_19F8F0, A(0), OBJ_SIZE) { pl_19f8f0(GM_PASS); }
GM_HLE_INT (fn_2_19F9D0, 0, 0) { pl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_19FA60, 0, 0) { pl_destroy(GM_PASS); }
GM_HLE_INT (fn_2_19FA80, 0, 0) { pu_build(GM_PASS); }
GM_HLE_INT (fn_2_19FAB0, A(0), OBJ_SIZE) { pu_ctor(GM_PASS); }
GM_HLE_INT (fn_2_19FB30, A(0), OBJ_SIZE) { pu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_19FBC0, A(0), OBJ_SIZE) { pu_create(GM_PASS); }
GM_HLE_INT (fn_2_19FC40, A(0), OBJ_SIZE) { pu_draw(GM_PASS); }
GM_HLE_INT (fn_2_19FC90, A(0), OBJ_SIZE) { pu_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_19FD00, A(0), OBJ_SIZE) { pu_19fd00(GM_PASS); }
GM_HLE_INT (fn_2_19FE30, A(0), OBJ_SIZE) { pu_vfC8(GM_PASS); }
GM_HLE_INT (fn_2_19FF70, A(0), OBJ_SIZE) { pu_19ff70(GM_PASS); }
GM_HLE_INT (fn_2_1A01A0, A(0), OBJ_SIZE) { pu_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_1A0350, A(0), OBJ_SIZE) { pu_vf80(GM_PASS); }
GM_HLE_INT (fn_2_1A0590, A(0), OBJ_SIZE) { pu_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1A0640, A(0), OBJ_SIZE) { pu_vfAC(GM_PASS); }
GM_HLE_INT (fn_2_1A0670, A(0), OBJ_SIZE) { pu_vf78(GM_PASS); }
GM_HLE_INT (fn_2_1A0680, A(0), OBJ_SIZE) { pu_vf84(GM_PASS); }
GM_HLE_INT (fn_2_1A06C0, A(0), OBJ_SIZE) { pu_vf88(GM_PASS); }
GM_HLE_INT (fn_2_1A0940, A(0), OBJ_SIZE) { pu_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_1A09A0, A(0), OBJ_SIZE) { pu_vf90(GM_PASS); }
GM_HLE_INT (fn_2_1A09B0, A(0), OBJ_SIZE) { pu_vf98(GM_PASS); }
GM_HLE_INT (fn_2_1A09C0, A(0), OBJ_SIZE) { pu_vf9C(GM_PASS); }
GM_HLE_INT (fn_2_1A0AB0, A(0), OBJ_SIZE) { pu_1a0ab0(GM_PASS); }
GM_HLE_INT (fn_2_1A0C10, A(0), OBJ_SIZE) { pu_1a0c10(GM_PASS); }
GM_HLE_INT (fn_2_1A0C60, A(0), OBJ_SIZE) { pu_vfA0(GM_PASS); }
GM_HLE_INT (fn_2_1A0D00, A(0), OBJ_SIZE) { pu_vfA4(GM_PASS); }
GM_HLE_INT (fn_2_1A0E70, A(0), OBJ_SIZE) { pu_vfB0(GM_PASS); }
GM_HLE_INT (fn_2_1A0ED0, A(0), OBJ_SIZE) { pu_vfB4(GM_PASS); }
GM_HLE_INT (fn_2_1A0EE0, A(0), OBJ_SIZE) { pu_vfB8(GM_PASS); }
GM_HLE_INT (fn_2_1A0EF0, A(0), OBJ_SIZE) { pu_vfDC(GM_PASS); }
GM_HLE_INT (fn_2_1A0F80, A(0), OBJ_SIZE) { pu_vfE4(GM_PASS); }
GM_HLE_INT (fn_2_1A0F90, A(0), OBJ_SIZE) { pu_vfF0(GM_PASS); }
GM_HLE_INT (fn_2_1A0FD0, A(0), OBJ_SIZE) { pu_vfBC(GM_PASS); }
GM_HLE_INT (fn_2_1A1030, A(0), OBJ_SIZE) { pu_vfE8(GM_PASS); }
GM_HLE_INT (fn_2_1A1040, A(0), OBJ_SIZE) { pu_vfE0(GM_PASS); }
GM_HLE_INT (fn_2_1A1050, 0, 0) { pu_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1A1240, 0, 0) { pu_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1A1260, 0, 0) { su_build(GM_PASS); }
GM_HLE_INT (fn_2_1A1290, A(0), OBJ_SIZE) { su_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1A1310, A(0), OBJ_SIZE) { su_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A13C0, A(0), OBJ_SIZE) { su_create(GM_PASS); }
GM_HLE_INT (fn_2_1A1430, A(0), OBJ_SIZE) { su_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A14B0, A(0), OBJ_SIZE) { su_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A14E0, A(0), OBJ_SIZE) { su_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A14F0, A(0), OBJ_SIZE) { su_1a14f0(GM_PASS); }
GM_HLE_INT (fn_2_1A16D0, A(0), OBJ_SIZE) { su_1a16d0(GM_PASS); }
GM_HLE_INT (fn_2_1A1780, A(0), OBJ_SIZE) { su_1a1780(GM_PASS); }
GM_HLE_INT (fn_2_1A1810, A(0), OBJ_SIZE) { su_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_1A1970, A(0), OBJ_SIZE) { su_1a1970(GM_PASS); }
GM_HLE_INT (fn_2_1A1A10, A(0), OBJ_SIZE) { su_1a1a10(GM_PASS); }
GM_HLE_INT (fn_2_1A1B30, 0, 0) { su_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1A1BC0, 0, 0) { su_destroy(GM_PASS); }
GM_HLE_INT (fn_2_1A1BE0, 0, 0) { yi_build(GM_PASS); }
GM_HLE_INT (fn_2_1A1D70, A(0), OBJ_SIZE) { yi_create(GM_PASS); }
GM_HLE_INT (fn_2_1A1EA0, A(0), OBJ_SIZE) { yi_1a1ea0(GM_PASS); }
GM_HLE_INT (fn_2_1A1F90, A(0), OBJ_SIZE) { yi_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A20E0, A(0), OBJ_SIZE) { yi_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A2110, A(0), OBJ_SIZE) { yi_vf38(GM_PASS); }
GM_HLE_INT (fn_2_1A2120, A(0), OBJ_SIZE) { yi_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A2130, A(0), OBJ_SIZE) { yi_state0(GM_PASS); }
GM_HLE_INT (fn_2_1A2200, A(0), OBJ_SIZE) { yi_1a2200(GM_PASS); }
GM_HLE_INT (fn_2_1A22F0, A(0), OBJ_SIZE) { yi_1a22f0(GM_PASS); }
GM_HLE_INT (fn_2_1A2330, A(0), OBJ_SIZE) { yi_1a2330(GM_PASS); }
GM_HLE_INT (fn_2_1A23C0, A(0), OBJ_SIZE) { yi_1a23c0(GM_PASS); }
GM_HLE_INT (fn_2_1A2410, A(0), OBJ_SIZE) { yi_1a2410(GM_PASS); }
GM_HLE_INT (fn_2_1A2470, A(0), OBJ_SIZE) { yi_1a2470(GM_PASS); }
GM_HLE_INT (fn_2_1A2480, A(0), OBJ_SIZE) { yi_1a2480(GM_PASS); }
GM_HLE_INT (fn_2_1A2510, A(0), OBJ_SIZE) { yi_1a2510(GM_PASS); }
GM_HLE_INT (fn_2_1A2570, A(0), OBJ_SIZE) { yi_1a2570(GM_PASS); }
GM_HLE_INT (fn_2_1A2580, A(0), OBJ_SIZE) { yi_1a2580(GM_PASS); }
GM_HLE_INT (fn_2_1A2610, A(0), OBJ_SIZE) { yi_1a2610(GM_PASS); }
GM_HLE_INT (fn_2_1A26A0, A(0), OBJ_SIZE) { yi_1a26a0(GM_PASS); }
GM_HLE_INT (fn_2_1A26B0, A(0), OBJ_SIZE) { yi_1a26b0(GM_PASS); }
GM_HLE_INT (fn_2_1A2730, A(0), OBJ_SIZE) { yi_1a2730(GM_PASS); }
GM_HLE_INT (fn_2_1A2780, A(0), OBJ_SIZE) { yi_1a2780(GM_PASS); }
GM_HLE_INT (fn_2_1A2790, A(0), OBJ_SIZE) { yi_1a2790(GM_PASS); }
GM_HLE_INT (fn_2_1A2950, A(0), OBJ_SIZE) { yi_1a2950(GM_PASS); }
GM_HLE_INT (fn_2_1A2990, A(0), OBJ_SIZE) { yi_1a2990(GM_PASS); }
GM_HLE_INT (fn_2_1A29A0, A(0), OBJ_SIZE) { yi_1a29a0(GM_PASS); }
GM_HLE_INT (fn_2_1A2B30, A(0), OBJ_SIZE) { yi_1a2b30(GM_PASS); }
GM_HLE_INT (fn_2_1A2B70, A(0), OBJ_SIZE) { yi_1a2b70(GM_PASS); }
GM_HLE_INT (fn_2_1A2B80, A(0), OBJ_SIZE) { yi_1a2b80(GM_PASS); }
GM_HLE_INT (fn_2_1A2D80, A(0), OBJ_SIZE) { yi_1a2d80(GM_PASS); }
GM_HLE_INT (fn_2_1A2DB0, A(0), OBJ_SIZE) { yi_1a2db0(GM_PASS); }
GM_HLE_INT (fn_2_1A2DC0, A(0), OBJ_SIZE) { yi_1a2dc0(GM_PASS); }
GM_HLE_INT (fn_2_1A2EE0, A(0), OBJ_SIZE) { yi_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A3070, A(0), OBJ_SIZE) { yi_1a3070(GM_PASS); }
GM_HLE_INT (fn_2_1A3760, 0, 0) { ye_build(GM_PASS); }
GM_HLE_INT (fn_2_1A3820, A(0), OBJ_SIZE) { ye_create(GM_PASS); }
GM_HLE_INT (fn_2_1A3A40, A(0), OBJ_SIZE) { ye_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A3AA0, A(0), OBJ_SIZE) { ye_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A3AD0, A(0), OBJ_SIZE) { ye_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A3AE0, A(0), OBJ_SIZE) { ye_1a3ae0(GM_PASS); }
GM_HLE_INT (fn_2_1A3BE0, A(0), OBJ_SIZE) { ye_1a3be0(GM_PASS); }
GM_HLE_INT (fn_2_1A3DA0, A(0), OBJ_SIZE) { ye_1a3da0(GM_PASS); }
GM_HLE_INT (fn_2_1A3E40, A(0), OBJ_SIZE) { ye_1a3e40(GM_PASS); }
GM_HLE_INT (fn_2_1A3E70, A(0), OBJ_SIZE) { ye_1a3e70(GM_PASS); }
GM_HLE_INT (fn_2_1A3EE0, A(0), OBJ_SIZE) { ye_1a3ee0(GM_PASS); }
GM_HLE_INT (fn_2_1A3F50, A(0), OBJ_SIZE) { ye_1a3f50(GM_PASS); }
GM_HLE_INT (fn_2_1A4070, A(0), OBJ_SIZE) { ye_1a4070(GM_PASS); }
GM_HLE_INT (fn_2_1A40D0, A(0), OBJ_SIZE) { ye_1a40d0(GM_PASS); }
GM_HLE_INT (fn_2_1A4110, A(0), OBJ_SIZE) { ye_1a4110(GM_PASS); }
GM_HLE_INT (fn_2_1A4160, A(0), OBJ_SIZE) { ye_1a4160(GM_PASS); }
GM_HLE_INT (fn_2_1A4180, A(0), OBJ_SIZE) { ye_1a4180(GM_PASS); }
GM_HLE_INT (fn_2_1A4190, A(0), OBJ_SIZE) { ye_1a4190(GM_PASS); }
GM_HLE_INT (fn_2_1A4210, A(0), OBJ_SIZE) { ye_1a4210(GM_PASS); }
GM_HLE_INT (fn_2_1A4230, A(0), OBJ_SIZE) { ye_1a4230(GM_PASS); }
GM_HLE_INT (fn_2_1A4240, A(0), OBJ_SIZE) { ye_1a4240(GM_PASS); }
GM_HLE_INT (fn_2_1A4330, A(0), OBJ_SIZE) { ye_1a4330(GM_PASS); }
GM_HLE_INT (fn_2_1A4410, A(0), OBJ_SIZE) { ye_1a4410(GM_PASS); }
GM_HLE_INT (fn_2_1A4420, A(0), OBJ_SIZE) { ye_1a4420(GM_PASS); }
GM_HLE_INT (fn_2_1A4430, A(0), OBJ_SIZE) { ye_1a4430(GM_PASS); }
GM_HLE_INT (fn_2_1A44F0, A(0), OBJ_SIZE) { ye_1a44f0(GM_PASS); }
GM_HLE_INT (fn_2_1A4500, A(0), OBJ_SIZE) { ye_1a4500(GM_PASS); }
GM_HLE_INT (fn_2_1A4510, A(0), OBJ_SIZE) { ye_1a4510(GM_PASS); }
GM_HLE_INT (fn_2_1A4550, A(0), OBJ_SIZE) { ye_1a4550(GM_PASS); }
GM_HLE_INT (fn_2_1A4560, A(0), OBJ_SIZE) { ye_1a4560(GM_PASS); }
GM_HLE_INT (fn_2_1A4620, A(0), OBJ_SIZE) { ye_1a4620(GM_PASS); }
GM_HLE_INT (fn_2_1A4670, A(0), OBJ_SIZE) { ye_1a4670(GM_PASS); }
GM_HLE_INT (fn_2_1A4680, A(0), OBJ_SIZE) { ye_1a4680(GM_PASS); }
GM_HLE_INT (fn_2_1A4760, A(0), OBJ_SIZE) { ye_vf150(GM_PASS); }
GM_HLE_INT (fn_2_1A4770, A(0), OBJ_SIZE) { ye_vf64(GM_PASS); }
GM_HLE_INT (fn_2_1A4780, A(0), OBJ_SIZE) { ye_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A4810, A(0), OBJ_SIZE) { ye_1a4810(GM_PASS); }
GM_HLE_INT (fn_2_1A4E40, 0, 0) { yf_build(GM_PASS); }
GM_HLE_INT (fn_2_1A4F00, A(0), OBJ_SIZE) { yf_create(GM_PASS); }
GM_HLE_INT (fn_2_1A4FF0, A(0), OBJ_SIZE) { yf_vf38(GM_PASS); }
GM_HLE_INT (fn_2_1A5000, A(0), OBJ_SIZE) { yf_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A5010, A(0), OBJ_SIZE) { yf_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A5110, A(0), OBJ_SIZE) { yf_state0(GM_PASS); }
GM_HLE_INT (fn_2_1A5210, A(0), OBJ_SIZE) { yf_vf8C(GM_PASS); }
GM_HLE_INT (fn_2_1A52F0, A(0), OBJ_SIZE) { yf_1a52f0(GM_PASS); }
GM_HLE_INT (fn_2_1A53E0, A(0), OBJ_SIZE) { yf_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A5420, A(0), OBJ_SIZE) { yf_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A54C0, 0, 0) { em_build(GM_PASS); }
GM_HLE_INT (fn_2_1A5520, A(0), OBJ_SIZE) { em_create(GM_PASS); }
GM_HLE_INT (fn_2_1A5630, A(0), OBJ_SIZE) { em_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A5690, A(0), OBJ_SIZE) { em_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A56A0, A(0), OBJ_SIZE) { em_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A56D0, A(0), OBJ_SIZE) { em_1a56d0(GM_PASS); }
GM_HLE_INT (fn_2_1A5708, A(0), OBJ_SIZE) { em_1a5708(GM_PASS); }
GM_HLE_INT (fn_2_1A5710, A(0), OBJ_SIZE) { em_1a5710(GM_PASS); }
GM_HLE_INT (fn_2_1A57C0, A(0), OBJ_SIZE) { em_1a57c0(GM_PASS); }
GM_HLE_INT (fn_2_1A58E0, A(0), OBJ_SIZE) { em_1a58e0(GM_PASS); }
GM_HLE_INT (fn_2_1A59C0, A(0), OBJ_SIZE) { em_1a59c0(GM_PASS); }
GM_HLE_INT (fn_2_1A59F0, A(0), OBJ_SIZE) { em_1a59f0(GM_PASS); }
GM_HLE_INT (fn_2_1A5A00, A(0), OBJ_SIZE) { em_1a5a00(GM_PASS); }
GM_HLE_INT (fn_2_1A5A80, A(0), OBJ_SIZE) { em_1a5a80(GM_PASS); }
GM_HLE_INT (fn_2_1A5A90, A(0), OBJ_SIZE) { em_1a5a90(GM_PASS); }
GM_HLE_INT (fn_2_1A5AA0, A(0), OBJ_SIZE) { em_1a5aa0(GM_PASS); }
GM_HLE_INT (fn_2_1A5B30, A(0), OBJ_SIZE) { em_1a5b30(GM_PASS); }
GM_HLE_INT (fn_2_1A5B40, A(0), OBJ_SIZE) { em_1a5b40(GM_PASS); }
GM_HLE_INT (fn_2_1A5B50, A(0), OBJ_SIZE) { em_1a5b50(GM_PASS); }
GM_HLE_INT (fn_2_1A5B74, A(0), OBJ_SIZE) { em_1a5b74(GM_PASS); }
GM_HLE_INT (fn_2_1A5B80, A(0), OBJ_SIZE) { em_1a5b80(GM_PASS); }
GM_HLE_INT (fn_2_1A5B90, A(0), OBJ_SIZE) { em_1a5b90(GM_PASS); }
GM_HLE_INT (fn_2_1A5BA0, A(0), OBJ_SIZE) { em_1a5ba0(GM_PASS); }
GM_HLE_INT (fn_2_1A5C20, A(0), OBJ_SIZE) { em_1a5c20(GM_PASS); }
GM_HLE_INT (fn_2_1A5C30, A(0), OBJ_SIZE) { em_1a5c30(GM_PASS); }
GM_HLE_INT (fn_2_1A5C40, A(0), OBJ_SIZE) { em_1a5c40(GM_PASS); }
GM_HLE_INT (fn_2_1A5C50, A(0), OBJ_SIZE) { em_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A5CC0, A(0), OBJ_SIZE) { em_1a5cc0(GM_PASS); }
GM_HLE_INT (fn_2_1A6240, 0, 0) { zp_build(GM_PASS); }
GM_HLE_INT (fn_2_1A6310, A(0), OBJ_SIZE) { zp_create(GM_PASS); }
GM_HLE_INT (fn_2_1A6380, A(0), OBJ_SIZE) { zp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A6450, 0, 0) { zd_build(GM_PASS); }
GM_HLE_INT (fn_2_1A6520, A(0), OBJ_SIZE) { zd_create(GM_PASS); }
GM_HLE_INT (fn_2_1A6590, A(0), OBJ_SIZE) { zd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A6660, A(0), OBJ_SIZE) { zd_1a6660(GM_PASS); }
GM_HLE_INT (fn_2_1A6670, A(0), OBJ_SIZE) { zd_1a6670(GM_PASS); }
GM_HLE_INT (fn_2_1A66B0, 0, 0) { ca_build(GM_PASS); }
GM_HLE_INT (fn_2_1A66E0, A(0), OBJ_SIZE) { ca_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1A6820, A(0), OBJ_SIZE) { ca_create(GM_PASS); }
GM_HLE_INT (fn_2_1A6920, A(0), OBJ_SIZE) { ca_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A6950, A(0), OBJ_SIZE) { ca_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A69A0, A(0), OBJ_SIZE) { ca_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A6A00, A(0), OBJ_SIZE) { ca_1a6a00(GM_PASS); }
GM_HLE_INT (fn_2_1A6AC0, A(0), OBJ_SIZE) { ca_1a6ac0(GM_PASS); }
GM_HLE_INT (fn_2_1A6D70, A(0), OBJ_SIZE) { ca_1a6d70(GM_PASS); }
GM_HLE_INT (fn_2_1A6E30, A(0), OBJ_SIZE) { ca_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A6E90, A(0), OBJ_SIZE) { ca_1a6e90(GM_PASS); }
GM_HLE_INT (fn_2_1A6EE0, 0, 0) { cq_build(GM_PASS); }
GM_HLE_INT (fn_2_1A6F10, A(0), OBJ_SIZE) { cq_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1A6F60, A(0), OBJ_SIZE) { cq_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A6FE0, A(0), OBJ_SIZE) { cq_create(GM_PASS); }
GM_HLE_INT (fn_2_1A7050, A(0), OBJ_SIZE) { cq_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1A70A0, A(0), OBJ_SIZE) { cq_1a70a0(GM_PASS); }
GM_HLE_INT (fn_2_1A70B0, A(0), OBJ_SIZE) { wc_selftest(GM_PASS); cq_execute(GM_PASS); }
GM_HLE_INT (fn_2_1A70F0, A(0), OBJ_SIZE) { cq_draw(GM_PASS); }
GM_HLE_INT (fn_2_1A7100, A(0), OBJ_SIZE) { cq_1a7100(GM_PASS); }
GM_HLE_INT (fn_2_1A7430, A(0), OBJ_SIZE) { cq_1a7430(GM_PASS); }
GM_HLE_INT (fn_2_1A7440, A(0), OBJ_SIZE) { cq_state0(GM_PASS); }
GM_HLE_INT (fn_2_1A7740, A(0), OBJ_SIZE) { cq_1a7740(GM_PASS); }
GM_HLE_INT (fn_2_1A7760, A(0), OBJ_SIZE) { cq_state1(GM_PASS); }
GM_HLE_INT (fn_2_1A7794, A(0), OBJ_SIZE) { cq_1a7794(GM_PASS); }
GM_HLE_INT (fn_2_1A77A0, A(0), OBJ_SIZE) { cq_1a77a0(GM_PASS); }
GM_HLE_INT (fn_2_1A77B0, A(0), OBJ_SIZE) { cq_state2(GM_PASS); }
GM_HLE_INT (fn_2_1A78F0, A(0), OBJ_SIZE) { cq_1a78f0(GM_PASS); }
GM_HLE_INT (fn_2_1A7900, A(0), OBJ_SIZE) { cq_state3(GM_PASS); }
GM_HLE_INT (fn_2_1A7960, A(0), OBJ_SIZE) { cq_state4(GM_PASS); }
GM_HLE_INT (fn_2_1A7970, A(0), OBJ_SIZE) { cq_state5(GM_PASS); }
GM_HLE_INT (fn_2_1A7B20, A(0), OBJ_SIZE) { cq_1a7b20(GM_PASS); }
GM_HLE_INT (fn_2_1A7BD0, A(0), OBJ_SIZE) { cq_1a7bd0(GM_PASS); }
GM_HLE_INT (fn_2_1A7C10, A(0), OBJ_SIZE) { cq_state6(GM_PASS); }
GM_HLE_INT (fn_2_1A7C50, A(0), OBJ_SIZE) { cq_1a7c50(GM_PASS); }
GM_HLE_INT (fn_2_1A7CD0, A(0), OBJ_SIZE) { cq_1a7cd0(GM_PASS); }
GM_HLE_INT (fn_2_1A7D40, A(0), OBJ_SIZE) { cq_1a7d40(GM_PASS); }
GM_HLE_INT (fn_2_1A7D90, A(0), OBJ_SIZE) { cq_1a7d90(GM_PASS); }
GM_HLE_INT (fn_2_1A7DF0, A(0), OBJ_SIZE) { cq_1a7df0(GM_PASS); }
GM_HLE_INT (FUN_80915600__11dCsSeqMng_cFv, 0, 0)   { cq_isCutPlaying(GM_PASS); }
GM_HLE_INT (fn_2_1A7E90, A(0), OBJ_SIZE) { cq_1a7e90(GM_PASS); }
GM_HLE_INT (fn_2_1A7EF0, A(0), OBJ_SIZE) { cq_1a7ef0(GM_PASS); }
GM_HLE_INT (fn_2_1A7F80, A(0), OBJ_SIZE) { cq_1a7f80(GM_PASS); }
GM_HLE_INT (fn_2_1A7FA0, A(0), OBJ_SIZE) { cq_1a7fa0(GM_PASS); }
GM_HLE_INT (fn_2_1A7FB0, A(0), OBJ_SIZE) { cq_1a7fb0(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmactorsc)
   The functions that work on the object alone - the classes' small virtuals (their constants and
   table entries, the empty ones), the flag / state setters, the empty states, the doDeletes, the
   intermittent lava's timer and parameter set-ups and its float steps, Yoshi's egg's scale, the
   ending's timers, the cutscene manager's flags and its "any cut queued?" check - over a scratch
   object with random contents; run once from the cutscene manager's execute (every map has one).
   Not here: what needs the models / animations / effects, the actors' lists, the camera, the
   creation, the static inits / destroys. */
#define WC_SCRATCH          0x80380000u
#define WC_SCRATCH_LEN      0xB00       /* (the largest class, the intermittent lava's 2,704 bytes) */
static const gm_test_t wc_tests[] = {
    GM_TEST(fn_2_18F750, 0, ""), GM_TEST(fn_2_190B80, 0, ""), GM_TEST(fn_2_190F30, 0, ""), GM_TEST(fn_2_190F40, 0, ""),
    GM_TEST(fn_2_190FD0, 0, ""), GM_TEST(fn_2_190FE0, 0, ""), GM_TEST(fn_2_1913A0, 0, ""), GM_TEST(fn_2_191790, 0, ""),
    GM_TEST(fn_2_1917A0, 0, ""), GM_TEST(fn_2_1923F0, 0, ""), GM_TEST(fn_2_192760, 0, ""), GM_TEST(fn_2_1928C0, 0, ""),
    GM_TEST(fn_2_1928D0, 0, ""), GM_TEST(fn_2_1928F0, 0, ""), GM_TEST(fn_2_192E10, 0, ""), GM_TEST(fn_2_192E20, 0, ""),
    GM_TEST(fn_2_193500, 0, ""), GM_TEST(fn_2_193880, 0, ""), GM_TEST(fn_2_193890, 0, ""), GM_TEST(fn_2_1938B0, 0, ""),
    GM_TEST(fn_2_193B40, 0, ""), GM_TEST(fn_2_193B50, 0, ""), GM_TEST(fn_2_194060, 0, ""), GM_TEST(fn_2_194470, 0, ""),
    GM_TEST(fn_2_194480, 0, ""), GM_TEST(fn_2_1A0640, 0, "k"), GM_TEST(fn_2_1A0670, 0, ""), GM_TEST(fn_2_1A09B0, 0, ""),
    GM_TEST(fn_2_1A0ED0, 0, ""), GM_TEST(fn_2_1A0F80, 0, ""), GM_TEST(fn_2_1A1030, 0, ""), GM_TEST(fn_2_1A1040, 0, ""),
    GM_TEST(fn_2_1A14E0, 0, ""), GM_TEST(fn_2_1A2110, 0, ""), GM_TEST(fn_2_1A2120, 0, ""), GM_TEST(fn_2_1A22F0, 0, ""),
    GM_TEST(fn_2_1A23C0, 0, ""), GM_TEST(fn_2_1A26A0, 0, ""), GM_TEST(fn_2_1A2730, 0, ""), GM_TEST(fn_2_1A2780, 0, ""),
    GM_TEST(fn_2_1A2950, 0, ""), GM_TEST(fn_2_1A2990, 0, ""), GM_TEST(fn_2_1A2B30, 0, ""), GM_TEST(fn_2_1A2B70, 0, ""),
    GM_TEST(fn_2_1A2D80, 0, ""), GM_TEST(fn_2_1A2DB0, 0, ""), GM_TEST(fn_2_1A3AD0, 0, ""), GM_TEST(fn_2_1A3E40, 0, ""),
    GM_TEST(fn_2_1A4180, 0, ""), GM_TEST(fn_2_1A4230, 0, ""), GM_TEST(fn_2_1A4410, 0, ""), GM_TEST(fn_2_1A44F0, 0, ""),
    GM_TEST(fn_2_1A4550, 0, ""), GM_TEST(fn_2_1A4670, 0, ""), GM_TEST(fn_2_1A4760, 0, ""), GM_TEST(fn_2_1A4770, 0, ""),
    GM_TEST(fn_2_1A4FF0, 0, ""), GM_TEST(fn_2_1A5000, 0, ""), GM_TEST(fn_2_1A5690, 0, ""), GM_TEST(fn_2_1A5708, 0, ""),
    GM_TEST(fn_2_1A59C0, 0, ""), GM_TEST(fn_2_1A59F0, 0, ""), GM_TEST(fn_2_1A5A80, 0, ""), GM_TEST(fn_2_1A5A90, 0, ""),
    GM_TEST(fn_2_1A5B30, 0, ""), GM_TEST(fn_2_1A5B40, 0, ""), GM_TEST(fn_2_1A5B74, 0, ""), GM_TEST(fn_2_1A5B80, 0, ""),
    GM_TEST(fn_2_1A5B90, 0, ""), GM_TEST(fn_2_1A5C20, 0, ""), GM_TEST(fn_2_1A5C30, 0, ""), GM_TEST(fn_2_1A5C40, 0, ""),
    GM_TEST(fn_2_1A6660, 0, ""), GM_TEST(fn_2_1A70A0, 0, ""), GM_TEST(fn_2_1A70F0, 0, ""), GM_TEST(fn_2_1A7430, 0, ""),
    GM_TEST(fn_2_1A7794, 0, ""), GM_TEST(fn_2_1A77A0, 0, ""), GM_TEST(fn_2_1A7E90, 0, ""), GM_TEST(fn_2_1A7FA0, 0, ""),
};
static void wc_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < WC_SCRATCH_LEN; a += 4)
        gm_set_u32(WC_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t a = 1172; a < 1200; a += 4)                   /* (the intermittent lava's floats) */
        gm_set_f32(WC_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 8.0f);
}
static void wc_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmactorsc")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { WC_SCRATCH, WC_SCRATCH_LEN };
    const gm_selftest_t t = { "wmactorsc", wc_tests, (int)(sizeof wc_tests / sizeof *wc_tests), 300, r, 1, wc_randomize, 0 };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
