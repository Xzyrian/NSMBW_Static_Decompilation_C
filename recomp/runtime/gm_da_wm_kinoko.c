/* gm_da_wm_kinoko.c - the world map's Toad houses, Toad, the Toad balloon, Bowser Jr. and the
 * airship in d_basesNP (linked 0x808D78D0-0x808DE62F): the units of the profiles WM_KINOBALLOON,
 * WM_KINOKO_1UP, WM_KINOKO_BASE, WM_KINOKO_RED, WM_KINOKO_STAR, WM_KINOPIO, WM_KOOPAJR and
 * WM_KOOPASHIP, one unit each, in that order: the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_wm-actors-02.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Each class is a world-map actor (dWmActor_c / dWmDemoActor_c) built by its profile; the 1-up,
 * red and star houses derive from daWmKinokoBase_c (their vtables share its create / execute /
 * draw / processCutsceneCommand). The class names are made from the profile names
 * (dProf_getName) - there is no upstream source. The functions are named by the profiles, the
 * vtables (the build, the constructor, create, execute, draw, doDelete, the destructor's slot,
 * processCutsceneCommand, the classes' own virtuals vfXX), the state tables (pointers to members
 * in .rodata) and the units' static init / destroy; the rest `<prefix>_<module offset>` "(by use)".
 *
 * Converted from the recompiled bodies by a script (the prologues' saves and the epilogues'
 * restores left to I2_FN / GM_FN; the calls as BL; the polls on the back-edges), the branches
 * structured from the control-flow graph (if / else, loops with break / continue, the
 * compiler's condition chains as || / && with their compares inside, the jump tables as switch):
 * no PowerPC-branch gotos. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* the classes (size: the build's allocation; vtable) */
#define KB_SIZE             520         /* WM_KINOBALLOON: daWmKinoBalloon_c, the Toad balloon */
#define K1_SIZE             660         /* WM_KINOKO_1UP: daWmKinoko1up_c, the 1-up Toad house (a daWmKinokoBase_c) */
#define KN_SIZE             656         /* WM_KINOKO_BASE: daWmKinokoBase_c, the Toad houses' base */
#define KR_SIZE             656         /* WM_KINOKO_RED: daWmKinokoRed_c, the red (item) Toad house */
#define KS_SIZE             660         /* WM_KINOKO_STAR: daWmKinokoStar_c, the star Toad house */
#define KP_SIZE             444         /* WM_KINOPIO: daWmKinopio_c, Toad */
#define KJ_SIZE             864         /* WM_KOOPAJR: daWmKoopaJr_c, Bowser Jr. */
#define SH_SIZE             1220        /* WM_KOOPASHIP: daWmKoopaShip_c, the airship */
#define KB_VTABLE           0x80983930u
#define K1_VTABLE           0x80983AA8u
#define KN_VTABLE           0x80983BC8u
#define KR_VTABLE           0x80983D70u
#define KS_VTABLE           0x80983E78u
#define KP_VTABLE           0x80983FF8u
#define KJ_VTABLE           0x80984198u
#define SH_VTABLE           0x80984568u
#define OBJ_SIZE            1220         /* (the largest: what the verify keeps) */

/* 0x808D78D0: daWmKinoBalloon_c build (profile WM_KINOBALLOON, 679): new daWmKinoBalloon_c */
static void kb_build(GM_CTX) {
    I2_FN(0x808D78D0u);
    R(3) = 520;
    BL(0x808D78E4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D78F0u, hle_fn_2_16A150);
    }
}

/* 0x808D7900: daWmKinoBalloon_c::daWmKinoBalloon_c() */
static void kb_ctor(GM_CTX) {
    I2_FN(0x808D7900u);
    NV_R(31, R(3));
    BL(0x808D7918u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 14640;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808D7934u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x808D7944u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 436;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808D7964u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808D7980: daWmKinoBalloon_c::dtor (vtable 0x80983930 + 0x48) */
static void kb_dtor(GM_CTX) {
    I2_FN(0x808D7980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 1;
        R(3) = R(3) + 436;
        BL(0x808D79BCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808D79C8u, hle_fn_8016A340);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808D79D4u, __dt__16dHeapAllocator_cFv_80069060);
        if (!(CMPS(R(30), 0) == 0 || CR_BIT(ctx, 2))) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D79ECu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D79F8u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D7A04u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D7A14u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D7A30: daWmKinoBalloon_c::create (vtable 0x80983930 + 0x8) */
static void kb_create(GM_CTX) {
    I2_FN(0x808D7A30u);
    NV_R(31, R(3));
    BL(0x808D7A48u, hle_fn_2_16A440);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14624);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D7A74u, hle_fn_2_16A580);
    R(0) = (uint32_t)-1;
    gm_set_u32(R(31) + 508, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 512, R(0));
    BL(0x808D7A88u, hle_fn_2_16A630);
    R(3) = R(31) + 424;
    R(4) = (uint32_t)-1;
    R(5) = 129;
    BL(0x808D7A98u, hle_fn_8016A2A0);
    R(0) = 0;
    gm_set_u32(R(31) + 516, R(0));
    R(3) = 1;
}

/* 0x808D7AC0: daWmKinoBalloon_c::execute (vtable 0x80983930 + 0x20) */
static void kb_execute(GM_CTX) {
    I2_FN(0x808D7AC0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808D7AE8u, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808D7AF8u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D7B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x808D7B1Cu, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) == 0 || !((R(3) = R(31), BL(0x808D7B2Cu, hle_GetCutName__11dCsSeqMng_cFv), CMPS(R(3), 112) != 0))) {
        R(0) = gm_u32(R(30) + 496);
        R(4) = 0x80940000u;
        R(4) = R(4) - 14620;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808D7B50u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        R(3) = R(30);
        BL(0x808D7B5Cu, hle_fn_2_16AF70);
    }
    R(4) = gm_u32(R(30) + 388);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(5) = R(30) + 172;
        R(3) = gm_u32(R(3) - 24180);
        BL(0x808D7B78u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    } else {
        R(3) = 0x80940000u;
        LFS(0, R(3) - 14584);
        STFS(R(30) + 176, 0);
    }
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D7B9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808D7BA4u, hle_fn_2_16A580);
    R(3) = 1;
}

