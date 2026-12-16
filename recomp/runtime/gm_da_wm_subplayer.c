/* gm_da_wm_subplayer.c - daWmSubPlayer_c (the world map's other players, WM_SUBPLAYER), daWmStop_c
 * (WM_STOP) and the players' shared code after them - the walk along the route's nodes (NodeTrail_c
 * in ASSIGNMENTS.md) - in one unit (d_basesNP, linked 0x808E8770-0x808EF8DC): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-map-sub.md). Functions that were in
 * gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * daWmSubPlayer_c (792 bytes; vtable 0x80985BA8): a dWmDemoActor_c like daWmPlayer_c
 * (gm_da_wm_player.c), with the same own virtuals (+ 0x88 .. + 0x9C here: the demo start / step of
 * gm_wm_path.c, the course-type test) and the same GetActorType (0x808EF680, in this unit).
 * daWmStop_c (352 bytes; vtable 0x809857E8): a dWmActor_c. No upstream source: named by the
 * profiles (dProf_getName), the vtables and by use.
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

#define OBJ_SIZE            792         /* daWmSubPlayer_c */
#define ST_SIZE             352         /* daWmStop_c */
/* the constants (r2), addresses and fields the bodies use */
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define D_80377C48          0x80377C48u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define D_8042CF6C          0x8042CF6Cu /* (by use) */
#define D_8042CF84          0x8042CF84u /* (by use) */
#define D_809A0B0C          0x809A0B0Cu /* (by use) */
#define D_809A0B10          0x809A0B10u /* (by use) */
#define D_809A0B2C          0x809A0B2Cu /* (by use) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance */
#define F_0_75              0x8093CDFCu /* 0.75f */
#define F_0_D28             0x8093CD28u /* 0f */
#define F_10                0x8093CC90u /* 10f */
#define F_100               0x8093CD54u /* 100f */
#define F_100_BC            0x8042D0BCu /* 100f */
#define F_180               0x8093CE80u /* 180f */
#define F_1_19209eM07       0x8093CE38u /* 1.19209e-07f */
#define F_1_D2C             0x8093CD2Cu /* 1f */
#define F_2                 0x8093CE8Cu /* 2f */
#define F_60                0x8093CE1Cu /* 60f */
#define F_7                 0x8042D0B0u /* 7f */
#define F_M20               0x8042D0B8u /* -20f */
#define F_M7                0x8042D0B4u /* -7f */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance */
#define VIDEO_P             0x8042A480u /* mVideo::m_video */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define WM_WORLD_NO         0x8042A24Du /* u8 dScWMap_c::m_WorldNo */

/* the fields: dBaseActor_c / dWmDemoActor_c's (named as gm_wm_demo_actor.c names them) and the
   class's own, by use (wm-names) */
#define AC_VTABLE           96          /* (dBase_c's vtable pointer) */
#define AC_POS              172         /* mVec3_c mPos */
#define AC_LAST_POS         184         /* mVec3_c mLastPos */
#define AC_SCALE            220         /* mVec3_c mScale */
#define AC_SPEED_Y          236         /* mSpeed.y */
#define AC_ANG_X            256         /* s16 mAngle.x (.y + 2, .z + 4) */
#define AC_ANG_Y            258         /* s16 mAngle.y */
#define AC_ANG3D_Y          264         /* s16 mAngle3D.y */
#define AC_SPEED_F          268         /* mSpeedF */
#define AC_ACCEL_Y          276         /* mAccelY */
#define AC_MAX_FALL         280         /* mMaxFallSpeed */
#define DA_CUT_END          313         /* bool dWmDemoActor_c::mIsCutEnd */
#define NT_COUNT            12          /* the ring buffer: its count */
#define PL_ON               292         /* u8: the player is on (by use) */
#define PL_PREV             392         /* the player in front (by use) */
#define PL_WALKING          396         /* u8: walking (by use) */
#define SP_MDL_MNG          460         /* dPyMdlMng_c * (by use) */
#define SP_PROC             464         /* the proc: an index into the table at 0x8093CC98 + 192 (by use) */
#define SP_POINT            500         /* the current point (by use) */
#define SP_NEXT_POINT       504         /* the next point (by use) */
#define SP_LAST_POINT       508         /* the last point (by use) */
#define SP_WALK_KIND        512         /* the walk kind (by use) */
#define SP_TRAIL            532         /* the trail: the lead's points, a ring buffer (nt_push / nt_pop) */

/* 0x808E8770: the profile's build (WM_STOP): new daWmStop_c (352 bytes) */
static void st_build(GM_CTX) {
    I2_FN(0x808E8770u);
    R(3) = 352;
    BL(0x808E8784u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E8790u, hle_fn_2_17AFF0);
    }
}

/* 0x808E87A0: daWmStop_c::daWmStop_c (by use): dWmActor_c(), the vtable, the heap allocator, the model */
static void st_ctor(GM_CTX) {
    I2_FN(0x808E87A0u);
    NV_R(31, R(3));
    BL(0x808E87B8u, hle_fn_800F2710);
    R(4) = 0x80980000u;
    R(3) = R(31) + 312;
    R(4) = R(4) + 22504;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x808E87CCu, hle___ct__16dHeapAllocator_cFv);
    R(3) = R(31) + 340;
    BL(0x808E87D4u, hle_fn_8016A2F0);
    R(3) = R(31);
}

/* 0x808E87F0: daWmStop_c's destructor (this, flags) */
static void st_dtor(GM_CTX) {
    I2_FN(0x808E87F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 340;
        BL(0x808E8820u, hle_fn_8016A340);
        R(3) = R(30) + 312;
        R(4) = -1;
        BL(0x808E882Cu, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x808E8840u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808E8850u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808E8870: daWmStop_c::create (vtable) */
static void st_create(GM_CTX) {
    I2_FN(0x808E8870u);
    NV_R(31, R(3));
    BL(0x808E8888u, hle_fn_2_17B190);
    R(3) = R(31);
    BL(0x808E8890u, hle_fn_2_17B240);
    R(4) = 0x80940000u;
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = 1;
    LFS(1, R(31) + 180);
    LFS(0, F_10);
    STFS(R(31) + 296, 3);
    STFS(R(31) + 300, 2);
    STFS(R(31) + 304, 1);
    STFS(R(31) + 308, 0);
}

/* 0x808E88D0: daWmStop_c::execute (vtable) */
static void st_execute(GM_CTX) {
    I2_FN(0x808E88D0u);
    BL(0x808E88E0u, hle_fn_2_17B240);
    R(3) = 1;
}

/* 0x808E8900: daWmStop_c::draw (vtable) */
static void st_draw(GM_CTX) {
    I2_FN(0x808E8900u);
    { uint32_t ea_ = R(3) + 340; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E891Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808E8930: daWmStop_c::doDelete (vtable) */
static void st_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x808E8940: the model (g3d/model.brres) on a frame heap (by use) */
static void st_createModel(GM_CTX) {
    I2_FN(0x808E8940u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 312;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x808E8974u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = 0x80430000u;
    R(5) = 0x80980000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80980000u);
    R(5) = R(5) + 22480;
    R(4) = R(31) + 22496;
    R(3) = R(3) + 4;
    BL(0x808E8994u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 22496;
    BL(0x808E89A4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 340;
    R(4) = sp + 8;
    R(5) = R(30) + 312;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808E89C4u, hle_fn_8016A3A0);
    R(3) = R(30) + 340;
    BL(0x808E89CCu, hle_fn_800F2A20);
    R(3) = R(30) + 312;
    BL(0x808E89D4u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x808E89F0: (this, model): the model's matrix from the position and angle, its scale, calcWorld (by use) */
static void st_calcModel(GM_CTX) {
    I2_FN(0x808E89F0u);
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
    BL(0x808E8A3Cu, PSMTXTrans_801C0BD0);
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
    BL(0x808E8A68u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 340;
    R(4) = R(31) + 124;
    BL(0x808E8A74u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 340;
    R(4) = R(31) + 220;
    BL(0x808E8A80u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 340;
    R(4) = 0;
    BL(0x808E8A8Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x808E8AA0: daWmStop_c::GetActorType (vtable) */
static void st_GetActorType(GM_CTX) {
    R(3) = 5;
}

/* 0x808E8AB0: the profile's build (WM_SUBPLAYER): new daWmSubPlayer_c (792 bytes) */
static void sp_build(GM_CTX) {
    I2_FN(0x808E8AB0u);
    R(3) = 792;
    BL(0x808E8AC4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x808E8AD0u, hle_fn_2_17D840);
    }
}

/* 0x808E8AE0: daWmSubPlayer_c::processCutsceneCommand (vtable) */
static void sp_processCutsceneCommand(GM_CTX) {
    I2_FN(0x808E8AE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 352;
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, 0x80940000u);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(31, R(31) - 13160);
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 352;
        return;
    }
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(30, gm_u32(CS_SEQ_MNG_P));
    R(5) = gm_u32(R(30) + 428);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 10;
        if (CMPU(R(0), 0x98u) <= 0) {
            R(4) = 0x80980000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(4) + 22664;
            R(4) = gm_u32(R(4) + R(0));
            ctx->ctr = R(4);
            switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
            case 0x808E8B44u: {
                R(5) = gm_u32(R(3) + 460);
                R(4) = 0x80430000u;
                NV_R(27, gm_u32(SE_P));
                NV_R(25, gm_u32(R(5) + 4));
                R(3) = gm_u32(R(3) + 500);
                BL(0x808E8B5Cu, hle_fn_80100B40);
                R(5) = gm_u8(R(25) + 337);
                R(4) = R(3);
                R(6) = gm_u8(R(25) + 338);
                R(3) = R(27);
                BL(0x808E8B70u, hle_fn_80104FD0);
                R(0) = 18;
                gm_set_u32(R(28) + 728, R(0));
                break;
            }
            case 0x808E8B7Cu: {
                LFS(0, R(5) + 172);
                R(0) = 18;
                STFS(R(3) + 172, 0);
                LFS(0, R(5) + 176);
                STFS(R(3) + 176, 0);
                LFS(0, R(5) + 180);
                STFS(R(3) + 180, 0);
                gm_set_u32(R(3) + 728, R(0));
                break;
            }
            case 0x808E8BA0u: {
                R(5) = gm_u32(R(3) + 460);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 6;
                R(6) = gm_u32(R(5) + 4);
                LFS(1, R(31) + 144);
                R(5) = gm_u8(R(6) + 337);
                R(6) = gm_u8(R(6) + 338);
                BL(0x808E8BC4u, hle_fn_80105060);
                break;
            }
            case 0x808E8BC8u: {
                BL(0x808E8BCCu, hle_fn_2_17C320);
                break;
            }
            case 0x808E8BD0u: {
                R(3) = R(30);
                BL(0x808E8BD8u, hle_fn_80101630);
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(4) = R(3);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 132);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E8BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    BL(0x808E8C00u, hle_fn_80101630);
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(4) = R(3);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 120);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E8C18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    break;
                }
                R(3) = R(30);
                BL(0x808E8C24u, hle_fn_80101630);
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(4) = R(3);
                R(3) = R(28);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 112);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E8C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                break;
            }
            case 0x808E8C44u: {
                LFS(1, R(31) + 144);
                R(4) = sp + 212;
                LFS(0, R(31) + 148);
                STFS(sp + 212, 1);
                STFS(sp + 216, 1);
                STFS(sp + 220, 0);
                BL(0x808E8C60u, hle_fn_800F6410);
                LFS(1, R(31) + 144);
                R(3) = R(28);
                R(4) = 11;
                R(5) = -1;
                BL(0x808E8C74u, hle_fn_2_17E2F0);
                R(4) = gm_u32(R(28) + SP_MDL_MNG);
                R(3) = 0x80430000u;
                NV_R(27, gm_u32(SE_P));
                NV_R(25, gm_u32(R(4) + 4));
                R(3) = gm_u32(R(28) + SP_POINT);
                BL(0x808E8C8Cu, hle_fn_80100B40);
                R(5) = gm_u8(R(25) + 337);
                R(4) = R(3);
                R(6) = gm_u8(R(25) + 338);
                R(3) = R(27);
                BL(0x808E8CA0u, hle_fn_80104FD0);
                break;
            }
            case 0x808E8CA4u: {
                R(3) = 644;
                R(4) = 0;
                BL(0x808E8CB0u, hle_search__7fBase_cF6ActorsP7fBase_c);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, R(3) + 180);
                    R(6) = 0x80370000u;
                    LFS(1, R(31) + 152);
                    R(4) = sp + 308;
                    LFS(3, R(3) + 176);
                    R(6) = R(6) + 32224;
                    LFS(2, R(3) + 172);
                    FS(0, F(0) - F(1));
                    FS(1, F(3) - F(1));
                    STFS(sp + 308, 2);
                    R(3) = R(28);
                    STFS(sp + 312, 1);
                    STFS(sp + 316, 0);
                    R(5) = gm_u32(R(28) + 660);
                    R(5) = R(5) + 204;
                    BL(0x808E8CF8u, hle_fn_2_17CDB0);
                    LFS(1, sp + 316);
                    R(3) = R(28);
                    LFS(0, R(28) + AC_POS + 8);
                    R(4) = sp + 200;
                    LFS(3, sp + 312);
                    FS(4, F(1) - F(0));
                    LFS(2, R(28) + AC_POS + 4);
                    LFS(0, R(28) + AC_POS);
                    LFS(1, sp + 308);
                    FS(2, F(3) - F(2));
                    STFS(sp + 208, 4);
                    FS(0, F(1) - F(0));
                    STFS(sp + 204, 2);
                    STFS(sp + 200, 0);
                    BL(0x808E8D34u, hle_fn_800F6410);
                } else {
                    LFS(1, R(31) + 144);
                    R(3) = R(28);
                    LFS(0, R(31) + 148);
                    R(4) = sp + 188;
                    STFS(sp + 188, 1);
                    STFS(sp + 192, 1);
                    STFS(sp + 196, 0);
                    BL(0x808E8D58u, hle_fn_800F6410);
                    LFS(1, R(31) + 144);
                    R(3) = R(28);
                    R(4) = 11;
                    R(5) = -1;
                    BL(0x808E8D6Cu, hle_fn_2_17E2F0);
                }
                R(4) = gm_u32(R(28) + SP_MDL_MNG);
                R(3) = 0x80430000u;
                NV_R(27, gm_u32(SE_P));
                NV_R(25, gm_u32(R(4) + 4));
                R(3) = gm_u32(R(28) + SP_POINT);
                BL(0x808E8D84u, hle_fn_80100B40);
                R(5) = gm_u8(R(25) + 337);
                R(4) = R(3);
                R(6) = gm_u8(R(25) + 338);
                R(3) = R(27);
                BL(0x808E8D98u, hle_fn_80104FD0);
                break;
            }
            case 0x808E8D9Cu: {
                BL(0x808E8DA0u, hle_fn_2_181A20);
                if (CMPS(R(3), 0) == 0) break;
                R(3) = R(28);
                BL(0x808E8DB0u, hle_fn_2_17CEC0);
                break;
            }
            case 0x808E8DB4u: {
                R(3) = 644;
                R(4) = 0;
                BL(0x808E8DC0u, hle_search__7fBase_cF6ActorsP7fBase_c);
                if (CMPS(R(3), 0) != 0) {
                    R(5) = gm_u32(R(28) + SP_MDL_MNG);
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(R(3) - 23940);
                    R(4) = 3;
                    R(6) = gm_u32(R(5) + 4);
                    R(5) = gm_u8(R(6) + 337);
                    R(6) = gm_u8(R(6) + 338);
                    BL(0x808E8DE8u, hle_fn_80104FD0);
                }
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(28) + SP_POINT);
                R(3) = gm_u32(R(3) - 24180);
                BL(0x808E8DF8u, hle_fn_2_174F60);
                R(0) = gm_u32(R(28) + 428);
                gm_set_u32(R(28) + 728, R(3));
                if (CMPS(R(0), 0) < 0) {
                    BL(0x808E8E0Cu, hle_fn_80100970);
                    R(4) = 0x80430000u;
                    NV_R(24, R(3));
                    R(0) = gm_u8(WM_WORLD_NO);
                    if (CMPU(R(0), 0x2u) == 0) {
                        NV_R(24, 5);
                    }
                    R(3) = gm_u32(R(28) + SP_MDL_MNG);
                    R(3) = gm_u32(R(3) + 4);
                    R(12) = gm_u32(R(3) + 0);
                    NV_R(27, gm_u8(R(3) + 337));
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E8E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = 0x80430000u;
                    NV_R(26, R(3));
                    NV_R(25, gm_u32(EF_MGR_P));
                    R(3) = R(27);
                    BL(0x808E8E54u, hle_fn_80100A50);
                    R(6) = R(3);
                    R(3) = R(25);
                    R(4) = R(24);
                    R(5) = R(26);
                    R(8) = R(28) + 748;
                    R(7) = 0;
                    BL(0x808E8E70u, hle_fn_80103410);
                    gm_set_u32(R(28) + 428, R(3));
                }
                R(3) = R(28);
                BL(0x808E8E7Cu, hle_fn_2_17C320);
                break;
            }
            case 0x808E8E80u: {
                BL(0x808E8E84u, hle_fn_2_17D560);
                break;
            }
            case 0x808E8E88u: {
                R(4) = 0x80430000u;
                R(0) = gm_u8(WM_WORLD_NO);
                if (CMPU(R(0), 0x3u) == 0) {
                    R(4) = gm_u32(R(3) + 660);
                    R(0) = (int16_t)ld16(base, (R(4) + 534));
                    gm_set_u32(R(3) + 704, R(0));
                    break;
                }
                R(0) = 1;
                gm_set_u32(R(3) + 704, R(0));
                break;
            }
            case 0x808E8EB4u: {
                LFS(0, R(3) + 180);
                LFS(1, R(3) + 176);
                LFS(2, R(3) + 172);
                STFS(sp + 296, 2);
                STFS(sp + 300, 1);
                STFS(sp + 304, 0);
                BL(0x808E8ED0u, hle_fn_800FC7F0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(28) + 660);
                    NV_R(27, 0x80430000u);
                    LFS(1, sp + 300);
                    R(4) = R(28);
                    LFS(0, R(3) + 524);
                    R(3) = sp + 176;
                    R(6) = gm_u32(WM_PLAYER_P);
                    R(5) = sp + 296;
                    FS(0, F(1) + F(0));
                    STFS(sp + 300, 0);
                    R(6) = (int16_t)ld16(base, (R(6) + 258));
                    BL(0x808E8F08u, hle_fn_2_180AB0);
                    LFS(2, sp + 176);
                    R(7) = 0x80370000u;
                    LFS(1, sp + 180);
                    R(3) = R(28);
                    LFS(0, sp + 184);
                    R(5) = sp + 296;
                    STFS(sp + 296, 2);
                    R(7) = R(7) + 32224;
                    R(4) = 1;
                    STFS(sp + 300, 1);
                    STFS(sp + 304, 0);
                    R(6) = gm_u32(R(28) + 660);
                    R(6) = R(6) + 484;
                    BL(0x808E8F40u, hle_fn_2_17CC60);
                    R(3) = gm_u32(R(27) - 24160);
                    R(0) = (int16_t)ld16(base, (R(3) + 256));
                    st16(base, (R(28) + 484), R(0));
                    R(0) = (int16_t)ld16(base, (R(3) + 258));
                    st16(base, (R(28) + 486), R(0));
                    R(0) = (int16_t)ld16(base, (R(3) + 260));
                    st16(base, (R(28) + 488), R(0));
                    break;
                }
                R(3) = 0x80430000u;
                LFS(0, sp + 304);
                R(6) = gm_u32(WM_PLAYER_P);
                R(3) = R(28);
                LFS(2, sp + 300);
                R(5) = sp + 296;
                LFS(4, R(6) + 180);
                R(7) = sp + 164;
                LFS(3, R(6) + 176);
                R(4) = 1;
                FS(4, F(4) - F(0));
                LFS(1, R(6) + 172);
                LFS(0, sp + 296);
                FS(2, F(3) - F(2));
                STFS(sp + 172, 4);
                FS(0, F(1) - F(0));
                STFS(sp + 168, 2);
                STFS(sp + 164, 0);
                R(6) = gm_u32(R(28) + 660);
                R(6) = R(6) + 444;
                BL(0x808E8FB4u, hle_fn_2_17CC60);
                break;
            }
            case 0x808E8FB8u: {
                R(3) = R(30);
                BL(0x808E8FC0u, hle_fn_80101630);
                R(4) = R(3);
                R(3) = R(28);
                BL(0x808E8FCCu, hle_fn_2_17D460);
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E8FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                break;
            }
            case 0x808E8FE4u: {
                R(4) = gm_u32(R(3) + 660);
                R(0) = (int16_t)ld16(base, (R(4) + 532));
                gm_set_u32(R(3) + 704, R(0));
                break;
            }
            case 0x808E8FF4u: {
                BL(0x808E8FF8u, hle_fn_800FC9F0);
                if (CMPS(R(3), 0) == 0) break;
                R(0) = 1;
                gm_set_u8(R(28) + 760, (uint8_t)R(0));
                R(3) = gm_u32(R(28) + SP_MDL_MNG);
                R(4) = 0;
                LFS(1, R(31) + 148);
                R(3) = gm_u32(R(3) + 4);
                LFS(2, R(31) + 156);
                R(12) = gm_u32(R(3) + 0);
                LFS(3, R(31) + 144);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E9030u; ppc_call_indirect(ctx, base, ctx->ctr); }
                break;
            }
            case 0x808E9034u: {
                for (;;) {
                    R(0) = gm_u32(R(28) + SP_TRAIL + NT_COUNT);
                    if (CMPS(R(0), 0) == 0) break;
                    GM_LOOP();
                    R(3) = R(28) + 532;
                    BL(0x808E9040u, hle_fn_2_181F30);
                }
                LFS(0, R(28) + AC_POS + 8);
                R(3) = sp + 152;
                LFS(1, R(28) + AC_POS + 4);
                LFS(2, R(28) + AC_POS);
                STFS(sp + 284, 2);
                STFS(sp + 288, 1);
                STFS(sp + 292, 0);
                R(4) = gm_u32(R(28) + SP_WALK_KIND);
                BL(0x808E9070u, hle_fn_800FC2D0);
                R(8) = gm_u32(R(28) + 660);
                R(3) = R(28);
                R(4) = sp + 284;
                R(7) = sp + 152;
                LFS(2, R(8) + 588);
                LFS(1, R(8) + 24);
                LFS(0, R(8) + 592);
                FS(2, F(2) * F(1));
                R(5) = (int16_t)ld16(base, (R(8) + 576));
                FS(3, F(0) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 584));
                LFS(1, R(8) + 580);
                BL(0x808E90A4u, hle_fn_800F69F0);
                break;
            }
            case 0x808E90A8u: {
                for (;;) {
                    R(0) = gm_u32(R(28) + SP_TRAIL + NT_COUNT);
                    if (CMPS(R(0), 0) == 0) break;
                    GM_LOOP();
                    R(3) = R(28) + 532;
                    BL(0x808E90B4u, hle_fn_2_181F30);
                }
                LFS(1, R(28) + AC_POS + 4);
                NV_R(27, 0x80430000u);
                LFS(0, R(31) + 160);
                R(4) = 0x80430000u;
                R(3) = sp + 140;
                FS(0, F(1) + F(0));
                STFS(R(28) + AC_POS + 4, 0);
                R(5) = gm_u32(WM_PLAYER_P);
                R(4) = gm_u32(R(4) - 24180);
                R(5) = gm_u32(R(5) + 556);
                BL(0x808E90ECu, hle_fn_80100200);
                LFS(0, sp + 148);
                R(4) = R(28);
                LFS(1, sp + 144);
                R(3) = sp + 272;
                LFS(2, sp + 140);
                R(5) = sp + 128;
                STFS(sp + 128, 2);
                R(6) = gm_u32(R(27) - 24160);
                STFS(sp + 132, 1);
                STFS(sp + 136, 0);
                R(6) = (int16_t)ld16(base, (R(6) + 258));
                BL(0x808E911Cu, hle_fn_2_180AB0);
                R(4) = gm_u32(R(27) - 24160);
                R(3) = sp + 116;
                LFS(0, R(4) + 172);
                STFS(R(28) + AC_POS, 0);
                LFS(0, R(4) + 176);
                STFS(R(28) + AC_POS + 4, 0);
                LFS(0, R(4) + 180);
                STFS(R(28) + AC_POS + 8, 0);
                R(4) = gm_u32(R(27) - 24160);
                R(0) = (int16_t)ld16(base, (R(4) + 258));
                st16(base, (R(28) + 486), R(0));
                R(4) = gm_u32(R(27) - 24160);
                R(4) = gm_u32(R(4) + 576);
                gm_set_u32(R(28) + SP_WALK_KIND, R(4));
                BL(0x808E9158u, hle_fn_800FC2D0);
                R(8) = gm_u32(R(28) + 660);
                R(3) = R(28);
                R(4) = sp + 272;
                R(7) = sp + 116;
                LFS(2, R(8) + 608);
                LFS(1, R(8) + 24);
                LFS(0, R(8) + 612);
                FS(2, F(2) * F(1));
                R(5) = (int16_t)ld16(base, (R(8) + 596));
                FS(3, F(0) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 604));
                LFS(1, R(8) + 600);
                BL(0x808E918Cu, hle_fn_800F69F0);
                break;
            }
            case 0x808E9190u: {
                R(3) = 644;
                R(4) = 0;
                BL(0x808E919Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                LFS(3, R(3) + 180);
                LFS(2, R(3) + 176);
                LFS(1, R(3) + 172);
                LFS(0, R(31) + 164);
                STFS(sp + 104, 1);
                STFS(sp + 108, 2);
                STFS(sp + 112, 3);
                STFS(R(28) + AC_POS, 1);
                STFS(R(28) + AC_POS + 4, 2);
                STFS(R(28) + AC_POS + 8, 3);
                STFS(R(28) + AC_SCALE, 0);
                STFS(R(28) + AC_SCALE + 4, 0);
                STFS(R(28) + AC_SCALE + 8, 0);
                break;
            }
            case 0x808E91D4u: {
                R(3) = R(30);
                NV_R(24, 6);
                BL(0x808E91E0u, hle_fn_80101630);
                if (CMPS(R(3), 1) == 0) {
                    NV_R(24, 3);
                }
                gm_set_u32(R(28) + SP_WALK_KIND, R(24));
                break;
            }
            case 0x808E91F4u: {
                BL(0x808E91F8u, hle_fn_800FDF40);
                if (CMPS(R(3), 0) == 0) break;
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(4) = 4;
                R(12) = gm_u32(R(12) + 120);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E9218u; ppc_call_indirect(ctx, base, ctx->ctr); }
                break;
            }
            case 0x808E921Cu: {
                NV_R(27, 0x80430000u);
                R(3) = gm_u32(WM_PLAYER_P);
                BL(0x808E9228u, hle_fn_2_19B140);
                if (CMPS(R(3), 0) == 0) break;
                R(5) = gm_u32(R(27) - 24160);
                R(3) = 0x80430000u;
                R(4) = gm_u32(WM_MAP_P);
                R(3) = sp + 92;
                R(5) = gm_u32(R(5) + 556);
                BL(0x808E9248u, hle_fn_80100200);
                LFS(0, sp + 100);
                R(4) = R(28);
                LFS(1, sp + 96);
                R(3) = sp + 248;
                LFS(2, sp + 92);
                R(5) = sp + 260;
                STFS(sp + 260, 2);
                R(6) = gm_u32(R(27) - 24160);
                STFS(sp + 264, 1);
                STFS(sp + 268, 0);
                R(6) = (int16_t)ld16(base, (R(6) + 258));
                BL(0x808E9278u, hle_fn_2_180AB0);
                R(8) = gm_u32(R(27) - 24160);
                R(7) = 0x80370000u;
                R(4) = gm_u32(R(28) + 660);
                R(3) = R(28);
                R(0) = (int16_t)ld16(base, (R(8) + 256));
                R(5) = sp + 248;
                st16(base, (R(28) + 484), R(0));
                R(6) = R(4) + 484;
                R(7) = R(7) + 32224;
                R(4) = 1;
                R(0) = (int16_t)ld16(base, (R(8) + 258));
                st16(base, (R(28) + 486), R(0));
                R(0) = (int16_t)ld16(base, (R(8) + 260));
                st16(base, (R(28) + 488), R(0));
                BL(0x808E92B4u, hle_fn_2_17CC60);
                break;
            }
            case 0x808E92B8u: {
                R(0) = 5;
                gm_set_u32(R(3) + 704, R(0));
                break;
            }
            case 0x808E92C4u: {
                BL(0x808E92C8u, hle_fn_2_17D540);
                break;
            }
            case 0x808E92CCu: {
                BL(0x808E92D0u, hle_fn_800FDF40);
                if (CMPS(R(3), 0) == 0) break;
                LFS(1, R(31) + 144);
                R(3) = R(28);
                R(4) = 4;
                R(5) = -1;
                BL(0x808E92ECu, hle_fn_2_17E2F0);
                NV_R(27, 0x80430000u);
                R(4) = 0x80430000u;
                R(5) = gm_u32(WM_PLAYER_P);
                R(3) = sp + 80;
                R(4) = gm_u32(R(4) - 24180);
                R(5) = gm_u32(R(5) + 556);
                BL(0x808E9308u, hle_fn_80100200);
                LFS(0, sp + 88);
                R(4) = R(28);
                LFS(1, sp + 84);
                R(3) = sp + 236;
                LFS(2, sp + 80);
                R(5) = sp + 68;
                STFS(sp + 68, 2);
                R(6) = gm_u32(R(27) - 24160);
                STFS(sp + 72, 1);
                STFS(sp + 76, 0);
                R(6) = (int16_t)ld16(base, (R(6) + 258));
                BL(0x808E9338u, hle_fn_2_180AB0);
                R(4) = gm_u32(R(27) - 24160);
                R(3) = sp + 56;
                LFS(0, R(4) + 172);
                STFS(R(28) + AC_POS, 0);
                LFS(0, R(4) + 176);
                STFS(R(28) + AC_POS + 4, 0);
                LFS(0, R(4) + 180);
                STFS(R(28) + AC_POS + 8, 0);
                R(4) = gm_u32(R(27) - 24160);
                R(4) = gm_u32(R(4) + 576);
                gm_set_u32(R(28) + SP_WALK_KIND, R(4));
                BL(0x808E9368u, hle_fn_800FC2D0);
                R(8) = gm_u32(R(28) + 660);
                R(3) = R(28);
                R(4) = sp + 236;
                R(7) = sp + 56;
                LFS(2, R(8) + 356);
                LFS(1, R(8) + 24);
                LFS(0, R(8) + 360);
                FS(2, F(2) * F(1));
                R(5) = (int16_t)ld16(base, (R(8) + 344));
                FS(3, F(0) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 352));
                LFS(1, R(8) + 348);
                BL(0x808E939Cu, hle_fn_800F69F0);
                break;
            }
            case 0x808E93A0u: {
                LFS(1, R(31) + 144);
                R(4) = 13;
                R(5) = -1;
                BL(0x808E93B0u, hle_fn_2_17E2F0);
            }
            case 0x808E93B0u: {
                break;
            }
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
            }
        }
    }
    R(12) = gm_u32(R(28) + AC_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x808E93C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(11) = sp + 352;
        return;
    }
    if (CMPS(R(29), 86) == 0) {
        R(3) = R(28);
        BL(0x808E9698u, hle_fn_2_17D550);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 352;
            return;
        }
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E96B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 352;
        return;
    }
    int skip_37 = 0;
    if (!CR_BIT(ctx, 0)) {
        skip_37 = 1;
    }
    int skip_38 = 0;
    int skip_39 = 0;
    int skip_40 = 0;
    if (!skip_37) {
        if (CMPS(R(29), 64) == 0) {
            R(3) = R(28);
            BL(0x808E959Cu, hle_fn_2_181A20);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                BL(0x808E95ACu, hle_fn_2_17D050);
                R(11) = sp + 352;
                return;
            }
            R(12) = gm_u32(R(28) + AC_VTABLE);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x808E95C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 352;
            return;
        }
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(29), 48) == 0) {
                R(3) = R(28);
                BL(0x808E95D0u, hle_fn_2_17C550);
                R(11) = sp + 352;
                return;
            }
            if (CR_BIT(ctx, 0)) {
                if (CMPS(R(29), 11) == 0) {
                    R(3) = R(30);
                    BL(0x808E94C4u, hle_fn_80101630);
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(4) = R(3);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 132);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E94DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(3) = R(28);
                        R(12) = gm_u32(R(12) + 124);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E94F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(3) = R(28);
                        R(12) = gm_u32(R(12) + 116);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E9510u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    if (CMPS(R(3), 0) == 0) {
                        R(11) = sp + 352;
                        return;
                    }
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E952Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 352;
                    return;
                }
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                    R(11) = sp + 352;
                    return;
                }
                if (CMPS(R(29), 10) >= 0) {
                    R(3) = R(28);
                    BL(0x808E94B8u, hle_fn_2_17C550);
                    R(11) = sp + 352;
                    return;
                }
                R(0) = 1;
                gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                R(11) = sp + 352;
                return;
            }
            if (CMPS(R(29), 61) == 0) {
                R(3) = 644;
                R(4) = 0;
                BL(0x808E953Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(28);
                    BL(0x808E954Cu, hle_fn_2_17CE40);
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 100);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E9560u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(11) = sp + 352;
                        return;
                    }
                    LFS(0, R(31) + 168);
                    STFS(sp + 44, 0);
                    STFS(sp + 48, 0);
                    STFS(sp + 52, 0);
                    STFS(R(28) + AC_SCALE, 0);
                    STFS(R(28) + AC_SCALE + 4, 0);
                    STFS(R(28) + AC_SCALE + 8, 0);
                    R(11) = sp + 352;
                    return;
                }
                R(0) = 1;
                gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                R(11) = sp + 352;
                return;
            }
            R(0) = 1;
            gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
            R(11) = sp + 352;
            return;
        }
        if (CMPS(R(29), 74) == 0) {
            R(0) = 1;
            gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
            R(11) = sp + 352;
            return;
        }
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(29), 70) == 0) {
                skip_40 = 1;
            }
            if (!skip_40) {
                if (CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                    R(11) = sp + 352;
                    return;
                }
                if (CMPS(R(29), 73) >= 0) {
                    R(3) = R(28);
                    BL(0x808E9658u, hle_fn_2_17D690);
                    if (CMPS(R(3), 0) == 0) {
                        R(11) = sp + 352;
                        return;
                    }
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E9674u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 352;
                    return;
                }
                R(0) = 1;
                gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                R(11) = sp + 352;
                return;
            }
        }
        if (!skip_40) {
            if (CMPS(R(29), 77) == 0) {
                skip_38 = 1;
            }
            if (!skip_38) {
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 1;
                    gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                    R(11) = sp + 352;
                    return;
                }
                if (CMPS(R(29), 76) >= 0) {
                    skip_39 = 1;
                }
                if (!skip_39) {
                    skip_38 = 1;
                }
            }
        }
    }
    if (!skip_40) {
        if (!skip_39) {
            if (!skip_38) {
                if (CMPS(R(29), 123) == 0) {
                    R(3) = R(28);
                    BL(0x808E97DCu, hle_fn_800F6AB0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x80430000u;
                        LFS(1, R(28) + AC_POS + 4);
                        R(4) = gm_u32(WM_PLAYER_P);
                        R(3) = R(28);
                        LFS(0, R(31) + 160);
                        R(0) = gm_u32(R(4) + 556);
                        FS(0, F(1) - F(0));
                        gm_set_u32(R(28) + SP_POINT, R(0));
                        STFS(R(28) + AC_POS + 4, 0);
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E9818u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    LFS(1, R(28) + AC_POS + 4);
                    LFS(0, R(28) + AC_LAST_POS + 4);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(11) = sp + 352;
                        return;
                    }
                    R(0) = 0;
                    gm_set_u8(R(28) + 424, (uint8_t)R(0));
                    R(11) = sp + 352;
                    return;
                }
                if (!CR_BIT(ctx, 0)) {
                    if (CMPS(R(29), 142) == 0) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 24160);
                        BL(0x808E9980u, hle_fn_2_19B140);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(28);
                            BL(0x808E9990u, hle_fn_2_17CD00);
                            R(11) = sp + 352;
                            return;
                        }
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(3) = R(28);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E99A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(11) = sp + 352;
                        return;
                    }
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(29), 135) == 0) {
                            R(3) = R(28);
                            BL(0x808E99B4u, hle_fn_800FDF40);
                            if (CMPS(R(3), 0) != 0) {
                                R(12) = gm_u32(R(28) + AC_VTABLE);
                                R(3) = R(28);
                                R(12) = gm_u32(R(12) + 124);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808E99D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                if (CMPS(R(3), 0) == 0) {
                                    R(11) = sp + 352;
                                    return;
                                }
                                R(4) = 0x80430000u;
                                R(3) = R(28);
                                R(4) = gm_u32(R(4) - 24160);
                                R(0) = (int16_t)ld16(base, (R(4) + 258));
                                st16(base, (R(28) + 486), R(0));
                                R(12) = gm_u32(R(28) + AC_VTABLE);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808E99FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(11) = sp + 352;
                                return;
                            }
                            R(12) = gm_u32(R(28) + AC_VTABLE);
                            R(3) = R(28);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808E9A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(11) = sp + 352;
                            return;
                        }
                        R(0) = 1;
                        gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                        R(11) = sp + 352;
                        return;
                    }
                    if (CMPS(R(29), 158) == 0) {
                        R(3) = R(28);
                        BL(0x808E9A20u, hle_fn_800FDF40);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(28);
                            BL(0x808E9A30u, hle_fn_800F6AB0);
                            if (CMPS(R(3), 0) == 0) {
                                R(11) = sp + 352;
                                return;
                            }
                            R(3) = R(28);
                            BL(0x808E9A40u, hle_fn_2_17E450);
                            R(5) = gm_u32(R(28) + SP_MDL_MNG);
                            R(4) = R(28) + 172;
                            R(3) = gm_u32(R(28) + SP_POINT);
                            R(6) = gm_u32(R(5) + 4);
                            R(5) = gm_u8(R(6) + 337);
                            R(6) = gm_u8(R(6) + 338);
                            BL(0x808E9A5Cu, hle_fn_2_19ED50);
                            R(3) = 0x80430000u;
                            R(0) = 6;
                            R(4) = gm_u32(WM_PLAYER_P);
                            R(3) = R(28);
                            R(4) = (int16_t)ld16(base, (R(4) + 258));
                            st16(base, (R(28) + 486), R(4));
                            gm_set_u32(R(28) + SP_WALK_KIND, R(0));
                            BL(0x808E9A7Cu, hle_fn_2_17E560);
                            R(12) = gm_u32(R(28) + AC_VTABLE);
                            R(3) = R(28);
                            R(12) = gm_u32(R(12) + 104);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x808E9A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(11) = sp + 352;
                            return;
                        }
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(3) = R(28);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E9AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(11) = sp + 352;
                        return;
                    }
                    R(0) = 1;
                    gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                    R(11) = sp + 352;
                    return;
                }
                if (CMPS(R(29), 91) == 0) {
                    skip_39 = 1;
                }
                if (!skip_39) {
                    if (CR_BIT(ctx, 0)) {
                        if (CMPS(R(29), 89) == 0) {
                            R(3) = R(28);
                            BL(0x808E97D0u, hle_fn_2_17CD00);
                            R(11) = sp + 352;
                            return;
                        }
                        R(0) = 1;
                        gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                        R(11) = sp + 352;
                        return;
                    }
                    if (CMPS(R(29), 100) != 0) {
                        if (CR_BIT(ctx, 0)) {
                            R(0) = 1;
                            gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                            R(11) = sp + 352;
                            return;
                        }
                        if (CMPS(R(29), 122) >= 0) {
                            R(3) = R(28);
                            BL(0x808E983Cu, hle_fn_800F6AB0);
                            if (CMPS(R(3), 0) != 0) {
                                R(4) = gm_u32(R(28) + 660);
                                R(3) = R(28);
                                LFS(0, R(4) + 24);
                                STFS(sp + 20, 0);
                                STFS(sp + 24, 0);
                                STFS(sp + 28, 0);
                                STFS(R(28) + AC_SCALE, 0);
                                STFS(R(28) + AC_SCALE + 4, 0);
                                STFS(R(28) + AC_SCALE + 8, 0);
                                BL(0x808E986Cu, hle_fn_2_17E450);
                                R(0) = 6;
                                gm_set_u32(R(28) + SP_WALK_KIND, R(0));
                                R(3) = R(28);
                                BL(0x808E987Cu, hle_fn_2_17E560);
                                R(12) = gm_u32(R(28) + AC_VTABLE);
                                R(3) = R(28);
                                R(12) = gm_u32(R(12) + 104);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x808E9890u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            LFS(1, R(28) + AC_POS + 4);
                            LFS(0, R(28) + AC_LAST_POS + 4);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                R(11) = sp + 352;
                                return;
                            }
                            R(0) = 1;
                            gm_set_u8(R(28) + 424, (uint8_t)R(0));
                            R(11) = sp + 352;
                            return;
                        }
                        R(0) = 1;
                        gm_set_u8(R(28) + DA_CUT_END, (uint8_t)R(0));
                        R(11) = sp + 352;
                        return;
                    }
                    R(3) = gm_u32(R(28) + 704);
                    if (CMPS(R(3), 0) > 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(28) + 704, R(0));
                        R(11) = sp + 352;
                        return;
                    }
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(28) + AC_VTABLE);
                        R(3) = R(28);
                        R(4) = 3;
                        R(5) = 0;
                        R(12) = gm_u32(R(12) + 112);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x808E960Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(28) + 704);
                        R(0) = R(3) - 1;
                        gm_set_u32(R(28) + 704, R(0));
                        R(11) = sp + 352;
                        return;
                    }
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 116);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E9630u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) == 0) {
                        R(11) = sp + 352;
                        return;
                    }
                    R(12) = gm_u32(R(28) + AC_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808E964Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(11) = sp + 352;
                    return;
                }
            }
            if (!skip_39) {
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E968Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 352;
                return;
            }
        }
        R(3) = gm_u32(R(28) + 704);
        if (CMPS(R(3), 1) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(28) + 704, R(0));
            R(11) = sp + 352;
            return;
        }
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(28) + SP_MDL_MNG);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 1;
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808E96F4u, hle_fn_80104FD0);
            R(3) = R(28);
            BL(0x808E96FCu, hle_fn_800FDC80);
            LFS(1, R(31) + 144);
            R(3) = R(28);
            R(4) = 9;
            R(5) = -1;
            BL(0x808E9710u, hle_fn_2_17E2F0);
            R(3) = 0x80430000u;
            R(4) = R(28);
            NV_R(25, gm_u32(WM_PLAYER_P));
            R(3) = sp + 224;
            R(6) = (int16_t)ld16(base, (R(25) + 258));
            R(5) = R(25) + 508;
            BL(0x808E972Cu, hle_fn_2_180AB0);
            LFS(1, R(25) + 180);
            R(3) = R(28);
            LFS(0, R(28) + AC_POS + 8);
            R(4) = sp + 224;
            LFS(3, R(25) + 176);
            R(6) = sp + 32;
            FS(4, F(1) - F(0));
            LFS(2, R(28) + AC_POS + 4);
            LFS(1, R(25) + 172);
            LFS(0, R(28) + AC_POS);
            FS(2, F(3) - F(2));
            FS(0, F(1) - F(0));
            STFS(sp + 36, 2);
            STFS(sp + 32, 0);
            STFS(sp + 40, 4);
            R(5) = gm_u32(R(28) + 660);
            R(5) = R(5) + 424;
            BL(0x808E9774u, hle_fn_2_17CDB0);
            R(3) = R(28);
            BL(0x808E977Cu, hle_fn_2_17FC30);
            R(3) = gm_u32(R(28) + 704);
            R(0) = R(3) - 1;
            gm_set_u32(R(28) + 704, R(0));
            R(11) = sp + 352;
            return;
        }
        R(3) = R(28);
        BL(0x808E9794u, hle_fn_2_17CE40);
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808E97A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 352;
            return;
        }
        LFS(1, R(31) + 144);
        R(3) = R(28);
        R(4) = 13;
        R(5) = -1;
        BL(0x808E97C4u, hle_fn_2_17E2F0);
        R(11) = sp + 352;
        return;
    }
    R(3) = gm_u32(R(28) + 704);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_41 = 0;
    if (CR_BIT(ctx, 1)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(28) + 704, R(0));
        skip_41 = 1;
    }
    if (!skip_41) {
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(28) + SP_MDL_MNG);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 11;
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808E98E8u, hle_fn_80104FD0);
            LFS(1, R(31) + 144);
            R(3) = R(28);
            R(4) = 4;
            R(5) = -1;
            BL(0x808E98FCu, hle_fn_2_17E2F0);
            R(5) = gm_u32(R(28) + 660);
            R(6) = 0x80370000u;
            R(3) = R(28);
            R(4) = R(28) + 172;
            R(5) = R(5) + 404;
            R(6) = R(6) + 32224;
            BL(0x808E9918u, hle_fn_2_17CDB0);
            LFS(0, R(31) + 144);
            R(3) = R(28);
            LFS(1, R(31) + 148);
            R(4) = sp + 8;
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            BL(0x808E9938u, hle_fn_800F6410);
            R(0) = -2;
            gm_set_u32(R(28) + 704, R(0));
            skip_41 = 1;
        }
        if (!skip_41) {
            R(3) = R(28);
            BL(0x808E994Cu, hle_fn_2_17CE40);
        }
    }
    LFS(1, R(28) + AC_POS + 4);
    LFS(0, R(28) + AC_LAST_POS + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(11) = sp + 352;
        return;
    }
    LFS(1, R(31) + 144);
    R(3) = R(28);
    R(4) = 2;
    R(5) = -1;
    BL(0x808E9970u, hle_fn_2_17E2F0);
    R(11) = sp + 352;
}

