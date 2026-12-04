/* gm_da_wm_objects.c - the world map's objects in d_basesNP between daWmMap_c's and daWmStop_c's
 * units (linked 0x808E3710-0x808E876F): the note block (WM_NOTE), Peach (WM_PEACH), Peach's castle
 * (WM_PEACH_CASTLE), the sand pillar (WM_SANDPILLAR), the sinking ship (WM_SINKSHIP), the small cloud
 * (WM_SMALLCLOUD) and the start point (WM_START) - one unit each, in that order: the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-rel-objects.md). Functions that were
 * in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a world-map actor (dWmActor_c / dWmDemoActor_c) built by its profile; the class
 * names (daWmNote_c ...) are made from the profile names (dProf_getName) - there is no upstream
 * source. The functions are named by the profiles, the vtables (build, the constructor's and
 * destructor's slots, create, execute, draw, doDelete, GetActorType, processCutsceneCommand, the
 * classes' own virtuals), the sand pillar's state table (0x80985130: initialize / execute /
 * finalize per state) and by use.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OBJ_SIZE            1288        /* (the largest of them, the sand pillar: what the verify keeps) */
#define NB_SIZE             456         /* WM_NOTE */
#define PC_SIZE             604         /* WM_PEACH */
#define PK_SIZE             700         /* WM_PEACH_CASTLE */
#define SD_SIZE             1288        /* WM_SANDPILLAR */
#define SK_SIZE             432         /* WM_SINKSHIP */
#define SC_SIZE             508         /* WM_SMALLCLOUD */
#define SS_SIZE             516         /* WM_START */
/* the constants (r2), addresses and fields the bodies use */
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define D_80377C48          0x80377C48u /* (by use) */
#define D_8042CF6C          0x8042CF6Cu /* (by use) */
#define D_8042CF84          0x8042CF84u /* (by use) */
#define D_809A0844          0x809A0844u /* (by use) */
#define D_809A0854          0x809A0854u /* (by use) */
#define D_809A0864          0x809A0864u /* (by use) */
#define D_809A0AC4          0x809A0AC4u /* (by use) */
#define D_809A0AD4          0x809A0AD4u /* (by use) */
#define D_809A0AE8          0x809A0AE8u /* (by use) */
#define D_809A0AFC          0x809A0AFCu /* (by use) */
#define F_0                 0x8093CB70u /* 0f */
#define F_0_C14             0x8093CC14u /* 0f */
#define F_0_C54             0x8093CC54u /* 0f */
#define F_0_C7C             0x8093CC7Cu /* 0f */
#define F_1                 0x8093CB78u /* 1f */
#define F_100               0x8093CC28u /* 100f */
#define F_10000             0x8093CB30u /* 10000f */
#define F_1_89              0x8093CB34u /* 1.89f */
#define F_1_C10             0x8093CC10u /* 1f */
#define F_1_C58             0x8093CC58u /* 1f */
#define F_1_C80             0x8093CC80u /* 1f */
#define F_200               0x8093CB60u /* 200f */
#define F_350               0x8093CC0Cu /* 350f */
#define F_400               0x8093CC40u /* 400f */
#define F_50                0x8093CB10u /* 50f */
#define F_50_C78            0x8093CC78u /* 50f */
#define WCAMERA_P           0x8042A284u /* dWCamera_c::m_instance */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define WM_WORLD_NO         0x8042A24Du /* u8 dScWMap_c::m_WorldNo */

/* 0x808E3710: the profile's build (WM_NOTE): new daWmNote_c (by its profile) */
static void nb_build(GM_CTX) {
    I2_FN(0x808E3710u);
    R(3) = 456;
    BL(0x808E3724u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E3730u, hle_fn_2_175F90);
    }
}

/* 0x808E3740: (by use) */
static void nb_175f90(GM_CTX) {
    I2_FN(0x808E3740u);
    NV_R(31, R(3));
    BL(0x808E3758u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 388;
    R(4) = R(4) + 19032;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808E376Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 416;
    BL(0x808E3774u, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808E3790: daWmNote_c::dtor (vtable 0x80984A58 + 0x48) */
static void nb_dtor(GM_CTX) {
    I2_FN(0x808E3790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 416;
        BL(0x808E37C0u, hle_fn_8016A340);
        R(3) = R(30) + 388;
        R(4) = -1;
        BL(0x808E37CCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E37E0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E37ECu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E37F8u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808E3808u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808E3830: daWmNote_c::create (vtable 0x80984A58 + 0x8) */
static void nb_create(GM_CTX) {
    I2_FN(0x808E3830u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808E3848u, hle_fn_2_176190);
    R(3) = R(31);
    BL(0x808E3850u, hle_fn_2_176240);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E3870: daWmNote_c::execute (vtable 0x80984A58 + 0x20) */
static void nb_execute(GM_CTX) {
    I2_FN(0x808E3870u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E3898u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E38B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 416);
    R(3) = R(30) + 416;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E38C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808E38D0u, hle_fn_2_176270);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E38F0: daWmNote_c::draw (vtable 0x80984A58 + 0x2C) */
static void nb_draw(GM_CTX) {
    I2_FN(0x808E38F0u);
    R(0) = gm_u8(R(3) + 428);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 416; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E3918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x808E3930: daWmNote_c::doDelete (vtable 0x80984A58 + 0x14) */
static void nb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E3940: (by use) */
static void nb_176190(GM_CTX) {
    I2_FN(0x808E3940u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 388;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808E3974u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 19008;
    R(4) = R(31) + 19024;
    R(3) = R(3) + 4;
    BL(0x808E3994u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 19024;
    BL(0x808E39A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 416;
    R(4) = sp + 8;
    R(5) = R(30) + 388;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E39C4u, hle_fn_8016A3A0);
    R(3) = R(30) + 416;
    BL(0x808E39CCu, hle_fn_800F2A20);
    R(3) = R(30) + 388;
    BL(0x808E39D4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808E39F0: (by use) */
static void nb_176240(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 176);
    R(0) = 0;
    LFS(1, R(3) + 180);
    LFS(0, F_50);
    gm_set_u8(R(3) + 428, (uint8_t)R(0));
    STFS(R(3) + 296, 3);
    STFS(R(3) + 300, 2);
    STFS(R(3) + 304, 1);
    STFS(R(3) + 308, 0);
}

/* 0x808E3A20: (by use) */
static void nb_176270(GM_CTX) {
    I2_FN(0x808E3A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E3A6Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E3A98u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 416;
    R(4) = R(31) + 124;
    BL(0x808E3AA4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 416;
    R(4) = R(31) + 220;
    BL(0x808E3AB0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 416;
    R(4) = 0;
    BL(0x808E3ABCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E3AD0: daWmNote_c::processCutsceneCommand (vtable 0x80984A58 + 0x60) */
static void nb_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E3AD0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, R(30) - 13552);
    NV_R(28, R(4));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(7) = gm_u32(WCAMERA_P);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(6) = 0x80430000u;
        R(5) = 0x80430000u;
        NV_R(29, gm_u32(WM_MAP_P));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 31);
        R(6) = gm_u32(WM_PLAYER_P);
        int skip_1 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 32) == 0) {
                skip_1 = 1;
            }
            if (!skip_1) {
                skip_2 = 1;
            }
        }
        if (!skip_2) {
            if (!skip_1) {
                R(0) = 1;
                gm_set_u8(R(3) + 428, (uint8_t)R(0));
                LFS(0, R(30) + 0);
                R(0) = -16384;
                LFS(1, R(6) + 172);
                R(4) = 1;
                STFS(R(3) + 172, 1);
                R(5) = -1;
                LFS(1, R(6) + 176);
                STFS(R(3) + 176, 1);
                FS(0, F(1) + F(0));
                LFS(1, R(6) + 180);
                STFS(R(3) + 180, 1);
                STFS(R(3) + 176, 0);
                st16(base, (R(3) + 258), R(0));
                R(3) = R(29);
                BL(0x808E3B7Cu, hle_fn_2_172AB0);
                gm_set_u32(R(31) + 436, R(3));
                R(5) = R(3);
                R(4) = R(29);
                R(3) = sp + 20;
                BL(0x808E3B90u, hle_fn_80100200);
                LFS(0, sp + 20);
                R(0) = 60;
                STFS(R(31) + 440, 0);
                LFS(0, R(30) + 4);
                LFS(1, sp + 24);
                STFS(R(31) + 444, 1);
                FS(0, F(1) + F(0));
                LFS(1, sp + 28);
                STFS(R(31) + 448, 1);
                STFS(R(31) + 444, 0);
                gm_set_u32(R(31) + 452, R(0));
            } else {
                R(5) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(0) = 0;
                gm_set_u32(R(7) + 1540, R(4));
                gm_set_u32(R(7) + 1524, R(0));
                gm_set_u32(R(7) + 1520, R(5));
                gm_set_u8(R(7) + 1572, (uint8_t)R(0));
                gm_set_u32(R(7) + 1544, R(0));
                gm_set_u32(R(3) + 432, R(0));
            }
        }
    }
    if (CMPS(R(28), 31) != 0) {
        if (CMPS(R(28), 32) == 0) {
            R(0) = gm_u32(R(31) + 432);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 1) == 0) {
                    R(3) = gm_u32(R(31) + 452);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(31) + 452, R(0));
                    }
                    R(0) = gm_u32(R(31) + 452);
                    if (CMPS(R(0), 0) != 0) {
                        return;
                    }
                    R(0) = 1;
                    gm_set_u8(R(31) + 313, (uint8_t)R(0));
                    return;
                }
                return;
            }
            LFS(0, R(31) + 448);
            R(3) = R(31) + 172;
            LFS(2, R(31) + 444);
            R(4) = sp + 8;
            LFS(1, R(31) + 440);
            STFS(sp + 8, 1);
            LFS(1, R(30) + 8);
            STFS(sp + 12, 2);
            LFS(2, R(30) + 4);
            STFS(sp + 16, 0);
            LFS(3, R(30) + 12);
            BL(0x808E3C6Cu, hle_fn_80160AE0);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            LFS(0, R(30) + 16);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 3) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = 60;
            R(0) = 1;
            gm_set_u32(R(31) + 452, R(3));
            gm_set_u32(R(31) + 432, R(0));
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + 313, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 452);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 452, R(0));
    }
    R(0) = gm_u32(R(31) + 452);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 313, (uint8_t)R(0));
}

/* 0x808E3D00: the unit's static init */
static void nb_sinit(GM_CTX) {
    I2_FN(0x808E3D00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13552;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 20);
    R(6) = R(6) + 18960;
    LFS(1, R(5) + 24);
    LFS(0, R(5) + 28);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 15760;
    R(5) = R(5) + 2104;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E3D64u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0844, R(0));
}

/* 0x808E3D90: its static destroy */
static void nb_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 18960;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E3DB0: the profile's build (WM_PEACH): new daWmPeach_c (by its profile) */
static void pc_build(GM_CTX) {
    I2_FN(0x808E3DB0u);
    R(3) = 604;
    BL(0x808E3DC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E3DD0u, hle_fn_2_176630);
    }
}