/* 0x808D7BC0: daWmKinoBalloon_c::draw (vtable 0x80983930 + 0x2C) */
static void kb_draw(GM_CTX) {
    I2_FN(0x808D7BC0u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D7BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808D7BF0: (by use) */
static void kb_16a440(GM_CTX) {
    I2_FN(0x808D7BF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(29, 0x80940000u);
    NV_R(30, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(27, R(3));
    NV_R(29, (R(29) - 14624));
    NV_R(30, (R(30) + 14528));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808D7C34u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 80;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 96;
    R(3) = R(3) + 4;
    BL(0x808D7C4Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 420, R(3));
    R(3) = R(27) + 420;
    R(4) = R(30) + 96;
    BL(0x808D7C5Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 424;
    R(4) = sp + 8;
    R(5) = R(27) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D7C80u, hle_fn_8016A3A0);
    R(3) = R(30) + 76;
    NV_R(30, (R(27) + 436));
    R(4) = gm_u32(R(3) + 0);
    NV_R(28, (R(29) + 44));
    R(3) = R(27) + 420;
    BL(0x808D7C98u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(27) + 392;
    R(7) = 0;
    BL(0x808D7CB8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(30);
    gm_set_u8(R(27) + 488, R(0));
    LFS(1, R(29) + 48);
    BL(0x808D7CCCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(29) + 48);
    R(3) = R(30);
    BL(0x808D7CD8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, R(29) + 52);
    R(3) = R(30);
    BL(0x808D7CE4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(27) + 424);
    R(3) = R(27) + 424;
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D7CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 424;
    BL(0x808D7D04u, hle_fn_800F2A20);
    R(3) = R(27) + 392;
    BL(0x808D7D0Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 48;
}

/* 0x808D7D30: (by use) */
static void kb_16a580(GM_CTX) {
    I2_FN(0x808D7D30u);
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
    BL(0x808D7D7Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808D7DA8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808D7DB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808D7DC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808D7DCCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D7DE0: (by use) */
static void kb_16a630(GM_CTX) {
    I2_FN(0x808D7DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14624));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    LFS(0, R(3) + 220);
    R(0) = rotl32(R(0), 16) & 0xFFu;
    CR0(ctx, R(0));
    STFS(R(3) + 504, 0);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) == 0) {
                    R(0) = 0;
                    gm_set_u8(R(3) + 292, R(0));
                    LFS(1, R(31) + 52);
                    R(3) = R(3) + 436;
                    BL(0x808D7ECCu, hle_setUpdateRate__Q23m3d6banm_cFf);
                    LFS(1, R(31) + 48);
                    R(3) = R(30) + 436;
                    BL(0x808D7ED8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    LFS(0, R(31) + 56);
                    STFS(sp + 8, 0);
                    STFS(sp + 12, 0);
                    STFS(sp + 16, 0);
                    STFS(R(30) + 220, 0);
                    STFS(R(30) + 224, 0);
                    STFS(R(30) + 228, 0);
                }
            } else {
                LFS(1, R(31) + 52);
                R(3) = R(3) + 436;
                BL(0x808D7EA0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                LFS(1, R(31) + 48);
                R(3) = R(30) + 436;
                BL(0x808D7EACu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                R(3) = R(30);
                BL(0x808D7EB4u, hle_fn_2_16AD00);
            }
        } else {
            LFS(0, R(31) + 56);
            R(0) = 0;
            gm_set_u8(R(3) + 292, R(0));
            LFS(1, R(31) + 48);
            STFS(sp + 20, 0);
            STFS(sp + 24, 0);
            STFS(sp + 28, 0);
            STFS(R(3) + 220, 0);
            STFS(R(3) + 224, 0);
            STFS(R(3) + 228, 0);
            R(3) = R(3) + 436;
            BL(0x808D7E84u, hle_setUpdateRate__Q23m3d6banm_cFf);
            LFS(1, R(31) + 48);
            R(3) = R(30) + 436;
            BL(0x808D7E90u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        }
    } else {
        LFS(1, R(31) + 52);
        R(3) = R(3) + 436;
        BL(0x808D7E3Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) + 48);
        R(3) = R(30) + 436;
        BL(0x808D7E48u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        R(3) = R(30);
        BL(0x808D7E50u, hle_fn_2_16AEC0);
    }
    R(3) = R(30);
    BL(0x808D7EFCu, hle_fn_2_16A770);
}

/* 0x808D7F20: (by use) */
static void kb_16a770(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 496, R(0));
}

/* 0x808D7F30: (by use) a state (the member pointer at 0x8093C6E4) */
static void kb_state0(GM_CTX) {
}

/* 0x808D7F40: (by use) */
static void kb_16a790(GM_CTX) {
    I2_FN(0x808D7F40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(1, R(3) + 504);
    LFS(0, R(4) - 14564);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(6) = 0x80430000u;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
    NV_R(27, R(3));
    STFS(R(3) + 500, 0);
    NV_R(29, gm_u8(R(5) - 23987));
    R(0) = gm_u32(R(4) - 24708);
    NV_R(30, gm_u32(R(6) - 24180));
    R(4) = R(0) + R(29);
    NV_R(28, gm_u8(R(4) + 917));
    if (CMPS(R(28), 42) == 0) {
        BL(0x808D7F98u, hle_fn_2_16A770);
    } else {
        R(4) = 0x80940000u;
        NV_R(31, 1);
        gm_set_u8(R(3) + 292, R(31));
        R(3) = R(3) + 436;
        LFS(1, R(4) - 14572);
        BL(0x808D7FB4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(29);
        R(4) = R(28);
        R(5) = sp + 8;
        BL(0x808D7FC4u, hle_fn_800F9370);
        R(5) = R(3);
        R(4) = R(30);
        R(3) = sp + 16;
        BL(0x808D7FD4u, hle_fn_80100200);
        LFS(0, sp + 16);
        R(3) = R(30);
        STFS(R(27) + 172, 0);
        R(4) = sp + 8;
        R(5) = 0;
        LFS(0, sp + 20);
        STFS(R(27) + 176, 0);
        LFS(0, sp + 24);
        STFS(R(27) + 180, 0);
        BL(0x808D7FFCu, hle_fn_801004B0);
        gm_set_u32(R(27) + 388, R(3));
        gm_set_u32(R(27) + 496, R(31));
    }
    R(11) = sp + 64;
}

/* 0x808D8020: (by use) a state (the member pointer at 0x8093C6F0) */
static void kb_state1(GM_CTX) {
    I2_FN(0x808D8020u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(3, R(3) + 220);
    LFS(0, R(3) + 504);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        BL(0x808D8050u, hle_fn_2_16AEC0);
        NV_R(31, 0x80430000u);
        R(5) = R(30) + 172;
        R(3) = gm_u32(R(31) - 23940);
        R(4) = 113;
        R(6) = 1;
        BL(0x808D8068u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(3) = gm_u32(R(31) - 23940);
        R(5) = R(30) + 172;
        R(4) = 111;
        R(6) = 1;
        BL(0x808D807Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(3) = R(30);
        BL(0x808D8084u, hle_fn_2_16A770);
    } else {
        LFS(1, R(3) + 500);
        LFS(2, R(3) + 228);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
        LFS(0, R(3) + 224);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(sp + 8, 3);
        STFS(sp + 12, 0);
        STFS(sp + 16, 2);
        STFS(R(3) + 220, 3);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 2);
    }
}

/* 0x808D80D0: (by use) */
static void kb_16a920(GM_CTX) {
    I2_FN(0x808D80D0u);
    R(4) = 0x80940000u;
    R(7) = 0x80430000u;
    R(0) = 2;
    R(6) = 1;
    NV_R(31, R(3));
    R(5) = R(31) + 172;
    LFS(0, R(3) + 504);
    gm_set_u32(R(3) + 496, R(0));
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    LFS(0, R(4) - 14564);
    R(4) = 112;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
    STFS(R(3) + 500, 0);
    R(3) = gm_u32(R(7) - 23940);
    BL(0x808D811Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    R(3) = R(31);
    BL(0x808D8124u, hle_fn_2_16AF20);
}

/* 0x808D8140: (by use) a state (the member pointer at 0x8093C6FC) */
static void kb_state2(GM_CTX) {
    I2_FN(0x808D8140u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, R(4) - 14568);
    LFS(3, R(3) + 220);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 292, R(0));
        BL(0x808D8170u, hle_fn_2_16A770);
    } else {
        LFS(1, R(3) + 500);
        LFS(2, R(3) + 228);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
        LFS(0, R(3) + 224);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        STFS(sp + 8, 3);
        STFS(sp + 12, 0);
        STFS(sp + 16, 2);
        STFS(R(3) + 220, 3);
        STFS(R(3) + 224, 0);
        STFS(R(3) + 228, 2);
    }
}

/* 0x808D81C0: daWmKinoBalloon_c::processCutsceneCommand (vtable 0x80983930 + 0x60) */
static void kb_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D81C0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(29, 0x80940000u);
    NV_R(29, (R(29) - 14624));
    NV_R(28, R(4));
    if (!(CR_BIT(ctx, 2))) {
        if (!(CMPS(R(5), 0) == 0 || CMPS(R(4), 113) != 0)) {
            R(0) = gm_u32(R(3) + 4);
            R(0) = rotl32(R(0), 16) & 0xFFu;
            if (CMPS(R(0), 1) == 0) {
                R(0) = gm_u8(R(3) + 292);
                if (!(CMPS(R(0), 0) == 0 || (LFS(1, R(3) + 220), LFS(0, R(3) + 504), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), !CR_BIT(ctx, 2)))) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D8244u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(0) = 1;
                    gm_set_u8(R(3) + 292, R(0));
                    LFS(1, R(29) + 52);
                    R(3) = R(3) + 436;
                    BL(0x808D825Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                    LFS(1, R(29) + 48);
                    R(3) = R(31) + 436;
                    BL(0x808D8268u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    LFS(1, R(31) + 504);
                    R(3) = R(31);
                    LFS(0, R(29) + 60);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
                    STFS(R(31) + 500, 0);
                    BL(0x808D8280u, hle_fn_2_16AEC0);
                    NV_R(30, 0x80430000u);
                    R(5) = R(31) + 172;
                    R(3) = gm_u32(R(30) - 23940);
                    R(4) = 113;
                    R(6) = 1;
                    BL(0x808D8298u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(3) = gm_u32(R(30) - 23940);
                    R(5) = R(31) + 172;
                    R(4) = 111;
                    R(6) = 1;
                    BL(0x808D82ACu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    R(0) = 30;
                    gm_set_u32(R(31) + 516, R(0));
                }
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(0) = gm_u8(R(3) + 292);
                    if (CMPS(R(0), 0) == 0) {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D82DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(3) = 0x80430000u;
                        R(5) = R(31) + 172;
                        R(3) = gm_u32(R(3) - 23940);
                        R(4) = 112;
                        R(6) = 1;
                        BL(0x808D82F8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        LFS(1, R(31) + 504);
                        R(3) = R(31);
                        LFS(0, R(29) + 60);
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
                        STFS(R(31) + 500, 0);
                        BL(0x808D8314u, hle_fn_2_16AF20);
                    }
                } else {
                    if (CMPS(R(0), 3) != 0) {
                        LFS(0, R(29) + 48);
                        STFS(R(3) + 500, 0);
                    }
                }
            }
        }
        if (CMPS(R(28), 113) != 0) {
            if (CMPS(R(28), 155) != 0) {
                R(0) = 1;
                gm_set_u8(R(31) + 313, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = 113;
                R(3) = gm_u32(R(3) - 23940);
                BL(0x808D8444u, hle_fn_80105EE0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(31) + 516);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(31) + 516, R(0));
                    } else {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D8478u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        } else {
            R(0) = gm_u32(R(31) + 4);
            R(0) = rotl32(R(0), 16) & 0xFFu;
            if (CMPS(R(0), 1) == 0) {
                LFS(3, R(31) + 220);
                LFS(0, R(31) + 504);
                cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D8374u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    LFS(1, R(31) + 500);
                    LFS(2, R(31) + 228);
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
                    LFS(0, R(31) + 224);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    STFS(sp + 20, 3);
                    STFS(sp + 24, 0);
                    STFS(sp + 28, 2);
                    STFS(R(31) + 220, 3);
                    STFS(R(31) + 224, 0);
                    STFS(R(31) + 228, 2);
                }
            } else {
                if (CMPS(R(0), 2) == 0) {
                    LFS(3, R(31) + 220);
                    LFS(0, R(29) + 56);
                    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u8(R(31) + 292, R(0));
                        R(3) = R(31);
                        R(12) = gm_u32(R(31) + 96);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D83E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        LFS(1, R(31) + 500);
                        LFS(2, R(31) + 228);
                        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
                        LFS(0, R(31) + 224);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[1].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                        STFS(sp + 8, 3);
                        STFS(sp + 12, 0);
                        STFS(sp + 16, 2);
                        STFS(R(31) + 220, 3);
                        STFS(R(31) + 224, 0);
                        STFS(R(31) + 228, 2);
                    }
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D8430u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x808D84B0: (by use) */
static void kb_16ad00(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(5), 16) & 0xFFu;
    if (CMPS(R(0), 2) == 0) {
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(6) = gm_u32(R(4) - 24708);
        R(4) = R(5) & 0xFFu;
        R(0) = gm_u8(R(3) - 23987);
        R(3) = R(6) + R(0);
        R(0) = gm_u8(R(3) + 917);
        if (CMPS(R(4), R(0)) == 0) {
            R(0) = 42;
            gm_set_u8(R(3) + 917, R(0));
        } else {
            R(0) = gm_u8(R(3) + 927);
            if (CMPS(R(4), R(0)) == 0) {
                R(0) = 42;
                gm_set_u8(R(3) + 927, R(0));
            }
        }
    }
}

/* 0x808D8510: (by use) */
static void kb_16ad60(GM_CTX) {
    I2_FN(0x808D8510u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = 679;
    BL(0x808D8530u, hle_search__7fBase_cF6ActorsP7fBase_c);
    for (;;) {
        if (CMPS(R(3), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            R(0) = gm_u32(R(3) + 4);
            R(0) = rotl32(R(0), 16) & 0xFFu;
            if (CMPS(R(31), R(0)) != 0) {
                R(4) = R(3);
                R(3) = 679;
                BL(0x808D8550u, hle_search__7fBase_cF6ActorsP7fBase_c);
                continue;
            } else {
                break;
            }
        }
    }
}

/* 0x808D8570: (by use) */
static void kb_16adc0(GM_CTX) {
    I2_FN(0x808D8570u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    { uint32_t ea_ = R(5) + -14560; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(3) = gm_u32(R(5) + 4);
    NV_R(31, (sp + 8));
    R(0) = gm_u32(R(5) + 8);
    NV_R(30, 0);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 16, R(0));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x808D85B0u, hle_fn_2_16AD60);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808D85BCu, hle_fn_2_16A920);
        }
        NV_R(30, (R(30) + 1));
        NV_R(31, (R(31) + 4));
        if (CMPU(R(30), 0x3u) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x808D85F0: (by use) */
static void kb_16ae40(GM_CTX) {
    I2_FN(0x808D85F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    { uint32_t ea_ = R(5) + -14548; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(3) = gm_u32(R(5) + 4);
    NV_R(31, (sp + 8));
    R(0) = gm_u32(R(5) + 8);
    NV_R(30, 0);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 16, R(0));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x808D8630u, hle_fn_2_16AD60);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808D863Cu, hle_fn_2_16A790);
            return;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPU(R(30), 0x3u) >= 0) {
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808D8670: (by use) */
static void kb_16aec0(GM_CTX) {
    I2_FN(0x808D8670u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 508);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0x80430000u;
        R(6) = 0x80980000u;
        R(3) = gm_u32(R(3) - 23956);
        R(5) = R(31) + 424;
        R(6) = R(6) + 14624;
        R(4) = 34;
        R(7) = 0;
        R(8) = 0;
        BL(0x808D86B4u, hle_fn_80103410);
        gm_set_u32(R(31) + 508, R(3));
    }
}

/* 0x808D86D0: (by use) */
static void kb_16af20(GM_CTX) {
    I2_FN(0x808D86D0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 508);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23956);
        BL(0x808D86FCu, hle_endEffect__18dWmEffectManager_cFi);
        R(0) = (uint32_t)-1;
        gm_set_u32(R(31) + 508, R(0));
    }
}

/* 0x808D8720: (by use) */
static void kb_16af70(GM_CTX) {
}

/* 0x808D8730: (by use) */
static void kb_16af80(GM_CTX) {
    I2_FN(0x808D8730u);
    R(3) = 679;
    R(4) = 0;
    BL(0x808D8754u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(29, R(3));
    NV_R(30, 0x80430000u);
    NV_R(31, (uint32_t)-1);
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(30) - 23940);
            R(4) = 54;
            BL(0x808D8770u, hle_fn_80105370);
            R(3) = gm_u32(R(30) - 23940);
            R(4) = 55;
            BL(0x808D877Cu, hle_fn_80105370);
            gm_set_u32(R(29) + 512, R(31));
            R(4) = R(29);
            R(3) = 679;
            BL(0x808D878Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(29, R(3));
            continue;
        }
    }
}

/* 0x808D87C0: the unit's static init */
static void kb_sinit(GM_CTX) {
    I2_FN(0x808D87C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14624;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 88);
    R(6) = R(6) + 14544;
    LFS(1, R(5) + 92);
    LFS(0, R(5) + 96);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 30640;
    R(5) = R(5) + 1672;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D8824u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1684, R(0));
}

/* 0x808D8850: the unit's static destroy */
static void kb_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 14544;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D8870: daWmKinoko1up_c build (profile WM_KINOKO_1UP, 636): new daWmKinoko1up_c */
static void k1_build(GM_CTX) {
    I2_FN(0x808D8870u);
    R(3) = 660;
    BL(0x808D8884u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D8890u, hle_fn_2_16B0F0);
    }
}

/* 0x808D88A0: daWmKinoko1up_c::daWmKinoko1up_c() */
static void k1_ctor(GM_CTX) {
    I2_FN(0x808D88A0u);
    NV_R(31, R(3));
    BL(0x808D88B8u, hle_fn_2_16B2D0);
    R(3) = 0x80980000u;
    R(0) = 0;
    R(3) = R(3) + 15016;
    gm_set_u32(R(31) + 96, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 656, R(0));
}

/* 0x808D88F0: daWmKinoko1up_c::dtor (vtable 0x80983AA8 + 0x48) */
static void k1_dtor(GM_CTX) {
    I2_FN(0x808D88F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2) || (R(4) = 0, BL(0x808D891Cu, hle_fn_2_16B380), CMPS(R(31), 0) <= 0))) {
        R(3) = R(30);
        BL(0x808D892Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808D8950: daWmKinoko1up_c::(by use) virtual (vtable 0x80983AA8 + 0x7C) */
static void k1_vf7C(GM_CTX) {
}

/* 0x808D8960: daWmKinoko1up_c::(by use) virtual (vtable 0x80983AA8 + 0x78) */
static void k1_vf78(GM_CTX) {
}

/* 0x808D8970: daWmKinoko1up_c::(by use) virtual (vtable 0x80983AA8 + 0x80) */
static void k1_vf80(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 15000;
    gm_set_u32(R(3) + 648, R(5));
    R(0) = gm_u32(R(4) + 15008);
    gm_set_u32(R(3) + 652, R(0));
}

/* 0x808D8990: daWmKinoko1up_c::(by use) virtual (vtable 0x80983AA8 + 0x84) */
static void k1_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 15152;
}

/* 0x808D89A0: the unit's static init */
static void k1_sinit(GM_CTX) {
    I2_FN(0x808D89A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14520;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 0);
    R(6) = R(6) + 14936;
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 30160;
    R(5) = R(5) + 1688;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D8A04u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1700, R(0));
}

/* 0x808D8A30: the unit's static destroy */
static void k1_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 14936;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D8A50: daWmKinokoBase_c build (profile WM_KINOKO_BASE, 634): new daWmKinokoBase_c */
static void kn_build(GM_CTX) {
    I2_FN(0x808D8A50u);
    R(3) = 656;
    BL(0x808D8A64u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D8A70u, hle_fn_2_16B2D0);
    }
}

/* 0x808D8A80: daWmKinokoBase_c::daWmKinokoBase_c() */
static void kn_ctor(GM_CTX) {
    I2_FN(0x808D8A80u);
    NV_R(30, R(3));
    BL(0x808D8A9Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = (uint32_t)-1;
    R(4) = R(4) + 15304;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 392;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808D8AB8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 420, R(31));
    R(3) = R(30) + 424;
    BL(0x808D8AC8u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 2;
    BL(0x808D8AE8u, __construct_array_802DC9A0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 604, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 600, R(3));
    R(3) = R(30) + 612;
    gm_set_u32(R(30) + 608, R(31));
    BL(0x808D8B04u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80970000u;
    gm_set_u32(R(30) + 640, R(31));
    R(3) = R(3) - 14896;
    gm_set_u32(R(30) + 600, R(3));
    R(3) = R(30);
}

/* 0x808D8B30: daWmKinokoBase_c::dtor (vtable 0x80983BC8 + 0x48) */
static void kn_dtor(GM_CTX) {
    I2_FN(0x808D8B30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x258u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808D8B64u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 488;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 2;
        BL(0x808D8B7Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808D8B88u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808D8B94u, __dt__16dHeapAllocator_cFv_80069060);
        if (!(CMPS(R(30), 0) == 0 || CR_BIT(ctx, 2))) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D8BACu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D8BB8u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D8BC4u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D8BD4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D8BF0: daWmKinokoBase_c::create (vtable 0x80983BC8 + 0x8) */
static void kn_create(GM_CTX) {
    I2_FN(0x808D8BF0u);
    NV_R(31, R(3));
    BL(0x808D8C08u, hle_fn_2_16B5F0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14504);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D8C34u, hle_fn_2_16B940);
    R(3) = R(31);
    BL(0x808D8C3Cu, hle_fn_2_16B890);
    R(3) = 1;
}

/* 0x808D8C60: daWmKinokoBase_c::execute (vtable 0x80983BC8 + 0x20) */
static void kn_execute(GM_CTX) {
    I2_FN(0x808D8C60u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(3) - 24148));
    R(3) = R(31);
    BL(0x808D8C98u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) + 1716);
    R(0) = R(0) & 0xFFu;
    if (!(CMPU(R(3), R(0)) == 0 || (R(4) = gm_u32(R(30) + 388), CMPS(R(4), 0) < 0))) {
        R(3) = 0x80430000u;
        R(5) = R(30) + 172;
        R(3) = gm_u32(R(3) - 24180);
        BL(0x808D8CE8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    }
    R(12) = gm_u32(R(30) + 488);
    R(3) = R(30) + 488;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 544);
    R(3) = R(30) + 544;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 424);
    R(3) = R(30) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808D8D2Cu, hle_fn_2_16B890);
    R(3) = 1;
}

/* 0x808D8D50: daWmKinokoBase_c::(by use) virtual (vtable 0x80983BC8 + 0x7C) */
static void kn_vf7C(GM_CTX) {
}

/* 0x808D8D60: daWmKinokoBase_c::draw (vtable 0x80983BC8 + 0x2C) */
static void kn_draw(GM_CTX) {
    I2_FN(0x808D8D60u);
    { uint32_t ea_ = R(3) + 424; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8D7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808D8D90: daWmKinokoBase_c::doDelete (vtable 0x80983BC8 + 0x14) */
static void kn_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D8DA0: (by use) */
static void kn_16b5f0(GM_CTX) {
    I2_FN(0x808D8DA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(12) = gm_u32(R(3) + 96);
    NV_R(27, 0x80980000u);
    NV_R(28, 0x80940000u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 128);
    NV_R(27, (R(27) + 15168));
    NV_R(28, (R(28) - 14504));
    ctx->ctr = R(12);
    { ctx->lr = 0x808D8DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80370000u;
    R(3) = R(31) + 392;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    BL(0x808D8DFCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(29, 0x80430000u);
    R(4) = gm_u32(R(31) + 652);
    R(3) = gm_u32(R(29) - 24520);
    R(5) = R(27) + 88;
    R(3) = R(3) + 4;
    BL(0x808D8E14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 420, R(3));
    R(5) = R(27) + 88;
    R(4) = R(27) + 104;
    R(3) = gm_u32(R(29) - 24520);
    R(3) = R(3) + 4;
    BL(0x808D8E2Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 640, R(3));
    R(3) = R(31) + 420;
    R(4) = gm_u32(R(31) + 652);
    BL(0x808D8E3Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 424;
    R(4) = sp + 8;
    R(5) = R(31) + 392;
    R(6) = 96;
    R(7) = 1;
    R(8) = 0;
    BL(0x808D8E60u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    LFS(31, R(28) + 20);
    NV_R(25, (R(31) + 488));
    NV_R(24, (R(28) + 8));
    NV_R(23, 0);
    NV_R(26, 0);
    for (;;) {
        R(4) = gm_u32(R(31) + 648);
        R(3) = R(31) + 640;
        R(4) = gm_u32(R(4) + R(26));
        BL(0x808D8E84u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        NV_R(30, R(3));
        R(3) = R(25);
        R(4) = sp + 24;
        gm_set_u32(sp + 24, R(29));
        R(5) = sp + 20;
        R(6) = R(31) + 392;
        R(7) = 0;
        BL(0x808D8EA8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 16, R(30));
        R(3) = R(25);
        R(4) = R(31) + 424;
        R(5) = sp + 16;
        R(6) = gm_u32(R(24) + 0);
        BL(0x808D8EC0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(28) + 16);
        R(3) = R(25);
        BL(0x808D8ECCu, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(0, R(31) + 528);
        R(3) = R(25);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[31].d);
        BL(0x808D8EDCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(23, (R(23) + 1));
        NV_R(25, (R(25) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(23), 2);
        NV_R(24, (R(24) + 4));
        NV_R(26, (R(26) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    gm_set_u32(sp + 12, R(29));
    R(3) = R(31) + 600;
    R(4) = sp + 12;
    R(6) = R(31) + 392;
    R(5) = 8;
    R(7) = 0;
    BL(0x808D8F10u, hle_fn_80165520);
    LFS(1, R(28) + 20);
    R(3) = R(31) + 600;
    R(5) = R(31) + 488;
    R(4) = 0;
    BL(0x808D8F24u, hle_fn_801656C0);
    LFS(1, R(28) + 20);
    R(3) = R(31) + 600;
    R(5) = R(31) + 544;
    R(4) = 1;
    BL(0x808D8F38u, hle_fn_801656C0);
    LFS(1, R(28) + 20);
    R(3) = R(31) + 424;
    R(4) = R(31) + 600;
    BL(0x808D8F48u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 488;
    BL(0x808D8F50u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(3) = R(31) + 544;
    BL(0x808D8F58u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(3) = R(31) + 424;
    R(4) = R(31) + 488;
    R(5) = R(27) + 120;
    R(6) = 0;
    BL(0x808D8F6Cu, fn_800DF990);
    R(3) = R(31) + 424;
    R(4) = R(31) + 544;
    R(5) = R(27) + 128;
    R(6) = 0;
    BL(0x808D8F80u, fn_800DF990);
    R(3) = R(31);
    BL(0x808D8F88u, hle_fn_800FD8A0);
    if (!(CMPS(R(3), 0) == 0 || (R(3) = R(31), BL(0x808D8F98u, hle_fn_800FD8C0), CMPS(R(3), 0) != 0) || (R(3) = R(31), BL(0x808D8FA8u, hle_fn_800FD8E0), CMPS(R(3), 0) != 0))) {
        LFS(1, R(28) + 16);
        R(3) = R(31) + 488;
        BL(0x808D8FBCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    BL(0x808D8FC0u, hle_fn_800FD2E0);
    if (!(CMPS(R(3), 0) == 0 || (R(0) = gm_u32(R(31) + 4), R(3) = 0x809A0000u, R(3) = gm_u32(R(3) + 1716), R(0) = R(0) & 0xFFu, CMPU(R(3), R(0)) == 0))) {
        LFS(1, R(31) + 528);
        R(3) = R(31) + 488;
        LFS(0, R(28) + 20);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
        BL(0x808D8FF4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(3) = R(31) + 424;
    BL(0x808D8FFCu, hle_fn_800F2A20);
    R(3) = R(31) + 392;
    BL(0x808D9004u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x808D9030: daWmKinokoBase_c::(by use) virtual (vtable 0x80983BC8 + 0x80) */
static void kn_vf80(GM_CTX) {
}

/* 0x808D9040: (by use) */
static void kn_16b890(GM_CTX) {
    I2_FN(0x808D9040u);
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
    BL(0x808D908Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808D90B8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808D90C4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808D90D0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808D90DCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808D90F0: (by use) */
static void kn_16b940(GM_CTX) {
}

/* 0x808D9100: daWmKinokoBase_c::processCutsceneCommand (vtable 0x80983BC8 + 0x60) */
static void kn_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D9100u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14504));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 60) != 0) {
                if (CMPS(R(4), 97) == 0) {
                    R(0) = gm_u32(R(3) + 4);
                    R(4) = 0x809A0000u;
                    R(4) = gm_u32(R(4) + 1716);
                    R(0) = R(0) & 0xFFu;
                    if (!(CMPU(R(4), R(0)) != 0 || (BL(0x808D9258u, hle_fn_800FD8A0), CMPS(R(3), 0) != 0) || (R(0) = gm_u32(R(29) + 4), R(0) = rotl32(R(0), 16) & 0xFFFFu, CMPS(R(0), 0) == 0))) {
                        LFS(1, R(31) + 20);
                        R(3) = R(29) + 488;
                        BL(0x808D9278u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        LFS(1, R(31) + 16);
                        R(3) = R(29) + 488;
                        BL(0x808D9284u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                        NV_R(28, 1);
                        gm_set_u8(R(29) + 540, R(28));
                        LFS(1, R(31) + 20);
                        R(3) = R(29) + 544;
                        BL(0x808D9298u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        LFS(1, R(31) + 16);
                        R(3) = R(29) + 544;
                        BL(0x808D92A4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                        gm_set_u8(R(29) + 596, R(28));
                        R(4) = 0x80430000u;
                        R(3) = R(29);
                        gm_set_u8(R(29) + 292, R(28));
                        R(12) = gm_u32(R(29) + 96);
                        NV_R(28, gm_u32(R(4) - 23956));
                        R(12) = gm_u32(R(12) + 132);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D92C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(6) = R(3);
                        R(3) = R(28);
                        R(5) = R(29) + 424;
                        R(4) = 38;
                        R(7) = 0;
                        R(8) = 0;
                        BL(0x808D92E4u, hle_fn_80103310);
                        NV_R(31, 0x80430000u);
                        R(5) = R(29) + 172;
                        R(3) = gm_u32(R(31) - 23940);
                        R(4) = 37;
                        R(6) = 1;
                        BL(0x808D92FCu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        R(3) = gm_u32(R(31) - 23940);
                        R(5) = R(29) + 172;
                        R(4) = 31;
                        R(6) = 1;
                        BL(0x808D9310u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                        R(0) = 60;
                        gm_set_u32(R(29) + 644, R(0));
                    } else {
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D9330u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                BL(0x808D9154u, hle_fn_800FD2E0);
                if ((CMPS(R(3), 0) == 0 || !((R(0) = gm_u32(R(29) + 4), R(3) = 0x809A0000u, R(3) = gm_u32(R(3) + 1716), R(0) = R(0) & 0xFFu, CMPU(R(3), R(0)) != 0))) && !((R(3) = R(29), BL(0x808D917Cu, hle_fn_800FD920), CMPS(R(3), 0) == 0))) {
                    NV_R(28, 1);
                    gm_set_u8(R(29) + 540, R(28));
                    LFS(1, R(31) + 24);
                    R(3) = R(29) + 488;
                    BL(0x808D9198u, hle_setUpdateRate__Q23m3d6banm_cFf);
                    LFS(1, R(29) + 528);
                    R(3) = R(29) + 488;
                    LFS(0, R(31) + 20);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                    BL(0x808D91ACu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = gm_u32(R(29) + 4);
                    R(3) = 0x809A0000u;
                    R(3) = gm_u32(R(3) + 1716);
                    R(0) = R(0) & 0xFFu;
                    if (CMPU(R(3), R(0)) == 0) {
                        gm_set_u8(R(29) + 596, R(28));
                        R(3) = R(29) + 544;
                        LFS(1, R(31) + 24);
                        BL(0x808D91D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        LFS(1, R(29) + 584);
                        R(3) = R(29) + 544;
                        LFS(0, R(31) + 20);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                        BL(0x808D91E8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    }
                    R(12) = gm_u32(R(29) + 96);
                    R(4) = 0x80430000u;
                    R(3) = R(29);
                    NV_R(28, gm_u32(R(4) - 23956));
                    R(12) = gm_u32(R(12) + 132);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808D9204u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(6) = R(3);
                    R(3) = R(28);
                    R(5) = R(29) + 424;
                    R(4) = 38;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x808D9220u, hle_fn_80103310);
                    R(3) = 0x80430000u;
                    R(5) = R(29) + 172;
                    R(3) = gm_u32(R(3) - 23940);
                    R(4) = 38;
                    R(6) = 1;
                    BL(0x808D9238u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                }
            }
        }
        if (CMPS(R(30), 3) != 0) {
            if (CMPS(R(30), 97) != 0) {
                if (CMPS(R(30), 60) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(29) + 313, R(0));
                } else {
                    R(3) = R(29);
                    BL(0x808D93ACu, hle_fn_800FD920);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(29) + 488;
                        BL(0x808D93BCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u32(R(29) + 4);
                            R(3) = 0x809A0000u;
                            R(3) = gm_u32(R(3) + 1716);
                            R(0) = R(0) & 0xFFu;
                            if (CMPU(R(3), R(0)) == 0) {
                                R(0) = 0;
                                gm_set_u8(R(29) + 292, R(0));
                                BL(0x808D93E8u, hle_fn_800FB340);
                                BL(0x808D93ECu, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
                                R(4) = 0x80430000u;
                                R(0) = R(3) & 0xFFu;
                                R(4) = gm_u32(R(4) - 24708);
                                R(3) = 0;
                                gm_set_u32(R(4) + 92, R(0));
                                BL(0x808D9404u, hle_fn_800FB380);
                            }
                            R(0) = 1;
                            gm_set_u8(R(29) + 313, R(0));
                        }
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(29) + 313, R(0));
                    }
                }
            } else {
                R(3) = R(29) + 488;
                BL(0x808D936Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(29) + 644);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(29) + 644, R(0));
                    } else {
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808D93A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        } else {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D9360u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808D9450: daWmKinokoBase_c::(by use) virtual (vtable 0x80983BC8 + 0x84) */
static void kn_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 15608;
}

/* 0x808D9460: daWmKinokoBase_c::(by use) virtual (vtable 0x80983BC8 + 0x78) */
static void kn_vf78(GM_CTX) {
}

/* 0x808D9470: the unit's static init */
static void kn_sinit(GM_CTX) {
    I2_FN(0x808D9470u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14504;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 28);
    R(6) = R(6) + 15184;
    LFS(1, R(5) + 32);
    LFS(0, R(5) + 36);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 27392;
    R(5) = R(5) + 1704;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D94D4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1716, R(0));
}

/* 0x808D9500: the unit's static destroy */
static void kn_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 15184;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D9520: daWmKinokoRed_c build (profile WM_KINOKO_RED, 635): new daWmKinokoRed_c */
static void kr_build(GM_CTX) {
    I2_FN(0x808D9520u);
    R(3) = 656;
    BL(0x808D9534u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D9540u, hle_fn_2_16BDA0);
    }
}

/* 0x808D9550: daWmKinokoRed_c::daWmKinokoRed_c() */
static void kr_ctor(GM_CTX) {
    I2_FN(0x808D9550u);
    NV_R(31, R(3));
    BL(0x808D9568u, hle_fn_2_16B2D0);
    R(4) = 0x80980000u;
    R(3) = R(31);
    R(4) = R(4) + 15728;
    gm_set_u32(R(31) + 96, R(4));
}

/* 0x808D9590: daWmKinokoRed_c::dtor (vtable 0x80983D70 + 0x48) */
static void kr_dtor(GM_CTX) {
    I2_FN(0x808D9590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2) || (R(4) = 0, BL(0x808D95BCu, hle_fn_2_16B380), CMPS(R(31), 0) <= 0))) {
        R(3) = R(30);
        BL(0x808D95CCu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808D95F0: daWmKinokoRed_c::(by use) virtual (vtable 0x80983D70 + 0x7C) */
static void kr_vf7C(GM_CTX) {
}

/* 0x808D9600: daWmKinokoRed_c::(by use) virtual (vtable 0x80983D70 + 0x78) */
static void kr_vf78(GM_CTX) {
}

/* 0x808D9610: daWmKinokoRed_c::(by use) virtual (vtable 0x80983D70 + 0x80) */
static void kr_vf80(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 15712;
    gm_set_u32(R(3) + 648, R(5));
    R(0) = gm_u32(R(4) + 15720);
    gm_set_u32(R(3) + 652, R(0));
}

/* 0x808D9630: daWmKinokoRed_c::(by use) virtual (vtable 0x80983D70 + 0x84) */
static void kr_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 15864;
}

/* 0x808D9640: the unit's static init */
static void kr_sinit(GM_CTX) {
    I2_FN(0x808D9640u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14464;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 0);
    R(6) = R(6) + 15648;
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 26928;
    R(5) = R(5) + 1720;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D96A4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1732, R(0));
}

/* 0x808D96D0: the unit's static destroy */
static void kr_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 15648;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D96F0: daWmKinokoStar_c build (profile WM_KINOKO_STAR, 637): new daWmKinokoStar_c */
static void ks_build(GM_CTX) {
    I2_FN(0x808D96F0u);
    R(3) = 660;
    BL(0x808D9704u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D9710u, hle_fn_2_16BF70);
    }
}

/* 0x808D9720: daWmKinokoStar_c::daWmKinokoStar_c() */
static void ks_ctor(GM_CTX) {
    I2_FN(0x808D9720u);
    NV_R(31, R(3));
    BL(0x808D9738u, hle_fn_2_16B2D0);
    R(3) = 0x80980000u;
    R(0) = 0;
    R(3) = R(3) + 15992;
    gm_set_u32(R(31) + 96, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 656, R(0));
}

/* 0x808D9770: daWmKinokoStar_c::dtor (vtable 0x80983E78 + 0x48) */
static void ks_dtor(GM_CTX) {
    I2_FN(0x808D9770u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2) || (R(4) = 0, BL(0x808D979Cu, hle_fn_2_16B380), CMPS(R(31), 0) <= 0))) {
        R(3) = R(30);
        BL(0x808D97ACu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808D97D0: daWmKinokoStar_c::(by use) virtual (vtable 0x80983E78 + 0x7C) */
static void ks_vf7C(GM_CTX) {
}

/* 0x808D97E0: daWmKinokoStar_c::(by use) virtual (vtable 0x80983E78 + 0x78) */
static void ks_vf78(GM_CTX) {
}

/* 0x808D97F0: daWmKinokoStar_c::(by use) virtual (vtable 0x80983E78 + 0x80) */
static void ks_vf80(GM_CTX) {
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(5) = R(5) + 15976;
    gm_set_u32(R(3) + 648, R(5));
    R(0) = gm_u32(R(4) + 15984);
    gm_set_u32(R(3) + 652, R(0));
}

/* 0x808D9810: daWmKinokoStar_c::(by use) virtual (vtable 0x80983E78 + 0x84) */
static void ks_vf84(GM_CTX) {
    R(3) = 0x80980000u;
    R(3) = R(3) + 16128;
}

/* 0x808D9820: the unit's static init */
static void ks_sinit(GM_CTX) {
    I2_FN(0x808D9820u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14448;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 0);
    R(6) = R(6) + 15912;
    LFS(1, R(5) + 4);
    LFS(0, R(5) + 8);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 26448;
    R(5) = R(5) + 1736;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808D9884u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1748, R(0));
}

/* 0x808D98B0: the unit's static destroy */
static void ks_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 15912;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808D98D0: daWmKinopio_c build (profile WM_KINOPIO, 682): new daWmKinopio_c */
static void kp_build(GM_CTX) {
    I2_FN(0x808D98D0u);
    R(3) = 444;
    BL(0x808D98E4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808D98F0u, hle_fn_2_16C150);
    }
}

/* 0x808D9900: daWmKinopio_c::daWmKinopio_c() */
static void kp_ctor(GM_CTX) {
    I2_FN(0x808D9900u);
    NV_R(31, R(3));
    BL(0x808D9918u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31);
    R(4) = R(4) + 16376;
    gm_set_u32(R(31) + 96, R(4));
}

/* 0x808D9940: daWmKinopio_c::dtor (vtable 0x80983FF8 + 0x48) */
static void kp_dtor(GM_CTX) {
    I2_FN(0x808D9940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 392);
        R(4) = 0x80980000u;
        R(4) = R(4) + 16376;
        gm_set_u32(R(3) + 96, R(4));
        if (!(CMPS(R(0), 0) == 0 || CR_BIT(ctx, 2))) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808D9998u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808D99ACu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808D99B8u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808D99C4u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808D99D4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808D99F0: daWmKinopio_c::create (vtable 0x80983FF8 + 0x8) */
static void kp_create(GM_CTX) {
    I2_FN(0x808D99F0u);
    NV_R(31, R(3));
    BL(0x808D9A08u, hle_fn_2_16C3C0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14404);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808D9A34u, hle_fn_2_16C460);
    R(3) = R(31);
    BL(0x808D9A3Cu, hle_fn_2_16C500);
    R(4) = 0x80940000u;
    R(3) = 1;
    LFS(0, R(4) - 14400);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
}

/* 0x808D9A70: daWmKinopio_c::execute (vtable 0x80983FF8 + 0x20) */
static void kp_execute(GM_CTX) {
    I2_FN(0x808D9A70u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) - 24148));
    R(3) = R(31);
    BL(0x808D9A98u, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808D9AA8u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808D9AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 400);
        R(4) = 0x80940000u;
        R(4) = R(4) - 14396;
        R(3) = R(30);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808D9AE4u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(3) = R(30);
    BL(0x808D9AF0u, hle_fn_2_16D020);
    R(3) = R(30);
    BL(0x808D9AF8u, hle_fn_2_16C460);
    R(3) = 1;
}

/* 0x808D9B20: daWmKinopio_c::draw (vtable 0x80983FF8 + 0x2C) */
static void kp_draw(GM_CTX) {
    I2_FN(0x808D9B20u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 392);
    BL(0x808D9B3Cu, hle_draw__11dPyMdlMng_cFv);
    R(3) = R(31);
    R(4) = 1;
    BL(0x808D9B48u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808D9B60: daWmKinopio_c::doDelete (vtable 0x80983FF8 + 0x14) */
static void kp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808D9B70: (by use) */
static void kp_16c3c0(GM_CTX) {
    I2_FN(0x808D9B70u);
    NV_R(31, R(3));
    R(3) = 12;
    BL(0x808D9B8Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 4;
        BL(0x808D9B9Cu, __ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e_800D6CC0);
    }
    gm_set_u32(R(31) + 392, R(3));
    R(4) = 1;
    R(5) = 1;
    R(6) = 1;
    BL(0x808D9BB0u, create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e_800D6DF0);
    R(4) = 0x80980000u;
    R(5) = 0x80980000u;
    R(4) = R(4) + 16220;
    R(3) = R(31);
    R(6) = R(4);
    R(5) = R(5) + 16240;
    R(7) = 1;
    BL(0x808D9BD0u, hle_fn_800F6710);
    R(3) = R(31);
    BL(0x808D9BD8u, hle_fn_2_16D160);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(3) = 655;
        R(5) = 0x10000u;
        R(6) = 0;
        R(7) = 0;
        BL(0x808D9BF8u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 440, R(3));
    }
}

/* 0x808D9C10: (by use) */
static void kp_16c460(GM_CTX) {
    I2_FN(0x808D9C10u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, R(5) - 14384);
    NV_R(31, R(3));
    LFS(2, R(4) - 14380);
    BL(0x808D9C38u, hle_fn_800F6910);
    LFS(0, R(31) + 180);
    R(4) = sp + 28;
    LFS(1, R(31) + 176);
    R(5) = sp + 8;
    LFS(2, R(31) + 172);
    R(6) = sp + 16;
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(0, R(31) + 228);
    LFS(1, R(31) + 224);
    LFS(2, R(31) + 220);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    gm_set_u16(sp + 8, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    gm_set_u16(sp + 10, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(sp + 12, R(0));
    R(3) = gm_u32(R(31) + 392);
    BL(0x808D9C94u, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
    R(3) = gm_u32(R(31) + 392);
    BL(0x808D9C9Cu, hle_play__11dPyMdlMng_cFv);
}

/* 0x808D9CB0: (by use) */
static void kp_16c500(GM_CTX) {
    I2_FN(0x808D9CB0u);
    R(4) = 0x80370000u;
    R(6) = 0x80940000u;
    R(6) = R(6) - 14432;
    LFS(1, R(6) + 60);
    R(5) = R(4) + 32200;
    NV_R(31, R(3));
    ctx->f[2].u = ctx->f[1].u;
    LFS(0, R(4) + 32200);
    R(4) = 4;
    STFS(R(3) + 172, 0);
    LFS(0, R(5) + 4);
    STFS(R(3) + 176, 0);
    LFS(0, R(6) + 56);
    LFS(3, R(5) + 8);
    STFS(R(3) + 180, 3);
    R(5) = gm_u32(R(3) + 392);
    STFS(R(3) + 172, 0);
    LFS(3, R(6) + 64);
    R(3) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808D9D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(31) + 436, R(0));
    R(3) = R(31);
    BL(0x808D9D2Cu, hle_fn_2_16C590);
}

/* 0x808D9D40: (by use) */
static void kp_16c590(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 400, R(0));
}

/* 0x808D9D50: (by use) a state (the member pointer at 0x8093C7C4) */
static void kp_state0(GM_CTX) {
}

/* 0x808D9D60: daWmKinopio_c::processCutsceneCommand (vtable 0x80983FF8 + 0x60) */
static void kp_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808D9D60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(29, 0x80940000u);
    NV_R(31, R(3));
    NV_R(27, R(4));
    NV_R(29, (R(29) - 14432));
    if (!(CR_BIT(ctx, 2))) {
        if (!(CMPS(R(5), 0) == 0 || CMPS(R(4), 112) != 0)) {
            LFS(0, R(29) + 68);
            R(4) = sp + 128;
            STFS(R(3) + 268, 0);
            LFS(0, R(29) + 64);
            LFS(1, R(29) + 72);
            STFS(sp + 128, 1);
            STFS(sp + 132, 0);
            STFS(sp + 136, 0);
            BL(0x808D9DD0u, hle_fn_800F6410);
            R(3) = R(31);
            BL(0x808D9DD8u, hle_fn_2_16D160);
            if (CMPS(R(3), 0) == 0) {
                NV_R(30, 0x80430000u);
                R(5) = 0x80980000u;
                LFS(31, R(29) + 52);
                R(3) = sp + 92;
                R(4) = gm_u32(R(30) - 24180);
                R(5) = R(5) + 16256;
                BL(0x808D9DFCu, hle_fn_80100270);
                R(4) = sp + 92;
                R(5) = 0x80980000u;
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                NV_R(28, (sp + 104));
                LFS(30, R(29) + 76);
                R(3) = sp + 68;
                { double a_ = frsp(ctx->f[0].d * ctx->f[31].d), b_ = frsp(ctx->ps1[0] * ctx->f[31].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(4) + 8; psq_l(ctx, base, 0, ea_, 1, 0); }
                R(4) = gm_u32(R(30) - 24180);
                R(5) = R(5) + 16264;
                { uint32_t ea_ = R(28) + 0; psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[31].d), b_ = frsp(ctx->ps1[0] * ctx->f[31].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(28) + 8; psq_st(ctx, base, 1, ea_, 1, 0); }
                BL(0x808D9E34u, hle_fn_80100270);
                R(4) = sp + 68;
                R(3) = sp + 80;
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                R(5) = sp + 116;
                { uint32_t ea_ = R(28) + 0; psq_l(ctx, base, 2, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[30].d), b_ = frsp(ctx->ps1[0] * ctx->f[30].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(4) + 8; psq_l(ctx, base, 0, ea_, 1, 0); }
                { uint32_t ea_ = R(3) + 0; psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[30].d), b_ = frsp(ctx->ps1[0] * ctx->f[30].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                { uint32_t ea_ = R(3) + 8; psq_st(ctx, base, 1, ea_, 1, 0); }
                { double a_ = frsp(ctx->f[2].d + ctx->f[0].d), b_ = frsp(ctx->ps1[2] + ctx->ps1[0]); ctx->f[0].d = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = R(28) + 8; psq_l(ctx, base, 2, ea_, 1, 0); }
                { uint32_t ea_ = R(5) + 0; psq_st(ctx, base, 0, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[2].d + ctx->f[1].d), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); ctx->f[0].d = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = R(5) + 8; psq_st(ctx, base, 0, ea_, 1, 0); }
                LFS(2, sp + 116);
                LFS(1, sp + 120);
                LFS(0, sp + 124);
                STFS(R(31) + 412, 2);
                STFS(R(31) + 416, 1);
                STFS(R(31) + 420, 0);
            } else {
                NV_R(30, 0x80430000u);
                R(5) = 0x80980000u;
                LFS(30, R(29) + 80);
                R(3) = sp + 32;
                R(4) = gm_u32(R(30) - 24180);
                R(5) = R(5) + 16256;
                BL(0x808D9EACu, hle_fn_80100270);
                R(4) = sp + 32;
                R(5) = 0x80980000u;
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                NV_R(28, (sp + 44));
                LFS(31, R(29) + 84);
                R(3) = sp + 8;
                { double a_ = frsp(ctx->f[0].d * ctx->f[30].d), b_ = frsp(ctx->ps1[0] * ctx->f[30].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(4) + 8; psq_l(ctx, base, 0, ea_, 1, 0); }
                R(4) = gm_u32(R(30) - 24180);
                R(5) = R(5) + 16264;
                { uint32_t ea_ = R(28) + 0; psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[30].d), b_ = frsp(ctx->ps1[0] * ctx->f[30].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(28) + 8; psq_st(ctx, base, 1, ea_, 1, 0); }
                BL(0x808D9EE4u, hle_fn_80100270);
                R(4) = sp + 8;
                R(3) = sp + 20;
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                R(5) = sp + 56;
                { uint32_t ea_ = R(28) + 0; psq_l(ctx, base, 2, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[31].d), b_ = frsp(ctx->ps1[0] * ctx->f[31].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(4) + 8; psq_l(ctx, base, 0, ea_, 1, 0); }
                { uint32_t ea_ = R(3) + 0; psq_st(ctx, base, 1, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[0].d * ctx->f[31].d), b_ = frsp(ctx->ps1[0] * ctx->f[31].d); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                { uint32_t ea_ = R(3) + 8; psq_st(ctx, base, 1, ea_, 1, 0); }
                { double a_ = frsp(ctx->f[2].d + ctx->f[0].d), b_ = frsp(ctx->ps1[2] + ctx->ps1[0]); ctx->f[0].d = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = R(28) + 8; psq_l(ctx, base, 2, ea_, 1, 0); }
                { uint32_t ea_ = R(5) + 0; psq_st(ctx, base, 0, ea_, 0, 0); }
                { double a_ = frsp(ctx->f[2].d + ctx->f[1].d), b_ = frsp(ctx->ps1[2] + ctx->ps1[1]); ctx->f[0].d = a_; ctx->ps1[0] = b_; }
                { uint32_t ea_ = R(5) + 8; psq_st(ctx, base, 0, ea_, 1, 0); }
                LFS(2, sp + 56);
                LFS(1, sp + 60);
                LFS(0, sp + 64);
                STFS(R(31) + 412, 2);
                STFS(R(31) + 416, 1);
                STFS(R(31) + 420, 0);
            }
            R(3) = 0;
            R(0) = 15;
            gm_set_u32(R(31) + 424, R(3));
            gm_set_u32(R(31) + 408, R(0));
        }
        if (CMPS(R(27), 112) == 0) {
            R(3) = R(31);
            BL(0x808D9F5Cu, hle_fn_2_16C7E0);
        } else {
            R(0) = 1;
            gm_set_u8(R(31) + 313, R(0));
        }
    }
    R(11) = sp + 176;
}

/* 0x808D9F90: (by use) */
static void kp_16c7e0(GM_CTX) {
    I2_FN(0x808D9F90u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14432));
    NV_R(30, R(3));
    BL(0x808D9FBCu, fn_8006CC00);
    R(3) = R(30);
    BL(0x808D9FC4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(30) + 392);
    R(3) = gm_u32(R(3) + 4);
    BL(0x808D9FD0u, hle_isFootStepTiming__12dPyMdlBase_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 392);
        R(7) = 0x80430000u;
        LFS(1, R(30) + 268);
        R(4) = 16;
        R(6) = gm_u32(R(3) + 4);
        R(5) = 2;
        R(3) = gm_u32(R(7) - 23940);
        R(6) = gm_u8(R(6) + 338);
        BL(0x808D9FFCu, hle_fn_80105060);
    }
    R(0) = gm_u32(R(30) + 424);
    if (CMPU(R(0), 0x13u) <= 0) {
        R(3) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 16292;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x808DA020u:
            LFS(1, R(30) + 412);
            LFS(0, R(31) + 0);
            LFS(2, R(30) + 172);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(3) = 15;
                R(0) = 0x43300000u;
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 76, R(3));
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[2].d);
                LFS(1, R(31) + 88);
                gm_set_u32(sp + 72, R(0));
                R(4) = 2;
                { uint32_t ea_ = R(31) + 112; ctx->f[5].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 72; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[2].d);
                gm_set_u32(sp + 84, R(3));
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[5].d);
                R(3) = gm_u32(R(30) + 392);
                gm_set_u32(sp + 80, R(0));
                LFS(1, R(31) + 92);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d / ctx->f[0].d);
                { uint32_t ea_ = sp + 80; ctx->f[0].u = ld64(base, ea_); }
                LFS(2, R(31) + 60);
                LFS(3, R(31) + 64);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[5].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d / ctx->f[0].d);
                STFS(R(30) + 404, 0);
                R(3) = gm_u32(R(3) + 4);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA0A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(30) + 392);
                R(3) = gm_u32(R(3) + 4);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA0C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = 0x80430000u;
                R(5) = R(3);
                R(6) = 0x80980000u;
                R(3) = gm_u32(R(4) - 23956);
                R(6) = R(6) + 16272;
                R(4) = 2;
                R(7) = 0;
                R(8) = 0;
                BL(0x808DA0E4u, hle_fn_80103410);
                R(0) = 1;
                gm_set_u32(R(30) + 432, R(3));
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA0F4u:
            LFS(1, R(30) + 268);
            LFS(0, R(30) + 404);
            R(3) = gm_u32(R(30) + 408);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            STFS(R(30) + 268, 0);
            if (CR_BIT(ctx, 1)) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            } else {
                LFS(3, R(31) + 64);
                R(4) = 171;
                STFS(R(30) + 268, 3);
                R(3) = gm_u32(R(30) + 392);
                LFS(1, R(31) + 72);
                R(3) = gm_u32(R(3) + 4);
                LFS(2, R(31) + 60);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA148u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 10;
                R(5) = 2;
                R(0) = 0;
                gm_set_u32(R(30) + 408, R(3));
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(30) + 432);
                gm_set_u32(R(30) + 424, R(5));
                gm_set_u32(R(30) + 428, R(0));
                R(3) = gm_u32(R(3) - 23956);
                BL(0x808DA170u, hle_endEffect__18dWmEffectManager_cFi);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 53;
                R(6) = 1;
                BL(0x808DA188u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            break;
        case 0x808DA18Cu:
            R(0) = gm_u32(R(30) + 428);
            if (CMPS(R(0), 1) > 0) {
                R(0) = 180;
                gm_set_u32(R(30) + 408, R(0));
                R(3) = 0x809A0000u;
                R(4) = 1;
                R(5) = gm_u32(R(3) + 9112);
                R(3) = 13;
                R(0) = 4;
                gm_set_u8(R(5) + 1348, R(4));
                gm_set_u8(R(5) + 1350, R(4));
                gm_set_u32(R(5) + 1372, R(3));
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA1C8u:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            } else {
                R(3) = 120;
                R(0) = 5;
                gm_set_u32(R(30) + 408, R(3));
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA1F4u:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            }
            R(0) = gm_u32(R(30) + 408);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = 0x80430000u;
                R(0) = gm_u32(R(4) - 23452);
                R(3) = gm_u32(R(3) - 24752);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                R(3) = gm_u32(R(3) + 4);
                R(0) = gm_u32(R(3) + 28);
                R(0) = R(0) & 0x900u;
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
            }
            NV_R(29, 0x809A0000u);
            NV_R(31, 1);
            R(3) = gm_u32(R(29) + 9112);
            gm_set_u8(R(3) + 1349, R(31));
            BL(0x808DA250u, hle_CheckIfSinglePlayer);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(29) + 9112);
                R(3) = gm_u32(R(4) + 1336);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u8(R(3) + 593, R(31));
                    gm_set_u32(R(3) + 596, R(31));
                }
                R(0) = 1;
                gm_set_u8(R(4) + 1357, R(0));
            } else {
                R(4) = gm_u32(R(29) + 9112);
                R(3) = gm_u32(R(4) + 1336);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u8(R(3) + 593, R(31));
                    gm_set_u32(R(3) + 596, R(31));
                }
                R(0) = 1;
                gm_set_u8(R(4) + 1357, R(0));
            }
            R(0) = 6;
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA2A8u:
            NV_R(29, 0x809A0000u);
            R(3) = gm_u32(R(29) + 9112);
            R(0) = gm_u8(R(3) + 1357);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 180;
                gm_set_u32(R(30) + 408, R(0));
                R(3) = gm_u32(R(30) + 392);
                R(4) = 0;
                LFS(1, R(31) + 72);
                R(3) = gm_u32(R(3) + 4);
                LFS(2, R(31) + 96);
                R(12) = gm_u32(R(3) + 0);
                LFS(3, R(31) + 64);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA2ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(5) = gm_u32(R(29) + 9112);
                R(4) = 1;
                R(3) = 14;
                R(0) = 7;
                gm_set_u8(R(5) + 1348, R(4));
                gm_set_u8(R(5) + 1350, R(4));
                gm_set_u32(R(5) + 1372, R(3));
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA310u:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            } else {
                R(4) = 120;
                R(3) = 8;
                R(0) = 0;
                gm_set_u32(R(30) + 408, R(4));
                gm_set_u32(R(30) + 424, R(3));
                gm_set_u32(R(30) + 428, R(0));
            }
            break;
        case 0x808DA344u:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            }
            R(0) = gm_u32(R(30) + 408);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 0x80430000u;
                R(3) = 0x80430000u;
                R(0) = gm_u32(R(4) - 23452);
                R(3) = gm_u32(R(3) - 24752);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                R(3) = gm_u32(R(3) + 4);
                R(0) = gm_u32(R(3) + 28);
                R(0) = R(0) & 0x900u;
                if (CMPS(R(0), 0) == 0) {
                    return;
                }
            }
            R(3) = 0x809A0000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) + 9112);
            R(0) = 9;
            gm_set_u8(R(3) + 1349, R(4));
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA3A8u:
            R(3) = 30;
            R(0) = 10;
            gm_set_u32(R(30) + 408, R(3));
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA3BCu:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            } else {
                R(0) = gm_u32(R(30) + 440);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 17;
                    gm_set_u32(R(30) + 424, R(0));
                } else {
                    LFS(0, R(31) + 64);
                    R(3) = R(30);
                    LFS(1, R(31) + 100);
                    R(4) = sp + 44;
                    STFS(sp + 44, 1);
                    STFS(sp + 48, 0);
                    STFS(sp + 52, 0);
                    BL(0x808DA40Cu, hle_fn_800F6410);
                    LFS(0, R(31) + 104);
                    R(4) = 2;
                    STFS(R(30) + 268, 0);
                    R(3) = gm_u32(R(30) + 392);
                    LFS(1, R(31) + 92);
                    R(3) = gm_u32(R(3) + 4);
                    LFS(2, R(31) + 60);
                    R(12) = gm_u32(R(3) + 0);
                    LFS(3, R(31) + 64);
                    R(12) = gm_u32(R(12) + 92);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DA43Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 392);
                    R(3) = gm_u32(R(3) + 4);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DA454u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = 0x80430000u;
                    R(5) = R(3);
                    R(6) = 0x80980000u;
                    R(3) = gm_u32(R(4) - 23956);
                    R(6) = R(6) + 16272;
                    R(4) = 2;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x808DA478u, hle_fn_80103410);
                    R(0) = 11;
                    gm_set_u32(R(30) + 432, R(3));
                    gm_set_u32(R(30) + 424, R(0));
                }
            }
            break;
        case 0x808DA488u:
            LFS(1, R(30) + 172);
            LFS(0, R(31) + 56);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(3) = R(30);
                BL(0x808DA4A0u, hle_fn_800F6CB0);
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(30) + 432);
                R(3) = gm_u32(R(3) - 23956);
                BL(0x808DA4B0u, hle_endEffect__18dWmEffectManager_cFi);
                R(3) = gm_u32(R(30) + 392);
                R(4) = 0;
                LFS(2, R(31) + 64);
                R(3) = gm_u32(R(3) + 4);
                ctx->f[3].u = ctx->f[2].u;
                LFS(1, R(31) + 72);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA4D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(30);
                BL(0x808DA4E0u, hle_fn_2_16D160);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 14;
                    gm_set_u32(R(30) + 424, R(0));
                } else {
                    R(0) = 19;
                    gm_set_u32(R(30) + 424, R(0));
                }
            }
            break;
        case 0x808DA500u:
            NV_R(29, 0x80430000u);
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(29) - 24180);
            R(4) = sp + 56;
            NV_R(28, gm_u32(R(3) - 23932));
            R(0) = gm_u32(R(5) + 13196);
            R(0) = (uint32_t)((int32_t)R(0) * 3064);
            R(3) = R(5) + R(0);
            R(3) = R(3) + 416;
            BL(0x808DA528u, fn_800F1160);
            R(3) = 0x80980000u;
            R(4) = gm_u32(R(29) - 24180);
            R(5) = gm_u32(R(3) + 16204);
            R(3) = sp + 32;
            BL(0x808DA53Cu, hle_fn_80100270);
            LFS(0, sp + 32);
            R(3) = R(31) + 0;
            STFS(R(30) + 412, 0);
            R(4) = R(3) + 16;
            R(7) = 2;
            R(6) = R(30) + 412;
            LFS(0, sp + 36);
            R(5) = 0;
            STFS(R(30) + 416, 0);
            R(3) = 60;
            R(0) = 13;
            LFS(0, sp + 40);
            STFS(R(30) + 420, 0);
            LFS(0, sp + 60);
            STFS(R(30) + 416, 0);
            LFS(0, sp + 64);
            STFS(R(30) + 420, 0);
            gm_set_u32(R(28) + 1540, R(7));
            gm_set_u32(R(28) + 1524, R(6));
            gm_set_u32(R(28) + 1520, R(5));
            gm_set_u8(R(28) + 1572, R(5));
            gm_set_u32(R(28) + 1544, R(5));
            gm_set_u32(R(28) + 1820, R(4));
            gm_set_u32(R(30) + 408, R(3));
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA5A4u:
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23932);
            R(0) = gm_u32(R(3) + 1524);
            if (CMPS(R(0), 0) == 0) {
                R(3) = gm_u32(R(30) + 408);
                if (CMPS(R(3), 0) > 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(30) + 408, R(0));
                } else {
                    R(0) = 14;
                    gm_set_u32(R(30) + 424, R(0));
                }
            }
            break;
        case 0x808DA5DCu:
            BL(0x808DA5E0u, hle_fn_800FCA00);
            R(3) = 679;
            R(4) = 0;
            BL(0x808DA5ECu, hle_search__7fBase_cF6ActorsP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!(CR_BIT(ctx, 2))) {
                R(3) = 0x80430000u;
                R(4) = 0x80980000u;
                R(3) = gm_u32(R(3) - 24180);
                R(5) = 0;
                R(4) = gm_u32(R(4) + 16204);
                BL(0x808DA610u, hle_fn_80100530);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(3) + 12);
                } else {
                    R(0) = 0;
                }
                gm_set_u32(R(28) + 388, R(0));
                R(4) = 0x80430000u;
                R(5) = 0x80980000u;
                R(3) = sp + 20;
                R(4) = gm_u32(R(4) - 24180);
                R(5) = gm_u32(R(5) + 16204);
                BL(0x808DA640u, hle_fn_80100270);
                LFS(0, sp + 28);
                LFS(1, sp + 24);
                LFS(2, sp + 20);
                STFS(R(28) + 172, 2);
                STFS(R(28) + 176, 1);
                STFS(sp + 8, 2);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                STFS(R(28) + 180, 0);
            }
            BL(0x808DA668u, hle_fn_2_16AE40);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24160);
            BL(0x808DA674u, hle_fn_2_1998B0);
            R(3) = 60;
            R(0) = 15;
            gm_set_u32(R(30) + 408, R(3));
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA688u:
            R(3) = gm_u32(R(30) + 408);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 408, R(0));
            } else {
                R(0) = 19;
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA6ACu:
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23932);
            R(0) = gm_u32(R(3) + 1524);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 19;
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA6CCu:
            R(3) = gm_u32(R(30) + 440);
            BL(0x808DA6D4u, hle_fn_2_1928F0);
            R(0) = 18;
            gm_set_u32(R(30) + 424, R(0));
            break;
        case 0x808DA6E0u:
            R(0) = gm_u8(R(30) + 436);
            if (!(CMPS(R(0), 0) != 0 || (R(3) = gm_u32(R(30) + 440), LFS(0, R(30) + 172), LFS(1, R(3) + 172), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), !CR_BIT(ctx, 2)))) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 103;
                R(6) = 1;
                BL(0x808DA71Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(0) = 1;
                gm_set_u8(R(30) + 436, R(0));
            }
            R(0) = gm_u8(R(30) + 436);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(30) + 392);
                R(4) = 84;
                LFS(1, R(31) + 60);
                R(3) = gm_u32(R(3) + 4);
                ctx->f[2].u = ctx->f[1].u;
                LFS(3, R(31) + 64);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DA758u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = gm_u32(R(30) + 440);
                LFS(0, R(31) + 96);
                LFS(1, R(3) + 172);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                STFS(R(30) + 172, 0);
            }
            R(3) = gm_u32(R(30) + 440);
            BL(0x808DA774u, hle_fn_2_192900);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                R(0) = 14;
                gm_set_u8(R(30) + 292, R(3));
                gm_set_u32(R(30) + 424, R(0));
            }
            break;
        case 0x808DA790u:
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DA7A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x808DA7A4u:
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
}