/* 0x808E9AD0: probably a cut's walk to the cut's point (its second word): the direction to it, the walk animation (by use) */
static void sp_cutWalkToPoint(GM_CTX) {
    I2_FN(0x808E9AD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(WM_PLAYER_P));
    NV_R(28, gm_u32(CS_SEQ_MNG_P));
    NV_R(31, R(3));
    NV_R(27, gm_u32(WM_MAP_P));
    BL(0x808E9B04u, hle_fn_2_180920);
    R(0) = R(3) - 1;
    R(3) = R(31);
    NV_R(30, rotl32(R(0), 2) & 0xFFFFFFFCu);
    BL(0x808E9B14u, hle_fn_2_180920);
    R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    R(0) = R(0) - R(3);
    R(3) = R(31);
    R(0) = R(0) + R(30);
    gm_set_u32(R(31) + 528, R(0));
    BL(0x808E9B2Cu, hle_fn_2_17E450);
    LFS(2, R(31) + AC_POS);
    R(4) = 0x80940000u;
    LFS(0, R(31) + AC_POS + 4);
    R(3) = R(28);
    LFS(1, R(31) + AC_POS + 8);
    STFS(R(31) + 636, 0);
    R(5) = gm_u32(R(31) + 660);
    STFS(R(31) + 632, 2);
    LFS(0, F_0_D28);
    STFS(R(31) + 640, 1);
    LFS(1, R(5) + 8);
    STFS(R(31) + AC_SPEED_F, 1);
    STFS(R(31) + AC_ACCEL_Y, 0);
    STFS(R(31) + AC_MAX_FALL, 0);
    BL(0x808E9B68u, hle_fn_80101630);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    int skip_43 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(29) + 612);
        R(0) = 0;
        STFS(R(31) + 472, 0);
        LFS(0, R(29) + 616);
        STFS(R(31) + 476, 0);
        LFS(0, R(29) + 620);
        STFS(R(31) + 480, 0);
        gm_set_u32(R(31) + 628, R(0));
        skip_43 = 1;
    }
    if (!skip_43) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        int skip_42 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 3) != 0) skip_42 = 1;
        }
        if (!skip_42) {
            R(5) = gm_u32(R(31) + SP_POINT);
            R(4) = R(27);
            R(3) = sp + 44;
            BL(0x808E9BB8u, hle_fn_80100200);
            LFS(0, sp + 52);
            R(4) = R(31);
            LFS(1, sp + 48);
            R(3) = sp + 20;
            LFS(2, sp + 44);
            R(5) = sp + 32;
            STFS(sp + 32, 2);
            R(6) = 0;
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            BL(0x808E9BE4u, hle_fn_2_180AB0);
            LFS(0, sp + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
            STFS(R(31) + 472, 0);
            R(0) = 4;
            LFS(0, sp + 24);
            STFS(R(31) + 476, 0);
            LFS(0, sp + 28);
            STFS(R(31) + 480, 0);
            gm_set_u32(R(31) + 628, R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_43 = 1;
            }
            if (!skip_43) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x808E9C20u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_43 = 1;
            }
        }
        if (!skip_43) {
            if (CMPS(R(3), 2) == 0) {
                R(5) = gm_u32(R(29) + 556);
                R(4) = R(27);
                R(3) = sp + 8;
                BL(0x808E9C3Cu, hle_fn_80100200);
                LFS(0, sp + 8);
                R(0) = 6;
                STFS(R(31) + 472, 0);
                LFS(0, sp + 12);
                STFS(R(31) + 476, 0);
                LFS(0, sp + 16);
                STFS(R(31) + 480, 0);
                gm_set_u32(R(31) + 628, R(0));
                skip_43 = 1;
            }
            if (!skip_43) {
                if (CMPS(R(3), 5) == 0) {
                    R(0) = 10;
                    gm_set_u32(R(31) + 628, R(0));
                }
            }
        }
    }
    R(3) = R(31) + 172;
    R(4) = R(31) + 472;
    BL(0x808E9C7Cu, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
    LFS(1, R(31) + 472);
    R(0) = 2;
    LFS(0, R(31) + AC_POS);
    st16(base, (R(31) + AC_ANG3D_Y), R(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    st16(base, (R(31) + AC_ANG_Y), R(3));
    gm_set_u32(R(31) + SP_WALK_KIND, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 5;
        gm_set_u32(R(31) + SP_WALK_KIND, R(0));
        R(0) = 1;
        gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
        R(11) = sp + 80;
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(0) = 4;
        gm_set_u32(R(31) + SP_WALK_KIND, R(0));
        R(0) = 1;
        gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
        R(11) = sp + 80;
        return;
    }
    LFS(1, R(31) + 480);
    LFS(0, R(31) + AC_POS + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        gm_set_u32(R(31) + SP_WALK_KIND, R(0));
        R(0) = 1;
        gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
        R(11) = sp + 80;
        return;
    }
    if (CR_BIT(ctx, 0)) {
        R(0) = 3;
        gm_set_u32(R(31) + SP_WALK_KIND, R(0));
    }
    R(0) = 1;
    gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
    R(11) = sp + 80;
}

/* 0x808E9D00: probably a cut's movement step by step (the switch at 0x80985AEC): move by the speed, arrive at the target, face it, the screen position (by use) */
static void sp_cutMove(GM_CTX) {
    I2_FN(0x808E9D00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 528);
    R(5) = gm_u32(R(5) - 24160);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 528, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 628);
    if (CMPU(R(0), 0xBu) <= 0) {
        R(4) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 23276;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x808E9D58u: {
            R(5) = 0x80940000u;
            R(0) = 1;
            LFS(1, F_0_D28);
            R(4) = 1;
            gm_set_u32(R(3) + 628, R(0));
            R(5) = -1;
            BL(0x808E9D74u, hle_fn_2_17E2F0);
        }
        case 0x808E9D74u: {
            R(3) = R(31);
            BL(0x808E9D7Cu, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9D84u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31);
            R(4) = R(31) + 632;
            R(5) = R(31) + 472;
            BL(0x808E9D94u, hle_fn_800FDC60);
            if (CMPS(R(3), 0) == 0) break;
            R(0) = 2;
            gm_set_u32(R(31) + 628, R(0));
            break;
        }
        case 0x808E9DA8u: {
            LFS(2, R(3) + 172);
            R(4) = R(31) + 472;
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 180);
            STFS(R(3) + 632, 2);
            STFS(R(3) + 636, 1);
            STFS(R(3) + 640, 0);
            LFS(0, R(5) + 508);
            STFS(R(3) + 472, 0);
            LFS(0, R(5) + 512);
            STFS(R(3) + 476, 0);
            LFS(0, R(5) + 516);
            STFS(R(3) + 480, 0);
            R(3) = R(3) + 172;
            BL(0x808E9DE4u, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
            R(0) = 3;
            st16(base, (R(31) + AC_ANG3D_Y), R(3));
            st16(base, (R(31) + AC_ANG_Y), R(3));
            gm_set_u32(R(31) + 628, R(0));
        }
        case 0x808E9DF4u: {
            R(3) = R(31);
            BL(0x808E9DFCu, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9E04u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31);
            R(4) = R(31) + 632;
            R(5) = R(31) + 472;
            BL(0x808E9E14u, hle_fn_800FDC60);
            if (CMPS(R(3), 0) == 0) break;
            R(4) = 0x80940000u;
            R(3) = R(31);
            LFS(0, F_0_D28);
            STFS(R(31) + AC_SPEED_F, 0);
            BL(0x808E9E30u, hle_fn_2_17E450);
            R(0) = 1;
            gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
            break;
        }
        case 0x808E9E3Cu: {
            R(5) = 0x80940000u;
            R(0) = 5;
            LFS(1, F_0_D28);
            R(4) = 1;
            gm_set_u32(R(3) + 628, R(0));
            R(5) = -1;
            BL(0x808E9E58u, hle_fn_2_17E2F0);
        }
        case 0x808E9E58u: {
            R(3) = R(31);
            BL(0x808E9E60u, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9E68u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31);
            R(4) = R(31) + 632;
            R(5) = R(31) + 472;
            BL(0x808E9E78u, hle_fn_800FDC60);
            if (CMPS(R(3), 0) == 0) break;
            R(4) = 0x80940000u;
            R(3) = R(31);
            LFS(0, F_0_D28);
            STFS(R(31) + AC_SPEED_F, 0);
            BL(0x808E9E94u, hle_fn_2_17E450);
            R(0) = 1;
            gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
            break;
        }
        case 0x808E9EA0u: {
            R(5) = 0x80940000u;
            R(0) = 7;
            LFS(1, F_0_D28);
            R(4) = 1;
            gm_set_u32(R(3) + 628, R(0));
            R(5) = -1;
            BL(0x808E9EBCu, hle_fn_2_17E2F0);
        }
        case 0x808E9EBCu: {
            R(3) = R(31);
            BL(0x808E9EC4u, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9ECCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31);
            R(4) = R(31) + 632;
            R(5) = R(31) + 472;
            BL(0x808E9EDCu, hle_fn_800FDC60);
            if (CMPS(R(3), 0) == 0) break;
            R(0) = 8;
            gm_set_u32(R(31) + 628, R(0));
            break;
        }
        case 0x808E9EF0u: {
            LFS(2, R(3) + 172);
            R(4) = R(31) + 472;
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 180);
            STFS(R(3) + 632, 2);
            STFS(R(3) + 636, 1);
            STFS(R(3) + 640, 0);
            LFS(0, R(5) + 508);
            STFS(R(3) + 472, 0);
            LFS(0, R(5) + 512);
            STFS(R(3) + 476, 0);
            LFS(0, R(5) + 516);
            STFS(R(3) + 480, 0);
            R(3) = R(3) + 172;
            BL(0x808E9F2Cu, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
            R(0) = 9;
            st16(base, (R(31) + AC_ANG3D_Y), R(3));
            st16(base, (R(31) + AC_ANG_Y), R(3));
            gm_set_u32(R(31) + 628, R(0));
            break;
        }
        case 0x808E9F40u: {
            BL(0x808E9F44u, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9F4Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = sp + 20;
            R(4) = R(31) + 172;
            BL(0x808E9F58u, hle_fn_800F9CD0);
            R(3) = 0x80430000u;
            R(0) = 0x43300000u;
            R(5) = gm_u32(VIDEO_P);
            R(4) = 0x80940000u;
            R(3) = 0x80940000u;
            gm_set_u32(sp + 32, R(0));
            R(5) = gm_u32(R(5) + 0);
            { uint32_t ea_ = (R(4) - 12984); FU(2) = ld64(base, ea_); }
            R(0) = ld16(base, (R(5) + 4));
            gm_set_u32(sp + 36, R(0));
            LFS(0, R(3) - 12988);
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            LFS(3, sp + 20);
            FS(1, F(1) - F(2));
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(3), F(0));
            if (!CR_BIT(ctx, 1)) break;
            R(4) = 0x80940000u;
            R(3) = R(31);
            LFS(0, F_0_D28);
            STFS(R(31) + AC_SPEED_F, 0);
            BL(0x808E9FB0u, hle_fn_2_17E450);
            R(0) = 1;
            gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
            break;
        }
        case 0x808E9FBCu: {
            R(4) = 0x80370000u;
            R(4) = R(4) + 32212;
            BL(0x808E9FC8u, hle_fn_800F6410);
            R(4) = 0x80940000u;
            R(3) = R(31);
            LFS(1, F_0_D28);
            R(4) = 1;
            R(5) = -1;
            BL(0x808E9FE0u, hle_fn_2_17E2F0);
            break;
        }
        case 0x808E9FE4u: {
            BL(0x808E9FE8u, hle_fn_8006CC00);
            R(3) = R(31);
            BL(0x808E9FF0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = sp + 8;
            R(4) = R(31) + 172;
            BL(0x808E9FFCu, hle_fn_800F9CD0);
            R(3) = 0x80430000u;
            R(0) = 0x43300000u;
            R(5) = gm_u32(VIDEO_P);
            R(4) = 0x80940000u;
            R(3) = 0x80940000u;
            gm_set_u32(sp + 32, R(0));
            R(5) = gm_u32(R(5) + 0);
            { uint32_t ea_ = (R(4) - 12984); FU(2) = ld64(base, ea_); }
            R(0) = ld16(base, (R(5) + 4));
            gm_set_u32(sp + 36, R(0));
            LFS(0, R(3) - 12988);
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            LFS(3, sp + 8);
            FS(1, F(1) - F(2));
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(3), F(0));
            if (CR_BIT(ctx, 1)) {
                R(4) = 0x80940000u;
                R(3) = R(31);
                LFS(0, F_0_D28);
                STFS(R(31) + AC_SPEED_F, 0);
                BL(0x808EA054u, hle_fn_2_17E450);
                R(0) = 1;
                gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
            }
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EA070u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808EA080u, hle_fn_800FDC80);
        R(0) = 0;
        gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
    }
}

/* 0x808EA0A0: daWmSubPlayer_c's own virtual (vtable + 0x88 from its base; daWmPlayer_c's + 0x70) */
static void sp_vf88(GM_CTX) {
    I2_FN(0x808EA0A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(29, gm_u32(WM_MAP_P));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 532;
        BL(0x808EA0D8u, hle_fn_2_181F30);
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(30) + SP_NEXT_POINT, R(0));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(30) + 620, R(0));
    }
    if (CMPS(R(31), 4) < 0) {
        R(3) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(31), 3);
        R(3) = gm_u32(R(3) - 24160);
        LFS(0, R(3) + 172);
        STFS(R(30) + AC_POS, 0);
        LFS(0, R(3) + 176);
        STFS(R(30) + AC_POS + 4, 0);
        LFS(0, R(3) + 180);
        STFS(R(30) + AC_POS + 8, 0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(30) + SP_MDL_MNG);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 2;
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808EA138u, hle_fn_80104FD0);
        } else {
            R(5) = gm_u32(R(30) + SP_MDL_MNG);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 0;
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808EA15Cu, hle_fn_80104FD0);
        }
    }
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    R(4) = R(29);
    R(3) = sp + 20;
    BL(0x808EA16Cu, hle_fn_80100200);
    LFS(0, sp + 28);
    R(3) = R(30) + 172;
    LFS(1, sp + 24);
    R(4) = sp + 32;
    LFS(2, sp + 20);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x808EA190u, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
    R(3) = R(30);
    BL(0x808EA198u, hle_fn_800FDC80);
    R(11) = 0x809A0000u;
    R(0) = gm_u8(D_809A0B2C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 660);
        R(9) = 0x809A0000u;
        R(7) = R(9) + 2832;
        R(0) = 1;
        R(6) = R(3) + 264;
        R(10) = R(3) + 244;
        R(8) = R(3) + 224;
        R(5) = R(3) + 284;
        R(4) = R(3) + 304;
        R(3) = R(3) + 324;
        gm_set_u32(D_809A0B10, R(10));
        gm_set_u32(R(7) + 4, R(8));
        gm_set_u32(R(7) + 8, R(6));
        gm_set_u32(R(7) + 12, R(6));
        gm_set_u32(R(7) + 16, R(5));
        gm_set_u32(R(7) + 20, R(4));
        gm_set_u32(R(7) + 24, R(3));
        gm_set_u8(R(11) + 2860, (uint8_t)R(0));
    }
    R(3) = 0x809A0000u;
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + 2832;
    NV_R(29, gm_u32(R(3) + R(0)));
    BL(0x808EA204u, hle_fn_800FC7F0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(3) = gm_u32(R(3) + 84);
        BL(0x808EA21Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
        if (CMPS(R(3), 5) == 0) {
            R(3) = gm_u32(R(30) + 660);
            NV_R(29, R(3) + 504);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 3);
    int skip_44 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80940000u;
        R(3) = R(30);
        LFS(1, F_0_D28);
        R(4) = 4;
        R(5) = -1;
        BL(0x808EA24Cu, hle_fn_2_17E2F0);
        skip_44 = 1;
    }
    if (!skip_44) {
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EA268u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0x80940000u;
            R(3) = R(30);
            LFS(1, F_0_D28);
            R(4) = 9;
            R(5) = -1;
            BL(0x808EA288u, hle_fn_2_17E2F0);
            skip_44 = 1;
        }
        if (!skip_44) {
            R(4) = 0x80940000u;
            R(3) = R(30);
            LFS(1, F_0_D28);
            R(4) = 12;
            R(5) = -1;
            BL(0x808EA2A4u, hle_fn_2_17E2F0);
        }
    }
    R(3) = 0x80430000u;
    R(4) = R(30);
    R(6) = gm_u32(WM_PLAYER_P);
    R(3) = sp + 8;
    R(5) = sp + 32;
    R(6) = (int16_t)ld16(base, (R(6) + 258));
    BL(0x808EA2C0u, hle_fn_2_180AB0);
    LFS(0, sp + 8);
    R(3) = R(30);
    STFS(R(30) + 472, 0);
    NV_R(31, gm_u32(R(30) + 660));
    LFS(0, sp + 12);
    STFS(R(30) + 476, 0);
    LFS(0, sp + 16);
    STFS(R(30) + 480, 0);
    BL(0x808EA2E4u, hle_fn_2_180920);
    R(0) = (int16_t)ld16(base, (R(29) + 0));
    R(7) = 0x80370000u;
    LFS(2, R(29) + 12);
    R(4) = R(30) + 472;
    R(5) = ((int32_t)R(0) * (int32_t)R(3));
    LFS(1, R(31) + 24);
    LFS(0, R(29) + 16);
    R(3) = R(30);
    FS(2, F(2) * F(1));
    R(6) = (int16_t)ld16(base, (R(29) + 8));
    FS(3, F(0) * F(1));
    LFS(1, R(29) + 4);
    R(7) = R(7) + 32224;
    BL(0x808EA31Cu, hle_fn_800F69F0);
}