/* 0x808E3DE0: (by use) */
static void pc_176630(GM_CTX) {
    I2_FN(0x808E3DE0u);
    NV_R(31, R(3));
    BL(0x808E3DF8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(3) = R(31) + 388;
    R(4) = R(4) + 19272;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808E3E0Cu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 416, R(0));
    R(3) = R(31) + 420;
    BL(0x808E3E1Cu, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 484;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 2;
    BL(0x808E3E3Cu, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808E3E60: daWmPeach_c::dtor (vtable 0x80984B48 + 0x48) */
static void pc_dtor(GM_CTX) {
    I2_FN(0x808E3E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x807C0000u;
        R(5) = 56;
        R(4) = R(4) - 30464;
        R(6) = 2;
        R(3) = R(3) + 484;
        BL(0x808E3E9Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 420;
        R(4) = -1;
        BL(0x808E3EA8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 388;
        R(4) = -1;
        BL(0x808E3EB4u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E3EC8u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E3ED4u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E3EE0u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808E3EF0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808E3F10: daWmPeach_c::create (vtable 0x80984B48 + 0x8) */
static void pc_create(GM_CTX) {
    I2_FN(0x808E3F10u);
    NV_R(31, R(3));
    BL(0x808E3F28u, hle_fn_2_1768D0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, F_10000);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808E3F54u, hle_fn_2_176A30);
    R(3) = R(31);
    BL(0x808E3F5Cu, hle_fn_2_176AE0);
    R(4) = 0x80940000u;
    R(3) = 1;
    LFS(0, F_1_89);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
}

/* 0x808E3F90: daWmPeach_c::execute (vtable 0x80984B48 + 0x20) */
static void pc_execute(GM_CTX) {
    I2_FN(0x808E3F90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E3FB8u, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808E3FC8u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E3FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 600);
        R(4) = 0x80940000u;
        R(4) = R(4) - 13512;
        R(3) = R(30);
        R(0) = ((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808E4004u, __ptmf_scall_802DCBFC);
    }
    R(12) = gm_u32(R(30) + 420);
    R(3) = R(30) + 420;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E401Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808E4024u, hle_fn_2_176A30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E4040: daWmPeach_c::draw (vtable 0x80984B48 + 0x2C) */
static void pc_draw(GM_CTX) {
    I2_FN(0x808E4040u);
    { uint32_t ea_ = R(3) + 420; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E405Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E4070: daWmPeach_c::doDelete (vtable 0x80984B48 + 0x14) */
static void pc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E4080: (by use) */
static void pc_1768d0(GM_CTX) {
    I2_FN(0x808E4080u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(24, R(3));
    NV_R(31, R(31) + 19144);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 388;
    BL(0x808E40BCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 104;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 120;
    R(3) = R(3) + 4;
    BL(0x808E40D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 416, R(3));
    R(3) = R(24) + 416;
    R(4) = R(31) + 120;
    BL(0x808E40E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(24) + 420;
    R(4) = sp + 8;
    R(5) = R(24) + 388;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E4108u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(27, 0x80940000u);
    NV_R(29, R(31) + 80);
    NV_R(26, R(24));
    NV_R(28, R(24) + 484);
    NV_R(27, R(27) - 13496);
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(24) + 416;
        BL(0x808E4130u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(30));
        R(6) = R(24) + 388;
        R(7) = 0;
        BL(0x808E4150u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 536, (uint8_t)R(0));
        LFS(1, R(31) - 13488);
        BL(0x808E4164u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 13488);
        R(3) = R(28);
        BL(0x808E4170u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 56);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 2);
        NV_R(27, R(27) + 4);
        NV_R(26, R(26) + 56);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(24) + 420);
    R(3) = R(24) + 420;
    R(4) = R(24) + 484;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E41A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(24);
    BL(0x808E41ACu, hle_fn_2_176A30);
    R(3) = R(24) + 420;
    BL(0x808E41B4u, hle_fn_800F2A30);
    R(3) = R(24) + 388;
    BL(0x808E41BCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808E41E0: (by use) */
static void pc_176a30(GM_CTX) {
    I2_FN(0x808E41E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E422Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E4258u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808E4264u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808E4270u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808E427Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E4290: (by use) */
static void pc_176ae0(GM_CTX) {
    hle_fn_2_176AF0(ctx, base); return;
}

/* 0x808E42A0: (by use) */
static void pc_176af0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 600, R(0));
}

/* 0x808E42B0: (by use) */
static void pc_176b00(GM_CTX) {
    return;
}

/* 0x808E42C0: daWmPeach_c::processCutsceneCommand (vtable 0x80984B48 + 0x60) */
static void pc_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E42C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808E42E0u, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, (uint8_t)R(0));
        }
    }
}

/* 0x808E4310: (by use) */
static void pc_176b60(GM_CTX) {
    I2_FN(0x808E4310u);
    R(0) = ((int32_t)R(4) * 56);
    FU(31) = FU(3);
    FU(30) = FU(1);
    FU(1) = FU(2);
    NV_R(30, R(3));
    R(3) = R(3) + R(0);
    NV_R(31, R(3) + 484);
    R(3) = R(31);
    BL(0x808E4350u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FU(1) = FU(31);
    R(3) = R(31);
    BL(0x808E435Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(30) + 420;
    R(4) = 0;
    BL(0x808E4368u, hle_fn_80168520);
    FU(1) = FU(30);
    R(4) = R(31);
    R(3) = R(30) + 420;
    BL(0x808E4378u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x808E43A0: the unit's static init */
static void pc_sinit(GM_CTX) {
    I2_FN(0x808E43A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13520;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 36);
    R(6) = R(6) + 19160;
    LFS(1, R(5) + 40);
    LFS(0, R(5) + 44);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 17456;
    R(5) = R(5) + 2120;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E4404u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0854, R(0));
}

/* 0x808E4430: its static destroy */
static void pc_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 19160;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E4450: the profile's build (WM_PEACH_CASTLE): new daWmPeachCastle_c (by its profile) */
static void pk_build(GM_CTX) {
    I2_FN(0x808E4450u);
    R(3) = 700;
    BL(0x808E4464u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E4470u, hle_fn_2_176CD0);
    }
}

/* 0x808E4480: (by use) */
static void pk_176cd0(GM_CTX) {
    I2_FN(0x808E4480u);
    NV_R(30, R(3));
    BL(0x808E449Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = -1;
    R(4) = R(4) + 19792;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 392;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808E44B8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 420, R(31));
    R(3) = R(30) + 424;
    BL(0x808E44C8u, hle___ct__Q23m3d5mdl_cFv);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(30) + 488;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 3;
    BL(0x808E44E8u, __construct_array_802DC9A0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 660, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 656, R(3));
    R(3) = R(30) + 668;
    gm_set_u32(R(30) + 664, R(31));
    BL(0x808E4504u, hle___ct__12mAllocator_cFv);
    R(4) = 0x80970000u;
    R(3) = R(30);
    R(4) = R(4) - 14896;
    gm_set_u32(R(30) + 656, R(4));
}

/* 0x808E4530: daWmPeachCastle_c::dtor (vtable 0x80984D50 + 0x48) */
static void pk_dtor(GM_CTX) {
    I2_FN(0x808E4530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x290u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808E4564u, hle___dt__Q23m3d6banm_cFv);
    }
    R(4) = 0x807C0000u;
    R(3) = R(30) + 488;
    R(4) = R(4) - 30464;
    R(5) = 56;
    R(6) = 3;
    BL(0x808E457Cu, __destroy_arr_802DCA98);
    R(3) = R(30) + 424;
    R(4) = -1;
    BL(0x808E4588u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(30) + 392;
    R(4) = -1;
    BL(0x808E4594u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E45ACu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E45B8u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E45C4u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808E45D4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808E45F0: daWmPeachCastle_c::create (vtable 0x80984D50 + 0x8) */
static void pk_create(GM_CTX) {
    I2_FN(0x808E45F0u);
    NV_R(31, R(3));
    BL(0x808E4608u, hle_fn_2_177030);
    R(3) = R(31);
    BL(0x808E4610u, hle_fn_2_177180);
    R(3) = R(31);
    BL(0x808E4618u, hle_fn_2_176F90);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 1;
    LFS(1, R(31) + 180);
    LFS(0, F_200);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
}

/* 0x808E4660: daWmPeachCastle_c::execute (vtable 0x80984D50 + 0x20) */
static void pk_execute(GM_CTX) {
    I2_FN(0x808E4660u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E4688u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E46A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808E46B8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808E46C0u, hle_fn_2_177180);
    NV_R(31, R(30) + 488);
    NV_R(30, 0);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E46DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 56);
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E4710: daWmPeachCastle_c::draw (vtable 0x80984D50 + 0x2C) */
static void pk_draw(GM_CTX) {
    I2_FN(0x808E4710u);
    { uint32_t ea_ = R(3) + 424; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E472Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E4740: (by use) */
static void pk_176f90(GM_CTX) {
    I2_FN(0x808E4740u);
    NV_R(31, R(3));
    BL(0x808E4758u, hle_fn_2_1773B0);
    R(12) = gm_u32(R(31) + 424);
    R(3) = R(31) + 424;
    R(4) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E4770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808E4778u, hle_fn_2_177010);
    R(3) = R(31);
    BL(0x808E4780u, hle_fn_800FD820);
    if (CMPS(R(3), 8) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(6) = gm_u32(WM_PLAYER_P);
        R(5) = R(31);
        R(3) = gm_u32(R(3) - 24148);
        R(4) = 9;
        R(7) = 200;
        BL(0x808E47A8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    }
}

/* 0x808E47C0: (by use) */
static void pk_177010(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 696, R(0));
}

/* 0x808E47D0: daWmPeachCastle_c::doDelete (vtable 0x80984D50 + 0x14) */
static void pk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E47E0: (by use) */
static void pk_177030(GM_CTX) {
    I2_FN(0x808E47E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    NV_R(31, 0x80980000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(24, R(3));
    NV_R(31, R(31) + 19408);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 392;
    BL(0x808E481Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 136;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 152;
    R(3) = R(3) + 4;
    BL(0x808E4834u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(24) + 420, R(3));
    R(3) = R(24) + 420;
    R(4) = R(31) + 152;
    BL(0x808E4844u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(24) + 424;
    R(4) = sp + 8;
    R(5) = R(24) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E4868u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(27, 0x80940000u);
    NV_R(29, R(31) + 124);
    NV_R(26, R(24));
    NV_R(28, R(24) + 488);
    NV_R(27, R(27) - 13468);
    NV_R(25, 0);
    NV_R(31, 0x80940000u);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(24) + 420;
        BL(0x808E4890u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(28);
        R(4) = sp + 20;
        R(5) = sp + 16;
        gm_set_u32(sp + 20, R(30));
        R(6) = R(24) + 392;
        R(7) = 0;
        BL(0x808E48B0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(0) = gm_u32(R(27) + 0);
        R(3) = R(28);
        gm_set_u8(R(26) + 540, (uint8_t)R(0));
        LFS(1, R(31) - 13456);
        BL(0x808E48C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, R(31) - 13456);
        R(3) = R(28);
        BL(0x808E48D0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        NV_R(25, R(25) + 1);
        NV_R(28, R(28) + 56);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 3);
        NV_R(27, R(27) + 4);
        NV_R(26, R(26) + 56);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    gm_set_u32(sp + 12, R(30));
    R(3) = R(24) + 656;
    R(4) = sp + 12;
    R(6) = R(24) + 392;
    R(5) = 8;
    R(7) = 0;
    BL(0x808E4908u, hle_fn_80165520);
    R(3) = R(24) + 424;
    BL(0x808E4910u, hle_fn_800F2A20);
    R(3) = R(24) + 392;
    BL(0x808E4918u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808E4930: (by use) */
static void pk_177180(GM_CTX) {
    I2_FN(0x808E4930u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E497Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E49A8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 424;
    R(4) = R(31) + 124;
    BL(0x808E49B4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 424;
    R(4) = R(31) + 220;
    BL(0x808E49C0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 424;
    R(4) = 0;
    BL(0x808E49CCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E49E0: daWmPeachCastle_c::processCutsceneCommand (vtable 0x80984D50 + 0x60) */
static void pk_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E49E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13472);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    BL(0x808E4A1Cu, hle_fn_800F60E0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(28) + 313, (uint8_t)R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 17);
        int skip_3 = 0;
        int skip_4 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(29), 19) != 0) {
                if (CMPS(R(29), 78) == 0) {
                    skip_3 = 1;
                }
                if (!skip_3) {
                    if (CMPS(R(29), 20) == 0) {
                        skip_4 = 1;
                    }
                    if (!skip_4) {
                        skip_5 = 1;
                    }
                }
            }
        }
        if (!skip_5) {
            if (!skip_4) {
                if (!skip_3) {
                    R(3) = R(28);
                    BL(0x808E4A64u, hle_fn_2_177430);
                    LFS(1, R(31) + 16);
                    R(3) = R(28) + 544;
                    BL(0x808E4A70u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    LFS(1, R(31) + 20);
                    R(3) = R(28) + 544;
                    BL(0x808E4A7Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                    R(3) = 0x80430000u;
                    R(5) = R(28) + 172;
                    R(3) = gm_u32(R(3) - 23940);
                    R(4) = 49;
                    R(6) = 1;
                    BL(0x808E4A94u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                    skip_5 = 1;
                }
                if (!skip_5) {
                    R(3) = R(28);
                    BL(0x808E4AA0u, hle_fn_2_177550);
                }
            }
            if (!skip_5) {
                R(3) = R(28);
                BL(0x808E4AA8u, hle_fn_2_1774C0);
                LFS(1, R(31) + 16);
                R(3) = R(28) + 600;
                BL(0x808E4AB4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                LFS(1, R(31) + 24);
                R(3) = R(28) + 600;
                BL(0x808E4AC0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                R(3) = 0x80430000u;
                R(5) = R(28) + 172;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 50;
                R(6) = 1;
                BL(0x808E4AD8u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 17);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(29), 19) != 0) {
            if (CMPS(R(29), 78) == 0) {
                skip_6 = 1;
            }
            if (!skip_6) {
                if (CMPS(R(29), 20) == 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    R(0) = 1;
                    gm_set_u8(R(28) + 313, (uint8_t)R(0));
                    return;
                }
            }
        }
    }
    if (!skip_6) {
        R(3) = R(28) + 544;
        BL(0x808E4B04u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(28) + 313, (uint8_t)R(0));
        return;
    }
    R(3) = R(28) + 600;
    BL(0x808E4B20u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(0) = 1;
    gm_set_u8(R(28) + 313, (uint8_t)R(0));
}

/* 0x808E4B60: (by use) */
static void pk_1773b0(GM_CTX) {
    I2_FN(0x808E4B60u);
    NV_R(30, R(3));
    R(3) = R(3) + 488;
    BL(0x808E4B80u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(6) = 0x80980000u;
    R(3) = R(30) + 424;
    R(4) = R(30) + 488;
    R(5) = 15;
    R(6) = R(6) + 19696;
    R(7) = 0;
    BL(0x808E4B9Cu, bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption_800DFB00);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 488;
    LFS(1, F_1);
    BL(0x808E4BACu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13448);
    R(3) = R(30) + 656;
    R(5) = R(30) + 488;
    R(4) = 0;
    BL(0x808E4BC0u, hle_fn_801656C0);
}

/* 0x808E4BE0: (by use) */
static void pk_177430(GM_CTX) {
    I2_FN(0x808E4BE0u);
    NV_R(30, R(3));
    R(3) = R(3) + 544;
    BL(0x808E4C00u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(6) = 0x80980000u;
    R(3) = R(30) + 424;
    R(4) = R(30) + 544;
    R(5) = 2;
    R(6) = R(6) + 19784;
    R(7) = 0;
    BL(0x808E4C1Cu, bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption_800DFB00);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 544;
    LFS(1, F_0);
    BL(0x808E4C2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13456);
    R(3) = R(30) + 544;
    BL(0x808E4C38u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 656;
    LFS(1, F_1);
    R(5) = R(30) + 544;
    R(4) = 1;
    BL(0x808E4C50u, hle_fn_801656C0);
}

/* 0x808E4C70: (by use) */
static void pk_1774c0(GM_CTX) {
    I2_FN(0x808E4C70u);
    NV_R(30, R(3));
    R(3) = R(3) + 600;
    BL(0x808E4C90u, releaseAnim__8dsChrLibFPQ23m3d8anmChr_c_800DFBE0);
    R(6) = 0x80980000u;
    R(3) = R(30) + 424;
    R(4) = R(30) + 600;
    R(5) = 2;
    R(6) = R(6) + 19784;
    R(7) = 0;
    BL(0x808E4CACu, bindAnimToNodeList__8dsChrLibFPQ23m3d6bmdl_cPQ23m3d8anmChr_ciPPCcQ44nw4r3g3d9AnmObjChr10BindOption_800DFB00);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 600;
    LFS(1, F_0);
    BL(0x808E4CBCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13456);
    R(3) = R(30) + 600;
    BL(0x808E4CC8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(30) + 656;
    LFS(1, F_1);
    R(5) = R(30) + 600;
    R(4) = 1;
    BL(0x808E4CE0u, hle_fn_801656C0);
}

/* 0x808E4D00: (by use) */
static void pk_177550(GM_CTX) {
    I2_FN(0x808E4D00u);
    BL(0x808E4D10u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = -1;
        R(3) = gm_u32(R(3) - 24512);
        BL(0x808E4D28u, hle_getSaveGame__10dSaveMng_cFSc);
        R(4) = 0;
        R(5) = 40;
        R(6) = 16;
        BL(0x808E4D38u, hle_SetLevelCondition__9SaveBlockFiii);
        R(3) = 0x80430000u;
        R(0) = 2;
        R(3) = gm_u32(R(3) - 24708);
        gm_set_u32(R(3) + 96, R(0));
    }
}

/* 0x808E4D60: the unit's static init */
static void pk_sinit(GM_CTX) {
    I2_FN(0x808E4D60u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13472;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 28);
    R(6) = R(6) + 19424;
    LFS(1, R(5) + 32);
    LFS(0, R(5) + 36);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 19952;
    R(5) = R(5) + 2136;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E4DC4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0864, R(0));
}

/* 0x808E4DF0: its static destroy */
static void pk_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 19424;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E4E10: the profile's build (WM_SANDPILLAR): new daWmSandPillar_c (by its profile) */
static void sd_build(GM_CTX) {
    I2_FN(0x808E4E10u);
    R(3) = 1288;
    BL(0x808E4E24u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E4E30u, hle_fn_2_177690);
    }
}

/* 0x808E4E40: (by use) */
static void sd_177690(GM_CTX) {
    I2_FN(0x808E4E40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    BL(0x808E4E5Cu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = -1;
    R(4) = R(4) + 20248;
    gm_set_u32(R(27) + 388, R(0));
    R(3) = R(27) + 396;
    gm_set_u32(R(27) + 96, R(4));
    BL(0x808E4E78u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(27) + 424, R(30));
    R(3) = R(27) + 428;
    BL(0x808E4E88u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(27) + 492);
    R(3) = R(31);
    BL(0x808E4E94u, hle___ct__Q23m3d6fanm_cFv);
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
    BL(0x808E4EC0u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    NV_R(29, R(27) + 608);
    R(3) = R(3) - 27272;
    gm_set_u32(R(27) + 552, R(3));
    R(3) = R(29);
    gm_set_u32(R(27) + 592, R(30));
    BL(0x808E4EDCu, hle___ct__Q23EGG6EffectFv);
    NV_R(31, 0x80310000u);
    NV_R(28, R(27) + 904);
    NV_R(31, R(31) + 3800);
    gm_set_u32(R(29) + 276, R(30));
    R(3) = R(28);
    gm_set_u32(R(29) + 280, R(30));
    gm_set_u8(R(29) + 284, (uint8_t)R(30));
    gm_set_u8(R(29) + 285, (uint8_t)R(30));
    gm_set_u32(R(29) + 288, R(30));
    gm_set_u32(R(29) + 292, R(30));
    gm_set_u32(R(29) + 0, R(31));
    BL(0x808E4F0Cu, hle___ct__Q23EGG6EffectFv);
    R(10) = 0x80980000u;
    R(9) = 0x80940000u;
    R(8) = 0x80980000u;
    R(7) = 0x80980000u;
    R(10) = R(10) + 20416;
    R(9) = R(9) - 6488;
    R(8) = R(8) + 20464;
    R(7) = R(7) + 20488;
    R(6) = 0x809A0000u;
    gm_set_u32(R(28) + 276, R(30));
    R(5) = R(27) + 1208;
    R(4) = R(27) + 1204;
    gm_set_u32(R(28) + 280, R(30));
    R(3) = R(27) + 1224;
    R(6) = R(6) + 2184;
    gm_set_u8(R(28) + 284, (uint8_t)R(30));
    gm_set_u8(R(28) + 285, (uint8_t)R(30));
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(28) + 292, R(30));
    gm_set_u32(R(28) + 0, R(31));
    gm_set_u32(R(27) + 1200, R(10));
    gm_set_u32(R(27) + 1204, R(9));
    gm_set_u32(R(27) + 1208, R(8));
    gm_set_u32(R(27) + 1212, R(7));
    gm_set_u32(R(27) + 1216, R(27));
    gm_set_u32(R(27) + 1220, R(30));
    BL(0x808E4F78u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = 0x80980000u;
    R(11) = sp + 32;
    R(4) = R(4) + 20368;
    gm_set_u32(R(27) + 1200, R(4));
    R(3) = R(27);
}

/* 0x808E4FA0: (by use) */
static void sd_1777f0(GM_CTX) {
    I2_FN(0x808E4FA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808E4FC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808E4FE0: (by use) */
static void sd_177830(GM_CTX) {
    I2_FN(0x808E4FE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x808E5008u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x808E5020: (by use) */
static void sd_177870(GM_CTX) {
    I2_FN(0x808E5020u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808E5054u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808E5064u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808E5080: daWmSandPillar_c's virtual (vtable + 0x80, by use) */
static void sd_vf80(GM_CTX) {
    I2_FN(0x808E5080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808E50B8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808E50C8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808E50F0: daWmSandPillar_c::dtor (vtable 0x80984F18 + 0x48) */
static void sd_dtor(GM_CTX) {
    I2_FN(0x808E50F0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x4B0u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x808E5134u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x388u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = R(4) - 26280;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x808E5154u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808E5168u, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x260u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = R(4) - 26280;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x808E5188u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808E519Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 552;
    R(4) = -1;
    BL(0x808E51A8u, hle___dt__Q23m3d11anmTexSrt_cFv);
    { uint32_t a_ = R(29); R(3) = a_ + 0x1ECu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x808E51B8u, hle___dt__Q23m3d6fanm_cFv);
    }
    R(3) = R(29) + 428;
    R(4) = -1;
    BL(0x808E51C4u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(29) + 396;
    R(4) = -1;
    BL(0x808E51D0u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 344;
            R(4) = -1;
            BL(0x808E51E8u, hle_fn_8016A340);
            R(3) = R(29) + 316;
            R(4) = -1;
            BL(0x808E51F4u, hle_fn_8016A780);
            R(3) = R(29);
            R(4) = 0;
            BL(0x808E5200u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808E5210u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808E5230: daWmSandPillar_c::create (vtable 0x80984F18 + 0x8) */
static void sd_create(GM_CTX) {
    I2_FN(0x808E5230u);
    NV_R(31, R(3));
    BL(0x808E5248u, hle_fn_2_177CF0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, F_350);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808E5274u, hle_fn_2_177C00);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0x80940000u;
    LFS(1, R(31) + 172);
    R(3) = R(3) - 13432;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    LFS(0, R(31) + 180);
    R(3) = R(3) + R(0);
    STFS(R(31) + 596, 1);
    LFS(1, R(3) + 36);
    R(3) = 1;
    STFS(R(31) + 176, 1);
    STFS(R(31) + 600, 1);
    STFS(R(31) + 604, 0);
}

/* 0x808E52C0: daWmSandPillar_c::execute (vtable 0x80984F18 + 0x20) */
static void sd_execute(GM_CTX) {
    I2_FN(0x808E52C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(5) = 0x80430000u;
    R(4) = R(4) - 13432;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(4) + R(0);
    LFS(0, R(4) + 36);
    STFS(R(3) + 176, 0);
    { uint32_t ea_ = R(3) + 1200; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E530Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x808E5314u, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808E5324u, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5340u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 552);
    R(3) = R(30) + 552;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E5354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E5368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808E5370u, hle_fn_2_177C00);
    R(3) = R(30);
    BL(0x808E5378u, hle_fn_2_178880);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E53A0: daWmSandPillar_c's virtual (vtable + 0x88, by use) */
static void sd_vf88(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E53B0: (by use) */
static void sd_177c00(GM_CTX) {
    I2_FN(0x808E53B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E53FCu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E5428u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808E5434u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808E5440u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808E544Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E5460: daWmSandPillar_c::finalUpdate (vtable 0x80984F18 + 0x5C) */
static void sd_finalUpdate(GM_CTX) {
    return;
}

/* 0x808E5470: daWmSandPillar_c::draw (vtable 0x80984F18 + 0x2C) */
static void sd_draw(GM_CTX) {
    I2_FN(0x808E5470u);
    { uint32_t ea_ = R(3) + 428; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E548Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E54A0: (by use) */
static void sd_177cf0(GM_CTX) {
    I2_FN(0x808E54A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808E54D8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80980000u);
    R(5) = R(5) + 20144;
    R(4) = R(30) + 20160;
    R(3) = R(3) + 4;
    BL(0x808E54F8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 424, R(3));
    R(3) = R(29) + 424;
    R(4) = R(30) + 20160;
    BL(0x808E5508u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 428;
    R(4) = sp + 24;
    R(5) = R(29) + 396;
    R(6) = 39;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E552Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 424;
    R(4) = R(30) + 20160;
    BL(0x808E5538u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 492;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 396;
    R(7) = 0;
    BL(0x808E5558u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 424;
    R(4) = R(30) + 20160;
    BL(0x808E5564u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 548, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 396;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 552;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x808E558Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 548);
    R(3) = R(29) + 552;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 428;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x808E55ACu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(4) = 0x80940000u;
    R(3) = R(29) + 428;
    LFS(1, F_1_C10);
    R(4) = R(29) + 552;
    BL(0x808E55C0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 396;
    BL(0x808E55C8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808E55F0: (by use) */
static void sd_177e40(GM_CTX) {
    LFS(2, R(3) + 1268);
    LFS(1, R(3) + 1272);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 1280);
        FS(0, F(2) + F(0));
        STFS(R(3) + 1268, 0);
        cr_fcmp(ctx, 0, F(0), F(1));
        if ((!CR_BIT(ctx, 1))) return;
        STFS(R(3) + 1268, 1);
        return;
    }
    if ((!CR_BIT(ctx, 1))) return;
    LFS(0, R(3) + 1280);
    FS(0, F(2) - F(0));
    STFS(R(3) + 1268, 0);
    cr_fcmp(ctx, 0, F(0), F(1));
    if ((!CR_BIT(ctx, 0))) return;
    STFS(R(3) + 1268, 1);
}

/* 0x808E5640: daWmSandPillar_c's state 0: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st0_init(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) != 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 1284, R(0));
            return;
        }
    }
    R(0) = 1;
    gm_set_u32(R(3) + 1284, R(0));
}

/* 0x808E5670: daWmSandPillar_c's state 0: execute (the table at 0x80985130) */
static void sd_st0_exec(GM_CTX) {
    I2_FN(0x808E5670u);
    NV_R(31, 0x809A0000u);
    NV_R(31, R(31) + 2152);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1284);
    if (CMPS(R(0), 0) != 0) {
        BL(0x808E56A8u, hle_fn_2_1713D0);
        R(4) = 0x80980000u;
        NV_R(30, R(3) & 0xFFu);
        R(3) = R(4) + 20176;
        BL(0x808E56B8u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
        NV_R(29, R(3));
        R(3) = R(30);
        R(4) = R(29);
        BL(0x808E56C8u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x808E56DCu, hle_IsCourseFirstClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(28) + 1200);
                R(3) = R(28) + 1200;
                R(4) = R(31) + 96;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E56FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(12) = gm_u32(R(28) + 1200);
            R(3) = R(28) + 1200;
            R(4) = R(31) + 544;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E5718u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(28) + 1200);
        R(3) = R(28) + 1200;
        R(4) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5734u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    { uint32_t ea_ = R(3) + 1200; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(31) + 96;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E574Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808E5770: daWmSandPillar_c's virtual (vtable + 0x90, by use) */
static void sd_vf90(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E5780: daWmSandPillar_c's state 0: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st0_fini(GM_CTX) {
    return;
}

/* 0x808E5790: daWmSandPillar_c's state 1: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st1_init(GM_CTX) {
    I2_FN(0x808E5790u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80980000u;
    R(5) = R(5) - 13432;
    R(4) = R(4) + 20160;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(5) = R(5) + R(0);
    R(0) = gm_u32(R(5) + 108);
    LFS(0, R(5) + 48);
    gm_set_u32(R(3) + 1264, R(0));
    STFS(R(3) + 224, 0);
    R(3) = R(3) + 424;
    BL(0x808E57DCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 492;
    R(4) = R(30) + 428;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808E57F4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 492;
    LFS(1, F_1_C10);
    BL(0x808E5804u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13296);
    R(3) = R(30) + 428;
    R(4) = R(30) + 492;
    BL(0x808E5814u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 0;
    gm_set_u32(R(30) + 1260, R(0));
}

/* 0x808E5840: daWmSandPillar_c's state 1: execute (the table at 0x80985130) */
static void sd_st1_exec(GM_CTX) {
    R(0) = gm_u32(R(3) + 1260);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 1264);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1264, R(0));
    if ((CR_BIT(ctx, 1))) return;
    { uint32_t ea_ = R(3) + 1200; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 0x809A0000u;
    R(4) = R(4) + 2312;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E5874: (by use) */
static void sd_1780c4(GM_CTX) {
    return;
}

/* 0x808E5880: daWmSandPillar_c's state 1: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st1_fini(GM_CTX) {
    return;
}

/* 0x808E5890: daWmSandPillar_c's state 6: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st6_init(GM_CTX) {
    I2_FN(0x808E5890u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80980000u;
    R(5) = R(5) - 13432;
    R(4) = R(4) + 20160;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(5) = R(5) + R(0);
    LFS(0, R(5) + 48);
    STFS(R(3) + 224, 0);
    R(3) = R(3) + 424;
    BL(0x808E58D4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 492;
    R(4) = R(30) + 428;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808E58ECu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 492;
    LFS(1, F_1_C10);
    BL(0x808E58FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13296);
    R(3) = R(30) + 428;
    R(4) = R(30) + 492;
    BL(0x808E590Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 0;
    gm_set_u32(R(30) + 1260, R(0));
}

/* 0x808E5930: daWmSandPillar_c's state 6: execute (the table at 0x80985130) */
static void sd_st6_exec(GM_CTX) {
    return;
}

/* 0x808E5940: daWmSandPillar_c's state 6: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st6_fini(GM_CTX) {
    return;
}

/* 0x808E5950: daWmSandPillar_c's state 2: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st2_init(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    R(7) = 0x80940000u;
    R(0) = 1;
    R(4) = 0x80940000u;
    R(7) = R(7) - 13432;
    R(5) = rotl32(R(5), 2) & 0x3FCu;
    R(6) = R(7) + R(5);
    LFS(1, R(7) + R(5));
    LFS(0, R(6) + 24);
    FU(4) = FU(1) ^ 0x8000000000000000ull;
    R(5) = gm_u32(R(6) + 96);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    LFS(3, R(6) + 48);
    LFS(2, R(6) + 12);
    gm_set_u32(R(3) + 1276, R(5));
    LFS(1, F_0_C14);
    STFS(R(3) + 1268, 4);
    STFS(R(3) + 224, 3);
    STFS(R(3) + 1280, 2);
    STFS(R(3) + 1272, 0);
    gm_set_u32(R(3) + 1260, R(0));
    R(3) = R(3) + 492;
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base); return;
}

/* 0x808E59B0: daWmSandPillar_c's state 2: execute (the table at 0x80985130) */
static void sd_st2_exec(GM_CTX) {
    I2_FN(0x808E59B0u);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13432);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 1260);
    R(4) = rotl32(R(4), 2) & 0x3FCu;
    R(4) = R(31) + R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(31, R(4) + 72);
    LFS(30, R(4) + 84);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    LFS(29, R(3) + 224);
    LFS(28, R(3) + 1268);
    BL(0x808E5A1Cu, hle_fn_2_177E40);
    R(3) = 0x80940000u;
    LFS(1, R(30) + 224);
    LFS(2, R(30) + 1268);
    LFS(0, F_0_C14);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(0), F(2));
    STFS(R(30) + 224, 1);
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(28), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(R(30) + 4);
            R(0) = rotl32(R(0), 2) & 0x3FCu;
            R(3) = R(31) + R(0);
            LFS(0, R(3) + 24);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(30) + 1272, 0);
        } else {
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u32(R(30) + 4);
                R(0) = rotl32(R(0), 2) & 0x3FCu;
                R(3) = R(31) + R(0);
                LFS(0, R(3) + 24);
                STFS(R(30) + 1272, 0);
            }
        }
    }
    cr_fcmp(ctx, 0, F(29), F(30));
    int skip_7 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(30) + 224);
        if (wm_fge(GM_PASS, 0, 30)) {
            R(3) = gm_u32(R(30) + 1276);
            R(4) = 0x80940000u;
            LFS(0, F_0_C14);
            R(0) = R(3) - 1;
            STFS(R(30) + 1272, 0);
            gm_set_u32(R(30) + 1276, R(0));
            skip_7 = 1;
        }
    }
    if (!skip_7) {
        cr_fcmp(ctx, 0, F(29), F(31));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(30) + 224);
            if (wm_fle(GM_PASS, 0, 31)) {
                R(3) = 0x80940000u;
                LFS(0, F_0_C14);
                STFS(R(30) + 1272, 0);
            }
        }
    }
    R(0) = gm_u32(R(30) + 1276);
    if (CMPS(R(0), 0) <= 0) {
        R(12) = gm_u32(R(30) + 1200);
        R(4) = 0x809A0000u;
        R(3) = R(30) + 1200;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 2376;
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808E5B30: daWmSandPillar_c's state 2: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st2_fini(GM_CTX) {
    return;
}

/* 0x808E5B40: daWmSandPillar_c's state 3: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st3_init(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(5) = 0x80940000u;
    R(0) = gm_u32(R(3) + 1284);
    R(5) = R(5) - 13432;
    R(4) = rotl32(R(4), 2) & 0x3FCu;
    R(4) = R(5) + R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(4) + 24);
    LFS(1, R(4) + 12);
    STFS(R(3) + 1272, 0);
    STFS(R(3) + 1280, 1);
    if (!CR_BIT(ctx, 2)) {
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(3) + 1280, 1);
        STFS(R(3) + 1272, 0);
    }
    R(4) = 0x80940000u;
    R(3) = R(3) + 492;
    LFS(1, F_0_C14);
    hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base); return;
}

/* 0x808E5B90: daWmSandPillar_c's state 3: execute (the table at 0x80985130) */
static void sd_st3_exec(GM_CTX) {
    I2_FN(0x808E5B90u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 13432;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(4) + R(0);
    LFS(31, R(4) + 60);
    LFS(30, R(4) + 84);
    BL(0x808E5BD4u, hle_fn_2_177E40);
    LFS(0, R(31) + 224);
    LFS(2, R(31) + 1268);
    R(0) = gm_u32(R(31) + 1284);
    FS(1, F(0) + F(2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + 224, 1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(0, F_0_C14);
        if (!wm_fle(GM_PASS, 2, 0)) {
            return;
        }
        if (!wm_fle(GM_PASS, 1, 31)) {
            return;
        }
        STFS(R(31) + 224, 31);
        R(4) = 0x809A0000u;
        R(3) = R(31) + 1200;
        R(12) = gm_u32(R(31) + 1200);
        R(4) = R(4) + 2632;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (wm_fge(GM_PASS, 31, 30)) {
        if (!wm_fge(GM_PASS, 1, 31)) {
            return;
        }
        STFS(R(31) + 224, 31);
        R(4) = 0x809A0000u;
        R(3) = R(31) + 1200;
        R(12) = gm_u32(R(31) + 1200);
        R(4) = R(4) + 2440;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5C6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (wm_fle(GM_PASS, 1, 31)) {
        STFS(R(31) + 224, 31);
        R(4) = 0x809A0000u;
        R(3) = R(31) + 1200;
        R(12) = gm_u32(R(31) + 1200);
        R(4) = R(4) + 2440;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808E5CC0: daWmSandPillar_c's state 3: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st3_fini(GM_CTX) {
    return;
}

/* 0x808E5CD0: daWmSandPillar_c's state 4: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st4_init(GM_CTX) {
    I2_FN(0x808E5CD0u);
    R(4) = 0x80940000u;
    LFS(1, F_1_C10);
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x808E5CF4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0x80940000u;
    R(3) = R(3) - 13432;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 120);
    gm_set_u32(R(31) + 1264, R(0));
}

/* 0x808E5D30: daWmSandPillar_c's state 4: execute (the table at 0x80985130) */
static void sd_st4_exec(GM_CTX) {
    R(4) = gm_u32(R(3) + 1264);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1264, R(0));
    if ((CR_BIT(ctx, 1))) return;
    { uint32_t ea_ = R(3) + 1200; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 0x809A0000u;
    R(4) = R(4) + 2504;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E5D58: (by use) */
static void sd_1785a8(GM_CTX) {
    return;
}

/* 0x808E5D60: daWmSandPillar_c's state 4: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st4_fini(GM_CTX) {
    return;
}

/* 0x808E5D70: daWmSandPillar_c's state 7: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st7_init(GM_CTX) {
    I2_FN(0x808E5D70u);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13432);
    NV_R(30, R(3));
    LFS(1, R(31) + 136);
    R(3) = R(3) + 492;
    BL(0x808E5D9Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(31) + 0;
    LFS(0, R(31) + 140);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    STFS(R(30) + 1268, 0);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 120);
    gm_set_u32(R(30) + 1264, R(0));
}

/* 0x808E5DE0: daWmSandPillar_c's state 7: execute (the table at 0x80985130) */
static void sd_st7_exec(GM_CTX) {
    return;
}

/* 0x808E5DF0: daWmSandPillar_c's state 7: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st7_fini(GM_CTX) {
    return;
}

/* 0x808E5E00: daWmSandPillar_c's state 5: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st5_init(GM_CTX) {
    I2_FN(0x808E5E00u);
    NV_R(31, 0x80940000u);
    LFS(1, F_0_C14);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x808E5E28u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x80940000u;
    LFS(0, R(31) - 13292);
    R(3) = R(3) - 13432;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    STFS(R(30) + 1268, 0);
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 24);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(30) + 1272, 0);
}

/* 0x808E5E70: daWmSandPillar_c's state 5: execute (the table at 0x80985130) */
static void sd_st5_exec(GM_CTX) {
    I2_FN(0x808E5E70u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 13432;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = R(4) + R(0);
    LFS(31, R(4) + 48);
    BL(0x808E5EA8u, hle_fn_2_177E40);
    LFS(1, R(31) + 224);
    LFS(0, R(31) + 1268);
    FS(0, F(1) + F(0));
    STFS(R(31) + 224, 0);
    if (wm_fle(GM_PASS, 0, 31)) {
        STFS(R(31) + 224, 31);
        R(4) = 0x809A0000u;
        R(3) = R(31) + 1200;
        R(12) = gm_u32(R(31) + 1200);
        R(4) = R(4) + 2248;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E5EE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808E5F00: daWmSandPillar_c's state 5: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st5_fini(GM_CTX) {
    return;
}

/* 0x808E5F10: daWmSandPillar_c's state 8: initialize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st8_init(GM_CTX) {
    I2_FN(0x808E5F10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80980000u;
    R(4) = R(4) + 20160;
    NV_R(30, R(3));
    R(3) = R(3) + 424;
    BL(0x808E5F38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 492;
    R(4) = R(30) + 428;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x808E5F50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80940000u);
    R(3) = R(30) + 492;
    LFS(1, F_1_C10);
    BL(0x808E5F60u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) - 13296);
    R(3) = R(30) + 428;
    R(4) = R(30) + 492;
    BL(0x808E5F70u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0x80940000u;
    R(3) = R(3) - 13432;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 60);
    STFS(R(30) + 224, 0);
}

/* 0x808E5FB0: daWmSandPillar_c's state 8: execute (the table at 0x80985130) */
static void sd_st8_exec(GM_CTX) {
    { uint32_t ea_ = R(3) + 1200; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = 0x809A0000u;
    R(4) = R(4) + 2632;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E5FD0: daWmSandPillar_c's state 8: finalize (by use: the table at 0x80985130 holds finalize / execute / initialize) */
static void sd_st8_fini(GM_CTX) {
    return;
}

/* 0x808E5FE0: daWmSandPillar_c::processCutsceneCommand (vtable 0x80984F18 + 0x60) */
static void sd_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E5FE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808E6000u, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, (uint8_t)R(0));
        }
    }
}

/* 0x808E6030: (by use) */
static void sd_178880(GM_CTX) {
    I2_FN(0x808E6030u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80980000u);
    NV_R(31, R(31) + 20080);
    NV_R(30, R(3));
    R(3) = R(3) + 428;
    BL(0x808E6058u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = R(31) + 104;
    BL(0x808E6068u, hle_fn_80164F00);
    R(4) = R(3);
    R(3) = R(30) + 428;
    R(5) = sp + 12;
    BL(0x808E6078u, hle_fn_80168230);
    R(12) = gm_u32(R(30) + 608);
    R(3) = R(30) + 608;
    R(4) = R(31) + 124;
    R(6) = sp + 12;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808E60A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 904);
    R(3) = R(30) + 904;
    R(4) = R(31) + 144;
    R(6) = sp + 12;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x808E60C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808E60E0: (by use) */
static void sd_178930(GM_CTX) {
    I2_FN(0x808E60E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E6110u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x808E6140: (by use) */
static void sd_178990(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x808E6150: (by use) */
static void sd_1789a0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E6170: (by use) */
static void sd_1789c0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E6190: (by use) */
static void sd_1789e0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E61B0: daWmSandPillar_c's virtual (vtable + 0x84, by use) */
static void sd_vf84(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E61C0: daWmSandPillar_c's virtual (vtable + 0x8C, by use) */
static void sd_vf8C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E61D0: daWmSandPillar_c's virtual (vtable + 0x94, by use) */
static void sd_vf94(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E61E0: daWmSandPillar_c's virtual (vtable + 0x98, by use) */
static void sd_vf98(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E61F0: daWmSandPillar_c's virtual (vtable + 0x9C, by use) */
static void sd_vf9C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E6200: (by use) */
static void sd_178a50(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E6210: (by use) */
static void sd_178a60(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808E62B0: the unit's static init */
static void sd_sinit(GM_CTX) {
    I2_FN(0x808E62B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 368;
    NV_R(28, 0x80980000u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 13432;
    R(3) = 0x80430000u;
    NV_R(28, R(28) + 20080);
    LFS(2, R(4) + 144);
    R(6) = R(28) + 16;
    LFS(1, R(4) + 148);
    LFS(0, R(4) + 152);
    NV_R(29, 0x809A0000u);
    R(0) = gm_u32(D_8042CF6C);
    NV_R(29, R(29) + 2152);
    R(4) = 0x808E0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 27120;
    R(5) = R(29) + 0;
    STFS(sp + 332, 2);
    R(3) = 0;
    STFS(sp + 336, 1);
    STFS(sp + 340, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E6324u, __register_global_object_8076D820);
    R(7) = R(28) + 704;
    R(6) = R(28) + 716;
    R(5) = R(28) + 728;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(D_8042CF84));
    R(4) = R(28) + 1032;
    NV_R(27, gm_u32(R(28) + 704));
    R(3) = R(29) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(28) + 716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 728);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x808E6390u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80980000u);
    R(3) = R(29) + 32;
    NV_R(27, gm_u32(sp + 320));
    NV_R(30, R(30) + 21464);
    R(12) = gm_u32(sp + 324);
    NV_R(31, 0x808E0000u);
    R(11) = gm_u32(sp + 328);
    R(4) = R(31) + 27152;
    R(10) = gm_u32(sp + 308);
    R(5) = R(29) + 16;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E63F8u, __register_global_object_8076D820);
    R(3) = R(28) + 740;
    R(6) = R(28) + 752;
    R(5) = R(28) + 764;
    NV_R(27, gm_u32(R(28) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 96;
    R(10) = gm_u32(R(28) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 764);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x808E6458u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 96;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 80;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 96, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E64B4u, __register_global_object_8076D820);
    R(3) = R(28) + 776;
    R(6) = R(28) + 788;
    R(5) = R(28) + 800;
    NV_R(27, gm_u32(R(28) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 160;
    R(10) = gm_u32(R(28) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 800);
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
    BL(0x808E6514u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 160;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 144;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 160, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E6570u, __register_global_object_8076D820);
    R(3) = R(28) + 812;
    R(6) = R(28) + 824;
    R(5) = R(28) + 836;
    NV_R(27, gm_u32(R(28) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 224;
    R(10) = gm_u32(R(28) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 836);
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
    BL(0x808E65D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 224;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 208;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 224, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E662Cu, __register_global_object_8076D820);
    R(3) = R(28) + 848;
    R(6) = R(28) + 860;
    R(5) = R(28) + 872;
    NV_R(27, gm_u32(R(28) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1176;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 288;
    R(10) = gm_u32(R(28) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 872);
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
    BL(0x808E668Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 288;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 272;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 288, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E66E8u, __register_global_object_8076D820);
    R(3) = R(28) + 884;
    R(6) = R(28) + 896;
    R(5) = R(28) + 908;
    NV_R(27, gm_u32(R(28) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1212;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 352;
    R(10) = gm_u32(R(28) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 908);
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
    BL(0x808E6748u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 352;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 336;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 352, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E67A4u, __register_global_object_8076D820);
    R(3) = R(28) + 920;
    R(6) = R(28) + 932;
    R(5) = R(28) + 944;
    NV_R(27, gm_u32(R(28) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 416;
    R(10) = gm_u32(R(28) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 944);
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
    BL(0x808E6804u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 416;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 400;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 416, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E6860u, __register_global_object_8076D820);
    R(3) = R(28) + 956;
    R(6) = R(28) + 968;
    R(5) = R(28) + 980;
    NV_R(27, gm_u32(R(28) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 480;
    R(10) = gm_u32(R(28) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 980);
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
    BL(0x808E68C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 480;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 27152;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 464;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 480, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E691Cu, __register_global_object_8076D820);
    R(3) = R(28) + 992;
    R(6) = R(28) + 1004;
    R(5) = R(28) + 1016;
    NV_R(27, gm_u32(R(28) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1336;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 544;
    R(10) = gm_u32(R(28) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1016);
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
    BL(0x808E697Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 544;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 27152;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 528;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 544, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808E69D8u, __register_global_object_8076D820);
    R(11) = sp + 368;
}

/* 0x808E69F0: its static destroy */
static void sd_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 20096;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E6B00: the profile's build (WM_SINKSHIP): new daWmSinkShip_c (by its profile) */
static void sk_build(GM_CTX) {
    I2_FN(0x808E6B00u);
    R(3) = 432;
    BL(0x808E6B14u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E6B20u, hle_fn_2_179380);
    }
}

/* 0x808E6B30: (by use) */
static void sk_179380(GM_CTX) {
    I2_FN(0x808E6B30u);
    NV_R(31, R(3));
    BL(0x808E6B48u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = -1;
    R(4) = R(4) + 21616;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 392;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808E6B64u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(31) + 420;
    BL(0x808E6B6Cu, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808E6B90: daWmSinkShip_c::dtor (vtable 0x80985470 + 0x48) */
static void sk_dtor(GM_CTX) {
    I2_FN(0x808E6B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 420;
    BL(0x808E6BC0u, hle_fn_8016A340);
    R(3) = R(30) + 392;
    R(4) = -1;
    BL(0x808E6BCCu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E6BE4u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E6BF0u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E6BFCu, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808E6C0Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808E6C30: daWmSinkShip_c::create (vtable 0x80985470 + 0x8) */
static void sk_create(GM_CTX) {
    I2_FN(0x808E6C30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808E6C48u, hle_fn_2_1795A0);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, F_100);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808E6C74u, hle_fn_2_179650);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E6C90: daWmSinkShip_c::execute (vtable 0x80985470 + 0x20) */
static void sk_execute(GM_CTX) {
    I2_FN(0x808E6C90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E6CB8u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E6CD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808E6CE8u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808E6CF0u, hle_fn_2_179650);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E6D10: daWmSinkShip_c::draw (vtable 0x80985470 + 0x2C) */
static void sk_draw(GM_CTX) {
    I2_FN(0x808E6D10u);
    { uint32_t ea_ = R(3) + 420; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E6D2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E6D40: daWmSinkShip_c::doDelete (vtable 0x80985470 + 0x14) */
static void sk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E6D50: (by use) */
static void sk_1795a0(GM_CTX) {
    I2_FN(0x808E6D50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 392;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808E6D84u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 21584;
    R(4) = R(31) + 21600;
    R(3) = R(3) + 4;
    BL(0x808E6DA4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 21600;
    BL(0x808E6DB4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 420;
    R(4) = sp + 8;
    R(5) = R(30) + 392;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E6DD4u, hle_fn_8016A3A0);
    R(3) = R(30) + 420;
    BL(0x808E6DDCu, hle_fn_800F2A20);
    R(3) = R(30) + 392;
    BL(0x808E6DE4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808E6E00: (by use) */
static void sk_179650(GM_CTX) {
    I2_FN(0x808E6E00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E6E4Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E6E78u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 420;
    R(4) = R(31) + 124;
    BL(0x808E6E84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 420;
    R(4) = R(31) + 220;
    BL(0x808E6E90u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 420;
    R(4) = 0;
    BL(0x808E6E9Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E6EB0: the unit's static init */
static void sk_sinit(GM_CTX) {
    I2_FN(0x808E6EB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13272;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 4);
    R(6) = R(6) + 21536;
    LFS(1, R(5) + 8);
    LFS(0, R(5) + 12);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 28480;
    R(5) = R(5) + 2744;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E6F14u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0AC4, R(0));
}

/* 0x808E6F40: its static destroy */
static void sk_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 21536;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E6F60: the profile's build (WM_SMALLCLOUD): new daWmSmallCloud_c (by its profile) */
static void sc_build(GM_CTX) {
    I2_FN(0x808E6F60u);
    R(3) = 508;
    BL(0x808E6F74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E6F80u, hle_fn_2_1797E0);
    }
}

/* 0x808E6F90: (by use) */
static void sc_1797e0(GM_CTX) {
    I2_FN(0x808E6F90u);
    NV_R(31, R(3));
    BL(0x808E6FA8u, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = -1;
    R(4) = R(4) + 21976;
    gm_set_u32(R(31) + 388, R(0));
    R(3) = R(31) + 396;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808E6FC4u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 424, R(0));
    R(3) = R(31) + 428;
    BL(0x808E6FD4u, hle_fn_8016A2F0);
    R(4) = 0x80860000u;
    R(5) = 0x807C0000u;
    R(3) = R(31) + 440;
    R(6) = 56;
    R(4) = R(4) - 10512;
    R(5) = R(5) - 30464;
    R(7) = 1;
    BL(0x808E6FF4u, __construct_array_802DC9A0);
    R(3) = R(31);
}

/* 0x808E7010: daWmSmallCloud_c::dtor (vtable 0x809855D8 + 0x48) */
static void sc_dtor(GM_CTX) {
    I2_FN(0x808E7010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(0) = gm_u32(R(3) + 504);
    R(4) = 0x80980000u;
    R(4) = R(4) + 21976;
    gm_set_u32(R(3) + 96, R(4));
    if (CMPS(R(0), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 1;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E7068u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(4) = 0x807C0000u;
    R(3) = R(30) + 440;
    R(4) = R(4) - 30464;
    R(5) = 56;
    R(6) = 1;
    BL(0x808E7080u, __destroy_arr_802DCA98);
    R(3) = R(30) + 428;
    R(4) = -1;
    BL(0x808E708Cu, hle_fn_8016A340);
    R(3) = R(30) + 396;
    R(4) = -1;
    BL(0x808E7098u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E70B0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E70BCu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E70C8u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808E70D8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808E7100: daWmSmallCloud_c::create (vtable 0x809855D8 + 0x8) */
static void sc_create(GM_CTX) {
    I2_FN(0x808E7100u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 28;
    BL(0x808E711Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80320000u;
        R(0) = 0;
        R(4) = R(4) + 5296;
        gm_set_u32(R(3) + 0, R(4));
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u8(R(3) + 12, (uint8_t)R(0));
        gm_set_u8(R(3) + 13, (uint8_t)R(0));
        gm_set_u8(R(3) + 14, (uint8_t)R(0));
        gm_set_u32(R(3) + 24, R(0));
    }
    gm_set_u32(R(31) + 504, R(3));
    R(4) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x5u) == 0) {
        R(4) = 0x80940000u;
        R(5) = R(4) - 13256;
        R(4) = (int16_t)ld16(base, (R(4) - 13256));
        gm_set_u32(R(3) + 24, R(5));
        R(4) = R(4) - 1;
        R(0) = (int16_t)ld16(base, (R(5) + 2));
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u32(R(3) + 8, R(0));
    } else {
        R(5) = 0x80940000u;
        R(4) = 7;
        R(5) = R(5) - 13256;
        R(0) = 0;
        R(5) = R(5) + 4;
        gm_set_u32(R(3) + 24, R(5));
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u32(R(3) + 8, R(0));
    }
    R(3) = R(31);
    BL(0x808E71ACu, hle_fn_2_179B80);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, F_400);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808E71D8u, hle_fn_2_179D20);
    R(3) = R(31);
    BL(0x808E71E0u, hle_fn_2_179DD0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E7200: daWmSmallCloud_c::execute (vtable 0x809855D8 + 0x20) */
static void sc_execute(GM_CTX) {
    I2_FN(0x808E7200u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 504);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E722Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(30) + 504);
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(30) + 480);
        BL(0x808E7244u, hle_getAnmRate__12dWmBgmSync_cFf);
        R(3) = R(30) + 440;
        BL(0x808E724Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E725Cu, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808E726Cu, hle_GetCutName__11dCsSeqMng_cFv);
        R(12) = gm_u32(R(30) + 96);
        R(4) = R(3);
        R(3) = R(30);
        R(5) = gm_u8(R(31) + 356);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E7288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(30) + 500);
        R(4) = 0x80940000u;
        R(4) = R(4) - 13244;
        R(3) = R(30);
        R(0) = ((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x808E72A8u, __ptmf_scall_802DCBFC);
    }
    R(3) = R(30);
    BL(0x808E72B4u, hle_fn_2_179EE0);
    R(12) = gm_u32(R(30) + 428);
    R(3) = R(30) + 428;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E72C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x808E72D0u, hle_fn_2_179D20);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E72F0: daWmSmallCloud_c::draw (vtable 0x809855D8 + 0x2C) */
static void sc_draw(GM_CTX) {
    I2_FN(0x808E72F0u);
    { uint32_t ea_ = R(3) + 428; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E730Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E7320: daWmSmallCloud_c::doDelete (vtable 0x809855D8 + 0x14) */
static void sc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E7330: (by use) */
static void sc_179b80(GM_CTX) {
    I2_FN(0x808E7330u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80370000u;
    NV_R(30, 0x80980000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(27, R(3));
    NV_R(30, R(30) + 21736);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 396;
    BL(0x808E736Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(4) = 0x80430000u;
    R(3) = sp + 20;
    R(5) = gm_u8(WM_WORLD_NO);
    R(4) = R(30) + 152;
    R(5) = R(5) + 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x808E7388u, sprintf_802E17DC);
    R(3) = 0x80430000u;
    R(5) = R(30) + 160;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = sp + 20;
    R(3) = R(3) + 4;
    BL(0x808E73A0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(27) + 4);
    NV_R(25, R(30) + 136);
    gm_set_u32(R(27) + 424, R(3));
    R(3) = R(27) + 424;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = gm_u32(R(25) + R(0));
    BL(0x808E73BCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 428;
    R(4) = sp + 8;
    R(5) = R(27) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E73E0u, hle_fn_8016A3A0);
    R(9) = 0x809A0000u;
    R(7) = 0x809A0000u;
    R(0) = gm_u8(D_809A0AE8);
    NV_R(28, 0x80940000u);
    NV_R(29, R(27) + 440);
    R(5) = R(7) + 2776;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    NV_R(28, R(28) - 13232);
    R(0) = 1;
    NV_R(26, 0x80940000u);
    if (CR_BIT(ctx, 2)) {
        R(8) = gm_u32(R(30) + 136);
        R(6) = gm_u32(R(25) + 4);
        R(4) = gm_u32(R(25) + 8);
        R(3) = gm_u32(R(25) + 12);
        gm_set_u32(R(7) + 2776, R(8));
        gm_set_u32(R(5) + 4, R(6));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 12, R(3));
        gm_set_u8(R(9) + 2792, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(27) + 4);
    R(3) = R(27) + 424;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = gm_u32(R(5) + R(0));
    BL(0x808E7444u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(27) + 396;
    R(7) = 0;
    BL(0x808E7464u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + 0);
    R(3) = R(29);
    gm_set_u8(R(27) + 492, (uint8_t)R(0));
    LFS(1, R(26) - 13228);
    BL(0x808E7478u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(26) - 13228);
    R(3) = R(29);
    BL(0x808E7484u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(12) = gm_u32(R(27) + 428);
    R(3) = R(27) + 428;
    R(4) = R(27) + 440;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E749Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27) + 428;
    BL(0x808E74A4u, fn_800F2A10);
    R(3) = R(27) + 396;
    BL(0x808E74ACu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x808E74D0: (by use) */
static void sc_179d20(GM_CTX) {
    I2_FN(0x808E74D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E751Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E7548u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808E7554u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808E7560u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808E756Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E7580: (by use) */
static void sc_179dd0(GM_CTX) {
    I2_FN(0x808E7580u);
    R(4) = 0x80940000u;
    LFS(1, F_1_C58);
    NV_R(31, R(3));
    R(3) = R(3) + 440;
    BL(0x808E75A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 440;
    LFS(1, F_0_C54);
    BL(0x808E75B4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31);
    BL(0x808E75BCu, hle_fn_2_179EE0);
    R(3) = R(31);
    BL(0x808E75C4u, hle_fn_2_179E70);
    R(0) = gm_u32(R(31) + 4);
    R(0) = R(0) & 0xFFu;
    if (CMPS(R(0), 3) == 0) {
        R(3) = R(31) + 428;
        R(4) = 0;
        R(5) = 0;
        BL(0x808E75E4u, hle_fn_8016A2A0);
        R(3) = 5;
        R(4) = 23;
        BL(0x808E75F0u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 292, (uint8_t)R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(31) + 292, (uint8_t)R(0));
        }
    }
}

/* 0x808E7620: (by use) */
static void sc_179e70(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 500, R(0));
}

/* 0x808E7630: (by use) */
static void sc_179e80(GM_CTX) {
    return;
}

/* 0x808E7640: daWmSmallCloud_c::processCutsceneCommand (vtable 0x809855D8 + 0x60) */
static void sc_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E7640u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808E7660u, hle_fn_800F60E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 313, (uint8_t)R(0));
        }
    }
}

/* 0x808E7690: (by use) */
static void sc_179ee0(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(5) = R(3);
    R(4) = 0x80980000u;
    R(3) = 0x80430000u;
    R(4) = R(4) + 21960;
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(5) + 172;
    R(4) = gm_u32(R(4) + R(0));
    hle_fn_801006E0(ctx, base); return;
}

/* 0x808E76C0: the unit's static init */
static void sc_sinit(GM_CTX) {
    I2_FN(0x808E76C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13256;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 36);
    R(6) = R(6) + 21752;
    LFS(1, R(5) + 40);
    LFS(0, R(5) + 44);
    R(4) = 0x808E0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) + 30544;
    R(5) = R(5) + 2760;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E7724u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0AD4, R(0));
}

/* 0x808E7750: its static destroy */
static void sc_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 21752;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808E7770: the profile's build (WM_START): new daWmStart_c (by its profile) */
static void ss_build(GM_CTX) {
    I2_FN(0x808E7770u);
    R(3) = 516;
    BL(0x808E7784u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E7790u, hle_fn_2_179FF0);
    }
}

/* 0x808E77A0: (by use) */
static void ss_179ff0(GM_CTX) {
    I2_FN(0x808E77A0u);
    NV_R(30, R(3));
    BL(0x808E77BCu, hle_fn_800F5FD0);
    R(4) = 0x80980000u;
    R(0) = -1;
    R(4) = R(4) + 22344;
    gm_set_u32(R(30) + 388, R(0));
    R(3) = R(30) + 396;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x808E77D8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 424, R(31));
    R(3) = R(30) + 428;
    BL(0x808E77E8u, hle_fn_8016A2F0);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 444, R(31));
    R(3) = R(3) - 27176;
    gm_set_u32(R(30) + 440, R(3));
    R(3) = R(30) + 452;
    gm_set_u32(R(30) + 448, R(31));
    BL(0x808E7804u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 480, R(31));
    R(3) = R(3) - 27320;
    gm_set_u32(R(30) + 440, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 512, (uint8_t)R(31));
}

/* 0x808E7840: daWmStart_c::dtor (vtable 0x80985748 + 0x48) */
static void ss_dtor(GM_CTX) {
    I2_FN(0x808E7840u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 440;
    BL(0x808E7870u, hle___dt__Q23m3d11anmTexPat_cFv);
    R(3) = R(30) + 428;
    R(4) = -1;
    BL(0x808E787Cu, hle_fn_8016A340);
    R(3) = R(30) + 396;
    R(4) = -1;
    BL(0x808E7888u, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x808E78A0u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x808E78ACu, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E78B8u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808E78C8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808E78F0: daWmStart_c::create (vtable 0x80985748 + 0x8) */
static void ss_create(GM_CTX) {
    I2_FN(0x808E78F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808E790Cu, hle_fn_2_17A910);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = R(31);
    LFS(1, R(31) + 180);
    LFS(0, F_50_C78);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
    BL(0x808E7938u, hle_fn_2_17AA60);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 24180);
    R(0) = gm_u32(R(3) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E7958u, fn_800F1710);
    R(3) = R(31);
    BL(0x808E7960u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808E7970u, hle_fn_800FD920);
        if (CMPS(R(3), 0) == 0) {
            BL(0x808E797Cu, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                BL(0x808E798Cu, hle_fn_800FB380);
            }
        }
    }
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808E79A0u, hle_fn_800FD8A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x808E79B0u, hle_fn_800FD920);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x808E79CCu, hle_fn_800FD8C0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u32(R(31) + 4);
                    R(3) = 0;
                    gm_set_u32(R(31) + 488, R(3));
                    R(0) = rotl32(R(0), 16) & 0xFu;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(30, 0x80980000u);
                        R(3) = R(31) + 428;
                        NV_R(30, R(30) + 22304);
                        BL(0x808E79F8u, hle_fn_80168400);
                        gm_set_u32(sp + 12, R(3));
                        R(4) = R(30);
                        R(3) = sp + 12;
                        BL(0x808E7A08u, hle_fn_80164F00);
                        R(4) = R(3);
                        R(3) = R(31) + 428;
                        R(5) = sp + 16;
                        BL(0x808E7A18u, hle_fn_80168230);
                    } else {
                        NV_R(30, 0x80980000u);
                        R(3) = R(31) + 428;
                        NV_R(30, R(30) + 22308);
                        BL(0x808E7A2Cu, hle_fn_80168400);
                        gm_set_u32(sp + 8, R(3));
                        R(4) = R(30);
                        R(3) = sp + 8;
                        BL(0x808E7A3Cu, hle_fn_80164F00);
                        R(4) = R(3);
                        R(3) = R(31) + 428;
                        R(5) = sp + 16;
                        BL(0x808E7A4Cu, hle_fn_80168230);
                    }
                    BL(0x808E7A50u, hle_isStartPointKinokoHouseStar__6dWmLibFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x809A0000u;
                        R(4) = R(31);
                        R(5) = gm_u32(D_809A0AFC);
                        R(6) = sp + 16;
                        R(3) = 637;
                        R(7) = 0;
                        BL(0x808E7A74u, hle_fn_800F2A00);
                        gm_set_u32(R(31) + 484, R(3));
                        R(0) = 0;
                        gm_set_u32(R(31) + 508, R(0));
                        R(3) = 1;
                        return;
                    }
                    BL(0x808E7A80u, hle_isStartPointKinokoHouseRed__6dWmLibFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x809A0000u;
                        R(4) = R(31);
                        R(5) = gm_u32(D_809A0AFC);
                        R(6) = sp + 16;
                        R(3) = 635;
                        R(7) = 0;
                        BL(0x808E7AA4u, hle_fn_800F2A00);
                        gm_set_u32(R(31) + 484, R(3));
                        R(0) = 0;
                        gm_set_u32(R(31) + 508, R(0));
                        R(3) = 1;
                        return;
                    }
                    BL(0x808E7AB0u, hle_fn_800FB410);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = 0;
                        gm_set_u32(R(31) + 508, R(0));
                        R(3) = 1;
                        return;
                    }
                    R(3) = 0x809A0000u;
                    R(4) = R(31);
                    R(5) = gm_u32(D_809A0AFC);
                    R(6) = sp + 16;
                    R(3) = 636;
                    R(7) = 0;
                    BL(0x808E7AD4u, hle_fn_800F2A00);
                    gm_set_u32(R(31) + 484, R(3));
                    R(0) = 0;
                    gm_set_u32(R(31) + 508, R(0));
                    R(3) = 1;
                    return;
                }
                R(0) = 0;
                gm_set_u32(R(31) + 484, R(0));
                gm_set_u32(R(31) + 488, R(0));
                R(0) = 0;
                gm_set_u32(R(31) + 508, R(0));
                R(3) = 1;
                return;
            }
        }
        R(3) = R(31);
        BL(0x808E79C0u, hle_fn_2_17A390);
        R(0) = 0;
        gm_set_u32(R(31) + 508, R(0));
        R(3) = 1;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(31) + 484, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 488, R(0));
    BL(0x808E7B00u, hle_fn_800FD8A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x808E7B10u, hle_fn_2_17A730);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 292, (uint8_t)R(0));
    R(0) = 0;
    gm_set_u32(R(31) + 508, R(0));
    R(3) = 1;
}

/* 0x808E7B40: (by use) */
static void ss_17a390(GM_CTX) {
    I2_FN(0x808E7B40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0x80980000u);
        R(3) = R(3) + 428;
        NV_R(30, R(30) + 22304);
        BL(0x808E7B7Cu, hle_fn_80168400);
        gm_set_u32(sp + 12, R(3));
        R(4) = R(30);
        R(3) = sp + 12;
        BL(0x808E7B8Cu, hle_fn_80164F00);
        R(4) = R(3);
        R(3) = R(31) + 428;
        R(5) = sp + 16;
        BL(0x808E7B9Cu, hle_fn_80168230);
    } else {
        NV_R(30, 0x80980000u);
        R(3) = R(3) + 428;
        NV_R(30, R(30) + 22308);
        BL(0x808E7BB0u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x808E7BC0u, hle_fn_80164F00);
        R(4) = R(3);
        R(3) = R(31) + 428;
        R(5) = sp + 16;
        BL(0x808E7BD0u, hle_fn_80168230);
    }
    BL(0x808E7BD4u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808E7BE4u, hle_fn_800FD920);
        if (CMPS(R(3), 0) == 0) {
            BL(0x808E7BF0u, hle_fn_800FB330);
            R(0) = 1;
            gm_set_u8(R(31) + 492, (uint8_t)R(0));
            R(4) = 0x80430000u;
            NV_R(30, R(3));
            R(3) = gm_u32(WM_MAP_P);
            R(4) = 0;
            R(0) = gm_u32(R(3) + 13196);
            R(0) = ((int32_t)R(0) * 3064);
            R(3) = R(3) + R(0);
            R(3) = R(3) + 416;
            BL(0x808E7C1Cu, fn_800F1710);
            R(3) = 0x809A0000u;
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            NV_R(29, gm_u32(D_809A0AFC));
            NV_R(28, R(29) | 0x10000u);
            if (CR_BIT(ctx, 2)) {
                BL(0x808E7C34u, hle_CheckIfSinglePlayer);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = R(31);
                    R(5) = R(28);
                    R(6) = sp + 16;
                    R(3) = 636;
                    R(7) = 0;
                    BL(0x808E7C54u, hle_fn_800F2A00);
                    gm_set_u32(R(31) + 484, R(3));
                    R(4) = R(31);
                    R(5) = R(29);
                    R(6) = R(31) + 172;
                    R(3) = 638;
                    R(7) = 0;
                    BL(0x808E7C70u, hle_fn_800F2A00);
                    gm_set_u32(R(31) + 488, R(3));
                    R(0) = 0;
                    R(3) = gm_u32(R(31) + 484);
                    gm_set_u8(R(3) + 292, (uint8_t)R(0));
                    R(3) = gm_u32(R(31) + 488);
                    gm_set_u8(R(3) + 292, (uint8_t)R(0));
                    R(3) = R(31);
                    BL(0x808E7EBCu, hle_fn_2_17A730);
                    return;
                }
                R(0) = 0;
                gm_set_u32(R(31) + 484, R(0));
                gm_set_u32(R(31) + 488, R(0));
                R(3) = R(31);
                BL(0x808E7EBCu, hle_fn_2_17A730);
                return;
            }
            if (CMPS(R(30), 9) == 0) {
                R(4) = R(31);
                R(5) = R(28);
                R(6) = sp + 16;
                R(3) = 637;
                R(7) = 0;
                BL(0x808E7CBCu, hle_fn_800F2A00);
                gm_set_u32(R(31) + 484, R(3));
                R(4) = R(31);
                R(5) = R(29);
                R(6) = R(31) + 172;
                R(3) = 638;
                R(7) = 0;
                BL(0x808E7CD8u, hle_fn_800F2A00);
                gm_set_u32(R(31) + 488, R(3));
                R(0) = 0;
                R(3) = gm_u32(R(31) + 484);
                gm_set_u8(R(3) + 292, (uint8_t)R(0));
                R(3) = gm_u32(R(31) + 488);
                gm_set_u8(R(3) + 292, (uint8_t)R(0));
                R(3) = R(31);
                BL(0x808E7EBCu, hle_fn_2_17A730);
                return;
            }
            if (CMPS(R(30), 3) >= 0) {
                R(4) = R(31);
                R(5) = R(28);
                R(6) = sp + 16;
                R(3) = 635;
                R(7) = 0;
                BL(0x808E7D14u, hle_fn_800F2A00);
                gm_set_u32(R(31) + 484, R(3));
                R(4) = R(31);
                R(5) = R(29);
                R(6) = R(31) + 172;
                R(3) = 638;
                R(7) = 0;
                BL(0x808E7D30u, hle_fn_800F2A00);
                gm_set_u32(R(31) + 488, R(3));
                R(0) = 0;
                R(3) = gm_u32(R(31) + 484);
                gm_set_u8(R(3) + 292, (uint8_t)R(0));
                R(3) = gm_u32(R(31) + 488);
                gm_set_u8(R(3) + 292, (uint8_t)R(0));
                R(3) = R(31);
                BL(0x808E7EBCu, hle_fn_2_17A730);
                return;
            }
            if (CMPS(R(30), 1) < 0) {
                R(3) = R(31);
                BL(0x808E7EBCu, hle_fn_2_17A730);
                return;
            }
            R(4) = R(31);
            R(5) = R(28);
            R(6) = sp + 16;
            R(3) = 636;
            R(7) = 0;
            BL(0x808E7D6Cu, hle_fn_800F2A00);
            gm_set_u32(R(31) + 484, R(3));
            R(4) = R(31);
            R(5) = R(29);
            R(6) = R(31) + 172;
            R(3) = 638;
            R(7) = 0;
            BL(0x808E7D88u, hle_fn_800F2A00);
            gm_set_u32(R(31) + 488, R(3));
            R(0) = 0;
            R(3) = gm_u32(R(31) + 484);
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
            R(3) = gm_u32(R(31) + 488);
            gm_set_u8(R(3) + 292, (uint8_t)R(0));
            R(3) = R(31);
            BL(0x808E7EBCu, hle_fn_2_17A730);
            return;
        }
    }
    NV_R(30, 0);
    gm_set_u8(R(31) + 492, (uint8_t)R(30));
    R(3) = 0x80430000u;
    R(5) = 0x809A0000u;
    R(3) = gm_u32(R(3) - 24180);
    R(4) = 1;
    NV_R(28, gm_u32(D_809A0AFC));
    R(0) = gm_u32(R(3) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 416;
    BL(0x808E7DD4u, fn_800F1710);
    BL(0x808E7DD8u, hle_isStartPointKinokoHouseStar__6dWmLibFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(5) = R(28);
        R(6) = sp + 16;
        R(3) = 637;
        R(7) = 0;
        BL(0x808E7DF8u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 484, R(3));
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(31) + 172;
        R(3) = 638;
        R(7) = 0;
        BL(0x808E7E14u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 488, R(3));
        gm_set_u8(R(31) + 292, (uint8_t)R(30));
        R(3) = R(31);
        BL(0x808E7EBCu, hle_fn_2_17A730);
        return;
    }
    BL(0x808E7E24u, hle_isStartPointKinokoHouseRed__6dWmLibFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(5) = R(28);
        R(6) = sp + 16;
        R(3) = 635;
        R(7) = 0;
        BL(0x808E7E44u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 484, R(3));
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(31) + 172;
        R(3) = 638;
        R(7) = 0;
        BL(0x808E7E60u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 488, R(3));
        gm_set_u8(R(31) + 292, (uint8_t)R(30));
        R(3) = R(31);
        BL(0x808E7EBCu, hle_fn_2_17A730);
        return;
    }
    BL(0x808E7E70u, hle_fn_800FB410);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(31);
        R(5) = R(28);
        R(6) = sp + 16;
        R(3) = 636;
        R(7) = 0;
        BL(0x808E7E90u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 484, R(3));
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(31) + 172;
        R(3) = 638;
        R(7) = 0;
        BL(0x808E7EACu, hle_fn_800F2A00);
        gm_set_u32(R(31) + 488, R(3));
        gm_set_u8(R(31) + 292, (uint8_t)R(30));
    }
    R(3) = R(31);
    BL(0x808E7EBCu, hle_fn_2_17A730);
}

/* 0x808E7EE0: (by use) */
static void ss_17a730(GM_CTX) {
    I2_FN(0x808E7EE0u);
    NV_R(31, R(3));
    BL(0x808E7EF8u, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808E7F08u, hle_fn_800FD920);
        if (CMPS(R(3), 0) == 0) {
            BL(0x808E7F14u, hle_fn_800FB330);
            if (CMPS(R(3), 0) == 0) {
                BL(0x808E7F20u, hle_CheckIfSinglePlayer);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 6;
                    BL(0x808E7F30u, hle_fn_800FB380);
                    R(0) = 1;
                    gm_set_u8(R(31) + 512, (uint8_t)R(0));
                }
            } else {
                if (CMPS(R(3), 9) == 0) {
                    BL(0x808E7F48u, hle_CheckIfSinglePlayer);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 4;
                        BL(0x808E7F58u, hle_fn_800FB380);
                    } else {
                        R(3) = 1;
                        BL(0x808E7F64u, hle_fn_800FB380);
                    }
                    R(0) = 1;
                    gm_set_u8(R(31) + 512, (uint8_t)R(0));
                } else {
                    if (CMPS(R(3), 3) >= 0) {
                        BL(0x808E7F7Cu, hle_CheckIfSinglePlayer);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 5;
                            BL(0x808E7F8Cu, hle_fn_800FB380);
                        } else {
                            R(3) = 2;
                            BL(0x808E7F98u, hle_fn_800FB380);
                        }
                        R(0) = 1;
                        gm_set_u8(R(31) + 512, (uint8_t)R(0));
                    } else {
                        if (CMPS(R(3), 1) >= 0) {
                            BL(0x808E7FB0u, hle_CheckIfSinglePlayer);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = 6;
                                BL(0x808E7FC0u, hle_fn_800FB380);
                            } else {
                                R(3) = 3;
                                BL(0x808E7FCCu, hle_fn_800FB380);
                            }
                            R(0) = 1;
                            gm_set_u8(R(31) + 512, (uint8_t)R(0));
                        }
                    }
                }
            }
        }
    }
}

/* 0x808E7FF0: daWmStart_c::execute (vtable 0x80985748 + 0x20) */
static void ss_execute(GM_CTX) {
    I2_FN(0x808E7FF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(31);
    BL(0x808E8018u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + 96);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E8034u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 388);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = R(30) + 172;
    BL(0x808E8048u, hle_GetNodePos__9daWmMap_cFlR7mVec3_c);
    R(3) = R(30);
    BL(0x808E8050u, hle_fn_2_17AA60);
    R(12) = gm_u32(R(30) + 440);
    R(3) = R(30) + 440;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E8064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808E8080: daWmStart_c::draw (vtable 0x80985748 + 0x2C) */
static void ss_draw(GM_CTX) {
    I2_FN(0x808E8080u);
    { uint32_t ea_ = R(3) + 428; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E809Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E80B0: daWmStart_c::doDelete (vtable 0x80985748 + 0x14) */
static void ss_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E80C0: (by use) */
static void ss_17a910(GM_CTX) {
    I2_FN(0x808E80C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 396;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808E80F8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80980000u);
    R(5) = R(5) + 22312;
    R(4) = R(30) + 22328;
    R(3) = R(3) + 4;
    BL(0x808E8118u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 424, R(3));
    R(3) = R(29) + 424;
    R(4) = R(30) + 22328;
    BL(0x808E8128u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 428;
    R(4) = sp + 8;
    R(5) = R(29) + 396;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E814Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 424;
    R(4) = R(30) + 22328;
    BL(0x808E8158u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 440;
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 16, R(31));
    R(6) = R(29) + 396;
    R(7) = 0;
    R(8) = 1;
    BL(0x808E817Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 428);
    R(3) = R(29) + 428;
    R(4) = R(29) + 440;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E8194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80940000u);
    R(3) = R(29) + 440;
    LFS(1, F_0_C7C);
    R(4) = 0;
    BL(0x808E81A8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u32(R(29) + 4);
    R(0) = rotl32(R(0), 16) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) - 13188);
        R(3) = R(29) + 440;
        R(4) = 0;
        BL(0x808E81C4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(3) = R(29) + 428;
        BL(0x808E81ECu, hle_fn_800F2A20);
        R(3) = R(29) + 396;
        BL(0x808E81F4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0x80940000u;
        R(3) = R(29) + 440;
        LFS(1, F_1_C80);
        R(4) = 0;
        BL(0x808E81E4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29) + 428;
    BL(0x808E81ECu, hle_fn_800F2A20);
    R(3) = R(29) + 396;
    BL(0x808E81F4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808E8210: (by use) */
static void ss_17aa60(GM_CTX) {
    I2_FN(0x808E8210u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(5) = (int16_t)ld16(base, (R(3) + 256));
    R(4) = (int16_t)ld16(base, (R(3) + 258));
    R(0) = (int16_t)ld16(base, (R(3) + 260));
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    STFS(sp + 36, 3);
    st16(base, sp + 20, R(5));
    st16(base, sp + 22, R(4));
    st16(base, sp + 24, R(0));
    BL(0x808E825Cu, PSMTXTrans_801C0BD0);
    R(6) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    R(7) = ld16(base, sp + 22);
    R(4) = sp + 8;
    R(0) = ld16(base, sp + 20);
    R(5) = sp + 12;
    st16(base, sp + 16, R(6));
    R(6) = sp + 16;
    st16(base, sp + 12, R(7));
    st16(base, sp + 8, R(0));
    BL(0x808E8288u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 428;
    R(4) = R(31) + 124;
    BL(0x808E8294u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 428;
    R(4) = R(31) + 220;
    BL(0x808E82A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 428;
    R(4) = 0;
    BL(0x808E82ACu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E82C0: daWmStart_c::processCutsceneCommand (vtable 0x80985748 + 0x60) */
static void ss_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E82C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(29, R(3));
    NV_R(30, R(4));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 64;
        return;
    }
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, gm_u32(WCAMERA_P));
    int skip_11 = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 96);
        int skip_8 = 0;
        int skip_9 = 0;
        int skip_10 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 97) == 0) {
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPS(R(4), 60) == 0) {
                    skip_9 = 1;
                }
                if (!skip_9) {
                    if (CMPS(R(4), 98) == 0) {
                        skip_10 = 1;
                    }
                    if (!skip_10) {
                        skip_11 = 1;
                    }
                }
            }
        }
        if (!skip_11) {
            if (!skip_10) {
                if (!skip_9) {
                    if (!skip_8) {
                        R(0) = gm_u32(R(3) + 488);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u8(R(3) + 492);
                            if (CMPS(R(0), 0) != 0) {
                                R(4) = 0x80430000u;
                                R(3) = sp + 8;
                                R(4) = gm_u32(R(4) - 24160);
                                R(4) = gm_u32(R(4) + 668);
                                R(12) = gm_u32(R(4) + 4);
                                R(12) = gm_u32(R(12) + 48);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808E8350u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                LFS(0, sp + 8);
                                R(3) = 0x80940000u;
                                STFS(R(29) + 496, 0);
                                R(6) = 2;
                                R(5) = R(29) + 496;
                                R(4) = 0;
                                LFS(0, sp + 12);
                                R(3) = R(3) - 13208;
                                STFS(R(29) + 500, 0);
                                R(0) = 30;
                                LFS(0, sp + 16);
                                STFS(R(29) + 504, 0);
                                gm_set_u32(R(31) + 1540, R(6));
                                gm_set_u32(R(31) + 1524, R(5));
                                gm_set_u32(R(31) + 1520, R(4));
                                gm_set_u8(R(31) + 1572, (uint8_t)R(4));
                                gm_set_u32(R(31) + 1544, R(4));
                                gm_set_u32(R(31) + 1820, R(3));
                                gm_set_u32(R(29) + 508, R(0));
                                skip_11 = 1;
                            }
                        }
                        if (!skip_11) {
                            R(12) = gm_u32(R(29) + 96);
                            R(3) = R(29);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808E83B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    } else {
                        R(4) = gm_u32(R(3) + 488);
                        if (CMPS(R(4), 0) != 0) {
                            R(0) = gm_u8(R(3) + 492);
                            if (CMPS(R(0), 0) != 0) {
                                NV_R(27, 0);
                                gm_set_u8(R(3) + 292, (uint8_t)R(27));
                                NV_R(28, 1);
                                R(3) = 0x80430000u;
                                gm_set_u8(R(4) + 292, (uint8_t)R(28));
                                R(4) = 33;
                                R(6) = 0;
                                R(7) = 0;
                                R(5) = gm_u32(R(29) + 488);
                                R(3) = gm_u32(R(3) - 23956);
                                R(5) = R(5) + 172;
                                BL(0x808E8400u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                                R(3) = gm_u32(R(29) + 484);
                                gm_set_u8(R(3) + 292, (uint8_t)R(28));
                                gm_set_u32(R(29) + 508, R(27));
                            }
                        }
                    }
                } else {
                    R(0) = gm_u32(R(3) + 488);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u8(R(3) + 492);
                        if (CMPS(R(0), 0) == 0) {
                            BL(0x808E842Cu, hle_fn_800FD920);
                            if (CMPS(R(3), 0) != 0) {
                                R(3) = gm_u32(R(29) + 488);
                                R(0) = 1;
                                gm_set_u8(R(29) + 292, (uint8_t)R(0));
                                R(0) = 0;
                                gm_set_u8(R(3) + 292, (uint8_t)R(0));
                                gm_set_u32(R(29) + 508, R(0));
                            }
                        }
                    }
                }
            } else {
                R(0) = gm_u32(R(3) + 488);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(3) + 492);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = 7;
                        gm_set_u32(R(31) + 1540, R(0));
                        R(0) = sp + 20;
                        R(4) = 0x80940000u;
                        gm_set_u32(R(31) + 1524, R(0));
                        R(5) = 0;
                        R(4) = R(4) - 13208;
                        R(0) = 30;
                        gm_set_u32(R(31) + 1520, R(5));
                        gm_set_u8(R(31) + 1572, (uint8_t)R(5));
                        gm_set_u32(R(31) + 1544, R(5));
                        gm_set_u32(R(31) + 1820, R(4));
                        gm_set_u32(R(3) + 508, R(0));
                        skip_11 = 1;
                    }
                }
                if (!skip_11) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E84B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    if (CMPS(R(30), 96) != 0) {
        if (CMPS(R(30), 97) == 0) {
            R(0) = gm_u32(R(29) + 488);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(29) + 492);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(29) + 508);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(29) + 508, R(0));
                        R(11) = sp + 64;
                        return;
                    }
                    R(3) = 0x80430000u;
                    R(4) = 1;
                    R(3) = gm_u32(R(3) - 24180);
                    R(0) = gm_u32(R(3) + 13196);
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(3) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x808E8564u, fn_800F1710);
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E8578u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 64;
                    return;
                }
            }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E8590u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        if (CMPS(R(30), 60) == 0) {
            R(0) = gm_u32(R(29) + 488);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29);
                BL(0x808E85A8u, hle_fn_800FD920);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(29) + 508);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(29) + 508, R(0));
                        R(11) = sp + 64;
                        return;
                    }
                    R(3) = 0x80430000u;
                    R(4) = 0;
                    R(3) = gm_u32(R(3) - 24180);
                    R(0) = gm_u32(R(3) + 13196);
                    R(0) = ((int32_t)R(0) * 3064);
                    R(3) = R(3) + R(0);
                    R(3) = R(3) + 416;
                    BL(0x808E85E8u, fn_800F1710);
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E85FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 64;
                    return;
                }
            }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E8614u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        if (CMPS(R(30), 98) == 0) {
            R(0) = gm_u32(R(31) + 1524);
            if (CMPS(R(0), 0) != 0) {
                R(11) = sp + 64;
                return;
            }
            LFS(1, R(31) + 1260);
            R(0) = 0;
            LFS(0, R(31) + 1248);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + 1264);
                LFS(0, R(31) + 1252);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + 1268);
                    LFS(0, R(31) + 1256);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                    }
                }
            }
            if (CMPS(R(0), 0) == 0) {
                R(11) = sp + 64;
                return;
            }
            R(3) = gm_u32(R(29) + 508);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(29) + 508, R(0));
                R(11) = sp + 64;
                return;
            }
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E8690u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        R(0) = 1;
        gm_set_u8(R(29) + 313, (uint8_t)R(0));
        R(11) = sp + 64;
        return;
    }
    R(0) = gm_u32(R(31) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 64;
        return;
    }
    R(3) = gm_u32(R(29) + 508);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(29) + 508, R(0));
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E8510u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
}

/* 0x808E86C0: the unit's static init */
static void ss_sinit(GM_CTX) {
    I2_FN(0x808E86C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13208;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 28);
    R(6) = R(6) + 22256;
    LFS(1, R(5) + 32);
    LFS(0, R(5) + 36);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 30896;
    R(5) = R(5) + 2800;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808E8724u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0AFC, R(0));
}

/* 0x808E8750: its static destroy */
static void ss_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 22256;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void ro_selftest(GM_CTX);   /* (below: RT_GM_SELFTEST=wmobjs) */
GM_HLE_VOID(fn_2_175F60, A(0), NB_SIZE) { nb_build(GM_PASS); }
GM_HLE_INT (fn_2_175F90, A(0), NB_SIZE) { nb_175f90(GM_PASS); }
GM_HLE_INT (fn_2_175FE0, A(0), NB_SIZE) { nb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_176080, A(0), NB_SIZE) { nb_create(GM_PASS); }
GM_HLE_INT (fn_2_1760C0, A(0), NB_SIZE) { nb_execute(GM_PASS); }
GM_HLE_INT (fn_2_176140, A(0), NB_SIZE) { nb_draw(GM_PASS); }
GM_HLE_INT (fn_2_176180, A(0), NB_SIZE) { nb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_176190, A(0), NB_SIZE) { nb_176190(GM_PASS); }
GM_HLE_VOID(fn_2_176240, A(0), NB_SIZE) { nb_176240(GM_PASS); }
GM_HLE_VOID(fn_2_176270, A(0), NB_SIZE) { nb_176270(GM_PASS); }
GM_HLE_VOID(fn_2_176320, A(0), NB_SIZE) { nb_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_176550, A(0), NB_SIZE) { nb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1765E0, A(0), NB_SIZE) { nb_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_176600, A(0), PC_SIZE) { pc_build(GM_PASS); }
GM_HLE_INT (fn_2_176630, A(0), PC_SIZE) { pc_176630(GM_PASS); }
GM_HLE_INT (fn_2_1766B0, A(0), PC_SIZE) { pc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_176760, A(0), PC_SIZE) { pc_create(GM_PASS); }
GM_HLE_INT (fn_2_1767E0, A(0), PC_SIZE) { pc_execute(GM_PASS); }
GM_HLE_INT (fn_2_176890, A(0), PC_SIZE) { pc_draw(GM_PASS); }
GM_HLE_INT (fn_2_1768C0, A(0), PC_SIZE) { pc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1768D0, A(0), PC_SIZE) { pc_1768d0(GM_PASS); }
GM_HLE_VOID(fn_2_176A30, A(0), PC_SIZE) { pc_176a30(GM_PASS); }
GM_HLE_VOID(fn_2_176AE0, A(0), PC_SIZE) { pc_176ae0(GM_PASS); }
GM_HLE_VOID(fn_2_176AF0, A(0), PC_SIZE) { pc_176af0(GM_PASS); }
GM_HLE_VOID(fn_2_176B00, A(0), PC_SIZE) { pc_176b00(GM_PASS); }
GM_HLE_VOID(fn_2_176B10, A(0), PC_SIZE) { pc_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_176B60, A(0), PC_SIZE) { pc_176b60(GM_PASS); }
GM_HLE_VOID(fn_2_176BF0, A(0), PC_SIZE) { pc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_176C80, A(0), PC_SIZE) { pc_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_176CA0, A(0), PK_SIZE) { pk_build(GM_PASS); }
GM_HLE_VOID(fn_2_176CD0, A(0), PK_SIZE) { pk_176cd0(GM_PASS); }
GM_HLE_INT (fn_2_176D80, A(0), PK_SIZE) { pk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_176E40, A(0), PK_SIZE) { pk_create(GM_PASS); }
GM_HLE_INT (fn_2_176EB0, A(0), PK_SIZE) { pk_execute(GM_PASS); }
GM_HLE_INT (fn_2_176F60, A(0), PK_SIZE) { pk_draw(GM_PASS); }
GM_HLE_VOID(fn_2_176F90, A(0), PK_SIZE) { pk_176f90(GM_PASS); }
GM_HLE_VOID(fn_2_177010, A(0), PK_SIZE) { pk_177010(GM_PASS); }
GM_HLE_INT (fn_2_177020, A(0), PK_SIZE) { pk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_177030, A(0), PK_SIZE) { pk_177030(GM_PASS); }
GM_HLE_VOID(fn_2_177180, A(0), PK_SIZE) { pk_177180(GM_PASS); }
GM_HLE_VOID(fn_2_177230, A(0), PK_SIZE) { pk_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_1773B0, A(0), PK_SIZE) { pk_1773b0(GM_PASS); }
GM_HLE_VOID(fn_2_177430, A(0), PK_SIZE) { pk_177430(GM_PASS); }
GM_HLE_VOID(fn_2_1774C0, A(0), PK_SIZE) { pk_1774c0(GM_PASS); }
GM_HLE_VOID(fn_2_177550, A(0), PK_SIZE) { pk_177550(GM_PASS); }
GM_HLE_VOID(fn_2_1775B0, A(0), PK_SIZE) { pk_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_177640, A(0), PK_SIZE) { pk_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_177660, A(0), SD_SIZE) { sd_build(GM_PASS); }
GM_HLE_INT (fn_2_177690, A(0), SD_SIZE) { sd_177690(GM_PASS); }
GM_HLE_INT (fn_2_1777F0, A(0), SD_SIZE) { sd_1777f0(GM_PASS); }
GM_HLE_INT (fn_2_177830, A(0), SD_SIZE) { sd_177830(GM_PASS); }
GM_HLE_INT (fn_2_177870, A(0), SD_SIZE) { sd_177870(GM_PASS); }
GM_HLE_INT (fn_2_1778D0, A(0), SD_SIZE) { sd_vf80(GM_PASS); }
GM_HLE_INT (fn_2_177940, A(0), SD_SIZE) { sd_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_177A80, A(0), SD_SIZE) { sd_create(GM_PASS); }
GM_HLE_INT (fn_2_177B10, A(0), SD_SIZE) { sd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_177BF0, A(0), SD_SIZE) { sd_vf88(GM_PASS); }
GM_HLE_VOID(fn_2_177C00, A(0), SD_SIZE) { sd_177c00(GM_PASS); }
GM_HLE_VOID(fn_2_177CB0, A(0), SD_SIZE) { sd_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_2_177CC0, A(0), SD_SIZE) { sd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_177CF0, A(0), SD_SIZE) { sd_177cf0(GM_PASS); }
GM_HLE_VOID(fn_2_177E40, A(0), SD_SIZE) { sd_177e40(GM_PASS); }
GM_HLE_VOID(fn_2_177E90, A(0), SD_SIZE) { sd_st0_init(GM_PASS); }
GM_HLE_VOID(fn_2_177EC0, A(0), SD_SIZE) { sd_st0_exec(GM_PASS); }
GM_HLE_VOID(fn_2_177FC0, A(0), SD_SIZE) { sd_vf90(GM_PASS); }
GM_HLE_VOID(fn_2_177FD0, A(0), SD_SIZE) { sd_st0_fini(GM_PASS); }
GM_HLE_VOID(fn_2_177FE0, A(0), SD_SIZE) { sd_st1_init(GM_PASS); }
GM_HLE_VOID(fn_2_178090, A(0), SD_SIZE) { sd_st1_exec(GM_PASS); }
GM_HLE_VOID(fn_2_1780C4, A(0), SD_SIZE) { sd_1780c4(GM_PASS); }
GM_HLE_VOID(fn_2_1780D0, A(0), SD_SIZE) { sd_st1_fini(GM_PASS); }
GM_HLE_VOID(fn_2_1780E0, A(0), SD_SIZE) { sd_st6_init(GM_PASS); }
GM_HLE_VOID(fn_2_178180, A(0), SD_SIZE) { sd_st6_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178190, A(0), SD_SIZE) { sd_st6_fini(GM_PASS); }
GM_HLE_VOID(fn_2_1781A0, A(0), SD_SIZE) { sd_st2_init(GM_PASS); }
GM_HLE_VOID(fn_2_178200, A(0), SD_SIZE) { sd_st2_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178380, A(0), SD_SIZE) { sd_st2_fini(GM_PASS); }
GM_HLE_VOID(fn_2_178390, A(0), SD_SIZE) { sd_st3_init(GM_PASS); }
GM_HLE_VOID(fn_2_1783E0, A(0), SD_SIZE) { sd_st3_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178510, A(0), SD_SIZE) { sd_st3_fini(GM_PASS); }
GM_HLE_VOID(fn_2_178520, A(0), SD_SIZE) { sd_st4_init(GM_PASS); }
GM_HLE_VOID(fn_2_178580, A(0), SD_SIZE) { sd_st4_exec(GM_PASS); }
GM_HLE_VOID(fn_2_1785A8, A(0), SD_SIZE) { sd_1785a8(GM_PASS); }
GM_HLE_VOID(fn_2_1785B0, A(0), SD_SIZE) { sd_st4_fini(GM_PASS); }
GM_HLE_VOID(fn_2_1785C0, A(0), SD_SIZE) { sd_st7_init(GM_PASS); }
GM_HLE_VOID(fn_2_178630, A(0), SD_SIZE) { sd_st7_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178640, A(0), SD_SIZE) { sd_st7_fini(GM_PASS); }
GM_HLE_VOID(fn_2_178650, A(0), SD_SIZE) { sd_st5_init(GM_PASS); }
GM_HLE_VOID(fn_2_1786C0, A(0), SD_SIZE) { sd_st5_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178750, A(0), SD_SIZE) { sd_st5_fini(GM_PASS); }
GM_HLE_VOID(fn_2_178760, A(0), SD_SIZE) { sd_st8_init(GM_PASS); }
GM_HLE_VOID(fn_2_178800, A(0), SD_SIZE) { sd_st8_exec(GM_PASS); }
GM_HLE_VOID(fn_2_178820, A(0), SD_SIZE) { sd_st8_fini(GM_PASS); }
GM_HLE_VOID(fn_2_178830, A(0), SD_SIZE) { sd_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_178880, A(0), SD_SIZE) { sd_178880(GM_PASS); }
GM_HLE_INT (fn_2_178930, A(0), SD_SIZE) { sd_178930(GM_PASS); }
GM_HLE_VOID(fn_2_178990, A(0), SD_SIZE) { sd_178990(GM_PASS); }
GM_HLE_VOID(fn_2_1789A0, A(0), SD_SIZE) { sd_1789a0(GM_PASS); }
GM_HLE_VOID(fn_2_1789C0, A(0), SD_SIZE) { sd_1789c0(GM_PASS); }
GM_HLE_VOID(fn_2_1789E0, A(0), SD_SIZE) { sd_1789e0(GM_PASS); }
GM_HLE_VOID(fn_2_178A00, A(0), SD_SIZE) { sd_vf84(GM_PASS); }
GM_HLE_VOID(fn_2_178A10, A(0), SD_SIZE) { sd_vf8C(GM_PASS); }
GM_HLE_VOID(fn_2_178A20, A(0), SD_SIZE) { sd_vf94(GM_PASS); }
GM_HLE_VOID(fn_2_178A30, A(0), SD_SIZE) { sd_vf98(GM_PASS); }
GM_HLE_VOID(fn_2_178A40, A(0), SD_SIZE) { sd_vf9C(GM_PASS); }
GM_HLE_VOID(fn_2_178A50, A(0), SD_SIZE) { sd_178a50(GM_PASS); }
GM_HLE_VOID(fn_2_178A60, A(0), SD_SIZE) { sd_178a60(GM_PASS); }
GM_HLE_VOID(fn_2_178B00, A(0), SD_SIZE) { sd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_179240, A(0), SD_SIZE) { sd_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_179350, A(0), SK_SIZE) { sk_build(GM_PASS); }
GM_HLE_INT (fn_2_179380, A(0), SK_SIZE) { sk_179380(GM_PASS); }
GM_HLE_INT (fn_2_1793E0, A(0), SK_SIZE) { sk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_179480, A(0), SK_SIZE) { sk_create(GM_PASS); }
GM_HLE_INT (fn_2_1794E0, A(0), SK_SIZE) { sk_execute(GM_PASS); }
GM_HLE_INT (fn_2_179560, A(0), SK_SIZE) { sk_draw(GM_PASS); }
GM_HLE_INT (fn_2_179590, A(0), SK_SIZE) { sk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1795A0, A(0), SK_SIZE) { sk_1795a0(GM_PASS); }
GM_HLE_VOID(fn_2_179650, A(0), SK_SIZE) { sk_179650(GM_PASS); }
GM_HLE_VOID(fn_2_179700, A(0), SK_SIZE) { sk_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_179790, A(0), SK_SIZE) { sk_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_1797B0, A(0), SC_SIZE) { sc_build(GM_PASS); }
GM_HLE_INT (fn_2_1797E0, A(0), SC_SIZE) { sc_1797e0(GM_PASS); }
GM_HLE_INT (fn_2_179860, A(0), SC_SIZE) { sc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_179950, A(0), SC_SIZE) { sc_create(GM_PASS); }
GM_HLE_INT (fn_2_179A50, A(0), SC_SIZE) { sc_execute(GM_PASS); }
GM_HLE_INT (fn_2_179B40, A(0), SC_SIZE) { sc_draw(GM_PASS); }
GM_HLE_INT (fn_2_179B70, A(0), SC_SIZE) { sc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_179B80, A(0), SC_SIZE) { sc_179b80(GM_PASS); }
GM_HLE_VOID(fn_2_179D20, A(0), SC_SIZE) { sc_179d20(GM_PASS); }
GM_HLE_VOID(fn_2_179DD0, A(0), SC_SIZE) { sc_179dd0(GM_PASS); }
GM_HLE_VOID(fn_2_179E70, A(0), SC_SIZE) { sc_179e70(GM_PASS); }
GM_HLE_VOID(fn_2_179E80, A(0), SC_SIZE) { sc_179e80(GM_PASS); }
GM_HLE_VOID(fn_2_179E90, A(0), SC_SIZE) { sc_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_179EE0, A(0), SC_SIZE) { sc_179ee0(GM_PASS); }
GM_HLE_VOID(fn_2_179F10, A(0), SC_SIZE) { sc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_179FA0, A(0), SC_SIZE) { sc_destroy(GM_PASS); }
GM_HLE_VOID(fn_2_179FC0, A(0), SS_SIZE) { ss_build(GM_PASS); }
GM_HLE_VOID(fn_2_179FF0, A(0), SS_SIZE) { ss_179ff0(GM_PASS); }
GM_HLE_INT (fn_2_17A090, A(0), SS_SIZE) { ss_dtor(GM_PASS); }
GM_HLE_INT (fn_2_17A140, A(0), SS_SIZE) { ss_create(GM_PASS); }
GM_HLE_VOID(fn_2_17A390, A(0), SS_SIZE) { ss_17a390(GM_PASS); }
GM_HLE_VOID(fn_2_17A730, A(0), SS_SIZE) { ss_17a730(GM_PASS); }
GM_HLE_INT (fn_2_17A840, A(0), SS_SIZE) { ro_selftest(GM_PASS); ss_execute(GM_PASS); }
GM_HLE_INT (fn_2_17A8D0, A(0), SS_SIZE) { ss_draw(GM_PASS); }
GM_HLE_INT (fn_2_17A900, A(0), SS_SIZE) { ss_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_17A910, A(0), SS_SIZE) { ss_17a910(GM_PASS); }
GM_HLE_VOID(fn_2_17AA60, A(0), SS_SIZE) { ss_17aa60(GM_PASS); }
GM_HLE_VOID(fn_2_17AB10, A(0), SS_SIZE) { ss_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_17AF10, A(0), SS_SIZE) { ss_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_17AFA0, A(0), SS_SIZE) { ss_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmobjs)
   The objects' functions that work on the object alone - the note block's position tests, the
   flag clears, the sand pillar's height test and its first state's initialize (by its parameter),
   the pointer clear, the doDeletes and the empty ones - over a scratch object with random contents;
   run once from the start point's execute (on the world map: the only one of these objects World 1
   has). Not here: what needs the models / animations (the draws, the states' animation setters),
   the creation, the static inits / destroys. */
#define RO_SCRATCH          0x80380000u
#define RO_SCRATCH_LEN      0x540
#define RO_S_PTR            (RO_SCRATCH + 0x520)
static const gm_test_t ro_tests[] = {
    GM_TEST(fn_2_176240, 0, ""), GM_TEST(fn_2_176AF0, 0, ""), GM_TEST(fn_2_176AE0, 0, ""), GM_TEST(fn_2_176B00, 0, ""),
    GM_TEST(fn_2_177010, 0, ""), GM_TEST(fn_2_177E40, 0, ""), GM_TEST(fn_2_177E90, 0, ""), GM_TEST(fn_2_179E70, 0, ""),
    GM_TEST(fn_2_179E80, 0, ""), GM_TEST(fn_2_178990, 0, "P"), GM_TEST(fn_2_176180, 0, ""), GM_TEST(fn_2_1768C0, 0, ""),
    GM_TEST(fn_2_177020, 0, ""), GM_TEST(fn_2_179590, 0, ""), GM_TEST(fn_2_179B70, 0, ""), GM_TEST(fn_2_17A900, 0, ""),
    GM_TEST(fn_2_177CB0, 0, ""), GM_TEST(fn_2_177FD0, 0, ""), GM_TEST(fn_2_1780C4, 0, ""), GM_TEST(fn_2_1780D0, 0, ""),
    GM_TEST(fn_2_178180, 0, ""), GM_TEST(fn_2_178190, 0, ""), GM_TEST(fn_2_178380, 0, ""), GM_TEST(fn_2_178510, 0, ""),
    GM_TEST(fn_2_1785A8, 0, ""), GM_TEST(fn_2_1785B0, 0, ""), GM_TEST(fn_2_178630, 0, ""), GM_TEST(fn_2_178640, 0, ""),
    GM_TEST(fn_2_178750, 0, ""), GM_TEST(fn_2_178820, 0, ""),
};
static void ro_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < RO_SCRATCH_LEN; a += 4)
        gm_set_u32(RO_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t a = 160; a < 200; a += 4)                     /* (the position / the floats near it) */
        gm_set_f32(RO_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    for (uint32_t a = 1260; a < 1288; a += 4)                   /* (the sand pillar's heights / timers) */
        gm_set_f32(RO_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    gm_set_u32(RO_SCRATCH + 4, gm_rand() % 4);                  /* (the parameter) */
}
static uint32_t ro_arg(char k) {
    if (k == 'P') return RO_S_PTR;
    return 0xDEADBEEFu;
}
static void ro_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmobjs")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { RO_SCRATCH, RO_SCRATCH_LEN };
    const gm_selftest_t t = { "wmobjs", ro_tests, (int)(sizeof ro_tests / sizeof *ro_tests), 300, r, 1, ro_randomize, ro_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