/* 0x808DA7D0: (by use) */
static void kp_16d020(GM_CTX) {
    I2_FN(0x808DA7D0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 424);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x7u) <= 0) {
        R(3) = gm_u32(R(3) + 392);
        R(3) = gm_u32(R(3) + 4);
        LFS(31, R(3) + 80);
        R(3) = R(3) + 40;
        BL(0x808DA810u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80940000u;
        LFS(0, R(3) - 14360);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) {
            R(4) = gm_u32(R(31) + 392);
            R(3) = 0x80940000u;
            LFS(1, R(3) - 14368);
            R(3) = gm_u32(R(4) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 132);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DA844u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 428);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 428, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 428);
    if (CMPS(R(0), 1000) > 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 428, R(0));
    }
}

/* 0x808DA880: (by use) */
static void kp_16d0d0(GM_CTX) {
    I2_FN(0x808DA880u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    NV_R(31, R(5));
    R(5) = sp + 8;
    NV_R(30, R(3));
    R(3) = gm_u32(R(6) - 24180);
    BL(0x808DA8ACu, hle_fn_801006E0);
    R(3) = 0x80940000u;
    R(7) = 0x80370000u;
    LFS(3, R(3) - 14400);
    R(3) = R(30);
    LFS(1, R(31) + 12);
    R(4) = sp + 8;
    LFS(0, R(31) + 16);
    R(7) = R(7) + 32212;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[1].d);
    R(6) = (uint32_t)(int16_t)gm_u16(R(31) + 8);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
    LFS(1, R(31) + 4);
    R(5) = 0;
    BL(0x808DA8E4u, hle_fn_800F69F0);
    R(0) = 0;
    gm_set_u8(R(30) + 436, R(0));
}

/* 0x808DA910: (by use) */
static void kp_16d160(GM_CTX) {
    I2_FN(0x808DA910u);
    NV_R(31, 0);
    BL(0x808DA928u, hle_CheckIfSinglePlayer);
    if (!(CMPS(R(3), 0) == 0 || (R(3) = 0, BL(0x808DA938u, hle_fn_800FCA20), CMPS(R(3), 0) != 0))) {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x808DA960: the unit's static init */
static void kp_sinit(GM_CTX) {
    I2_FN(0x808DA960u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14432;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 120);
    R(6) = R(6) + 16160;
    LFS(1, R(5) + 124);
    LFS(0, R(5) + 128);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 22032;
    R(5) = R(5) + 1752;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808DA9C4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1764, R(0));
}

/* 0x808DA9F0: the unit's static destroy */
static void kp_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 16160;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808DAA10: daWmKoopaJr_c build (profile WM_KOOPAJR, 675): new daWmKoopaJr_c */
static void kj_build(GM_CTX) {
    I2_FN(0x808DAA10u);
    R(3) = 864;
    BL(0x808DAA24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808DAA30u, hle_fn_2_16D290);
    }
}