/* 0x808EA340: daWmSubPlayer_c's own virtual (+ 0x8C; daWmPlayer_c's + 0x74) */
static void sp_vf8C(GM_CTX) {
    I2_FN(0x808EA340u);
    NV_R(31, R(3));
    BL(0x808EA358u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 476);
        R(3) = R(31);
        STFS(R(31) + AC_POS + 4, 0);
        BL(0x808EA370u, hle_fn_800F6CB0);
        R(0) = 6;
        gm_set_u32(R(31) + SP_WALK_KIND, R(0));
        R(5) = gm_u32(R(31) + SP_MDL_MNG);
        R(4) = R(31) + 172;
        R(3) = gm_u32(R(31) + SP_POINT);
        R(6) = gm_u32(R(5) + 4);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x808EA394u, hle_fn_2_19ED50);
        R(3) = R(31);
        BL(0x808EA39Cu, hle_fn_2_17E450);
        R(0) = gm_u32(R(31) + SP_NEXT_POINT);
        R(3) = 1;
        gm_set_u32(R(31) + SP_POINT, R(0));
        return;
    }
    LFS(1, R(31) + AC_POS + 4);
    LFS(0, R(31) + AC_LAST_POS + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(31) + 496);
        if (CMPS(R(0), 6) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24148);
            BL(0x808EA3D4u, hle_fn_80101630);
            if (CMPS(R(3), 3) == 0) {
                R(4) = 0x80940000u;
                R(3) = R(31);
                LFS(1, F_0_D28);
                R(4) = 5;
                R(5) = -1;
                BL(0x808EA3F4u, hle_fn_2_17E2F0);
            }
        }
    }
    R(3) = 0;
}

/* 0x808EA410: a cut's jump started (the animation, then sp_startJump) (by use) */
static void sp_cutJumpStart(GM_CTX) {
    I2_FN(0x808EA410u);
    LFS(1, R(5) + 0);
    R(8) = 0x80940000u;
    LFS(5, R(5) + 4);
    NV_R(31, R(4));
    LFS(4, R(5) + 8);
    R(4) = 4;
    NV_R(30, R(3));
    LFS(3, R(7) + 0);
    R(5) = -1;
    LFS(2, R(7) + 4);
    LFS(0, R(7) + 8);
    STFS(R(3) + 472, 1);
    LFS(1, F_0_D28);
    STFS(R(3) + 476, 5);
    STFS(R(3) + 480, 4);
    gm_set_u32(R(3) + 744, R(6));
    STFS(R(3) + 684, 3);
    STFS(R(3) + 688, 2);
    STFS(R(3) + 692, 0);
    BL(0x808EA474u, hle_fn_2_17E2F0);
    R(5) = gm_u32(R(30) + 744);
    R(3) = R(30);
    R(4) = R(30) + 472;
    R(6) = R(30) + 684;
    BL(0x808EA488u, hle_fn_2_17CDB0);
    R(0) = R(31) - 1;
    gm_set_u32(R(30) + 704, R(0));
}

/* 0x808EA4B0: a cut's jump, each frame: sp_jumpStep, then the next jump (by use) */
static void sp_cutJumpStep(GM_CTX) {
    I2_FN(0x808EA4B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EA4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x808EA4E4u, hle_fn_2_17CE40);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EA4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 704);
            if (CMPS(R(0), 0) > 0) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x808EA520u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(5) = gm_u32(R(31) + 744);
                R(3) = R(31);
                R(4) = R(31) + 472;
                R(6) = R(31) + 684;
                BL(0x808EA534u, hle_fn_2_17CDB0);
                R(3) = gm_u32(R(31) + 704);
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 704, R(0));
            }
        }
    }
}

/* 0x808EA560: a jump started: the animation, dWmDemoActor_c::_initDemoJumpBase towards the target (by use) */
static void sp_startJump(GM_CTX) {
    I2_FN(0x808EA560u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(7) = 0x80940000u;
    NV_R(28, R(4));
    LFS(1, F_0_D28);
    NV_R(29, R(5));
    NV_R(27, R(3));
    NV_R(30, R(6));
    R(4) = 4;
    R(5) = -1;
    BL(0x808EA598u, hle_fn_2_17E2F0);
    NV_R(31, gm_u32(R(27) + 660));
    R(3) = R(27);
    BL(0x808EA5A4u, hle_fn_2_180920);
    R(0) = (int16_t)ld16(base, (R(29) + 0));
    R(4) = R(28);
    LFS(2, R(29) + 12);
    R(7) = R(30);
    R(5) = ((int32_t)R(0) * (int32_t)R(3));
    LFS(1, R(31) + 24);
    LFS(0, R(29) + 16);
    R(3) = R(27);
    FS(2, F(2) * F(1));
    R(6) = (int16_t)ld16(base, (R(29) + 8));
    FS(3, F(0) * F(1));
    LFS(1, R(29) + 4);
    BL(0x808EA5D8u, hle_fn_800F69F0);
    R(11) = sp + 32;
}

/* 0x808EA5F0: a jump's frame (dWmDemoActor_c's demo jump); landed: speeds cleared, the wait animation (by use) */
static void sp_jumpStep(GM_CTX) {
    I2_FN(0x808EA5F0u);
    NV_R(31, R(3));
    BL(0x808EA608u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808EA618u, hle_fn_800F6CB0);
        R(3) = R(31);
        BL(0x808EA620u, hle_fn_2_17E450);
        R(3) = gm_u32(R(31) + SP_NEXT_POINT);
        R(4) = R(31) + 172;
        gm_set_u32(R(31) + SP_POINT, R(3));
        R(5) = gm_u32(R(31) + SP_MDL_MNG);
        R(6) = gm_u32(R(5) + 4);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x808EA640u, hle_fn_2_19ED50);
        R(3) = gm_u32(R(31) + 660);
        R(0) = 1;
        LFS(0, R(3) + 24);
        STFS(R(31) + AC_SCALE, 0);
        STFS(R(31) + AC_SCALE + 4, 0);
        STFS(R(31) + AC_SCALE + 8, 0);
        gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
    }
}

/* 0x808EA670: probably a cut's move to the map's start point: the direction, the route's action, the animation (by use) */
static void sp_cutToStart(GM_CTX) {
    I2_FN(0x808EA670u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x808EA694u, hle_fn_2_180920);
    R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    R(4) = 0x80430000u;
    R(0) = R(0) - R(3);
    gm_set_u32(R(28) + 704, R(0));
    R(3) = sp + 20;
    R(4) = gm_u32(R(4) - 24180);
    BL(0x808EA6B0u, hle_fn_2_175740);
    LFS(0, sp + 20);
    R(6) = 0x80940000u;
    STFS(R(28) + 472, 0);
    R(3) = R(28);
    R(7) = gm_u32(R(28) + 660);
    R(4) = 2;
    LFS(0, sp + 24);
    R(5) = -1;
    STFS(R(28) + 476, 0);
    LFS(1, F_0_D28);
    LFS(0, sp + 28);
    STFS(R(28) + 480, 0);
    LFS(0, R(7) + 4);
    STFS(R(28) + AC_SPEED_F, 0);
    LFS(0, R(7) + 12);
    STFS(R(28) + AC_ACCEL_Y, 0);
    LFS(0, R(7) + 16);
    STFS(R(28) + AC_MAX_FALL, 0);
    BL(0x808EA6FCu, hle_fn_2_17E2F0);
    LFS(1, R(28) + 480);
    R(3) = R(28);
    LFS(0, R(28) + AC_POS + 8);
    R(4) = sp + 8;
    LFS(3, R(28) + 476);
    FS(4, F(1) - F(0));
    LFS(2, R(28) + AC_POS + 4);
    LFS(1, R(28) + 472);
    LFS(0, R(28) + AC_POS);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 16, 4);
    BL(0x808EA738u, hle_fn_800F6410);
    BL(0x808EA73Cu, hle_fn_800FC040);
    if (CMPS(R(3), 1) == 0) {
        R(0) = 5;
        gm_set_u32(R(28) + SP_WALK_KIND, R(0));
    } else {
        if (CMPS(R(3), 0) == 0) {
            R(0) = 3;
            gm_set_u32(R(28) + SP_WALK_KIND, R(0));
        }
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(28) + SP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    BL(0x808EA770u, hle_fn_2_174F60);
    R(0) = gm_u32(R(28) + 428);
    gm_set_u32(R(28) + 728, R(3));
    if (CMPS(R(0), 0) < 0) {
        R(3) = gm_u32(R(28) + SP_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, gm_u8(R(3) + 337));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EA79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        NV_R(30, R(3));
        NV_R(29, gm_u32(EF_MGR_P));
        R(3) = R(31);
        BL(0x808EA7B0u, hle_fn_80100A50);
        NV_R(31, R(3));
        R(3) = gm_u32(R(28) + 728);
        BL(0x808EA7BCu, hle_fn_80100970);
        R(4) = R(3);
        R(3) = R(29);
        R(5) = R(30);
        R(6) = R(31);
        R(8) = R(28) + 748;
        R(7) = 0;
        BL(0x808EA7D8u, hle_fn_80103410);
        gm_set_u32(R(28) + 428, R(3));
    }
}

/* 0x808EA800: probably a cut's walk along the route: move, the point's type, the effects ended at the end (by use) */
static void sp_cutWalkRoute(GM_CTX) {
    I2_FN(0x808EA800u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 704);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 704, R(0));
        return;
    }
    BL(0x808EA830u, hle_fn_8006CC00);
    R(3) = R(31);
    BL(0x808EA838u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) - 24160);
    BL(0x808EA848u, hle_fn_2_19B1E0);
    R(6) = gm_u32(R(31) + SP_WALK_KIND);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = R(31) + 472;
    BL(0x808EA85Cu, hle_fn_800F6CD0);
    R(3) = R(31);
    BL(0x808EA864u, hle_fn_2_181890);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808EA874u, hle_fn_800FDC80);
        R(4) = 0x80940000u;
        R(3) = R(31);
        LFS(0, F_0_D28);
        STFS(R(31) + AC_SPEED_F, 0);
        STFS(R(31) + AC_ACCEL_Y, 0);
        STFS(R(31) + AC_MAX_FALL, 0);
        BL(0x808EA890u, hle_fn_2_17F7F0);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EA8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808EA8C0: probably (this, out): the sub player placed behind the lead at the map's start point (by use) */
static void sp_placeAtStart(GM_CTX) {
    I2_FN(0x808EA8C0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4) + 0);
    R(6) = 0x80940000u;
    LFS(2, R(4) + 4);
    NV_R(31, R(5));
    LFS(0, R(4) + 8);
    R(4) = 4;
    NV_R(30, R(3));
    R(5) = -1;
    STFS(R(3) + AC_POS, 1);
    LFS(1, F_0_D28);
    STFS(R(3) + AC_POS + 4, 2);
    STFS(R(3) + AC_POS + 8, 0);
    BL(0x808EA908u, hle_fn_2_17E2F0);
    LFS(2, R(31) + 0);
    R(4) = 0x80430000u;
    LFS(1, R(31) + 4);
    R(3) = sp + 20;
    LFS(0, R(31) + 8);
    STFS(R(30) + 472, 2);
    STFS(R(30) + 476, 1);
    STFS(R(30) + 480, 0);
    R(4) = gm_u32(R(4) - 24180);
    BL(0x808EA930u, hle_fn_2_175740);
    LFS(1, R(30) + 472);
    R(0) = 0;
    LFS(0, sp + 20);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 476);
        LFS(0, sp + 24);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 480);
            LFS(0, sp + 28);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x808EA97Cu, hle_fn_2_181A40);
        LFS(0, sp + 8);
        STFS(R(30) + 472, 0);
        LFS(0, sp + 12);
        STFS(R(30) + 476, 0);
        LFS(0, sp + 16);
        STFS(R(30) + 480, 0);
    }
    R(3) = R(30);
    BL(0x808EA99Cu, hle_fn_2_180920);
    R(4) = gm_u32(R(30) + 660);
    R(0) = (int16_t)ld16(base, (R(4) + 200));
    R(3) = ((int32_t)R(0) * (int32_t)R(3));
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 704, R(0));
}

/* 0x808EA9D0: probably the jump into a course (or out of it): the sound, the jump towards the point, the scale ramp (by use) */
static void sp_courseInJump(GM_CTX) {
    I2_FN(0x808EA9D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0x80940000u);
    NV_R(29, R(29) - 13160);
    R(4) = gm_u32(R(3) + 704);
    if (CMPS(R(4), 1) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 704, R(0));
        R(3) = R(31);
        return;
    }
    if (CMPS(R(4), 0) > 0) {
        R(0) = gm_u8(R(3) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(3) + 460);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 8;
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808EAA44u, hle_fn_80104FD0);
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24160);
        R(0) = gm_u32(R(3) + 636);
        if (CMPS(R(0), 6) == 0) {
            R(8) = gm_u32(R(30) + 660);
            R(7) = 0x80370000u;
            R(3) = R(30);
            R(4) = R(30) + 472;
            LFS(2, R(8) + 376);
            R(7) = R(7) + 32224;
            LFS(1, R(8) + 24);
            R(5) = 0;
            LFS(0, R(8) + 380);
            FS(2, F(2) * F(1));
            R(6) = (int16_t)ld16(base, (R(8) + 372));
            FS(3, F(0) * F(1));
            LFS(1, R(8) + 368);
            BL(0x808EAA90u, hle_fn_800F69F0);
        } else {
            if (CMPS(R(0), 7) == 0) {
                BL(0x808EAAA0u, hle_fn_800FC040);
                if (CMPS(R(3), 0) == 0) {
                    LFS(1, R(29) + 144);
                    R(7) = sp + 44;
                    LFS(0, R(29) + 184);
                    STFS(sp + 44, 1);
                    STFS(sp + 48, 1);
                    STFS(sp + 52, 0);
                } else {
                    LFS(0, R(29) + 144);
                    R(7) = sp + 32;
                    LFS(1, R(29) + 148);
                    STFS(sp + 32, 1);
                    STFS(sp + 36, 0);
                    STFS(sp + 40, 0);
                }
                R(8) = gm_u32(R(30) + 660);
                R(3) = R(30);
                R(4) = R(30) + 472;
                R(5) = 0;
                LFS(2, R(8) + 396);
                LFS(1, R(8) + 24);
                LFS(0, R(8) + 400);
                FS(2, F(2) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 392));
                FS(3, F(0) * F(1));
                LFS(1, R(8) + 388);
                BL(0x808EAB0Cu, hle_fn_800F69F0);
            }
        }
        R(3) = gm_u32(R(30) + 704);
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 704, R(0));
        R(3) = R(31);
        return;
    }
    BL(0x808EAB20u, hle_fn_800F6AB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 496);
        if (CMPS(R(0), 169) != 0) {
            R(5) = gm_u32(R(30) + SP_MDL_MNG);
            R(4) = R(30) + 172;
            R(3) = gm_u32(R(30) + SP_POINT);
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x808EAB54u, hle_fn_2_19ED50);
            R(4) = 0x80430000u;
            R(3) = gm_u32(WM_PLAYER_P);
            R(0) = (int16_t)ld16(base, (R(3) + 258));
            st16(base, (R(30) + 486), R(0));
            R(3) = gm_u32(WM_PLAYER_P);
            R(0) = gm_u32(R(3) + 576);
            gm_set_u32(R(30) + SP_WALK_KIND, R(0));
            BL(0x808EAB74u, hle_fn_800FC040);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(29) + 144);
                R(4) = sp + 20;
                LFS(0, R(29) + 184);
                STFS(sp + 20, 1);
                STFS(sp + 24, 1);
                STFS(sp + 28, 0);
            } else {
                LFS(0, R(29) + 144);
                R(4) = sp + 8;
                LFS(1, R(29) + 148);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                STFS(sp + 16, 0);
            }
            R(3) = R(30);
            BL(0x808EABB8u, hle_fn_800F6410);
            R(3) = R(30);
            BL(0x808EABC0u, hle_fn_2_17E450);
            R(3) = R(31);
            return;
        }
    }
    LFS(1, R(30) + AC_POS + 4);
    LFS(0, R(30) + AC_LAST_POS + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(1, R(29) + 144);
        R(3) = R(30);
        R(4) = 5;
        R(5) = -1;
        BL(0x808EABE8u, hle_fn_2_17E2F0);
    }
    R(3) = R(31);
}

/* 0x808EAC10: the direction to the next point (+ 144 / + 148), the walk animation (by use) */
static void sp_faceNext(GM_CTX) {
    I2_FN(0x808EAC10u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            BL(0x808EAC84u, hle_fn_2_17E450);
            LFS(1, R(31) + 144);
            R(3) = R(30);
            LFS(0, R(31) + 184);
            R(4) = sp + 20;
            STFS(sp + 20, 1);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x808EACA4u, hle_fn_800F6410);
            return;
        }
        if (CMPS(R(4), 2) == 0) {
            LFS(1, R(31) + 144);
            R(4) = 13;
            R(5) = -1;
            BL(0x808EACB8u, hle_fn_2_17E2F0);
            LFS(1, R(31) + 144);
            R(3) = R(30);
            LFS(0, R(31) + 184);
            R(4) = sp + 8;
            STFS(sp + 8, 1);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x808EACD8u, hle_fn_800F6410);
            return;
        }
        return;
    }
    LFS(1, R(31) + 144);
    R(4) = 12;
    R(5) = -1;
    BL(0x808EAC5Cu, hle_fn_2_17E2F0);
    LFS(1, R(31) + 144);
    R(3) = R(30);
    LFS(0, R(31) + 148);
    R(4) = sp + 32;
    STFS(sp + 32, 1);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x808EAC7Cu, hle_fn_800F6410);
}

/* 0x808EACF0: (empty) (by use) */
static void sp_noop(GM_CTX) {
    return;
}

/* 0x808EAD00: 1 (by use) */
static void sp_returnTrue(GM_CTX) {
    R(3) = 1;
}

/* 0x808EAD10: probably the star power jump started: the footstep, the sound, the direction's jump (by use) */
static void sp_starJumpStart(GM_CTX) {
    I2_FN(0x808EAD10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(WM_PLAYER_P);
    BL(0x808EAD38u, hle_fn_2_19B140);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(29) + SP_MDL_MNG);
        NV_R(30, 0x80430000u);
        NV_R(31, 0x80940000u);
        R(3) = gm_u32(SE_P);
        R(6) = gm_u32(R(4) + 4);
        R(4) = 5;
        LFS(1, F_0_D28);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x808EAD68u, hle_fn_80105060);
        R(5) = gm_u32(R(29) + SP_MDL_MNG);
        R(4) = 1;
        R(3) = gm_u32(R(30) - 23940);
        R(6) = gm_u32(R(5) + 4);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x808EAD84u, hle_fn_80104FD0);
        R(3) = 0x80940000u;
        LFS(2, R(29) + AC_POS + 4);
        LFS(0, F_100);
        R(3) = sp + 8;
        LFS(1, R(29) + AC_POS + 8);
        LFS(3, R(29) + AC_POS);
        FS(0, F(2) - F(0));
        STFS(sp + 20, 3);
        STFS(sp + 28, 1);
        STFS(sp + 24, 0);
        R(4) = gm_u32(R(29) + SP_WALK_KIND);
        BL(0x808EADB4u, hle_fn_800FC2D0);
        NV_R(30, gm_u32(R(29) + 660));
        R(3) = R(29);
        BL(0x808EADC0u, hle_fn_2_180920);
        R(5) = gm_u32(R(29) + 660);
        R(4) = sp + 20;
        LFS(2, R(30) + 476);
        R(7) = sp + 8;
        R(0) = (int16_t)ld16(base, (R(5) + 464));
        LFS(1, R(30) + 24);
        R(5) = ((int32_t)R(0) * (int32_t)R(3));
        LFS(0, R(30) + 480);
        FS(2, F(2) * F(1));
        R(6) = (int16_t)ld16(base, (R(30) + 472));
        FS(3, F(0) * F(1));
        LFS(1, R(30) + 468);
        R(3) = R(29);
        BL(0x808EADF8u, hle_fn_800F69F0);
        LFS(1, R(31) - 13016);
        R(3) = R(29);
        R(4) = 12;
        R(5) = -1;
        BL(0x808EAE0Cu, hle_fn_2_17E2F0);
        R(3) = gm_u32(R(29) + 660);
        R(0) = 0;
        R(3) = (int16_t)ld16(base, (R(3) + 536));
        gm_set_u32(R(29) + 704, R(3));
        gm_set_u32(R(29) + 772, R(0));
    }
}

/* 0x808EAE40: probably the star power jump, each frame (by use) */
static void sp_starJumpStep(GM_CTX) {
    I2_FN(0x808EAE40u);
    R(4) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(3) = gm_u32(WM_PLAYER_P);
    BL(0x808EAE68u, hle_fn_2_19B140);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 1);
        R(3) = R(31);
        return;
    }
    R(0) = gm_u32(R(30) + 772);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            BL(0x808EAEDCu, hle_fn_800F6AB0);
            LFS(1, R(30) + AC_POS + 4);
            LFS(0, R(30) + AC_LAST_POS + 4);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(31);
                return;
            }
            R(3) = gm_u32(R(30) + 660);
            R(0) = 2;
            R(3) = (int16_t)ld16(base, (R(3) + 538));
            gm_set_u32(R(30) + 704, R(3));
            gm_set_u32(R(30) + 772, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 704);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 704, R(0));
                R(3) = R(31);
                return;
            }
            BL(0x808EAF20u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                BL(0x808EAF30u, hle_fn_2_17D540);
            }
            R(0) = 3;
            gm_set_u32(R(30) + 772, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            BL(0x808EAF40u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 4;
                gm_set_u32(R(30) + 772, R(0));
                R(3) = R(31);
                return;
            }
            R(3) = R(30);
            BL(0x808EAF5Cu, hle_fn_2_17D550);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(0) = 4;
            gm_set_u32(R(30) + 772, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            BL(0x808EAF74u, hle_fn_801010B0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(0) = 5;
            gm_set_u32(R(30) + 772, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = R(30);
            BL(0x808EAF90u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(0) = 6;
            gm_set_u32(R(30) + 772, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            NV_R(31, 1);
            R(3) = R(31);
            return;
        }
        R(3) = R(31);
        return;
    }
    R(3) = gm_u32(R(30) + 704);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 704, R(0));
        R(3) = R(31);
        return;
    }
    R(0) = 1;
    gm_set_u32(R(30) + 772, R(0));
    R(3) = R(31);
}

/* 0x808EAFD0: daWmSubPlayer_c's own virtual (+ 0x98; daWmPlayer_c's + 0x80) */
static void sp_vf98(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(5) = 0x80940000u;
        R(4) = 9;
        LFS(1, F_0_D28);
        R(5) = -1;
        hle_fn_2_17E2F0(ctx, base); return;
    }
    hle_fn_2_17E450(ctx, base); return;
}

/* 0x808EAFF0: daWmSubPlayer_c::daWmSubPlayer_c (by use): dWmDemoActor_c(), the vtables (0x80985BA8, 0x80985C30) (by use) */
static void sp_ctor(GM_CTX) {
    I2_FN(0x808EAFF0u);
    NV_R(31, R(3));
    BL(0x808EB008u, hle_fn_800F5FD0);
    R(5) = 0x80980000u;
    R(4) = 0x80980000u;
    R(7) = 0;
    R(0) = -1;
    R(5) = R(5) + 23464;
    R(4) = R(4) + 23600;
    R(6) = 1;
    gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(7));
    R(3) = R(31);
    gm_set_u8(R(31) + 424, (uint8_t)R(6));
    gm_set_u32(R(31) + 456, R(0));
    gm_set_u32(R(31) + 428, R(0));
    gm_set_u32(R(31) + 432, R(0));
    gm_set_u32(R(31) + AC_VTABLE, R(5));
    gm_set_u32(R(31) + 536, R(7));
    gm_set_u32(R(31) + 540, R(7));
    gm_set_u32(R(31) + SP_TRAIL, R(4));
    gm_set_u32(R(31) + SP_TRAIL + NT_COUNT, R(7));
    gm_set_u32(R(31) + 548, R(7));
}