/* 0x808DAA40: daWmKoopaJr_c::daWmKoopaJr_c() */
static void kj_ctor(GM_CTX) {
    I2_FN(0x808DAA40u);
    NV_R(31, R(3));
    BL(0x808DAA58u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 392;
    R(4) = R(4) + 16792;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808DAA6Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 420, R(0));
    R(3) = R(31) + 424;
    BL(0x808DAA7Cu, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 6;
    BL(0x808DAA9Cu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808DAAC0: daWmKoopaJr_c::dtor (vtable 0x80984198 + 0x48) */
static void kj_dtor(GM_CTX) {
    I2_FN(0x808DAAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 6;
        R(3) = R(3) + 488;
        BL(0x808DAAFCu, __destroy_arr_802DCA98);
        R(3) = R(30) + 424;
        R(4) = (uint32_t)-1;
        BL(0x808DAB08u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 392;
        R(4) = (uint32_t)-1;
        BL(0x808DAB14u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808DAB28u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808DAB34u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808DAB40u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DAB50u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808DAB70: daWmKoopaJr_c::create (vtable 0x80984198 + 0x8) */
static void kj_create(GM_CTX) {
    I2_FN(0x808DAB70u);
    NV_R(31, R(3));
    BL(0x808DAB88u, hle_fn_2_16D560);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, R(4) - 14180);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808DABB4u, hle_fn_2_16D6D0);
    R(3) = R(31);
    BL(0x808DABBCu, hle_fn_2_16D780);
    R(3) = 1;
}

/* 0x808DABE0: daWmKoopaJr_c::execute (vtable 0x80984198 + 0x20) */
static void kj_execute(GM_CTX) {
    I2_FN(0x808DABE0u);
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14288));
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(4) - 24148));
    R(3) = R(30);
    BL(0x808DAC14u, hle_FUN_80915600__11dCsSeqMng_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x808DAC24u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(29) + 96);
        R(4) = R(3);
        R(3) = R(29);
        R(5) = gm_u8(R(30) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808DAC40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = gm_u32(R(29) + 828);
    R(0) = R(31) + 112;
    R(3) = R(29);
    R(4) = (uint32_t)((int32_t)R(4) * 12);
    R(12) = R(0) + R(4);
    BL(0x808DAC58u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(12) = gm_u32(R(29) + 424);
    R(3) = R(29) + 424;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DAC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(31) + 140);
    R(3) = R(29);
    LFS(1, R(31) + 136);
    ctx->f[3].u = ctx->f[2].u;
    ctx->f[4].u = ctx->f[2].u;
    BL(0x808DAC88u, hle_fn_800F6810);
    R(3) = R(29);
    BL(0x808DAC90u, hle_fn_2_16D6D0);
    R(3) = 1;
}

/* 0x808DACB0: daWmKoopaJr_c::draw (vtable 0x80984198 + 0x2C) */
static void kj_draw(GM_CTX) {
    I2_FN(0x808DACB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 424);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 424;
    { ctx->lr = 0x808DACD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808DACE4u, hle_fn_800F6920);
    R(3) = 1;
}

/* 0x808DAD00: daWmKoopaJr_c::doDelete (vtable 0x80984198 + 0x14) */
static void kj_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808DAD10: (by use) */
static void kj_16d560(GM_CTX) {
    I2_FN(0x808DAD10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(30, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(30, (R(30) + 16488));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808DAD4Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 144;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 168;
    R(3) = R(3) + 4;
    BL(0x808DAD64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 420, R(3));
    R(3) = R(24) + 420;
    R(4) = R(30) + 168;
    BL(0x808DAD74u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(4) = sp + 8;
    R(5) = R(24) + 392;
    R(6) = 32;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(24) + 424;
    R(7) = 1;
    R(8) = 0;
    BL(0x808DAD98u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(27, 0x80940000u);
    NV_R(26, R(24));
    NV_R(29, (R(30) + 120));
    NV_R(28, (R(24) + 488));
    NV_R(27, (R(27) - 14288));
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(24) + 420;
        BL(0x808DADC0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        R(0) = gm_u32(sp + 20);
        R(4) = sp + 16;
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(5) = sp + 12;
        R(6) = R(24) + 392;
        gm_set_u32(sp + 16, R(0));
        R(7) = 0;
        BL(0x808DADE4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 540, R(0));
        LFS(1, R(31) - 14144);
        BL(0x808DADF8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 14144);
        R(3) = R(28);
        BL(0x808DAE04u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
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
    R(3) = sp + 20;
    R(4) = R(30) + 176;
    BL(0x808DAE2Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3) + 20);
        R(0) = R(0) & 0xFFFFFEFFu;
        gm_set_u32(R(3) + 20, R(0));
    }
    R(3) = R(24) + 424;
    BL(0x808DAE48u, hle_fn_800F2A40);
    R(3) = R(24) + 392;
    BL(0x808DAE50u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = R(30) + 184;
    R(3) = R(24);
    R(6) = R(4);
    R(5) = R(30) + 200;
    R(7) = 1;
    BL(0x808DAE68u, hle_fn_800F6710);
    R(11) = sp + 64;
}

/* 0x808DAE80: (by use) */
static void kj_16d6d0(GM_CTX) {
    I2_FN(0x808DAE80u);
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
    BL(0x808DAECCu, PSMTXTrans_801C0BD0);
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
    BL(0x808DAEF8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808DAF04u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808DAF10u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808DAF1Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808DAF30: (by use) */
static void kj_16d780(GM_CTX) {
    R(0) = (uint32_t)-1;
    gm_set_u32(R(3) + 860, R(0));
    hle_fn_2_16D790(ctx, base);
}

/* 0x808DAF40: (by use) */
static void kj_16d790(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, R(4) - 14140);
    gm_set_u32(R(3) + 828, R(0));
    STFS(R(3) + 220, 0);
    STFS(R(3) + 224, 0);
    STFS(R(3) + 228, 0);
}

/* 0x808DAF60: (by use) a state (the member pointer at 0x8093C8A0) */
static void kj_state0(GM_CTX) {
}

/* 0x808DAF70: (by use) */
static void kj_16d7c0(GM_CTX) {
    I2_FN(0x808DAF70u);
    NV_R(31, R(3));
    BL(0x808DAF88u, hle_fn_2_16D8F0);
    R(0) = 1;
    gm_set_u32(R(31) + 828, R(0));
}

/* 0x808DAFB0: (by use) a state (the member pointer at 0x8093C8AC) */
static void kj_state1(GM_CTX) {
    I2_FN(0x808DAFB0u);
    NV_R(31, R(3));
    BL(0x808DAFC8u, hle_fn_2_16D910);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808DAFD8u, hle_fn_2_16D790);
    }
}

/* 0x808DAFF0: daWmKoopaJr_c::processCutsceneCommand (vtable 0x80984198 + 0x60) */
static void kj_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808DAFF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 67) != 0) {
                if (CMPS(R(4), 69) != 0) {
                    if (CMPS(R(4), 70) != 0) {
                        if (CMPS(R(4), 68) == 0) {
                            R(4) = 3;
                            BL(0x808DB074u, hle_fn_2_16D7C0);
                        }
                    } else {
                        R(4) = 2;
                        BL(0x808DB068u, hle_fn_2_16D7C0);
                    }
                } else {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DB05Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(4) = 0;
                BL(0x808DB048u, hle_fn_2_16D7C0);
            }
        }
        R(0) = R(31) - 67;
        if (CMPU(R(0), 0x3u) > 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 313, R(0));
        }
    }
}

/* 0x808DB0A0: (by use) */
static void kj_16d8f0(GM_CTX) {
    R(5) = 0x80940000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = R(5) - 14136;
    R(0) = gm_u32(R(5) + R(0));
    gm_set_u32(R(3) + 832, R(0));
}

/* 0x808DB0C0: (by use) */
static void kj_16d910(GM_CTX) {
    I2_FN(0x808DB0C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14288));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 832);
    if (CMPU(R(0), 0xFu) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 16724;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x808DB110u:
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(5) = gm_u32(R(3) - 24160);
            R(3) = sp + 140;
            R(4) = gm_u32(R(4) - 24180);
            R(5) = gm_u32(R(5) + 556);
            BL(0x808DB12Cu, hle_fn_80100200);
            LFS(0, sp + 148);
            R(3) = R(30);
            LFS(1, sp + 144);
            R(4) = 3;
            LFS(4, sp + 140);
            STFS(sp + 156, 1);
            LFS(1, R(31) + 168);
            STFS(sp + 160, 0);
            LFS(2, R(31) + 140);
            STFS(sp + 152, 4);
            LFS(3, R(31) + 144);
            STFS(R(30) + 836, 4);
            LFS(0, sp + 156);
            STFS(R(30) + 840, 0);
            LFS(0, sp + 160);
            STFS(R(30) + 844, 0);
            BL(0x808DB170u, hle_fn_2_16E370);
            R(5) = R(31) + 24;
            R(7) = 0x80370000u;
            LFS(1, R(5) + 16);
            R(3) = R(30);
            LFS(3, R(31) + 24);
            R(4) = sp + 152;
            LFS(0, R(5) + 20);
            R(7) = R(7) + 32224;
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d * ctx->f[3].d);
            LFS(1, R(5) + 8);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
            R(5) = 0;
            R(6) = 60;
            BL(0x808DB1A8u, hle_fn_800F69F0);
            R(3) = 1;
            R(0) = 30;
            gm_set_u32(R(30) + 832, R(3));
            gm_set_u32(R(30) + 848, R(0));
            R(3) = 0;
            break;
        case 0x808DB1BCu:
            R(0) = gm_u32(R(3) + 848);
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(3) + 848, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 140);
                LFS(2, R(31) + 144);
                BL(0x808DB1D8u, hle_fn_2_15F8C0);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 63;
                R(6) = 1;
                BL(0x808DB1F0u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            R(3) = R(30);
            BL(0x808DB1F8u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 64;
                R(6) = 1;
                BL(0x808DB218u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23956);
                R(4) = 12;
                R(6) = 0;
                R(7) = 0;
                BL(0x808DB234u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                LFS(1, R(31) + 168);
                R(3) = R(30);
                LFS(2, R(31) + 136);
                R(4) = 4;
                LFS(3, R(31) + 144);
                BL(0x808DB24Cu, hle_fn_2_16E370);
                R(0) = 2;
                gm_set_u32(R(30) + 832, R(0));
            }
            R(3) = 0;
            break;
        case 0x808DB258u:
            R(3) = R(3) + 712;
            BL(0x808DB260u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 45;
                gm_set_u32(R(30) + 848, R(0));
                LFS(1, R(31) + 168);
                R(3) = R(30);
                LFS(2, R(31) + 172);
                R(4) = 1;
                LFS(3, R(31) + 144);
                BL(0x808DB288u, hle_fn_2_16E370);
                R(3) = R(31) + 24;
                LFS(1, R(31) + 140);
                LFS(0, R(3) + 24);
                R(3) = R(30);
                STFS(R(30) + 268, 0);
                R(4) = sp + 128;
                LFS(0, R(31) + 144);
                STFS(sp + 128, 1);
                STFS(sp + 132, 0);
                STFS(sp + 136, 0);
                BL(0x808DB2B4u, hle_fn_800F6410);
                R(3) = 0x80430000u;
                R(6) = 0x80980000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 424;
                R(6) = R(6) + 16704;
                R(4) = 2;
                R(7) = 0;
                R(8) = 0;
                BL(0x808DB2D8u, hle_fn_80103410);
                R(0) = 3;
                gm_set_u32(R(30) + 860, R(3));
                gm_set_u32(R(30) + 832, R(0));
            }
            R(3) = 0;
            break;
        case 0x808DB2E8u:
            R(0) = gm_u32(R(3) + 848);
            if (CMPS(R(0), 10) > 0) {
                R(0) = gm_u32(R(3) + 852);
                if (!(CMPS(R(0), 1) != 0 || !((LFS(1, R(31) + 176), R(3) = (R(3) + 544), BL(0x808DB30Cu, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0) || !((LFS(1, R(31) + 180), R(3) = (R(30) + 544), BL(0x808DB320u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) == 0))))) {
                    R(3) = 0x80430000u;
                    R(5) = R(30) + 172;
                    R(3) = gm_u32(R(3) - 23940);
                    R(4) = 65;
                    R(6) = 1;
                    BL(0x808DB340u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                }
                R(4) = gm_u32(R(30) + 848);
                R(3) = R(30);
                R(0) = R(4) - 1;
                gm_set_u32(R(30) + 848, R(0));
                BL(0x808DB354u, fn_8006CC00);
                R(3) = R(30);
                BL(0x808DB35Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
                R(3) = R(31) + 24;
                LFS(0, R(30) + 836);
                LFS(3, R(3) + 36);
                R(3) = R(30);
                LFS(2, R(30) + 844);
                R(4) = R(30) + 836;
                LFS(1, R(30) + 840);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
                STFS(sp + 120, 1);
                R(5) = sp + 116;
                R(6) = 5;
                STFS(sp + 116, 0);
                STFS(sp + 124, 2);
                BL(0x808DB394u, hle_fn_800F6CD0);
            } else {
                if (CMPS(R(0), 0) > 0) {
                    R(4) = gm_u32(R(3) + 860);
                    if (CMPS(R(4), 0) >= 0) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 23956);
                        BL(0x808DB3B8u, hle_endEffect__18dWmEffectManager_cFi);
                        R(0) = (uint32_t)-1;
                        gm_set_u32(R(30) + 860, R(0));
                    }
                    R(3) = 10;
                    R(0) = 0x43300000u;
                    R(3) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 172, R(3));
                    { uint32_t ea_ = R(31) + 216; ctx->f[2].u = ld64(base, ea_); }
                    R(4) = 0x80430000u;
                    gm_set_u32(sp + 168, R(0));
                    R(3) = R(30);
                    R(5) = gm_u32(R(30) + 848);
                    { uint32_t ea_ = sp + 168; ctx->f[0].u = ld64(base, ea_); }
                    LFS(1, R(31) + 184);
                    R(0) = R(5) - 1;
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
                    LFS(0, R(4) - 8996);
                    gm_set_u32(R(30) + 848, R(0));
                    R(5) = 1;
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                    { uint32_t ea_ = sp + 176; st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(sp + 180);
                    R(4) = (uint32_t)(int16_t)R(0);
                    BL(0x808DB41Cu, hle_fn_800F64C0);
                    LFS(0, R(31) + 144);
                    STFS(R(30) + 268, 0);
                } else {
                    LFS(1, R(31) + 168);
                    R(4) = 0;
                    LFS(2, R(31) + 140);
                    LFS(3, R(31) + 144);
                    BL(0x808DB43Cu, hle_fn_2_16E370);
                    R(0) = 4;
                    gm_set_u32(R(30) + 832, R(0));
                    R(3) = R(30);
                    R(12) = gm_u32(R(30) + 96);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DB458u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            R(3) = 0;
            break;
        case 0x808DB45Cu:
            R(0) = gm_u32(R(3) + 860);
            if (CMPS(R(0), 0) < 0) {
                R(3) = 0x80430000u;
                R(6) = 0x80980000u;
                R(3) = gm_u32(R(3) - 23956);
                R(5) = R(30) + 424;
                R(6) = R(6) + 16704;
                R(4) = 2;
                R(7) = 0;
                R(8) = 0;
                BL(0x808DB48Cu, hle_fn_80103410);
                gm_set_u32(R(30) + 860, R(3));
            }
            R(3) = R(30);
            BL(0x808DB498u, fn_8006CC00);
            R(3) = R(30);
            BL(0x808DB4A0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31) + 24;
            LFS(0, R(30) + 836);
            LFS(31, R(3) + 36);
            R(3) = R(30);
            LFS(2, R(30) + 844);
            R(4) = R(30) + 836;
            LFS(1, R(30) + 840);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
            STFS(sp + 108, 1);
            R(5) = sp + 104;
            R(6) = 5;
            STFS(sp + 104, 0);
            STFS(sp + 112, 2);
            BL(0x808DB4D8u, hle_fn_800F6CD0);
            R(3) = R(30) + 172;
            R(4) = R(30) + 836;
            BL(0x808DB4E4u, fn_801C1650);
            BL(0x808DB4E8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 1))) {
                R(4) = gm_u32(R(30) + 860);
                if (CMPS(R(4), 0) >= 0) {
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 23956);
                    BL(0x808DB508u, hle_endEffect__18dWmEffectManager_cFi);
                    R(0) = (uint32_t)-1;
                    gm_set_u32(R(30) + 860, R(0));
                }
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DB524u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 0;
            break;
        case 0x808DB528u:
            LFS(1, R(31) + 168);
            R(4) = 0;
            LFS(2, R(31) + 140);
            LFS(3, R(31) + 144);
            BL(0x808DB53Cu, hle_fn_2_16E370);
            LFS(0, R(31) + 144);
            R(3) = 10;
            R(0) = 6;
            STFS(R(30) + 268, 0);
            gm_set_u32(R(30) + 848, R(3));
            gm_set_u32(R(30) + 832, R(0));
            R(3) = 0;
            break;
        case 0x808DB558u:
            R(4) = gm_u32(R(3) + 848);
            R(0) = R(4) - 1;
            if (CMPU(R(0), 0x9u) <= 0) {
                R(4) = 10;
                R(0) = 0x43300000u;
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(sp + 180, R(4));
                R(4) = 0x80430000u;
                { uint32_t ea_ = R(31) + 216; ctx->f[3].u = ld64(base, ea_); }
                gm_set_u32(sp + 176, R(0));
                R(5) = 1;
                LFS(1, R(31) + 184);
                { uint32_t ea_ = sp + 176; ctx->f[2].u = ld64(base, ea_); }
                LFS(0, R(4) - 8996);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 168; st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(sp + 172);
                R(4) = (uint32_t)(int16_t)R(0);
                BL(0x808DB5B4u, hle_fn_800F64C0);
            } else {
                if (CMPS(R(4), 0) == 0) {
                    LFS(0, R(31) + 144);
                    R(4) = sp + 92;
                    LFS(1, R(31) + 188);
                    STFS(sp + 92, 1);
                    STFS(sp + 96, 0);
                    STFS(sp + 100, 0);
                    BL(0x808DB5DCu, hle_fn_800F6410);
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DB5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 848);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 848, R(0));
                }
            }
            R(3) = gm_u32(R(30) + 848);
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 848, R(0));
            R(3) = 0;
            break;
        case 0x808DB60Cu:
            LFS(1, R(31) + 168);
            R(4) = 5;
            LFS(2, R(31) + 140);
            LFS(3, R(31) + 144);
            BL(0x808DB620u, hle_fn_2_16E370);
            NV_R(29, 0x80430000u);
            R(5) = R(30) + 172;
            R(3) = gm_u32(R(29) - 23940);
            R(4) = 66;
            R(6) = 1;
            BL(0x808DB638u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            R(3) = gm_u32(R(29) - 23940);
            R(5) = R(30) + 172;
            R(4) = 67;
            R(6) = 1;
            BL(0x808DB64Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            LFS(1, R(30) + 172);
            R(3) = R(30);
            LFS(0, R(30) + 176);
            R(4) = sp + 80;
            LFS(2, R(30) + 180);
            STFS(R(30) + 836, 1);
            LFS(1, R(31) + 188);
            STFS(R(30) + 840, 0);
            LFS(0, R(31) + 144);
            STFS(R(30) + 844, 2);
            STFS(sp + 80, 1);
            STFS(sp + 84, 0);
            STFS(sp + 88, 0);
            BL(0x808DB684u, hle_fn_800F6410);
            R(0) = 8;
            gm_set_u32(R(30) + 832, R(0));
            R(3) = 0;
            break;
        case 0x808DB690u:
            LFS(1, R(31) + 192);
            R(3) = R(3) + 768;
            BL(0x808DB69Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0 || !((LFS(1, R(31) + 196), R(3) = (R(30) + 768), BL(0x808DB6B0u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) == 0))) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23956);
                R(4) = 12;
                R(6) = 0;
                R(7) = 0;
                BL(0x808DB6D4u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 64;
                R(6) = 1;
                BL(0x808DB6ECu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            R(3) = R(30) + 768;
            BL(0x808DB6F4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 9;
                R(0) = 4;
                gm_set_u32(R(30) + 832, R(3));
                R(3) = R(30);
                LFS(1, R(31) + 168);
                R(4) = 1;
                gm_set_u32(R(30) + 848, R(0));
                LFS(2, R(31) + 200);
                LFS(3, R(31) + 144);
                BL(0x808DB724u, hle_fn_2_16E370);
            }
            R(3) = 0;
            break;
        case 0x808DB728u:
            R(5) = gm_u32(R(3) + 848);
            if (CMPS(R(5), 0) > 0) {
                R(4) = 4;
                R(6) = R(5) - 1;
                R(0) = 0x43300000u;
                gm_set_u32(sp + 176, R(0));
                R(4) = R(4) ^ 0x80000000u;
                { uint32_t ea_ = R(31) + 216; ctx->f[2].u = ld64(base, ea_); }
                gm_set_u32(sp + 180, R(4));
                R(4) = 0x80430000u;
                LFS(1, R(31) + 204);
                R(5) = 1;
                { uint32_t ea_ = sp + 176; ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(3) + 848, R(6));
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
                LFS(0, R(4) - 8996);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
                ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
                { uint32_t ea_ = sp + 168; st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(sp + 172);
                R(4) = (uint32_t)(int16_t)R(0);
                BL(0x808DB788u, hle_fn_800F64C0);
            } else {
                R(0) = gm_u32(R(3) + 860);
                if (CMPS(R(0), 0) < 0) {
                    R(3) = 0x80430000u;
                    R(6) = 0x80980000u;
                    R(3) = gm_u32(R(3) - 23956);
                    R(5) = R(30) + 424;
                    R(6) = R(6) + 16704;
                    R(4) = 2;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x808DB7BCu, hle_fn_80103410);
                    gm_set_u32(R(30) + 860, R(3));
                }
                R(3) = R(31) + 24;
                LFS(1, R(31) + 140);
                LFS(0, R(3) + 24);
                R(3) = R(30);
                STFS(R(30) + 268, 0);
                R(4) = sp + 68;
                LFS(0, R(31) + 144);
                STFS(sp + 68, 1);
                STFS(sp + 72, 0);
                STFS(sp + 76, 0);
                BL(0x808DB7ECu, hle_fn_800F6410);
                R(3) = R(30);
                BL(0x808DB7F4u, fn_8006CC00);
                R(3) = R(30);
                BL(0x808DB7FCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
                R(3) = 644;
                R(4) = 0;
                BL(0x808DB808u, hle_fn_8006C500);
                LFS(0, R(3) + 172);
                R(3) = R(30);
                LFS(2, R(30) + 844);
                R(4) = R(30) + 836;
                LFS(1, R(30) + 840);
                R(5) = sp + 56;
                STFS(sp + 60, 1);
                R(6) = 5;
                STFS(sp + 56, 0);
                STFS(sp + 64, 2);
                BL(0x808DB834u, hle_fn_800F6CD0);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24160);
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 100);
                ctx->ctr = R(12);
                { ctx->lr = 0x808DB84Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DB868u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            R(3) = 0;
            break;
        case 0x808DB86Cu:
            R(4) = R(31) + 24;
            LFS(2, R(31) + 200);
            LFS(0, R(4) + 24);
            R(4) = sp + 44;
            LFS(1, R(31) + 140);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
            LFS(0, R(31) + 144);
            STFS(R(3) + 268, 2);
            STFS(sp + 44, 1);
            STFS(sp + 48, 0);
            STFS(sp + 52, 0);
            BL(0x808DB89Cu, hle_fn_800F6410);
            LFS(2, R(30) + 172);
            R(0) = 11;
            LFS(1, R(30) + 176);
            LFS(0, R(30) + 180);
            gm_set_u32(R(30) + 832, R(0));
            STFS(R(30) + 836, 2);
            STFS(R(30) + 840, 1);
            STFS(R(30) + 844, 0);
            R(3) = 0;
            break;
        case 0x808DB8C0u:
            R(0) = gm_u32(R(3) + 852);
            if (!(CMPS(R(0), 1) != 0 || !((LFS(1, R(31) + 176), R(3) = (R(3) + 544), BL(0x808DB8D8u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0) || !((LFS(1, R(31) + 180), R(3) = (R(30) + 544), BL(0x808DB8ECu, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) == 0))))) {
                R(3) = 0x80430000u;
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 65;
                R(6) = 1;
                BL(0x808DB90Cu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            R(3) = R(30);
            BL(0x808DB914u, fn_8006CC00);
            R(3) = R(30);
            BL(0x808DB91Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = 644;
            R(4) = 0;
            BL(0x808DB928u, hle_fn_8006C500);
            LFS(2, R(30) + 844);
            NV_R(29, R(3));
            LFS(0, R(3) + 172);
            R(3) = R(30);
            LFS(1, R(30) + 840);
            R(4) = R(30) + 836;
            STFS(sp + 36, 1);
            R(5) = sp + 32;
            R(6) = 5;
            STFS(sp + 32, 0);
            STFS(sp + 40, 2);
            BL(0x808DB958u, hle_fn_800F6CD0);
            LFS(0, R(30) + 172);
            LFS(1, R(29) + 172);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1))) {
                R(4) = gm_u32(R(30) + 860);
                R(0) = 12;
                LFS(0, R(31) + 144);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                STFS(R(30) + 172, 1);
                STFS(R(30) + 268, 0);
                gm_set_u32(R(30) + 832, R(0));
                if (!(CR_BIT(ctx, 0))) {
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 23956);
                    BL(0x808DB994u, hle_endEffect__18dWmEffectManager_cFi);
                    R(0) = (uint32_t)-1;
                    gm_set_u32(R(30) + 860, R(0));
                }
            }
            R(3) = 0;
            break;
        case 0x808DB9A0u:
            LFS(1, R(31) + 168);
            R(4) = 2;
            LFS(2, R(31) + 140);
            LFS(3, R(31) + 144);
            BL(0x808DB9B4u, hle_fn_2_16E370);
            R(0) = 13;
            gm_set_u32(R(30) + 832, R(0));
            R(3) = 0;
            break;
        case 0x808DB9C0u:
            LFS(2, R(3) + 640);
            R(4) = 0x80430000u;
            LFS(1, R(31) + 208);
            R(5) = 1;
            LFS(0, R(4) - 8996);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 176; st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(sp + 180);
            R(4) = (uint32_t)(int16_t)R(0);
            BL(0x808DB9F0u, hle_fn_800F64C0);
            R(3) = R(30) + 600;
            BL(0x808DB9F8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 644;
                R(4) = 0;
                BL(0x808DBA0Cu, hle_fn_8006C500);
                LFS(1, R(31) + 168);
                NV_R(29, R(3));
                LFS(2, R(31) + 140);
                R(3) = R(30);
                LFS(3, R(31) + 144);
                R(4) = 3;
                BL(0x808DBA28u, hle_fn_2_16E370);
                R(8) = R(31) + 24;
                LFS(1, R(31) + 24);
                LFS(2, R(8) + 76);
                R(3) = R(30);
                LFS(0, R(8) + 80);
                R(4) = sp + 20;
                LFS(6, R(29) + 180);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[1].d);
                LFS(5, R(29) + 176);
                LFS(1, R(29) + 172);
                R(7) = sp + 8;
                LFS(4, R(31) + 144);
                LFS(0, R(31) + 188);
                STFS(sp + 20, 1);
                R(5) = 0;
                LFS(1, R(8) + 68);
                R(6) = 60;
                STFS(sp + 24, 5);
                STFS(sp + 28, 6);
                STFS(sp + 8, 4);
                STFS(sp + 12, 4);
                STFS(sp + 16, 0);
                BL(0x808DBA88u, hle_fn_800F69F0);
                R(0) = 14;
                gm_set_u32(R(30) + 832, R(0));
                NV_R(31, 0x80430000u);
                R(5) = R(30) + 172;
                R(3) = gm_u32(R(31) - 23940);
                R(4) = 68;
                R(6) = 1;
                BL(0x808DBAA8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = gm_u32(R(31) - 23940);
                R(5) = R(30) + 172;
                R(4) = 69;
                R(6) = 1;
                BL(0x808DBABCu, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
            R(3) = 0;
            break;
        case 0x808DBAC0u:
            BL(0x808DBAC4u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                BL(0x808DBAD4u, hle_fn_2_170980);
                R(0) = 15;
                gm_set_u32(R(30) + 832, R(0));
            }
            R(3) = 0;
            break;
        case 0x808DBAE0u:
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DBAF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
        return;
    }
    R(3) = 0;
}

/* 0x808DBB20: (by use) */
static void kj_16e370(GM_CTX) {
    I2_FN(0x808DBB20u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[3].u;
    ctx->f[30].u = ctx->f[2].u;
    ctx->f[29].u = ctx->f[1].u;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 852);
    if (CMPS(R(0), R(4)) != 0) {
        R(5) = 0x80980000u;
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(5) = R(5) + 16608;
        R(3) = R(3) + 420;
        R(4) = gm_u32(R(5) + R(31));
        BL(0x808DBB80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        R(0) = (uint32_t)((int32_t)R(29) * 56);
        R(5) = 0x80940000u;
        gm_set_u32(sp + 8, R(3));
        R(4) = R(28) + 424;
        R(5) = R(5) - 14288;
        R(3) = R(28) + R(0);
        NV_R(30, (R(3) + 488));
        R(6) = gm_u32(R(5) + R(31));
        R(3) = R(30);
        R(5) = sp + 8;
        BL(0x808DBBACu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        ctx->f[1].u = ctx->f[29].u;
        R(4) = R(30);
        R(3) = R(28) + 424;
        BL(0x808DBBBCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(30);
        BL(0x808DBBC8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(30);
        BL(0x808DBBD4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        gm_set_u32(R(28) + 852, R(29));
    }
}

/* 0x808DBC10: the unit's static init */
static void kj_sinit(GM_CTX) {
    I2_FN(0x808DBC10u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 14288;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 224);
    R(6) = R(6) + 16504;
    LFS(1, R(5) + 228);
    LFS(0, R(5) + 232);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(R(3) - 12436);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 17248;
    R(5) = R(5) + 1768;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808DBC74u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(4) - 12412);
    gm_set_u32(R(3) + 1780, R(0));
}

/* 0x808DBCA0: the unit's static destroy */
static void kj_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 16504;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x808DBCC0: daWmKoopaShip_c build (profile WM_KOOPASHIP, 644): new daWmKoopaShip_c */
static void sh_build(GM_CTX) {
    I2_FN(0x808DBCC0u);
    R(3) = 1220;
    BL(0x808DBCD4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808DBCE0u, hle_fn_2_16E5A0);
    }
}

/* 0x808DBCF0: (by use) */
static void sh_16e540(GM_CTX) {
    I2_FN(0x808DBCF0u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {                                  /* (the next airship whose parameter's low nibble is r3's) */
        R(3) = 644;                             /* WM_KOOPASHIP */
        BL(0x808DBD10u, hle_search__7fBase_cF6ActorsP7fBase_c);
        R(4) = R(3);
        if (CMPS(R(3), 0) == 0) break;
        R(0) = gm_u32(R(3) + 4);
        R(0) = R(0) & 0xFu;
        if (CMPS(R(31), R(0)) == 0) break;
        GM_LOOP();
    }
    R(3) = R(4);
}

/* 0x808DBD50: daWmKoopaShip_c::daWmKoopaShip_c() */
static void sh_ctor(GM_CTX) {
    I2_FN(0x808DBD50u);
    NV_R(31, R(3));
    BL(0x808DBD68u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 388;
    R(4) = R(4) + 17768;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808DBD7Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 416;
    BL(0x808DBD84u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 492;
    BL(0x808DBD8Cu, hle_fn_800FDA50);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 984;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 2;
    BL(0x808DBDACu, __construct_array_802DC9A0);
    R(3) = 0x80330000u;
    R(0) = 0;
    R(3) = R(3) - 27176;
    gm_set_u32(R(31) + 1096, R(3));
    R(3) = R(31) + 1108;
    gm_set_u32(R(31) + 1100, R(0));
    gm_set_u32(R(31) + 1104, R(0));
    BL(0x808DBDCCu, hle___ct__12mAllocator_cFv);
    R(4) = 0x80970000u;
    R(3) = R(31);
    R(4) = R(4) - 14896;
    gm_set_u32(R(31) + 1096, R(4));
}

/* 0x808DBDF0: daWmKoopaShip_c::dtor (vtable 0x80984568 + 0x48) */
static void sh_dtor(GM_CTX) {
    I2_FN(0x808DBDF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 1204);
        R(4) = 0x80980000u;
        R(4) = R(4) + 17768;
        gm_set_u32(R(3) + 96, R(4));
        if (!(CMPS(R(0), 0) == 0 || CR_BIT(ctx, 2))) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DBE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x448u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x808DBE58u, hle___dt__Q23m3d6banm_cFv);
        }
        R(4) = 0x807C0000u;
        R(3) = R(30) + 984;
        R(4) = R(4) - 30464;
        R(5) = 56;
        R(6) = 2;
        BL(0x808DBE70u, __destroy_arr_802DCA98);
        R(3) = R(30) + 492;
        R(4) = (uint32_t)-1;
        BL(0x808DBE7Cu, hle_fn_800FDAC0);
        R(3) = R(30) + 416;
        R(4) = (uint32_t)-1;
        BL(0x808DBE88u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 388;
        R(4) = (uint32_t)-1;
        BL(0x808DBE94u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = (uint32_t)-1;
            BL(0x808DBEA8u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = (uint32_t)-1;
            BL(0x808DBEB4u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808DBEC0u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808DBED0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808DBEF0: daWmKoopaShip_c::create (vtable 0x80984568 + 0x8) */
static void sh_create(GM_CTX) {
    I2_FN(0x808DBEF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808DBF0Cu, hle_fn_2_16EBD0);
    R(5) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 626;
    LFS(1, R(31) + 180);
    R(4) = 0;
    LFS(0, R(5) - 14032);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808DBF3Cu, hle_fn_8006C500);
    gm_set_u32(R(31) + 480, R(3));
    R(3) = 0;
    BL(0x808DBF48u, hle_fn_2_16E540);
    R(0) = gm_u32(R(31) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        LFS(3, R(31) + 1160);
                        R(5) = 0x80980000u;
                        LFS(2, R(31) + 1156);
                        R(5) = R(5) + 17016;
                        LFS(1, R(31) + 1152);
                        R(4) = 16383;
                        STFS(R(31) + 172, 1);
                        R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
                        STFS(R(31) + 176, 2);
                        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
                        STFS(R(31) + 180, 3);
                        LFS(0, R(5) + 32);
                        STFS(sp + 8, 1);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                        STFS(sp + 12, 2);
                        STFS(sp + 16, 3);
                        STFS(R(31) + 176, 0);
                        gm_set_u16(R(31) + 258, R(4));
                        gm_set_u16(R(31) + 262, R(3));
                        gm_set_u16(R(31) + 264, R(4));
                        gm_set_u16(R(31) + 266, R(0));
                    }
                } else {
                    LFS(2, R(31) + 1160);
                    R(4) = 16383;
                    LFS(1, R(31) + 1156);
                    LFS(0, R(31) + 1152);
                    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
                    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
                    STFS(sp + 20, 0);
                    STFS(sp + 24, 1);
                    STFS(sp + 28, 2);
                    STFS(R(31) + 172, 0);
                    STFS(R(31) + 176, 1);
                    STFS(R(31) + 180, 2);
                    gm_set_u16(R(31) + 258, R(4));
                    gm_set_u16(R(31) + 262, R(3));
                    gm_set_u16(R(31) + 264, R(4));
                    gm_set_u16(R(31) + 266, R(0));
                }
            } else {
                R(4) = 0x80980000u;
                R(3) = R(31);
                R(4) = R(4) + 17016;
                R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 116);
                BL(0x808DC004u, hle_fn_2_16FA80);
            }
        } else {
            NV_R(30, 0x809A0000u);
            R(3) = sp + 44;
            R(4) = gm_u32(R(30) + 1804);
            BL(0x808DBFBCu, hle_fn_80103C90);
            LFS(0, sp + 44);
            R(3) = sp + 32;
            STFS(R(31) + 172, 0);
            LFS(0, sp + 48);
            STFS(R(31) + 176, 0);
            LFS(0, sp + 52);
            STFS(R(31) + 180, 0);
            R(4) = gm_u32(R(30) + 1804);
            BL(0x808DBFE0u, hle_fn_80103CA0);
            R(3) = R(31);
            R(4) = sp + 32;
            BL(0x808DBFECu, hle_fn_800F6410);
        }
    } else {
        R(0) = 1;
        R(4) = 0x80980000u;
        gm_set_u8(R(31) + 928, R(0));
        R(4) = R(4) + 17016;
        R(3) = R(31);
        LFS(0, R(4) + 4);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
        R(4) = gm_u32(sp + 60);
        R(4) = (uint32_t)(int16_t)R(4);
        BL(0x808DBFA8u, hle_fn_2_16FA80);
    }
    R(3) = 64;
    BL(0x808DC0A8u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(5) = 0x80980000u;
        R(4) = 0x80940000u;
        R(5) = R(5) + 8388;
        gm_set_u32(R(3) + 0, R(5));
        LFS(0, R(4) - 14028);
        R(0) = 0;
        STFS(R(3) + 12, 0);
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u8(R(3) + 40, R(0));
    }
    R(4) = 0x80980000u;
    gm_set_u32(R(31) + 1204, R(3));
    R(4) = R(4) + 17016;
    R(0) = R(4) + 176;
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(31);
    BL(0x808DC0F0u, hle_fn_2_1700A0);
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, R(4) - 14028);
    STFS(R(31) + 1212, 0);
    BL(0x808DC104u, hle_fn_2_16ED40);
    R(3) = 1;
    R(0) = 0;
    gm_set_u8(R(31) + 1216, R(3));
    R(3) = 1;
    gm_set_u32(R(31) + 1144, R(0));
}

/* 0x808DC130: daWmKoopaShip_c::execute (vtable 0x80984568 + 0x20) */
static void sh_execute(GM_CTX) {
    I2_FN(0x808DC130u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    NV_R(31, gm_u32(R(4) - 24148));
    R(0) = R(0) & 0xFu;
    if (!(CMPS(R(0), 3) < 0 || !(CMPS(R(0), 4) <= 0))) {
        R(3) = R(31);
        BL(0x808DC1FCu, hle_GetCutName__11dCsSeqMng_cFv);
        R(5) = gm_u8(R(31) + 356);
        R(4) = R(3);
        R(3) = R(30);
        BL(0x808DC20Cu, hle_fn_2_16F850);
        LFS(1, R(30) + 176);
        LFS(0, R(30) + 1212);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(30) + 176, 0);
    } else {
        if (!(CMPS(R(0), 0) == 0 || CMPS(R(0), 2) == 0)) {
            if (CMPS(R(0), 1) == 0) {
                R(3) = R(31);
                BL(0x808DC1BCu, hle_GetCutName__11dCsSeqMng_cFv);
                R(5) = gm_u8(R(31) + 356);
                R(4) = R(3);
                R(3) = R(30);
                BL(0x808DC1CCu, hle_fn_2_16F850);
                R(0) = gm_u8(R(30) + 928);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(30) + 924);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(30) + 924, R(0));
                }
                R(3) = R(30);
                R(4) = (uint32_t)-1;
                BL(0x808DC1F0u, hle_fn_2_16F9E0);
            }
        } else {
            R(3) = R(31);
            BL(0x808DC18Cu, hle_GetCutName__11dCsSeqMng_cFv);
            R(12) = gm_u32(R(30) + 96);
            R(4) = R(3);
            R(3) = R(30);
            R(5) = gm_u8(R(31) + 356);
            R(12) = gm_u32(R(12) + 96);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DC1A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30);
            BL(0x808DC1B0u, hle_fn_2_170180);
        }
    }
    R(0) = gm_u8(R(30) + 292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        BL(0x808DC230u, hle_fn_2_170B30);
    }
    R(12) = gm_u32(R(30) + 1040);
    R(3) = R(30) + 1040;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DC244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 984);
    R(3) = R(30) + 984;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DC258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 416);
    R(3) = R(30) + 416;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DC26Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808DC274u, hle_fn_2_16ED40);
    R(3) = 1;
}

/* 0x808DC290: daWmKoopaShip_c::draw (vtable 0x80984568 + 0x2C) */
static void sh_draw(GM_CTX) {
    I2_FN(0x808DC290u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x808DC2ACu, hle_fn_800F6920);
    R(12) = gm_u32(R(31) + 416);
    R(3) = R(31) + 416;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808DC2C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808DC2E0: daWmKoopaShip_c::doDelete (vtable 0x80984568 + 0x14) */
static void sh_doDelete(GM_CTX) {
    I2_FN(0x808DC2E0u);
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (!(CMPS(R(0), 0) != 0 || (R(3) = 1, BL(0x808DC304u, hle_fn_2_16E540), CMPS(R(3), 0) == 0))) {
        R(0) = 1;
        gm_set_u8(R(3) + 292, R(0));
    }
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(R(31) + 1800);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 1;
        BL(0x808DC32Cu, hle_fn_80106200);
        R(0) = 0;
        gm_set_u32(R(31) + 1800, R(0));
    }
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) + 1804);
    if (CMPS(R(3), 0) != 0) {
        if (!(CR_BIT(ctx, 2))) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808DC35Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 0x809A0000u;
        R(0) = 0;
        gm_set_u32(R(3) + 1804, R(0));
    }
    R(3) = 1;
}

/* 0x808DC380: (by use) */
static void sh_16ebd0(GM_CTX) {
    I2_FN(0x808DC380u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80980000u);
    R(5) = gm_u32(R(4) + 31816);
    NV_R(24, R(3));
    NV_R(28, (R(28) + 16928));
    R(4) = (uint32_t)-1;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    R(3) = R(3) + 388;
    BL(0x808DC3C0u, hle_fn_8016A960);
    R(3) = 0x80430000u;
    R(5) = R(28) + 456;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(28) + 472;
    R(3) = R(3) + 4;
    BL(0x808DC3D8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 28, R(3));
    R(3) = sp + 28;
    R(4) = R(28) + 472;
    BL(0x808DC3E8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(29, R(3));
    R(3) = R(24) + 416;
    R(4) = sp + 16;
    R(5) = R(24) + 388;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808DC40Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(24) + 416;
    BL(0x808DC414u, hle_fn_800F2A20);
    NV_R(27, (R(28) + 416));
    NV_R(26, (R(24) + 984));
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(27) + 0);
        R(3) = sp + 28;
        BL(0x808DC430u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(30, R(3));
        R(3) = R(26);
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(29));
        R(5) = sp + 8;
        R(6) = R(24) + 388;
        R(7) = 0;
        BL(0x808DC454u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 24, R(30));
        R(3) = R(26);
        R(4) = R(24) + 416;
        R(5) = sp + 24;
        R(6) = 0;
        BL(0x808DC46Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(31) - 14024);
        R(3) = R(26);
        BL(0x808DC478u, hle_setUpdateRate__Q23m3d6banm_cFf);
        NV_R(25, (R(25) + 1));
        NV_R(26, (R(26) + 56));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 2);
        NV_R(27, (R(27) + 4));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    gm_set_u32(sp + 20, R(29));
    R(3) = R(24) + 1096;
    R(4) = sp + 20;
    R(6) = R(24) + 388;
    R(5) = 8;
    R(7) = 0;
    BL(0x808DC4A8u, hle_fn_80165520);
    R(3) = R(24);
    BL(0x808DC4B0u, hle_fn_2_16FB40);
    R(3) = R(24);
    BL(0x808DC4B8u, hle_fn_2_16FE60);
    R(3) = R(24) + 388;
    BL(0x808DC4C0u, hle_fn_8016A9B0);
    R(3) = R(24);
    R(4) = R(28) + 472;
    R(5) = R(28) + 456;
    R(6) = R(28) + 488;
    R(7) = 1;
    BL(0x808DC4D8u, hle_fn_800F6710);
    R(11) = sp + 64;
}