/* 0x808EB070: the ring buffer's destructor (this, flags): its entries (+ 8) deleted (vtable 0x80985C4C) (by use) */
static void nt_dtor(GM_CTX) {
    I2_FN(0x808EB070u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = 0x80980000u;
        R(4) = R(4) + 23628;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x808EB0B4u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808EB0CCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x808EB0F0: the ring buffer's destructor (this, flags), the other copy (by use) */
static void nt_dtor2(GM_CTX) {
    I2_FN(0x808EB0F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 8);
        R(4) = 0x80980000u;
        R(4) = R(4) + 23628;
        gm_set_u32(R(3) + 0, R(4));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(0);
            BL(0x808EB138u, hle___dla__FPv);
            R(0) = 0;
            gm_set_u32(R(30) + 8, R(0));
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808EB150u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x808EB170: daWmSubPlayer_c's destructor (this, flags) */
static void sp_dtor(GM_CTX) {
    I2_FN(0x808EB170u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x214u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 8);
            R(4) = 0x80980000u;
            R(4) = R(4) + 23628;
            gm_set_u32(R(31) + 0, R(4));
            if (CMPS(R(3), 0) != 0) {
                BL(0x808EB1C0u, hle___dla__FPv);
                R(0) = 0;
                gm_set_u32(R(31) + 8, R(0));
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 344;
            R(4) = -1;
            BL(0x808EB1E0u, hle_fn_8016A340);
            R(3) = R(29) + 316;
            R(4) = -1;
            BL(0x808EB1ECu, hle_fn_8016A780);
            R(3) = R(29);
            R(4) = 0;
            BL(0x808EB1F8u, hle_fn_800F2770);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808EB208u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808EB230: daWmSubPlayer_c::create (vtable) */
static void sp_create(GM_CTX) {
    I2_FN(0x808EB230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 520, R(0));
    BL(0x808EB254u, hle_fn_2_17E030);
    R(0) = R(31) + 552;
    R(3) = 8;
    gm_set_u32(R(31) + 536, R(3));
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    gm_set_u32(R(31) + 540, R(0));
    R(3) = gm_u32(R(3) - 24160);
    R(4) = gm_u32(R(4) - 24708);
    R(0) = gm_u32(R(3) + 556);
    gm_set_u32(R(31) + SP_POINT, R(0));
    gm_set_u32(R(31) + SP_LAST_POINT, R(0));
    gm_set_u32(R(31) + SP_NEXT_POINT, R(0));
    R(3) = gm_u32(R(4) + 84);
    BL(0x808EB28Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x808EB298u, hle_fn_2_180A90);
    LFS(4, sp + 8);
    R(4) = 0x80940000u;
    STFS(R(31) + AC_POS, 4);
    R(3) = 0x80940000u;
    LFS(1, F_0_D28);
    R(5) = -1;
    LFS(3, sp + 12);
    R(4) = 0;
    STFS(R(31) + AC_POS + 4, 3);
    R(0) = 2;
    LFS(0, F_1_D2C);
    R(3) = 1;
    LFS(2, sp + 16);
    STFS(R(31) + AC_POS + 8, 2);
    gm_set_u32(R(31) + 428, R(5));
    gm_set_u32(R(31) + 432, R(5));
    STFS(R(31) + 296, 4);
    STFS(R(31) + 300, 3);
    STFS(R(31) + 304, 2);
    STFS(R(31) + 308, 1);
    gm_set_u32(R(31) + 724, R(5));
    gm_set_u8(R(31) + 676, (uint8_t)R(4));
    gm_set_u32(R(31) + 728, R(0));
    gm_set_u8(R(31) + 616, (uint8_t)R(4));
    STFS(R(31) + 784, 0);
}

/* 0x808EB310: daWmSubPlayer_c::execute (vtable) */
static void sp_execute(GM_CTX) {
    I2_FN(0x808EB310u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u8(R(3) + PL_ON);
    NV_R(29, 0x80940000u);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, R(29) - 13160);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 544);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 532;
            BL(0x808EB368u, hle_fn_2_181F30);
            R(0) = gm_u32(R(3) + 0);
            gm_set_u32(R(31) + SP_POINT, R(0));
        }
        R(3) = 0;
        R(0) = 1;
        gm_set_u32(R(31) + SP_PROC, R(3));
        R(3) = 1;
        gm_set_u8(R(31) + DA_CUT_END, (uint8_t)R(0));
        R(11) = sp + 112;
        return;
    }
    R(4) = 0x80430000u;
    NV_R(30, gm_u32(CS_SEQ_MNG_P));
    BL(0x808EB394u, hle_fn_2_181B60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_45 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x808EB3A4u, hle_GetCutName__11dCsSeqMng_cFv);
        if (CMPS(R(3), 94) != 0) {
            R(3) = R(30);
            BL(0x808EB3B4u, hle_GetCutName__11dCsSeqMng_cFv);
            if (CMPS(R(3), 112) != 0) skip_45 = 1;
        }
    }
    if (!skip_45) {
        R(4) = gm_u32(R(31) + SP_PROC);
        R(0) = R(29) + 192;
        R(3) = R(31);
        R(4) = ((int32_t)R(4) * 12);
        R(12) = R(0) + R(4);
        BL(0x808EB3D4u, __ptmf_scall_802DCBFC);
    }
    R(3) = R(30);
    BL(0x808EB3E0u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(4) = R(3);
    R(3) = R(31);
    R(5) = gm_u8(R(30) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EB3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + SP_PROC);
    if (CMPS(R(0), 4) == 0) {
        R(3) = R(31);
        BL(0x808EB410u, hle_fn_2_17F8F0);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x2u) == 0) {
        LFS(0, R(31) + AC_POS + 8);
        NV_R(28, 0x80980000u);
        LFS(1, R(31) + AC_POS);
        NV_R(28, R(28) + 23344);
        LFS(29, R(29) + 144);
        NV_R(27, 0);
        STFS(sp + 76, 1);
        NV_R(30, 0x80430000u);
        LFS(31, R(29) + 352);
        STFS(sp + 84, 0);
        LFS(30, R(29) + 348);
        STFS(sp + 80, 29);
        for (;;) {
            R(3) = gm_u32(R(30) - 24180);
            R(4) = gm_u32(R(28) + 0);
            BL(0x808EB45Cu, hle_fn_80100700);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(30) - 24180);
                R(3) = sp + 52;
                R(5) = gm_u32(R(28) + 0);
                BL(0x808EB474u, hle_fn_80100270);
                LFS(0, sp + 60);
                R(3) = sp + 64;
                LFS(1, sp + 52);
                R(4) = sp + 76;
                STFS(sp + 64, 1);
                STFS(sp + 72, 0);
                STFS(sp + 68, 29);
                BL(0x808EB494u, fn_801C1650);
                BL(0x808EB498u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                cr_fcmp(ctx, 0, F(1), F(30));
                if (CR_BIT(ctx, 0)) {
                    R(0) = gm_u32(R(31) + SP_PROC);
                    if (CMPS(R(0), 7) != 0) {
                        STFS(R(31) + AC_POS + 4, 31);
                    }
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 4);
            if (CMPU(R(27), 0x2u) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    BL(0x808EB4CCu, hle_isFootStepTiming__12dPyMdlBase_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_46 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + SP_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x808EB4E4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(4) = gm_u32(R(31) + SP_MDL_MNG);
        FU(2) = FU(1);
        R(3) = gm_u32(R(31) + 728);
        R(5) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(31) + 496);
        LFS(0, R(5) + 88);
        FU(1) = FU(0);
        BL(0x808EB504u, hle_fn_80100CA0);
        if (CMPS(R(3), 0) == 0) skip_46 = 1;
    }
    if (!skip_46) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24148);
        BL(0x808EB518u, hle_GetCutName__11dCsSeqMng_cFv);
        if (CMPS(R(3), 66) != 0) {
            R(4) = gm_u32(R(31) + SP_MDL_MNG);
            R(3) = 0x80430000u;
            NV_R(29, gm_u32(SE_P));
            NV_R(28, gm_u32(R(4) + 4));
            LFS(29, R(31) + AC_SPEED_F);
            R(3) = gm_u32(R(31) + 728);
            R(4) = gm_u32(R(31) + 496);
            BL(0x808EB540u, hle_fn_80100BD0);
            FU(1) = FU(29);
            R(4) = R(3);
            R(5) = gm_u8(R(28) + 337);
            R(3) = R(29);
            R(6) = gm_u8(R(28) + 338);
            BL(0x808EB558u, hle_fn_80105060);
        }
    }
    R(3) = gm_u32(R(31) + 728);
    BL(0x808EB560u, hle_fn_80100F70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_47 = 0;
    int skip_48 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 496);
        if (CMPS(R(0), 22) != 0) {
            if (CMPS(R(0), 139) != 0) {
                skip_47 = 1;
            }
        }
        if (!skip_47) {
            R(0) = gm_u32(R(31) + 456);
            if (CMPS(R(0), 0) >= 0) {
                skip_48 = 1;
            }
            if (!skip_48) {
                R(5) = gm_u32(R(31) + SP_MDL_MNG);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 11;
                R(7) = gm_u32(R(5) + 4);
                R(5) = 0;
                R(6) = gm_u8(R(7) + 337);
                R(7) = gm_u8(R(7) + 338);
                BL(0x808EB5ACu, hle_fn_801051C0);
                gm_set_u32(R(31) + 456, R(3));
                skip_48 = 1;
            }
        }
    }
    if (!skip_48) {
        R(3) = R(31);
        BL(0x808EB5BCu, hle_fn_800FDCF0);
    }
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(3) = gm_u8(R(3) + 338);
    BL(0x808EB5CCu, hle_fn_80100A00);
    F(0) = frsp(F(1));
    LFS(2, R(31) + AC_POS + 8);
    LFS(3, R(31) + AC_POS + 4);
    R(4) = sp + 28;
    STFS(R(31) + 748, 0);
    R(5) = sp + 8;
    STFS(R(31) + 752, 0);
    R(6) = sp + 16;
    LFS(4, R(31) + AC_POS);
    STFS(R(31) + 756, 0);
    STFS(sp + 28, 4);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    LFS(0, R(31) + AC_SCALE + 8);
    LFS(2, R(31) + AC_SCALE + 4);
    LFS(3, R(31) + AC_SCALE);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X));
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_Y));
    st16(base, sp + 10, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X + 4));
    st16(base, sp + 12, R(0));
    STFS(sp + 40, 1);
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    STFS(sp + 44, 1);
    STFS(sp + 48, 1);
    BL(0x808EB644u, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    BL(0x808EB64Cu, hle_play__11dPyMdlMng_cFv);
    R(4) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = R(31);
    R(5) = gm_u32(R(31) + 660);
    R(4) = gm_u32(R(4) + 4);
    LFS(1, R(5) + 176);
    R(0) = gm_u8(R(4) + 338);
    R(0) = ((int32_t)R(0) * 12);
    R(4) = R(5) + R(0);
    LFS(2, R(4) + 36);
    LFS(3, R(4) + 40);
    LFS(4, R(4) + 44);
    BL(0x808EB67Cu, hle_fn_800F6810);
    R(0) = gm_u8(R(31) + PL_ON);
    R(3) = 1;
    gm_set_u8(R(31) + 616, (uint8_t)R(0));
    R(11) = sp + 112;
}

/* 0x808EB6C0: daWmSubPlayer_c::draw (vtable) */
static void sp_draw(GM_CTX) {
    I2_FN(0x808EB6C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + SP_MDL_MNG);
    BL(0x808EB6DCu, hle_draw__11dPyMdlMng_cFv);
    R(0) = gm_u8(R(31) + 424);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(31) + 660);
        R(3) = 0x80940000u;
        LFS(1, F_0_75);
        LFS(0, R(4) + 24);
        LFS(2, R(31) + AC_SCALE);
        FS(0, F(1) * F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x808EB714u, hle_fn_800F6920);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808EB730: daWmSubPlayer_c::doDelete (vtable) */
static void sp_doDelete(GM_CTX) {
    I2_FN(0x808EB730u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + SP_MDL_MNG);
    gm_set_u32(R(3) + 536, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(R(3) + 540, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4);
        R(4) = 1;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EB77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    gm_set_u32(R(29) + SP_MDL_MNG, R(0));
    NV_R(30, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 656);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(29) + 652);
        R(3) = gm_u32(R(3) + R(31));
        if (CMPS(R(3), 0) != 0) {
            BL(0x808EB7A4u, __dl__FPv_802B9280);
        }
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 1);
    }
    R(3) = gm_u32(R(29) + 652);
    BL(0x808EB7C0u, __dl__FPv_802B9280);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808EB7E0: the player's model: dPyMdlMng_c of the character (daPyMng_c::mPlayerType, its power-up), "character_SV" shadow, the allocator (by use) */
static void pb_createModel(GM_CTX) {
    I2_FN(0x808EB7E0u);
    R(5) = 0x80350000u;
    R(4) = 0x80350000u;
    R(5) = R(5) + 20064;
    R(4) = R(4) + 20080;
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = 12;
    NV_R(29, rotl32(R(0), 2) & 0x3Cu);
    NV_R(31, R(0) & 0xFu);
    R(5) = gm_u32(R(5) + R(29));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    NV_R(30, gm_u32(R(4) + R(0)));
    BL(0x808EB830u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80940000u;
        R(4) = R(4) - 12800;
        R(4) = gm_u32(R(4) + R(29));
        BL(0x808EB848u, hle___ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e);
    }
    gm_set_u32(R(28) + SP_MDL_MNG, R(3));
    R(4) = R(31);
    R(5) = R(30) & 0xFFu;
    R(6) = 1;
    BL(0x808EB85Cu, hle_create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e);
    R(0) = 21;
    gm_set_u32(R(28) + 656, R(0));
    R(3) = 84;
    BL(0x808EB86Cu, __nwa__FUl_802B9250);
    gm_set_u32(R(28) + 652, R(3));
    NV_R(29, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 656);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = 12;
        BL(0x808EB884u, __nw__FUl_802B9210);
        R(4) = gm_u32(R(28) + 652);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(4) + R(30), R(3));
        NV_R(30, R(30) + 4);
    }
    R(4) = 0x80980000u;
    R(5) = 0x80980000u;
    R(4) = R(4) + 23352;
    R(3) = R(28);
    R(6) = R(4);
    R(5) = R(5) + 23368;
    R(7) = 1;
    BL(0x808EB8C0u, hle_fn_800F6710);
}

/* 0x808EB8E0: probably the player placed at its point at create (by the scene's entry: the course, the start, the route), facing along its link (by use) */
static void pb_placeAtPoint(GM_CTX) {
    I2_FN(0x808EB8E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, 0x80940000u);
    NV_R(30, R(30) - 13160);
    R(0) = gm_u8(R(3) + PL_ON);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x808EB920u, hle_fn_2_180A90);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS + 4, 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS + 8, 0);
    }
    R(4) = 0x80430000u;
    LFS(31, R(30) + 148);
    R(3) = gm_u32(WM_PLAYER_P);
    R(0) = gm_u32(R(3) + 576);
    gm_set_u32(R(31) + SP_WALK_KIND, R(0));
    R(3) = gm_u32(WM_PLAYER_P);
    R(0) = (int16_t)ld16(base, (R(3) + 258));
    st16(base, (R(31) + 486), R(0));
    R(4) = gm_u32(R(4) - 24160);
    R(0) = gm_u32(R(4) + 636);
    if (CMPU(R(0), 0xCu) <= 0) {
        R(3) = 0x80980000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 23384;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x808EB980u: {
            R(0) = gm_u32(R(4) + 572);
            gm_set_u32(R(31) + SP_WALK_KIND, R(0));
            break;
        }
        case 0x808EB98Cu: {
            LFS(0, R(4) + 172);
            STFS(R(31) + AC_POS, 0);
            LFS(31, R(30) + 168);
            LFS(0, R(4) + 176);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, R(4) + 180);
            STFS(R(31) + AC_POS + 8, 0);
            break;
        }
        case 0x808EB9ACu: {
            LFS(0, R(4) + 172);
            R(0) = 1;
            STFS(R(31) + AC_POS, 0);
            LFS(0, R(4) + 176);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, R(4) + 180);
            STFS(R(31) + AC_POS + 8, 0);
            gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
            break;
        }
        case 0x808EB9D0u: {
            LFS(0, R(4) + 172);
            STFS(R(31) + AC_POS, 0);
            LFS(31, R(30) + 376);
            LFS(0, R(4) + 176);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, R(4) + 180);
            STFS(R(31) + AC_POS + 8, 0);
            break;
        }
        case 0x808EB9F0u: {
            LFS(0, R(4) + 172);
            STFS(R(31) + AC_POS, 0);
            LFS(0, R(4) + 176);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, R(4) + 180);
            STFS(R(31) + AC_POS + 8, 0);
            break;
        }
        case 0x808EBA0Cu: {
            LFS(0, R(4) + 172);
            STFS(R(31) + AC_POS, 0);
            LFS(0, R(4) + 176);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, R(4) + 180);
            STFS(R(31) + AC_POS + 8, 0);
        }
        case 0x808EBA24u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + SP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    BL(0x808EBA34u, hle_fn_2_174F60);
    gm_set_u32(R(31) + 728, R(3));
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(31) + 660);
    R(0) = 0;
    R(3) = R(31);
    LFS(0, R(5) + 24);
    FS(0, F(0) * F(31));
    STFS(R(31) + AC_SCALE, 0);
    STFS(R(31) + AC_SCALE + 4, 0);
    STFS(R(31) + AC_SCALE + 8, 0);
    R(4) = gm_u32(R(4) - 24160);
    LFS(0, R(4) + 220);
    STFS(R(31) + AC_SCALE, 0);
    LFS(0, R(4) + 224);
    STFS(R(31) + AC_SCALE + 4, 0);
    LFS(0, R(4) + 228);
    STFS(R(31) + AC_SCALE + 8, 0);
    gm_set_u8(R(31) + 760, (uint8_t)R(0));
    BL(0x808EBA80u, hle_fn_2_17E560);
}

/* 0x808EBAA0: (this, anm, f1 rate, r5 blend): the model's animation (dPyMdlMng_c + 460, its rate by the update rate) (by use) */
static void pb_setAnm(GM_CTX) {
    I2_FN(0x808EBAA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    FU(29) = FU(1);
    NV_R(31, ((int32_t)R(4) * 12));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 660);
    R(6) = R(0) + R(31);
    LFS(31, R(6) + 668);
    LFS(30, R(6) + 672);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, gm_u32(R(6) + 664));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
        NV_R(30, R(5));
    }
    R(0) = gm_u32(R(3) + 496);
    if (CMPS(R(30), R(0)) == 0) {
        R(3) = gm_u32(R(3) + 460);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x808EBB28u, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(0) = gm_u32(R(28) + 660);
        R(3) = R(0) + R(31);
        LFS(0, R(3) + 668);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(0) = gm_u8(R(28) + 760);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, 0);
        }
        R(4) = gm_u32(R(28) + SP_MDL_MNG);
        R(3) = 0x80940000u;
        LFS(0, F_1_D2C);
        R(3) = gm_u32(R(4) + 4);
        LFS(1, R(3) + 80);
        FS(1, F(1) - F(0));
        BL(0x808EBB70u, hle_fn_800B2F10);
        FU(29) = FU(1);
    }
    gm_set_u32(R(28) + 496, R(30));
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(28) + SP_MDL_MNG);
    FU(1) = FU(31);
    FU(2) = FU(30);
    R(4) = R(30);
    R(3) = gm_u32(R(3) + 4);
    LFS(3, F_0_D28);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EBBA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(28) + SP_MDL_MNG);
    FU(1) = FU(29);
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 132);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EBBC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808EBC00: the wait animation (0), its rate by the model (by use) */
static void pb_setWaitAnm(GM_CTX) {
    I2_FN(0x808EBC00u);
    R(4) = 0x80940000u;
    R(5) = -1;
    LFS(1, F_0_D28);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x808EBC28u, hle_fn_2_17E2F0);
    R(4) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = 0x80940000u;
    LFS(0, F_1_D2C);
    R(3) = gm_u32(R(4) + 4);
    LFS(1, R(3) + 80);
    FS(1, F(1) - F(0));
    BL(0x808EBC44u, hle_fn_800B2F10);
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 132);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EBC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808EBC70: probably (this, ?): the model's animation rate (by use) */
static void pb_setAnmRate(GM_CTX) {
    I2_FN(0x808EBC70u);
    R(5) = 0x80940000u;
    R(0) = 0;
    R(0) = ((int32_t)R(0) * 12);
    LFS(3, F_0_D28);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + SP_MDL_MNG);
    R(6) = gm_u32(R(3) + 660);
    R(3) = gm_u32(R(4) + 4);
    R(4) = R(6) + R(0);
    R(12) = gm_u32(R(3) + 0);
    LFS(2, R(4) + 672);
    R(12) = gm_u32(R(12) + 92);
    LFS(1, R(4) + 668);
    R(4) = gm_u32(R(4) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EBCC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = 0x80940000u;
    LFS(0, F_1_D2C);
    R(3) = gm_u32(R(4) + 4);
    LFS(1, R(3) + 80);
    FS(1, F(1) - F(0));
    BL(0x808EBCDCu, hle_fn_800B2F10);
    R(3) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 132);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EBCF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(31) + 760, (uint8_t)R(0));
}

/* 0x808EBD10: the walk stopped: the wait animation, the effects ended, + 396 / + 524 / + 676 cleared, proc 0 (by use) */
static void pb_stop(GM_CTX) {
    I2_FN(0x808EBD10u);
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 524, (uint8_t)R(31));
    BL(0x808EBD34u, hle_fn_2_17E450);
    R(3) = R(30);
    BL(0x808EBD3Cu, hle_fn_800FDC80);
    gm_set_u8(R(30) + PL_WALKING, (uint8_t)R(31));
    gm_set_u8(R(30) + 676, (uint8_t)R(31));
    gm_set_u32(R(30) + SP_PROC, R(31));
}

/* 0x808EBD60: proc 0 (the table at 0x8093CC98 + 192): at the lead's follow position; when it moves, the walk (by use) */
static void pb_proc0(GM_CTX) {
    I2_FN(0x808EBD60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) == 0) {
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x808EBD8Cu, hle_fn_2_180A90);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS + 4, 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS + 8, 0);
    }
    R(3) = R(31);
    BL(0x808EBDACu, hle_fn_2_1810B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808EBDBCu, hle_fn_2_17FEF0);
        return;
    }
    R(0) = gm_u32(R(31) + SP_TRAIL + NT_COUNT);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x808EBDD4u, hle_fn_2_17E640);
    }
}

/* 0x808EBDF0: the walk to the next point started: the route, the point's position, the footsteps, then the walk procs (by use) */
static void pb_startWalk(GM_CTX) {
    I2_FN(0x808EBDF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808EBE08u, hle_fn_2_180D00);
    R(0) = 1;
    gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x808EBE18u, hle_fn_2_180920);
    R(0) = gm_u8(R(31) + 676);
    R(3) = R(3) - 1;
    R(3) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    gm_set_u32(R(31) + 528, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 528, R(0));
    }
    R(0) = gm_u32(R(31) + 528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_49 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 524);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x808EBE58u, hle_fn_2_1810A0);
            if (CMPS(R(3), 0) == 0) {
                skip_49 = 1;
            }
        }
        if (!skip_49) {
            R(3) = R(31);
            BL(0x808EBE68u, hle_fn_2_17FA00);
            return;
        }
    }
    R(0) = gm_u8(R(31) + 524);
    if (CMPU(R(0), 0x1u) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + SP_PROC, R(0));
        return;
    }
    R(3) = R(31);
    BL(0x808EBE80u, hle_fn_2_1810A0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + SP_PROC, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 620);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(31) + SP_NEXT_POINT);
            R(4) = gm_u32(WM_MAP_P);
            R(3) = sp + 32;
            BL(0x808EBEC8u, hle_fn_80100200);
            LFS(0, sp + 40);
            R(3) = R(31);
            LFS(1, sp + 36);
            R(4) = sp + 20;
            LFS(2, sp + 32);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x808EBEECu, hle_fn_2_17ECC0);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u32(R(31) + SP_NEXT_POINT);
            R(4) = R(31);
            gm_set_u32(R(31) + SP_POINT, R(0));
            R(3) = sp + 8;
            BL(0x808EBF04u, hle_fn_2_180A90);
            LFS(0, sp + 8);
            STFS(R(31) + AC_POS, 0);
            LFS(0, sp + 12);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, sp + 16);
            STFS(R(31) + AC_POS + 8, 0);
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x808EBEB0u, hle_fn_2_17E8B0);
}

/* 0x808EBF40: proc 1: the wait (+ 528 frames) before the next walk (by use) */
static void pb_proc1(GM_CTX) {
    I2_FN(0x808EBF40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 528);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 528, R(0));
    }
    R(0) = gm_u32(R(3) + 528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_50 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 524);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x808EBF88u, hle_fn_2_1810A0);
            if (CMPS(R(3), 0) == 0) {
                skip_50 = 1;
            }
        }
        if (!skip_50) {
            R(3) = R(31);
            BL(0x808EBF98u, hle_fn_2_17FA00);
            return;
        }
    }
    R(0) = gm_u8(R(31) + 524);
    if (CMPU(R(0), 0x1u) != 0) {
        return;
    }
    R(3) = R(31);
    BL(0x808EBFB0u, hle_fn_2_1810A0);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u32(R(31) + 620);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(31) + SP_NEXT_POINT);
            R(4) = gm_u32(WM_MAP_P);
            R(3) = sp + 32;
            BL(0x808EBFF8u, hle_fn_80100200);
            LFS(0, sp + 40);
            R(3) = R(31);
            LFS(1, sp + 36);
            R(4) = sp + 20;
            LFS(2, sp + 32);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x808EC01Cu, hle_fn_2_17ECC0);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u32(R(31) + SP_NEXT_POINT);
            R(4) = R(31);
            gm_set_u32(R(31) + SP_POINT, R(0));
            R(3) = sp + 8;
            BL(0x808EC034u, hle_fn_2_180A90);
            LFS(0, sp + 8);
            STFS(R(31) + AC_POS, 0);
            LFS(0, sp + 12);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, sp + 16);
            STFS(R(31) + AC_POS + 8, 0);
            return;
        }
        return;
    }
    R(3) = R(31);
    BL(0x808EBFE0u, hle_fn_2_17E8B0);
}

/* 0x808EC060: the walk's animation, kind and speed set, proc 2 (by use) */
static void pb_startStepWalk(GM_CTX) {
    I2_FN(0x808EC060u);
    NV_R(31, R(3));
    BL(0x808EC078u, hle_fn_2_1806C0);
    R(3) = R(31);
    BL(0x808EC080u, hle_fn_2_180590);
    R(3) = R(31);
    BL(0x808EC088u, hle_fn_2_1803F0);
    R(4) = 1;
    R(3) = 2;
    R(0) = -1;
    gm_set_u8(R(31) + 676, (uint8_t)R(4));
    gm_set_u32(R(31) + SP_PROC, R(3));
    gm_set_u32(R(31) + 724, R(0));
}

/* 0x808EC0C0: proc 2: the walk along the route to the next point, point by point (by use) */
static void pb_proc2(GM_CTX) {
    I2_FN(0x808EC0C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(28, 0x80940000u);
    NV_R(28, R(28) - 13160);
    NV_R(31, gm_u32(WM_MAP_P));
    BL(0x808EC0F4u, hle_fn_2_180E80);
    R(3) = R(30);
    BL(0x808EC0FCu, hle_fn_8006CC00);
    R(3) = R(30);
    BL(0x808EC104u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x808EC10Cu, hle_fn_2_181090);
    LFS(2, R(30) + 784);
    R(4) = R(31);
    LFS(0, R(30) + AC_SCALE + 8);
    R(3) = sp + 80;
    LFS(1, R(30) + AC_SCALE + 4);
    FS(3, F(0) * F(2));
    LFS(0, R(30) + AC_SCALE);
    FS(1, F(1) * F(2));
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    FS(0, F(0) * F(2));
    STFS(sp + 100, 3);
    STFS(sp + 92, 0);
    STFS(sp + 96, 1);
    STFS(R(30) + AC_SCALE, 0);
    STFS(R(30) + AC_SCALE + 4, 1);
    STFS(R(30) + AC_SCALE + 8, 3);
    BL(0x808EC150u, hle_fn_80100200);
    LFS(0, sp + 88);
    R(4) = R(31);
    LFS(1, sp + 84);
    R(3) = sp + 68;
    LFS(2, sp + 80);
    STFS(sp + 116, 2);
    STFS(sp + 120, 1);
    STFS(sp + 124, 0);
    R(5) = gm_u32(R(30) + SP_POINT);
    BL(0x808EC178u, hle_fn_80100200);
    LFS(1, sp + 76);
    R(3) = R(30);
    LFS(2, sp + 72);
    R(4) = sp + 104;
    LFS(0, sp + 68);
    R(5) = sp + 116;
    STFS(sp + 104, 0);
    LFS(0, sp + 116);
    STFS(sp + 108, 2);
    STFS(sp + 112, 1);
    STFS(R(30) + 472, 0);
    R(6) = gm_u32(R(30) + SP_WALK_KIND);
    LFS(0, sp + 120);
    STFS(R(30) + 476, 0);
    LFS(0, sp + 124);
    STFS(R(30) + 480, 0);
    BL(0x808EC1BCu, hle_fn_800F6CD0);
    R(3) = R(30);
    BL(0x808EC1C4u, hle_fn_2_1817D0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(3) = sp + 56;
        R(5) = 1;
        BL(0x808EC1DCu, hle_fn_2_17F550);
        R(5) = gm_u32(R(30) + SP_WALK_KIND);
        R(3) = R(30);
        R(4) = sp + 56;
        BL(0x808EC1ECu, hle_fn_800FDB30);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x808EC1FCu, hle_fn_2_17EFA0);
            return;
        }
    }
    R(3) = R(30);
    BL(0x808EC208u, hle_fn_2_1810B0);
    if (CMPS(R(3), 0) != 0) {
        R(5) = (int16_t)ld16(base, (R(30) + 484));
        R(3) = R(30);
        R(4) = (int16_t)ld16(base, (R(30) + 486));
        R(0) = (int16_t)ld16(base, (R(30) + 488));
        st16(base, (R(30) + 490), R(5));
        st16(base, (R(30) + 492), R(4));
        st16(base, (R(30) + 494), R(0));
        BL(0x808EC230u, hle_fn_2_17FC60);
        return;
    }
    LFS(2, R(30) + AC_POS);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS + 4);
    R(4) = sp + 116;
    LFS(0, R(30) + AC_POS + 8);
    STFS(R(30) + 732, 2);
    R(5) = gm_u32(R(30) + SP_WALK_KIND);
    STFS(R(30) + 736, 1);
    STFS(R(30) + 740, 0);
    BL(0x808EC25Cu, hle_fn_800FDB30);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(30) + SP_POINT);
        R(3) = R(30);
        R(0) = gm_u32(R(30) + SP_NEXT_POINT);
        gm_set_u32(R(30) + SP_LAST_POINT, R(4));
        gm_set_u32(R(30) + SP_POINT, R(0));
        BL(0x808EC27Cu, hle_fn_800FDC80);
        R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x808EC290u, hle_fn_2_181890);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(30);
            BL(0x808EC2A0u, hle_fn_2_17F7F0);
            return;
        }
        R(3) = 0x10000u;
        R(5) = gm_u32(R(31) + 13196);
        R(0) = R(3) + 25880;
        R(4) = gm_u32(R(30) + SP_POINT);
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(5) = 256;
        R(3) = R(31) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808EC2C8u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(28) + 380);
            STFS(R(30) + 784, 0);
        } else {
            LFS(0, R(28) + 148);
            STFS(R(30) + 784, 0);
        }
        R(3) = R(30) + 532;
        BL(0x808EC2ECu, hle_fn_2_181F30);
        R(0) = gm_u32(R(3) + 0);
        NV_R(29, R(3));
        gm_set_u32(R(30) + SP_NEXT_POINT, R(0));
        R(4) = 0x80430000u;
        R(3) = R(30);
        R(4) = gm_u32(R(4) - 24160);
        R(0) = (int16_t)ld16(base, (R(4) + 258));
        st16(base, (R(30) + 486), R(0));
        BL(0x808EC310u, hle_fn_2_181C90);
        FU(2) = FU(1) & ~0x8000000000000000ull;
        LFS(1, R(28) + 148);
        LFS(0, R(28) + 384);
        F(2) = frsp(F(2));
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(30) + SP_POINT);
            R(4) = gm_u32(WM_MAP_P);
            R(3) = sp + 44;
            BL(0x808EC350u, hle_fn_80100200);
            LFS(0, sp + 52);
            LFS(1, sp + 48);
            LFS(2, sp + 44);
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            STFS(R(30) + AC_POS, 2);
            STFS(R(30) + AC_POS + 4, 1);
            STFS(R(30) + AC_POS + 8, 0);
        } else {
            LFS(2, R(30) + 732);
            LFS(1, R(30) + 736);
            LFS(0, R(30) + 740);
            STFS(R(30) + AC_POS, 2);
            STFS(R(30) + AC_POS + 4, 1);
            STFS(R(30) + AC_POS + 8, 0);
        }
        R(0) = gm_u32(R(30) + SP_WALK_KIND);
        R(3) = R(31) + 0x60000u;
        gm_set_u32(R(30) + 516, R(0));
        R(4) = gm_u32(R(30) + SP_POINT);
        R(0) = gm_u32(R(31) + 13196);
        R(5) = gm_u32(R(30) + SP_NEXT_POINT);
        R(0) = ((int32_t)R(0) * 16136);
        R(3) = R(3) + R(0);
        R(3) = R(3) - 14348;
        BL(0x808EC3B8u, hle_fn_800F3330);
        gm_set_u32(R(30) + SP_WALK_KIND, R(3));
        R(3) = R(30);
        BL(0x808EC3C4u, hle_fn_2_1806C0);
        R(3) = R(30);
        BL(0x808EC3CCu, hle_fn_2_180590);
        R(3) = R(30);
        BL(0x808EC3D4u, hle_fn_2_1803F0);
        R(0) = gm_u32(R(29) + 4);
        if (CMPS(R(0), 1) != 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(30) + SP_NEXT_POINT);
        R(4) = gm_u32(WM_MAP_P);
        R(3) = sp + 20;
        BL(0x808EC3F4u, hle_fn_80100200);
        LFS(0, sp + 28);
        R(3) = R(30);
        LFS(1, sp + 24);
        R(4) = sp + 8;
        LFS(2, sp + 20);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x808EC418u, hle_fn_2_17ECC0);
        return;
    }
    R(3) = R(30);
    BL(0x808EC424u, hle_fn_2_1817D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x808EC434u, hle_fn_2_181890);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x808EC444u, hle_fn_2_17F7F0);
        }
    }
}