/* 0x808DC4F0: (by use) */
static void sh_16ed40(GM_CTX) {
    I2_FN(0x808DC4F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1204);
    BL(0x808DC50Cu, hle_fn_801037C0);
    R(0) = gm_u8(R(31) + 1208);
    LFS(0, R(31) + 180);
    LFS(1, R(31) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(31) + 172);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u8(R(31) + 1216, R(3));
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = gm_u32(R(31) + 1204);
        LFS(0, R(3) + 12);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(sp + 32, 0);
    } else {
        R(3) = gm_u32(R(31) + 1204);
        LFS(0, R(3) + 12);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 32, 0);
    }
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x808DC584u, PSMTXTrans_801C0BD0);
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
    BL(0x808DC5B0u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 416;
    R(4) = R(31) + 124;
    BL(0x808DC5BCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 416;
    R(4) = R(31) + 220;
    BL(0x808DC5C8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 416;
    R(4) = 0;
    BL(0x808DC5D4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(2, R(4) - 14024);
    LFS(1, R(3) - 14028);
    R(3) = 0x80980000u;
    R(3) = R(3) + 17016;
    ctx->f[4].u = ctx->f[2].u;
    LFS(3, R(3) + 20);
    R(3) = R(31);
    BL(0x808DC5FCu, hle_fn_800F6810);
}

/* 0x808DC610: daWmKoopaShip_c::processCutsceneCommand (vtable 0x80984568 + 0x60) */
static void sh_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808DC610u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(30, 0x809A0000u);
    NV_R(31, 0x80940000u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(30, (R(30) + 1784));
    NV_R(31, (R(31) - 14048));
    if (!(CR_BIT(ctx, 2))) {
        R(6) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        NV_R(29, gm_u32(R(6) - 23932));
        if (!(CR_BIT(ctx, 2))) {
            R(0) = gm_u8(R(30) + 44);
            R(0) = (uint32_t)(int8_t)R(0);
            if (CMPS(R(0), 0) == 0) {
                LFS(6, R(31) + 28);
                R(5) = R(30) + 48;
                LFS(3, R(31) + 36);
                R(0) = 1;
                LFS(2, R(31) + 40);
                LFS(5, R(31) + 16);
                LFS(4, R(31) + 32);
                LFS(1, R(31) + 20);
                LFS(0, R(31) + 44);
                STFS(R(30) + 48, 6);
                STFS(R(5) + 4, 5);
                STFS(R(5) + 8, 4);
                STFS(R(5) + 12, 6);
                STFS(R(5) + 16, 3);
                STFS(R(5) + 20, 2);
                STFS(R(5) + 24, 1);
                STFS(R(5) + 28, 5);
                STFS(R(5) + 32, 0);
                STFS(R(5) + 36, 6);
                STFS(R(5) + 40, 3);
                STFS(R(5) + 44, 2);
                STFS(R(5) + 48, 6);
                STFS(R(5) + 52, 3);
                STFS(R(5) + 56, 2);
                STFS(R(5) + 60, 6);
                STFS(R(5) + 64, 3);
                STFS(R(5) + 68, 2);
                STFS(R(5) + 72, 6);
                STFS(R(5) + 76, 3);
                STFS(R(5) + 80, 2);
                STFS(R(5) + 84, 6);
                STFS(R(5) + 88, 3);
                STFS(R(5) + 92, 2);
                STFS(R(5) + 96, 6);
                STFS(R(5) + 100, 3);
                STFS(R(5) + 104, 2);
                STFS(R(5) + 108, 6);
                STFS(R(5) + 112, 3);
                STFS(R(5) + 116, 2);
                gm_set_u8(R(30) + 44, R(0));
            }
            R(0) = gm_u8(R(30) + 168);
            R(0) = (uint32_t)(int8_t)R(0);
            if (CMPS(R(0), 0) == 0) {
                LFS(7, R(31) + 48);
                R(5) = R(30) + 176;
                LFS(4, R(31) + 56);
                R(0) = 1;
                LFS(3, R(31) + 36);
                LFS(2, R(31) + 60);
                LFS(6, R(31) + 16);
                LFS(5, R(31) + 52);
                LFS(1, R(31) + 64);
                LFS(0, R(31) + 68);
                STFS(R(30) + 176, 7);
                STFS(R(5) + 4, 6);
                STFS(R(5) + 8, 5);
                STFS(R(5) + 12, 4);
                STFS(R(5) + 16, 3);
                STFS(R(5) + 20, 2);
                STFS(R(5) + 24, 1);
                STFS(R(5) + 28, 6);
                STFS(R(5) + 32, 0);
                STFS(R(5) + 36, 4);
                STFS(R(5) + 40, 3);
                STFS(R(5) + 44, 2);
                STFS(R(5) + 48, 4);
                STFS(R(5) + 52, 3);
                STFS(R(5) + 56, 2);
                STFS(R(5) + 60, 4);
                STFS(R(5) + 64, 3);
                STFS(R(5) + 68, 2);
                STFS(R(5) + 72, 4);
                STFS(R(5) + 76, 3);
                STFS(R(5) + 80, 2);
                STFS(R(5) + 84, 4);
                STFS(R(5) + 88, 3);
                STFS(R(5) + 92, 2);
                STFS(R(5) + 96, 4);
                STFS(R(5) + 100, 3);
                STFS(R(5) + 104, 2);
                STFS(R(5) + 108, 4);
                STFS(R(5) + 112, 3);
                STFS(R(5) + 116, 2);
                gm_set_u8(R(30) + 168, R(0));
            }
            if (CMPS(R(4), 40) != 0) {
                if (CMPS(R(4), 41) != 0) {
                    if (CMPS(R(4), 43) != 0) {
                        if (CMPS(R(4), 46) != 0) {
                            if (CMPS(R(4), 47) == 0) {
                                R(5) = 0x80980000u;
                                R(4) = 120;
                                R(5) = R(5) + 17016;
                                R(0) = 1;
                                R(5) = (uint32_t)(int16_t)gm_u16(R(5) + 118);
                                gm_set_u32(R(3) + 1176, R(5));
                                gm_set_u32(R(3) + 1180, R(4));
                                gm_set_u32(R(3) + 1144, R(0));
                            }
                        } else {
                            R(3) = 626;
                            R(4) = 0;
                            BL(0x808DCAF0u, hle_fn_8006C500);
                            gm_set_u32(R(27) + 480, R(3));
                            R(4) = 0x80980000u;
                            R(4) = R(4) + 17016;
                            R(3) = R(27);
                            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 116);
                            BL(0x808DCB08u, hle_fn_2_16FA80);
                            R(3) = R(27);
                            R(4) = (uint32_t)-1;
                            BL(0x808DCB14u, hle_fn_2_16F9E0);
                        }
                    } else {
                        R(3) = 626;
                        R(4) = 0;
                        BL(0x808DCA00u, hle_fn_8006C500);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        gm_set_u32(R(27) + 480, R(3));
                        if (!(CR_BIT(ctx, 2))) {
                            LFS(0, R(3) + 172);
                            STFS(R(27) + 900, 0);
                            LFS(0, R(31) + 76);
                            LFS(4, R(3) + 176);
                            LFS(2, R(31) + 36);
                            LFS(1, R(27) + 176);
                            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d + ctx->f[0].d);
                            STFS(R(27) + 904, 4);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[1].d);
                            LFS(4, R(3) + 180);
                            STFS(R(27) + 908, 4);
                            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
                            STFS(R(27) + 904, 3);
                            if (CR_BIT(ctx, 1)) {
                                LFS(0, R(31) + 80);
                                STFS(R(27) + 236, 0);
                            } else {
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
                                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                                    LFS(0, R(31) + 84);
                                    STFS(R(27) + 236, 0);
                                }
                            }
                            R(3) = R(27) + 172;
                            R(4) = R(27) + 900;
                            BL(0x808DCA70u, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
                            R(0) = 0;
                            gm_set_u16(R(27) + 914, R(3));
                            gm_set_u32(R(27) + 920, R(0));
                        } else {
                            BL(0x808DCA84u, hle_fn_800FC040);
                            if (CMPS(R(3), 0) == 0) {
                                LFS(1, R(27) + 908);
                                R(3) = R(27) + 172;
                                LFS(0, R(31) + 88);
                                R(4) = R(27) + 900;
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                                STFS(R(27) + 908, 0);
                                BL(0x808DCAA8u, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
                                R(0) = 0;
                                gm_set_u16(R(27) + 914, R(3));
                                gm_set_u32(R(27) + 920, R(0));
                            } else {
                                LFS(1, R(27) + 900);
                                R(3) = R(27) + 172;
                                LFS(0, R(31) + 88);
                                R(4) = R(27) + 900;
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                                STFS(R(27) + 900, 0);
                                BL(0x808DCAD4u, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
                                R(0) = 0;
                                gm_set_u16(R(27) + 914, R(3));
                                gm_set_u32(R(27) + 920, R(0));
                            }
                        }
                    }
                } else {
                    BL(0x808DC9B8u, hle_fn_800FC040);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = 1;
                        gm_set_u32(R(27) + 980, R(0));
                    } else {
                        R(0) = 0;
                        gm_set_u32(R(27) + 980, R(0));
                    }
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 24148);
                    BL(0x808DC9E0u, hle_fn_80101630);
                    if (CMPS(R(3), 0) > 0) {
                        R(3) = R(27);
                        BL(0x808DC9F0u, hle_fn_2_170710);
                    }
                }
            } else {
                R(3) = 640;
                R(4) = 0;
                BL(0x808DC7E8u, hle_fn_8006C500);
                R(4) = 0x80980000u;
                gm_set_u32(R(27) + 484, R(3));
                R(4) = R(4) + 17016;
                R(0) = gm_u8(R(4) + 38);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(3) + 180);
                    LFS(0, R(4) + 60);
                    LFS(3, R(3) + 176);
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
                    LFS(2, R(4) + 56);
                    LFS(1, R(3) + 172);
                    LFS(0, R(4) + 52);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    STFS(sp + 88, 4);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(sp + 84, 2);
                    STFS(sp + 80, 0);
                    STFS(R(27) + 900, 0);
                    STFS(R(27) + 904, 2);
                    STFS(R(27) + 908, 4);
                } else {
                    R(4) = 0x80430000u;
                    R(0) = R(30) + 176;
                    R(4) = gm_u8(R(4) - 23987);
                    LFS(4, R(3) + 180);
                    R(4) = (uint32_t)((int32_t)R(4) * 12);
                    LFS(3, R(3) + 176);
                    LFS(1, R(3) + 172);
                    R(3) = R(0) + R(4);
                    LFS(0, R(3) + 8);
                    LFS(2, R(3) + 4);
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[0].d);
                    LFS(0, R(4) + R(0));
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(sp + 76, 4);
                    STFS(sp + 68, 0);
                    STFS(sp + 72, 2);
                    STFS(R(27) + 900, 0);
                    STFS(R(27) + 904, 2);
                    STFS(R(27) + 908, 4);
                }
                R(3) = R(27);
                BL(0x808DC898u, hle_fn_2_16FD20);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    BL(0x808DC8A8u, hle_fn_2_16FD50);
                } else {
                    R(3) = 0x80980000u;
                    R(3) = R(3) + 17016;
                    R(0) = gm_u8(R(3) + 38);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(3) + 40);
                        STFS(R(27) + 172, 1);
                        LFS(0, R(27) + 900);
                        LFS(3, R(3) + 44);
                        STFS(R(27) + 176, 3);
                        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[1].d);
                        LFS(0, R(27) + 904);
                        LFS(2, R(3) + 48);
                        LFS(1, R(27) + 908);
                        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[3].d);
                        STFS(R(27) + 180, 2);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
                        STFS(sp + 56, 4);
                        STFS(sp + 60, 3);
                        STFS(sp + 64, 0);
                        STFS(sp + 104, 4);
                        STFS(sp + 108, 3);
                        STFS(sp + 112, 0);
                    } else {
                        R(3) = 0x80430000u;
                        R(0) = R(30) + 48;
                        R(3) = gm_u8(R(3) - 23987);
                        LFS(2, R(27) + 908);
                        R(3) = (uint32_t)((int32_t)R(3) * 12);
                        { uint32_t ea_ = R(3) + R(0); ctx->f[5].d = ctx->ps1[5] = ldfs(base, ea_); R(3) = ea_; }
                        LFS(0, R(27) + 900);
                        LFS(1, R(27) + 904);
                        LFS(4, R(3) + 4);
                        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d - ctx->f[5].d);
                        LFS(3, R(3) + 8);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
                        STFS(R(27) + 172, 5);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[3].d);
                        STFS(R(27) + 176, 4);
                        STFS(R(27) + 180, 3);
                        STFS(sp + 44, 6);
                        STFS(sp + 48, 1);
                        STFS(sp + 52, 0);
                        STFS(sp + 104, 6);
                        STFS(sp + 108, 1);
                        STFS(sp + 112, 0);
                    }
                    LFS(1, sp + 104);
                    LFS(2, sp + 112);
                    BL(0x808DC970u, hle_fn_801611C0);
                    gm_set_u16(R(27) + 258, R(3));
                    gm_set_u16(R(27) + 264, R(3));
                }
                LFS(0, R(31) + 20);
                R(3) = 0x80430000u;
                LFS(1, R(31) + 72);
                STFS(R(27) + 268, 1);
                STFS(R(27) + 280, 0);
                STFS(R(27) + 276, 0);
                R(3) = gm_u8(R(3) - 23987);
                BL(0x808DC998u, hle_fn_2_1899F0);
                R(4) = 0;
                R(5) = 0;
                BL(0x808DC9A4u, hle_fn_2_189960);
                R(0) = 0;
                gm_set_u8(R(3) + 292, R(0));
                gm_set_u8(R(27) + 968, R(0));
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 40);
        NV_R(26, 0);
        if (!(CR_BIT(ctx, 2))) {
            if (CMPS(R(28), 41) != 0) {
                if (CMPS(R(28), 43) != 0) {
                    if (CMPS(R(28), 47) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(27) + 313, R(0));
                    } else {
                        R(0) = gm_u32(R(27) + 1144);
                        if (CMPS(R(0), 12) == 0) {
                            R(12) = gm_u32(R(27) + 96);
                            R(3) = R(27);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808DCFDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                } else {
                    R(0) = gm_u32(R(27) + 920);
                    if (CMPS(R(0), 0) != 0) {
                        if (CMPS(R(0), 1) != 0) {
                            if (CMPS(R(0), 2) == 0) {
                                R(0) = 0;
                                gm_set_u8(R(27) + 292, R(0));
                                R(3) = 0x80430000u;
                                R(0) = gm_u8(R(3) - 23987);
                                if (CMPU(R(0), 0x7u) != 0) {
                                    R(3) = 1;
                                    BL(0x808DCF80u, hle_fn_2_16E540);
                                } else {
                                    R(3) = 3;
                                    BL(0x808DCF8Cu, hle_fn_2_16E540);
                                }
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = 1;
                                    gm_set_u8(R(3) + 292, R(0));
                                    R(3) = R(3) + 172;
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 24);
                                    gm_set_u32(R(30) + 28, R(3));
                                    R(0) = R(0) & 0xFFFFFFFEu;
                                    gm_set_u16(R(30) + 24, R(0));
                                }
                                R(0) = 1;
                                gm_set_u8(R(27) + 313, R(0));
                            }
                        } else {
                            R(3) = R(27);
                            BL(0x808DCE1Cu, hle_fn_2_16FD20);
                            if (CMPS(R(3), 0) != 0) {
                                R(4) = R(27);
                                R(3) = sp + 20;
                                BL(0x808DCE30u, hle_fn_2_16FDF0);
                                R(3) = R(27);
                                R(4) = sp + 20;
                                BL(0x808DCE3Cu, hle_fn_2_16FFD0);
                                if (CMPS(R(3), 0) != 0) {
                                    R(0) = 7;
                                    gm_set_u32(R(29) + 1540, R(0));
                                    R(0) = R(27) + 932;
                                    R(3) = 0;
                                    gm_set_u32(R(29) + 1524, R(0));
                                    R(0) = 2;
                                    gm_set_u32(R(29) + 1520, R(3));
                                    gm_set_u8(R(29) + 1572, R(3));
                                    gm_set_u32(R(29) + 1544, R(3));
                                    gm_set_u32(R(27) + 920, R(0));
                                }
                            } else {
                                R(3) = R(27);
                                BL(0x808DCE78u, fn_8006CC00);
                                R(3) = R(27);
                                BL(0x808DCE80u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                                LFS(1, R(31) + 96);
                                R(3) = R(27) + 268;
                                LFS(2, R(31) + 100);
                                LFS(3, R(31) + 104);
                                LFS(4, R(31) + 108);
                                BL(0x808DCE98u, hle_fn_8015F140);
                                LFS(1, R(31) + 112);
                                R(3) = R(27) + 236;
                                LFS(2, R(31) + 100);
                                LFS(3, R(31) + 116);
                                LFS(4, R(31) + 120);
                                BL(0x808DCEB0u, hle_fn_8015F140);
                                R(3) = sp + 92;
                                R(4) = R(27) + 172;
                                BL(0x808DCEBCu, hle_fn_800F9CD0);
                                R(3) = 0x80430000u;
                                R(0) = 0x43300000u;
                                R(3) = gm_u32(R(3) - 23424);
                                gm_set_u32(sp + 120, R(0));
                                R(3) = gm_u32(R(3) + 0);
                                { uint32_t ea_ = R(31) + 128; ctx->f[2].u = ld64(base, ea_); }
                                R(0) = gm_u16(R(3) + 4);
                                gm_set_u32(sp + 124, R(0));
                                LFS(0, R(31) + 16);
                                { uint32_t ea_ = sp + 120; ctx->f[1].u = ld64(base, ea_); }
                                LFS(3, sp + 92);
                                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                                    R(0) = 7;
                                    gm_set_u32(R(29) + 1540, R(0));
                                    R(0) = R(27) + 932;
                                    R(3) = 0;
                                    gm_set_u32(R(29) + 1524, R(0));
                                    R(0) = 2;
                                    gm_set_u32(R(29) + 1520, R(3));
                                    gm_set_u8(R(29) + 1572, R(3));
                                    gm_set_u32(R(29) + 1544, R(3));
                                    gm_set_u32(R(27) + 920, R(0));
                                } else {
                                    LFS(1, sp + 96);
                                    LFS(0, R(31) + 48);
                                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                                        R(0) = 7;
                                        gm_set_u32(R(29) + 1540, R(0));
                                        R(0) = R(27) + 932;
                                        R(3) = 0;
                                        gm_set_u32(R(29) + 1524, R(0));
                                        R(0) = 2;
                                        gm_set_u32(R(29) + 1520, R(3));
                                        gm_set_u8(R(29) + 1572, R(3));
                                        gm_set_u32(R(29) + 1544, R(3));
                                        gm_set_u32(R(27) + 920, R(0));
                                    }
                                }
                            }
                        }
                    } else {
                        R(3) = R(27);
                        BL(0x808DCDC4u, hle_fn_2_16FD20);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = 1;
                            gm_set_u32(R(27) + 920, R(0));
                        } else {
                            R(4) = (uint32_t)(int16_t)gm_u16(R(27) + 914);
                            R(3) = R(27) + 258;
                            R(5) = 15;
                            R(6) = 2048;
                            R(7) = 128;
                            BL(0x808DCDF0u, hle_fn_8015F200);
                            R(3) = (uint32_t)(int16_t)gm_u16(R(27) + 258);
                            R(0) = (uint32_t)(int16_t)gm_u16(R(27) + 914);
                            R(4) = (uint32_t)(int16_t)gm_u16(R(27) + 258);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            gm_set_u16(R(27) + 264, R(4));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                gm_set_u32(R(27) + 920, R(0));
                            }
                        }
                    }
                }
            } else {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24148);
                BL(0x808DCB78u, hle_fn_80101630);
                if (!((CMPS(R(3), 0) <= 0 || !((R(3) = R(27), BL(0x808DCB88u, hle_fn_2_170720), CMPS(R(3), 0) != 0))) && (R(3) = 0x80430000u, R(3) = gm_u32(R(3) - 24148), BL(0x808DCB9Cu, hle_fn_80101630), CMPS(R(3), 0) != 0))) {
                    R(3) = R(27);
                    BL(0x808DCBACu, hle_fn_2_16FD20);
                    if (CMPS(R(3), 0) != 0) {
                        R(4) = R(27);
                        R(3) = sp + 32;
                        BL(0x808DCBC0u, hle_fn_2_16FDD0);
                        R(3) = R(27);
                        R(4) = sp + 32;
                        BL(0x808DCBCCu, hle_fn_2_16FFD0);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0x80430000u;
                            R(3) = gm_u8(R(3) - 23987);
                            BL(0x808DCBE0u, hle_fn_800FD180);
                            R(3) = R(3) & 0xFFFFu;
                            R(4) = 0;
                            BL(0x808DCBECu, hle_fn_8006C500);
                            LFS(0, R(27) + 172);
                            R(0) = 1;
                            STFS(R(3) + 172, 0);
                            LFS(0, R(27) + 176);
                            STFS(R(3) + 176, 0);
                            LFS(0, R(27) + 180);
                            STFS(R(3) + 180, 0);
                            gm_set_u8(R(27) + 313, R(0));
                        }
                    } else {
                        R(3) = R(27);
                        BL(0x808DCC18u, fn_8006CC00);
                        R(3) = R(27);
                        BL(0x808DCC20u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                    }
                }
                R(0) = gm_u8(R(27) + 968);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = sp + 92;
                    R(4) = R(27) + 172;
                    BL(0x808DCC38u, hle_fn_800F9CD0);
                    R(3) = sp + 92;
                    BL(0x808DCC40u, hle_fn_800F9D30);
                    R(0) = gm_u32(R(27) + 980);
                    if (CMPS(R(0), 0) != 0) {
                        if (CMPS(R(0), 1) == 0) {
                            LFS(1, sp + 96);
                            LFS(0, R(31) + 20);
                            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                                NV_R(26, 1);
                            }
                        }
                    } else {
                        LFS(1, sp + 92);
                        LFS(0, R(31) + 20);
                        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                            NV_R(26, 1);
                        }
                    }
                    if (CMPS(R(26), 0) != 0) {
                        R(3) = gm_u32(R(27) + 484);
                        if (CMPS(R(3), 0) != 0) {
                            LFS(0, R(3) + 172);
                            STFS(R(27) + 956, 0);
                            LFS(0, R(3) + 176);
                            STFS(R(27) + 960, 0);
                            LFS(0, R(3) + 180);
                            STFS(R(27) + 964, 0);
                        } else {
                            R(3) = gm_u32(R(27) + 488);
                            if (CMPS(R(3), 0) != 0) {
                                LFS(0, R(3) + 172);
                                STFS(R(27) + 956, 0);
                                LFS(0, R(3) + 176);
                                STFS(R(27) + 960, 0);
                                LFS(0, R(3) + 180);
                                STFS(R(27) + 964, 0);
                            }
                        }
                        R(5) = gm_u32(R(27) + 0);
                        R(0) = 2;
                        R(4) = R(27) + 956;
                        R(3) = 0;
                        gm_set_u32(R(29) + 1540, R(0));
                        R(0) = 1;
                        gm_set_u32(R(29) + 1524, R(4));
                        gm_set_u32(R(29) + 1520, R(5));
                        gm_set_u8(R(29) + 1572, R(3));
                        gm_set_u32(R(29) + 1544, R(3));
                        gm_set_u8(R(27) + 968, R(0));
                    }
                }
                R(3) = R(27);
                BL(0x808DCD0Cu, hle_fn_2_16FD20);
                if (CMPS(R(3), 0) == 0) {
                    LFS(2, R(27) + 908);
                    LFS(0, R(27) + 180);
                    LFS(1, R(27) + 900);
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d - ctx->f[0].d);
                    LFS(0, R(27) + 172);
                    LFS(2, R(27) + 904);
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
                    LFS(1, R(27) + 176);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[3].d);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[1].d);
                    STFS(sp + 8, 4);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[4].d);
                    STFS(sp + 12, 2);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(sp + 16, 3);
                    BL(0x808DCD54u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                    LFS(0, R(31) + 92);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u8(R(3) - 23987);
                        BL(0x808DCD6Cu, hle_fn_800FD180);
                        R(3) = R(3) & 0xFFFFu;
                        R(4) = 0;
                        BL(0x808DCD78u, hle_fn_8006C500);
                        LFS(0, R(27) + 172);
                        R(0) = 1;
                        STFS(R(3) + 172, 0);
                        LFS(0, R(27) + 176);
                        STFS(R(3) + 176, 0);
                        LFS(0, R(27) + 180);
                        STFS(R(3) + 180, 0);
                        gm_set_u8(R(27) + 313, R(0));
                    }
                }
            }
        } else {
            R(0) = 1;
            gm_set_u8(R(27) + 313, R(0));
        }
    }
    R(11) = sp + 160;
}

/* 0x808DD000: (by use) */
static void sh_16f850(GM_CTX) {
    I2_FN(0x808DD000u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, R(4));
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(5), 0) != 0) {
            if (CMPS(R(4), 26) != 0) {
                if (CMPS(R(4), 63) != 0) {
                    if (CMPS(R(4), 148) != 0) {
                        if (CMPS(R(4), 149) == 0) {
                            R(0) = 0;
                            gm_set_u32(R(3) + 1176, R(0));
                            R(4) = 0x80430000u;
                            R(0) = gm_u8(R(4) - 23987);
                            if (CMPU(R(0), 0x7u) != 0) {
                                R(4) = 0x80980000u;
                                R(4) = R(4) + 17016;
                                R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 36);
                                gm_set_u32(R(3) + 1176, R(0));
                            }
                        }
                    } else {
                        R(0) = gm_u8(R(3) + 292);
                        if (!(CMPS(R(0), 0) == 0 || (R(4) = 0x80430000u, R(0) = gm_u8(R(4) - 23987), CMPU(R(0), 0x7u) == 0))) {
                            R(4) = 0x80980000u;
                            R(4) = R(4) + 17016;
                            LFS(0, R(4) + 24);
                            STFS(R(3) + 1212, 0);
                            R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 28);
                            gm_set_u32(R(3) + 1176, R(0));
                        } else {
                            R(0) = 0;
                            gm_set_u32(R(3) + 1176, R(0));
                        }
                    }
                } else {
                    BL(0x808DD060u, hle_fn_2_170560);
                }
            } else {
                R(0) = 0;
                gm_set_u8(R(3) + 928, R(0));
            }
        }
        if (CMPS(R(30), 63) != 0) {
            if (CMPS(R(30), 148) != 0) {
                if (CMPS(R(30), 149) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, R(0));
                } else {
                    R(0) = gm_u8(R(31) + 1216);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(R(31) + 1176);
                        if (CMPS(R(3), 0) > 0) {
                            R(0) = R(3) - 1;
                            gm_set_u32(R(31) + 1176, R(0));
                        } else {
                            R(12) = gm_u32(R(31) + 96);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808DD160u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
            } else {
                R(3) = gm_u32(R(31) + 1176);
                if (CMPS(R(3), 0) > 0) {
                    R(0) = R(3) - 1;
                    gm_set_u32(R(31) + 1176, R(0));
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808DD124u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            R(3) = R(31);
            BL(0x808DD0F4u, hle_fn_2_170590);
        }
    }
}

/* 0x808DD190: (by use) */
static void sh_16f9e0(GM_CTX) {
    I2_FN(0x808DD190u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2) || (R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 258), CMPS(R(5), R(4)) >= 0) || (R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1172), R(0) = R(0) + R(5), CMPS(R(0), R(4)) < 0))) {
        NV_R(31, 1);
        gm_set_u16(R(3) + 258, R(4));
    }
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 264);
    if (CMPS(R(4), R(0)) == 0) {
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1172);
        R(0) = R(4) + R(0);
        gm_set_u16(R(3) + 258, R(0));
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(3) + 264, R(0));
    R(3) = R(30);
    BL(0x808DD204u, fn_8006CC00);
    R(3) = R(30);
    BL(0x808DD20Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
}

/* 0x808DD230: (by use) */
static void sh_16fa80(GM_CTX) {
    I2_FN(0x808DD230u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(1, R(6) - 14028);
    NV_R(31, R(4));
    LFS(0, R(5) - 14024);
    R(4) = sp + 8;
    NV_R(30, R(3));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808DD270u, hle_fn_800F6410);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x808DD27Cu, hle_fn_2_170500);
    R(3) = 0x10000u;
    R(0) = 0;
    R(5) = divw((int32_t)R(3), (int32_t)R(31));
    STFS(R(30) + 268, 1);
    R(3) = 0x80980000u;
    R(4) = gm_u32(R(30) + 480);
    gm_set_u16(R(30) + 264, R(0));
    R(3) = R(3) + 17016;
    gm_set_u16(R(30) + 1172, R(5));
    LFS(1, R(4) + 172);
    STFS(R(30) + 172, 1);
    LFS(0, R(4) + 176);
    STFS(R(30) + 176, 0);
    LFS(0, R(4) + 180);
    STFS(R(30) + 180, 0);
    LFS(0, R(3) + 12);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(30) + 172, 0);
    LFS(1, R(4) + 176);
    LFS(0, R(3) + 8);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(30) + 176, 0);
}

/* 0x808DD2F0: (by use) */
static void sh_16fb40(GM_CTX) {
    I2_FN(0x808DD2F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x809A0000u;
    NV_R(31, 0x80980000u);
    NV_R(31, (R(31) + 16928));
    NV_R(28, R(3));
    R(0) = gm_u32(R(4) + 1800);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(31) + 436);
        NV_R(30, gm_u32(R(3) - 24180));
        R(3) = R(30);
        BL(0x808DD33Cu, hle_fn_80100430);
        R(4) = gm_u32(R(31) + 452);
        NV_R(29, R(3));
        R(3) = R(30);
        BL(0x808DD34Cu, hle_fn_80100430);
        R(4) = R(29) - R(3);
        R(3) = 24;
        R(0) = R(4) + 1;
        gm_set_u32(R(28) + 1136, R(0));
        BL(0x808DD360u, __nw__FUl_802B9210);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(7) = R(3);
        if (!(CR_BIT(ctx, 2))) {
            R(6) = R(31) + 88;
            R(4) = R(29);
            R(5) = gm_u8(R(6) + 92);
            LFS(1, R(6) + 100);
            BL(0x808DD380u, hle_fn_80105FD0);
            R(7) = R(3);
        }
        R(5) = 0x80370000u;
        R(3) = R(31) + 88;
        R(4) = R(5) + 32200;
        LFS(6, R(3) + 76);
        LFS(5, R(3) + 80);
        R(6) = 0x809A0000u;
        LFS(4, R(3) + 84);
        R(0) = 30;
        LFS(3, R(3) + 96);
        R(3) = 56;
        LFS(2, R(5) + 32200);
        LFS(1, R(4) + 4);
        LFS(0, R(4) + 8);
        gm_set_u32(R(6) + 1800, R(7));
        gm_set_u32(sp + 8, R(7));
        STFS(sp + 12, 6);
        STFS(sp + 16, 5);
        STFS(sp + 20, 4);
        gm_set_u32(sp + 24, R(0));
        STFS(sp + 28, 3);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        BL(0x808DD3E4u, __nw__FUl_802B9210);
        if (CMPS(R(3), 0) != 0) {
            BL(0x808DD3F0u, hle_fn_80103AC0);
        }
        R(4) = 0x809A0000u;
        gm_set_u32(R(4) + 1804, R(3));
        R(4) = sp + 8;
        BL(0x808DD400u, hle_fn_80103D40);
        R(3) = R(28);
        BL(0x808DD408u, hle_fn_2_16FC80);
    }
}

/* 0x808DD430: (by use) */
static void sh_16fc80(GM_CTX) {
    I2_FN(0x808DD430u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x809A0000u);
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(30) + 1800);
    NV_R(28, gm_u32(R(4) - 24180));
    NV_R(29, gm_u32(R(3) + 8));
    if (CMPS(R(29), 3) >= 0) {
        NV_R(27, 0);
        NV_R(31, 0x80980000u);
        for (;;) {
            if (CMPS(R(27), R(29)) < 0) {
                GM_LOOP();
                R(4) = gm_u32(R(31) + 17364);
                R(3) = R(28);
                R(5) = R(27);
                BL(0x808DD47Cu, hle_fn_801004B0);
                R(4) = R(3);
                R(3) = R(28);
                R(5) = sp + 8;
                BL(0x808DD48Cu, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
                R(3) = gm_u32(R(30) + 1800);
                R(4) = R(27);
                R(5) = sp + 8;
                BL(0x808DD49Cu, hle_fn_80106280);
                NV_R(27, (R(27) + 1));
                continue;
            }
            break;
        }
        R(3) = 0x809A0000u;
        R(3) = gm_u32(R(3) + 1800);
        BL(0x808DD4B4u, hle_fn_801062B0);
    }
    R(11) = sp + 48;
}

/* 0x808DD4D0: (by use) */
static void sh_16fd20(GM_CTX) {
    R(4) = 0x809A0000u;
    R(3) = 0;
    R(4) = gm_u32(R(4) + 1800);
    if (!(CMPS(R(4), 0) == 0 || (R(0) = gm_u32(R(4) + 8), CMPS(R(0), 3) < 0))) {
        R(3) = 1;
    }
}

/* 0x808DD500: (by use) */
static void sh_16fd50(GM_CTX) {
    I2_FN(0x808DD500u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(5) = 0x80940000u;
    R(0) = 0;
    R(6) = R(6) + 17016;
    LFS(1, R(5) - 14028);
    R(4) = 0x809A0000u;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1140, R(0));
    LFS(0, R(6) + 76);
    STFS(R(3) + 972, 0);
    STFS(R(3) + 976, 1);
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) + 1800);
    BL(0x808DD548u, hle_fn_80106B40);
    LFS(0, sp + 8);
    STFS(R(31) + 172, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 176, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 180, 0);
}

/* 0x808DD580: (by use) */
static void sh_16fdd0(GM_CTX) {
    R(4) = 0x80980000u;
    R(6) = 0x80430000u;
    R(5) = R(3);
    R(3) = gm_u32(R(6) - 24180);
    R(4) = gm_u32(R(4) + 17380);
    hle_fn_801006E0(ctx, base);
}

/* 0x808DD5A0: (by use) */
static void sh_16fdf0(GM_CTX) {
    I2_FN(0x808DD5A0u);
    R(4) = 0x809A0000u;
    R(5) = 0x80430000u;
    R(6) = 0x80980000u;
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) + 1800);
    NV_R(31, gm_u32(R(5) - 24180));
    R(5) = gm_u32(R(4) + 8);
    R(4) = gm_u32(R(6) + 17364);
    R(3) = R(31);
    R(5) = R(5) - 1;
    BL(0x808DD5E0u, hle_fn_801004B0);
    R(4) = R(3);
    R(3) = R(31);
    R(5) = R(30);
    BL(0x808DD5F0u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
}

/* 0x808DD610: (by use) */
static void sh_16fe60(GM_CTX) {
    I2_FN(0x808DD610u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 0x80980000u;
    NV_R(27, gm_u32(R(5) - 24180));
    NV_R(31, R(3));
    R(4) = gm_u32(R(4) + 16944);
    R(5) = 0;
    R(3) = R(27);
    BL(0x808DD644u, hle_fn_80100530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    gm_set_u8(R(31) + 1168, R(0));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            NV_R(28, R(3) + R(0));
        } else {
            NV_R(28, 0);
        }
        R(3) = R(28);
        BL(0x808DD674u, strlen_802DC69C);
        NV_R(30, 0x80980000u);
        NV_R(29, R(3));
        R(3) = gm_u32(R(30) + 16944);
        BL(0x808DD684u, strlen_802DC69C);
        NV_R(29, R(29) - R(3));
        R(3) = R(29);
        BL(0x808DD690u, __nwa__FUl_802B9250);
        NV_R(26, R(3));
        R(3) = gm_u32(R(30) + 16944);
        BL(0x808DD69Cu, strlen_802DC69C);
        R(0) = R(3);
        R(3) = R(26);
        R(5) = R(29);
        R(4) = R(28) + R(0);
        BL(0x808DD6B0u, strncpy_802E19F8);
        R(3) = R(26);
        BL(0x808DD6B8u, atoi_802E2108);
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80940000u;
        { uint32_t ea_ = R(4) - 13912; ctx->f[1].u = ld64(base, ea_); }
        R(3) = R(27);
        gm_set_u32(sp + 8, R(0));
        R(4) = R(28);
        R(5) = R(31) + 1152;
        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 1164, 0);
        BL(0x808DD6ECu, hle_fn_801006E0);
        R(4) = 0x80980000u;
        LFS(3, R(31) + 1152);
        R(4) = R(4) + 17016;
        LFS(2, R(31) + 1156);
        LFS(0, R(4) + 164);
        R(0) = 1;
        LFS(1, R(31) + 1160);
        R(3) = R(26);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
        STFS(R(31) + 1152, 0);
        LFS(0, R(4) + 168);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
        STFS(R(31) + 1156, 0);
        LFS(0, R(4) + 172);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        gm_set_u8(R(31) + 1168, R(0));
        STFS(R(31) + 1160, 0);
        BL(0x808DD734u, hle___dla__FPv);
    } else {
        R(4) = 0x80370000u;
        R(3) = 0x80940000u;
        LFS(0, R(4) + 32200);
        R(4) = R(4) + 32200;
        STFS(R(31) + 1152, 0);
        LFS(0, R(3) - 14028);
        LFS(1, R(4) + 4);
        STFS(R(31) + 1156, 1);
        LFS(1, R(4) + 8);
        STFS(R(31) + 1160, 1);
        STFS(R(31) + 1164, 0);
    }
    R(11) = sp + 48;
}

/* 0x808DD780: (by use) */
static void sh_16ffd0(GM_CTX) {
    I2_FN(0x808DD780u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x809A0000u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(31) + 1804);
    BL(0x808DD7A4u, hle_fn_80103D90);
    R(3) = gm_u32(R(31) + 1804);
    BL(0x808DD7ACu, hle_fn_80103B40);
    R(4) = gm_u32(R(31) + 1804);
    NV_R(31, R(3));
    R(3) = sp + 20;
    BL(0x808DD7BCu, hle_fn_80103C80);
    R(3) = sp + 20;
    R(4) = R(30) + 172;
    BL(0x808DD7C8u, fn_801C1650);
    BL(0x808DD7CCu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80940000u;
    LFS(0, R(3) - 14028);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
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
        BL(0x808DD818u, hle_fn_800F6410);
    }
    LFS(0, sp + 20);
    R(3) = R(31);
    STFS(R(30) + 172, 0);
    LFS(0, sp + 24);
    STFS(R(30) + 176, 0);
    LFS(0, sp + 28);
    STFS(R(30) + 180, 0);
}

/* 0x808DD850: (by use) */
static void sh_1700a0(GM_CTX) {
    I2_FN(0x808DD850u);
    NV_R(31, 0x80980000u);
    NV_R(31, (R(31) + 16928));
    NV_R(29, R(3));
    R(3) = R(3) + 984;
    BL(0x808DD87Cu, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(3) = R(29) + 1040;
    BL(0x808DD884u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(3) = R(29) + 416;
    R(4) = R(29) + 984;
    R(6) = R(31) + 576;
    R(5) = 5;
    R(7) = 0;
    BL(0x808DD89Cu, bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption_800DFB00);
    R(3) = R(29) + 416;
    R(4) = R(29) + 1040;
    R(6) = R(31) + 772;
    R(5) = 13;
    R(7) = 0;
    BL(0x808DD8B4u, bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption_800DFB00);
    NV_R(30, 0x80940000u);
    R(3) = R(29) + 1096;
    LFS(1, R(30) - 14024);
    R(5) = R(29) + 984;
    R(4) = 0;
    BL(0x808DD8CCu, hle_fn_801656C0);
    LFS(1, R(30) - 14024);
    R(3) = R(29) + 1096;
    R(5) = R(29) + 1040;
    R(4) = 1;
    BL(0x808DD8E0u, hle_fn_801656C0);
    NV_R(31, (R(31) + 88));
    R(3) = R(29) + 1040;
    LFS(1, R(31) + 72);
    BL(0x808DD8F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 68);
    R(3) = R(29) + 984;
    BL(0x808DD8FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(30) - 14024);
    R(3) = R(29) + 416;
    R(4) = R(29) + 1096;
    BL(0x808DD90Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x808DD930: (by use) */
static void sh_170180(GM_CTX) {
    I2_FN(0x808DD930u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, 0x80940000u);
    NV_R(30, (R(30) - 14048));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1144);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 8) != 0) {
            if (CMPS(R(0), 9) != 0) {
                if (CMPS(R(0), 10) != 0) {
                    if (CMPS(R(0), 11) != 0) {
                        if (CMPS(R(0), 12) == 0) {
                            R(0) = gm_u8(R(3) + 1168);
                            R(4) = 0;
                            gm_set_u8(R(3) + 292, R(4));
                            if (!(CMPS(R(0), 0) == 0 || (R(3) = 3, BL(0x808DDC5Cu, hle_fn_2_16E540), CMPS(R(3), 0) == 0))) {
                                R(4) = 0x809A0000u;
                                R(0) = R(3) + 172;
                                gm_set_u32(R(4) + 1812, R(0));
                                R(0) = 1;
                                R(4) = 0x809A0000u;
                                gm_set_u8(R(3) + 292, R(0));
                                R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 1808);
                                R(0) = R(0) & 0xFFFFFFFEu;
                                gm_set_u16(R(4) + 1808, R(0));
                            }
                            NV_R(31, 1);
                        }
                    } else {
                        R(4) = gm_u32(R(3) + 1176);
                        if (CMPS(R(4), 0) > 0) {
                            R(0) = R(4) - 1;
                            gm_set_u32(R(3) + 1176, R(0));
                        } else {
                            R(0) = 12;
                            gm_set_u32(R(3) + 1144, R(0));
                        }
                    }
                } else {
                    BL(0x808DDB58u, fn_8006CC00);
                    R(3) = R(29);
                    BL(0x808DDB60u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                    R(3) = 0x80980000u;
                    R(0) = gm_u8(R(29) + 1168);
                    R(3) = R(3) + 17016;
                    LFS(1, R(29) + 268);
                    LFS(0, R(3) + 144);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(29) + 268, 0);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(30) + 144);
                        LFS(3, R(29) + 176);
                        LFS(0, R(30) + 148);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[3].d);
                        LFS(1, R(30) + 116);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                        STFS(R(29) + 176, 0);
                    }
                    R(0) = gm_u8(R(29) + 1168);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(1, R(29) + 1152);
                        LFS(0, R(29) + 172);
                        LFS(3, R(29) + 1160);
                        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
                        LFS(2, R(29) + 1156);
                        STFS(sp + 8, 1);
                        STFS(sp + 12, 2);
                        STFS(sp + 16, 3);
                        R(0) = ctx->cr;
                        R(0) = rotl32(R(0), 2) & 0x1u;
                    }
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = 0x80980000u;
                        LFS(1, R(29) + 268);
                        R(3) = R(3) + 17016;
                        LFS(0, R(3) + 148);
                        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                        R(0) = ctx->cr;
                        R(0) = rotl32(R(0), 2) & 0x1u;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 5;
                        R(0) = 11;
                        gm_set_u32(R(29) + 1176, R(3));
                        gm_set_u32(R(29) + 1144, R(0));
                    }
                }
            } else {
                R(4) = 0x80980000u;
                R(0) = 10;
                R(4) = R(4) + 17016;
                LFS(0, R(4) + 140);
                STFS(R(3) + 268, 0);
                gm_set_u32(R(3) + 1144, R(0));
            }
        } else {
            R(6) = gm_u32(R(3) + 1176);
            if (CMPS(R(6), 0) > 0) {
                R(4) = 0x80980000u;
                R(0) = 0x43300000u;
                R(4) = R(4) + 17016;
                gm_set_u32(sp + 48, R(0));
                R(5) = (uint32_t)(int16_t)gm_u16(R(4) + 124);
                R(0) = R(6) - 1;
                LFS(0, R(4) + 8);
                R(4) = 0x80430000u;
                R(5) = R(5) ^ 0x80000000u;
                gm_set_u32(sp + 52, R(5));
                LFS(3, R(30) + 112);
                { uint32_t ea_ = R(30) + 136; ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 48; ctx->f[1].u = ld64(base, ea_); }
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
                LFS(0, R(3) + 176);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
                gm_set_u32(R(3) + 1176, R(0));
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d / ctx->f[1].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                STFS(R(3) + 176, 0);
                R(0) = gm_u8(R(4) - 23987);
                if (CMPU(R(0), 0x2u) == 0) {
                    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1172);
                    R(5) = 1;
                    BL(0x808DDB18u, hle_fn_800F64C0);
                }
            } else {
                R(4) = 0x80980000u;
                R(0) = 9;
                R(4) = R(4) + 17016;
                R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 158);
                gm_set_u32(R(3) + 1176, R(4));
                gm_set_u32(R(3) + 1144, R(0));
            }
        }
    } else {
        R(4) = gm_u32(R(3) + 1176);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1176, R(0));
            R(3) = 626;
            R(4) = 0;
            BL(0x808DD9B0u, hle_fn_8006C500);
            gm_set_u32(R(29) + 480, R(3));
            R(5) = 0x80980000u;
            R(4) = 0x80370000u;
            LFS(2, R(30) + 112);
            LFS(0, R(3) + 172);
            R(5) = R(5) + 17016;
            STFS(R(29) + 172, 0);
            R(4) = R(4) + 32212;
            LFS(0, R(3) + 176);
            STFS(R(29) + 176, 0);
            LFS(1, R(3) + 180);
            STFS(R(29) + 180, 1);
            LFS(0, R(5) + 12);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(29) + 180, 0);
            LFS(1, R(5) + 8);
            LFS(0, R(3) + 176);
            R(3) = R(29);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            STFS(R(29) + 176, 0);
            BL(0x808DDA08u, hle_fn_800F6410);
            R(0) = gm_u8(R(29) + 1168);
            if (CMPS(R(0), 0) != 0) {
                LFS(5, R(29) + 1160);
                R(3) = R(29);
                LFS(4, R(29) + 1156);
                R(4) = sp + 20;
                LFS(3, R(29) + 1152);
                LFS(2, R(29) + 180);
                LFS(1, R(29) + 176);
                LFS(0, R(29) + 172);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d - ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d - ctx->f[1].d);
                STFS(sp + 32, 3);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                STFS(sp + 36, 4);
                STFS(sp + 40, 5);
                STFS(sp + 20, 0);
                STFS(sp + 24, 1);
                STFS(sp + 28, 2);
                BL(0x808DDA5Cu, hle_fn_800F6410);
            }
        } else {
            R(4) = 0x80430000u;
            R(0) = gm_u8(R(4) - 23987);
            if (CMPU(R(0), 0x2u) == 0) {
                R(4) = 0x80980000u;
                R(5) = 3000;
                R(4) = R(4) + 17016;
                R(0) = (uint32_t)(int16_t)gm_u16(R(4) + 124);
                R(0) = divw((int32_t)R(5), (int32_t)R(0));
                gm_set_u16(R(3) + 1172, R(0));
            }
            R(4) = 0x80980000u;
            R(0) = 8;
            R(4) = R(4) + 17016;
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + 124);
            gm_set_u32(R(3) + 1176, R(4));
            gm_set_u32(R(3) + 1144, R(0));
        }
    }
    R(3) = R(31);
}

/* 0x808DDCB0: (by use) */
static void sh_170500(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x808DDCB0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(5) = 0x80940000u;
    R(3) = R(4) ^ 0x80000000u;
    R(6) = R(6) + 17016;
    LFS(1, R(5) - 13888);
    LFS(0, R(6) + 12);
    R(4) = 0x80940000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d * ctx->f[0].d);
    R(3) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = R(4) - 13896; ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = R(3) - 13912; ctx->f[1].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[2].d = ctx->f[2].d * ctx->f[3].d;
    ctx->f[0].d = ctx->f[0].d - ctx->f[1].d;
    ctx->f[1].d = ctx->f[2].d / ctx->f[0].d;
    ctx->f[1].d = frsp(ctx->f[1].d);
}

/* 0x808DDD10: (by use) */
static void sh_170560(GM_CTX) {
    R(5) = 0x80980000u;
    R(0) = 6;
    R(5) = R(5) + 17016;
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + 118);
    gm_set_u32(R(3) + 1176, R(4));
    gm_set_u32(R(3) + 1184, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 158);
    gm_set_u32(R(3) + 1176, R(0));
}

/* 0x808DDD40: (by use) */
static void sh_170590(GM_CTX) {
    I2_FN(0x808DDD40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1184);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 3) != 0) {
            if (CMPS(R(0), 6) != 0) {
                if (CMPS(R(0), 7) != 0) {
                    if (CMPS(R(0), 8) == 0) {
                        R(4) = 0x80430000u;
                        R(5) = 2;
                        R(4) = gm_u32(R(4) - 24708);
                        R(0) = 1;
                        gm_set_u32(R(4) + 880, R(5));
                        gm_set_u8(R(3) + 313, R(0));
                    }
                } else {
                    BL(0x808DDE5Cu, fn_8006CC00);
                    R(3) = R(31);
                    BL(0x808DDE64u, hle_UpdateObjectPosBasedOnSpeedValues_real);
                    R(3) = 0x80980000u;
                    LFS(1, R(31) + 268);
                    R(3) = R(3) + 17016;
                    LFS(0, R(3) + 144);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 268, 1);
                    LFS(0, R(3) + 148);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                        R(0) = 8;
                        gm_set_u32(R(31) + 1184, R(0));
                    }
                }
            } else {
                R(4) = gm_u32(R(3) + 1176);
                if (CMPS(R(4), 0) > 0) {
                    R(0) = R(4) - 1;
                    gm_set_u32(R(3) + 1176, R(0));
                } else {
                    R(0) = 7;
                    R(4) = 0x80980000u;
                    gm_set_u32(R(3) + 1184, R(0));
                    R(4) = R(4) + 17016;
                    LFS(0, R(4) + 140);
                    STFS(R(3) + 268, 0);
                }
            }
        } else {
            R(7) = 0x80980000u;
            R(0) = 0x43300000u;
            R(7) = R(7) + 17016;
            R(6) = 0x80940000u;
            R(5) = (uint32_t)(int16_t)gm_u16(R(7) + 124);
            R(4) = 0x80940000u;
            gm_set_u32(sp + 8, R(0));
            R(0) = R(5) ^ 0x80000000u;
            LFS(3, R(6) - 13936);
            gm_set_u32(sp + 12, R(0));
            LFS(0, R(7) + 8);
            { uint32_t ea_ = R(4) - 13912; ctx->f[2].u = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; ctx->f[1].u = ld64(base, ea_); }
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
            LFS(0, R(3) + 176);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[2].d);
            LFS(1, R(3) + 1192);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[2].d);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
            STFS(R(3) + 176, 2);
            LFS(0, R(7) + 128);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(3) + 1192, 0);
            LFS(0, R(7) + 132);
            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                R(0) = 6;
                gm_set_u32(R(3) + 1184, R(0));
                R(0) = (uint32_t)(int16_t)gm_u16(R(7) + 158);
                gm_set_u32(R(3) + 1176, R(0));
            }
        }
    } else {
        R(4) = gm_u32(R(3) + 1176);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1176, R(0));
        } else {
            R(0) = 3;
            gm_set_u32(R(3) + 1184, R(0));
        }
    }
}

/* 0x808DDEC0: (by use) */
static void sh_170710(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1200, R(0));
}

/* 0x808DDED0: (by use) */
static void sh_170720(GM_CTX) {
    I2_FN(0x808DDED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1200);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                if (CMPS(R(0), 3) != 0) {
                    if (CMPS(R(0), 4) == 0) {
                        NV_R(31, 1);
                    }
                } else {
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 24160);
                    BL(0x808DDFC4u, hle_fn_2_19E0C0);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 4;
                        gm_set_u32(R(30) + 1200, R(0));
                    }
                }
            } else {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                R(4) = gm_u32(R(4) - 24180);
                BL(0x808DDF98u, hle_fn_2_175740);
                R(3) = 0x80430000u;
                R(4) = R(30) + 172;
                R(3) = gm_u32(R(3) - 24160);
                R(5) = sp + 8;
                BL(0x808DDFACu, hle_fn_2_19DF10);
                R(0) = 3;
                gm_set_u32(R(30) + 1200, R(0));
            }
        } else {
            R(4) = gm_u32(R(3) + 1176);
            if (CMPS(R(4), 0) > 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1176, R(0));
            } else {
                R(0) = 2;
                gm_set_u32(R(3) + 1200, R(0));
            }
        }
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 20;
        R(4) = gm_u32(R(4) - 24180);
        BL(0x808DDF2Cu, hle_fn_2_175740);
        R(3) = R(30);
        R(4) = sp + 20;
        BL(0x808DDF38u, hle_fn_2_170850);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 2;
            R(3) = 0x80980000u;
            gm_set_u32(R(30) + 1200, R(0));
            R(3) = R(3) + 17016;
            R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 160);
            gm_set_u32(R(30) + 1176, R(0));
        } else {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x808DE000: (by use) */
static void sh_170850(GM_CTX) {
    I2_FN(0x808DE000u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x808DE020u, hle_fn_800FC040);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(3), 1) == 0) {
            LFS(1, R(31) + 0);
            LFS(0, R(30) + 172);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(0) = 1;
            }
        }
    } else {
        LFS(1, R(31) + 8);
        LFS(0, R(30) + 180);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(0) = 1;
        }
    }
    R(3) = R(0);
}

/* 0x808DE080: (by use) */
static void sh_1708d0(GM_CTX) {
    I2_FN(0x808DE080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 292);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80940000u;
        gm_set_u8(R(3) + 1208, R(4));
        LFS(1, R(5) - 14028);
        R(4) = 1;
        R(3) = gm_u32(R(3) + 1204);
        R(5) = (uint32_t)-1;
        BL(0x808DE0BCu, hle_fn_801038F0);
        R(5) = 0x80980000u;
        R(3) = sp + 8;
        R(4) = R(31) + 416;
        R(5) = R(5) + 17400;
        BL(0x808DE0D0u, hle_fn_800FC4F0);
        R(4) = 0x80940000u;
        R(3) = 0x80430000u;
        LFS(0, R(4) - 13884);
        R(5) = sp + 8;
        LFS(1, sp + 12);
        R(4) = 41;
        R(3) = gm_u32(R(3) - 23956);
        R(6) = 0;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        R(7) = 0;
        STFS(sp + 12, 0);
        BL(0x808DE100u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 0x80430000u;
        R(5) = sp + 8;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 60;
        R(6) = 1;
        BL(0x808DE118u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    }
}

/* 0x808DE130: (by use) */
static void sh_170980(GM_CTX) {
    I2_FN(0x808DE130u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 644;
    BL(0x808DE154u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, R(3));
    for (;;) {
        if (CMPS(R(31), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            R(0) = gm_u8(R(31) + 292);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x808DE174u, hle_fn_2_1708D0);
            }
            R(4) = R(31);
            R(3) = 644;
            BL(0x808DE180u, hle_search__7fBase_cF6ActorsP7fBase_c);
            NV_R(31, R(3));
            continue;
        }
    }
}

/* 0x808DE1B0: (by use) */
static void sh_170a00(GM_CTX) {
    I2_FN(0x808DE1B0u);
    gptr sp = gm_frame_sp;
    R(3) = 644;
    R(4) = 0;
    BL(0x808DE1D0u, hle_search__7fBase_cF6ActorsP7fBase_c);
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(3), 0) != 0) {
            GM_LOOP();
            gm_set_u8(R(3) + 292, R(31));
            R(4) = R(3);
            R(3) = 644;
            BL(0x808DE1E8u, hle_search__7fBase_cF6ActorsP7fBase_c);
            continue;
        }
        break;
    }
    R(7) = 0x80940000u;
    { uint32_t ea_ = R(7) + -13880; R(6) = gm_u32(ea_); R(7) = ea_; }
    gm_set_u32(sp + 8, R(6));
    NV_R(31, (sp + 8));
    R(5) = gm_u32(R(7) + 4);
    NV_R(30, 0);
    R(4) = gm_u32(R(7) + 8);
    R(3) = gm_u32(R(7) + 12);
    R(0) = gm_u32(R(7) + 16);
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 16, R(4));
    gm_set_u32(sp + 20, R(3));
    gm_set_u32(sp + 24, R(0));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x808DE22Cu, hle_fn_2_16E540);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(3) + 292, R(0));
            BL(0x808DE240u, hle_fn_2_170AC0);
            return;
        } else {
            NV_R(30, (R(30) + 1));
            NV_R(31, (R(31) + 4));
            if (CMPU(R(30), 0x5u) >= 0) {
                return;
            } else {
                GM_LOOP();
                continue;
            }
        }
    }
}

/* 0x808DE270: (by use) */
static void sh_170ac0(GM_CTX) {
    R(4) = 0x809A0000u;
    R(0) = 0;
    R(4) = R(4) + 1784;
    gm_set_u16(R(4) + 24, R(0));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 0) == 0 || !(CMPS(R(0), 2) != 0)) {
        R(0) = 0;
        R(0) = R(0) | 0x1u;
        gm_set_u16(R(4) + 24, R(0));
    }
    R(9) = R(3) + 172;
    gm_set_u32(R(4) + 28, R(9));
    R(3) = 0x80430000u;
    R(6) = R(4) + 32;
    LFS(0, R(9) + 0);
    R(5) = R(4) + 24;
    STFS(R(4) + 32, 0);
    R(4) = 36;
    R(3) = gm_u32(R(3) - 23940);
    R(7) = 1;
    LFS(0, R(9) + 4);
    R(8) = 1;
    STFS(R(6) + 4, 0);
    LFS(0, R(9) + 8);
    STFS(R(6) + 8, 0);
    hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii(ctx, base);
}

/* 0x808DE2E0: (by use) */
static void sh_170b30(GM_CTX) {
    I2_FN(0x808DE2E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x809A0000u);
    NV_R(27, R(3));
    NV_R(30, (R(30) + 1784));
    R(5) = gm_u32(R(30) + 28);
    if (CMPS(R(5), 0) != 0) {
        LFS(0, R(5) + 0);
        R(4) = R(30) + 32;
        STFS(R(30) + 32, 0);
        LFS(0, R(5) + 4);
        STFS(R(4) + 4, 0);
        LFS(0, R(5) + 8);
        STFS(R(4) + 8, 0);
    }
    R(0) = gm_u8(R(3) + 292);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 4);
        NV_R(31, 0x80430000u);
        NV_R(29, gm_u32(R(31) - 24160));
        NV_R(28, 0);
        R(0) = R(0) & 0xFu;
        if (!(CMPS(R(0), 3) < 0 || !(CMPS(R(0), 4) <= 0))) {
            R(3) = R(29);
            BL(0x808DE3ACu, hle_fn_2_199480);
            if ((CMPS(R(3), 37) == 0 || !((R(0) = gm_u8(R(29) + 396), CMPS(R(0), 0) == 0) || (R(3) = gm_u32(R(31) - 24160), BL(0x808DE3C8u, hle_fn_2_1994A0), CMPS(R(3), 37) != 0))) && !((R(3) = R(27), BL(0x808DE3D8u, hle_fn_2_170C70), CMPS(R(3), 0) == 0))) {
                NV_R(28, 1);
            }
        } else {
            if (!(CMPS(R(0), 1) != 0 || !(((R(3) = R(29), BL(0x808DE368u, hle_fn_2_199480), CMPS(R(3), 23) == 0) || !((R(0) = gm_u8(R(29) + 396), CMPS(R(0), 0) == 0) || (R(3) = R(29), BL(0x808DE384u, hle_fn_2_1994A0), CMPS(R(3), 23) != 0))) && !((R(3) = R(27), BL(0x808DE394u, hle_fn_2_170C70), CMPS(R(3), 0) == 0))))) {
                NV_R(28, 1);
            }
        }
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 24);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        R(0) = R(3) & 0xFFFFFFFDu;
        R(0) = (uint32_t)(int16_t)R(0);
        if (!(CR_BIT(ctx, 2))) {
            R(0) = R(3) | 0x2u;
        }
        gm_set_u16(R(30) + 24, R(0));
    }
    R(11) = sp + 32;
}