/* 0x808EC470: the footstep sound and effect by the walk kind (by use) */
static void pb_footstep(GM_CTX) {
    I2_FN(0x808EC470u);
    LFS(2, R(4) + 0);
    R(5) = R(3) + 684;
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    R(4) = 0;
    NV_R(30, R(3));
    STFS(R(3) + 684, 2);
    R(7) = gm_u32(R(3) + 660);
    STFS(R(3) + 688, 1);
    STFS(R(3) + 692, 0);
    R(6) = (int16_t)ld16(base, (R(7) + 30));
    LFS(1, R(7) + 20);
    BL(0x808EC4B8u, hle_fn_2_180BE0);
    R(5) = gm_u32(R(30) + SP_MDL_MNG);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(SE_P);
    R(4) = 0;
    R(6) = gm_u32(R(5) + 4);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EC4D8u, hle_fn_80104FD0);
    R(6) = gm_u32(R(30) + SP_MDL_MNG);
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(31) - 23940);
    R(4) = 1;
    R(6) = gm_u32(R(6) + 4);
    LFS(1, F_0_D28);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EC4FCu, hle_fn_80105060);
    R(4) = 0;
    R(3) = -1;
    R(0) = 3;
    gm_set_u8(R(30) + 524, (uint8_t)R(4));
    gm_set_u32(R(30) + 724, R(3));
    gm_set_u32(R(30) + SP_PROC, R(0));
}

/* 0x808EC530: proc 3: the jump between points (dWmDemoActor_c's demo jump) (by use) */
static void pb_proc3(GM_CTX) {
    I2_FN(0x808EC530u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808EC54Cu, hle_fn_800F6AB0);
    R(0) = gm_u32(R(30) + 496);
    NV_R(31, R(3));
    if (CMPS(R(0), 5) == 0) {
        R(3) = 0x80940000u;
        LFS(0, R(30) + AC_SPEED_Y);
        LFS(1, F_0_D28);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            R(4) = 5;
            R(5) = -1;
            BL(0x808EC580u, hle_fn_2_17E2F0);
        }
    }
    R(0) = gm_u32(R(30) + SP_WALK_KIND);
    LFS(1, R(30) + 692);
    LFS(0, R(30) + 688);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    LFS(2, R(30) + 684);
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    STFS(sp + 40, 1);
    int skip_51 = 0;
    int skip_52 = 0;
    int skip_53 = 0;
    int skip_54 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 5) == 0) {
            skip_51 = 1;
        }
        if (!skip_51) {
            if (CMPS(R(0), 2) == 0) {
                skip_52 = 1;
            }
            if (!skip_52) {
                if (CMPS(R(0), 3) == 0) {
                    skip_53 = 1;
                }
                if (!skip_53) {
                    skip_54 = 1;
                }
            }
        }
    }
    if (!skip_54) {
        if (!skip_53) {
            if (!skip_52) {
                if (!skip_51) {
                    LFS(0, R(30) + AC_POS);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 0)) {
                        skip_54 = 1;
                    }
                    if (!skip_54) {
                        STFS(R(30) + AC_POS, 2);
                        skip_54 = 1;
                    }
                }
                if (!skip_54) {
                    LFS(0, R(30) + AC_POS);
                    cr_fcmp(ctx, 0, F(0), F(2));
                    if (!CR_BIT(ctx, 1)) {
                        skip_54 = 1;
                    }
                    if (!skip_54) {
                        STFS(R(30) + AC_POS, 2);
                        skip_54 = 1;
                    }
                }
            }
            if (!skip_54) {
                LFS(0, R(30) + AC_POS + 8);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    skip_54 = 1;
                }
                if (!skip_54) {
                    STFS(R(30) + AC_POS + 8, 1);
                    skip_54 = 1;
                }
            }
        }
        if (!skip_54) {
            LFS(0, R(30) + AC_POS + 8);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                STFS(R(30) + AC_POS + 8, 1);
            }
        }
    }
    LFS(2, sp + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(1, sp + 36);
    LFS(0, sp + 40);
    STFS(R(30) + 472, 2);
    STFS(R(30) + 476, 1);
    STFS(R(30) + 480, 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    LFS(0, sp + 36);
    R(4) = 0x80940000u;
    LFS(1, F_0_D28);
    R(3) = R(30);
    STFS(R(30) + AC_POS + 4, 0);
    R(4) = 2;
    R(5) = -1;
    BL(0x808EC64Cu, hle_fn_2_17E2F0);
    R(3) = 0x80430000u;
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    R(4) = gm_u32(WM_MAP_P);
    R(3) = sp + 8;
    BL(0x808EC660u, hle_fn_80100200);
    LFS(3, sp + 8);
    LFS(0, R(30) + 684);
    LFS(1, sp + 16);
    LFS(2, sp + 12);
    cr_fcmp(ctx, 0, F(0), F(3));
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 692);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(30) + SP_POINT);
            R(3) = R(30);
            R(0) = gm_u32(R(30) + SP_NEXT_POINT);
            gm_set_u32(R(30) + SP_LAST_POINT, R(4));
            gm_set_u32(R(30) + SP_POINT, R(0));
            BL(0x808EC6E8u, hle_fn_2_1817D0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x808EC6F8u, hle_fn_2_17F150);
                return;
            }
            R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                BL(0x808EC710u, hle_fn_2_17F7F0);
                return;
            }
            R(3) = R(30);
            BL(0x808EC71Cu, hle_fn_2_1810B0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 676, (uint8_t)R(0));
            }
            R(3) = R(30);
            BL(0x808EC734u, hle_fn_2_17E640);
            return;
        }
    }
    R(5) = gm_u32(R(30) + SP_MDL_MNG);
    R(4) = R(30) + 172;
    R(3) = gm_u32(R(30) + SP_POINT);
    R(6) = gm_u32(R(5) + 4);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EC6ACu, hle_fn_2_19ED50);
    R(5) = (int16_t)ld16(base, (R(30) + 484));
    R(3) = R(30);
    R(4) = (int16_t)ld16(base, (R(30) + 486));
    R(0) = (int16_t)ld16(base, (R(30) + 488));
    st16(base, (R(30) + 490), R(5));
    st16(base, (R(30) + 492), R(4));
    st16(base, (R(30) + 494), R(0));
    BL(0x808EC6CCu, hle_fn_2_17FC60);
}

/* 0x808EC750: probably arrived at a point: the coin effects, the wait animation, the next (by use) */
static void pb_arrive(GM_CTX) {
    I2_FN(0x808EC750u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x808EC770u, hle_fn_2_17F6C0);
    R(3) = 0x80430000u;
    R(4) = R(31);
    R(6) = gm_u32(WM_PLAYER_P);
    R(3) = sp + 8;
    R(5) = sp + 20;
    R(6) = (int16_t)ld16(base, (R(6) + 258));
    BL(0x808EC78Cu, hle_fn_2_180AB0);
    LFS(0, sp + 8);
    R(0) = 0;
    STFS(R(31) + 684, 0);
    R(3) = R(31);
    LFS(0, sp + 12);
    STFS(R(31) + 688, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 692, 0);
    gm_set_u32(R(31) + 696, R(0));
    BL(0x808EC7B4u, hle_fn_2_180920);
    if (CMPS(R(3), 1) == 0) {
        R(0) = 10;
        gm_set_u32(R(31) + 696, R(0));
    }
    R(3) = R(31);
    BL(0x808EC7CCu, hle_fn_800FDC80);
    R(3) = R(31);
    BL(0x808EC7D4u, hle_fn_2_180920);
    gm_set_u32(R(31) + 700, R(3));
    R(0) = 8;
    R(3) = R(31);
    gm_set_u32(R(31) + SP_PROC, R(0));
    BL(0x808EC7E8u, hle_fn_800FDC80);
    R(0) = 1;
    gm_set_u8(R(31) + PL_WALKING, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x808EC7F8u, hle_fn_2_17E450);
    R(3) = 0x80940000u;
    LFS(0, F_0_D28);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_F, 0);
}

/* 0x808EC820: proc 8: wait for the lead (its proc 9 or 12) (by use) */
static void pb_proc8(GM_CTX) {
    I2_FN(0x808EC820u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808EC838u, hle_fn_2_180920);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 1;
    } else {
        R(3) = gm_u32(R(31) + PL_PREV);
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u8(R(3) + 292);
            if (CMPS(R(0), 0) != 0) break;
            R(3) = gm_u32(R(3) + 392);
        }
        R(0) = gm_u32(R(3) + 464);
        R(3) = 1;
        if (CMPS(R(0), 9) != 0) {
            if (CMPS(R(0), 12) != 0) {
                R(3) = 0;
            }
        }
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 696);
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 696, R(0));
    }
    R(0) = gm_u32(R(31) + 696);
    if (CMPS(R(0), 0) < 0) {
        R(4) = gm_u32(R(31) + SP_NEXT_POINT);
        R(3) = 642;
        BL(0x808EC8B0u, hle_fn_800F9BE0);
        LFS(0, R(3) + 172);
        R(5) = 0x80940000u;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        LFS(0, F_60);
        LFS(1, R(3) + 176);
        STFS(sp + 12, 1);
        FS(0, F(1) + F(0));
        LFS(1, R(3) + 180);
        R(3) = R(31);
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        BL(0x808EC8E4u, hle_fn_2_17ECC0);
    }
}

/* 0x808EC900: probably the landing: the wait animation, the footstep and sound (by use) */
static void pb_landSound(GM_CTX) {
    I2_FN(0x808EC900u);
    NV_R(31, R(3));
    BL(0x808EC918u, hle_fn_2_17E450);
    R(3) = 0x80430000u;
    R(5) = gm_u32(R(31) + 660);
    LFS(0, F_100_BC);
    R(4) = R(31) + 172;
    LFS(1, R(31) + AC_POS + 4);
    R(0) = (int16_t)ld16(base, (R(5) + 184));
    FS(0, F(1) - F(0));
    LFS(2, R(31) + AC_POS);
    LFS(1, R(31) + AC_POS + 8);
    gm_set_u32(R(31) + 696, R(0));
    R(5) = gm_u32(R(31) + SP_MDL_MNG);
    STFS(R(31) + 684, 2);
    R(3) = gm_u32(R(31) + SP_POINT);
    STFS(R(31) + 692, 1);
    STFS(R(31) + 688, 0);
    R(6) = gm_u32(R(5) + 4);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EC964u, hle_fn_2_19ED50);
    R(4) = gm_u32(R(31) + SP_MDL_MNG);
    R(3) = 0x80430000u;
    R(5) = 0x80940000u;
    R(3) = gm_u32(R(3) - 23940);
    R(6) = gm_u32(R(4) + 4);
    R(4) = 7;
    LFS(1, F_0_D28);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EC98Cu, hle_fn_80105060);
    R(0) = 9;
    gm_set_u32(R(31) + SP_PROC, R(0));
}

/* 0x808EC9B0: proc 9: the shrink into a course (the scale by the lead's + 664), then proc 12 (by use) */
static void pb_proc9(GM_CTX) {
    I2_FN(0x808EC9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 696);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 696, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80430000u;
        LFS(2, R(3) + 228);
        R(5) = gm_u32(WM_PLAYER_P);
        R(4) = R(3) + 684;
        LFS(1, R(3) + 224);
        LFS(4, R(5) + 664);
        LFS(0, R(3) + 220);
        FS(2, F(2) * F(4));
        R(5) = gm_u32(R(3) + 660);
        FS(3, F(1) * F(4));
        FS(0, F(0) * F(4));
        STFS(R(3) + 228, 2);
        STFS(R(3) + 220, 0);
        STFS(R(3) + 224, 3);
        R(3) = R(3) + 172;
        STFS(sp + 8, 0);
        LFS(1, R(5) + 192);
        STFS(sp + 12, 3);
        STFS(sp + 16, 2);
        BL(0x808ECA24u, hle_fn_80160D10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x808ECA34u, hle_fn_2_17FC30);
        }
    }
}

/* 0x808ECA50: probably (this, point, next, ?): the points (+ 500 / + 504 / + 508 / + 620) for the course entry, then pb_setState10 (by use) */
static void pb_setCourseIn(GM_CTX) {
    R(0) = gm_u32(R(3) + SP_POINT);
    gm_set_u32(R(3) + SP_LAST_POINT, R(0));
    gm_set_u32(R(3) + SP_POINT, R(4));
    gm_set_u32(R(3) + SP_NEXT_POINT, R(5));
    gm_set_u32(R(3) + 620, R(6));
    hle_fn_2_17F2C0(ctx, base); return;
}

/* 0x808ECA70: + 696 = 0, + 464 = 10, + 396 = 1 (by use) */
static void pb_setState10(GM_CTX) {
    R(5) = 0;
    R(4) = 10;
    R(0) = 1;
    gm_set_u32(R(3) + 696, R(5));
    gm_set_u32(R(3) + SP_PROC, R(4));
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(0));
}

/* 0x808ECA90: proc 10: wait for the lead's proc 3, then the turn (by use) */
static void pb_proc10(GM_CTX) {
    I2_FN(0x808ECA90u);
    NV_R(31, R(3));
    BL(0x808ECAA8u, hle_fn_2_180920);
    if (CMPS(R(3), 1) == 0) {
        R(0) = 1;
    } else {
        R(3) = gm_u32(R(31) + PL_PREV);
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u8(R(3) + 292);
            if (CMPS(R(0), 0) != 0) break;
            R(3) = gm_u32(R(3) + 392);
        }
        R(3) = gm_u32(R(3) + 464);
        R(0) = R(3) - 3;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 696);
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 696, R(0));
    }
    R(0) = gm_u32(R(31) + 696);
    if (CMPS(R(0), 0) < 0) {
        R(3) = R(31);
        BL(0x808ECB10u, hle_fn_2_17F380);
    }
}

/* 0x808ECB30: probably the turn towards the course's point, its sound (by use) */
static void pb_turnToCourse(GM_CTX) {
    I2_FN(0x808ECB30u);
    gptr sp = gm_frame_sp;
    R(0) = 1;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(30, R(3));
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(0));
    BL(0x808ECB5Cu, hle_fn_2_17E450);
    R(5) = gm_u32(R(30) + 660);
    R(3) = 0x80430000u;
    R(6) = gm_u32(R(30) + SP_MDL_MNG);
    R(4) = 7;
    R(0) = (int16_t)ld16(base, (R(5) + 184));
    gm_set_u32(R(30) + 696, R(0));
    LFS(1, R(31) + 144);
    R(6) = gm_u32(R(6) + 4);
    R(3) = gm_u32(R(3) - 23940);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808ECB8Cu, hle_fn_80105060);
    R(0) = gm_u32(R(30) + SP_WALK_KIND);
    R(3) = 0x80430000u;
    gm_set_u32(R(30) + 516, R(0));
    R(4) = gm_u32(R(30) + SP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    R(0) = gm_u32(R(3) + 13196);
    R(3) = R(3) + 0x60000u;
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808ECBBCu, hle_fn_800F3330);
    gm_set_u32(R(30) + SP_WALK_KIND, R(3));
    R(3) = 642;
    R(4) = gm_u32(R(30) + SP_POINT);
    BL(0x808ECBCCu, hle_fn_800F9BE0);
    LFS(6, R(3) + 172);
    R(0) = 11;
    LFS(4, R(3) + 180);
    LFS(5, R(3) + 176);
    LFS(2, R(31) + 168);
    STFS(R(30) + AC_SCALE, 2);
    R(3) = gm_u32(R(30) + 660);
    STFS(R(30) + AC_SCALE + 4, 2);
    LFS(0, R(31) + 392);
    STFS(R(30) + AC_SCALE + 8, 2);
    LFS(3, R(31) + 388);
    LFS(1, R(3) + 24);
    FS(3, F(5) + F(3));
    STFS(sp + 8, 6);
    FS(1, F(1) - F(2));
    STFS(R(30) + 684, 6);
    FS(0, F(1) / F(0));
    STFS(R(30) + 688, 3);
    STFS(R(30) + 692, 4);
    gm_set_u32(R(30) + SP_PROC, R(0));
    STFS(sp + 16, 4);
    STFS(sp + 12, 3);
    STFS(R(30) + 780, 0);
}

/* 0x808ECC40: proc 11: the grow out of a course (the scale + 780 each frame), then the ring buffer's next point (by use) */
static void pb_proc11(GM_CTX) {
    I2_FN(0x808ECC40u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 684;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_SCALE + 8);
    LFS(2, R(3) + 780);
    LFS(1, R(3) + AC_SCALE + 4);
    LFS(0, R(3) + AC_SCALE);
    FS(3, F(3) + F(2));
    FS(1, F(1) + F(2));
    R(5) = gm_u32(R(3) + 660);
    FS(0, F(0) + F(2));
    STFS(R(3) + AC_SCALE + 8, 3);
    STFS(R(3) + AC_SCALE, 0);
    STFS(R(3) + AC_SCALE + 4, 1);
    R(3) = R(3) + 172;
    LFS(1, R(5) + 192);
    BL(0x808ECC90u, hle_fn_80160D10);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = gm_u32(R(31) + 696);
        R(4) = gm_u32(R(4) - 24160);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        LFS(0, R(4) + 220);
        STFS(R(31) + AC_SCALE, 0);
        LFS(0, R(4) + 224);
        STFS(R(31) + AC_SCALE + 4, 0);
        LFS(0, R(4) + 228);
        STFS(R(31) + AC_SCALE + 8, 0);
        gm_set_u32(R(31) + 696, R(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31) + 532;
            BL(0x808ECCD0u, hle_fn_2_181F30);
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x808ECCDCu, hle_fn_2_17F710);
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x808ECCE8u, hle_fn_2_17ECC0);
        }
    }
}

/* 0x808ECD00: probably (this, from, to): the coin effect ("P_coin_1_00") between two points (by use) */
static void pb_coinEffect(GM_CTX) {
    I2_FN(0x808ECD00u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(3) = sp + 8;
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0x80430000u;
    gm_set_u32(sp + 24, R(0));
    R(4) = gm_u32(R(4) - 24180);
    gm_set_u32(sp + 32, R(0));
    R(5) = gm_u32(R(29) + 504);
    BL(0x808ECD44u, hle_fn_80100200);
    LFS(3, sp + 16);
    LFS(0, sp + 12);
    LFS(4, sp + 8);
    STFS(R(31) + 0, 4);
    STFS(R(31) + 4, 0);
    STFS(R(31) + 8, 3);
    R(0) = gm_u32(R(29) + 512);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 3) == 0) {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            R(4) = 0x80940000u;
            R(3) = 0x80940000u;
            { uint32_t ea_ = (R(4) - 12760); FU(2) = ld64(base, ea_); }
            R(3) = R(3) - 13128;
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            LFS(0, R(3) + 72);
            FS(1, F(1) - F(2));
            FS(0, F(1) * F(0));
            FS(0, F(3) + F(0));
            STFS(R(31) + 8, 0);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            R(4) = 0x80940000u;
            R(3) = 0x80940000u;
            { uint32_t ea_ = (R(4) - 12760); FU(2) = ld64(base, ea_); }
            R(3) = R(3) - 13128;
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            LFS(0, R(3) + 72);
            FS(1, F(1) - F(2));
            FS(0, F(1) * F(0));
            FS(0, F(4) + F(0));
            STFS(R(31) + 0, 0);
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            R(4) = 0x80940000u;
            R(3) = 0x80940000u;
            { uint32_t ea_ = (R(4) - 12760); FU(2) = ld64(base, ea_); }
            R(3) = R(3) - 13128;
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            LFS(0, R(3) + 72);
            FS(1, F(1) - F(2));
            FS(0, F(1) * F(0));
            FS(0, F(4) - F(0));
            STFS(R(31) + 0, 0);
            return;
        }
        return;
    }
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    { uint32_t ea_ = (R(4) - 12760); FU(2) = ld64(base, ea_); }
    R(3) = R(3) - 13128;
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    LFS(0, R(3) + 72);
    FS(1, F(1) - F(2));
    FS(0, F(1) * F(0));
    FS(0, F(3) - F(0));
    STFS(R(31) + 8, 0);
}

/* 0x808ECE70: probably the coin effect to the next point, if a player (by use) */
static void pb_coinEffectNext(GM_CTX) {
    I2_FN(0x808ECE70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x808ECE94u, hle_fn_2_180920);
    R(5) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x808ECEA4u, hle_fn_2_17F550);
}

/* 0x808ECEC0: (out, this): the position on the way to the current point (by use) */
static void pb_moveToPoint(GM_CTX) {
    I2_FN(0x808ECEC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) - 24180);
    R(5) = gm_u32(R(31) + 500);
    BL(0x808ECEF0u, hle_fn_80100200);
    LFS(1, sp + 16);
    LFS(0, sp + 12);
    LFS(2, sp + 8);
    STFS(R(30) + 0, 2);
    STFS(R(30) + 4, 0);
    STFS(R(30) + 8, 1);
    R(0) = gm_u32(R(31) + 512);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(31) + 660);
            LFS(0, R(3) + 188);
            FS(0, F(1) - F(0));
            STFS(R(30) + 8, 0);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            R(3) = gm_u32(R(31) + 660);
            LFS(0, R(3) + 188);
            FS(0, F(2) - F(0));
            STFS(R(30) + 0, 0);
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = gm_u32(R(31) + 660);
            LFS(0, R(3) + 188);
            FS(0, F(2) + F(0));
            STFS(R(30) + 0, 0);
            return;
        }
        return;
    }
    R(3) = gm_u32(R(31) + 660);
    LFS(0, R(3) + 188);
    FS(0, F(1) + F(0));
    STFS(R(30) + 8, 0);
}

/* 0x808ECFA0: proc 4: the walk along the lead's route (daWmPlayer_c + 556 / + 560) set (by use) */
static void pb_startRouteWalk(GM_CTX) {
    I2_FN(0x808ECFA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 4;
    NV_R(29, R(3));
    gm_set_u32(R(3) + SP_PROC, R(0));
    R(3) = gm_u32(WM_PLAYER_P);
    NV_R(31, gm_u32(R(3) + 560));
    NV_R(30, gm_u32(R(3) + 556));
    if (CMPS(R(31), 0) >= 0) {
        R(4) = 0x80430000u;
        R(3) = 0x10000u;
        R(6) = gm_u32(WM_MAP_P);
        R(0) = R(3) + 25880;
        R(4) = R(31);
        R(5) = 2048;
        R(3) = gm_u32(R(6) + 13196);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(6) + R(0);
        R(3) = R(3) + 13204;
        BL(0x808ED008u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, R(31));
        }
    }
    R(3) = 0x80430000u;
    R(5) = R(30);
    R(4) = gm_u32(WM_MAP_P);
    R(3) = sp + 32;
    BL(0x808ED028u, hle_fn_80100200);
    LFS(0, sp + 40);
    R(6) = 0x80430000u;
    LFS(1, sp + 36);
    R(4) = R(29);
    LFS(2, sp + 32);
    R(3) = sp + 8;
    STFS(sp + 20, 2);
    R(5) = sp + 20;
    R(6) = gm_u32(R(6) - 24160);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(6) = (int16_t)ld16(base, (R(6) + 258));
    BL(0x808ED05Cu, hle_fn_2_180AB0);
    LFS(0, sp + 8);
    R(0) = 0;
    STFS(R(29) + 664, 0);
    LFS(0, sp + 12);
    STFS(R(29) + 668, 0);
    LFS(0, sp + 16);
    STFS(R(29) + 672, 0);
    gm_set_u8(R(29) + 676, (uint8_t)R(0));
    gm_set_u8(R(29) + 524, (uint8_t)R(0));
}

/* 0x808ED0A0: proc 4: the walk along the lead's route, the turns (by use) */
static void pb_proc4(GM_CTX) {
    I2_FN(0x808ED0A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(30, R(3));
    LFS(0, R(3) + 672);
    LFS(1, R(3) + 668);
    LFS(2, R(3) + 664);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x808ED0DCu, hle_fn_2_1810B0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(30) + SP_POINT);
        R(3) = R(30);
        R(0) = gm_u32(R(30) + SP_NEXT_POINT);
        gm_set_u32(R(30) + SP_LAST_POINT, R(4));
        gm_set_u32(R(30) + SP_POINT, R(0));
        BL(0x808ED0FCu, hle_fn_2_17FEF0);
        return;
    }
    LFS(0, sp + 8);
    STFS(R(30) + 472, 0);
    R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
    LFS(0, sp + 12);
    STFS(R(30) + 476, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, sp + 16);
    STFS(R(30) + 480, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + SP_POINT);
        R(3) = R(30);
        R(0) = gm_u32(R(30) + SP_NEXT_POINT);
        gm_set_u32(R(30) + SP_LAST_POINT, R(4));
        gm_set_u32(R(30) + SP_POINT, R(0));
        BL(0x808ED13Cu, hle_fn_2_17E640);
        return;
    }
    LFS(1, R(31) + 408);
    R(3) = R(30) + 172;
    LFS(2, R(31) + 412);
    R(4) = sp + 8;
    LFS(3, R(31) + 148);
    BL(0x808ED158u, hle_fn_80160AE0);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    LFS(0, R(31) + 416);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + SP_POINT);
        R(3) = R(30);
        R(0) = gm_u32(R(30) + SP_NEXT_POINT);
        gm_set_u32(R(30) + SP_LAST_POINT, R(4));
        gm_set_u32(R(30) + SP_POINT, R(0));
        BL(0x808ED190u, hle_fn_2_17E560);
    }
}

/* 0x808ED1B0: + 524 = 1, the walk's animation, proc 5 (by use) */
static void pb_startCatchUp(GM_CTX) {
    I2_FN(0x808ED1B0u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 524, (uint8_t)R(0));
    BL(0x808ED1D0u, hle_fn_2_1806C0);
    R(0) = 5;
    gm_set_u32(R(31) + SP_PROC, R(0));
}

/* 0x808ED1F0: proc 5: catch up with the lead - towards its position, the distance (by use) */
static void pb_proc5(GM_CTX) {
    I2_FN(0x808ED1F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(29, R(3));
    NV_R(30, gm_u32(WM_MAP_P));
    R(5) = gm_u32(R(3) + SP_POINT);
    R(3) = sp + 56;
    R(4) = R(30);
    BL(0x808ED22Cu, hle_fn_80100200);
    LFS(0, sp + 64);
    R(3) = R(29) + 172;
    LFS(1, sp + 60);
    R(4) = sp + 92;
    LFS(4, sp + 56);
    STFS(sp + 96, 1);
    LFS(1, R(31) + 420);
    STFS(sp + 100, 0);
    LFS(2, R(31) + 352);
    STFS(sp + 92, 4);
    LFS(3, R(31) + 156);
    STFS(R(29) + 472, 4);
    LFS(4, R(29) + AC_POS + 8);
    LFS(0, sp + 96);
    STFS(R(29) + 476, 0);
    LFS(5, R(29) + AC_POS + 4);
    LFS(0, sp + 100);
    LFS(6, R(29) + AC_POS);
    STFS(R(29) + 480, 0);
    STFS(sp + 80, 6);
    STFS(sp + 84, 5);
    STFS(sp + 88, 4);
    BL(0x808ED288u, hle_fn_80160AE0);
    LFS(1, R(29) + AC_POS + 8);
    R(3) = R(29);
    LFS(0, sp + 88);
    R(4) = sp + 44;
    LFS(3, R(29) + AC_POS + 4);
    FS(4, F(1) - F(0));
    LFS(2, sp + 84);
    LFS(1, R(29) + AC_POS);
    LFS(0, sp + 80);
    FS(2, F(3) - F(2));
    STFS(sp + 52, 4);
    FS(0, F(1) - F(0));
    STFS(sp + 48, 2);
    STFS(sp + 44, 0);
    BL(0x808ED2C4u, hle_fn_800F6410);
    LFS(1, R(29) + AC_POS + 8);
    R(3) = sp + 68;
    LFS(2, R(29) + AC_POS);
    R(4) = sp + 92;
    LFS(0, R(31) + 144);
    STFS(sp + 68, 2);
    STFS(sp + 76, 1);
    STFS(sp + 72, 0);
    STFS(sp + 96, 0);
    BL(0x808ED2ECu, fn_801C1650);
    BL(0x808ED2F0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, R(31) + 408);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        FU(1) = FU(1) & ~0x8000000000000000ull;
        LFS(0, R(31) + 416);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(0) = gm_u32(R(29) + 620);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(5) = gm_u32(R(29) + SP_NEXT_POINT);
            R(4) = R(30);
            R(3) = sp + 32;
            BL(0x808ED358u, hle_fn_80100200);
            LFS(0, sp + 40);
            R(3) = R(29);
            LFS(1, sp + 36);
            R(4) = sp + 20;
            LFS(2, sp + 32);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x808ED37Cu, hle_fn_2_17ECC0);
            R(0) = 3;
            gm_set_u32(R(29) + 620, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(5) = gm_u32(R(29) + SP_POINT);
            R(4) = R(29);
            R(0) = gm_u32(R(29) + SP_NEXT_POINT);
            R(3) = sp + 8;
            gm_set_u32(R(29) + SP_LAST_POINT, R(5));
            gm_set_u32(R(29) + SP_POINT, R(0));
            BL(0x808ED39Cu, hle_fn_2_180A90);
            LFS(0, sp + 8);
            STFS(R(29) + AC_POS, 0);
            LFS(0, sp + 12);
            STFS(R(29) + AC_POS + 4, 0);
            LFS(0, sp + 16);
            STFS(R(29) + AC_POS + 8, 0);
            R(0) = 3;
            gm_set_u32(R(29) + 620, R(0));
            return;
        }
        R(0) = 3;
        gm_set_u32(R(29) + 620, R(0));
        return;
    }
    R(3) = R(29);
    BL(0x808ED344u, hle_fn_2_17E8B0);
    R(0) = 3;
    gm_set_u32(R(29) + 620, R(0));
}

/* 0x808ED3E0: + 464 = 12, + 396 = 0 (by use) */
static void pb_setState12(GM_CTX) {
    R(4) = 12;
    R(0) = 0;
    gm_set_u32(R(3) + SP_PROC, R(4));
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(0));
}

/* 0x808ED400: proc 12 (empty: in a course) (by use) */
static void pb_proc12(GM_CTX) {
    return;
}

/* 0x808ED410: the walk's direction and speed (by use) */
static void pb_setWalkSpeed(GM_CTX) {
    I2_FN(0x808ED410u);
    NV_R(31, R(3));
    BL(0x808ED428u, hle_fn_2_180590);
    R(3) = R(31);
    BL(0x808ED430u, hle_fn_2_1803F0);
    R(3) = 6;
    R(0) = -1;
    gm_set_u32(R(31) + SP_PROC, R(3));
    gm_set_u32(R(31) + 724, R(0));
}

/* 0x808ED460: probably proc 6: the walk on the route with the lead's trail, the turns at the points (by use) */
static void pb_proc6(GM_CTX) {
    I2_FN(0x808ED460u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = sp + 92;
    NV_R(31, gm_u32(WM_MAP_P));
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    R(4) = R(31);
    BL(0x808ED498u, hle_fn_80100200);
    LFS(0, sp + 100);
    R(3) = R(30);
    LFS(1, sp + 96);
    LFS(2, sp + 92);
    STFS(sp + 152, 2);
    STFS(sp + 156, 1);
    STFS(sp + 160, 0);
    BL(0x808ED4B8u, hle_fn_2_180E80);
    R(3) = R(30);
    BL(0x808ED4C0u, hle_fn_8006CC00);
    R(3) = R(30);
    BL(0x808ED4C8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x808ED4D0u, hle_fn_2_181090);
    R(5) = gm_u32(R(30) + SP_NEXT_POINT);
    R(4) = R(31);
    R(3) = sp + 80;
    BL(0x808ED4E0u, hle_fn_80100200);
    LFS(0, sp + 88);
    R(4) = R(31);
    LFS(1, sp + 84);
    R(3) = sp + 68;
    LFS(2, sp + 80);
    STFS(sp + 140, 2);
    STFS(sp + 144, 1);
    STFS(sp + 148, 0);
    R(5) = gm_u32(R(30) + SP_POINT);
    BL(0x808ED508u, hle_fn_80100200);
    LFS(0, sp + 76);
    R(3) = R(30);
    LFS(1, sp + 72);
    R(4) = sp + 128;
    LFS(2, sp + 68);
    R(5) = sp + 140;
    STFS(sp + 128, 2);
    STFS(sp + 132, 1);
    STFS(sp + 136, 0);
    R(6) = gm_u32(R(30) + SP_WALK_KIND);
    BL(0x808ED534u, hle_fn_800F6CD0);
    LFS(1, R(30) + AC_POS + 8);
    R(3) = sp + 56;
    LFS(0, sp + 160);
    LFS(3, R(30) + AC_POS + 4);
    FS(4, F(1) - F(0));
    LFS(2, sp + 156);
    LFS(1, R(30) + AC_POS);
    LFS(0, sp + 152);
    FS(2, F(3) - F(2));
    STFS(sp + 64, 4);
    FS(0, F(1) - F(0));
    STFS(sp + 60, 2);
    STFS(sp + 56, 0);
    BL(0x808ED56Cu, PSVECMag_801C14C0);
    FU(31) = FU(1);
    R(3) = R(30);
    BL(0x808ED578u, hle_fn_2_1811C0);
    cr_fcmp(ctx, 0, F(31), F(1));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x808ED590u, hle_fn_2_1810B0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u32(R(30) + SP_POINT);
                R(3) = R(30);
                R(0) = gm_u32(R(30) + SP_NEXT_POINT);
                gm_set_u32(R(30) + SP_LAST_POINT, R(4));
                gm_set_u32(R(30) + SP_POINT, R(0));
                BL(0x808ED5BCu, hle_fn_2_17FEF0);
                return;
            }
        }
    }
    R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x808ED5D4u, hle_fn_2_181890);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x808ED5E4u, hle_fn_2_17F7F0);
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(2, R(30) + AC_POS + 8);
    LFS(0, F_0_D28);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS);
    R(4) = sp + 152;
    LFS(4, sp + 160);
    LFS(3, sp + 152);
    STFS(sp + 116, 1);
    R(5) = gm_u32(R(30) + SP_WALK_KIND);
    STFS(sp + 36, 0);
    STFS(sp + 52, 2);
    STFS(sp + 104, 3);
    STFS(sp + 12, 0);
    STFS(sp + 28, 4);
    BL(0x808ED628u, hle_fn_800FDB30);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 152);
        STFS(R(30) + AC_POS, 0);
        R(0) = gm_u32(R(30) + SP_TRAIL + NT_COUNT);
        LFS(0, sp + 156);
        STFS(R(30) + AC_POS + 4, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(3) = gm_u32(R(30) + SP_POINT);
        LFS(0, sp + 160);
        R(0) = gm_u32(R(30) + SP_NEXT_POINT);
        STFS(R(30) + AC_POS + 8, 0);
        gm_set_u32(R(30) + SP_LAST_POINT, R(3));
        gm_set_u32(R(30) + SP_POINT, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x808ED66Cu, hle_fn_2_17E640);
        } else {
            R(3) = R(30);
            BL(0x808ED678u, hle_fn_2_17F7F0);
        }
    }
}

/* 0x808ED6A0: the next point from the trail: its position, the direction, the walk animation (by use) */
static void pb_followTo(GM_CTX) {
    I2_FN(0x808ED6A0u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    NV_R(31, R(3));
    NV_R(29, 0x80430000u);
    NV_R(28, gm_u32(WM_PLAYER_P));
    R(0) = gm_u32(R(3) + SP_WALK_KIND);
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(4));
    gm_set_u32(R(3) + 516, R(0));
    R(3) = R(28);
    BL(0x808ED6E0u, hle_fn_2_19A2C0);
    R(0) = 0;
    gm_set_u32(R(31) + SP_WALK_KIND, R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 524, (uint8_t)R(0));
    gm_set_u8(R(31) + 676, (uint8_t)R(0));
    R(4) = gm_u32(R(29) - 24160);
    R(0) = (int16_t)ld16(base, (R(4) + 258));
    st16(base, (R(31) + 486), R(0));
    BL(0x808ED704u, hle_fn_2_1803F0);
    NV_R(30, 0x80940000u);
    R(3) = R(31);
    LFS(1, F_0_D28);
    R(4) = 2;
    R(5) = -1;
    BL(0x808ED71Cu, hle_fn_2_17E2F0);
    R(0) = 7;
    gm_set_u32(R(31) + SP_PROC, R(0));
    R(4) = 0x80430000u;
    R(3) = 0x10000u;
    R(6) = gm_u32(R(29) - 24160);
    R(0) = R(3) + 25880;
    R(7) = gm_u32(WM_MAP_P);
    R(5) = 2048;
    LFS(0, R(6) + 180);
    LFS(1, R(6) + 176);
    LFS(2, R(6) + 172);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    LFS(0, R(31) + AC_POS + 8);
    LFS(1, R(31) + AC_POS + 4);
    LFS(2, R(31) + AC_POS);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    LFS(0, R(28) + 180);
    LFS(1, R(28) + 176);
    LFS(2, R(28) + 172);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(3) = gm_u32(R(7) + 13196);
    R(4) = gm_u32(R(31) + SP_POINT);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(7) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808ED79Cu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) - 13016);
        STFS(sp + 48, 0);
        STFS(R(31) + AC_POS + 4, 0);
        STFS(sp + 24, 0);
    }
    R(3) = 0x80430000u;
    R(4) = R(31);
    R(6) = gm_u32(WM_PLAYER_P);
    R(3) = sp + 8;
    R(5) = sp + 44;
    R(6) = (int16_t)ld16(base, (R(6) + 258));
    BL(0x808ED7D0u, hle_fn_2_180AB0);
    R(3) = R(31);
    R(4) = sp + 32;
    R(5) = sp + 20;
    R(6) = sp + 8;
    BL(0x808ED7E4u, hle_fn_2_1812D0);
    R(3) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_D28);
    gm_set_u8(R(31) + 644, (uint8_t)R(0));
    STFS(R(31) + 708, 0);
}

/* 0x808ED820: probably proc 7: the walk to the lead's follow position (the distance, the direction) (by use) */
static void pb_proc7(GM_CTX) {
    I2_FN(0x808ED820u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(29, 0x80940000u);
    NV_R(29, R(29) - 13160);
    NV_R(28, gm_u32(WM_PLAYER_P));
    BL(0x808ED85Cu, hle_fn_2_1810B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x808ED86Cu, hle_fn_2_17FEF0);
        return;
    }
    R(0) = gm_u32(R(31) + SP_TRAIL + NT_COUNT);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x808ED884u, hle_fn_2_17E640);
        return;
    }
    R(3) = gm_u8(R(31) + 644);
    R(4) = gm_u32(R(31) + 656);
    R(0) = R(3) + 1;
    LFS(0, R(31) + AC_POS + 8);
    R(3) = R(0) & 0xFFu;
    LFS(1, R(31) + AC_POS + 4);
    LFS(2, R(31) + AC_POS);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(4));
    STFS(sp + 212, 2);
    NV_R(30, R(4) - 1);
    STFS(sp + 36, 1);
    STFS(sp + 52, 0);
    gm_set_u8(R(31) + 644, (uint8_t)R(0));
    if (CR_BIT(ctx, 0)) {
        NV_R(30, R(3));
    }
    R(3) = R(29) + 32;
    R(4) = gm_u32(R(31) + 652);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 100);
    R(4) = gm_u32(R(4) + R(0));
    LFS(1, R(29) + 148);
    LFS(2, R(4) + 8);
    LFS(3, R(4) + 4);
    FS(7, F(1) - F(0));
    LFS(4, R(31) + AC_POS + 8);
    FS(10, F(2) * F(0));
    LFS(5, R(31) + AC_POS + 4);
    FS(11, F(3) * F(0));
    LFS(1, R(4) + 0);
    FS(8, F(4) * F(7));
    LFS(6, R(31) + AC_POS);
    FS(9, F(5) * F(7));
    R(3) = gm_u8(R(31) + 644);
    FS(7, F(6) * F(7));
    R(0) = gm_u32(R(31) + 656);
    FS(0, F(1) * F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    FS(12, F(8) + F(10));
    STFS(sp + 200, 1);
    FS(13, F(9) + F(11));
    FS(31, F(7) + F(0));
    STFS(sp + 204, 3);
    STFS(sp + 208, 2);
    STFS(sp + 188, 6);
    STFS(sp + 12, 5);
    STFS(sp + 28, 4);
    STFS(sp + 152, 7);
    STFS(sp + 156, 9);
    STFS(sp + 160, 8);
    STFS(sp + 140, 0);
    STFS(sp + 144, 11);
    STFS(sp + 148, 10);
    STFS(sp + 128, 31);
    STFS(sp + 132, 13);
    STFS(sp + 136, 12);
    STFS(R(31) + AC_POS, 31);
    STFS(R(31) + AC_POS + 4, 13);
    STFS(R(31) + AC_POS + 8, 12);
    if (!CR_BIT(ctx, 0)) {
        LFS(0, R(28) + 180);
        R(3) = R(28);
        LFS(1, R(28) + 176);
        LFS(2, R(28) + 172);
        STFS(sp + 176, 2);
        STFS(sp + 180, 1);
        STFS(sp + 184, 0);
        BL(0x808ED994u, hle_fn_2_19A2C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
        int skip_55 = 0;
        int skip_56 = 0;
        int skip_57 = 0;
        int skip_58 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 5) == 0) {
                skip_55 = 1;
            }
            if (!skip_55) {
                if (CMPS(R(3), 2) == 0) {
                    skip_56 = 1;
                }
                if (!skip_56) {
                    if (CMPS(R(3), 3) == 0) {
                        skip_57 = 1;
                    }
                    if (!skip_57) {
                        skip_58 = 1;
                    }
                }
            }
        }
        if (!skip_58) {
            if (!skip_57) {
                if (!skip_56) {
                    if (!skip_55) {
                        LFS(1, sp + 176);
                        LFS(0, R(29) + 148);
                        FS(0, F(1) - F(0));
                        STFS(sp + 176, 0);
                        skip_58 = 1;
                    }
                    if (!skip_58) {
                        LFS(1, sp + 176);
                        LFS(0, R(29) + 148);
                        FS(0, F(1) + F(0));
                        STFS(sp + 176, 0);
                        skip_58 = 1;
                    }
                }
                if (!skip_58) {
                    LFS(1, sp + 184);
                    LFS(0, R(29) + 148);
                    FS(0, F(1) + F(0));
                    STFS(sp + 184, 0);
                    skip_58 = 1;
                }
            }
            if (!skip_58) {
                LFS(1, sp + 184);
                LFS(0, R(29) + 184);
                FS(0, F(1) - F(0));
                STFS(sp + 184, 0);
            }
        }
        R(4) = gm_u8(R(31) + 644);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 224, R(0));
        R(3) = R(31);
        R(0) = R(4) - R(30);
        LFS(3, R(31) + AC_POS + 8);
        R(0) = R(0) ^ 0x80000000u;
        LFS(1, sp + 184);
        gm_set_u32(sp + 228, R(0));
        R(4) = sp + 80;
        FS(6, F(1) - F(3));
        LFS(4, R(31) + AC_POS + 4);
        LFS(0, sp + 180);
        LFS(5, R(31) + AC_POS);
        FS(7, F(0) - F(4));
        LFS(2, sp + 176);
        { uint32_t ea_ = (R(29) + 400); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 224; FU(0) = ld64(base, ea_); }
        FS(2, F(2) - F(5));
        LFS(9, R(29) + 408);
        FS(0, F(0) - F(1));
        STFS(sp + 120, 7);
        STFS(sp + 124, 6);
        FS(8, F(6) * F(0));
        FS(1, F(7) * F(0));
        STFS(sp + 116, 2);
        FS(0, F(2) * F(0));
        FS(6, F(8) * F(9));
        STFS(sp + 108, 1);
        FS(7, F(1) * F(9));
        FS(9, F(0) * F(9));
        STFS(sp + 104, 0);
        FS(0, F(3) + F(6));
        FS(1, F(4) + F(7));
        STFS(sp + 112, 8);
        FS(2, F(5) + F(9));
        FS(3, F(0) - F(3));
        STFS(sp + 92, 9);
        FS(4, F(1) - F(4));
        FS(5, F(2) - F(5));
        STFS(sp + 96, 7);
        STFS(sp + 100, 6);
        STFS(sp + 164, 2);
        STFS(sp + 168, 1);
        STFS(sp + 172, 0);
        STFS(sp + 80, 5);
        STFS(sp + 84, 4);
        STFS(sp + 88, 3);
        BL(0x808EDAC8u, hle_fn_800F6410);
    } else {
        FS(0, F(2) - F(12));
        R(3) = R(31);
        FS(2, F(3) - F(13));
        R(4) = sp + 68;
        FS(1, F(1) - F(31));
        STFS(sp + 76, 0);
        STFS(sp + 68, 1);
        STFS(sp + 72, 2);
        BL(0x808EDAF0u, hle_fn_800F6410);
    }
    LFS(1, R(31) + AC_POS + 8);
    R(3) = sp + 56;
    LFS(0, sp + 208);
    NV_R(28, 0);
    LFS(3, R(31) + AC_POS + 4);
    FS(4, F(1) - F(0));
    LFS(2, sp + 204);
    LFS(1, R(31) + AC_POS);
    LFS(0, sp + 200);
    FS(2, F(3) - F(2));
    STFS(sp + 64, 4);
    FS(0, F(1) - F(0));
    STFS(sp + 60, 2);
    STFS(sp + 56, 0);
    BL(0x808EDB2Cu, PSVECMag_801C14C0);
    R(3) = R(29) + 32;
    LFS(0, R(3) + 92);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u8(R(31) + 644);
        R(0) = gm_u32(R(31) + 656);
        if (CMPS(R(3), R(0)) >= 0) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        LFS(2, sp + 200);
        R(3) = R(31);
        LFS(1, sp + 204);
        LFS(0, sp + 208);
        STFS(R(31) + AC_POS, 2);
        STFS(R(31) + AC_POS + 4, 1);
        STFS(R(31) + AC_POS + 8, 0);
        BL(0x808EDB78u, hle_fn_2_17E560);
    }
}

/* 0x808EDBA0: the walk speed by the walk kind (+ 512) (by use) */
static void pb_walkSpeed(GM_CTX) {
    R(4) = gm_u32(R(3) + SP_WALK_KIND);
    R(7) = 0x80940000u;
    R(7) = R(7) - 13160;
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x3u) > 0) {
        if (CMPS(R(4), 0) != 0) {
            if (CMPS(R(4), 1) == 0) {
                R(4) = 0x80430000u;
                LFS(2, R(7) + 144);
                LFS(1, R(7) + 428);
                LFS(0, F_7);
                STFS(R(3) + 268, 2);
                FS(0, F(1) * F(0));
                STFS(R(3) + 276, 2);
                STFS(R(3) + 236, 0);
                STFS(R(3) + 280, 0);
                return;
            }
            return;
        }
        R(4) = 0x80430000u;
        LFS(2, R(7) + 144);
        LFS(1, R(7) + 424);
        LFS(0, F_7);
        STFS(R(3) + 268, 2);
        FS(0, F(1) * F(0));
        STFS(R(3) + 276, 2);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 280, 2);
        return;
    }
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(3, F_7);
    LFS(2, F_M7);
    LFS(1, R(7) + 144);
    LFS(0, F_M20);
    STFS(R(3) + 268, 3);
    STFS(R(3) + 276, 2);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 280, 0);
}

/* 0x808EDC50: probably the vertical speed by the walk kind (+ 512), the climb sound (by use) */
static void pb_walkSpeedY(GM_CTX) {
    R(4) = gm_u32(R(3) + SP_WALK_KIND);
    R(0) = R(4) - 2;
    if (CMPU(R(0), 0x3u) > 0) {
        if (CMPS(R(4), 0) != 0) {
            if (CMPS(R(4), 1) == 0) {
                LFS(0, R(3) + 236);
                R(4) = 0x80940000u;
                LFS(2, F_0_D28);
                FS(0, F(1) * F(0));
                STFS(R(3) + 268, 2);
                STFS(R(3) + 276, 2);
                STFS(R(3) + 236, 0);
                STFS(R(3) + 280, 0);
                return;
            }
            return;
        }
        LFS(0, R(3) + 236);
        R(4) = 0x80940000u;
        LFS(2, F_0_D28);
        FS(0, F(1) * F(0));
        STFS(R(3) + 268, 2);
        STFS(R(3) + 276, 2);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 280, 2);
        return;
    }
    R(0) = gm_u32(R(3) + 680);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    int skip_59 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80940000u;
        R(4) = R(4) - 13128;
        LFS(0, R(4) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) skip_59 = 1;
    }
    int skip_60 = 0;
    if (!skip_59) {
        if (CMPS(R(0), 1) != 0) {
            skip_60 = 1;
        }
        if (!skip_60) {
            R(4) = 0x80940000u;
            R(4) = R(4) - 13128;
            LFS(0, R(4) + 68);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 2)) {
                skip_60 = 1;
            }
        }
    }
    if (!skip_60) {
        R(4) = 0x80430000u;
        LFS(0, F_7);
        STFS(R(3) + 268, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(0, F_7);
        FS(0, F(0) * F(1));
        STFS(R(3) + 268, 0);
    }
    R(6) = 0x80430000u;
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(2, F_M7);
    LFS(1, F_0_D28);
    LFS(0, F_M20);
    STFS(R(3) + 276, 2);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 280, 0);
}

/* 0x808EDD40: the direction to the next point (+ 144 / + 148 / + 184) (by use) */
static void pb_faceNextPoint(GM_CTX) {
    I2_FN(0x808EDD40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(29, R(3));
    NV_R(30, gm_u32(WM_MAP_P));
    R(5) = gm_u32(R(3) + SP_POINT);
    R(3) = sp + 56;
    R(4) = R(30);
    BL(0x808EDD7Cu, hle_fn_80100200);
    LFS(0, sp + 64);
    R(4) = R(30);
    LFS(1, sp + 60);
    R(3) = sp + 44;
    LFS(2, sp + 56);
    STFS(sp + 80, 2);
    R(5) = gm_u32(R(29) + SP_NEXT_POINT);
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    BL(0x808EDDA4u, hle_fn_80100200);
    R(0) = gm_u32(R(29) + 728);
    LFS(3, sp + 52);
    LFS(4, sp + 48);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
    LFS(5, sp + 44);
    STFS(sp + 68, 5);
    STFS(sp + 72, 4);
    STFS(sp + 76, 3);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 144);
        R(3) = R(29);
        LFS(1, R(31) + 184);
        R(4) = sp + 32;
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        STFS(sp + 40, 0);
        BL(0x808EDDE8u, hle_fn_800F6410);
        return;
    }
    if (CMPS(R(0), 22) == 0) {
        LFS(0, R(31) + 144);
        R(3) = R(29);
        LFS(1, R(31) + 148);
        R(4) = sp + 20;
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 0);
        BL(0x808EDE14u, hle_fn_800F6410);
        return;
    }
    LFS(2, sp + 88);
    R(3) = R(29);
    LFS(1, sp + 84);
    R(4) = sp + 8;
    LFS(0, sp + 80);
    FS(2, F(3) - F(2));
    FS(1, F(4) - F(1));
    FS(0, F(5) - F(0));
    STFS(sp + 16, 2);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x808EDE48u, hle_fn_800F6410);
}