/* 0x808DE420: (by use) */
static void sh_170c70(GM_CTX) {
    I2_FN(0x808DE420u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    LFS(1, R(31) - 14028);
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(4) + 180);
    LFS(2, R(4) + 172);
    STFS(sp + 20, 2);
    STFS(sp + 28, 0);
    STFS(sp + 24, 1);
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPS(R(0), 1) == 0) {
        R(3) = 626;
        R(4) = 0;
        BL(0x808DE470u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 172);
            STFS(sp + 8, 0);
            LFS(0, R(31) - 14028);
            LFS(1, R(3) + 176);
            STFS(sp + 12, 1);
            LFS(1, R(3) + 180);
            STFS(sp + 16, 1);
            STFS(sp + 12, 0);
        } else {
            R(3) = 0;
            return;
        }
    } else {
        LFS(0, R(3) + 172);
        STFS(sp + 8, 0);
        LFS(0, R(3) + 176);
        STFS(sp + 12, 0);
        LFS(0, R(3) + 180);
        STFS(sp + 16, 0);
        STFS(sp + 12, 1);
    }
    R(3) = sp + 20;
    R(4) = sp + 8;
    BL(0x808DE4CCu, fn_801C1650);
    BL(0x808DE4D0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80940000u;
    LFS(0, R(3) - 13860);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x808DE500: the unit's static init */
static void sh_sinit(GM_CTX) {
    I2_FN(0x808DE500u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80980000u;
    R(4) = 0x808E0000u;
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(3) - 12436);
    R(6) = R(6) + 16964;
    NV_R(31, 0x80940000u);
    NV_R(31, (R(31) - 14048));
    R(4) = R(4) - 6640;
    NV_R(30, 0x809A0000u);
    LFS(2, R(31) + 192);
    NV_R(30, (R(30) + 1784));
    LFS(1, R(31) + 196);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 200);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808DE570u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 296);
    R(3) = 0x80370000u;
    R(4) = R(3) + 32200;
    LFS(4, R(3) + 32200);
    R(5) = 0x80430000u;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    R(0) = gm_u32(R(5) - 12412);
    R(3) = R(30) + 32;
    LFS(2, R(4) + 8);
    LFS(3, R(4) + 4);
    gm_set_u32(R(30) + 12, R(0));
    STFS(R(30) + 32, 4);
    STFS(R(3) + 4, 3);
    STFS(R(3) + 8, 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80980000u;
        LFS(1, R(31) + 20);
        R(3) = R(3) + 17016;
        LFS(0, R(31) + 204);
        R(0) = 1;
        STFS(R(3) + 40, 4);
        STFS(R(3) + 44, 3);
        STFS(R(3) + 48, 2);
        STFS(R(3) + 52, 4);
        STFS(R(3) + 56, 3);
        STFS(R(3) + 60, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
        STFS(R(3) + 164, 1);
        STFS(R(3) + 168, 0);
        STFS(R(3) + 172, 1);
        gm_set_u8(R(30) + 296, R(0));
    }
}

/* 0x808DE610: the unit's static destroy */
static void sh_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 16964;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

static void wk_test_actor(GM_CTX);     /* (below: RT_TEST_WMACTOR) */
static void wk_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=wmkinoko) */

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
GM_HLE_INT (fn_2_16A120, 0, 0) { kb_build(GM_PASS); }
GM_HLE_INT (fn_2_16A150, A(0), OBJ_SIZE) { kb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16A1D0, A(0), OBJ_SIZE) { kb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16A280, A(0), OBJ_SIZE) { kb_create(GM_PASS); }
GM_HLE_INT (fn_2_16A310, A(0), OBJ_SIZE) { kb_execute(GM_PASS); }
GM_HLE_INT (fn_2_16A410, A(0), OBJ_SIZE) { kb_draw(GM_PASS); }
GM_HLE_INT (fn_2_16A440, A(0), OBJ_SIZE) { kb_16a440(GM_PASS); }
GM_HLE_INT (fn_2_16A580, A(0), OBJ_SIZE) { kb_16a580(GM_PASS); }
GM_HLE_INT (fn_2_16A630, A(0), OBJ_SIZE) { kb_16a630(GM_PASS); }
GM_HLE_INT (fn_2_16A770, A(0), OBJ_SIZE) { kb_16a770(GM_PASS); }
GM_HLE_INT (fn_2_16A780, A(0), OBJ_SIZE) { kb_state0(GM_PASS); }
GM_HLE_INT (fn_2_16A790, A(0), OBJ_SIZE) { kb_16a790(GM_PASS); }
GM_HLE_INT (fn_2_16A870, A(0), OBJ_SIZE) { kb_state1(GM_PASS); }
GM_HLE_INT (fn_2_16A920, A(0), OBJ_SIZE) { kb_16a920(GM_PASS); }
GM_HLE_INT (fn_2_16A990, A(0), OBJ_SIZE) { kb_state2(GM_PASS); }
GM_HLE_INT (fn_2_16AA10, A(0), OBJ_SIZE) { kb_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_16AD00, A(0), OBJ_SIZE) { kb_16ad00(GM_PASS); }
GM_HLE_INT (fn_2_16AD60, A(0), OBJ_SIZE) { kb_16ad60(GM_PASS); }
GM_HLE_INT (fn_2_16ADC0, A(0), OBJ_SIZE) { kb_16adc0(GM_PASS); }
GM_HLE_INT (fn_2_16AE40, A(0), OBJ_SIZE) { kb_16ae40(GM_PASS); }
GM_HLE_INT (fn_2_16AEC0, A(0), OBJ_SIZE) { kb_16aec0(GM_PASS); }
GM_HLE_INT (fn_2_16AF20, A(0), OBJ_SIZE) { kb_16af20(GM_PASS); }
GM_HLE_INT (fn_2_16AF70, A(0), OBJ_SIZE) { kb_16af70(GM_PASS); }
GM_HLE_INT (fn_2_16AF80, A(0), OBJ_SIZE) { kb_16af80(GM_PASS); }
GM_HLE_INT (fn_2_16B010, 0, 0) { kb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16B0A0, 0, 0) { kb_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16B0C0, 0, 0) { k1_build(GM_PASS); }
GM_HLE_INT (fn_2_16B0F0, A(0), OBJ_SIZE) { k1_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16B140, A(0), OBJ_SIZE) { k1_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16B1A0, A(0), OBJ_SIZE) { k1_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_16B1B0, A(0), OBJ_SIZE) { k1_vf78(GM_PASS); }
GM_HLE_INT (fn_2_16B1C0, A(0), OBJ_SIZE) { k1_vf80(GM_PASS); }
GM_HLE_INT (fn_2_16B1E0, A(0), OBJ_SIZE) { k1_vf84(GM_PASS); }
GM_HLE_INT (fn_2_16B1F0, 0, 0) { k1_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16B280, 0, 0) { k1_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16B2A0, 0, 0) { kn_build(GM_PASS); }
GM_HLE_INT (fn_2_16B2D0, A(0), OBJ_SIZE) { kn_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16B380, A(0), OBJ_SIZE) { kn_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16B440, A(0), OBJ_SIZE) { kn_create(GM_PASS); }
GM_HLE_INT (fn_2_16B4B0, A(0), OBJ_SIZE) { wk_selftest(GM_PASS); wk_test_actor(GM_PASS); kn_execute(GM_PASS); }
GM_HLE_INT (fn_2_16B5A0, A(0), OBJ_SIZE) { kn_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_16B5B0, A(0), OBJ_SIZE) { kn_draw(GM_PASS); }
GM_HLE_INT (fn_2_16B5E0, A(0), OBJ_SIZE) { kn_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_16B5F0, A(0), OBJ_SIZE) { kn_16b5f0(GM_PASS); }
GM_HLE_INT (fn_2_16B880, A(0), OBJ_SIZE) { kn_vf80(GM_PASS); }
GM_HLE_INT (fn_2_16B890, A(0), OBJ_SIZE) { kn_16b890(GM_PASS); }
GM_HLE_INT (fn_2_16B940, A(0), OBJ_SIZE) { kn_16b940(GM_PASS); }
GM_HLE_INT (fn_2_16B950, A(0), OBJ_SIZE) { kn_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_16BCA0, A(0), OBJ_SIZE) { kn_vf84(GM_PASS); }
GM_HLE_INT (fn_2_16BCB0, A(0), OBJ_SIZE) { kn_vf78(GM_PASS); }
GM_HLE_INT (fn_2_16BCC0, 0, 0) { kn_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16BD50, 0, 0) { kn_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16BD70, 0, 0) { kr_build(GM_PASS); }
GM_HLE_INT (fn_2_16BDA0, A(0), OBJ_SIZE) { kr_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16BDE0, A(0), OBJ_SIZE) { kr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16BE40, A(0), OBJ_SIZE) { kr_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_16BE50, A(0), OBJ_SIZE) { kr_vf78(GM_PASS); }
GM_HLE_INT (fn_2_16BE60, A(0), OBJ_SIZE) { kr_vf80(GM_PASS); }
GM_HLE_INT (fn_2_16BE80, A(0), OBJ_SIZE) { kr_vf84(GM_PASS); }
GM_HLE_INT (fn_2_16BE90, 0, 0) { kr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16BF20, 0, 0) { kr_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16BF40, 0, 0) { ks_build(GM_PASS); }
GM_HLE_INT (fn_2_16BF70, A(0), OBJ_SIZE) { ks_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16BFC0, A(0), OBJ_SIZE) { ks_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16C020, A(0), OBJ_SIZE) { ks_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_16C030, A(0), OBJ_SIZE) { ks_vf78(GM_PASS); }
GM_HLE_INT (fn_2_16C040, A(0), OBJ_SIZE) { ks_vf80(GM_PASS); }
GM_HLE_INT (fn_2_16C060, A(0), OBJ_SIZE) { ks_vf84(GM_PASS); }
GM_HLE_INT (fn_2_16C070, 0, 0) { ks_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16C100, 0, 0) { ks_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16C120, 0, 0) { kp_build(GM_PASS); }
GM_HLE_INT (fn_2_16C150, A(0), OBJ_SIZE) { kp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16C190, A(0), OBJ_SIZE) { kp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16C240, A(0), OBJ_SIZE) { kp_create(GM_PASS); }
GM_HLE_INT (fn_2_16C2C0, A(0), OBJ_SIZE) { kp_execute(GM_PASS); }
GM_HLE_INT (fn_2_16C370, A(0), OBJ_SIZE) { kp_draw(GM_PASS); }
GM_HLE_INT (fn_2_16C3B0, A(0), OBJ_SIZE) { kp_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_16C3C0, A(0), OBJ_SIZE) { kp_16c3c0(GM_PASS); }
GM_HLE_INT (fn_2_16C460, A(0), OBJ_SIZE) { kp_16c460(GM_PASS); }
GM_HLE_INT (fn_2_16C500, A(0), OBJ_SIZE) { kp_16c500(GM_PASS); }
GM_HLE_INT (fn_2_16C590, A(0), OBJ_SIZE) { kp_16c590(GM_PASS); }
GM_HLE_INT (fn_2_16C5A0, A(0), OBJ_SIZE) { kp_state0(GM_PASS); }
GM_HLE_INT (fn_2_16C5B0, A(0), OBJ_SIZE) { kp_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_16C7E0, A(0), OBJ_SIZE) { kp_16c7e0(GM_PASS); }
GM_HLE_INT (fn_2_16D020, A(0), OBJ_SIZE) { kp_16d020(GM_PASS); }
GM_HLE_INT (fn_2_16D0D0, A(0), OBJ_SIZE) { kp_16d0d0(GM_PASS); }
GM_HLE_INT (fn_2_16D160, A(0), OBJ_SIZE) { kp_16d160(GM_PASS); }
GM_HLE_INT (fn_2_16D1B0, 0, 0) { kp_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16D240, 0, 0) { kp_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16D260, 0, 0) { kj_build(GM_PASS); }
GM_HLE_INT (fn_2_16D290, A(0), OBJ_SIZE) { kj_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16D310, A(0), OBJ_SIZE) { kj_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16D3C0, A(0), OBJ_SIZE) { kj_create(GM_PASS); }
GM_HLE_INT (fn_2_16D430, A(0), OBJ_SIZE) { kj_execute(GM_PASS); }
GM_HLE_INT (fn_2_16D500, A(0), OBJ_SIZE) { kj_draw(GM_PASS); }
GM_HLE_INT (fn_2_16D550, A(0), OBJ_SIZE) { kj_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_16D560, A(0), OBJ_SIZE) { kj_16d560(GM_PASS); }
GM_HLE_INT (fn_2_16D6D0, A(0), OBJ_SIZE) { kj_16d6d0(GM_PASS); }
GM_HLE_INT (fn_2_16D780, A(0), OBJ_SIZE) { kj_16d780(GM_PASS); }
GM_HLE_INT (fn_2_16D790, A(0), OBJ_SIZE) { kj_16d790(GM_PASS); }
GM_HLE_INT (fn_2_16D7B0, A(0), OBJ_SIZE) { kj_state0(GM_PASS); }
GM_HLE_INT (fn_2_16D7C0, A(0), OBJ_SIZE) { kj_16d7c0(GM_PASS); }
GM_HLE_INT (fn_2_16D800, A(0), OBJ_SIZE) { kj_state1(GM_PASS); }
GM_HLE_INT (fn_2_16D840, A(0), OBJ_SIZE) { kj_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_16D8F0, A(0), OBJ_SIZE) { kj_16d8f0(GM_PASS); }
GM_HLE_INT (fn_2_16D910, A(0), OBJ_SIZE) { kj_16d910(GM_PASS); }
GM_HLE_INT (fn_2_16E370, A(0), OBJ_SIZE) { kj_16e370(GM_PASS); }
GM_HLE_INT (fn_2_16E460, 0, 0) { kj_sinit(GM_PASS); }
GM_HLE_INT (fn_2_16E4F0, 0, 0) { kj_destroy(GM_PASS); }
GM_HLE_INT (fn_2_16E510, 0, 0) { sh_build(GM_PASS); }
GM_HLE_INT (fn_2_16E540, A(0), OBJ_SIZE) { sh_16e540(GM_PASS); }
GM_HLE_INT (fn_2_16E5A0, A(0), OBJ_SIZE) { sh_ctor(GM_PASS); }
GM_HLE_INT (fn_2_16E640, A(0), OBJ_SIZE) { sh_dtor(GM_PASS); }
GM_HLE_INT (fn_2_16E740, A(0), OBJ_SIZE) { sh_create(GM_PASS); }
GM_HLE_INT (fn_2_16E980, A(0), OBJ_SIZE) { sh_execute(GM_PASS); }
GM_HLE_INT (fn_2_16EAE0, A(0), OBJ_SIZE) { sh_draw(GM_PASS); }
GM_HLE_INT (fn_2_16EB30, A(0), OBJ_SIZE) { sh_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_16EBD0, A(0), OBJ_SIZE) { sh_16ebd0(GM_PASS); }
GM_HLE_INT (fn_2_16ED40, A(0), OBJ_SIZE) { sh_16ed40(GM_PASS); }
GM_HLE_INT (fn_2_16EE60, A(0), OBJ_SIZE) { sh_processCutsceneCommand(GM_PASS); }
GM_HLE_INT (fn_2_16F850, A(0), OBJ_SIZE) { sh_16f850(GM_PASS); }
GM_HLE_INT (fn_2_16F9E0, A(0), OBJ_SIZE) { sh_16f9e0(GM_PASS); }
GM_HLE_INT (fn_2_16FA80, A(0), OBJ_SIZE) { sh_16fa80(GM_PASS); }
GM_HLE_INT (fn_2_16FB40, A(0), OBJ_SIZE) { sh_16fb40(GM_PASS); }
GM_HLE_INT (fn_2_16FC80, A(0), OBJ_SIZE) { sh_16fc80(GM_PASS); }
GM_HLE_INT (fn_2_16FD20, A(0), OBJ_SIZE) { sh_16fd20(GM_PASS); }
GM_HLE_INT (fn_2_16FD50, A(0), OBJ_SIZE) { sh_16fd50(GM_PASS); }
GM_HLE_INT (fn_2_16FDD0, A(0), OBJ_SIZE) { sh_16fdd0(GM_PASS); }
GM_HLE_INT (fn_2_16FDF0, A(0), OBJ_SIZE) { sh_16fdf0(GM_PASS); }
GM_HLE_INT (fn_2_16FE60, A(0), OBJ_SIZE) { sh_16fe60(GM_PASS); }
GM_HLE_INT (fn_2_16FFD0, A(0), OBJ_SIZE) { sh_16ffd0(GM_PASS); }
GM_HLE_INT (fn_2_1700A0, A(0), OBJ_SIZE) { sh_1700a0(GM_PASS); }
GM_HLE_INT (fn_2_170180, A(0), OBJ_SIZE) { sh_170180(GM_PASS); }
GM_HLE_INT (fn_2_170500, A(0), OBJ_SIZE) { sh_170500(GM_PASS); }
GM_HLE_INT (fn_2_170560, A(0), OBJ_SIZE) { sh_170560(GM_PASS); }
GM_HLE_INT (fn_2_170590, A(0), OBJ_SIZE) { sh_170590(GM_PASS); }
GM_HLE_INT (fn_2_170710, A(0), OBJ_SIZE) { sh_170710(GM_PASS); }
GM_HLE_INT (fn_2_170720, A(0), OBJ_SIZE) { sh_170720(GM_PASS); }
GM_HLE_INT (fn_2_170850, A(0), OBJ_SIZE) { sh_170850(GM_PASS); }
GM_HLE_INT (fn_2_1708D0, A(0), OBJ_SIZE) { sh_1708d0(GM_PASS); }
GM_HLE_INT (fn_2_170980, A(0), OBJ_SIZE) { sh_170980(GM_PASS); }
GM_HLE_INT (fn_2_170A00, A(0), OBJ_SIZE) { sh_170a00(GM_PASS); }
GM_HLE_INT (fn_2_170AC0, A(0), OBJ_SIZE) { sh_170ac0(GM_PASS); }
GM_HLE_INT (fn_2_170B30, A(0), OBJ_SIZE) { sh_170b30(GM_PASS); }
GM_HLE_INT (fn_2_170C70, A(0), OBJ_SIZE) { sh_170c70(GM_PASS); }
GM_HLE_INT (fn_2_170D50, 0, 0) { sh_sinit(GM_PASS); }
GM_HLE_INT (fn_2_170E60, 0, 0) { sh_destroy(GM_PASS); }

/* ================================================================== RT_TEST_WMACTOR (a directed test)
   RT_TEST_WMACTOR=<frame>:<profile>:<param hex>[:dx:dz[:arc]][;...] (inert without the variable):
   once the game has shown <frame> frames, the world-map actor of that profile is created at the
   first Toad house's position plus (dx, 0, dz), the house its parent, through
   dBaseActor_c::construct as the map's own creators do (the castle's Bowser Jr. and airship, the
   map player's Toad). <arc>: an Object archive the actor needs and the map may not load (Bowser
   Jr.'s koopaJr; <dir>/<name> for another directory: WorldMap/cobHatenaSwitch), queued first (dResMng_c's QueueArcLoad, as RT_TEST_SPAWN does) and waited for. Run
   from daWmKinokoBase_c::execute's hle entry (every map has a Toad house): leave fn_2_16B4B0 out of
   an RT_GM_VERIFY=orig: list, or the hook doesn't run in the PowerPC run. Toad (WM_KINOPIO, 682),
   Bowser Jr. (WM_KOOPAJR, 675) and the airship's other parameters are made only by cutscenes no
   input reaches. A test of the code, not a game: the actors wait for their cutscene's commands. */
#include <stdio.h>
#include <string.h>
#define TA_CONSTRUCT        0x8006CBA0u /* dBaseActor_c::construct(profile, parent, param, &pos, &angle) */
#define TA_ALLOC            0x801628C0u /* AllocateMemoryBlock(size): the game heap */
#define TA_POS              172         /* dBaseActor_c::mPos (x, y + 4, z + 8) */
#define TA_RES_MNG          0x8042A038u /* (the dResMng_c pointer) */
#define TA_QUEUE_ARC_LOAD   0x800DF840u /* QueueArcLoad(dResMng's list, dir, name, 0) */
#define TA_ARCS_LOADING     0x800DF4E0u /* EnsureAllArcsAreLoaded(dResMng's list + 4): 0 once all are in */
#define TA_MAX              8
#define TA_DIR_LEN          12          /* (a directory's name in an archive's slot, then the name) */
#define TA_SLOT             48
#define TA_BUF_LEN          (32 + 16 + TA_SLOT * TA_MAX) /* the position and angle, "Object", the archives' names */
#define TA_OBJ_DIR          "Object"
enum { TA_WAIT, TA_LOADING, TA_DONE };
typedef struct { unsigned long long frame; uint32_t prof, param; float dx, dz; char arc[40]; int state; } ta_actor_t;
static void ta_put_str(GM_CTX, uint32_t at, const char *s) {
    (void)ctx;
    do gm_set_u8(at++, (uint8_t)*s); while (*s++);
}
static void wk_test_actor(GM_CTX) {
    static int n = -1;
    static ta_actor_t t[TA_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_WMACTOR");
        while (e && *e && n < TA_MAX) {
            ta_actor_t *a = &t[n];
            memset(a, 0, sizeof *a);
            if (sscanf(e, "%llu:%u:%x:%f:%f:%39[^;]", &a->frame, &a->prof, &a->param, &a->dx, &a->dz, a->arc) >= 3) n++;
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        ta_actor_t *a = &t[i];
        if (a->state == TA_DONE || g_frames_presented < a->frame) continue;
        const ppc_context keep = *ctx;
        const uint32_t self = R(3);
        if (!buf) {
            buf = rt_gcall(ctx, base, TA_ALLOC, 1, TA_BUF_LEN);
            if (buf) ta_put_str(GM_PASS, buf + 32, TA_OBJ_DIR);
        }
        if (!buf) { *ctx = keep; return; }
        if (a->state == TA_WAIT && a->arc[0]) {
            uint32_t name = buf + 48 + TA_SLOT * (uint32_t)i;
            const char *slash = strchr(a->arc, '/');
            uint32_t dir = buf + 32;                    /* (Object, or the directory given: "WorldMap/cobX") */
            if (slash) {
                char d[16];
                snprintf(d, sizeof d, "%.*s", (int)(slash - a->arc), a->arc);
                ta_put_str(GM_PASS, name, d);
                dir = name;
                name += TA_DIR_LEN;
                ta_put_str(GM_PASS, name, slash + 1);
            } else {
                ta_put_str(GM_PASS, name, a->arc);
            }
            rt_gcall(ctx, base, TA_QUEUE_ARC_LOAD, 4, gm_u32(TA_RES_MNG), dir, name, 0);
            rt_log("test", "RT_TEST_WMACTOR: the archive %s queued", a->arc);
            a->state = TA_LOADING;
            *ctx = keep;
            continue;
        }
        if (a->state == TA_LOADING && rt_gcall(ctx, base, TA_ARCS_LOADING, 1, gm_u32(TA_RES_MNG) + 4)) { *ctx = keep; continue; }
        gm_set_f32(buf + 0, gm_f32(self + TA_POS) + a->dx);
        gm_set_f32(buf + 4, gm_f32(self + TA_POS + 4));
        gm_set_f32(buf + 8, gm_f32(self + TA_POS + 8) + a->dz);
        gm_set_u32(buf + 12, 0);
        gm_set_u32(buf + 16, 0);
        const uint32_t made = rt_gcall(ctx, base, TA_CONSTRUCT, 5, a->prof, self, a->param, buf, buf + 12);
        rt_log("test", "RT_TEST_WMACTOR: profile %u (param %08X) created at %.1f, %.1f, %.1f: %08X", a->prof, a->param,
               gm_f32(buf + 0), gm_f32(buf + 4), gm_f32(buf + 8), made);
        a->state = TA_DONE;
        *ctx = keep;
    }
}

/* ================================================================== self-test (RT_GM_SELFTEST=wmkinoko)
   The functions that work on the object alone - the flag and pointer clears, Bowser Jr.'s position
   reset and table pick, the airship's timers and its parameter's float, the balloon's second state,
   the classes' small virtuals (their resource names, the empty ones) and doDeletes - over a scratch
   object with random contents; run once from the Toad houses' execute. Not here: what needs the
   models / animations / effects (the draws, creates, executes), the creation, the static inits. */
#define WK_SCRATCH          0x80380000u
#define WK_SCRATCH_LEN      0x500       /* (the largest class, the airship's 1,220 bytes) */
static const gm_test_t wk_tests[] = {
    GM_TEST(fn_2_16A770, 0, ""), GM_TEST(fn_2_16A990, 0, ""), GM_TEST(fn_2_16B1A0, 0, ""), GM_TEST(fn_2_16B1B0, 0, ""),
    GM_TEST(fn_2_16B1C0, 0, ""), GM_TEST(fn_2_16B1E0, 0, ""), GM_TEST(fn_2_16B5A0, 0, ""), GM_TEST(fn_2_16B5E0, 0, ""),
    GM_TEST(fn_2_16B880, 0, ""), GM_TEST(fn_2_16BCA0, 0, ""), GM_TEST(fn_2_16BCB0, 0, ""), GM_TEST(fn_2_16BE40, 0, ""),
    GM_TEST(fn_2_16BE50, 0, ""), GM_TEST(fn_2_16BE60, 0, ""), GM_TEST(fn_2_16BE80, 0, ""), GM_TEST(fn_2_16C020, 0, ""),
    GM_TEST(fn_2_16C030, 0, ""), GM_TEST(fn_2_16C040, 0, ""), GM_TEST(fn_2_16C060, 0, ""), GM_TEST(fn_2_16C3B0, 0, ""),
    GM_TEST(fn_2_16C590, 0, ""), GM_TEST(fn_2_16C5A0, 0, ""), GM_TEST(fn_2_16D550, 0, ""), GM_TEST(fn_2_16D780, 0, ""),
    GM_TEST(fn_2_16D790, 0, ""), GM_TEST(fn_2_16D7B0, 0, ""), GM_TEST(fn_2_16D8F0, 0, "k"), GM_TEST(fn_2_16FD20, 0, ""),
    GM_TEST(fn_2_170500, 0, "v"), GM_TEST(fn_2_170560, 0, ""), GM_TEST(fn_2_170710, 0, ""),
};
static void wk_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < WK_SCRATCH_LEN; a += 4)
        gm_set_u32(WK_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t a = 172; a < 240; a += 4)                     /* (the position, the floats near it) */
        gm_set_f32(WK_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    gm_set_f32(WK_SCRATCH + 500, (float)((int32_t)(gm_rand() % 201) - 100) / 8.0f);   /* (the balloon's rise) */
}
static void wk_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmkinoko")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { WK_SCRATCH, WK_SCRATCH_LEN };
    const gm_selftest_t t = { "wmkinoko", wk_tests, (int)(sizeof wk_tests / sizeof *wk_tests), 300, r, 1, wk_randomize, 0 };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