/* 0x808EDE70: the walk animation by the link's action (water, climbing ..), the effects (by use) */
static void pb_setWalkAnm(GM_CTX) {
    I2_FN(0x808EDE70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + SP_WALK_KIND);
    NV_R(27, gm_u32(WM_MAP_P));
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + SP_POINT);
    R(3) = R(27);
    BL(0x808EDEA0u, hle_fn_2_174F10);
    R(0) = ((int32_t)R(3) * 12);
    R(4) = gm_u32(R(30) + 660);
    NV_R(31, R(3));
    R(4) = R(4) + R(0);
    NV_R(28, gm_u32(R(4) + 664));
    BL(0x808EDEB8u, hle_fn_80100F70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_61 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_61 = 1;
    }
    int skip_62 = 0;
    if (!skip_61) {
        R(5) = gm_u32(R(30) + SP_POINT);
        R(4) = R(27);
        R(3) = sp + 20;
        BL(0x808EDED0u, hle_fn_80100200);
        LFS(0, sp + 28);
        R(4) = R(27);
        LFS(1, sp + 24);
        R(3) = sp + 8;
        LFS(2, sp + 20);
        STFS(sp + 44, 2);
        R(5) = gm_u32(R(30) + SP_NEXT_POINT);
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
        BL(0x808EDEF8u, hle_fn_80100200);
        LFS(2, sp + 12);
        LFS(0, sp + 48);
        LFS(1, sp + 16);
        LFS(3, sp + 8);
        cr_fcmp(ctx, 0, F(0), F(2));
        STFS(sp + 32, 3);
        STFS(sp + 36, 2);
        STFS(sp + 40, 1);
        if (!CR_BIT(ctx, 1)) {
            skip_62 = 1;
        }
        if (!skip_62) {
            R(3) = gm_u32(R(30) + SP_MDL_MNG);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u8(R(3) + 338);
            if (CMPU(R(0), 0x5u) == 0) {
                NV_R(28, 139);
                skip_62 = 1;
            }
            if (!skip_62) {
                NV_R(28, 22);
                skip_62 = 1;
            }
        }
    }
    if (!skip_62) {
        if (CMPS(R(31), 14) == 0) {
            R(3) = 0x80430000u;
            NV_R(31, 4);
            R(3) = gm_u32(R(3) - 24708);
            R(0) = gm_u8(R(3) + 896);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 2);
            }
            R(0) = ((int32_t)R(31) * 12);
            R(3) = gm_u32(R(30) + 660);
            R(3) = R(3) + R(0);
            NV_R(28, gm_u32(R(3) + 664));
        }
    }
    R(3) = gm_u32(R(30) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    NV_R(27, gm_u32(R(3) + 340));
    cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(27));
    int skip_63 = 0;
    if (CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            skip_63 = 1;
        }
        if (!skip_63) {
            R(3) = R(3) + 40;
            BL(0x808EDF94u, hle_getUpdateRate__Q23m3d6banm_cFv);
            R(0) = ((int32_t)R(27) * 12);
            R(3) = gm_u32(R(30) + 660);
            R(3) = R(3) + R(0);
            LFS(0, R(3) + 668);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                skip_63 = 1;
            }
        }
    }
    if (!skip_63) {
        R(4) = 0x80940000u;
        R(3) = R(30);
        LFS(1, F_0_D28);
        R(4) = R(31);
        R(5) = R(28);
        BL(0x808EDFC4u, hle_fn_2_17E2F0);
    }
    R(3) = R(30);
    BL(0x808EDFCCu, hle_fn_800FDC80);
    if (CMPS(R(31), 6) == 0) {
        R(3) = gm_u32(R(30) + SP_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EDFECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, 0x80430000u);
        R(5) = R(3);
        R(6) = 0x80980000u;
        R(3) = gm_u32(EF_MGR_P);
        R(6) = R(6) + 23436;
        R(7) = R(30) + 256;
        R(4) = 10;
        R(8) = 0;
        BL(0x808EE010u, hle_fn_80103410);
        gm_set_u32(R(30) + 428, R(3));
        R(3) = gm_u32(R(30) + SP_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EE02Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = R(3);
        R(6) = 0x80980000u;
        R(3) = gm_u32(R(29) - 23956);
        R(6) = R(6) + 23448;
        R(7) = R(30) + 256;
        R(4) = 10;
        R(8) = 0;
        BL(0x808EE04Cu, hle_fn_80103410);
        gm_set_u32(R(30) + 432, R(3));
    } else {
        R(3) = gm_u32(R(30) + SP_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        NV_R(29, gm_u8(R(3) + 337));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808EE070u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        NV_R(28, R(3));
        NV_R(27, gm_u32(EF_MGR_P));
        R(3) = R(29);
        BL(0x808EE084u, hle_fn_80100A50);
        NV_R(29, R(3));
        R(3) = R(31);
        BL(0x808EE090u, hle_fn_80100970);
        R(4) = R(3);
        R(3) = R(27);
        R(5) = R(28);
        R(6) = R(29);
        R(8) = R(30) + 748;
        R(7) = 0;
        BL(0x808EE0ACu, hle_fn_80103410);
        gm_set_u32(R(30) + 428, R(3));
    }
    gm_set_u32(R(30) + 728, R(31));
    R(11) = sp + 80;
}

/* 0x808EE0D0: the player's place among the players that are on (the list from daWmPlayer_c + 388) (by use) */
static void pb_order(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = 0x80430000u;
    R(4) = gm_u32(WM_PLAYER_P);
    R(3) = 1;
    R(5) = R(0) & 0xFu;
    R(0) = R(5) - 1;
    R(4) = gm_u32(R(4) + 388);
    ctx->ctr = R(0);
    if (CMPS(R(5), 1) <= 0) return;
    for (;;) {
        R(0) = gm_u8(R(4) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 1;
        }
        R(4) = gm_u32(R(4) + 388);
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x808EE120: whether the player in front (pb_firstOn) is nearer than the gap (by use) */
static void pb_tooClose(GM_CTX) {
    I2_FN(0x808EE120u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x808EE14Cu, hle_fn_2_180A60);
    NV_R(31, R(3));
    R(3) = R(30) + 172;
    R(4) = R(31) + 172;
    BL(0x808EE15Cu, fn_801C1650);
    BL(0x808EE160u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(30) = FU(1);
    R(3) = R(30) + 472;
    R(4) = R(31) + 172;
    BL(0x808EE170u, fn_801C1650);
    BL(0x808EE174u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(31) = FU(1);
    R(3) = R(30) + 172;
    R(4) = R(30) + 472;
    BL(0x808EE184u, fn_801C1650);
    BL(0x808EE188u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FS(31, F(1) + F(31));
    R(3) = R(30);
    BL(0x808EE194u, hle_fn_2_180920);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(30) + SP_WALK_KIND);
        R(3) = gm_u32(R(3) - 24160);
        R(3) = gm_u32(R(3) + 572);
        if (CMPS(R(0), R(3)) == 0) {
            { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
            FU(1) = FU(30);
            return;
        }
        FU(30) = FU(31);
        { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
        FU(1) = FU(30);
        return;
    }
    R(3) = gm_u32(R(30) + SP_WALK_KIND);
    R(0) = gm_u32(R(31) + 512);
    if (CMPS(R(3), R(0)) != 0) {
        R(0) = gm_u32(R(30) + SP_PROC);
        if (CMPS(R(0), 3) != 0) {
            FU(30) = FU(31);
        }
    }
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    FU(1) = FU(30);
}

/* 0x808EE210: the first of the players after this one (+ 392) that is on (+ 292), 0 none */
static void pb_firstOn(GM_CTX) {
    R(3) = gm_u32(R(3) + PL_PREV);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 292);
        if (CMPS(R(0), 0) != 0) return;
        R(3) = gm_u32(R(3) + 392);
    }
}

/* 0x808EE240: (out, this): pb_followPos behind daWmPlayer_c::ms_instance (by use) */
static void pb_leadFollowPos(GM_CTX) {
    R(5) = 0x80430000u;
    R(5) = gm_u32(R(5) - 24160);
    R(6) = (int16_t)ld16(base, (R(5) + 258));
    R(5) = R(5) + 172;
    hle_fn_2_180AB0(ctx, base); return;
}

/* 0x808EE260: (out, this, pos, angle): the place behind pos by the player's order (rotated by angle) (by use) */
static void pb_followPos(GM_CTX) {
    I2_FN(0x808EE260u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = gm_u32(WM_MAP_P);
    R(4) = gm_u32(R(4) + 504);
    BL(0x808EE2A4u, hle_fn_2_1756E0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 8);
        LFS(1, R(30) + 4);
        LFS(2, R(30) + 0);
        STFS(R(28) + 0, 2);
        STFS(R(28) + 4, 1);
        STFS(R(28) + 8, 0);
    } else {
        R(3) = R(29);
        BL(0x808EE2D0u, hle_fn_2_1811C0);
        FU(31) = FU(1);
        R(3) = R(29);
        BL(0x808EE2DCu, hle_fn_2_181210);
        R(4) = 0x80940000u;
        R(0) = R(3) + R(31);
        LFS(0, F_0_D28);
        R(3) = sp + 40;
        STFS(sp + 24, 0);
        R(4) = sp + 8;
        STFS(sp + 28, 0);
        STFS(sp + 32, 31);
        st16(base, sp + 8, R(0));
        BL(0x808EE304u, hle_rotationY__4mMtxFPs);
        R(4) = sp + 24;
        R(3) = sp + 40;
        R(5) = R(4);
        BL(0x808EE314u, PSMTXMultVec_801C1160);
        LFS(1, sp + 32);
        LFS(0, R(30) + 8);
        LFS(2, sp + 28);
        FS(3, F(1) + F(0));
        LFS(0, R(30) + 4);
        LFS(1, sp + 24);
        FS(2, F(2) + F(0));
        LFS(0, R(30) + 0);
        STFS(sp + 32, 3);
        FS(0, F(1) + F(0));
        STFS(sp + 28, 2);
        STFS(sp + 24, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 2);
        STFS(sp + 20, 3);
        STFS(R(28) + 0, 0);
        STFS(R(28) + 4, 2);
        STFS(R(28) + 8, 3);
    }
}

/* 0x808EE390: probably the jump onto a course's point (the animation, the demo jump) (by use) */
static void pb_courseJump(GM_CTX) {
    I2_FN(0x808EE390u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    FU(31) = FU(1);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 13160);
    NV_R(30, R(6));
    LFS(1, R(31) + 144);
    NV_R(29, R(5));
    R(5) = -1;
    NV_R(28, R(3));
    gm_set_u32(R(3) + 624, R(4));
    R(4) = R(31) + 444;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x808EE3E8u, hle_fn_2_17E2F0);
    LFS(0, R(29) + 0);
    R(3) = R(28);
    STFS(R(28) + 472, 0);
    LFS(0, R(29) + 4);
    STFS(R(28) + 476, 0);
    LFS(0, R(29) + 8);
    STFS(R(28) + 480, 0);
    BL(0x808EE408u, hle_fn_2_180970);
    R(3) = R(31) + 32;
    LFS(0, R(31) + 424);
    LFS(2, R(3) + 76);
    R(5) = 0;
    FS(0, F(2) * F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = 15;
    }
    LFS(5, R(29) + 8);
    FU(1) = FU(31);
    LFS(0, R(28) + AC_POS + 8);
    R(3) = R(28);
    LFS(4, R(29) + 4);
    R(4) = R(29);
    LFS(3, R(28) + AC_POS + 4);
    FS(5, F(5) - F(0));
    LFS(2, R(29) + 0);
    LFS(0, R(28) + AC_POS);
    FS(3, F(4) - F(3));
    R(6) = R(30);
    R(7) = sp + 8;
    FS(0, F(2) - F(0));
    STFS(sp + 12, 3);
    STFS(sp + 8, 0);
    STFS(sp + 16, 5);
    R(8) = gm_u32(R(28) + 660);
    LFS(2, R(8) + 24);
    FU(3) = FU(2);
    BL(0x808EE47Cu, hle_fn_800F69F0);
}

/* 0x808EE4B0: probably the next point from the ring buffer (+ 532): its link and the distance (by use) */
static void pb_nextFromTrail(GM_CTX) {
    I2_FN(0x808EE4B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = R(3) + 532;
    NV_R(29, 0x80940000u);
    NV_R(29, R(29) - 13160);
    NV_R(28, gm_u32(WM_MAP_P));
    BL(0x808EE4E8u, hle_fn_2_181F30);
    R(0) = gm_u32(R(3) + 0);
    R(4) = 0x10000u;
    gm_set_u32(R(31) + SP_NEXT_POINT, R(0));
    R(0) = R(4) + 25880;
    R(4) = gm_u32(R(31) + SP_POINT);
    R(5) = 256;
    R(3) = gm_u32(R(3) + 4);
    gm_set_u32(R(31) + 620, R(3));
    R(3) = gm_u32(R(28) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(28) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808EE51Cu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(29) + 456);
        STFS(R(31) + 784, 0);
    } else {
        LFS(0, R(29) + 148);
        STFS(R(31) + 784, 0);
    }
    NV_R(30, 0x80430000u);
    R(4) = sp + 8;
    R(5) = gm_u32(WM_PLAYER_P);
    LFS(2, R(5) + 728);
    R(3) = R(5) + 172;
    LFS(1, R(5) + 724);
    LFS(0, R(5) + 720);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    BL(0x808EE564u, fn_801C1650);
    BL(0x808EE568u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(0, R(29) + 144);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) - 24160);
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        st16(base, (R(31) + 486), R(0));
    }
    R(0) = gm_u32(R(31) + SP_WALK_KIND);
    R(3) = R(28) + 0x60000u;
    gm_set_u32(R(31) + 516, R(0));
    R(4) = gm_u32(R(31) + SP_POINT);
    R(0) = gm_u32(R(28) + 13196);
    R(5) = gm_u32(R(31) + SP_NEXT_POINT);
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x808EE5B0u, hle_fn_800F3330);
    gm_set_u32(R(31) + SP_WALK_KIND, R(3));
}

/* 0x808EE5E0: (this, point, ?): the ring buffer's next entry set (by use) */
static void pb_pushPoint(GM_CTX) {
    I2_FN(0x808EE5E0u);
    R(3) = R(3) + 532;
    NV_R(31, R(5));
    NV_R(30, R(4));
    BL(0x808EE604u, hle_fn_2_181EE0);
    gm_set_u32(R(3) + 0, R(30));
    gm_set_u32(R(3) + 4, R(31));
}

/* 0x808EE630: probably the follow's step: the gap, the walk kind, the speed (by use) */
static void pb_followStep(GM_CTX) {
    I2_FN(0x808EE630u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80940000u);
    NV_R(30, R(30) - 13160);
    NV_R(28, R(3));
    BL(0x808EE66Cu, hle_fn_2_180970);
    R(3) = 0x80430000u;
    FU(31) = FU(1);
    LFS(30, R(28) + AC_SPEED_F);
    R(3) = gm_u32(R(3) - 24160);
    BL(0x808EE680u, hle_fn_2_19A2C0);
    R(4) = gm_u32(R(28) + SP_WALK_KIND);
    R(5) = R(3);
    R(3) = R(28);
    BL(0x808EE690u, hle_fn_2_181760);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(28);
    BL(0x808EE6A0u, hle_fn_2_1817D0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30) + 32;
        LFS(1, R(30) + 148);
        LFS(0, R(3) + 68);
        R(3) = R(28);
        FS(31, F(1) - F(0));
        BL(0x808EE6C0u, hle_fn_2_180920);
        R(3) = R(3) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28);
        { uint32_t ea_ = (R(30) + 400); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(30) + 148);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(1, F(31) * F(1));
        FS(1, F(0) - F(1));
        BL(0x808EE6F0u, hle_fn_2_1804A0);
    } else {
        R(0) = gm_u32(R(28) + SP_WALK_KIND);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) != 0) {
                R(3) = R(28);
                BL(0x808EE710u, hle_fn_2_180A60);
                R(0) = gm_u32(R(3) + 392);
                NV_R(29, R(3));
                if (CMPS(R(0), 0) != 0) {
                    BL(0x808EE724u, hle_fn_2_180A60);
                    NV_R(31, R(3));
                } else {
                    NV_R(31, 0);
                }
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31) + 172;
                    R(4) = R(28) + 172;
                    BL(0x808EE744u, fn_801C1650);
                    BL(0x808EE748u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                }
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31) + 172;
                    R(4) = R(29) + 172;
                    BL(0x808EE75Cu, fn_801C1650);
                    BL(0x808EE760u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                }
                R(3) = R(28);
                BL(0x808EE768u, hle_fn_2_1811C0);
                cr_fcmp(ctx, 0, F(31), F(1));
                if (CR_BIT(ctx, 0)) {
                    LFS(1, R(30) + 408);
                    R(3) = R(28);
                    BL(0x808EE77Cu, hle_fn_2_1804A0);
                    R(0) = 2;
                    gm_set_u32(R(28) + 680, R(0));
                } else {
                    R(3) = R(30) + 32;
                    LFS(1, R(3) + 76);
                    LFS(0, R(3) + 60);
                    FS(0, F(1) * F(0));
                    cr_fcmp(ctx, 0, F(31), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(1, R(3) + 68);
                        R(3) = R(28);
                        BL(0x808EE7ACu, hle_fn_2_1804A0);
                        R(0) = 2;
                        gm_set_u32(R(28) + 680, R(0));
                    } else {
                        LFS(0, R(3) + 56);
                        FS(0, F(1) * F(0));
                        cr_fcmp(ctx, 0, F(31), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(1, R(3) + 64);
                            R(3) = R(28);
                            BL(0x808EE7D4u, hle_fn_2_1804A0);
                            R(0) = 1;
                            gm_set_u32(R(28) + 680, R(0));
                        } else {
                            LFS(1, R(30) + 148);
                            R(3) = R(28);
                            BL(0x808EE7ECu, hle_fn_2_1804A0);
                        }
                    }
                }
            }
        }
    }
    LFS(1, R(30) + 464);
    LFS(2, R(28) + AC_SPEED_F);
    LFS(0, R(30) + 408);
    FS(1, F(1) * F(30));
    FS(0, F(0) * F(2));
    FS(0, F(1) + F(0));
    STFS(R(28) + AC_SPEED_F, 0);
}

/* 0x808EE840: (empty) (by use) */
static void pb_noop(GM_CTX) {
    return;
}

/* 0x808EE850: pb_isOpposite of the walk kinds + 512 / + 516 (by use) */
static void pb_isReverse(GM_CTX) {
    R(4) = gm_u32(R(3) + SP_WALK_KIND);
    R(5) = gm_u32(R(3) + 516);
    hle_fn_2_181760(ctx, base); return;
}

/* 0x808EE860: whether the lead moved or turned since (+ 486 / + 492 against its angle and position) (by use) */
static void pb_leadMoved(GM_CTX) {
    GM_FN(0x808EE860u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(4) = 0x80430000u;
    R(8) = 0x80940000u;
    R(5) = gm_u32(WM_PLAYER_P);
    R(8) = R(8) - 13160;
    R(4) = (int16_t)ld16(base, (R(3) + 486));
    R(7) = (int16_t)ld16(base, (R(5) + 258));
    R(5) = 0x80430000u;
    R(0) = (int16_t)ld16(base, (R(3) + 492));
    R(4) = R(4) ^ 0x80000000u;
    R(7) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(7));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(8) + 400); FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(6));
    LFS(2, R(5) - 9000);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(4));
    FS(3, F(0) - F(4));
    LFS(0, R(8) + 144);
    gm_set_u32(sp + 16, R(6));
    FS(3, F(3) * F(2));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(6));
    cr_fcmp(ctx, 0, F(3), F(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    FS(0, F(0) - F(4));
    FS(1, F(1) * F(2));
    FS(2, F(0) * F(2));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(8) + 468);
        FS(3, F(0) + F(3));
    }
    LFS(0, R(8) + 144);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(8) + 468);
        FS(1, F(0) + F(1));
    }
    LFS(0, R(8) + 144);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(8) + 468);
        FS(2, F(0) + F(2));
    }
    FS(0, F(3) - F(1));
    LFS(1, R(8) + 472);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 464);
        if (CMPS(R(0), 6) != 0) {
            R(3) = 0;
            return;
        }
        FS(0, F(3) - F(2));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x808EE960: the players after the first that are on (a tail call) (by use) */
static void pb_playersOn(GM_CTX) {
    hle_fn_80100940(ctx, base); return;
}

/* 0x808EE970: the follow gap's vector by the player's order (the table at 0x8093CCB8 - 13128) (by use) */
static void pb_gapVec(GM_CTX) {
    I2_FN(0x808EE970u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808EE988u, hle_fn_2_180920);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x808EE994u, hle_fn_2_181260);
    R(4) = 0x80940000u;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(4) - 13128;
    NV_R(31, gm_u32(sp + 12));
    R(3) = R(4) + R(0);
    LFS(1, R(3) + 20);
}

/* 0x808EE9C0: the follow gap's angle by the player's order (by use) */
static void pb_gapAngle(GM_CTX) {
    I2_FN(0x808EE9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808EE9D8u, hle_fn_2_180920);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x808EE9E4u, hle_fn_2_181260);
    R(4) = 0x80940000u;
    R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(4) = R(4) - 13128;
    NV_R(31, gm_u32(sp + 12));
    R(3) = (int16_t)ld16(base, (R(4) + R(0)));
}

/* 0x808EEA10: (this, order): the gap table's index by the number of players on (by use) */
static void pb_gapIndex(GM_CTX) {
    I2_FN(0x808EEA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    BL(0x808EEA28u, hle_fn_2_1811B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(4) = 0x80940000u;
        { uint32_t ea_ = R(4) - 12684; R(6) = ld32(base, ea_); R(4) = ea_; }
        R(0) = R(3) - 1;
        gm_set_u32(sp + 8, R(6));
        R(5) = gm_u32(R(4) + 4);
        R(3) = sp + 8;
        R(4) = gm_u32(R(4) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 12, R(5));
        gm_set_u32(sp + 16, R(4));
        R(0) = gm_u32(R(3) + R(0));
        R(3) = R(31) + R(0);
    }
}

/* 0x808EEA80: probably keep away from the other players (the distances) (by use) */
static void pb_avoid(GM_CTX) {
    I2_FN(0x808EEA80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    LFS(2, R(4) + 8);
    NV_R(30, 0x80940000u);
    LFS(1, R(5) + 8);
    NV_R(25, R(3));
    LFS(0, R(6) + 8);
    NV_R(26, R(4));
    FS(6, F(2) - F(1));
    LFS(5, R(4) + 4);
    FS(7, F(0) - F(1));
    LFS(4, R(5) + 4);
    LFS(1, R(6) + 4);
    NV_R(27, R(5));
    FS(5, F(5) - F(4));
    LFS(3, R(4) + 0);
    LFS(2, R(5) + 0);
    FS(4, F(1) - F(4));
    LFS(0, R(6) + 0);
    NV_R(28, R(6));
    FS(1, F(3) - F(2));
    STFS(sp + 72, 5);
    FS(0, F(0) - F(2));
    NV_R(30, R(30) - 13160);
    STFS(sp + 68, 1);
    R(3) = sp + 68;
    STFS(sp + 76, 6);
    STFS(sp + 56, 0);
    STFS(sp + 60, 4);
    STFS(sp + 64, 7);
    BL(0x808EEB18u, PSVECMag_801C14C0);
    FU(30) = FU(1);
    LFS(3, sp + 68);
    LFS(2, sp + 56);
    R(3) = sp + 56;
    LFS(1, sp + 72);
    LFS(0, sp + 60);
    FS(2, F(3) * F(2));
    LFS(3, sp + 76);
    FS(0, F(1) * F(0));
    LFS(1, sp + 64);
    FS(1, F(3) * F(1));
    FS(0, F(2) + F(0));
    FS(31, F(1) + F(0));
    BL(0x808EEB50u, PSVECMag_801C14C0);
    FS(0, F(31) / F(30));
    LFS(2, R(30) + 148);
    FS(0, F(0) / F(1));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, R(30) + 184);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
    }
    FU(1) = FU(2);
    BL(0x808EEB84u, fn_802E8608);
    F(2) = frsp(F(1));
    LFS(3, R(30) + 488);
    LFS(1, R(30) + 492);
    LFS(0, R(30) + 412);
    FS(2, F(3) * F(2));
    FS(31, F(2) / F(1));
    FU(1) = FU(31) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(1, F(1) - F(3));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    if (wm_fge(GM_PASS, 1, 0)) {
        LFS(4, sp + 68);
        LFS(2, sp + 64);
        LFS(1, sp + 60);
        LFS(0, sp + 76);
        FS(3, F(4) * F(2));
        FS(7, F(4) * F(1));
        LFS(5, sp + 56);
        LFS(6, sp + 72);
        FS(1, F(0) * F(1));
        FS(4, F(0) * F(5));
        FS(2, F(6) * F(2));
        FS(5, F(6) * F(5));
        LFS(0, R(30) + 144);
        FS(4, F(4) - F(3));
        FS(1, F(2) - F(1));
        FS(3, F(7) - F(5));
        STFS(sp + 48, 4);
        cr_fcmp(ctx, 0, F(4), F(0));
        STFS(sp + 44, 1);
        STFS(sp + 52, 3);
        if (CR_BIT(ctx, 0)) {
            FU(31) = FU(31) ^ 0x8000000000000000ull;
        }
    }
    LFS(0, R(28) + 8);
    R(3) = sp + 20;
    LFS(5, R(27) + 8);
    LFS(1, R(28) + 4);
    LFS(4, R(27) + 4);
    FS(2, F(0) - F(5));
    LFS(3, R(27) + 0);
    LFS(0, R(28) + 0);
    FS(1, F(1) - F(4));
    STFS(sp + 40, 2);
    FS(0, F(0) - F(3));
    STFS(sp + 36, 1);
    STFS(sp + 32, 0);
    LFS(2, R(26) + 8);
    LFS(1, R(26) + 4);
    LFS(0, R(26) + 0);
    FS(2, F(2) - F(5));
    FS(1, F(1) - F(4));
    FS(0, F(0) - F(3));
    STFS(sp + 28, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    BL(0x808EEC70u, PSVECMag_801C14C0);
    FU(30) = FU(1);
    R(3) = sp + 32;
    BL(0x808EEC7Cu, PSVECMag_801C14C0);
    FS(0, F(1) - F(30));
    R(0) = gm_u32(R(25) + 656);
    NV_R(28, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 80; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 84);
    if (CR_BIT(ctx, 1)) {
        { uint32_t ea_ = (R(30) + 400); FU(30) = ld64(base, ea_); }
        NV_R(30, R(0) ^ 0x80000000u);
        NV_R(29, 0);
        NV_R(31, 0x43300000u);
        for (;;) {
            R(0) = gm_u32(R(25) + 656);
            if (CMPS(R(28), R(0)) >= 0) break;
            GM_LOOP();
            gm_set_u32(sp + 84, R(30));
            FU(2) = FU(31);
            R(4) = R(25);
            R(5) = R(26);
            gm_set_u32(sp + 80, R(31));
            R(6) = R(27);
            R(7) = R(28);
            { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
            R(3) = sp + 8;
            FS(1, F(0) - F(30));
            BL(0x808EECDCu, hle_fn_2_181590);
            R(3) = gm_u32(R(25) + 652);
            NV_R(28, R(28) + 1);
            LFS(0, sp + 8);
            R(3) = gm_u32(R(3) + R(29));
            NV_R(29, R(29) + 4);
            STFS(R(3) + 0, 0);
            LFS(0, sp + 12);
            STFS(R(3) + 4, 0);
            LFS(0, sp + 16);
            STFS(R(3) + 8, 0);
        }
    }
    R(11) = sp + 128;
}

/* 0x808EED40: probably (this, ?): one player's push (by use) */
static void pb_avoidStep(GM_CTX) {
    I2_FN(0x808EED40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(11) = 0x43300000u;
    R(10) = R(7) ^ 0x80000000u;
    R(8) = gm_u32(R(4) + 656);
    NV_R(31, 0x80940000u);
    gm_set_u32(sp + 88, R(11));
    NV_R(26, R(3));
    R(0) = R(8) - 1;
    { uint32_t ea_ = (R(31) - 12760); FU(5) = ld64(base, ea_); }
    gm_set_u32(sp + 92, R(10));
    R(0) = R(0) ^ 0x80000000u;
    NV_R(27, R(4));
    R(9) = 0x80940000u;
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    FU(31) = FU(1);
    gm_set_u32(sp + 96, R(11));
    R(8) = 0x80940000u;
    FS(4, F(0) - F(5));
    LFS(1, R(9) - 12664);
    gm_set_u32(sp + 100, R(0));
    LFS(0, F_180);
    NV_R(28, R(5));
    { uint32_t ea_ = sp + 96; FU(3) = ld64(base, ea_); }
    FS(4, F(2) * F(4));
    LFS(7, R(5) + 8);
    FS(2, F(3) - F(5));
    LFS(6, R(6) + 8);
    LFS(5, R(5) + 4);
    NV_R(29, R(6));
    FS(8, F(4) / F(2));
    LFS(4, R(6) + 4);
    LFS(3, R(5) + 0);
    NV_R(30, R(7));
    LFS(2, R(6) + 0);
    R(3) = sp + 40;
    FS(1, F(1) * F(8));
    R(4) = sp + 8;
    FS(6, F(7) - F(6));
    FS(4, F(5) - F(4));
    FS(0, F(1) / F(0));
    STFS(sp + 32, 6);
    STFS(sp + 28, 4);
    FU(0) = fctiw_bits(F(0), 1);
    FS(1, F(3) - F(2));
    { uint32_t ea_ = sp + 104; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 108);
    STFS(sp + 24, 1);
    st16(base, sp + 8, R(0));
    BL(0x808EEE1Cu, hle_rotationY__4mMtxFPs);
    R(4) = sp + 24;
    R(3) = sp + 40;
    R(5) = R(4);
    BL(0x808EEE2Cu, PSMTXMultVec_801C1160);
    R(3) = sp + 24;
    BL(0x808EEE34u, hle_fn_80170980);
    LFS(1, R(28) + 8);
    R(3) = sp + 12;
    LFS(0, R(29) + 8);
    LFS(3, R(28) + 4);
    FS(4, F(1) - F(0));
    LFS(2, R(29) + 4);
    LFS(1, R(28) + 0);
    LFS(0, R(29) + 0);
    FS(2, F(3) - F(2));
    STFS(sp + 20, 4);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 2);
    STFS(sp + 12, 0);
    BL(0x808EEE6Cu, PSVECMag_801C14C0);
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    R(3) = gm_u32(R(27) + 656);
    { uint32_t ea_ = (R(31) - 12760); FU(3) = ld64(base, ea_); }
    R(0) = R(3) - 1;
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 100, R(0));
    FS(2, F(0) - F(3));
    LFS(6, sp + 24);
    { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
    LFS(5, sp + 28);
    FS(7, F(0) - F(3));
    LFS(4, sp + 32);
    FS(8, F(31) * F(2));
    LFS(3, R(29) + 8);
    LFS(2, R(29) + 4);
    LFS(0, R(29) + 0);
    FS(7, F(8) / F(7));
    FS(1, F(7) + F(1));
    FS(5, F(5) * F(1));
    FS(6, F(6) * F(1));
    FS(1, F(4) * F(1));
    STFS(sp + 28, 5);
    FS(2, F(5) + F(2));
    FS(4, F(6) + F(0));
    STFS(sp + 24, 6);
    FS(0, F(1) + F(3));
    STFS(sp + 32, 1);
    STFS(R(26) + 0, 4);
    STFS(R(26) + 4, 2);
    STFS(R(26) + 8, 0);
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 144;
}

/* 0x808EEF10: (this, a, b): whether the walk kinds a and b are opposite (0 / 1, 2 / 3, 4 / 5) (by use) */
static void pb_isOpposite(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        if (CMPS(R(5), 1) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 1) == 0) {
        if (CMPS(R(5), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 4) == 0) {
        if (CMPS(R(5), 5) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 5) == 0) {
        if (CMPS(R(5), 4) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 2) == 0) {
        if (CMPS(R(5), 3) == 0) {
            R(3) = 1;
            return;
        }
    }
    if (CMPS(R(4), 3) != 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(5), 2) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x808EEF80: whether the next point (+ 504) has the point flag 0x400 (by use) */
static void pb_nextHasFlag400(GM_CTX) {
    I2_FN(0x808EEF80u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 1024;
    R(4) = gm_u32(R(3) + SP_NEXT_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808EEFB8u, hle_fn_800F57A0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808EEFE0: whether the next point has the point flag 0x800 (by use) */
static void pb_nextHasFlag800(GM_CTX) {
    I2_FN(0x808EEFE0u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 2048;
    R(4) = gm_u32(R(3) + SP_NEXT_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x808EF018u, hle_fn_800F57A0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808EF040: probably keep the follow gap to the player in front (the distance) (by use) */
static void pb_keepGap(GM_CTX) {
    I2_FN(0x808EF040u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(28, R(3));
    NV_R(30, gm_u32(WM_PLAYER_P));
    R(4) = sp + 20;
    LFS(2, R(30) + 728);
    R(3) = R(30) + 172;
    LFS(1, R(30) + 724);
    LFS(0, R(30) + 720);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    BL(0x808EF094u, fn_801C1650);
    BL(0x808EF098u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(3) = 0x80940000u;
    LFS(0, F_1_19209eM07);
    NV_R(29, 0);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 724);
        if (CMPS(R(3), 0) < 0) {
            R(0) = 2;
            gm_set_u32(R(28) + 724, R(0));
        } else {
            if (CR_BIT(ctx, 1)) {
                R(0) = R(3) - 1;
                gm_set_u32(R(28) + 724, R(0));
            } else {
                NV_R(29, 1);
            }
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u32(R(28) + SP_TRAIL + NT_COUNT);
        R(0) = cntlzw(R(0));
        NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
    }
    if (CMPS(R(29), 0) != 0) {
        LFS(1, R(28) + AC_POS + 8);
        R(3) = sp + 8;
        LFS(0, R(30) + 180);
        LFS(3, R(28) + AC_POS + 4);
        FS(4, F(1) - F(0));
        LFS(2, R(30) + 176);
        LFS(1, R(28) + AC_POS);
        LFS(0, R(30) + 172);
        FS(2, F(3) - F(2));
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(sp + 16, 4);
        BL(0x808EF140u, PSVECMag_801C14C0);
        FU(31) = FU(1);
        R(3) = R(28);
        BL(0x808EF14Cu, hle_fn_2_1811C0);
        R(3) = 0x80940000u;
        LFS(0, F_2);
        FS(0, F(0) * F(1));
        cr_fcmp(ctx, 0, F(31), F(0));
        NV_R(29, ctx->cr);
        NV_R(29, rotl32(R(29), 1) & 0x1u);
    }
    R(3) = R(28);
    NV_R(31, 0);
    BL(0x808EF170u, hle_fn_2_181830);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(30) + 176);
        LFS(0, R(28) + AC_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            NV_R(31, 1);
        }
    }
    R(3) = R(29) | R(31);
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(0) = (uint32_t)-(int32_t)R(3);
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(0) = R(0) | R(3);
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x808EF1D0: whether daWmPlayer_c::ms_instance's proc (+ 636) is 5 */
static void pb_isProc5(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    R(3) = gm_u32(R(3) + 636);
    R(0) = R(3) - 5;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808EF1F0: (out, this): the place at the map's start by the order and the route's direction (by use) */
static void pb_startPos(GM_CTX) {
    I2_FN(0x808EF1F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(WM_MAP_P));
    BL(0x808EF21Cu, hle_fn_800FC040);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(31);
            R(3) = sp + 20;
            BL(0x808EF278u, hle_fn_2_175740);
            R(4) = R(30);
            R(3) = sp + 8;
            R(5) = sp + 20;
            R(6) = 16383;
            BL(0x808EF28Cu, hle_fn_2_180AB0);
            LFS(0, sp + 8);
            STFS(R(29) + 0, 0);
            LFS(0, sp + 12);
            STFS(R(29) + 4, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 8, 0);
            return;
        }
        return;
    }
    R(4) = R(31);
    R(3) = sp + 44;
    BL(0x808EF23Cu, hle_fn_2_175740);
    R(4) = R(30);
    R(3) = sp + 32;
    R(5) = sp + 44;
    R(6) = 32767;
    BL(0x808EF250u, hle_fn_2_180AB0);
    LFS(0, sp + 32);
    STFS(R(29) + 0, 0);
    LFS(0, sp + 36);
    STFS(R(29) + 4, 0);
    LFS(0, sp + 40);
    STFS(R(29) + 8, 0);
}

/* 0x808EF2C0: pb_isWorld(this, w): whether the player's model data (+ 460 -> + 4) is in world w (+ 337) */
static void pb_isWorld(GM_CTX) {
    R(3) = gm_u32(R(3) + SP_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u8(R(3) + 337);
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x808EF2E0: the star bit of the player's character (daPyMng_c::mCreateItem, by its model data) */
static void pb_isStar(GM_CTX) {
    R(4) = gm_u32(R(3) + SP_MDL_MNG);
    R(3) = 0x80350000u;
    R(3) = R(3) + 20096;
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u8(R(4) + 337);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    R(3) = R(0) & 0x1u;
}

/* 0x808EF310: whether one of the six cuts (0x8093CC98) is playing (dWmDemoActor_c::isCutsceneCommandPlaying) (by use) */
static void pb_isCutPlaying(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 6;
    R(4) = R(4) - 13160;
    hle_fn_800F6D60(ctx, base); return;
}

/* 0x808EF320: the sound 9 held on the player's character (by use) */
static void pb_holdSound(GM_CTX) {
    R(5) = gm_u32(R(3) + SP_MDL_MNG);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 9;
    R(6) = gm_u32(R(5) + 4);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    hle_fn_80104FD0(ctx, base); return;
}

/* 0x808EF340: (this, point): the current point (+ 500, the last + 508), the position (by use) */
static void pb_setPoint(GM_CTX) {
    I2_FN(0x808EF340u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(5) = R(4);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + SP_POINT);
    gm_set_u32(R(3) + SP_LAST_POINT, R(0));
    gm_set_u32(R(3) + SP_POINT, R(4));
    R(3) = sp + 8;
    R(4) = gm_u32(WM_MAP_P);
    BL(0x808EF374u, hle_fn_80100200);
    LFS(0, sp + 8);
    STFS(R(31) + AC_POS, 0);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS + 4, 0);
    LFS(0, sp + 16);
    STFS(R(31) + AC_POS + 8, 0);
}

/* 0x808EF3A0: probably the jump off (the direction, the animation, the sound) (by use) */
static void pb_jumpOff(GM_CTX) {
    I2_FN(0x808EF3A0u);
    R(6) = 0x80430000u;
    R(5) = 0x80370000u;
    NV_R(31, R(4));
    R(4) = R(5) + 32236;
    NV_R(30, R(3));
    R(6) = gm_u32(R(6) - 24160);
    R(0) = (int16_t)ld16(base, (R(6) + 256));
    st16(base, (R(3) + 484), R(0));
    R(0) = (int16_t)ld16(base, (R(6) + 258));
    st16(base, (R(3) + 486), R(0));
    R(0) = (int16_t)ld16(base, (R(6) + 260));
    st16(base, (R(3) + 488), R(0));
    BL(0x808EF3E8u, hle_fn_800F6410);
    R(4) = 0x80940000u;
    R(3) = R(30);
    LFS(1, F_0_D28);
    R(4) = R(31);
    R(5) = -1;
    BL(0x808EF400u, hle_fn_2_17E2F0);
    R(5) = gm_u32(R(30) + SP_MDL_MNG);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 12;
    R(6) = gm_u32(R(5) + 4);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x808EF420u, hle_fn_80104FD0);
}

/* 0x808EF440: probably the position along the path between the points (by use) */
static void pb_pathPos(GM_CTX) {
    I2_FN(0x808EF440u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + SP_POINT);
    R(0) = gm_u32(R(3) + SP_LAST_POINT);
    NV_R(30, gm_u32(WM_MAP_P));
    if (CMPS(R(0), R(5)) != 0) {
        R(0) = gm_u32(R(3) + 504);
        if (CMPS(R(0), R(5)) != 0) {
            R(4) = R(30);
            R(3) = sp + 44;
            BL(0x808EF4A8u, hle_fn_80100200);
            R(5) = gm_u32(R(29) + SP_LAST_POINT);
            R(4) = R(30);
            NV_R(31, sp + 44);
            R(3) = sp + 56;
            BL(0x808EF4BCu, hle_fn_80100200);
            R(6) = sp + 56;
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            R(5) = sp + 68;
            R(4) = R(30);
            R(3) = sp + 8;
            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
            { uint32_t ea_ = (R(31) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
            { uint32_t ea_ = (R(5) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
            LFS(1, sp + 72);
            { uint32_t ea_ = (R(5) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
            LFS(2, sp + 68);
            LFS(0, sp + 76);
            STFS(sp + 92, 2);
            STFS(sp + 96, 1);
            STFS(sp + 100, 0);
            R(5) = gm_u32(R(29) + SP_POINT);
            BL(0x808EF50Cu, hle_fn_80100200);
            R(5) = gm_u32(R(29) + SP_NEXT_POINT);
            R(4) = R(30);
            NV_R(31, sp + 8);
            R(3) = sp + 20;
            BL(0x808EF520u, hle_fn_80100200);
            R(6) = sp + 20;
            R(4) = 0x80940000u;
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            R(5) = sp + 32;
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            R(3) = 0x80370000u;
            LFS(2, R(4) - 13016);
            R(0) = 0;
            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
            { uint32_t ea_ = (R(6) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
            { uint32_t ea_ = (R(31) + 8); psq_l(ctx, base, 1, ea_, 1, 0); }
            { uint32_t ea_ = (R(5) + 0); psq_st(ctx, base, 3, ea_, 0, 0); }
            { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
            LFS(1, sp + 92);
            LFS(0, R(3) + 32200);
            { uint32_t ea_ = (R(5) + 8); psq_st(ctx, base, 3, ea_, 1, 0); }
            LFS(3, sp + 32);
            cr_fcmp(ctx, 0, F(1), F(0));
            LFS(0, sp + 40);
            STFS(sp + 80, 3);
            STFS(sp + 88, 0);
            STFS(sp + 96, 2);
            STFS(sp + 84, 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(3) + 32200;
                LFS(0, R(3) + 4);
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, sp + 100);
                    LFS(0, R(3) + 8);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                    }
                }
            }
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80370000u;
                LFS(1, sp + 80);
                LFS(0, D_80377DC8);
                R(0) = 0;
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(3) + 32200;
                    LFS(1, sp + 84);
                    LFS(0, R(3) + 4);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, sp + 88);
                        LFS(0, R(3) + 8);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 1;
                        }
                    }
                }
                if (CMPS(R(0), 0) == 0) {
                    R(3) = sp + 92;
                    BL(0x808EF608u, PSVECMag_801C14C0);
                    FU(31) = FU(1);
                    LFS(3, sp + 92);
                    LFS(2, sp + 80);
                    R(3) = sp + 80;
                    LFS(1, sp + 96);
                    LFS(0, sp + 84);
                    FS(2, F(3) * F(2));
                    LFS(3, sp + 100);
                    FS(0, F(1) * F(0));
                    LFS(1, sp + 88);
                    FS(1, F(3) * F(1));
                    FS(0, F(2) + F(0));
                    FS(30, F(1) + F(0));
                    BL(0x808EF640u, PSVECMag_801C14C0);
                    FS(0, F(30) / F(31));
                    FS(1, F(0) / F(1));
                    return;
                }
            }
            R(3) = 0x80940000u;
            LFS(1, F_0_D28);
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(1, F_0_D28);
}

/* 0x808EF680: GetActorType of the map's players (daWmPlayer_c's and daWmSubPlayer_c's vtables) */
static void pb_GetActorType(GM_CTX) {
    R(3) = 4;
}

/* 0x808EF690: a ring buffer of 8-byte entries (by use: capacity + 4, the entries + 8, count + 12, first + 16): the next free entry, 0 when full */
static void nt_push(GM_CTX) {
    R(6) = gm_u32(R(3) + 12);
    R(5) = gm_u32(R(3) + 4);
    if (CMPU(R(6), R(5)) >= 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 16);
    R(4) = R(6) + 1;
    gm_set_u32(R(3) + 12, R(4));
    R(0) = R(0) + R(6);
    if (CMPS(R(0), R(5)) >= 0) {
        R(0) = R(0) - R(5);
    }
    R(3) = gm_u32(R(3) + 8);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
}

/* 0x808EF6E0: the ring buffer's first entry taken off, 0 when empty */
static void nt_pop(GM_CTX) {
    R(0) = gm_u32(R(3) + 12);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(3) + 16);
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(5) + 1;
    R(6) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
    gm_set_u32(R(3) + 16, R(4));
    R(5) = R(6) + R(0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(3) + 16, R(0));
    }
    R(4) = gm_u32(R(3) + 12);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 12, R(0));
    R(3) = R(5);
}

/* 0x808EF740: an operator new[] (by use) */
static void pb_newArray(GM_CTX) {
    I2_FN(0x808EF740u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 4, R(4));
    R(3) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    BL(0x808EF760u, __nwa__FUl_802B9250);
    gm_set_u32(R(31) + 8, R(3));
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EF77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808EF790: an operator new[] on a heap (by use) */
static void pb_newArrayHeap(GM_CTX) {
    I2_FN(0x808EF790u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + 4, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(D_8042AE10));
    }
    R(0) = gm_u32(R(3) + 4);
    R(4) = R(31);
    R(5) = 4;
    R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    BL(0x808EF7D4u, __nwa__FUlPQ23EGG4Heapi_802B9270);
    gm_set_u32(R(30) + 8, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808EF7F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808EF810: (empty) (by use) */
static void pb_noop2(GM_CTX) {
    return;
}

/* 0x808EF820: (empty) (by use) */
static void pb_noop3(GM_CTX) {
    return;
}

/* 0x808EF830: the unit's static object (gm_wm_unit.h) */
static void sp_sinit(GM_CTX) {
    I2_FN(0x808EF830u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(6) = 0x80980000u;
    R(5) = R(5) - 13160;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 504);
    R(6) = R(6) + 22616;
    LFS(1, R(5) + 508);
    LFS(0, R(5) + 512);
    R(4) = 0x808F0000u;
    R(0) = gm_u32(D_8042CF6C);
    R(5) = 0x809A0000u;
    gm_set_u32(R(6) + 12, R(0));
    R(4) = R(4) - 1856;
    R(5) = R(5) + 2816;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x808EF894u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_809A0B0C, R(0));
}

/* 0x808EF8C0: its destroy */
static void sp_destroy(GM_CTX) {
    R(3) = 0x80980000u;
    R(4) = 0x80770000u;
    R(3) = R(3) + 22616;
    R(5) = 36;
    R(4) = R(4) + 24672;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
GM_HLE_VOID(fn_2_17AFC0, A(0), ST_SIZE) { st_build(GM_PASS); }
GM_HLE_INT (fn_2_17AFF0, A(0), ST_SIZE) { st_ctor(GM_PASS); }
GM_HLE_INT (fn_2_17B040, A(0), ST_SIZE) { st_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_17B0C0, A(0), ST_SIZE) { st_create(GM_PASS); }
GM_HLE_INT (fn_2_17B120, A(0), ST_SIZE) { st_execute(GM_PASS); }
GM_HLE_INT (fn_2_17B150, A(0), ST_SIZE) { st_draw(GM_PASS); }
GM_HLE_INT (fn_2_17B180, A(0), ST_SIZE) { st_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_17B190, A(0), ST_SIZE) { st_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_17B240, A(0), ST_SIZE) { st_calcModel(GM_PASS); }
GM_HLE_INT (fn_2_17B2F0, A(0), ST_SIZE) { st_GetActorType(GM_PASS); }
GM_HLE_VOID(fn_2_17B300, A(0), OBJ_SIZE) { sp_build(GM_PASS); }
GM_HLE_VOID(fn_2_17B330, A(0), OBJ_SIZE) { sp_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_17C320, A(0), OBJ_SIZE) { sp_cutWalkToPoint(GM_PASS); }
GM_HLE_VOID(fn_2_17C550, A(0), OBJ_SIZE) { sp_cutMove(GM_PASS); }
GM_HLE_VOID(fn_2_17C8F0, A(0), OBJ_SIZE) { sp_vf88(GM_PASS); }
GM_HLE_INT (fn_2_17CB90, A(0), OBJ_SIZE) { sp_vf8C(GM_PASS); }
GM_HLE_VOID(fn_2_17CC60, A(0), OBJ_SIZE) { sp_cutJumpStart(GM_PASS); }
GM_HLE_VOID(fn_2_17CD00, A(0), OBJ_SIZE) { sp_cutJumpStep(GM_PASS); }
GM_HLE_VOID(fn_2_17CDB0, A(0), OBJ_SIZE) { sp_startJump(GM_PASS); }
GM_HLE_VOID(fn_2_17CE40, A(0), OBJ_SIZE) { sp_jumpStep(GM_PASS); }
GM_HLE_VOID(fn_2_17CEC0, A(0), OBJ_SIZE) { sp_cutToStart(GM_PASS); }
GM_HLE_VOID(fn_2_17D050, A(0), OBJ_SIZE) { sp_cutWalkRoute(GM_PASS); }
GM_HLE_VOID(fn_2_17D110, A(0), OBJ_SIZE) { sp_placeAtStart(GM_PASS); }
GM_HLE_INT (fn_2_17D220, A(0), OBJ_SIZE) { sp_courseInJump(GM_PASS); }
GM_HLE_VOID(fn_2_17D460, A(0), OBJ_SIZE) { sp_faceNext(GM_PASS); }
GM_HLE_VOID(fn_2_17D540, A(0), OBJ_SIZE) { sp_noop(GM_PASS); }
GM_HLE_INT (fn_2_17D550, A(0), OBJ_SIZE) { sp_returnTrue(GM_PASS); }
GM_HLE_VOID(fn_2_17D560, A(0), OBJ_SIZE) { sp_starJumpStart(GM_PASS); }
GM_HLE_INT (fn_2_17D690, A(0), OBJ_SIZE) { sp_starJumpStep(GM_PASS); }
GM_HLE_VOID(fn_2_17D820, A(0), OBJ_SIZE) { sp_vf98(GM_PASS); }
GM_HLE_VOID(fn_2_17D840, A(0), OBJ_SIZE) { sp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_17D8C0, A(0), OBJ_SIZE) { nt_dtor(GM_PASS); }
GM_HLE_INT (fn_2_17D940, A(0), OBJ_SIZE) { nt_dtor2(GM_PASS); }
GM_HLE_INT (fn_2_17D9C0, A(0), OBJ_SIZE) { sp_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_17DA80, A(0), OBJ_SIZE) { sp_create(GM_PASS); }
GM_HLE_VOID(fn_2_17DB60, A(0), OBJ_SIZE) { sp_execute(GM_PASS); }
GM_HLE_INT (fn_2_17DF10, A(0), OBJ_SIZE) { sp_draw(GM_PASS); }
GM_HLE_INT (fn_2_17DF80, A(0), OBJ_SIZE) { sp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_17E030, A(0), OBJ_SIZE) { pb_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_17E130, A(0), OBJ_SIZE) { pb_placeAtPoint(GM_PASS); }
GM_HLE_VOID(fn_2_17E2F0, A(0), OBJ_SIZE) { pb_setAnm(GM_PASS); }
GM_HLE_VOID(fn_2_17E450, A(0), OBJ_SIZE) { pb_setWaitAnm(GM_PASS); }
GM_HLE_VOID(fn_2_17E4C0, A(0), OBJ_SIZE) { pb_setAnmRate(GM_PASS); }
GM_HLE_VOID(fn_2_17E560, A(0), OBJ_SIZE) { pb_stop(GM_PASS); }
GM_HLE_VOID(fn_2_17E5B0, A(0), OBJ_SIZE) { pb_proc0(GM_PASS); }
GM_HLE_VOID(fn_2_17E640, A(0), OBJ_SIZE) { pb_startWalk(GM_PASS); }
GM_HLE_VOID(fn_2_17E790, A(0), OBJ_SIZE) { pb_proc1(GM_PASS); }
GM_HLE_VOID(fn_2_17E8B0, A(0), OBJ_SIZE) { pb_startStepWalk(GM_PASS); }
GM_HLE_VOID(fn_2_17E910, A(0), OBJ_SIZE) { pb_proc2(GM_PASS); }
GM_HLE_VOID(fn_2_17ECC0, A(0), OBJ_SIZE) { pb_footstep(GM_PASS); }
GM_HLE_VOID(fn_2_17ED80, A(0), OBJ_SIZE) { pb_proc3(GM_PASS); }
GM_HLE_VOID(fn_2_17EFA0, A(0), OBJ_SIZE) { pb_arrive(GM_PASS); }
GM_HLE_VOID(fn_2_17F070, A(0), OBJ_SIZE) { pb_proc8(GM_PASS); }
GM_HLE_VOID(fn_2_17F150, A(0), OBJ_SIZE) { pb_landSound(GM_PASS); }
GM_HLE_VOID(fn_2_17F200, A(0), OBJ_SIZE) { pb_proc9(GM_PASS); }
GM_HLE_VOID(fn_2_17F2A0, A(0), OBJ_SIZE) { pb_setCourseIn(GM_PASS); }
GM_HLE_VOID(fn_2_17F2C0, A(0), OBJ_SIZE) { pb_setState10(GM_PASS); }
GM_HLE_VOID(fn_2_17F2E0, A(0), OBJ_SIZE) { pb_proc10(GM_PASS); }
GM_HLE_VOID(fn_2_17F380, A(0), OBJ_SIZE) { pb_turnToCourse(GM_PASS); }
GM_HLE_VOID(fn_2_17F490, A(0), OBJ_SIZE) { pb_proc11(GM_PASS); }
GM_HLE_VOID(fn_2_17F550, A(0), OBJ_SIZE) { pb_coinEffect(GM_PASS); }
GM_HLE_VOID(fn_2_17F6C0, A(0), OBJ_SIZE) { pb_coinEffectNext(GM_PASS); }
GM_HLE_VOID(fn_2_17F710, A(0), OBJ_SIZE) { pb_moveToPoint(GM_PASS); }
GM_HLE_VOID(fn_2_17F7F0, A(0), OBJ_SIZE) { pb_startRouteWalk(GM_PASS); }
GM_HLE_VOID(fn_2_17F8F0, A(0), OBJ_SIZE) { pb_proc4(GM_PASS); }
GM_HLE_VOID(fn_2_17FA00, A(0), OBJ_SIZE) { pb_startCatchUp(GM_PASS); }
GM_HLE_VOID(fn_2_17FA40, A(0), OBJ_SIZE) { pb_proc5(GM_PASS); }
GM_HLE_VOID(fn_2_17FC30, A(0), OBJ_SIZE) { pb_setState12(GM_PASS); }
GM_HLE_VOID(fn_2_17FC50, A(0), OBJ_SIZE) { pb_proc12(GM_PASS); }
GM_HLE_VOID(fn_2_17FC60, A(0), OBJ_SIZE) { pb_setWalkSpeed(GM_PASS); }
GM_HLE_VOID(fn_2_17FCB0, A(0), OBJ_SIZE) { pb_proc6(GM_PASS); }
GM_HLE_VOID(fn_2_17FEF0, A(0), OBJ_SIZE) { pb_followTo(GM_PASS); }
GM_HLE_VOID(fn_2_180070, A(0), OBJ_SIZE) { pb_proc7(GM_PASS); }
GM_HLE_VOID(fn_2_1803F0, A(0), OBJ_SIZE) { pb_walkSpeed(GM_PASS); }
GM_HLE_VOID(fn_2_1804A0, A(0), OBJ_SIZE) { pb_walkSpeedY(GM_PASS); }
GM_HLE_VOID(fn_2_180590, A(0), OBJ_SIZE) { pb_faceNextPoint(GM_PASS); }
GM_HLE_VOID(fn_2_1806C0, A(0), OBJ_SIZE) { pb_setWalkAnm(GM_PASS); }
GM_HLE_VOID(fn_2_180920, A(0), OBJ_SIZE) { pb_order(GM_PASS); }
GM_HLE_VOID(fn_2_180970, A(0), OBJ_SIZE) { pb_tooClose(GM_PASS); }
GM_HLE_INT (fn_2_180A60, A(0), OBJ_SIZE) { pb_firstOn(GM_PASS); }
GM_HLE_VOID(fn_2_180A90, A(0), OBJ_SIZE) { pb_leadFollowPos(GM_PASS); }
GM_HLE_VOID(fn_2_180AB0, A(0), OBJ_SIZE) { pb_followPos(GM_PASS); }
GM_HLE_VOID(fn_2_180BE0, A(0), OBJ_SIZE) { pb_courseJump(GM_PASS); }
GM_HLE_VOID(fn_2_180D00, A(0), OBJ_SIZE) { pb_nextFromTrail(GM_PASS); }
GM_HLE_VOID(fn_2_180E30, A(0), OBJ_SIZE) { pb_pushPoint(GM_PASS); }
GM_HLE_VOID(fn_2_180E80, A(0), OBJ_SIZE) { pb_followStep(GM_PASS); }
GM_HLE_VOID(fn_2_181090, A(0), OBJ_SIZE) { pb_noop(GM_PASS); }
GM_HLE_VOID(fn_2_1810A0, A(0), OBJ_SIZE) { pb_isReverse(GM_PASS); }
GM_HLE_INT (fn_2_1810B0, A(0), OBJ_SIZE) { pb_leadMoved(GM_PASS); }
GM_HLE_VOID(fn_2_1811B0, A(0), OBJ_SIZE) { pb_playersOn(GM_PASS); }
GM_HLE_VOID(fn_2_1811C0, A(0), OBJ_SIZE) { pb_gapVec(GM_PASS); }
GM_HLE_INT (fn_2_181210, A(0), OBJ_SIZE) { pb_gapAngle(GM_PASS); }
GM_HLE_INT (fn_2_181260, A(0), OBJ_SIZE) { pb_gapIndex(GM_PASS); }
GM_HLE_VOID(fn_2_1812D0, A(0), OBJ_SIZE) { pb_avoid(GM_PASS); }
GM_HLE_VOID(fn_2_181590, A(0), OBJ_SIZE) { pb_avoidStep(GM_PASS); }
GM_HLE_INT (fn_2_181760, A(0), OBJ_SIZE) { pb_isOpposite(GM_PASS); }
GM_HLE_INT (fn_2_1817D0, A(0), OBJ_SIZE) { pb_nextHasFlag400(GM_PASS); }
GM_HLE_INT (fn_2_181830, A(0), OBJ_SIZE) { pb_nextHasFlag800(GM_PASS); }
GM_HLE_INT (fn_2_181890, A(0), OBJ_SIZE) { pb_keepGap(GM_PASS); }
GM_HLE_INT (fn_2_181A20, A(0), OBJ_SIZE) { pb_isProc5(GM_PASS); }
GM_HLE_VOID(fn_2_181A40, A(0), OBJ_SIZE) { pb_startPos(GM_PASS); }
GM_HLE_INT (fn_2_181B10, A(0), OBJ_SIZE) { pb_isWorld(GM_PASS); }
GM_HLE_INT (fn_2_181B30, A(0), OBJ_SIZE) { pb_isStar(GM_PASS); }
GM_HLE_VOID(fn_2_181B60, A(0), OBJ_SIZE) { pb_isCutPlaying(GM_PASS); }
GM_HLE_VOID(fn_2_181B70, A(0), OBJ_SIZE) { pb_holdSound(GM_PASS); }
GM_HLE_VOID(fn_2_181B90, A(0), OBJ_SIZE) { pb_setPoint(GM_PASS); }
GM_HLE_VOID(fn_2_181BF0, A(0), OBJ_SIZE) { pb_jumpOff(GM_PASS); }
GM_HLE_VOID(fn_2_181C90, A(0), OBJ_SIZE) { pb_pathPos(GM_PASS); }
GM_HLE_INT (fn_2_181ED0, A(0), OBJ_SIZE) { pb_GetActorType(GM_PASS); }
GM_HLE_INT (fn_2_181EE0, A(0), OBJ_SIZE) { nt_push(GM_PASS); }
GM_HLE_INT (fn_2_181F30, A(0), OBJ_SIZE) { nt_pop(GM_PASS); }
GM_HLE_VOID(fn_2_181F90, A(0), OBJ_SIZE) { pb_newArray(GM_PASS); }
GM_HLE_VOID(fn_2_181FE0, A(0), OBJ_SIZE) { pb_newArrayHeap(GM_PASS); }
GM_HLE_VOID(fn_2_182060, A(0), OBJ_SIZE) { pb_noop2(GM_PASS); }
GM_HLE_VOID(fn_2_182070, A(0), OBJ_SIZE) { pb_noop3(GM_PASS); }
GM_HLE_VOID(fn_2_182080, A(0), OBJ_SIZE) { sp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_182110, A(0), OBJ_SIZE) { sp_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmsub)
   The functions that work on the object alone: the ring buffer's push / pop, the players' list
   walk (+ 392), the state setters, the pair test, the model data's world / star tests (through a
   scratch model data), the empty ones; over a scratch object with random contents (run from
   daWmMap_c::execute's first call, gm_da_wm_map.c). Not here: what needs the live players' models
   and the map, the procs, the cutscene commands, the creation. */
#define SP_SCRATCH          0x80380000u
#define SP_SCRATCH_LEN      0x500
#define SP_S_OTHER          (SP_SCRATCH + 0x330)    /* (a second player for the list) */
#define SP_S_MDL            (SP_SCRATCH + 0x400)    /* (the model manager: + 4 -> the model data) */
#define SP_S_DATA           (SP_SCRATCH + 0x420)
#define SP_S_RING           (SP_SCRATCH + 0x4C0)
static const gm_test_t sp_tests[] = {
    GM_TEST(fn_2_17B180, 0, ""), GM_TEST(fn_2_17B2F0, 0, ""), GM_TEST(fn_2_17D540, 0, ""), GM_TEST(fn_2_17D550, 0, ""),
    GM_TEST(fn_2_17F2C0, 0, ""), GM_TEST(fn_2_17FC30, 0, ""), GM_TEST(fn_2_17FC50, 0, ""), GM_TEST(fn_2_180A60, 0, ""),
    GM_TEST(fn_2_181090, 0, ""), GM_TEST(fn_2_181760, 0, "kk"), GM_TEST(fn_2_181B10, 0, "w"), GM_TEST(fn_2_181B30, 0, ""),
    GM_TEST(fn_2_181ED0, 0, ""), GM_TEST(fn_2_181EE0, 0, "!R"), GM_TEST(fn_2_181F30, 0, "!R"),
    GM_TEST(fn_2_182060, 0, ""), GM_TEST(fn_2_182070, 0, ""),
};
static void sp_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SP_SCRATCH_LEN; a += 4) gm_set_u32(SP_SCRATCH + a, gm_rand() & gm_rand());
    gm_set_u32(SP_SCRATCH + 392, gm_rand() % 2 ? SP_S_OTHER : 0);  /* (the list: this -> other -> end) */
    gm_set_u32(SP_S_OTHER + 392, 0);
    gm_set_u32(SP_SCRATCH + 460, SP_S_MDL); gm_set_u32(SP_S_MDL + 4, SP_S_DATA - 300);   /* (+ 337 inside) */
    gm_set_u8(SP_S_DATA - 300 + 337, (uint8_t)(gm_rand() % 4));
    const uint32_t cap = 1 + gm_rand() % 6;                          /* (the ring: up to 6 entries) */
    gm_set_u32(SP_S_RING + 4, cap); gm_set_u32(SP_S_RING + 8, SP_S_DATA);
    gm_set_u32(SP_S_RING + 12, gm_rand() % (cap + 1)); gm_set_u32(SP_S_RING + 16, gm_rand() % cap);
}
static uint32_t sp_arg(char k) {
    if (k == 'k') return gm_rand() % 4;
    if (k == 'w') return gm_rand() % 4;
    if (k == 'R') return SP_S_RING;
    return 0xDEADBEEFu;
}
void gm_wmsub_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmsub")) return;
    const gptr r[] = { SP_SCRATCH, SP_SCRATCH_LEN };
    const gm_selftest_t t = { "wmsub", sp_tests, (int)(sizeof sp_tests / sizeof *sp_tests), 300, r, 1, sp_randomize, sp_arg };
    gm_selftest(GM_PASS, &t);
}
