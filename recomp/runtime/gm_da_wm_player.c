/* gm_da_wm_player.c - daWmPlayer_c, the world map's player (d_basesNP, linked 0x809027D0-0x8090CE1C;
 * its DOL functions are in gm_wm_player.c): the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_wm-player.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * daWmPlayer_c (a dWmDemoActor_c; vtable 0x80989408, ms_instance): the players on the map, a list
 * from the instance (+ 388 the next), each with its model manager (dPyMdlMng_c, + 460 / + 464),
 * position (+ 172), point and next point (+ 556 / + 560), its proc (+ 636: an index into the 12
 * member-function pointers at 0x8093D760, run every frame), and the cutscene commands
 * (processCutsceneCommand: their first frame and the frames after - two switches over the
 * commands). No upstream source: named by the vtable, the proc table and by use.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos; the jump tables as switches over the case address CTR holds), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives.
 * Names (wm-names): every function named by use (from NSMBW-Decomp where it has one); a comment
 * that starts "probably" reads the function's calls and fields, not every branch of it. The
 * main this-fields are #defines (AC_ / DA_ as gm_wm_demo_actor.c names them, the class's own by use).
 */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WP_SIZE             0x310       /* (what the natives touch of the object) */
#define AC_POS              172         /* mVec3_c: the position (dWmActor_c) */
/* the constants (r2), addresses and fields the bodies use */
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80377DEC          0x80377DECu /* (by use) */
#define D_80429C30          0x80429C30u /* (by use) */
#define D_8093C254          0x8093C254u /* (by use) */
#define D_80987BE4          0x80987BE4u /* (by use) */
#define D_809A0DD8          0x809A0DD8u /* (by use) */
#define D_809A0DF0          0x809A0DF0u /* (by use) */
#define D_809A0E0C          0x809A0E0Cu /* (by use) */
#define D_809A2398          0x809A2398u /* (by use) */
#define D_80B8E328          0x80B8E328u /* (by use) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance */
#define F_0                 0x8093D7F0u /* 0f */
#define F_0_05              0x8093D854u /* 0.05f */
#define F_0_3               0x8093D800u /* 0.3f */
#define F_0_75              0x8093D758u /* 0.75f */
#define F_0_95              0x8093D838u /* 0.95f */
#define F_1                 0x8093D754u /* 1f */
#define F_100               0x8042D0BCu /* 100f */
#define F_1000              0x8093D8F8u /* 1000f */
#define F_100_8C8           0x8093D8C8u /* 100f */
#define F_15                0x8093D7F4u /* 15f */
#define F_50                0x8042D0C0u /* 50f */
#define F_60                0x8093D834u /* 60f */
#define F_7                 0x8042D0B0u /* 7f */
#define F_9999              0x80B75C88u /* 9999f */
#define F_M10               0x8093D818u /* -10f */
#define F_M20               0x8042D0B8u /* -20f */
#define F_M7                0x8042D0B4u /* -7f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define PAD_CORE_P          0x8042A468u /* mPad::g_currentCore */
#define PL_SE_POS           0x8042A19Eu /* (by use, gm_wm_player.c) */
#define PL_TABLE            0x8031D39Cu /* (by use: daWmPlayer_c's static tables, gm_wm_player.c) */
#define PY_PLAYER_ENTRY     0x80354E50u /* daPyMng_c::mPlayerEntry[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance */
#define WCAMERA_P           0x8042A284u /* dWCamera_c::m_instance */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define WM_SCENE_NO         0x8042A24Eu /* u8 dScWMap_c::m_SceneNo */
#define WM_SC_BYTE          0x8042A248u /* u8 (dScWMap_c's, by use) */
#define WM_WORLD_NO         0x8042A24Du /* u8 dScWMap_c::m_WorldNo */

/* the fields: dBaseActor_c / dWmDemoActor_c's (named as gm_wm_demo_actor.c names them) and the
   class's own, by use (wm-names) */
#define AC_VTABLE           96          /* (dBase_c's vtable pointer) */
#define AC_LAST_POS         184         /* mVec3_c mLastPos */
#define AC_SCALE            220         /* mVec3_c mScale */
#define AC_SPEED_Y          236         /* mSpeed.y */
#define AC_ANG_X            256         /* s16 mAngle.x (.y + 2, .z + 4) */
#define AC_ANG_Y            258         /* s16 mAngle.y */
#define AC_ANG3D_X          262         /* s16 mAngle3D.x (.y + 2, .z + 4) */
#define AC_ANG3D_Y          264         /* s16 mAngle3D.y */
#define AC_SPEED_F          268         /* mSpeedF */
#define AC_ACCEL_Y          276         /* mAccelY */
#define AC_MAX_FALL         280         /* mMaxFallSpeed */
#define DA_CUT_END          313         /* bool dWmDemoActor_c::mIsCutEnd */
#define PY_MDL_MNG_MDL      4           /* dPyMdlMng_c: its model (dPyMdlBase_c *) */
#define PL_ON               292         /* u8: the player is on (by use) */
#define PL_NEXT             388         /* the player behind (the list from daWmPlayer_c, by use) */
#define PL_PREV             392         /* the player in front (by use) */
#define PL_WALKING          396         /* u8: walking (by use) */
#define WP_MDL_MNG          460         /* dPyMdlMng_c (in the object) */
#define WP_TARGET_ANG       472         /* s16 [3]: the target angle (by use) */
#define WP_PROC             552         /* the proc: an index into the table at 0x8093D760 (by use) */
#define WP_POINT            556         /* the current point (an index, by use) */
#define WP_NEXT_POINT       560         /* the next point (by use) */
#define WP_DIR              572         /* the walk's direction: the link slot (by use) */
#define WP_ANM_KIND         592         /* the animation kind (by use) */
#define WP_PAD              600         /* u8: the pad's directions held (by use) */
#define WP_PAD_TRIG         601         /* u8: .. pressed (by use) */
#define WP_MODE             636         /* how the map was entered (by use) */
#define WP_WALK_KIND        648         /* the walk kind (by use) */
#define WP_CUT_SCALE        664         /* float: the scale the cut sets (by use) */
#define WP_WAIT_WALK        696         /* u8: waiting for the others' walks (by use) */

/* 0x809027D0: daWmPlayer_c::daWmPlayer_c (by use): dWmDemoActor_c, the model manager (dPyMdlMng_c), the fields */
static void wp_ctor(GM_CTX) {
    I2_FN(0x809027D0u);
    NV_R(30, R(3));
    BL(0x809027ECu, hle_fn_800F5FD0);
    R(5) = 0x80990000u;
    R(0) = -1;
    R(5) = R(5) - 27640;
    NV_R(31, 0);
    R(6) = 1;
    gm_set_u8(R(30) + PL_WALKING, (uint8_t)R(31));
    R(3) = R(30) + 460;
    R(4) = 0;
    gm_set_u8(R(30) + 424, (uint8_t)R(6));
    gm_set_u32(R(30) + 456, R(0));
    gm_set_u32(R(30) + 428, R(0));
    gm_set_u32(R(30) + 432, R(0));
    gm_set_u32(R(30) + AC_VTABLE, R(5));
    BL(0x80902824u, __ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e_800D6CC0);
    R(5) = 0x80370000u;
    R(3) = 0x80940000u;
    R(4) = R(5) + 32200;
    LFS(3, D_80377DC8);
    LFS(1, R(4) + 8);
    R(5) = 6;
    LFS(2, R(4) + 4);
    R(0) = 2;
    LFS(0, F_1);
    R(4) = 0x80430000u;
    STFS(R(30) + 496, 3);
    R(3) = R(30);
    STFS(R(30) + 500, 2);
    STFS(R(30) + 504, 1);
    gm_set_u32(R(30) + WP_DIR, R(5));
    gm_set_u32(R(30) + 576, R(5));
    gm_set_u8(R(30) + 602, (uint8_t)R(31));
    gm_set_u8(R(30) + 603, (uint8_t)R(31));
    gm_set_u32(R(30) + WP_MODE, R(31));
    STFS(R(30) + WP_CUT_SCALE, 0);
    gm_set_u32(R(30) + 736, R(0));
    gm_set_u8(R(30) + 764, (uint8_t)R(31));
    gm_set_u32(WM_PLAYER_P, R(30));
    gm_set_u32(R(30) + 668, R(31));
}

/* 0x809028A0: daWmPlayer_c::~daWmPlayer_c (this, flags) */
static void wp_dtor(GM_CTX) {
    I2_FN(0x809028A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 0x80990000u;
    R(4) = 0x80430000u;
    R(5) = R(5) - 27640;
    gm_set_u32(R(3) + 96, R(5));
    R(0) = 0;
    gm_set_u32(WM_PLAYER_P, R(0));
    R(3) = gm_u32(R(3) + 668);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 4);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80902900u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 460;
    R(4) = -1;
    BL(0x8090290Cu, hle___dt__11dPyMdlMng_cFv);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x80902924u, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x80902930u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8090293Cu, hle_fn_800F2770);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8090294Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80902970: create (vtable): the models, the players' list, the start point, the first proc */
static void wp_create(GM_CTX) {
    I2_FN(0x80902970u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    st16(base, (R(3) + AC_ANG_Y), R(0));
    R(3) = 0;
    BL(0x80902994u, fn_8016F430);
    R(3) = R(31);
    BL(0x8090299Cu, hle_fn_2_196190);
    R(3) = R(31);
    BL(0x809029A4u, hle_fn_2_1953A0);
    R(0) = 1;
    gm_set_u8(R(31) + PL_ON, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x809029B4u, hle_fn_2_195BE0);
    R(3) = R(31);
    BL(0x809029BCu, hle_fn_2_195430);
    R(3) = R(31);
    BL(0x809029C4u, hle_fn_2_196730);
    R(3) = R(31);
    BL(0x809029CCu, hle_fn_2_1954B0);
    R(3) = R(31);
    BL(0x809029D4u, hle_fn_2_199DF0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x809029F0: execute (vtable) */
static void wp_execute(GM_CTX) {
    I2_FN(0x809029F0u);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS);
    LFS(1, R(3) + AC_POS + 4);
    LFS(0, R(3) + AC_POS + 8);
    STFS(R(3) + 720, 2);
    STFS(R(3) + 724, 1);
    STFS(R(3) + 728, 0);
    BL(0x80902A20u, hle_fn_2_195500);
    R(3) = R(31);
    BL(0x80902A28u, hle_fn_2_195800);
    R(3) = R(31);
    BL(0x80902A30u, hle_fn_2_195900);
    R(3) = R(31);
    BL(0x80902A38u, hle_fn_2_195980);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + WP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    R(5) = gm_u32(R(31) + WP_NEXT_POINT);
    BL(0x80902A4Cu, hle_fn_2_175610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 668);
        R(0) = gm_u32(R(3) + 120);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 112);
            R(0) = R(3) & 0x20u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x40u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x80902A80u, hle_fn_2_19A2C0);
                    gm_set_u32(R(31) + 576, R(3));
                }
            }
        }
    }
    R(3) = gm_u32(R(31) + 668);
    BL(0x80902A8Cu, hle_fn_4_55FC0);
    R(3) = R(31);
    BL(0x80902A94u, hle_fn_2_19BCD0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80902AA0u, hle_fn_80101110);
    }
    R(3) = R(31);
    BL(0x80902AA8u, hle_fn_2_195B20);
    R(0) = 0;
    gm_set_u8(R(31) + WP_PAD, (uint8_t)R(0));
    R(3) = 1;
    gm_set_u8(R(31) + WP_PAD_TRIG, (uint8_t)R(0));
}

/* 0x80902AD0: draw (vtable): the model */
static void wp_draw(GM_CTX) {
    I2_FN(0x80902AD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 460;
    BL(0x80902AECu, hle_draw__11dPyMdlMng_cFv);
    R(0) = gm_u8(R(31) + 424);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80320000u;
        R(3) = 0x80940000u;
        R(4) = R(4) - 11364;
        LFS(1, F_0_75);
        LFS(0, R(4) + 24);
        LFS(2, R(31) + AC_SCALE);
        FS(0, F(1) * F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x80902B28u, hle_fn_800F6920);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80902B40: doDelete (vtable): 1 */
static void wp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80902B50: the player's model: dPyMdlMng_c::create (the character, its power-up), the wait animation, the "character_SV" shadow (by use) */
static void wp_createModel(GM_CTX) {
    I2_FN(0x80902B50u);
    R(5) = 0x80350000u;
    R(4) = 0x80350000u;
    R(5) = R(5) + 20080;
    R(6) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + 460;
    R(0) = gm_u32(PY_PLAYER_TYPE);
    R(4) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(5) + R(0));
    R(5) = R(0) & 0xFFu;
    BL(0x80902B90u, create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e_800D6DF0);
    R(3) = R(31);
    R(4) = 0;
    R(5) = -1;
    BL(0x80902BA0u, hle_fn_2_199840);
    R(4) = 0x80990000u;
    R(5) = 0x80990000u;
    R(4) = R(4) - 29192;
    R(3) = R(31);
    R(6) = R(4);
    R(5) = R(5) - 29176;
    R(7) = 1;
    BL(0x80902BC0u, hle_fn_800F6710);
}

/* 0x80902BE0: the three sub players (WM_SUBPLAYER) created, one per other player, linked into the list at + 388 (by use) */
static void wp_createSubPlayers(GM_CTX) {
    I2_FN(0x80902BE0u);
    R(0) = 0;
    NV_R(30, 1);
    NV_R(29, R(3));
    NV_R(31, R(29));
    gm_set_u32(R(3) + PL_PREV, R(0));
    for (;;) {
        R(4) = R(29);
        R(5) = R(30);
        R(3) = 661;
        R(6) = 0;
        R(7) = 0;
        BL(0x80902C24u, hle_fn_800F2A00);
        gm_set_u32(R(31) + 388, R(3));
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        gm_set_u32(R(3) + 392, R(31));
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(3) + 388, R(0));
}

/* 0x80902C60: the players' entries updated, then each sub player placed at its point (pb_placeAtPoint) (by use) */
static void wp_placeSubPlayers(GM_CTX) {
    I2_FN(0x80902C60u);
    NV_R(31, R(3));
    BL(0x80902C78u, hle_fn_2_195500);
    NV_R(31, gm_u32(R(31) + 388));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x80902C88u, hle_fn_2_17E130);
        NV_R(31, gm_u32(R(31) + 388));
    }
}

/* 0x80902CB0: daPyMng_c::mPlayerEntry from the players in the game (dInfo_c + 900 == 3), each sub player on or off (wp_setSubPlayerOn), the single-player switch (by use) */
static void wp_updateEntries(GM_CTX) {
    I2_FN(0x80902CB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(INFO_P));
    BL(0x80902CD4u, hle_CheckIfSinglePlayer);
    NV_R(24, 0x80350000u);
    NV_R(27, R(3));
    NV_R(24, R(24) + 20048);
    NV_R(25, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(25);
        R(5) = 0;
        R(6) = 0;
        BL(0x80902CFCu, hle_fn_2_195690);
        NV_R(25, R(25) + 1);
        gm_set_u32(R(24) + 0, R(28));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(24, R(24) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(5) = 0x80350000u;
    R(4) = 0x80350000u;
    R(4) = R(4) + 20064;
    NV_R(28, 1);
    R(3) = R(5) + 20048;
    NV_R(29, 0x809A0000u);
    gm_set_u32(PY_PLAYER_ENTRY, R(28));
    NV_R(26, R(4) + 4);
    NV_R(25, R(31) + 4);
    NV_R(24, R(3) + 4);
    NV_R(29, R(29) + 3552);
    NV_R(23, 1);
    for (;;) {
        R(0) = gm_u32(R(25) + 900);
        R(4) = gm_u32(R(26) + 0);
        if (CMPS(R(0), 3) == 0) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(24) + 0, R(28));
            R(0) = gm_u32(R(29) + R(0));
            if (CMPS(R(0), 3) != 0) {
                R(3) = R(30);
                R(5) = 1;
                R(6) = 1;
                BL(0x80902D74u, hle_fn_2_195690);
            } else {
                R(3) = R(30);
                R(5) = 1;
                R(6) = 0;
                BL(0x80902D88u, hle_fn_2_195690);
            }
        }
        NV_R(23, R(23) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(24, R(24) + 4);
        NV_R(26, R(26) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    BL(0x80902DA4u, hle_CheckIfSinglePlayer);
    if (CMPU(R(27), R(3)) != 0) {
        if (CMPS(R(27), 0) != 0) {
            BL(0x80902DB8u, fn_2_16ADC0_808D8570);
        } else {
            BL(0x80902DC0u, hle_fn_800FD0B0);
            BL(0x80902DC4u, fn_2_16AE40_808D85F0);
        }
    }
    R(5) = 0x80350000u;
    R(6) = 0x809A0000u;
    R(5) = R(5) + 20064;
    R(3) = 0x80320000u;
    R(4) = gm_u32(R(5) + 4);
    R(6) = R(6) + 3552;
    R(7) = gm_u32(R(31) + 904);
    R(3) = R(3) - 11364;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(6) + R(4), R(7));
    R(11) = sp + 48;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(5) + 12);
    R(5) = gm_u32(R(31) + 908);
    gm_set_u32(R(6) + R(4), R(5));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(31) + 912);
    gm_set_u32(R(6) + R(0), R(4));
    R(4) = gm_u32(R(30) + PL_NEXT);
    gm_set_u32(R(4) + 660, R(3));
    R(4) = gm_u32(R(4) + 388);
    gm_set_u32(R(4) + 660, R(3));
    R(4) = gm_u32(R(4) + 388);
    gm_set_u32(R(4) + 660, R(3));
}

/* 0x80902E40: (this, player, on, show): the sub player of that character turned on or off, its sound (by use) */
static void wp_setSubPlayerOn(GM_CTX) {
    I2_FN(0x80902E40u);
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + PL_NEXT));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(28);
        BL(0x80902E7Cu, hle_fn_2_181B10);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(29), 0) != 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                R(0) = 1;
                gm_set_u8(R(31) + 292, (uint8_t)R(0));
                if (CR_BIT(ctx, 2)) break;
                R(3) = R(31);
                BL(0x80902EA4u, hle_fn_2_181B70);
                break;
            }
            R(0) = 0;
            gm_set_u8(R(31) + 292, (uint8_t)R(0));
            break;
        }
        NV_R(31, gm_u32(R(31) + 388));
    }
}

/* 0x80902EE0: probably (this, player): the sub player whose model is that player's (by use) */
static void wp_subPlayerOf(GM_CTX) {
    I2_FN(0x80902EE0u);
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + PL_NEXT));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(28);
        BL(0x80902F1Cu, hle_fn_2_181B10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 460);
            R(4) = R(29);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 48);
            ctx->ctr = R(12);
            { ctx->lr = 0x80902F40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(30), 0) == 0) break;
            R(3) = gm_u32(R(31) + 460);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 64);
            ctx->ctr = R(12);
            { ctx->lr = 0x80902F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(31) + 460);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 72);
            ctx->ctr = R(12);
            { ctx->lr = 0x80902F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        }
        NV_R(31, gm_u32(R(31) + 388));
    }
}

/* 0x80902FB0: probably each frame: the characters' models by daPyMng_c::mPlayerType and the star mode (by use) */
static void wp_updateCharacters(GM_CTX) {
    I2_FN(0x80902FB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x809A0000u;
    R(4) = 0x80430000u;
    NV_R(28, gm_u32(D_809A2398));
    NV_R(26, R(3));
    NV_R(29, gm_u32(INFO_P));
    BL(0x80902FDCu, hle_isPlayerStarMode__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(26) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 64);
        ctx->ctr = R(12);
        { ctx->lr = 0x80902FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(26) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090300Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(28);
    R(4) = 0;
    BL(0x80903018u, fn_2_1C3A40_809311F0);
    R(4) = R(3);
    R(3) = gm_u32(R(26) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ctx->lr = 0x80903030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80350000u;
    NV_R(31, 0x80350000u);
    R(3) = R(3) + 20064;
    NV_R(30, R(29) + 4);
    NV_R(29, R(3) + 4);
    NV_R(31, R(31) + 20096);
    NV_R(27, 1);
    for (;;) {
        R(0) = gm_u32(R(30) + 900);
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x80903064u, fn_2_1C3A40_809311F0);
            R(4) = gm_u32(R(29) + 0);
            R(5) = R(3);
            R(3) = R(26);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(31) + R(0));
            R(6) = R(0) & 0x1u;
            BL(0x80903080u, hle_fn_2_195730);
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x809030B0: the scale (+ 220 ..) by the cut's ratio (+ 664, dCsSeqMng_c) (by use) */
static void wp_scaleByCut(GM_CTX) {
    I2_FN(0x809030B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(CS_SEQ_MNG_P);
    BL(0x809030D0u, FUN_80915600__11dCsSeqMng_cFv_80915610);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + WP_PROC);
        if (CMPS(R(0), 9) != 0) {
            LFS(2, R(31) + WP_CUT_SCALE);
            LFS(0, R(31) + AC_SCALE + 8);
            LFS(1, R(31) + AC_SCALE + 4);
            FS(3, F(0) * F(2));
            LFS(0, R(31) + AC_SCALE);
            FS(1, F(1) * F(2));
            FS(0, F(0) * F(2));
            STFS(sp + 16, 3);
            STFS(sp + 8, 0);
            STFS(sp + 12, 1);
            STFS(R(31) + AC_SCALE, 0);
            STFS(R(31) + AC_SCALE + 4, 1);
            STFS(R(31) + AC_SCALE + 8, 3);
        }
    }
}

/* 0x80903130: each frame: the proc (+ 552) through the table at 0x8093D760 (__ptmf_scall), then the cut, the footsteps, the facing (by use) */
static void wp_procStep(GM_CTX) {
    I2_FN(0x80903130u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(CS_SEQ_MNG_P));
    BL(0x80903160u, hle_fn_2_19AFF0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + WP_PROC);
        R(4) = 0x80940000u;
        R(4) = R(4) - 10400;
        R(3) = R(29);
        R(0) = ((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x80903184u, __ptmf_scall_802DCBFC);
    }
    R(3) = R(31);
    BL(0x80903190u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(29) + AC_VTABLE);
    R(4) = R(3);
    R(3) = R(29);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x809031ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    BL(0x809031B4u, hle_isFootStepTiming__12dPyMdlBase_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(3) = R(3) + 40;
        BL(0x809031C8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(4) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        FU(2) = FU(1);
        R(3) = gm_u32(R(29) + 736);
        LFS(0, R(4) + 88);
        R(4) = gm_u32(R(29) + WP_ANM_KIND);
        FU(1) = FU(0);
        BL(0x809031E4u, hle_fn_80100CA0);
        if (CMPS(R(3), 0) == 0) skip_1 = 1;
    }
    if (!skip_1) {
        R(3) = R(31);
        BL(0x809031F4u, hle_GetCutName__11dCsSeqMng_cFv);
        if (CMPS(R(3), 66) != 0) {
            R(3) = 0x80430000u;
            LFS(31, R(29) + AC_SPEED_F);
            NV_R(31, gm_u32(SE_P));
            NV_R(30, gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL));
            R(3) = gm_u32(R(29) + 736);
            R(4) = gm_u32(R(29) + WP_ANM_KIND);
            BL(0x80903218u, hle_fn_80100BD0);
            FU(1) = FU(31);
            R(4) = R(3);
            R(5) = gm_u8(R(30) + 337);
            R(3) = R(31);
            R(6) = gm_u8(R(30) + 338);
            BL(0x80903230u, hle_fn_80105060);
        }
    }
    R(0) = gm_u32(R(29) + WP_ANM_KIND);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 22);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 139) != 0) skip_2 = 1;
    }
    int skip_3 = 0;
    if (!skip_2) {
        R(0) = gm_u32(R(29) + 456);
        if (CMPS(R(0), 0) >= 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            R(7) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 11;
            R(6) = gm_u8(R(7) + 337);
            R(5) = 0;
            R(7) = gm_u8(R(7) + 338);
            BL(0x80903270u, hle_fn_801051C0);
            gm_set_u32(R(29) + 456, R(3));
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(3) = R(29);
        BL(0x80903280u, hle_fn_800FDCF0);
    }
    R(3) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(3) = gm_u8(R(3) + 338);
    BL(0x8090328Cu, hle_fn_80100A00);
    F(0) = frsp(F(1));
    STFS(sp + 8, 1);
    STFS(R(29) + 740, 0);
    STFS(R(29) + 744, 0);
    STFS(R(29) + 748, 0);
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 44));
    NV_R(30, gm_u32(sp + 40));
    NV_R(29, gm_u32(sp + 36));
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
}

/* 0x809032D0: the model manager's position, angle and scale, play (by use) */
static void wp_calcModel(GM_CTX) {
    I2_FN(0x809032D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80320000u;
    R(4) = R(4) - 11364;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    LFS(1, R(4) + 176);
    R(0) = gm_u8(R(5) + 338);
    R(0) = ((int32_t)R(0) * 12);
    R(4) = R(4) + R(0);
    LFS(2, R(4) + 36);
    LFS(3, R(4) + 40);
    LFS(4, R(4) + 44);
    BL(0x80903310u, hle_fn_800F6810);
    LFS(0, R(31) + AC_POS + 8);
    R(3) = R(31) + 460;
    LFS(1, R(31) + AC_POS + 4);
    R(4) = sp + 28;
    LFS(2, R(31) + AC_POS);
    R(5) = sp + 8;
    STFS(sp + 28, 2);
    R(6) = sp + 16;
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(0, R(31) + AC_SCALE + 8);
    LFS(1, R(31) + AC_SCALE + 4);
    LFS(2, R(31) + AC_SCALE);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X));
    st16(base, sp + 8, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_Y));
    st16(base, sp + 10, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X + 4));
    st16(base, sp + 12, R(0));
    BL(0x8090336Cu, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
    R(3) = R(31) + 460;
    BL(0x80903374u, hle_play__11dPyMdlMng_cFv);
}

/* 0x80903390: probably at create: the path from the start (or the point the course returned to) to the current point, the camera and the route objects (by use) */
static void wp_createPath(GM_CTX) {
    I2_FN(0x80903390u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(31, 0x80990000u);
    NV_R(30, gm_u32(WM_MAP_P));
    NV_R(29, R(3));
    NV_R(31, R(31) - 29256);
    R(0) = gm_u32(R(30) + 13196);
    R(0) = ((int32_t)R(0) * 3064);
    R(3) = R(30) + R(0);
    R(3) = R(3) + 416;
    BL(0x809033CCu, fn_800F0FC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_4 = 0;
    int skip_5 = 0;
    int skip_6 = 0;
    int skip_7 = 0;
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) == 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            if (CMPS(R(3), 2) == 0) {
                skip_5 = 1;
            }
            if (!skip_5) {
                if (CMPS(R(3), 3) == 0) {
                    skip_6 = 1;
                }
                if (!skip_6) {
                    if (CMPS(R(3), 4) == 0) {
                        skip_7 = 1;
                    }
                    if (!skip_7) skip_8 = 1;
                }
            }
        }
    }
    int skip_9 = 0;
    if (!skip_8) {
        if (!skip_7) {
            if (!skip_6) {
                if (!skip_5) {
                    if (!skip_4) {
                        R(3) = 644;
                        BL(0x80903400u, __nw__FUl_802B9210);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x8090340Cu, fn_4_51BF0_80B6E640);
                        }
                        gm_set_u32(R(29) + 668, R(3));
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        R(3) = 648;
                        BL(0x8090341Cu, __nw__FUl_802B9210);
                        if (CMPS(R(3), 0) != 0) {
                            BL(0x80903428u, fn_4_51D90_80B6E7E0);
                        }
                        R(0) = 2;
                        gm_set_u32(R(29) + 668, R(3));
                        gm_set_u32(R(29) + 576, R(0));
                        skip_9 = 1;
                    }
                }
                if (!skip_9) {
                    R(3) = 648;
                    BL(0x80903440u, __nw__FUl_802B9210);
                    if (CMPS(R(3), 0) != 0) {
                        BL(0x8090344Cu, hle_fn_4_536D0);
                    }
                    R(0) = 5;
                    gm_set_u32(R(29) + 668, R(3));
                    gm_set_u32(R(29) + 576, R(0));
                    skip_9 = 1;
                }
            }
            if (!skip_9) {
                R(3) = 644;
                BL(0x80903464u, __nw__FUl_802B9210);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x80903470u, fn_4_55200_80B71C50);
                }
                R(0) = 2;
                gm_set_u32(R(29) + 668, R(3));
                gm_set_u32(R(29) + 576, R(0));
                skip_9 = 1;
            }
        }
        if (!skip_9) {
            R(3) = 648;
            BL(0x80903488u, __nw__FUl_802B9210);
            if (CMPS(R(3), 0) != 0) {
                BL(0x80903494u, hle_fn_4_554D0);
            }
            R(0) = 5;
            gm_set_u32(R(29) + 668, R(3));
            gm_set_u32(R(29) + 576, R(0));
            skip_9 = 1;
        }
    }
    if (!skip_9) {
        R(3) = 644;
        BL(0x809034ACu, __nw__FUl_802B9210);
        if (CMPS(R(3), 0) != 0) {
            BL(0x809034B8u, fn_4_553A0_80B71DF0);
        }
        gm_set_u32(R(29) + 668, R(3));
    }
    R(3) = R(30);
    BL(0x809034C4u, hle_fn_801002F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(25, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(25, 0x80430000u);
        NV_R(25, R(25) - 23992);
    }
    R(3) = 0x10000u;
    R(5) = gm_u32(R(30) + 13196);
    R(0) = R(3) + 25880;
    R(4) = gm_u32(R(29) + WP_POINT);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x809034F8u, hle_fn_800F56B0);
    R(6) = R(3);
    R(3) = R(29);
    R(5) = R(25);
    R(4) = sp + 8;
    BL(0x8090350Cu, hle_fn_2_196060);
    R(3) = gm_u32(R(29) + 668);
    R(4) = sp + 8;
    BL(0x80903518u, hle_fn_4_56920);
    R(3) = sp + 8;
    BL(0x80903520u, hle_fn_800F5A80);
    R(0) = gm_u32(R(29) + WP_MODE);
    if (CMPS(R(0), 12) != 0) {
        if (CMPS(R(0), 9) != 0) {
            R(3) = 0x80430000u;
            R(0) = 0;
            gm_set_u8(WM_SC_BYTE, (uint8_t)R(0));
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x5u) == 0) {
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(29) + WP_POINT);
        R(6) = gm_u32(INFO_P);
        R(3) = R(29);
        R(4) = sp + 8;
        R(6) = gm_u32(R(6) + 72);
        BL(0x80903560u, hle_fn_2_195EC0);
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u8(WM_SC_BYTE, (uint8_t)R(0));
        R(11) = sp + 64;
        return;
    }
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30);
        R(4) = R(31) + 96;
        BL(0x80903578u, hle_fn_801002C0);
        NV_R(26, R(3));
        R(3) = R(30);
        R(4) = R(31) + 104;
        BL(0x80903588u, hle_fn_801002C0);
        NV_R(27, R(3));
        R(3) = R(30);
        R(4) = R(31) + 112;
        BL(0x80903598u, hle_fn_801002C0);
        NV_R(28, R(3));
        R(3) = R(30);
        R(4) = R(31) + 120;
        BL(0x809035A8u, hle_fn_801002C0);
        R(4) = 0x80430000u;
        R(5) = -1;
        R(4) = gm_u32(R(4) - 24708);
        NV_R(25, gm_u32(R(4) + 72));
        cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(26));
        int skip_10 = 0;
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31) + 128;
            BL(0x809035CCu, hle_fn_801002C0);
            R(5) = R(3);
            skip_10 = 1;
        }
        if (!skip_10) {
            if (CMPS(R(25), R(27)) == 0) {
                R(3) = R(30);
                R(4) = R(31) + 136;
                BL(0x809035E8u, hle_fn_801002C0);
                R(5) = R(3);
                skip_10 = 1;
            }
            if (!skip_10) {
                if (CMPS(R(25), R(28)) == 0) {
                    R(3) = R(30);
                    R(4) = R(31) + 144;
                    BL(0x80903604u, hle_fn_801002C0);
                    R(5) = R(3);
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPS(R(25), R(3)) == 0) {
                        R(3) = R(30);
                        R(4) = R(31) + 152;
                        BL(0x80903620u, hle_fn_801002C0);
                        R(5) = R(3);
                    }
                }
            }
        }
        R(3) = R(29);
        R(6) = R(25);
        R(4) = sp + 8;
        BL(0x80903634u, hle_fn_2_195EC0);
    } else {
        R(4) = 0x80940000u;
        R(3) = gm_u32(R(29) + 668);
        LFS(0, F_0);
        STFS(R(3) + 400, 0);
    }
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u8(WM_SC_BYTE, (uint8_t)R(0));
    R(11) = sp + 64;
}

/* 0x80903670: probably (this, from, to): a route's points between two points (dCsvData_c::findSubRoutesForRoute ..) (by use) */
static void wp_buildRoute(GM_CTX) {
    I2_FN(0x80903670u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(7) = 0x80430000u;
    NV_R(30, 0x10000u);
    NV_R(26, gm_u32(WM_MAP_P));
    NV_R(28, R(3));
    NV_R(29, R(4));
    R(0) = R(30) + 25880;
    R(3) = gm_u32(R(26) + 13196);
    R(4) = R(5);
    NV_R(24, R(6));
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(26) + R(0);
    NV_R(31, R(3) + 13204);
    R(3) = R(31);
    BL(0x809036BCu, hle_fn_800F56B0);
    R(4) = gm_u32(R(26) + 13196);
    R(0) = R(30) + 25880;
    NV_R(27, R(3));
    R(0) = ((int32_t)R(4) * (int32_t)R(0));
    R(4) = R(24);
    NV_R(25, R(27));
    R(3) = R(26) + R(0);
    R(3) = R(3) + 13204;
    BL(0x809036E0u, hle_fn_800F56B0);
    NV_R(26, R(3));
    R(3) = R(29);
    NV_R(24, R(26));
    NV_R(30, 0);
    R(4) = 160;
    BL(0x809036F8u, hle_fn_800F59E0);
    R(3) = R(31);
    R(4) = R(27);
    R(5) = R(26);
    R(6) = R(29);
    R(7) = 160;
    R(8) = 1;
    BL(0x80903714u, hle_fn_800F5C10);
    R(0) = gm_u32(R(29) + 20);
    if (CMPS(R(0), 10000) > 0) {
        NV_R(24, R(27));
        NV_R(25, R(26));
        R(3) = R(31);
        R(4) = R(26);
        R(5) = R(27);
        R(6) = R(29);
        NV_R(30, 1);
        R(7) = 160;
        R(8) = 1;
        BL(0x80903748u, hle_fn_800F5C10);
        R(0) = gm_u32(R(29) + 20);
        if (CMPS(R(0), 10000) > 0) {
            R(3) = R(29);
            BL(0x8090375Cu, hle_fn_800F5A80);
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
    }
    R(3) = R(31);
    R(4) = R(25);
    R(5) = R(24);
    R(6) = R(29);
    R(7) = 160;
    R(8) = 1;
    BL(0x80903780u, hle_fn_800F5A90);
    R(6) = gm_u32(R(29) + 16);
    R(4) = R(25);
    R(7) = gm_u32(R(29) + 12);
    R(5) = 5;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(6) + 1;
    R(0) = R(0) + R(6);
    gm_set_u32(R(29) + 16, R(3));
    R(3) = R(7) + R(0);
    BL(0x809037A8u, strncpy_802E19F8);
    R(3) = R(31);
    R(4) = R(29);
    BL(0x809037B4u, hle_fn_800F5E60);
    R(6) = gm_u32(R(29) + 16);
    R(4) = R(24);
    R(7) = gm_u32(R(29) + 12);
    R(5) = 5;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(6) + 1;
    R(0) = R(0) + R(6);
    gm_set_u32(R(29) + 16, R(3));
    R(3) = R(7) + R(0);
    BL(0x809037DCu, strncpy_802E19F8);
    R(3) = gm_u32(R(28) + 668);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x809037ECu, fn_4_569A0_80B733F0);
    R(3) = R(29);
    BL(0x809037F4u, hle_fn_800F5A80);
    R(3) = 1;
    R(11) = sp + 48;
}

/* 0x80903810: probably (this, path, to): the path's route to a point, reversed if needed (by use) */
static void wp_buildRouteTo(GM_CTX) {
    I2_FN(0x80903810u);
    R(3) = 0x80430000u;
    NV_R(31, R(4));
    R(4) = 160;
    NV_R(29, R(6));
    NV_R(28, R(5));
    R(7) = gm_u32(WM_MAP_P);
    R(3) = 0x10000u;
    R(0) = R(3) + 25880;
    R(5) = gm_u32(R(7) + 13196);
    R(3) = R(31);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(5) = R(7) + R(0);
    NV_R(30, R(5) + 13204);
    BL(0x80903864u, hle_fn_800F59E0);
    R(3) = R(30);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(31);
    R(7) = 160;
    R(8) = 1;
    BL(0x80903880u, hle_fn_800F5C10);
    R(3) = R(30);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(31);
    R(7) = 160;
    R(8) = 1;
    BL(0x8090389Cu, hle_fn_800F5A90);
    R(6) = gm_u32(R(31) + 16);
    R(4) = R(28);
    R(7) = gm_u32(R(31) + 12);
    R(5) = 5;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(6) + 1;
    R(0) = R(0) + R(6);
    gm_set_u32(R(31) + 16, R(3));
    R(3) = R(7) + R(0);
    BL(0x809038C4u, strncpy_802E19F8);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x809038D0u, hle_fn_800F5E60);
    R(6) = gm_u32(R(31) + 16);
    R(4) = R(29);
    R(7) = gm_u32(R(31) + 12);
    R(5) = 5;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(3) = R(6) + 1;
    R(0) = R(0) + R(6);
    gm_set_u32(R(31) + 16, R(3));
    R(3) = R(7) + R(0);
    BL(0x809038F8u, strncpy_802E19F8);
    NV_R(30, gm_u32(R(31) + 12));
    NV_R(29, 0);
    NV_R(31, 0x80990000u);
    for (;;) {
        R(3) = R(30);
        R(4) = R(31) - 29096;
        BL(0x80903910u, hle_strcmp);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 5);
        if (CMPS(R(29), 160) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80903940: probably at create: the current point - from the course the player came back from, the save, the start - its position, the course's state, the player's mode (by use) */
static void wp_initPoint(GM_CTX) {
    I2_FN(0x80903940u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(29, gm_u32(WM_MAP_P));
    NV_R(30, 0x80940000u);
    NV_R(28, gm_u32(INFO_P));
    R(0) = -1;
    NV_R(30, R(30) - 10480);
    R(4) = 0x80430000u;
    gm_set_u32(R(3) + 760, R(0));
    R(5) = 0x80430000u;
    R(6) = 0;
    LFS(31, R(30) + 68);
    R(0) = gm_u8(WM_SC_BYTE);
    NV_R(27, R(3));
    st16(base, (PL_SE_POS), R(6));
    R(4) = R(4) - 23992;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    int skip_14 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 68);
        gm_set_u32(R(3) + 556, R(0));
        skip_14 = 1;
    }
    if (!skip_14) {
        R(3) = R(29);
        BL(0x809039B8u, hle_fn_801002C0);
        gm_set_u32(R(27) + WP_POINT, R(3));
        R(6) = 0x10000u;
        R(4) = R(3);
        R(5) = 1024;
        R(3) = gm_u32(R(29) + 13196);
        R(0) = R(6) + 25880;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x809039E0u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 2;
            gm_set_u32(R(27) + WP_MODE, R(0));
            skip_14 = 1;
        }
        if (!skip_14) {
            R(4) = gm_u32(R(27) + WP_POINT);
            R(3) = R(29);
            BL(0x80903A00u, hle_fn_2_175030);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(27) + WP_MODE, R(0));
            }
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x7u) == 0) {
        R(4) = 0x80990000u;
        R(3) = R(29);
        R(4) = R(4) - 29092;
        BL(0x80903A30u, hle_fn_801002C0);
        R(0) = gm_u32(R(27) + WP_POINT);
        if (CMPS(R(0), R(3)) == 0) {
            R(0) = 3;
            gm_set_u32(R(27) + 576, R(0));
        }
    }
    R(5) = gm_u32(R(27) + WP_POINT);
    R(4) = R(29);
    R(3) = sp + 44;
    BL(0x80903A54u, hle_fn_80100200);
    LFS(0, sp + 44);
    R(3) = 0x10000u;
    STFS(R(27) + AC_POS, 0);
    R(0) = R(3) + 25880;
    R(4) = gm_u32(R(27) + WP_POINT);
    R(5) = 2048;
    LFS(0, sp + 48);
    STFS(R(27) + AC_POS + 4, 0);
    LFS(0, sp + 52);
    STFS(R(27) + AC_POS + 8, 0);
    R(3) = gm_u32(R(29) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(29) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80903A90u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(27) + AC_POS + 4);
        LFS(0, R(30) + 228);
        FS(0, F(1) + F(0));
        STFS(R(27) + AC_POS + 4, 0);
    }
    R(4) = gm_u32(R(27) + WP_POINT);
    R(3) = R(29);
    BL(0x80903AB4u, hle_fn_2_174FE0);
    BL(0x80903AB8u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 11);
    NV_R(31, R(3));
    int skip_18 = 0;
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, gm_u32(R(27) + WP_POINT));
        R(3) = 0x80430000u;
        NV_R(26, gm_u8(WM_WORLD_NO));
        R(3) = R(29);
        R(4) = R(25);
        BL(0x80903ADCu, hle_fn_2_174FE0);
        R(4) = R(3);
        R(3) = R(26);
        R(5) = R(25);
        BL(0x80903AECu, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
        NV_R(26, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(31) - 1;
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                int skip_15 = 0;
                int skip_17 = 0;
                if (CR_BIT(ctx, 1)) {
                    if (CMPS(R(31), 10) != 0) {
                        if (CMPS(R(31), 8) == 0) {
                            skip_15 = 1;
                        }
                        if (!skip_15) {
                            if (CMPS(R(31), 4) == 0) {
                                skip_18 = 1;
                            }
                            if (!skip_18) {
                                if (CMPS(R(31), 9) == 0) {
                                    skip_18 = 1;
                                }
                                if (!skip_18) {
                                    if (CMPS(R(31), 6) == 0) {
                                        skip_18 = 1;
                                    }
                                    if (!skip_18) {
                                        skip_17 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
                if (!skip_18) {
                    if (!skip_17) {
                        if (!skip_15) {
                            LFS(1, R(27) + AC_POS + 8);
                            LFS(0, R(30) + 232);
                            FS(0, F(1) - F(0));
                            STFS(R(27) + AC_POS + 8, 0);
                        } else {
                            BL(0x80903B50u, hle_fn_800FBFB0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            int skip_16 = 0;
                            if (CR_BIT(ctx, 2)) {
                                skip_16 = 1;
                            }
                            if (!skip_16) {
                                BL(0x80903B5Cu, hle_fn_2_1713D0);
                                R(3) = R(3) & 0xFFu;
                                BL(0x80903B64u, hle_fn_800FB320);
                                if (CMPS(R(3), 0) == 0) {
                                    if (CMPS(R(26), 0) != 0) {
                                        R(0) = 3;
                                        gm_set_u32(R(27) + WP_MODE, R(0));
                                        LFS(31, R(30) + 236);
                                        skip_18 = 1;
                                    }
                                }
                                if (!skip_18) {
                                    R(0) = R(26) - 2;
                                    if (CMPU(R(0), 0x2u) <= 0) {
                                        R(0) = 4;
                                        gm_set_u32(R(27) + WP_MODE, R(0));
                                        LFS(31, R(30) + 236);
                                    } else {
                                        if (CMPS(R(26), 5) == 0) {
                                            R(0) = 4;
                                            gm_set_u32(R(27) + WP_MODE, R(0));
                                            LFS(31, R(30) + 236);
                                        } else {
                                            if (CMPS(R(26), 0) != 0) {
                                                if (CMPS(R(26), 8) != 0) {
                                                    R(0) = 3;
                                                    gm_set_u32(R(27) + WP_MODE, R(0));
                                                    LFS(31, R(30) + 236);
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                LFS(31, R(30) + 236);
                            }
                        }
                    } else {
                        LFS(31, R(30) + 236);
                    }
                }
            }
        }
    }
    R(3) = R(27);
    BL(0x80903BECu, hle_fn_2_19B0B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_19 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = 5;
        gm_set_u32(R(27) + WP_MODE, R(0));
        skip_19 = 1;
    }
    if (!skip_19) {
        R(3) = R(27);
        BL(0x80903C08u, hle_fn_2_19B5E0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 6;
            gm_set_u32(R(27) + WP_MODE, R(0));
            skip_19 = 1;
        }
        if (!skip_19) {
            R(3) = R(27);
            BL(0x80903C24u, hle_fn_2_19B120);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 7;
                gm_set_u32(R(27) + WP_MODE, R(0));
            }
        }
    }
    R(3) = gm_u32(R(28) + 84);
    BL(0x80903C3Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    if (CMPS(R(3), 5) == 0) {
        R(3) = gm_u32(R(28) + 80);
        R(4) = gm_u32(R(28) + 84);
        R(5) = gm_u32(R(27) + WP_POINT);
        BL(0x80903C54u, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        NV_R(26, R(3));
        int skip_11 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(3), 6) != 0) skip_11 = 1;
        }
        if (!skip_11) {
            R(0) = 9;
            gm_set_u32(R(27) + WP_MODE, R(0));
        }
        BL(0x80903C74u, hle_fn_800FC810);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_12 = 0;
        if (CR_BIT(ctx, 2)) {
            BL(0x80903C80u, hle_fn_800FC830);
            if (CMPS(R(3), 0) == 0) skip_12 = 1;
        }
        if (!skip_12) {
            if (CMPS(R(26), 1) != 0) {
                if (CMPS(R(26), 6) != 0) {
                    if (CMPS(R(26), 8) != 0) {
                        if (CMPS(R(26), 0) != 0) {
                            R(0) = gm_u32(R(29) + 13196);
                            R(3) = 0x809A0000u;
                            R(6) = R(29) + 0x60000u;
                            R(4) = gm_u32(D_809A0DD8);
                            R(0) = ((int32_t)R(0) * 16136);
                            R(5) = gm_u32(R(27) + WP_POINT);
                            R(3) = R(6) + R(0);
                            R(3) = R(3) - 14348;
                            BL(0x80903CCCu, hle_fn_800F3330);
                            gm_set_u32(R(27) + WP_DIR, R(3));
                            R(4) = R(29);
                            R(3) = sp + 32;
                            R(5) = gm_u32(R(28) + 72);
                            BL(0x80903CE0u, hle_fn_80100200);
                            LFS(3, sp + 40);
                            R(3) = R(27);
                            LFS(4, sp + 36);
                            R(4) = sp + 8;
                            LFS(5, sp + 32);
                            LFS(2, R(27) + AC_POS + 8);
                            LFS(1, R(27) + AC_POS + 4);
                            LFS(0, R(27) + AC_POS);
                            FS(2, F(2) - F(3));
                            FS(1, F(1) - F(4));
                            STFS(sp + 20, 5);
                            FS(0, F(0) - F(5));
                            STFS(sp + 24, 4);
                            STFS(sp + 28, 3);
                            STFS(sp + 8, 0);
                            STFS(sp + 12, 1);
                            STFS(sp + 16, 2);
                            BL(0x80903D28u, hle_fn_800F6410);
                            R(0) = 8;
                            gm_set_u32(R(27) + WP_MODE, R(0));
                        }
                    }
                }
            }
        }
        BL(0x80903D34u, hle_fn_800FC7F0);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(26), 1);
            R(0) = 11;
            gm_set_u32(R(27) + WP_MODE, R(0));
            int skip_13 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(26), 6) != 0) skip_13 = 1;
            }
            if (!skip_13) {
                R(0) = 12;
                gm_set_u32(R(27) + WP_MODE, R(0));
            }
            LFS(31, R(30) + 236);
        }
    }
    R(3) = gm_u32(R(28) + 80);
    if (CMPS(R(3), 7) == 0) {
        R(4) = gm_u32(R(28) + 84);
        if (CMPS(R(4), 37) == 0) {
            BL(0x80903D7Cu, hle_IsCourseFirstClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 10;
                gm_set_u32(R(27) + WP_MODE, R(0));
                LFS(31, R(30) + 236);
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(1, F_M7);
    R(0) = -1;
    LFS(0, F_M20);
    R(3) = 0;
    STFS(R(27) + AC_ACCEL_Y, 1);
    R(4) = 2;
    STFS(R(27) + AC_MAX_FALL, 0);
    gm_set_u32(R(27) + 428, R(0));
    gm_set_u32(R(27) + 432, R(0));
    BL(0x80903DC0u, hle_IsCourseFirstClear__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(27);
        R(3) = 682;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80903DE0u, hle_fn_800F2A00);
    }
    R(3) = 0x80320000u;
    NV_R(30, 0x809A0000u);
    R(3) = R(3) - 11364;
    LFS(0, R(3) + 24);
    FS(0, F(31) * F(0));
    STFS(R(27) + AC_SCALE, 0);
    STFS(R(27) + AC_SCALE + 4, 0);
    STFS(R(27) + AC_SCALE + 8, 0);
    R(3) = gm_u32(D_809A2398);
    BL(0x80903E08u, hle_fn_2_1C39E0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 9112);
        BL(0x80903E18u, hle_fn_2_1C39A0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 11);
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(28) + 80);
        NV_R(26, gm_u8(WM_WORLD_NO));
        if (CMPS(R(0), R(26)) == 0) {
            NV_R(25, gm_u32(R(27) + WP_POINT));
            R(3) = R(29);
            R(4) = R(25);
            BL(0x80903E44u, hle_fn_2_174FE0);
            R(4) = R(3);
            R(3) = R(26);
            R(5) = R(25);
            BL(0x80903E54u, hle_GetCurrentPlayResultStatus__6dWmLibFiii);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(3), 1) != 0) {
                    if (CMPS(R(3), 6) != 0) {
                        if (CMPS(R(3), 8) != 0) {
                            skip_20 = 1;
                        }
                    }
                }
            }
            if (!skip_20) {
                R(3) = 0x809A0000u;
                R(3) = gm_u32(R(3) + 9112);
                BL(0x80903E80u, hle_fn_2_1C3920);
            }
        }
    }
    LFS(2, R(27) + AC_POS);
    R(3) = R(27);
    LFS(1, R(27) + AC_POS + 4);
    LFS(0, R(27) + AC_POS + 8);
    STFS(R(27) + AC_LAST_POS, 2);
    STFS(R(27) + AC_LAST_POS + 4, 1);
    STFS(R(27) + AC_LAST_POS + 8, 0);
    BL(0x80903EA0u, hle_fn_2_19BC30);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(27) + WP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    BL(0x80903EB0u, hle_fn_2_174F60);
    gm_set_u32(R(27) + 736, R(3));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x80903EE0: probably at create: the first proc by how the map was entered (dInfo_c's entry: a course cleared, lost, the start, a pipe ..) (the switch at 0x80988E64) (by use) */
static void wp_startByEntry(GM_CTX) {
    I2_FN(0x80903EE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + WP_MODE);
    gm_set_u8(R(3) + WP_WAIT_WALK, (uint8_t)R(4));
    if (CMPU(R(0), 0xCu) <= 0) {
        R(4) = 0x80990000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) - 29084;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x80903F20u: {
            R(4) = 0x80320000u;
            LFS(1, R(3) + 176);
            R(4) = R(4) - 11364;
            LFS(0, R(4) + 524);
            FS(0, F(1) - F(0));
            STFS(R(3) + 176, 0);
            break;
        }
        case 0x80903F3Cu: {
            R(5) = 0x80320000u;
            R(4) = 0x80940000u;
            R(5) = R(5) - 11364;
            LFS(2, F_0_3);
            LFS(1, R(5) + 524);
            LFS(0, R(3) + 176);
            FS(1, F(2) * F(1));
            FS(0, F(0) - F(1));
            STFS(R(3) + 176, 0);
            break;
        }
        case 0x80903F64u: {
            BL(0x80903F68u, hle_fn_2_1968F0);
            break;
        }
        case 0x80903F6Cu: {
            R(4) = 0;
            BL(0x80903F74u, hle_fn_2_196BD0);
            R(3) = R(31);
            R(4) = R(31) + 172;
            BL(0x80903F80u, hle_fn_2_199220);
            R(4) = gm_u32(R(31) + WP_DIR);
            R(3) = R(31);
            BL(0x80903F8Cu, hle_fn_2_19BD60);
            R(3) = R(31);
            BL(0x80903F94u, hle_fn_2_196F80);
            R(3) = 0x80430000u;
            R(5) = gm_u32(R(31) + WP_POINT);
            R(4) = gm_u32(WM_MAP_P);
            R(3) = sp + 40;
            BL(0x80903FA8u, hle_fn_80100200);
            LFS(0, sp + 48);
            R(4) = R(31);
            LFS(1, sp + 44);
            R(3) = sp + 8;
            LFS(2, sp + 40);
            R(5) = sp + 28;
            STFS(sp + 28, 2);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            BL(0x80903FD0u, hle_fn_80100DA0);
            R(3) = 0x80430000u;
            LFS(0, sp + 8);
            R(3) = gm_u32(R(3) - 25552);
            R(0) = 1;
            STFS(R(3) + 436, 0);
            LFS(0, sp + 12);
            STFS(R(3) + 440, 0);
            gm_set_u8(R(3) + 450, (uint8_t)R(0));
            break;
        }
        case 0x80903FF4u: {
            R(4) = 0x80430000u;
            LFS(3, R(3) + 172);
            LFS(0, F_100);
            R(0) = 1;
            LFS(2, R(3) + 176);
            R(8) = 0x80430000u;
            LFS(1, R(3) + 180);
            R(5) = R(31);
            FS(0, F(2) - F(0));
            gm_set_u8(R(3) + 696, (uint8_t)R(0));
            R(4) = 20;
            R(6) = 0;
            STFS(R(3) + 508, 3);
            R(7) = 128;
            STFS(R(3) + 516, 1);
            STFS(R(3) + 512, 0);
            STFS(R(3) + 176, 0);
            R(3) = gm_u32(CS_SEQ_MNG_P);
            BL(0x80904040u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            break;
        }
        case 0x80904044u: {
            R(4) = R(31);
            R(3) = sp + 16;
            BL(0x80904050u, hle_fn_2_19B1E0);
            LFS(0, sp + 16);
            STFS(R(31) + AC_POS, 0);
            LFS(0, sp + 20);
            STFS(R(31) + AC_POS + 4, 0);
            LFS(0, sp + 24);
            STFS(R(31) + AC_POS + 8, 0);
            break;
        }
        case 0x8090406Cu: {
            BL(0x80904070u, hle_fn_2_1968F0);
        }
        case 0x80904070u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = gm_u32(R(31) + 668);
    BL(0x80904078u, hle_fn_4_55ED0);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(0) = gm_u8(WM_SCENE_NO);
    gm_set_u32(R(3) + 64, R(0));
}

/* 0x809040A0: probably to the wait at the current point: wp_waitAtPoint, the camera (by use) */
static void wp_toWait(GM_CTX) {
    I2_FN(0x809040A0u);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 668);
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(0));
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + 116);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 4;
            gm_set_u32(R(3) + 656, R(0));
        }
    }
    R(0) = gm_u8(R(3) + 601);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x809040F0u, hle_fn_2_196CA0);
        return;
    }
    R(3) = 0x80980000u;
    R(0) = gm_u8(D_80987BE4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x809A0000u;
        R(3) = gm_u32(R(3) + 9112);
        BL(0x80904110u, hle_fn_2_1C38B0);
    }
    R(0) = 0;
    gm_set_u32(R(31) + WP_PROC, R(0));
}

/* 0x80904130: proc 0 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_0(GM_CTX) {
    I2_FN(0x80904130u);
    NV_R(31, R(3));
    BL(0x8090414Cu, hle_fn_2_19B000);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(CS_SEQ_MNG_P));
    R(3) = R(30);
    BL(0x80904164u, fn_2_1A7E90_80915640);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x80904174u, FUN_80915600__11dCsSeqMng_cFv_80915610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            BL(0x80904184u, hle_fn_800FD390);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = 16384;
            if (!CR_BIT(ctx, 2)) {
                R(4) = 2048;
            }
            NV_R(30, 0x80430000u);
            R(3) = gm_u32(PAD_CORE_P);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x809041ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x809A0000u;
                R(5) = gm_u32(D_809A2398);
                R(3) = gm_u32(R(5) + 1332);
                R(4) = gm_u8(R(5) + 1350);
                R(0) = gm_u8(R(3) + 597);
                R(0) = R(4) | R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(5) + 1349, (uint8_t)R(0));
                }
                BL(0x809041DCu, fn_2_16AF80_808D8730);
                R(3) = 0x80430000u;
                R(4) = 0x80430000u;
                R(6) = gm_u32(WCAMERA_P);
                R(5) = R(31);
                R(3) = gm_u32(R(3) - 24148);
                R(4) = 30;
                R(7) = 128;
                BL(0x809041FCu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                return;
            }
            R(3) = 0;
            BL(0x80904208u, hle_fn_800FD390);
            R(3) = gm_u32(R(30) - 23448);
            R(4) = 16;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x80904220u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 47;
                R(3) = gm_u32(R(3) - 24148);
                R(5) = 0;
                R(6) = 0;
                R(7) = 128;
                BL(0x80904244u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                return;
            }
            R(3) = 0x80320000u;
            R(0) = gm_u8(PL_TABLE);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0;
                BL(0x80904260u, hle_fn_800FD390);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(4) = 1536;
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 512;
                }
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23448);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x80904288u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(4) = 49;
                    R(3) = gm_u32(R(3) - 24148);
                    R(5) = 0;
                    R(6) = 0;
                    R(7) = 128;
                    BL(0x809042ACu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                    return;
                }
            }
            R(3) = 0;
            BL(0x809042B8u, hle_fn_800FD390);
            R(3) = 0x80430000u;
            R(4) = 4096;
            R(3) = gm_u32(R(3) - 23448);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x809042D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 50;
                R(3) = gm_u32(R(3) - 24148);
                R(5) = 0;
                R(6) = 0;
                R(7) = 128;
                BL(0x809042F8u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                return;
            }
        }
    }
    NV_R(30, gm_u32(R(31) + WP_WALK_KIND));
    R(0) = 4;
    gm_set_u32(R(31) + 652, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + WP_WALK_KIND, R(0));
    BL(0x80904314u, hle_fn_2_19B600);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x80904320u, hle_fn_2_196BD0);
    R(0) = gm_u8(R(31) + WP_PAD_TRIG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80904334u, hle_fn_2_196CA0);
    } else {
        R(0) = gm_u32(R(31) + WP_WALK_KIND);
        if (CMPS(R(0), 4) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 768, R(0));
            R(3) = R(31);
            BL(0x80904354u, hle_fn_2_197070);
        }
    }
    R(0) = gm_u32(R(31) + WP_WALK_KIND);
    if (CMPS(R(0), 4) == 0) {
        gm_set_u32(R(31) + WP_WALK_KIND, R(30));
    }
}

/* 0x80904380: probably (this, on): the idle kind (+ 648) by the flags + 601 and the counter + 768 (by use) */
static void wp_setIdleKind(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(4) = gm_u32(R(3) + 768);
        if (CMPS(R(4), 30) <= 0) {
            R(5) = gm_u8(R(3) + 601);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 768, R(0));
            R(0) = R(5) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(3) + 648, R(0));
                return;
            }
            R(0) = R(5) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(3) + 648, R(0));
                return;
            }
            R(0) = R(5) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 2;
                gm_set_u32(R(3) + 648, R(0));
                return;
            }
            R(0) = R(5) & 0x8u;
            CR0(ctx, R(0));
            if ((CR_BIT(ctx, 2))) return;
            R(0) = 3;
            gm_set_u32(R(3) + 648, R(0));
            return;
        }
    }
    R(4) = gm_u8(R(3) + 600);
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 648, R(0));
        return;
    }
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 648, R(0));
        return;
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(3) + 648, R(0));
        return;
    }
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(0) = 3;
    gm_set_u32(R(3) + 648, R(0));
}

/* 0x80904450: probably the wait at the current point: by the point's course and its state (the switch at 0x80988E98), the course's cut (dCsSeqMng_c) (by use) */
static void wp_waitAtPoint(GM_CTX) {
    I2_FN(0x80904450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(29, gm_u32(WM_MAP_P));
    BL(0x80904474u, hle_fn_2_1713D0);
    R(4) = gm_u32(R(31) + WP_POINT);
    NV_R(28, R(3) & 0xFFu);
    R(3) = R(29);
    BL(0x80904484u, hle_fn_2_174FE0);
    NV_R(27, R(3));
    BL(0x8090448Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    NV_R(30, R(3));
    BL(0x80904494u, fn_2_16AF80_808D8730);
    if (CMPU(R(30), 0xAu) <= 0) {
        R(3) = 0x80990000u;
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = R(3) - 29032;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x809044B4u: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x809044C0u, hle_fn_800F9BA0);
            R(4) = 0x80430000u;
            R(6) = R(3);
            R(3) = gm_u32(CS_SEQ_MNG_P);
            R(5) = R(31);
            R(4) = 4;
            R(7) = 128;
            BL(0x809044DCu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(3) = gm_u32(R(31) + 668);
            R(4) = 16;
            R(5) = 0;
            BL(0x809044ECu, hle_fn_4_56180);
            R(11) = sp + 32;
            return;
        }
        case 0x809044F0u: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x809044FCu, hle_fn_800F9BA0);
            R(4) = 0x80430000u;
            R(6) = R(3);
            R(3) = gm_u32(CS_SEQ_MNG_P);
            R(5) = R(31);
            R(4) = 8;
            R(7) = 128;
            BL(0x80904518u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(3) = gm_u32(R(31) + 668);
            R(4) = 16;
            R(5) = 0;
            BL(0x80904528u, hle_fn_4_56180);
            R(11) = sp + 32;
            return;
        }
        case 0x8090452Cu: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x80904538u, hle_fn_800F9BA0);
            R(4) = 0x80430000u;
            R(6) = R(3);
            R(3) = gm_u32(CS_SEQ_MNG_P);
            R(5) = R(31);
            R(4) = 8;
            R(7) = 128;
            BL(0x80904554u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(3) = gm_u32(R(31) + 668);
            R(4) = 16;
            R(5) = 0;
            BL(0x80904564u, hle_fn_4_56180);
            R(11) = sp + 32;
            return;
        }
        case 0x80904568u: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x80904574u, hle_fn_800F9BA0);
            R(4) = 0x80430000u;
            R(6) = R(3);
            R(3) = gm_u32(CS_SEQ_MNG_P);
            R(5) = R(31);
            R(4) = 12;
            R(7) = 128;
            BL(0x80904590u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(3) = gm_u32(R(31) + 668);
            R(4) = 16;
            R(5) = 0;
            BL(0x809045A0u, hle_fn_4_56180);
            R(11) = sp + 32;
            return;
        }
        case 0x809045A4u: {
            R(3) = 0x80430000u;
            R(4) = 31;
            R(3) = gm_u32(R(3) - 24148);
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x809045C0u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(11) = sp + 32;
            return;
        }
        case 0x809045C4u: {
            R(3) = 0x80430000u;
            R(4) = 33;
            R(3) = gm_u32(R(3) - 24148);
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x809045E0u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(3) = gm_u32(R(31) + 668);
            R(4) = 16;
            R(5) = 0;
            BL(0x809045F0u, hle_fn_4_56180);
            R(11) = sp + 32;
            return;
        }
        case 0x809045F4u: {
            R(3) = 0x80430000u;
            R(4) = 31;
            R(3) = gm_u32(R(3) - 24148);
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x80904610u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(11) = sp + 32;
            return;
        }
        case 0x80904614u: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x80904620u, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) {
                BL(0x8090462Cu, hle_fn_800FD2E0);
                if (CMPS(R(3), 0) == 0) {
                    R(11) = sp + 32;
                    return;
                }
            }
            R(3) = 0x80430000u;
            R(4) = 31;
            R(3) = gm_u32(R(3) - 24148);
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x80904650u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(11) = sp + 32;
            return;
        }
        case 0x80904654u: {
            R(3) = R(28);
            R(4) = R(27);
            BL(0x80904660u, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) {
                R(11) = sp + 32;
                return;
            }
            BL(0x8090466Cu, hle_getStartPointKinokoHouseKindNum__6dWmLibFv);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
            R(3) = 0x80430000u;
            R(4) = 31;
            R(3) = gm_u32(R(3) - 24148);
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x80904690u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
            R(11) = sp + 32;
            return;
        }
        case 0x80904694u: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = 0x10000u;
    R(5) = gm_u32(R(29) + 13196);
    R(0) = R(3) + 25880;
    R(4) = gm_u32(R(31) + WP_POINT);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(5) = 1024;
    R(3) = R(29) + R(0);
    R(3) = R(3) + 13204;
    BL(0x809046B8u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(31) + WP_POINT);
        R(3) = R(31);
        BL(0x809046CCu, hle_fn_2_19A390);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80430000u;
            R(5) = R(31);
            R(3) = gm_u32(R(3) - 24148);
            R(4) = 18;
            R(6) = 0;
            R(7) = 128;
            BL(0x809046F0u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
        } else {
            R(3) = 0x80430000u;
            R(5) = R(31);
            R(3) = gm_u32(R(3) - 24148);
            R(4) = 19;
            R(6) = 0;
            R(7) = 128;
            BL(0x80904710u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
        }
    }
    R(11) = sp + 32;
}

/* 0x80904730: the facing (by use): the angle fields + 262 .. 266 toward the target angle (+ 472 .. 476) */
static void wp_calcAngle(GM_CTX) {
    GM_FN(0x80904730u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(10) = 1;
    R(9) = 0;
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANG3D_X + 4));
    R(0) = (int16_t)ld16(base, (R(3) + WP_TARGET_ANG + 4));
    R(5) = (int16_t)ld16(base, (R(3) + AC_ANG3D_Y));
    R(8) = R(0) - R(4);
    R(4) = (int16_t)ld16(base, (R(3) + WP_TARGET_ANG + 2));
    R(6) = (int16_t)ld16(base, (R(3) + AC_ANG3D_X));
    R(0) = (int16_t)R(8);
    R(7) = R(4) - R(5);
    R(5) = (int16_t)ld16(base, (R(3) + WP_TARGET_ANG));
    R(0) = divw((int32_t)R(0), (int32_t)R(9));
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(10));
    R(6) = R(5) - R(6);
    R(4) = (int16_t)R(7);
    gm_set_u32(R(3) + 588, R(9));
    R(5) = (int16_t)R(6);
    R(4) = divw((int32_t)R(4), (int32_t)R(9));
    st16(base, sp + 8, R(6));
    st16(base, sp + 10, R(7));
    st16(base, sp + 12, R(8));
    st16(base, sp + 20, R(0));
    st16(base, (R(3) + 482), R(0));
    R(5) = divw((int32_t)R(5), (int32_t)R(9));
    st16(base, sp + 18, R(4));
    st16(base, (R(3) + 480), R(4));
    gm_set_u32(R(3) + WP_PROC, R(10));
    st16(base, sp + 16, R(5));
    st16(base, (R(3) + 478), R(5));
}

/* 0x809047B0: proc 1 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_1(GM_CTX) {
    R(5) = gm_u32(R(3) + 588);
    if (CMPS(R(5), 0) > 0) {
        R(4) = ld16(base, (R(3) + 480));
        R(0) = R(5) - 1;
        R(6) = (int16_t)ld16(base, (R(3) + 264));
        R(4) = (int16_t)R(4);
        R(5) = (int16_t)ld16(base, (R(3) + 262));
        R(6) = R(6) + R(4);
        R(4) = (int16_t)ld16(base, (R(3) + 266));
        st16(base, (R(3) + 264), R(6));
        st16(base, (R(3) + 256), R(5));
        st16(base, (R(3) + 258), R(6));
        st16(base, (R(3) + 260), R(4));
        gm_set_u32(R(3) + 588, R(0));
        return;
    }
    R(5) = (int16_t)ld16(base, (R(3) + 474));
    R(4) = (int16_t)ld16(base, (R(3) + 262));
    R(0) = (int16_t)ld16(base, (R(3) + 266));
    st16(base, (R(3) + 264), R(5));
    st16(base, (R(3) + 256), R(4));
    st16(base, (R(3) + 258), R(5));
    st16(base, (R(3) + 260), R(0));
    hle_fn_2_1976F0(ctx, base); return;
}

/* 0x80904810: (empty) */
static void wp_nop3(GM_CTX) {
    return;
}

/* 0x80904820: probably (this, k): face the link k of the current point, the walk's animation kind (by use) */
static void wp_faceLink(GM_CTX) {
    I2_FN(0x80904820u);
    R(4) = 0x80940000u;
    R(4) = R(4) - 10232;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + WP_WALK_KIND);
    gm_set_u32(R(3) + 644, R(31));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80904858u, hle_fn_2_198BA0);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(30) + 668);
    R(3) = gm_u32(R(3) - 24180);
    gm_set_u8(R(4) + 108, (uint8_t)R(31));
    R(0) = gm_u32(R(30) + WP_WALK_KIND);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_21 = 0;
    int skip_22 = 0;
    int skip_23 = 0;
    int skip_24 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_21 = 1;
        }
        if (!skip_21) {
            if (CMPS(R(0), 2) == 0) {
                skip_22 = 1;
            }
            if (!skip_22) {
                if (CMPS(R(0), 3) == 0) {
                    skip_23 = 1;
                }
                if (!skip_23) {
                    skip_24 = 1;
                }
            }
        }
    }
    if (!skip_24) {
        if (!skip_23) {
            if (!skip_22) {
                if (!skip_21) {
                    R(4) = gm_u32(R(30) + WP_POINT);
                    R(5) = 3;
                    BL(0x8090489Cu, hle_fn_2_174E80);
                    R(0) = 3;
                    gm_set_u32(R(30) + WP_NEXT_POINT, R(3));
                    gm_set_u32(R(30) + 576, R(0));
                    skip_24 = 1;
                }
                if (!skip_24) {
                    R(4) = gm_u32(R(30) + WP_POINT);
                    R(5) = 2;
                    BL(0x809048B8u, hle_fn_2_174E80);
                    R(0) = 2;
                    gm_set_u32(R(30) + WP_NEXT_POINT, R(3));
                    gm_set_u32(R(30) + 576, R(0));
                    skip_24 = 1;
                }
            }
            if (!skip_24) {
                R(4) = gm_u32(R(30) + WP_POINT);
                R(5) = 4;
                BL(0x809048D4u, hle_fn_2_174E80);
                R(0) = 4;
                gm_set_u32(R(30) + WP_NEXT_POINT, R(3));
                gm_set_u32(R(30) + 576, R(0));
                skip_24 = 1;
            }
        }
        if (!skip_24) {
            R(4) = gm_u32(R(30) + WP_POINT);
            R(5) = 5;
            BL(0x809048F0u, hle_fn_2_174E80);
            R(0) = 5;
            gm_set_u32(R(30) + WP_NEXT_POINT, R(3));
            gm_set_u32(R(30) + 576, R(0));
        }
    }
    R(3) = R(30);
    BL(0x80904904u, hle_fn_2_1971C0);
    R(0) = 6;
    gm_set_u32(R(30) + 576, R(3));
    gm_set_u32(R(30) + WP_PROC, R(0));
}

/* 0x80904930: proc 6 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_6(GM_CTX) {
    R(0) = gm_u32(R(3) + WP_WALK_KIND);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            hle_fn_2_197360(ctx, base); return;
            hle_fn_2_1974C0(ctx, base); return;
            hle_fn_2_1975E0(ctx, base);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            hle_fn_2_1974C0(ctx, base); return;
            hle_fn_2_1975E0(ctx, base);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            hle_fn_2_1975E0(ctx, base);
            return;
        }
        return;
    }
    hle_fn_2_197210(ctx, base); return;
    hle_fn_2_197360(ctx, base); return;
    hle_fn_2_1974C0(ctx, base); return;
    hle_fn_2_1975E0(ctx, base); return;
}

/* 0x80904968: (empty) */
static void wp_nop4(GM_CTX) {
    return;
}

/* 0x80904970: the walk's animation kind from + 648 (0 -> 3, 1 -> 2, 2 -> 4, 3 -> 5, otherwise 6) */
static void wp_walkAnmKind(GM_CTX) {
    R(0) = gm_u32(R(3) + WP_WALK_KIND);
    R(3) = 6;
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 2;
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = 4;
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = 5;
            return;
        }
        return;
    }
    R(3) = 3;
}

/* 0x809049C0: proc 6, the pad direction 0 (flag 1 of + 600): the point that way, the walk started (by use) */
static void wp_padDir0(GM_CTX) {
    I2_FN(0x809049C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WP_PAD);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 652);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 668);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 656, R(0));
                }
            }
            R(3) = R(31);
            BL(0x80904AF0u, hle_fn_2_1968F0);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 644);
    R(4) = 3;
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 644, R(0));
    R(3) = R(31);
    BL(0x80904A04u, hle_fn_2_1989F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80904A90u, hle_fn_2_199BF0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 668);
            R(4) = 2;
            R(5) = 1;
            BL(0x80904AA8u, hle_fn_4_560F0);
            R(3) = R(31);
            BL(0x80904AB0u, hle_fn_2_1968F0);
            return;
        }
        R(3) = R(31);
        BL(0x80904ABCu, hle_fn_2_1968F0);
        R(0) = 4;
        gm_set_u32(R(31) + 656, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 656);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 668);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 3;
                BL(0x80904A38u, hle_fn_4_56B90);
                if (CMPS(R(3), 0) != 0) {
                    skip_25 = 1;
                }
            }
        }
        if (!skip_25) {
            R(3) = 0x80320000u;
            R(4) = gm_u32(R(31) + 644);
            R(3) = R(3) - 11364;
            R(0) = (int16_t)ld16(base, (R(3) + 180));
            if (CMPS(R(4), R(0)) < 0) {
                return;
            }
        }
    }
    R(3) = R(31);
    R(4) = 3;
    BL(0x80904A64u, hle_fn_2_198B10);
    R(4) = gm_u32(R(31) + WP_DIR);
    R(3) = R(31);
    R(5) = 1;
    BL(0x80904A74u, hle_fn_2_1990E0);
    R(3) = R(31);
    BL(0x80904A7Cu, hle_fn_2_196F80);
    R(0) = 4;
    gm_set_u32(R(31) + 656, R(0));
}

/* 0x80904B10: proc 6, the pad direction 1 (flag 2 of + 600) (by use) */
static void wp_padDir1(GM_CTX) {
    I2_FN(0x80904B10u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WP_PAD);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 652);
        if (CMPS(R(0), 1) != 0) {
            R(4) = gm_u32(R(3) + 668);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 1;
                    gm_set_u32(R(3) + 656, R(0));
                }
            }
            R(3) = R(31);
            BL(0x80904C54u, hle_fn_2_1968F0);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 644);
    R(4) = 2;
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 644, R(0));
    R(3) = R(31);
    BL(0x80904B54u, hle_fn_2_1989F0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 4;
        gm_set_u32(R(31) + 656, R(0));
        R(3) = R(31);
        BL(0x80904C08u, hle_fn_2_199BF0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 668);
            R(4) = 2;
            R(5) = 0;
            BL(0x80904C20u, hle_fn_4_560F0);
        }
        R(3) = R(31);
        BL(0x80904C28u, hle_fn_2_1968F0);
        return;
    }
    R(0) = gm_u32(R(31) + 656);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_26 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 668);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 2;
                BL(0x80904B88u, hle_fn_4_56B90);
                if (CMPS(R(3), 0) != 0) {
                    skip_26 = 1;
                }
            }
        }
        if (!skip_26) {
            R(3) = 0x80320000u;
            R(4) = gm_u32(R(31) + 644);
            R(3) = R(3) - 11364;
            R(0) = (int16_t)ld16(base, (R(3) + 180));
            if (CMPS(R(4), R(0)) < 0) {
                return;
            }
        }
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x80904BB4u, hle_fn_2_198B10);
    R(0) = 4;
    gm_set_u32(R(31) + 656, R(0));
    R(3) = R(31);
    BL(0x80904BC4u, hle_fn_2_199BF0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 668);
        R(4) = 2;
        R(5) = 0;
        BL(0x80904BDCu, hle_fn_4_560F0);
    }
    R(4) = gm_u32(R(31) + WP_DIR);
    R(3) = R(31);
    R(5) = 1;
    BL(0x80904BECu, hle_fn_2_1990E0);
    R(3) = R(31);
    BL(0x80904BF4u, hle_fn_2_196F80);
}

/* 0x80904C70: proc 6, the pad direction 2 (flag 4 of + 600) (by use) */
static void wp_padDir2(GM_CTX) {
    I2_FN(0x80904C70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WP_PAD);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 652);
        if (CMPS(R(0), 2) != 0) {
            R(4) = gm_u32(R(3) + 668);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 2;
                    gm_set_u32(R(3) + 656, R(0));
                }
            }
            R(3) = R(31);
            BL(0x80904D74u, hle_fn_2_1968F0);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 644);
    R(4) = 4;
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 644, R(0));
    R(3) = R(31);
    BL(0x80904CB4u, hle_fn_2_1989F0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 4;
        gm_set_u32(R(31) + 656, R(0));
        R(3) = R(31);
        BL(0x80904D48u, hle_fn_2_1968F0);
        return;
    }
    R(0) = gm_u32(R(31) + 656);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    int skip_27 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 668);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 4;
                BL(0x80904CE8u, hle_fn_4_56B90);
                if (CMPS(R(3), 0) != 0) {
                    skip_27 = 1;
                }
            }
        }
        if (!skip_27) {
            R(3) = 0x80320000u;
            R(4) = gm_u32(R(31) + 644);
            R(3) = R(3) - 11364;
            R(0) = (int16_t)ld16(base, (R(3) + 180));
            if (CMPS(R(4), R(0)) < 0) {
                return;
            }
        }
    }
    R(3) = R(31);
    R(4) = 4;
    BL(0x80904D14u, hle_fn_2_198B10);
    R(0) = 4;
    gm_set_u32(R(31) + 656, R(0));
    R(4) = gm_u32(R(31) + WP_DIR);
    R(3) = R(31);
    R(5) = 1;
    BL(0x80904D2Cu, hle_fn_2_1990E0);
    R(3) = R(31);
    BL(0x80904D34u, hle_fn_2_196F80);
}

/* 0x80904D90: proc 6, the pad direction 3 (flag 8 of + 600) (by use) */
static void wp_padDir3(GM_CTX) {
    I2_FN(0x80904D90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WP_PAD);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 652);
        if (CMPS(R(0), 3) != 0) {
            R(4) = gm_u32(R(3) + 668);
            if (CMPS(R(4), 0) != 0) {
                R(0) = gm_u32(R(4) + 116);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 3;
                    gm_set_u32(R(3) + 656, R(0));
                }
            }
            R(3) = R(31);
            BL(0x80904E8Cu, hle_fn_2_1968F0);
            return;
        }
    }
    R(5) = gm_u32(R(3) + 644);
    R(4) = 5;
    R(0) = R(5) + 1;
    gm_set_u32(R(3) + 644, R(0));
    R(3) = R(31);
    BL(0x80904DD4u, hle_fn_2_1989F0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 4;
        gm_set_u32(R(31) + 656, R(0));
        R(3) = R(31);
        BL(0x80904E60u, hle_fn_2_1968F0);
        return;
    }
    R(0) = gm_u32(R(31) + 656);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_28 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 668);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 116);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 5;
                BL(0x80904E08u, hle_fn_4_56B90);
                if (CMPS(R(3), 0) != 0) {
                    skip_28 = 1;
                }
            }
        }
        if (!skip_28) {
            R(3) = 0x80320000u;
            R(4) = gm_u32(R(31) + 644);
            R(3) = R(3) - 11364;
            R(0) = (int16_t)ld16(base, (R(3) + 180));
            if (CMPS(R(4), R(0)) < 0) {
                return;
            }
        }
    }
    R(3) = R(31);
    R(4) = 5;
    BL(0x80904E34u, hle_fn_2_198B10);
    R(4) = gm_u32(R(31) + WP_DIR);
    R(3) = R(31);
    R(5) = 1;
    BL(0x80904E44u, hle_fn_2_1990E0);
    R(3) = R(31);
    BL(0x80904E4Cu, hle_fn_2_196F80);
}

/* 0x80904EA0: + 640 / + 641 / + 676 cleared, proc 2; on a point with the flag 0x400 its animation and the camera (by use) */
static void wp_startProc2(GM_CTX) {
    I2_FN(0x80904EA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(0) = 2;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 640, (uint8_t)R(4));
    gm_set_u8(R(3) + 641, (uint8_t)R(4));
    gm_set_u8(R(3) + 676, (uint8_t)R(4));
    gm_set_u32(R(3) + WP_PROC, R(0));
    BL(0x80904ED0u, hle_fn_2_199D90);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80320000u;
        R(4) = gm_u32(R(31) + 572);
        R(3) = R(3) - 11364;
        LFS(0, R(31) + 180);
        LFS(3, R(3) + 188);
        R(0) = 1;
        LFS(1, R(31) + 176);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
        LFS(2, R(31) + 172);
        gm_set_u8(R(31) + 676, (uint8_t)R(0));
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        int skip_29 = 0;
        int skip_30 = 0;
        int skip_31 = 0;
        int skip_32 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 3) == 0) {
                skip_29 = 1;
            }
            if (!skip_29) {
                if (CMPS(R(4), 4) == 0) {
                    skip_30 = 1;
                }
                if (!skip_30) {
                    if (CMPS(R(4), 5) == 0) {
                        skip_31 = 1;
                    }
                    if (!skip_31) {
                        skip_32 = 1;
                    }
                }
            }
        }
        if (!skip_32) {
            if (!skip_31) {
                if (!skip_30) {
                    if (!skip_29) {
                        FS(0, F(0) + F(3));
                        STFS(sp + 16, 0);
                        skip_32 = 1;
                    }
                    if (!skip_32) {
                        FS(0, F(0) - F(3));
                        STFS(sp + 16, 0);
                        skip_32 = 1;
                    }
                }
                if (!skip_32) {
                    FS(0, F(2) - F(3));
                    STFS(sp + 8, 0);
                    skip_32 = 1;
                }
            }
            if (!skip_32) {
                FS(0, F(2) + F(3));
                STFS(sp + 8, 0);
            }
        }
        LFS(2, sp + 8);
        R(3) = R(31);
        LFS(1, sp + 12);
        R(4) = 4;
        LFS(0, sp + 16);
        R(5) = -1;
        STFS(R(31) + 680, 2);
        STFS(R(31) + 684, 1);
        STFS(R(31) + 688, 0);
        BL(0x80904F80u, hle_fn_2_199840);
        R(4) = 0x80320000u;
        R(3) = 0x80940000u;
        R(4) = R(4) - 11364;
        LFS(2, F_M10);
        R(6) = (int16_t)ld16(base, (R(4) + 30));
        R(3) = R(31);
        LFS(1, R(4) + 20);
        R(4) = R(31) + 172;
        R(5) = R(31) + 680;
        BL(0x80904FA8u, hle_fn_800F6110);
    }
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(D_809A2398);
    BL(0x80904FB4u, fn_2_1C3950_80931100);
    R(5) = gm_u32(R(31) + 9112);
    R(3) = gm_u32(R(5) + 1332);
    R(4) = gm_u8(R(5) + 1350);
    R(0) = gm_u8(R(3) + 597);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(5) + 1349, (uint8_t)R(0));
    }
}

/* 0x80904FF0: proc 2 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_2(GM_CTX) {
    I2_FN(0x80904FF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 10480);
    NV_R(29, R(3));
    BL(0x80905024u, fn_8006CC00);
    R(3) = R(29);
    BL(0x8090502Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(29) + WP_ANM_KIND);
    if (CMPS(R(0), 5) == 0) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, R(31) + 224);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(29);
            R(4) = 5;
            R(5) = -1;
            BL(0x80905058u, hle_fn_2_199840);
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(WM_MAP_P));
    R(4) = R(29);
    NV_R(28, gm_u32(INFO_P));
    R(3) = sp + 92;
    R(5) = gm_u32(R(29) + WP_NEXT_POINT);
    BL(0x80905078u, hle_fn_2_19BA40);
    R(5) = gm_u32(R(29) + WP_POINT);
    R(4) = R(30);
    R(3) = sp + 44;
    BL(0x80905088u, hle_fn_80100200);
    LFS(0, sp + 52);
    R(3) = R(29);
    LFS(1, sp + 48);
    LFS(2, sp + 44);
    STFS(sp + 80, 2);
    LFS(31, R(31) + 224);
    STFS(sp + 84, 1);
    STFS(sp + 88, 0);
    BL(0x809050ACu, hle_fn_2_199B70);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(29) + WP_DIR);
        R(0) = R(3) - 2;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_33 = 0;
        int skip_34 = 0;
        if (CR_BIT(ctx, 1)) {
            if (CMPS(R(3), 4) < 0) {
                skip_34 = 1;
            }
            if (!skip_34) {
                if (CMPS(R(3), 5) <= 0) {
                    skip_33 = 1;
                }
                if (!skip_33) {
                    skip_34 = 1;
                }
            }
        }
        if (!skip_34) {
            if (!skip_33) {
                LFS(1, sp + 100);
                LFS(0, R(29) + AC_POS + 8);
                FS(0, F(1) - F(0));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(31) = frsp(F(0));
                skip_34 = 1;
            }
            if (!skip_34) {
                LFS(1, sp + 92);
                LFS(0, R(29) + AC_POS);
                FS(0, F(1) - F(0));
                FU(0) = FU(0) & ~0x8000000000000000ull;
                F(31) = frsp(F(0));
            }
        }
        LFS(0, R(31) + 268);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(29) + 640);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(29);
                R(4) = 4;
                R(5) = -1;
                BL(0x8090512Cu, hle_fn_2_199840);
                R(5) = 0x80320000u;
                LFS(2, R(31) + 264);
                R(5) = R(5) - 11364;
                R(3) = R(29);
                R(6) = (int16_t)ld16(base, (R(5) + 30));
                R(4) = R(29) + 172;
                LFS(1, R(5) + 20);
                R(5) = sp + 92;
                BL(0x80905150u, hle_fn_800F6110);
                R(0) = 1;
                gm_set_u8(R(29) + 640, (uint8_t)R(0));
            }
        }
        R(0) = gm_u32(R(29) + WP_ANM_KIND);
        if (CMPS(R(0), 6) == 0) {
            R(0) = gm_u8(R(29) + 641);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(31) + 272);
                LFS(0, sp + 96);
                LFS(2, R(29) + AC_POS + 4);
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(4) = gm_u32(R(29) + WP_NEXT_POINT);
                    R(3) = R(29);
                    BL(0x80905194u, hle_fn_2_199B00);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(29) + 641, (uint8_t)R(0));
                    }
                }
            }
        }
    }
    R(3) = R(29);
    BL(0x809051ACu, hle_fn_2_199C50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        BL(0x809051BCu, hle_fn_2_1983F0);
        return;
    }
    R(0) = gm_u8(R(29) + 676);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(29) + AC_POS + 4);
        LFS(0, sp + 84);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(29) + WP_ANM_KIND);
            if (CMPS(R(0), 6) == 0) {
                R(6) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
                R(4) = R(29) + 172;
                R(3) = gm_u32(R(29) + WP_NEXT_POINT);
                R(5) = gm_u8(R(6) + 337);
                R(6) = gm_u8(R(6) + 338);
                BL(0x80905204u, hle_fn_2_19ED50);
                R(4) = gm_u32(R(29) + WP_DIR);
                R(3) = R(29);
                R(5) = 0;
                BL(0x80905214u, hle_fn_2_1990E0);
                R(0) = 0;
                gm_set_u8(R(29) + 676, (uint8_t)R(0));
            }
        }
    }
    R(3) = R(29);
    R(4) = sp + 92;
    R(5) = 6;
    BL(0x8090522Cu, hle_fn_2_19AE90);
    LFS(2, R(29) + AC_POS);
    R(3) = R(29);
    LFS(1, R(29) + AC_POS + 4);
    R(4) = sp + 92;
    LFS(0, R(29) + AC_POS + 8);
    STFS(R(29) + 708, 2);
    STFS(R(29) + 712, 1);
    STFS(R(29) + 716, 0);
    BL(0x80905250u, hle_fn_2_19F200);
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(R(29) + WP_POINT);
        R(4) = R(30);
        R(3) = sp + 32;
        BL(0x80905268u, hle_fn_80100200);
        R(0) = gm_u32(R(29) + WP_POINT);
        R(3) = 0x809A0000u;
        gm_set_u32(D_809A0DD8, R(0));
        LFS(0, sp + 40);
        LFS(1, sp + 36);
        LFS(2, sp + 32);
        R(0) = gm_u32(R(29) + WP_NEXT_POINT);
        gm_set_u32(R(29) + WP_POINT, R(0));
        gm_set_u32(R(28) + 68, R(0));
        R(0) = gm_u32(R(29) + WP_ANM_KIND);
        STFS(sp + 68, 2);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
        STFS(sp + 12, 1);
        STFS(sp + 28, 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(29) + AC_POS + 8);
            R(3) = 0x10000u;
            LFS(1, R(29) + AC_POS + 4);
            R(0) = R(3) + 25880;
            LFS(2, R(29) + AC_POS);
            R(5) = 2048;
            STFS(sp + 56, 2);
            STFS(sp + 60, 1);
            STFS(sp + 64, 0);
            R(3) = gm_u32(R(30) + 13196);
            R(4) = gm_u32(R(29) + WP_POINT);
            R(0) = ((int32_t)R(3) * (int32_t)R(0));
            R(3) = R(30) + R(0);
            R(3) = R(3) + 13204;
            BL(0x809052E0u, hle_fn_800F57A0);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, sp + 60);
                LFS(0, R(31) + 276);
                FS(0, F(1) + F(0));
                STFS(sp + 60, 0);
            }
            R(6) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(4) = sp + 56;
            R(3) = gm_u32(R(29) + WP_POINT);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x80905310u, hle_fn_2_19ED50);
        }
        R(3) = R(29);
        BL(0x80905318u, hle_fn_2_197C10);
    }
    R(4) = gm_u32(R(29) + 604);
    R(3) = R(29);
    R(5) = gm_u32(R(29) + 608);
    BL(0x80905328u, hle_fn_2_19BDE0);
    NV_R(30, 0x80430000u);
    R(3) = gm_u32(CS_SEQ_MNG_P);
    BL(0x80905334u, hle_GetCutName__11dCsSeqMng_cFv);
    if (CMPS(R(3), 91) != 0) {
        R(3) = R(29);
        BL(0x80905344u, hle_fn_2_19B8E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80905354u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u8(R(28) + 1718);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = gm_u32(R(30) - 24148);
                    R(0) = 1;
                    R(5) = R(28);
                    R(4) = 41;
                    gm_set_u8(R(28) + 1764, (uint8_t)R(0));
                    R(6) = 0;
                    R(7) = 128;
                    BL(0x80905388u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                }
            } else {
                R(3) = R(29);
                R(4) = R(28);
                BL(0x80905398u, hle_setEnemyDieByStar__12daWmPlayer_cFP10dWmEnemy_c);
            }
        }
    }
}

/* 0x809053C0: probably arrived at the next point: stop, pass or the course's cut - the point's kind, the walk state (+ 552), the sounds, the fader (by use) */
static void wp_arrive(GM_CTX) {
    I2_FN(0x809053C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, R(3));
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(WM_MAP_P));
    R(4) = R(30);
    R(5) = gm_u32(R(30) + WP_POINT);
    R(3) = sp + 8;
    BL(0x809053F0u, hle_fn_2_19BA40);
    NV_R(28, 0x80430000u);
    NV_R(29, 0x80430000u);
    R(4) = gm_u32(INFO_P);
    R(3) = R(30);
    R(0) = gm_u8(WM_WORLD_NO);
    R(4) = R(4) + R(0);
    NV_R(27, gm_u8(R(4) + 917));
    BL(0x80905410u, hle_fn_2_199480);
    if (CMPS(R(27), R(3)) == 0) {
        R(3) = gm_u32(R(28) - 24708);
        R(0) = gm_u8(R(29) - 23987);
        R(3) = R(3) + R(0);
        R(0) = gm_u8(R(3) + 937);
        if (CMPS(R(0), 0) == 0) {
            BL(0x80905434u, hle_CheckIfSinglePlayer);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 0x80430000u);
                R(5) = R(30) + 172;
                R(3) = gm_u32(SE_P);
                R(4) = 54;
                R(6) = 2;
                BL(0x80905454u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
                R(3) = gm_u32(R(29) - 23940);
                R(5) = R(30) + 172;
                R(4) = 55;
                R(6) = 1;
                BL(0x80905468u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
            }
        }
    }
    R(3) = R(30);
    BL(0x80905470u, hle_fn_2_19F4D0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80940000u;
        R(3) = R(30);
        LFS(1, F_0);
        R(4) = sp + 8;
        R(5) = 1;
        R(6) = 1;
        FU(2) = FU(1);
        R(7) = 0;
        BL(0x8090549Cu, hle_fn_2_197FD0);
        R(3) = R(30);
        BL(0x809054A4u, hle_fn_2_1983D0);
        R(11) = sp + 48;
        return;
    }
    R(3) = R(30);
    BL(0x809054B0u, hle_fn_2_19B540);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809054BCu, fn_2_15BEF0_808C96A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x809054CCu, hle_fn_2_198250);
            R(4) = 0x80940000u;
            R(3) = R(30);
            LFS(1, F_0);
            R(4) = sp + 8;
            R(5) = 1;
            R(6) = 1;
            FU(2) = FU(1);
            R(7) = 0;
            BL(0x809054F0u, hle_fn_2_197FD0);
            R(11) = sp + 48;
            return;
        }
    }
    R(4) = gm_u32(R(30) + WP_POINT);
    R(3) = R(30);
    BL(0x80905500u, hle_fn_2_19A6B0);
    if (CMPS(R(3), 0) == 0) {
        R(4) = gm_u32(R(30) + WP_POINT);
        R(3) = R(30);
        BL(0x809056E0u, hle_fn_2_19A390);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x809056F4u, fn_2_19F7E0_8090CF90);
            R(4) = 0x809A0000u;
            R(3) = R(30);
            R(0) = gm_u32(D_809A0DD8);
            gm_set_u32(R(30) + WP_POINT, R(0));
            BL(0x80905708u, hle_fn_2_1981F0);
            R(11) = sp + 48;
            return;
        }
        R(5) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(3) = R(30);
        NV_R(28, gm_u32(R(30) + WP_DIR));
        R(4) = sp + 8;
        NV_R(27, gm_u32(R(5) + 340));
        BL(0x80905724u, hle_fn_2_199220);
        R(4) = gm_u32(R(30) + WP_DIR);
        R(3) = R(30);
        BL(0x80905730u, hle_fn_2_19A750);
        if (CMPS(R(27), 53) == 0) {
            if (CMPS(R(28), 1) == 0) {
                R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
                R(0) = gm_u32(R(3) + 340);
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(30);
                    BL(0x80905758u, hle_fn_2_198180);
                    R(11) = sp + 48;
                    return;
                }
            }
        }
        R(0) = (int16_t)ld16(base, (R(30) + WP_TARGET_ANG + 2));
        st16(base, (R(30) + AC_ANG3D_Y), R(0));
        st16(base, (R(30) + AC_ANG_Y), R(0));
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(30) + 668);
    R(0) = gm_u32(R(3) + 112);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(30) + AC_POS);
        LFS(1, R(30) + AC_POS + 4);
        LFS(0, R(30) + AC_POS + 8);
        STFS(R(30) + AC_LAST_POS, 2);
        STFS(R(30) + AC_LAST_POS + 4, 1);
        STFS(R(30) + AC_LAST_POS + 8, 0);
    }
    R(3) = gm_u32(R(30) + 668);
    R(4) = 64;
    R(5) = 0;
    BL(0x80905540u, hle_fn_4_560F0);
    R(4) = gm_u32(R(30) + WP_POINT);
    R(3) = R(30);
    BL(0x8090554Cu, hle_fn_2_19A390);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x10000u;
        R(5) = gm_u32(R(31) + 13196);
        R(0) = R(3) + 25880;
        R(4) = gm_u32(R(30) + WP_POINT);
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(5) = 1024;
        R(3) = R(31) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80905578u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) == 0) {
            R(4) = 0x80940000u;
            R(3) = R(30);
            LFS(1, F_0);
            R(4) = sp + 8;
            R(5) = 1;
            R(6) = 1;
            FU(2) = FU(1);
            R(7) = 0;
            BL(0x809055A4u, hle_fn_2_197FD0);
            R(3) = R(30);
            R(4) = 0;
            BL(0x809055B0u, fn_2_19F7E0_8090CF90);
            R(3) = R(30);
            BL(0x809055B8u, hle_fn_2_1983D0);
            R(3) = R(30);
            BL(0x809056D0u, hle_fn_2_199DF0);
            R(11) = sp + 48;
            return;
        }
    }
    BL(0x809055C0u, hle_fn_800F9080);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x809055D0u, hle_fn_2_19AFA0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x809055E0u, hle_fn_2_19B600);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                BL(0x809055F0u, hle_fn_2_19AE40);
                R(4) = gm_u32(R(30) + WP_DIR);
                if (CMPS(R(4), R(3)) == 0) {
                    R(3) = R(30);
                    BL(0x80905604u, hle_fn_2_1989F0);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(2, R(30) + 708);
                        R(3) = R(31);
                        LFS(1, R(30) + 712);
                        LFS(0, R(30) + 716);
                        STFS(R(30) + AC_POS, 2);
                        R(4) = gm_u32(R(30) + WP_POINT);
                        STFS(R(30) + AC_POS + 4, 1);
                        R(5) = gm_u32(R(30) + WP_DIR);
                        STFS(R(30) + AC_POS + 8, 0);
                        BL(0x80905634u, hle_fn_2_174E80);
                        gm_set_u32(R(30) + WP_NEXT_POINT, R(3));
                        R(3) = R(30);
                        R(4) = gm_u32(R(30) + WP_DIR);
                        BL(0x80905644u, hle_fn_2_198B10);
                        R(4) = gm_u32(R(30) + WP_DIR);
                        R(3) = R(30);
                        R(5) = 1;
                        BL(0x80905654u, hle_fn_2_1990E0);
                        R(3) = R(30);
                        BL(0x8090565Cu, hle_fn_2_1976F0);
                        R(3) = R(30);
                        BL(0x809056D0u, hle_fn_2_199DF0);
                        R(11) = sp + 48;
                        return;
                    }
                }
                R(4) = 0x80940000u;
                R(3) = R(30);
                LFS(1, F_0);
                R(4) = sp + 8;
                R(5) = 1;
                R(6) = 1;
                FU(2) = FU(1);
                R(7) = 0;
                BL(0x80905684u, hle_fn_2_197FD0);
                R(3) = R(30);
                R(4) = 0;
                BL(0x80905690u, hle_fn_2_196BD0);
                R(3) = R(30);
                BL(0x80905698u, hle_fn_2_197070);
                R(3) = R(30);
                BL(0x809056D0u, hle_fn_2_199DF0);
                R(11) = sp + 48;
                return;
            }
        }
    }
    R(4) = 0x80940000u;
    R(3) = R(30);
    LFS(1, F_0);
    R(4) = sp + 8;
    R(5) = 1;
    R(6) = 1;
    FU(2) = FU(1);
    R(7) = 0;
    BL(0x809056C0u, hle_fn_2_197FD0);
    R(3) = R(30);
    BL(0x809056C8u, hle_fn_2_1968F0);
    R(3) = R(30);
    BL(0x809056D0u, hle_fn_2_199DF0);
    R(11) = sp + 48;
}

/* 0x80905780: probably the walk's landing at a point: the animation, the effects ended (by use) */
static void wp_landing(GM_CTX) {
    I2_FN(0x80905780u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    LFS(0, R(4) + 0);
    R(11) = 0x80940000u;
    STFS(R(3) + AC_POS, 0);
    R(8) = 0x10000u;
    { uint32_t ea_ = R(11) - 10200; R(10) = ld32(base, ea_); R(11) = ea_; }
    FU(30) = FU(1);
    LFS(0, R(4) + 4);
    FU(31) = FU(2);
    STFS(R(3) + 176, 0);
    NV_R(23, R(3));
    R(9) = gm_u32(R(11) + 4);
    LFS(0, R(4) + 8);
    NV_R(24, R(4));
    R(0) = gm_u32(R(11) + 8);
    NV_R(25, R(5));
    STFS(R(3) + 180, 0);
    NV_R(26, R(6));
    NV_R(27, R(7));
    NV_R(31, sp + 8);
    gm_set_u32(sp + 8, R(10));
    NV_R(22, R(8) + 25880);
    NV_R(30, 0);
    NV_R(29, 0);
    gm_set_u32(sp + 12, R(9));
    NV_R(21, 0x80430000u);
    gm_set_u32(sp + 16, R(0));
    for (;;) {
        R(3) = gm_u32(R(23) + 668);
        R(4) = gm_u32(R(31) + 0);
        BL(0x80905818u, hle_fn_4_56AA0);
        R(6) = gm_u32(R(21) - 24180);
        NV_R(28, R(3));
        R(4) = gm_u32(R(23) + 556);
        R(0) = gm_u32(R(6) + 13196);
        R(5) = gm_u32(R(31) + 0);
        R(0) = ((int32_t)R(0) * (int32_t)R(22));
        R(3) = R(6) + R(0);
        R(3) = R(3) + 13204;
        BL(0x8090583Cu, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            int skip_35 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(29), 2) != 0) skip_35 = 1;
            }
            if (!skip_35) {
                R(0) = gm_u32(R(23) + 668);
                R(3) = R(0) + R(28);
                R(0) = gm_u8(R(3) + 636);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(30, 1);
                }
            }
            R(3) = gm_u32(R(23) + 668);
            R(4) = R(28);
            R(5) = R(24);
            BL(0x8090587Cu, hle_fn_4_56510);
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 3) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = gm_u32(R(23) + 668);
        BL(0x8090589Cu, hle_fn_4_55FC0);
    }
    LFS(0, R(24) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
    STFS(R(23) + 184, 0);
    R(0) = -1;
    LFS(0, R(24) + 4);
    STFS(R(23) + 188, 0);
    LFS(0, R(24) + 8);
    STFS(R(23) + 192, 0);
    gm_set_u32(R(23) + 564, R(0));
    STFS(R(23) + 236, 30);
    STFS(R(23) + 268, 31);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(23) + 396, (uint8_t)R(0));
    }
    if (CMPS(R(26), 0) != 0) {
        R(0) = 6;
        gm_set_u32(R(23) + 572, R(0));
    }
    R(3) = R(23);
    R(4) = R(27);
    R(5) = -1;
    BL(0x809058F4u, hle_fn_2_199840);
    R(3) = R(23);
    BL(0x809058FCu, hle_fn_800FDC80);
    R(11) = sp + 80;
}

/* 0x80905930: + 596 = + 552 = 5 (by use: the walk state) */
static void wp_setWalkState5(GM_CTX) {
    R(0) = 5;
    gm_set_u32(R(3) + 596, R(0));
    gm_set_u32(R(3) + WP_PROC, R(0));
}

/* 0x80905940: proc 5 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_5(GM_CTX) {
    I2_FN(0x80905940u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 596);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 596, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 572);
        BL(0x8090596Cu, hle_fn_2_198D00);
        R(0) = (int16_t)ld16(base, (R(31) + WP_TARGET_ANG + 2));
        R(3) = R(31);
        st16(base, (R(31) + AC_ANG3D_Y), R(0));
        st16(base, (R(31) + AC_ANG_Y), R(0));
        BL(0x80905980u, hle_fn_2_1976F0);
    }
}

/* 0x809059A0: the speeds (+ 236, + 276) zeroed, the walk state (+ 552) 3 */
static void wp_setWalkState3(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 3;
    LFS(0, F_0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_ACCEL_Y, 0);
    gm_set_u32(R(3) + WP_PROC, R(0));
}

/* 0x809059C0: proc 3 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_3(GM_CTX) {
    I2_FN(0x809059C0u);
    NV_R(31, R(3));
    BL(0x809059D8u, fn_8006CC00);
    R(3) = R(31);
    BL(0x809059E0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
}

/* 0x80905A00: the walk state (+ 552) 10 */
static void wp_setWalkState10(GM_CTX) {
    R(0) = 10;
    gm_set_u32(R(3) + WP_PROC, R(0));
}

/* 0x80905A10: proc 10 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_10(GM_CTX) {
    I2_FN(0x80905A10u);
    NV_R(30, R(3));
    BL(0x80905A2Cu, hle_checkWalkPlayers__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(CS_SEQ_MNG_P));
        BL(0x80905A40u, hle_isPlayerStarMode__12daWmPlayer_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = 39;
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x80905A60u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
        } else {
            R(3) = R(31);
            R(4) = 51;
            R(5) = 0;
            R(6) = 0;
            R(7) = 128;
            BL(0x80905A7Cu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
        }
        R(3) = R(30);
        BL(0x80905A84u, hle_fn_2_1968F0);
    }
}

/* 0x80905AA0: the walk state (+ 552) 11 */
static void wp_setWalkState11(GM_CTX) {
    R(0) = 11;
    gm_set_u32(R(3) + WP_PROC, R(0));
}

/* 0x80905AB0: proc 11 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_11(GM_CTX) {
    I2_FN(0x80905AB0u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    NV_R(31, R(3));
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 1024;
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80905AF0u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80905AFCu, hle_fn_800FB990);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + WP_POINT);
            R(3) = R(31);
            BL(0x80905B10u, hle_fn_2_19A390);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0x80430000u;
                R(5) = R(31);
                R(3) = gm_u32(R(3) - 24148);
                R(4) = 18;
                R(6) = 0;
                R(7) = 128;
                BL(0x80905B34u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                R(3) = R(31);
                BL(0x80905B3Cu, hle_fn_2_1983D0);
            } else {
                R(3) = 0x80430000u;
                R(5) = R(31);
                R(3) = gm_u32(R(3) - 24148);
                R(4) = 19;
                R(6) = 0;
                R(7) = 128;
                BL(0x80905B5Cu, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
                R(3) = R(31);
                BL(0x80905B64u, hle_fn_2_1983D0);
            }
        }
    }
}

/* 0x80905B80: the walk state (+ 552) 4 */
static void wp_setWalkState4(GM_CTX) {
    R(0) = 4;
    gm_set_u32(R(3) + WP_PROC, R(0));
}

/* 0x80905B90: proc 4 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_4(GM_CTX) {
    return;
}

/* 0x80905BA0: probably the pipe (WM_DOKAN) at the next point (+ 560, kept at + 672): the jump into it, the animation, the effects ended (by use) */
static void wp_pipeIn(GM_CTX) {
    I2_FN(0x80905BA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 642;
    R(4) = gm_u32(R(31) + WP_NEXT_POINT);
    BL(0x80905BC0u, hle_fn_800F9BE0);
    gm_set_u32(R(31) + 672, R(3));
    R(4) = 0x80940000u;
    LFS(0, F_60);
    R(4) = 4;
    LFS(1, R(3) + 172);
    R(5) = -1;
    STFS(sp + 8, 1);
    LFS(1, R(3) + 176);
    STFS(sp + 12, 1);
    FS(0, F(1) + F(0));
    LFS(1, R(3) + 180);
    R(3) = R(31);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    BL(0x80905BFCu, hle_fn_2_199840);
    R(4) = 0x80320000u;
    R(3) = 0x80940000u;
    R(4) = R(4) - 11364;
    LFS(2, F_M10);
    R(6) = (int16_t)ld16(base, (R(4) + 30));
    R(3) = R(31);
    LFS(1, R(4) + 20);
    R(4) = R(31) + 172;
    R(5) = sp + 8;
    BL(0x80905C24u, hle_fn_800F6110);
    R(0) = 1;
    gm_set_u8(R(31) + WP_WAIT_WALK, (uint8_t)R(0));
    R(3) = R(31);
    BL(0x80905C34u, hle_fn_800FDC80);
    R(0) = 7;
    gm_set_u32(R(31) + WP_PROC, R(0));
}

/* 0x80905C50: proc 7 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_7(GM_CTX) {
    I2_FN(0x80905C50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(0, F_60);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 672);
    LFS(1, R(5) + 172);
    STFS(sp + 8, 1);
    LFS(1, R(5) + 176);
    STFS(sp + 12, 1);
    FS(0, F(1) + F(0));
    LFS(1, R(5) + 180);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    BL(0x80905C94u, fn_8006CC00);
    R(3) = R(31);
    BL(0x80905C9Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 6;
    BL(0x80905CACu, hle_fn_2_19AE90);
    R(0) = gm_u32(R(31) + WP_ANM_KIND);
    if (CMPS(R(0), 5) == 0) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            R(4) = 5;
            R(5) = -1;
            BL(0x80905CDCu, hle_fn_2_199840);
        }
    }
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80905CE8u, hle_fn_2_19F200);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80940000u;
        R(3) = R(31);
        LFS(1, F_0);
        R(4) = sp + 8;
        R(5) = 1;
        R(6) = 1;
        FU(2) = FU(1);
        R(7) = 0;
        BL(0x80905D14u, hle_fn_2_197FD0);
        R(0) = gm_u32(R(31) + WP_NEXT_POINT);
        R(3) = R(31);
        gm_set_u32(R(31) + WP_POINT, R(0));
        BL(0x80905D24u, hle_fn_2_198590);
    }
}

/* 0x80905D40: probably the pipe at the current point (+ 672), the timer + 692, its footsteps (by use) */
static void wp_pipeStart(GM_CTX) {
    I2_FN(0x80905D40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80320000u;
    R(5) = R(5) - 11364;
    NV_R(31, R(3));
    R(0) = (int16_t)ld16(base, (R(5) + 184));
    R(4) = gm_u32(R(3) + WP_POINT);
    gm_set_u32(R(3) + 692, R(0));
    R(3) = 642;
    BL(0x80905D70u, hle_fn_800F9BE0);
    gm_set_u32(R(31) + 672, R(3));
    R(4) = 0x80940000u;
    LFS(0, F_60);
    R(7) = 0x80940000u;
    LFS(2, R(3) + 176);
    R(5) = 0x80430000u;
    LFS(3, R(3) + 172);
    R(4) = 7;
    FS(0, F(2) + F(0));
    R(6) = gm_u32(R(31) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    LFS(1, R(3) + 180);
    R(3) = gm_u32(SE_P);
    STFS(sp + 16, 1);
    R(5) = gm_u8(R(6) + 337);
    STFS(sp + 8, 3);
    R(6) = gm_u8(R(6) + 338);
    STFS(sp + 12, 0);
    LFS(1, F_0);
    BL(0x80905DBCu, hle_fn_80105060);
    R(3) = 0x80430000u;
    LFS(3, sp + 8);
    LFS(2, sp + 12);
    R(0) = 8;
    LFS(0, F_100);
    LFS(1, sp + 16);
    FS(0, F(2) - F(0));
    STFS(R(31) + 508, 3);
    STFS(R(31) + 516, 1);
    STFS(R(31) + 512, 0);
    gm_set_u32(R(31) + WP_PROC, R(0));
}

/* 0x80905E00: proc 8 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_8(GM_CTX) {
    I2_FN(0x80905E00u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 692);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 692, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0x80940000u;
        R(5) = 0x80320000u;
        LFS(0, F_0_95);
        R(5) = R(5) - 11364;
        STFS(R(3) + 664, 0);
        R(4) = R(3) + 508;
        R(3) = R(3) + 172;
        LFS(1, R(5) + 192);
        BL(0x80905E48u, hle_fn_80160D10);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80905E58u, hle_fn_2_1982F0);
        }
    }
}

/* 0x80905E70: probably out of the pipe at the current point (+ 396 = 1, + 692): the walk to a link that is open (by use) */
static void wp_pipeOut(GM_CTX) {
    I2_FN(0x80905E70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 1;
    R(4) = 0x80320000u;
    gm_set_u8(R(3) + PL_WALKING, (uint8_t)R(0));
    R(4) = R(4) - 11364;
    NV_R(27, R(3));
    NV_R(31, 0x80940000u);
    R(0) = (int16_t)ld16(base, (R(4) + 184));
    NV_R(31, R(31) - 10480);
    gm_set_u32(R(3) + 692, R(0));
    R(3) = 642;
    R(4) = gm_u32(R(27) + WP_POINT);
    BL(0x80905EB4u, hle_fn_800F9BE0);
    gm_set_u32(R(27) + 672, R(3));
    LFS(0, R(31) + 292);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 172);
    LFS(1, R(3) + 180);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    R(3) = gm_u32(R(27) + PL_NEXT);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    STFS(R(27) + 508, 3);
    STFS(R(27) + 512, 0);
    STFS(R(27) + 516, 1);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        LFS(0, R(27) + AC_POS);
        STFS(R(3) + 172, 0);
        LFS(0, R(27) + AC_POS + 4);
        STFS(R(3) + 176, 0);
        LFS(0, R(27) + AC_POS + 8);
        STFS(R(3) + 180, 0);
        R(3) = gm_u32(R(3) + 388);
    }
    R(6) = gm_u32(R(27) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 7;
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    LFS(1, R(31) + 224);
    BL(0x80905F34u, hle_fn_80105060);
    R(3) = 0x80430000u;
    NV_R(29, -1);
    NV_R(30, gm_u32(WM_MAP_P));
    NV_R(28, 0);
    for (;;) {
        R(4) = gm_u32(R(27) + WP_POINT);
        R(3) = R(30);
        R(5) = R(28);
        BL(0x80905F54u, hle_fn_2_172160);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(27) + WP_POINT);
            R(3) = R(30);
            R(5) = R(28);
            BL(0x80905F6Cu, hle_fn_2_172250);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(27) + WP_POINT);
                R(3) = R(30);
                R(5) = R(28);
                BL(0x80905F84u, hle_fn_2_174E80);
                NV_R(29, R(3));
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 6) >= 0) break;
        GM_LOOP();
    }
    LFS(2, R(31) + 236);
    R(0) = 1;
    R(3) = 0x80320000u;
    gm_set_u8(R(27) + 424, (uint8_t)R(0));
    R(3) = R(3) - 11364;
    LFS(0, R(31) + 300);
    gm_set_u32(R(27) + WP_NEXT_POINT, R(29));
    R(0) = 9;
    R(11) = sp + 48;
    STFS(R(27) + AC_SCALE, 2);
    STFS(R(27) + AC_SCALE + 4, 2);
    STFS(R(27) + AC_SCALE + 8, 2);
    LFS(1, R(3) + 24);
    FS(1, F(1) - F(2));
    gm_set_u32(R(27) + WP_PROC, R(0));
    FS(0, F(1) / F(0));
    STFS(R(27) + 772, 0);
}

/* 0x80905FF0: proc 9 (the proc table at 0x8093D760, called through __ptmf_scall every frame, by use) */
static void proc_9(GM_CTX) {
    I2_FN(0x80905FF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 16;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_SCALE + 8);
    LFS(2, R(3) + 772);
    LFS(1, R(3) + AC_SCALE + 4);
    LFS(0, R(3) + AC_SCALE);
    FS(3, F(3) + F(2));
    NV_R(29, gm_u32(WM_MAP_P));
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(2));
    R(5) = 0;
    STFS(R(3) + AC_SCALE + 4, 1);
    STFS(R(3) + AC_SCALE, 0);
    STFS(R(3) + AC_SCALE + 8, 3);
    R(3) = gm_u32(R(3) + 668);
    BL(0x8090604Cu, hle_fn_4_560F0);
    NV_R(30, 0x80320000u);
    R(3) = R(31) + 172;
    NV_R(30, R(30) - 11364);
    R(4) = R(31) + 508;
    LFS(1, R(30) + 192);
    BL(0x80906064u, hle_fn_80160D10);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 24);
        STFS(R(31) + AC_SCALE, 0);
        R(3) = gm_u32(R(31) + 692);
        STFS(R(31) + AC_SCALE + 4, 0);
        STFS(R(31) + AC_SCALE + 8, 0);
        R(0) = (int16_t)ld16(base, (R(30) + 184));
        if (CMPS(R(3), R(0)) == 0) {
            NV_R(30, gm_u32(R(31) + PL_NEXT));
            for (;;) {
                if (CMPS(R(30), 0) == 0) break;
                GM_LOOP();
                R(4) = gm_u32(R(31) + WP_POINT);
                R(3) = R(30);
                R(5) = gm_u32(R(31) + WP_NEXT_POINT);
                R(6) = 0;
                BL(0x809060A8u, hle_fn_2_17F2A0);
                NV_R(30, gm_u32(R(30) + 388));
            }
        }
        R(3) = gm_u32(R(31) + 692);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 692, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(29) + 13196);
            R(3) = R(29) + 0x60000u;
            R(4) = gm_u32(R(31) + WP_POINT);
            R(0) = ((int32_t)R(0) * 16136);
            R(5) = gm_u32(R(31) + WP_NEXT_POINT);
            R(3) = R(3) + R(0);
            R(3) = R(3) - 14348;
            BL(0x809060E4u, hle_fn_800F3330);
            R(4) = R(3);
            R(3) = R(31);
            BL(0x809060F0u, hle_fn_2_198B10);
            R(0) = gm_u32(R(29) + 13196);
            R(3) = R(29) + 0x60000u;
            R(4) = gm_u32(R(31) + WP_POINT);
            R(0) = ((int32_t)R(0) * 16136);
            R(5) = gm_u32(R(31) + WP_NEXT_POINT);
            R(3) = R(3) + R(0);
            R(3) = R(3) - 14348;
            BL(0x80906110u, hle_fn_800F3330);
            R(4) = R(3);
            R(3) = R(31);
            R(5) = 1;
            BL(0x80906120u, hle_fn_2_1990E0);
            NV_R(30, 0x80430000u);
            R(5) = gm_u32(R(31) + WP_NEXT_POINT);
            R(4) = gm_u32(WM_MAP_P);
            R(3) = sp + 20;
            BL(0x80906134u, hle_fn_80100200);
            LFS(0, sp + 20);
            R(3) = sp + 8;
            STFS(R(31) + 508, 0);
            R(5) = gm_u32(R(31) + WP_POINT);
            LFS(0, sp + 24);
            STFS(R(31) + 512, 0);
            LFS(0, sp + 28);
            STFS(R(31) + 516, 0);
            R(4) = gm_u32(R(30) - 24180);
            BL(0x8090615Cu, hle_fn_80100200);
            LFS(0, sp + 8);
            R(3) = R(31);
            STFS(R(31) + 612, 0);
            LFS(0, sp + 12);
            STFS(R(31) + 616, 0);
            LFS(0, sp + 16);
            STFS(R(31) + 620, 0);
            BL(0x8090617Cu, hle_fn_2_196F80);
        }
    }
}

/* 0x809061A0: (this, k): the walk to the link k started if open (by use) */
static void wp_tryWalk(GM_CTX) {
    I2_FN(0x809061A0u);
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(29, R(4));
    NV_R(30, gm_u32(WM_MAP_P));
    R(5) = R(29);
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = R(30);
    BL(0x809061D8u, hle_fn_2_172160);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(31) + WP_POINT);
        R(3) = R(30);
        R(5) = R(29);
        BL(0x809061F0u, hle_fn_2_172250);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + WP_POINT);
            R(3) = R(31);
            BL(0x80906204u, hle_fn_2_19A570);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u32(R(31) + WP_POINT);
                R(3) = R(30);
                R(5) = R(29);
                BL(0x8090621Cu, hle_fn_2_174E80);
                R(4) = 0x10000u;
                R(5) = gm_u32(R(30) + 13196);
                R(0) = R(4) + 25880;
                R(0) = ((int32_t)R(5) * (int32_t)R(0));
                R(4) = R(3);
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x8090623Cu, hle_fn_800F56B0);
                R(0) = gm_u8(R(3) + 0);
                if (CMPS(R(0), 87) == 0) {
                    R(0) = gm_u8(R(3) + 2);
                    if (CMPS(R(0), 83) != 0) {
                        NV_R(30, 0x809A0000u);
                        R(4) = gm_u32(D_809A2398);
                        R(3) = gm_u32(R(4) + 1332);
                        R(4) = gm_u8(R(4) + 1350);
                        R(0) = gm_u8(R(3) + 597);
                        R(0) = R(4) | R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(31) + WP_POINT);
                            BL(0x80906278u, hle_fn_800FD130);
                            R(4) = gm_u32(R(30) + 9112);
                            R(0) = 1;
                            gm_set_u8(R(4) + 1348, (uint8_t)R(0));
                            gm_set_u8(R(4) + 1350, (uint8_t)R(0));
                            gm_set_u32(R(4) + 1372, R(3));
                        }
                        R(3) = 0;
                        return;
                    }
                }
            }
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809062C0: the direction (+ 572): which neighbour of the current point the next point is; the camera, the walk (by use) */
static void wp_setDirToNext(GM_CTX) {
    I2_FN(0x809062C0u);
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(WM_MAP_P));
    BL(0x809062ECu, hle_fn_2_19BD60);
    R(0) = gm_u32(R(31) + 13196);
    R(3) = R(31) + 0x60000u;
    R(4) = gm_u32(R(29) + WP_POINT);
    R(0) = ((int32_t)R(0) * 16136);
    R(5) = gm_u32(R(29) + WP_NEXT_POINT);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x8090630Cu, hle_fn_800F3330);
    gm_set_u32(R(29) + WP_DIR, R(3));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x8090631Cu, hle_fn_2_19A750);
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) + 9112);
    BL(0x80906328u, fn_2_1C3950_80931100);
}

/* 0x80906350: the target angle set (wp_setTargetAngle), the angle (+ 256 .. 260) = it */
static void wp_turnToTarget(GM_CTX) {
    I2_FN(0x80906350u);
    NV_R(31, R(3));
    BL(0x80906368u, hle_fn_2_198BF0);
    R(4) = (int16_t)ld16(base, (R(31) + WP_TARGET_ANG));
    R(3) = (int16_t)ld16(base, (R(31) + WP_TARGET_ANG + 2));
    R(0) = (int16_t)ld16(base, (R(31) + WP_TARGET_ANG + 4));
    st16(base, (R(31) + AC_ANG_X), R(4));
    st16(base, (R(31) + AC_ANG_Y), R(3));
    st16(base, (R(31) + AC_ANG_X + 4), R(0));
}

/* 0x809063A0: wp_setTargetAngle(this, dir): the target angle (+ 472 .. 476) from the direction's table (0x8093D840) */
static void wp_setTargetAngle(GM_CTX) {
    R(5) = 0x80940000u;
    R(6) = 0;
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    st16(base, (R(3) + WP_TARGET_ANG), R(6));
    R(5) = R(5) - 10176;
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    st16(base, (R(3) + WP_TARGET_ANG + 2), R(0));
    st16(base, (R(3) + WP_TARGET_ANG + 4), R(6));
}

/* 0x809063D0: probably (this, k): the walk kind by the link k's action (21 / 22 ..) (by use) */
static void wp_walkKindOf(GM_CTX) {
    I2_FN(0x809063D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(30, R(4));
    NV_R(31, R(30));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(29) + WP_POINT);
        R(3) = gm_u32(R(3) - 24180);
        R(5) = R(30);
        BL(0x80906410u, hle_fn_2_174F10);
        if (CMPS(R(3), 21) == 0) {
            NV_R(31, 4);
        } else {
            if (CMPS(R(3), 22) == 0) {
                NV_R(31, 5);
            }
        }
    }
    if (CMPU(R(30), 0x1u) <= 0) {
        R(3) = R(29);
        R(4) = R(31);
        BL(0x80906440u, hle_fn_2_198BF0);
    } else {
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(29) + WP_POINT);
        R(4) = gm_u32(WM_MAP_P);
        R(3) = sp + 8;
        BL(0x80906458u, hle_fn_80100200);
        LFS(0, sp + 16);
        R(4) = R(29);
        LFS(1, sp + 12);
        R(3) = sp + 20;
        LFS(2, sp + 8);
        STFS(sp + 32, 2);
        STFS(sp + 36, 1);
        STFS(sp + 40, 0);
        R(5) = gm_u32(R(29) + WP_NEXT_POINT);
        BL(0x80906480u, hle_fn_2_19BA40);
        R(3) = sp + 32;
        R(4) = sp + 20;
        BL(0x8090648Cu, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
        st16(base, (R(29) + WP_TARGET_ANG + 2), R(3));
    }
}

/* 0x809064B0: probably (this, kind): the walk speeds (+ 268, + 276 ..) by the kind (by use) */
static void wp_setWalkSpeed(GM_CTX) {
    I2_FN(0x809064B0u);
    R(0) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    NV_R(30, 0x80940000u);
    NV_R(30, R(30) - 10480);
    NV_R(29, R(3));
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(4), 0) != 0) {
            if (CMPS(R(4), 1) == 0) {
                LFS(0, R(30) + 224);
                R(4) = 0x80320000u;
                STFS(R(3) + 268, 0);
                R(4) = R(4) - 11364;
                LFS(1, R(30) + 320);
                STFS(R(3) + 276, 0);
                LFS(0, R(4) + 4);
                FS(0, F(1) * F(0));
                STFS(R(3) + 236, 0);
                STFS(R(3) + 280, 0);
                return;
            }
            return;
        }
        LFS(2, R(30) + 224);
        R(4) = 0x80320000u;
        STFS(R(3) + 268, 2);
        R(4) = R(4) - 11364;
        LFS(1, R(30) + 316);
        STFS(R(3) + 276, 2);
        LFS(0, R(4) + 4);
        FS(0, F(1) * F(0));
        STFS(R(3) + 280, 2);
        STFS(R(3) + 236, 0);
        return;
    }
    NV_R(31, 0x80320000u);
    R(4) = gm_u32(R(3) + 556);
    NV_R(31, R(31) - 11364);
    R(5) = gm_u32(R(3) + 560);
    LFS(1, R(31) + 4);
    BL(0x80906564u, hle_fn_800FDF90);
    STFS(R(29) + AC_SPEED_F, 1);
    LFS(0, R(30) + 224);
    LFS(1, R(31) + 12);
    STFS(R(29) + AC_ACCEL_Y, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    LFS(0, R(31) + 16);
    STFS(R(29) + AC_MAX_FALL, 0);
}

/* 0x809065A0: probably the walk animation by the link's action (water, climbing ..), the effects, the sounds (by use) */
static void wp_setWalkAnm(GM_CTX) {
    I2_FN(0x809065A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(27, gm_u32(WM_MAP_P));
    R(5) = R(4);
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = R(27);
    BL(0x809065D0u, hle_fn_2_174F10);
    R(0) = ((int32_t)R(3) * 12);
    R(4) = 0x80320000u;
    NV_R(31, R(3));
    R(4) = R(4) - 11364;
    R(4) = R(4) + R(0);
    NV_R(28, gm_u32(R(4) + 664));
    BL(0x809065ECu, hle_fn_80100F70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_36 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_36 = 1;
    }
    int skip_37 = 0;
    if (!skip_36) {
        R(5) = gm_u32(R(30) + WP_POINT);
        R(4) = R(27);
        R(3) = sp + 44;
        BL(0x80906604u, hle_fn_80100200);
        LFS(0, sp + 52);
        R(4) = R(27);
        LFS(1, sp + 48);
        R(3) = sp + 32;
        LFS(2, sp + 44);
        STFS(sp + 92, 2);
        R(5) = gm_u32(R(30) + WP_NEXT_POINT);
        STFS(sp + 96, 1);
        STFS(sp + 100, 0);
        BL(0x8090662Cu, hle_fn_80100200);
        LFS(2, sp + 36);
        LFS(0, sp + 96);
        LFS(1, sp + 40);
        LFS(3, sp + 32);
        cr_fcmp(ctx, 0, F(0), F(2));
        STFS(sp + 80, 3);
        STFS(sp + 84, 2);
        STFS(sp + 88, 1);
        if (!CR_BIT(ctx, 1)) {
            skip_37 = 1;
        }
        if (!skip_37) {
            R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(0) = gm_u8(R(3) + 338);
            if (CMPU(R(0), 0x5u) == 0) {
                NV_R(28, 139);
                skip_37 = 1;
            }
            if (!skip_37) {
                NV_R(28, 22);
                skip_37 = 1;
            }
        }
    }
    if (!skip_37) {
        if (CMPS(R(31), 14) == 0) {
            R(3) = 0x80430000u;
            NV_R(31, 4);
            R(3) = gm_u32(R(3) - 24708);
            R(0) = gm_u8(R(3) + 896);
            if (CMPS(R(0), 0) != 0) {
                NV_R(31, 2);
            }
            R(0) = ((int32_t)R(31) * 12);
            R(3) = 0x80320000u;
            R(3) = R(3) - 11364;
            R(3) = R(3) + R(0);
            NV_R(28, gm_u32(R(3) + 664));
        }
    }
    if (CMPS(R(28), 5) == 0) {
        R(5) = gm_u32(R(30) + WP_POINT);
        R(4) = R(27);
        R(3) = sp + 20;
        BL(0x809066C0u, hle_fn_80100200);
        LFS(0, sp + 28);
        R(4) = R(27);
        LFS(1, sp + 24);
        R(3) = sp + 8;
        LFS(2, sp + 20);
        STFS(sp + 68, 2);
        STFS(sp + 72, 1);
        STFS(sp + 76, 0);
        R(5) = gm_u32(R(30) + WP_NEXT_POINT);
        BL(0x809066E8u, hle_fn_80100200);
        LFS(0, sp + 16);
        NV_R(29, 0x80430000u);
        LFS(1, sp + 12);
        R(4) = 0;
        LFS(2, sp + 8);
        STFS(sp + 56, 2);
        R(3) = gm_u32(SE_P);
        STFS(sp + 60, 1);
        STFS(sp + 64, 0);
        R(6) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x8090671Cu, hle_fn_80104FD0);
        R(6) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(7) = 0x80940000u;
        R(3) = gm_u32(R(29) - 23940);
        R(4) = 1;
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        LFS(1, F_0);
        BL(0x8090673Cu, hle_fn_80105060);
        R(4) = 0x80320000u;
        R(3) = 0x80940000u;
        R(4) = R(4) - 11364;
        LFS(2, F_M10);
        R(6) = (int16_t)ld16(base, (R(4) + 30));
        R(3) = R(30);
        LFS(1, R(4) + 20);
        R(4) = sp + 68;
        R(5) = sp + 56;
        BL(0x80906764u, hle_fn_800F6110);
    }
    R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(0) = gm_u32(R(3) + 340);
    if (CMPS(R(28), R(0)) != 0) {
        R(0) = 0;
        gm_set_u32(R(30) + 588, R(0));
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(28);
        BL(0x8090678Cu, hle_fn_2_199840);
    }
    R(3) = R(30);
    BL(0x80906794u, hle_fn_800FDC80);
    if (CMPS(R(31), 6) == 0) {
        R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809067B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, 0x80430000u);
        R(5) = R(3);
        R(6) = 0x80990000u;
        R(3) = gm_u32(EF_MGR_P);
        R(6) = R(6) - 28988;
        R(7) = R(30) + 256;
        R(4) = 10;
        R(8) = 0;
        BL(0x809067D4u, hle_fn_80103410);
        gm_set_u32(R(30) + 428, R(3));
        R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x809067ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(5) = R(3);
        R(6) = 0x80990000u;
        R(3) = gm_u32(R(29) - 23956);
        R(6) = R(6) - 28976;
        R(7) = R(30) + 256;
        R(4) = 10;
        R(8) = 0;
        BL(0x8090680Cu, hle_fn_80103410);
        gm_set_u32(R(30) + 432, R(3));
    } else {
        R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        NV_R(29, gm_u8(R(3) + 337));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090682Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        NV_R(28, R(3));
        NV_R(27, gm_u32(EF_MGR_P));
        R(3) = R(29);
        BL(0x80906840u, hle_fn_80100A50);
        NV_R(29, R(3));
        R(3) = R(31);
        BL(0x8090684Cu, hle_fn_80100970);
        R(4) = R(3);
        R(3) = R(27);
        R(5) = R(28);
        R(6) = R(29);
        R(8) = R(30) + 740;
        R(7) = 0;
        BL(0x80906868u, hle_fn_80103410);
        gm_set_u32(R(30) + 428, R(3));
    }
    R(11) = sp + 128;
    R(3) = R(31);
}

/* 0x80906890: probably the walk begun: the direction, the kind, the animation, the sub players' trail (pb_pushPoint) (by use) */
static void wp_beginWalk(GM_CTX) {
    I2_FN(0x80906890u);
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    BL(0x809068B8u, hle_fn_2_198C20);
    R(3) = R(29);
    R(4) = R(31);
    BL(0x809068C4u, hle_fn_2_198D00);
    R(3) = R(29);
    R(4) = R(31);
    BL(0x809068D0u, hle_fn_2_198DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 6);
    gm_set_u32(R(29) + 736, R(3));
    int skip_38 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_38 = 1;
    }
    int skip_39 = 0;
    int skip_40 = 0;
    int skip_41 = 0;
    if (!skip_38) {
        if (CR_BIT(ctx, 0)) {
            if (CMPS(R(3), 4) == 0) {
                skip_40 = 1;
            }
            if (!skip_40) {
                if (!CR_BIT(ctx, 0)) {
                    skip_41 = 1;
                }
                if (!skip_41) {
                    if (CMPS(R(3), 2) >= 0) {
                        skip_38 = 1;
                    }
                    if (!skip_38) {
                        skip_41 = 1;
                    }
                }
            }
        }
        if (!skip_41) {
            if (!skip_40) {
                if (!skip_38) {
                    if (CMPS(R(3), 14) < 0) {
                        if (CMPS(R(3), 9) >= 0) {
                            skip_41 = 1;
                        }
                        if (!skip_41) {
                            skip_39 = 1;
                        }
                    }
                    if (!skip_41) {
                        if (!skip_39) {
                            if (CMPS(R(3), 29) >= 0) {
                                skip_41 = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!skip_41) {
        if (!skip_40) {
            if (!skip_39) {
                NV_R(31, 0);
                skip_41 = 1;
            }
            if (!skip_41) {
                NV_R(31, 0);
                skip_41 = 1;
            }
        }
        if (!skip_41) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(30), 0) != 0) {
        NV_R(30, gm_u32(R(29) + PL_NEXT));
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(29) + WP_NEXT_POINT);
            R(3) = R(30);
            R(5) = R(31);
            BL(0x80906948u, hle_fn_2_180E30);
            NV_R(30, gm_u32(R(30) + 388));
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x10000u;
    R(6) = gm_u32(WM_MAP_P);
    R(0) = R(3) + 25880;
    R(4) = gm_u32(R(29) + WP_NEXT_POINT);
    R(5) = 16384;
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80906980u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(29) + 668);
        R(4) = 2;
        R(5) = 1;
        BL(0x80906998u, hle_fn_4_560F0);
    } else {
        R(3) = gm_u32(R(29) + 668);
        R(4) = 2;
        R(5) = 0;
        BL(0x809069ACu, hle_fn_4_560F0);
    }
}

/* 0x809069D0: probably the next point when the walk goes on by itself (a point it doesn't stop at) (by use) */
static void wp_nextAuto(GM_CTX) {
    I2_FN(0x809069D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(25, gm_u32(R(3) + WP_DIR));
    NV_R(28, gm_u32(WM_MAP_P));
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(24, 0);
    NV_R(29, R(28) + 0x60000u);
    for (;;) {
        R(4) = gm_u32(R(30) + WP_POINT);
        R(3) = R(28);
        R(5) = R(24);
        BL(0x80906A10u, hle_fn_2_172250);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(30) + WP_POINT);
            R(3) = R(28);
            R(5) = R(24);
            BL(0x80906A28u, hle_fn_2_174E80);
            R(0) = gm_u32(R(28) + 13196);
            NV_R(26, R(3));
            R(5) = gm_u32(R(30) + WP_POINT);
            R(4) = R(26);
            R(0) = ((int32_t)R(0) * 16136);
            R(3) = R(29) + R(0);
            R(3) = R(3) - 14348;
            BL(0x80906A48u, hle_fn_800F3330);
            cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(3));
            NV_R(27, R(3));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + WP_NEXT_POINT, R(26));
                R(3) = R(28) + 0x60000u;
                R(4) = gm_u32(R(30) + WP_POINT);
                R(5) = R(26);
                R(0) = gm_u32(R(28) + 13196);
                R(0) = ((int32_t)R(0) * 16136);
                R(3) = R(3) + R(0);
                R(3) = R(3) - 14348;
                BL(0x80906A78u, hle_fn_800F3330);
                NV_R(28, R(3));
                R(3) = R(30);
                BL(0x80906A84u, hle_fn_2_19B6A0);
                FU(2) = FU(1) & ~0x8000000000000000ull;
                R(4) = 0x80940000u;
                R(3) = 0x80940000u;
                LFS(1, F_1);
                LFS(0, F_0_05);
                F(2) = frsp(F(2));
                FS(1, F(2) - F(1));
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(1) = frsp(F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 2) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(2, R(31) + 0);
                    LFS(1, R(31) + 4);
                    LFS(0, R(31) + 8);
                    STFS(R(30) + AC_POS, 2);
                    STFS(R(30) + AC_POS + 4, 1);
                    STFS(R(30) + AC_POS + 8, 0);
                }
                R(3) = R(30);
                R(4) = R(28);
                R(5) = 1;
                BL(0x80906AE0u, hle_fn_2_1990E0);
                gm_set_u32(R(30) + WP_DIR, R(28));
                R(4) = 0x809A0000u;
                R(0) = gm_u32(R(30) + WP_POINT);
                R(3) = R(27);
                gm_set_u32(D_809A0DD8, R(0));
                R(11) = sp + 48;
                return;
            }
        }
        NV_R(24, R(24) + 1);
        if (CMPS(R(24), 6) >= 0) break;
        GM_LOOP();
    }
    NV_R(29, R(28) + 0x60000u);
    NV_R(24, 0);
    for (;;) {
        R(4) = gm_u32(R(30) + WP_POINT);
        R(3) = R(28);
        R(5) = R(24);
        BL(0x80906B1Cu, hle_fn_2_172160);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(30) + WP_POINT);
            R(3) = R(28);
            R(5) = R(24);
            BL(0x80906B34u, hle_fn_2_174E80);
            R(0) = gm_u32(R(28) + 13196);
            NV_R(26, R(3));
            R(5) = gm_u32(R(30) + WP_POINT);
            R(4) = R(26);
            R(0) = ((int32_t)R(0) * 16136);
            R(3) = R(29) + R(0);
            R(3) = R(3) - 14348;
            BL(0x80906B54u, hle_fn_800F3330);
            cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(3));
            NV_R(27, R(3));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + WP_NEXT_POINT, R(26));
                R(3) = R(28) + 0x60000u;
                R(4) = gm_u32(R(30) + WP_POINT);
                R(5) = R(26);
                R(0) = gm_u32(R(28) + 13196);
                R(0) = ((int32_t)R(0) * 16136);
                R(3) = R(3) + R(0);
                R(3) = R(3) - 14348;
                BL(0x80906B84u, hle_fn_800F3330);
                NV_R(28, R(3));
                R(3) = R(30);
                BL(0x80906B90u, hle_fn_2_19B6A0);
                FU(2) = FU(1) & ~0x8000000000000000ull;
                R(4) = 0x80940000u;
                R(3) = 0x80940000u;
                LFS(1, F_1);
                LFS(0, F_0_05);
                F(2) = frsp(F(2));
                FS(1, F(2) - F(1));
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(1) = frsp(F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 2) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    LFS(2, R(31) + 0);
                    LFS(1, R(31) + 4);
                    LFS(0, R(31) + 8);
                    STFS(R(30) + AC_POS, 2);
                    STFS(R(30) + AC_POS + 4, 1);
                    STFS(R(30) + AC_POS + 8, 0);
                }
                R(3) = R(30);
                R(4) = R(28);
                R(5) = 1;
                BL(0x80906BECu, hle_fn_2_1990E0);
                gm_set_u32(R(30) + WP_DIR, R(28));
                R(4) = 0x809A0000u;
                R(0) = gm_u32(R(30) + WP_POINT);
                R(3) = R(27);
                gm_set_u32(D_809A0DD8, R(0));
                R(11) = sp + 48;
                return;
            }
        }
        NV_R(24, R(24) + 1);
        if (CMPS(R(24), 6) >= 0) break;
        GM_LOOP();
    }
    R(3) = 6;
    R(11) = sp + 48;
}

/* 0x80906C30: the current point's course number (mp_pointCourse) (by use) */
static void wp_curPointCourse(GM_CTX) {
    R(4) = R(3);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24180);
    R(4) = gm_u32(R(4) + 556);
    hle_fn_2_174FE0(ctx, base); return;
}

/* 0x80906C50: the course number of the point + 564, 42 (none) if it is -1 (by use) */
static void wp_lastCourse(GM_CTX) {
    R(4) = gm_u32(R(3) + 564);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24180);
        hle_fn_2_174FE0(ctx, base); return;
    }
    R(3) = 42;
}

/* 0x80906C70: probably (this, ...): the link to walk to from a point (the opposite of the arrival excluded) (by use) */
static void wp_chooseLink(GM_CTX) {
    I2_FN(0x80906C70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(R(3) + WP_NEXT_POINT));
    NV_R(31, gm_u32(WM_MAP_P));
    NV_R(27, 20);
    NV_R(28, gm_u32(R(3) + WP_POINT));
    R(5) = R(29);
    R(0) = gm_u32(R(31) + 13196);
    R(3) = R(31) + 0x60000u;
    R(4) = R(28);
    NV_R(26, 6);
    R(0) = ((int32_t)R(0) * 16136);
    R(3) = R(3) + R(0);
    R(3) = R(3) - 14348;
    BL(0x80906CBCu, hle_fn_800F3330);
    if (CMPS(R(3), 6) == 0) {
        R(3) = -1;
        R(11) = sp + 48;
        return;
    }
    R(3) = R(31);
    R(4) = R(29);
    BL(0x80906CD8u, hle_fn_2_174FE0);
    cr_cmp_u(ctx, 0, R(3), 0x29u);
    int skip_42 = 0;
    if (CR_BIT(ctx, 1)) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x80906CECu, hle_fn_2_175030);
        if (CMPS(R(3), 0) != 0) skip_42 = 1;
    }
    if (!skip_42) {
        R(3) = R(29);
        R(11) = sp + 48;
        return;
    }
    NV_R(25, 0);
    int skip_44 = 0;
    for (;;) {
        NV_R(30, 0);
        NV_R(24, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(29);
            R(5) = R(24);
            BL(0x80906D18u, hle_fn_2_172250);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = R(29);
                R(5) = R(24);
                NV_R(30, R(30) + 1);
                BL(0x80906D34u, hle_fn_2_174E80);
                if (CMPS(R(3), R(28)) != 0) {
                    NV_R(26, R(24));
                }
            }
            NV_R(24, R(24) + 1);
            if (CMPS(R(24), 6) >= 0) break;
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
        NV_R(28, R(29));
        if (!CR_BIT(ctx, 2)) {
            skip_44 = 1;
            break;
        }
        if (!skip_44) {
            R(3) = R(31);
            R(4) = R(29);
            R(5) = R(26);
            BL(0x80906D68u, hle_fn_2_174E80);
            NV_R(29, R(3));
            R(3) = R(31);
            R(4) = R(29);
            BL(0x80906D78u, hle_fn_2_174FE0);
            cr_cmp_u(ctx, 0, R(3), 0x29u);
            int skip_43 = 0;
            if (CR_BIT(ctx, 1)) {
                R(3) = R(31);
                R(4) = R(29);
                BL(0x80906D8Cu, hle_fn_2_175030);
                if (CMPS(R(3), 0) != 0) skip_43 = 1;
            }
            if (!skip_43) {
                NV_R(25, 1);
                skip_44 = 1;
                break;
            }
            if (!skip_44) {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
                NV_R(27, R(27) - 1);
                if (CR_BIT(ctx, 2)) {
                    if (CMPS(R(27), 0) > 0) { GM_LOOP(); continue; }
                }
                break;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
    R(3) = -1;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
    }
    R(11) = sp + 48;
}

/* 0x80906DE0: probably the current point's kind and flags: a course, a Toad house .. (by use) */
static void wp_checkPoint(GM_CTX) {
    I2_FN(0x80906DE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x10000u);
    R(0) = R(31) + 25880;
    NV_R(28, R(3));
    NV_R(30, gm_u32(WM_MAP_P));
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = gm_u32(R(30) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80906E28u, hle_fn_800F56B0);
    BL(0x80906E2Cu, hle_fn_800F9970);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 13196);
        R(0) = R(31) + 25880;
        R(4) = gm_u32(R(28) + WP_POINT);
        R(5) = 2;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80906E58u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(29);
            return;
        }
        R(4) = gm_u32(R(28) + WP_POINT);
        R(3) = R(28);
        BL(0x80906E6Cu, hle_fn_2_19A4B0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(29);
            return;
        }
        R(4) = gm_u32(R(28) + WP_POINT);
        R(3) = R(28);
        BL(0x80906E80u, hle_fn_2_199740);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(29);
            return;
        }
        R(4) = gm_u32(R(28) + WP_POINT);
        R(3) = R(28);
        BL(0x80906E94u, hle_fn_2_19A390);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, gm_u32(sp + 28));
            R(3) = R(29);
            return;
        }
        NV_R(29, 1);
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    if (CMPS(R(3), 1) == 0) {
        R(4) = gm_u32(R(28) + WP_POINT);
        R(3) = R(28);
        BL(0x80906EB8u, hle_fn_2_199740);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 0);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80906EF0: probably (this, point): the point name's letters (+ 0 / + 1) (by use) */
static void wp_pointLetter(GM_CTX) {
    I2_FN(0x80906EF0u);
    NV_R(31, 0x10000u);
    R(0) = R(31) + 25880;
    NV_R(30, 0x80430000u);
    NV_R(29, R(3));
    R(5) = gm_u32(WM_MAP_P);
    R(3) = gm_u32(R(5) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(5) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80906F30u, hle_fn_800F56B0);
    R(6) = gm_u32(R(30) - 24180);
    R(0) = R(31) + 25880;
    NV_R(31, R(3));
    R(4) = gm_u32(R(29) + WP_POINT);
    R(3) = gm_u32(R(6) + 13196);
    NV_R(30, 1);
    R(5) = 1024;
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80906F5Cu, hle_fn_800F57C0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        return;
    }
    R(5) = gm_u8(R(31) + 0);
    R(4) = 1;
    R(3) = 0;
    if (CMPS(R(5), 70) == 0) {
        R(0) = gm_u8(R(31) + 1);
        if (CMPS(R(0), 107) == 0) {
            R(3) = 1;
        }
    }
    if (CMPS(R(3), 0) == 0) {
        R(0) = (int8_t)R(5);
        R(3) = 0;
        if (CMPS(R(0), 75) == 0) {
            R(0) = gm_u8(R(31) + 1);
            if (CMPS(R(0), 97) == 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        NV_R(30, 0);
    }
    R(3) = R(30);
}

/* 0x80906FF0: wp_setAnm(this, kind, how): the animation kind (+ 592) and its rates from PL_TABLE (12 bytes a kind) */
static void wp_setAnm(GM_CTX) {
    R(0) = ((int32_t)R(4) * 12);
    R(6) = 0x80320000u;
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    R(7) = gm_u32(R(3) + WP_ANM_KIND);
    R(6) = R(6) - 11364;
    R(4) = R(6) + R(0);
    LFS(1, R(4) + 668);
    LFS(2, R(4) + 672);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 664);
        gm_set_u32(R(3) + 592, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
        gm_set_u32(R(3) + 592, R(5));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(6) + 692);
            LFS(2, R(6) + 696);
        }
    }
    R(4) = gm_u32(R(3) + 592);
    if (CMPS(R(7), R(4)) == 0) return;
    R(3) = gm_u32(R(3) + 464);
    R(5) = 0x80940000u;
    LFS(3, F_0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8090705C: (empty) */
static void wp_nop5(GM_CTX) {
    return;
}

/* 0x80907060: probably each sub player's animation rate (pb_setAnmRate) (by use) */
static void wp_setSubAnmRate(GM_CTX) {
    I2_FN(0x80907060u);
    R(4) = 0x80320000u;
    R(5) = 0x80940000u;
    R(0) = 0;
    R(0) = ((int32_t)R(0) * 12);
    R(4) = R(4) - 11364;
    NV_R(31, R(3));
    LFS(3, F_0);
    R(3) = gm_u32(R(3) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(4) = R(4) + R(0);
    R(12) = gm_u32(R(3) + 0);
    LFS(2, R(4) + 672);
    R(12) = gm_u32(R(12) + 92);
    LFS(1, R(4) + 668);
    R(4) = gm_u32(R(4) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x809070B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(R(31) + 388));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = R(31);
        BL(0x809070C0u, hle_fn_2_17E4C0);
        NV_R(31, gm_u32(R(31) + 388));
    }
}

/* 0x809070E0: (this, k): the current point's neighbour k (mp_neighbour) (by use) */
static void wp_neighbourOf(GM_CTX) {
    I2_FN(0x809070E0u);
    R(3) = 0x80430000u;
    NV_R(29, R(5));
    R(5) = R(6);
    NV_R(28, R(4));
    R(4) = R(29);
    NV_R(31, gm_u32(WM_MAP_P));
    R(3) = R(31);
    BL(0x8090711Cu, hle_fn_2_1721E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 76);
        if (CMPS(R(28), R(3)) != 0) {
            return;
        }
    }
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80907144u, hle_fn_2_1721E0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(3) + 76);
            if (CMPS(R(28), R(3)) != 0) {
                return;
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 6) >= 0) break;
        GM_LOOP();
    }
    R(3) = -1;
}

/* 0x80907190: (this, k): whether the link k is open and the walk may pass its point (by use) */
static void wp_canPass(GM_CTX) {
    I2_FN(0x80907190u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(6) = 0x80430000u;
    NV_R(26, R(3));
    NV_R(30, gm_u32(WM_MAP_P));
    NV_R(27, R(4));
    NV_R(28, R(5));
    R(3) = R(30);
    BL(0x809071C0u, hle_fn_2_172160);
    if (CMPS(R(3), 0) == 0) {
        R(3) = -1;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(30);
    R(4) = R(27);
    R(5) = R(28);
    BL(0x809071D8u, hle_fn_2_172250);
    if (CMPS(R(3), 0) == 0) {
        R(3) = -1;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(30);
    R(4) = R(27);
    R(5) = R(28);
    BL(0x809071F0u, hle_fn_2_1721E0);
    NV_R(29, gm_u32(R(3) + 76));
    R(3) = R(30);
    R(4) = R(29);
    BL(0x80907200u, hle_fn_2_175030);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(11) = sp + 32;
        return;
    }
    R(3) = R(26);
    R(4) = R(29);
    BL(0x80907214u, hle_fn_2_19A390);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(11) = sp + 32;
        return;
    }
    for (;;) {                                  /* (on to the next point while the test passes) */
        NV_R(28, 0);
        for (;;) {                              /* (the point's six links) */
            R(3) = R(30);
            R(4) = R(29);
            R(5) = R(28);
            BL(0x80907238u, hle_fn_2_1721E0);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, gm_u32(R(3) + 76));
                if (CMPS(R(27), R(31)) != 0) {  /* (not the way back) */
                    NV_R(27, R(29));
                    NV_R(29, R(31));
                    R(3) = R(30);
                    R(4) = R(31);
                    BL(0x80907260u, hle_fn_2_175030);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(26);
                        R(4) = R(31);
                        BL(0x80907274u, hle_fn_2_19A390);
                        if (CMPS(R(3), 0) == 0) break;   /* (go on from it) */
                    }
                    R(3) = R(31);
                    R(11) = sp + 32;
                    return;
                }
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 6) >= 0) break;     /* (no link: again from the start) */
            GM_LOOP();
        }
        GM_LOOP();
    }
}

/* 0x809072B0: the switch (WM_SWITCH) at the current point: on or off by its parameter (by use) */
static void wp_pressSwitch(GM_CTX) {
    I2_FN(0x809072B0u);
    R(3) = 632;
    BL(0x809072C4u, hle_fn_800F9BE0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        BL(0x809072E4u, fn_2_1BA6F0_80927EA0);
    } else {
        BL(0x809072ECu, fn_2_1BA710_80927EC0);
    }
    R(3) = 0x80430000u;
    R(4) = 42;
    R(3) = gm_u32(R(3) - 24148);
    R(5) = 0;
    R(6) = 0;
    R(7) = 128;
    BL(0x80907308u, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    R(3) = 1;
}

/* 0x80907320: whether the next point (+ 560) has the point flag 0x800, then its pipe (by use) */
static void wp_nextHasFlag800(GM_CTX) {
    I2_FN(0x80907320u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    NV_R(31, R(3));
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 2048;
    R(4) = gm_u32(R(3) + WP_NEXT_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907360u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(R(31) + WP_NEXT_POINT);
        R(3) = 632;
        BL(0x80907374u, hle_fn_800F9BE0);
        R(0) = gm_u8(R(3) + 532);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x809073A0: whether the current point (+ 556) has the point flag 0x4000 (by use) */
static void wp_curHasFlag4000(GM_CTX) {
    I2_FN(0x809073A0u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 16384;
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x809073D8u, hle_fn_800F57A0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80907400: wp_slopeY of the next point, the position and the direction (a tail call) (by use) */
static void wp_nextSlopeY(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + WP_NEXT_POINT);
    R(5) = gm_u32(R(4) + 572);
    R(4) = R(4) + 172;
    hle_fn_2_199C70(ctx, base); return;
}

/* 0x80907420: probably (point, pos, dir): the height on a point with the flag 0x400 (by use) */
static void wp_slopeY(GM_CTX) {
    I2_FN(0x80907420u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(6) = 0x10000u;
    R(0) = R(6) + 25880;
    NV_R(30, R(5));
    R(5) = 1024;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(4) = R(28);
    NV_R(31, gm_u32(WM_MAP_P));
    R(3) = gm_u32(R(31) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x8090747Cu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80320000u;
    R(4) = R(31);
    R(3) = R(3) - 11364;
    R(5) = R(28);
    LFS(31, R(3) + 188);
    R(3) = sp + 8;
    BL(0x809074A0u, hle_fn_80100200);
    R(0) = R(30) - 2;
    LFS(1, sp + 16);
    LFS(0, sp + 12);
    R(3) = 0x80940000u;
    LFS(2, sp + 8);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(sp + 20, 2);
    LFS(3, F_0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    int skip_45 = 0;
    int skip_46 = 0;
    if (CR_BIT(ctx, 1)) {
        R(0) = R(30) - 4;
        if (CMPU(R(0), 0x1u) <= 0) {
            skip_45 = 1;
        }
        if (!skip_45) {
            skip_46 = 1;
        }
    }
    if (!skip_46) {
        if (!skip_45) {
            LFS(0, R(29) + 8);
            FS(0, F(1) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(3) = frsp(F(0));
            skip_46 = 1;
        }
        if (!skip_46) {
            LFS(0, R(29) + 0);
            FS(0, F(2) - F(0));
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(3) = frsp(F(0));
        }
    }
    cr_fcmp(ctx, 0, F(3), F(31));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80907540: whether the current point has the point flag 0x400 (by use) */
static void wp_curHasFlag400(GM_CTX) {
    I2_FN(0x80907540u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    R(6) = gm_u32(WM_MAP_P);
    R(5) = 1024;
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = gm_u32(R(6) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907578u, hle_fn_800F57A0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809075A0: probably at create: the course of the current point (dInfo_c's course, the point's name) (by use) */
static void wp_initCourse(GM_CTX) {
    I2_FN(0x809075A0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(29, 0x80990000u);
    NV_R(28, 0);
    NV_R(30, gm_u32(WM_MAP_P));
    R(4) = 0x10000u;
    { uint32_t ea_ = R(29) - 29240; R(6) = ld32(base, ea_); R(29) = ea_; }
    R(0) = R(4) + 25880;
    R(5) = gm_u32(R(30) + 13192);
    if (CMPS(R(6), R(5)) == 0) {
        R(3) = gm_u32(R(30) + 13196);
        R(4) = gm_u32(R(31) + WP_POINT);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80907600u, hle_fn_800F56B0);
        R(4) = gm_u32(R(29) + 4);
        R(5) = 4;
        BL(0x8090760Cu, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) != 0) {
        return;
    }
    R(3) = 0x10000u;
    R(5) = gm_u32(R(30) + 13196);
    R(0) = R(3) + 25880;
    R(4) = gm_u32(R(31) + WP_POINT);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907640u, hle_fn_800F56B0);
    R(0) = gm_u8(R(3) + 0);
    R(0) = (int8_t)R(0);
    if (CMPS(R(0), 70) == 0) {
        R(3) = gm_u8(R(3) + 1);
        R(0) = R(3) - 97;
        R(0) = R(0) & 0xFFu;
        if (CMPU(R(0), 0x2u) <= 0) {
            R(3) = R(31);
            BL(0x809076A4u, hle_fn_2_199F20);
            return;
        }
        R(0) = (int8_t)R(3);
        if (CMPS(R(0), 107) == 0) {
            R(3) = R(31);
            BL(0x809076A4u, hle_fn_2_199F20);
            return;
        }
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + WP_POINT);
        R(3) = gm_u32(R(3) - 24708);
        gm_set_u32(R(3) + 72, R(0));
        R(3) = R(31);
        BL(0x809076A4u, hle_fn_2_199F20);
        return;
    }
    if (CMPS(R(0), 87) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + WP_POINT);
        R(3) = gm_u32(R(3) - 24708);
        gm_set_u32(R(3) + 72, R(0));
    }
    R(3) = R(31);
    BL(0x809076A4u, hle_fn_2_199F20);
}

/* 0x809076D0: probably the course entry by the point's kind (the switch at 0x80988EE4): Toad houses, castles, the airship .. (by use) */
static void wp_courseByEntry(GM_CTX) {
    I2_FN(0x809076D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(INFO_P));
    NV_R(30, gm_u32(WM_MAP_P));
    R(0) = gm_u32(R(29) + 72);
    if (CMPS(R(0), -1) != 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = 0x80430000u;
    NV_R(28, -1);
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x7u) > 0) {
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    R(3) = 0x80990000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) - 28956;
    R(3) = gm_u32(R(3) + R(0));
    ctx->ctr = R(3);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x8090772Cu: {
        R(5) = sp + 8;
        R(3) = 0;
        R(4) = 3;
        BL(0x8090773Cu, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80907748u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x80907750u: {
        R(3) = 1;
        R(4) = 4;
        BL(0x8090775Cu, hle_IsCourseOmoteClear__6dWmLibFii);
        NV_R(31, R(3));
        R(3) = 1;
        R(4) = 5;
        BL(0x8090776Cu, hle_IsCourseOmoteClear__6dWmLibFii);
        if (CMPS(R(3), 0) != 0) {
            R(5) = sp + 8;
            R(3) = 1;
            R(4) = 5;
            BL(0x80907784u, hle_fn_800F9370);
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x80907790u, hle_fn_801002C0);
            NV_R(28, R(3));
            gm_set_u32(R(29) + 72, R(28));
            R(11) = sp + 48;
            return;
        }
        if (CMPS(R(31), 0) == 0) {
            gm_set_u32(R(29) + 72, R(28));
            R(11) = sp + 48;
            return;
        }
        R(5) = sp + 8;
        R(3) = 1;
        R(4) = 4;
        BL(0x809077B0u, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x809077BCu, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x809077C4u: {
        R(5) = sp + 8;
        R(3) = 2;
        R(4) = 1;
        BL(0x809077D4u, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x809077E0u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x809077E8u: {
        R(5) = sp + 8;
        R(3) = 3;
        R(4) = 0;
        BL(0x809077F8u, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80907804u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x8090780Cu: {
        NV_R(27, -1);
        NV_R(26, 0);
        NV_R(31, 0x80430000u);
        for (;;) {
            R(3) = R(26);
            BL(0x80907820u, fn_2_193AA0_80901250);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 96);
                R(12) = gm_u32(R(12) + 112);
                ctx->ctr = R(12);
                { ctx->lr = 0x80907838u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = gm_u32(R(31) - 24160);
                R(0) = gm_u32(R(4) + 556);
                if (CMPS(R(3), R(0)) == 0) {
                    NV_R(27, R(26));
                    break;
                }
            }
            NV_R(26, R(26) + 1);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(27), 0) != 0) {
            if (CMPS(R(27), 1) == 0) {
                R(5) = sp + 8;
                R(3) = 4;
                R(4) = 20;
                BL(0x809078ACu, hle_fn_800F9370);
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x809078B8u, hle_fn_801002C0);
                NV_R(28, R(3));
                gm_set_u32(R(29) + 72, R(28));
                R(11) = sp + 48;
                return;
            }
            if (CMPS(R(27), 2) == 0) {
                R(5) = sp + 8;
                R(3) = 4;
                R(4) = 4;
                BL(0x809078D0u, hle_fn_800F9370);
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x809078DCu, hle_fn_801002C0);
                NV_R(28, R(3));
                gm_set_u32(R(29) + 72, R(28));
                R(11) = sp + 48;
                return;
            }
            gm_set_u32(R(29) + 72, R(28));
            R(11) = sp + 48;
            return;
        }
        R(5) = sp + 8;
        R(3) = 4;
        R(4) = 0;
        BL(0x80907888u, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80907894u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x809078E4u: {
        R(3) = 0x809A0000u;
        R(3) = gm_u32(R(3) + 1636);
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x2u) > 0) {
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(29) + 72, R(28));
                R(11) = sp + 48;
                return;
            }
            R(5) = sp + 8;
            R(3) = 5;
            R(4) = 2;
            BL(0x80907910u, hle_fn_800F9370);
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x8090791Cu, hle_fn_801002C0);
            NV_R(28, R(3));
            gm_set_u32(R(29) + 72, R(28));
            R(11) = sp + 48;
            return;
        }
        R(4) = 0x80990000u;
        R(3) = R(30);
        R(4) = R(4) - 28964;
        BL(0x80907934u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x8090793Cu: {
        R(5) = sp + 8;
        R(3) = 6;
        R(4) = 20;
        BL(0x8090794Cu, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x80907958u, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    case 0x80907960u: {
        R(5) = sp + 8;
        R(3) = 7;
        R(4) = 2;
        BL(0x80907970u, hle_fn_800F9370);
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x8090797Cu, hle_fn_801002C0);
        NV_R(28, R(3));
        gm_set_u32(R(29) + 72, R(28));
        R(11) = sp + 48;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x809079A0: wp_mdlPos(out, player): the position of the player's model manager (+ 668: + 12 ..) */
static void wp_mdlPos(GM_CTX) {
    R(4) = gm_u32(R(4) + 668);
    LFS(2, R(4) + 20);
    LFS(1, R(4) + 16);
    LFS(0, R(4) + 12);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
}

/* 0x809079C0: the same as wp_mdlPos (a second copy) */
static void wp_mdlPos2(GM_CTX) {
    R(4) = gm_u32(R(4) + 668);
    LFS(2, R(4) + 20);
    LFS(1, R(4) + 16);
    LFS(0, R(4) + 12);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
}

/* 0x809079E0: probably whether the current point is the map's start (by use) */
static void wp_atStart(GM_CTX) {
    I2_FN(0x809079E0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(WM_MAP_P));
    R(3) = R(31);
    BL(0x80907A0Cu, hle_fn_801002F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = 0x10000u;
        R(5) = gm_u32(R(31) + 13196);
        R(0) = R(3) + 25880;
        R(4) = gm_u32(R(29) + WP_POINT);
        R(0) = ((int32_t)R(5) * (int32_t)R(0));
        R(3) = R(31) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80907A40u, hle_fn_800F56B0);
        R(4) = R(3);
        R(3) = R(30);
        BL(0x80907A4Cu, hle_strcmp);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80907A70: whether the position moved (+ 172 .. against the last, + 184 ..) or the angle (by use) */
static void wp_moved(GM_CTX) {
    LFS(1, R(3) + AC_POS);
    R(0) = 0;
    LFS(0, R(3) + AC_LAST_POS);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 188);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(3) + 180);
            LFS(0, R(3) + 192);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 592);
        R(0) = R(4) - 5;
        if (CMPU(R(0), 0x1u) > 0) {
            LFS(1, R(3) + 172);
            LFS(0, R(3) + 184);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = 4;
                return;
            }
            if (CR_BIT(ctx, 1)) {
                R(3) = 5;
                return;
            }
            LFS(1, R(3) + 180);
            LFS(0, R(3) + 192);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = 2;
                return;
            }
            if (CR_BIT(ctx, 0)) {
                R(3) = 3;
                return;
            }
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 188);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = 0;
                return;
            }
            if (CR_BIT(ctx, 0)) {
                R(3) = 1;
                return;
            }
            R(3) = gm_u32(R(3) + 576);
            return;
        }
    }
    R(3) = gm_u32(R(3) + 576);
}

/* 0x80907B40: probably (this, point): the point's kind by its flags (by use) */
static void wp_pointKind(GM_CTX) {
    I2_FN(0x80907B40u);
    R(3) = 0x80430000u;
    R(5) = 4;
    NV_R(31, 0x10000u);
    R(0) = R(31) + 25880;
    NV_R(29, R(4));
    NV_R(30, gm_u32(WM_MAP_P));
    R(3) = gm_u32(R(30) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907B84u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 13196);
        R(0) = R(31) + 25880;
        R(4) = R(29);
        R(5) = 8;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80907BACu, hle_fn_800F57A0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(30) + 13196);
            R(0) = R(31) + 25880;
            R(4) = R(29);
            R(5) = 16;
            R(0) = ((int32_t)R(3) * (int32_t)R(0));
            R(3) = R(30) + R(0);
            R(3) = R(3) + 13204;
            BL(0x80907BD4u, hle_fn_800F57A0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + 13196);
                R(0) = R(31) + 25880;
                R(4) = R(29);
                R(5) = 32;
                R(0) = ((int32_t)R(3) * (int32_t)R(0));
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80907BFCu, hle_fn_800F57A0);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(30) + 13196);
                    R(0) = R(31) + 25880;
                    R(4) = R(29);
                    R(5) = 64;
                    R(0) = ((int32_t)R(3) * (int32_t)R(0));
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80907C24u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = 0;
                        return;
                    }
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80907C60: probably (this, point, k): mp_isLinkOpen of the current map (by use) */
static void wp_linkOpen(GM_CTX) {
    I2_FN(0x80907C60u);
    R(5) = 0x80430000u;
    R(3) = 0x10000u;
    R(0) = R(3) + 25880;
    NV_R(28, R(4));
    NV_R(31, gm_u32(WM_MAP_P));
    R(5) = 0x40000u;
    R(3) = gm_u32(R(31) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907CA8u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        NV_R(29, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(28);
            R(5) = R(29);
            BL(0x80907CC8u, hle_fn_2_172250);
            if (CMPS(R(3), 0) != 0) {
                NV_R(30, R(30) + 1);
            }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 6) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(30), 1) != 0) {
            if (CMPS(R(30), 2) <= 0) {
                R(3) = 0;
                return;
            }
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80907D20: probably whether the point is the world's last (the castle; world 9) (by use) */
static void wp_worldEnd(GM_CTX) {
    I2_FN(0x80907D20u);
    R(3) = 0x80430000u;
    NV_R(29, R(4));
    NV_R(30, gm_u32(WM_MAP_P));
    BL(0x80907D48u, hle_fn_800FC370);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, 0x10000u);
    R(3) = gm_u32(R(30) + 13196);
    R(0) = R(31) + 25880;
    R(4) = R(29);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(5) = 0x100000u;
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80907D7Cu, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 13196);
        R(0) = R(31) + 25880;
        R(4) = R(29);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80907DA0u, hle_fn_800F56B0);
        R(0) = gm_u8(R(3) + 3);
        R(3) = (int8_t)R(0);
        R(3) = R(3) - 49;
        BL(0x80907DB0u, hle_fn_800FC470);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        return;
    }
    R(3) = 0;
}

/* 0x80907DE0: probably whether the cut lets the player walk (by use) */
static void wp_cutAllows(GM_CTX) {
    I2_FN(0x80907DE0u);
    R(3) = 0x80430000u;
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) - 24148);
    BL(0x80907E00u, hle_GetCutName__11dCsSeqMng_cFv);
    if (CMPS(R(3), -1) == 0) {
        R(3) = 0;
    } else {
        R(4) = 0x80430000u;
        R(3) = 0x10000u;
        R(6) = gm_u32(WM_MAP_P);
        R(0) = R(3) + 25880;
        R(4) = R(31);
        R(5) = 0x200000u;
        R(3) = gm_u32(R(6) + 13196);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(6) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80907E3Cu, hle_fn_800F57A0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
}

/* 0x80907E60: probably (this, point): whether the walk stops at the point (by use) */
static void wp_stopsAt(GM_CTX) {
    I2_FN(0x80907E60u);
    R(5) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(WM_MAP_P);
    BL(0x80907E90u, hle_fn_2_175030);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80907EA4u, hle_fn_2_19A4B0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x80907EB8u, hle_fn_2_19A570);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x80907ECCu, hle_fn_2_19A630);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31);
                    return;
                }
            }
        }
    }
    NV_R(31, 1);
    R(3) = R(31);
}

/* 0x80907F00: probably the next point by the pad or the route (the table at 0x8093D858) (by use) */
static void wp_pickNext(GM_CTX) {
    I2_FN(0x80907F00u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    NV_R(31, sp + 8);
    NV_R(30, 0);
    NV_R(29, R(4));
    { uint32_t ea_ = R(5) - 10152; R(4) = ld32(base, ea_); R(5) = ea_; }
    NV_R(28, R(3));
    R(3) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 16, R(0));
    for (;;) {
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80907F58u, hle_fn_2_19A810);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0x3u) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = 0x20000000u;
    BL(0x80907F78u, hle_fn_2_19AB40);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = 0x40000000u;
    BL(0x80907F88u, hle_fn_2_19AB40);
    R(3) = R(28);
    BL(0x80907F90u, hle_fn_2_1994C0);
    gm_set_u32(R(28) + 564, R(3));
    R(3) = R(28);
    R(4) = R(29);
    BL(0x80907FA0u, hle_fn_2_19ACE0);
}

/* 0x80907FC0: probably the next point by the pad's direction (by use) */
static void wp_pickByPad(GM_CTX) {
    I2_FN(0x80907FC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    R(6) = 0x80430000u;
    NV_R(26, R(3));
    NV_R(28, R(5));
    NV_R(30, gm_u32(WM_MAP_P));
    NV_R(27, R(4));
    R(3) = gm_u32(R(3) + 668);
    R(4) = R(28);
    BL(0x80907FF4u, hle_fn_4_56A30);
    R(4) = 0x10000u;
    R(5) = gm_u32(R(30) + 13196);
    R(0) = R(4) + 25880;
    R(6) = gm_u32(R(26) + 668);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(4) = gm_u32(R(26) + WP_POINT);
    R(6) = gm_u32(R(6) + 112);
    NV_R(29, R(3));
    R(5) = R(28);
    R(7) = R(6) & R(3);
    R(3) = R(30) + R(0);
    R(6) = (uint32_t)-(int32_t)R(7);
    R(0) = R(6) | R(7);
    NV_R(23, 0);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    R(3) = R(3) + 13204;
    BL(0x80908038u, hle_fn_800F57A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_48 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) == 0) {
            skip_48 = 1;
        }
    }
    if (!skip_48) {
        R(4) = gm_u32(R(26) + WP_POINT);
        R(3) = R(26);
        R(5) = R(27);
        BL(0x80908058u, hle_fn_2_1999E0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        NV_R(21, gm_u32(R(26) + WP_POINT));
        NV_R(24, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30);
            R(5) = R(21);
            R(3) = sp + 116;
            BL(0x80908078u, hle_fn_80100200);
            LFS(0, sp + 124);
            R(4) = R(28);
            LFS(1, sp + 120);
            LFS(2, sp + 116);
            STFS(sp + 104, 2);
            STFS(sp + 108, 1);
            STFS(sp + 112, 0);
            R(3) = gm_u32(R(26) + 668);
            BL(0x8090809Cu, hle_fn_4_56AA0);
            R(4) = R(3);
            R(3) = gm_u32(R(26) + 668);
            R(5) = sp + 104;
            BL(0x809080ACu, hle_fn_4_56510);
            R(5) = gm_u32(R(26) + WP_POINT);
            R(4) = R(30);
            R(3) = sp + 92;
            BL(0x809080BCu, hle_fn_80100200);
            LFS(0, sp + 100);
            R(4) = R(28);
            LFS(1, sp + 96);
            LFS(2, sp + 92);
            STFS(sp + 80, 2);
            STFS(sp + 84, 1);
            STFS(sp + 88, 0);
            R(3) = gm_u32(R(26) + 668);
            BL(0x809080E0u, hle_fn_4_56AA0);
            R(4) = R(3);
            R(3) = gm_u32(R(26) + 668);
            R(5) = sp + 80;
            BL(0x809080F0u, hle_fn_4_564B0);
        } else {
            R(4) = R(30);
            R(5) = R(21);
            R(3) = sp + 68;
            BL(0x80908104u, hle_fn_80100200);
            LFS(0, sp + 76);
            R(4) = R(28);
            LFS(1, sp + 72);
            LFS(2, sp + 68);
            STFS(sp + 56, 2);
            STFS(sp + 60, 1);
            STFS(sp + 64, 0);
            R(3) = gm_u32(R(26) + 668);
            BL(0x80908128u, hle_fn_4_56AA0);
            R(4) = R(3);
            R(3) = gm_u32(R(26) + 668);
            R(5) = sp + 56;
            BL(0x80908138u, hle_fn_4_564B0);
        }
        R(4) = gm_u32(R(26) + WP_POINT);
        R(3) = R(26);
        R(6) = R(27);
        R(5) = R(4);
        BL(0x8090814Cu, hle_fn_2_199930);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(22, R(3));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x10000u;
            NV_R(25, R(3) + 25880);
            for (;;) {
                R(0) = gm_u32(R(30) + 13196);
                R(4) = R(22);
                R(0) = ((int32_t)R(0) * (int32_t)R(25));
                R(3) = R(30) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80908178u, hle_fn_800F56B0);
                BL(0x8090817Cu, hle_fn_800F9970);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                int skip_47 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_47 = 1;
                }
                if (!skip_47) {
                    R(3) = 0x10000u;
                    R(5) = gm_u32(R(30) + 13196);
                    R(0) = R(3) + 25880;
                    R(4) = R(22);
                    R(0) = ((int32_t)R(5) * (int32_t)R(0));
                    R(5) = R(28);
                    R(3) = R(30) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x809081A8u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(26) + 660, (uint8_t)R(0));
                        R(3) = gm_u32(R(26) + 668);
                        R(4) = R(29);
                        R(5) = 1;
                        BL(0x809081C8u, hle_fn_4_560F0);
                        NV_R(23, 1);
                        skip_48 = 1;
                        break;
                    }
                    if (!skip_48) {
                        NV_R(23, 0);
                        skip_48 = 1;
                        break;
                    }
                }
                if (!skip_48) {
                    if (CMPS(R(22), R(24)) != 0) {
                        NV_R(20, R(22));
                        R(3) = R(26);
                        R(4) = R(21);
                        R(5) = R(22);
                        R(6) = R(27);
                        BL(0x809081F8u, hle_fn_2_199930);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(22, R(3));
                        NV_R(21, R(20));
                        if ((!CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
                    }
                    break;
                }
            }
        }
    }
    if (CMPS(R(23), 0) == 0) {
        R(3) = gm_u32(R(26) + 668);
        R(4) = R(28);
        BL(0x8090821Cu, hle_fn_4_56AA0);
        R(0) = gm_u32(R(26) + 668);
        R(3) = R(0) + R(3);
        R(0) = gm_u8(R(3) + 636);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(26) + WP_POINT);
            R(4) = R(30);
            R(3) = sp + 44;
            BL(0x80908240u, hle_fn_80100200);
            LFS(0, sp + 52);
            R(4) = R(28);
            LFS(1, sp + 48);
            LFS(2, sp + 44);
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            R(3) = gm_u32(R(26) + 668);
            BL(0x80908264u, hle_fn_4_56AA0);
            R(4) = R(3);
            R(3) = gm_u32(R(26) + 668);
            R(5) = sp + 32;
            BL(0x80908274u, hle_fn_4_56510);
        }
        if (CMPS(R(31), 0) != 0) {
            R(5) = gm_u32(R(26) + WP_POINT);
            R(4) = R(30);
            R(3) = sp + 20;
            BL(0x8090828Cu, hle_fn_80100200);
            LFS(0, sp + 28);
            R(4) = R(28);
            LFS(1, sp + 24);
            LFS(2, sp + 20);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            R(3) = gm_u32(R(26) + 668);
            BL(0x809082B0u, hle_fn_4_56AA0);
            R(4) = R(3);
            R(3) = gm_u32(R(26) + 668);
            R(5) = sp + 8;
            BL(0x809082C0u, hle_fn_4_56510);
        }
        R(0) = 0;
        gm_set_u8(R(26) + 660, (uint8_t)R(0));
        R(3) = gm_u32(R(26) + 668);
        R(4) = R(29);
        R(5) = 0;
        BL(0x809082D8u, hle_fn_4_560F0);
    }
    R(11) = sp + 176;
}

/* 0x809082F0: probably the next point along the route (by use) */
static void wp_pickByRoute(GM_CTX) {
    I2_FN(0x809082F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(6) = 0x80430000u;
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(31, gm_u32(WM_MAP_P));
    NV_R(28, R(4));
    R(3) = gm_u32(R(3) + 668);
    R(4) = R(29);
    BL(0x80908324u, hle_fn_4_56A30);
    R(4) = 0x10000u;
    R(5) = gm_u32(R(31) + 13196);
    R(0) = R(4) + 25880;
    R(6) = gm_u32(R(27) + 668);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(4) = gm_u32(R(27) + WP_POINT);
    R(6) = gm_u32(R(6) + 112);
    NV_R(30, R(3));
    R(5) = R(29);
    R(7) = R(6) & R(3);
    R(3) = R(31) + R(0);
    R(6) = (uint32_t)-(int32_t)R(7);
    R(0) = R(6) | R(7);
    NV_R(24, 0);
    NV_R(25, rotl32(R(0), 1) & 0x1u);
    R(3) = R(3) + 13204;
    BL(0x80908368u, hle_fn_800F57A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_50 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(25), 0) == 0) {
            skip_50 = 1;
        }
    }
    if (!skip_50) {
        R(4) = gm_u32(R(27) + WP_POINT);
        R(3) = R(27);
        R(5) = R(28);
        BL(0x80908388u, hle_fn_2_1999E0);
        NV_R(22, gm_u32(R(27) + WP_POINT));
        NV_R(25, R(3));
        R(3) = R(27);
        R(6) = R(28);
        R(4) = R(22);
        R(5) = R(22);
        BL(0x809083A4u, hle_fn_2_199930);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(23, R(3));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0x10000u;
            NV_R(26, R(3) + 25880);
            for (;;) {
                R(0) = gm_u32(R(31) + 13196);
                R(4) = R(23);
                R(0) = ((int32_t)R(0) * (int32_t)R(26));
                R(3) = R(31) + R(0);
                R(3) = R(3) + 13204;
                BL(0x809083D0u, hle_fn_800F56B0);
                BL(0x809083D4u, hle_fn_800F9970);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                int skip_49 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_49 = 1;
                }
                if (!skip_49) {
                    R(3) = 0x10000u;
                    R(5) = gm_u32(R(31) + 13196);
                    R(0) = R(3) + 25880;
                    R(4) = R(23);
                    R(0) = ((int32_t)R(5) * (int32_t)R(0));
                    R(5) = R(29);
                    R(3) = R(31) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80908400u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(27) + 668);
                        R(4) = R(30);
                        R(5) = 1;
                        BL(0x80908418u, hle_fn_4_560F0);
                        NV_R(24, 1);
                        skip_50 = 1;
                        break;
                    }
                    if (!skip_50) {
                        NV_R(24, 0);
                        skip_50 = 1;
                        break;
                    }
                }
                if (!skip_50) {
                    if (CMPS(R(23), R(25)) != 0) {
                        NV_R(21, R(23));
                        R(3) = R(27);
                        R(4) = R(22);
                        R(5) = R(23);
                        R(6) = R(28);
                        BL(0x80908448u, hle_fn_2_199930);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(23, R(3));
                        NV_R(22, R(21));
                        if ((!CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
                    }
                    break;
                }
            }
        }
    }
    if (CMPS(R(24), 0) == 0) {
        R(3) = gm_u32(R(27) + 668);
        R(4) = R(30);
        R(5) = 0;
        BL(0x80908470u, hle_fn_4_560F0);
    }
    R(11) = sp + 64;
}

/* 0x80908490: probably the next point back the way it came (by use) */
static void wp_pickBack(GM_CTX) {
    I2_FN(0x80908490u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(30, 0x10000u);
    NV_R(28, gm_u32(WM_MAP_P));
    NV_R(31, R(3));
    NV_R(23, R(4));
    R(0) = R(30) + 25880;
    R(3) = gm_u32(R(28) + 13196);
    NV_R(27, 0);
    R(4) = gm_u32(R(31) + WP_POINT);
    R(5) = 256;
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(28) + R(0);
    R(3) = R(3) + 13204;
    BL(0x809084DCu, hle_fn_800F57A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_52 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + WP_POINT);
        R(3) = R(31);
        R(5) = R(23);
        BL(0x809084F4u, hle_fn_2_1999E0);
        R(4) = gm_u32(R(31) + WP_POINT);
        NV_R(29, R(3));
        R(3) = R(31);
        R(6) = R(23);
        R(5) = R(4);
        BL(0x8090850Cu, hle_fn_2_199930);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(25, gm_u32(R(31) + WP_POINT));
        NV_R(26, R(3));
        if (!CR_BIT(ctx, 0)) {
            NV_R(30, R(30) + 25880);
            for (;;) {
                R(0) = gm_u32(R(28) + 13196);
                R(4) = R(26);
                R(0) = ((int32_t)R(0) * (int32_t)R(30));
                R(3) = R(28) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80908538u, hle_fn_800F56B0);
                BL(0x8090853Cu, hle_fn_800F9970);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                int skip_51 = 0;
                if (CR_BIT(ctx, 2)) {
                    skip_51 = 1;
                }
                if (!skip_51) {
                    R(3) = 0x10000u;
                    R(5) = gm_u32(R(28) + 13196);
                    R(0) = R(3) + 25880;
                    R(4) = R(26);
                    R(0) = ((int32_t)R(5) * (int32_t)R(0));
                    R(5) = 256;
                    R(3) = R(28) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80908568u, hle_fn_800F57A0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(27, 1);
                        skip_52 = 1;
                        break;
                    }
                    if (!skip_52) {
                        NV_R(27, 0);
                        skip_52 = 1;
                        break;
                    }
                }
                if (!skip_52) {
                    if (CMPS(R(26), R(29)) != 0) {
                        NV_R(24, R(26));
                        R(3) = R(31);
                        R(4) = R(25);
                        R(5) = R(26);
                        R(6) = R(23);
                        BL(0x809085A0u, hle_fn_2_199930);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(26, R(3));
                        NV_R(25, R(24));
                        if ((!CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
                    }
                    break;
                }
            }
        }
    }
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0x80940000u;
        LFS(0, F_1);
        STFS(R(31) + WP_CUT_SCALE, 0);
    } else {
        R(3) = 0x80320000u;
        R(3) = R(3) - 11364;
        LFS(0, R(3) + 540);
        STFS(R(31) + WP_CUT_SCALE, 0);
    }
    R(11) = sp + 48;
}

/* 0x809085F0: a kind from the flags + 600 (1 -> 3, 2 -> 2, 4 -> 4, ...; none -> 6) */
static void wp_flagKind(GM_CTX) {
    R(4) = gm_u8(R(3) + WP_PAD);
    R(3) = 6;
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 3;
        return;
    }
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 2;
        return;
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 4;
        return;
    }
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    R(3) = 5;
}

/* 0x80908640: probably (this, ...): the target point's position, the walk direction (dWmLib::getPointDir) (by use) */
static void wp_walkTarget(GM_CTX) {
    I2_FN(0x80908640u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = 0x80430000u;
    R(4) = gm_u32(WM_MAP_P);
    R(3) = sp + 8;
    R(5) = gm_u32(R(29) + WP_POINT);
    BL(0x80908678u, hle_fn_80100200);
    LFS(0, sp + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
    LFS(1, sp + 12);
    LFS(2, sp + 8);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(29) + WP_DIR);
        R(3) = R(29);
        R(5) = R(30);
        R(4) = sp + 20;
        BL(0x809086ACu, hle_fn_2_19AF40);
    } else {
        R(4) = R(30);
        R(3) = sp + 20;
        BL(0x809086BCu, hle_getPointDir__6dWmLibFRC7mVec3_cRC7mVec3_c);
        R(6) = R(3);
        R(3) = R(29);
        R(5) = R(30);
        R(4) = sp + 20;
        BL(0x809086D0u, hle_fn_2_19AF40);
    }
}

/* 0x809086F0: probably the ground's height at the actor, kept (by use) */
static void wp_groundY(GM_CTX) {
    I2_FN(0x809086F0u);
    NV_R(31, R(6));
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + WP_ANM_KIND);
    R(0) = R(7) - 5;
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(1, R(5) + 4);
    } else {
        BL(0x80908728u, hle_fn_800F6B50);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80908734u, hle_fn_800F6C40);
}

/* 0x80908750: a test of the flags + 600 (by use) */
static void wp_flagTest(GM_CTX) {
    R(6) = gm_u8(R(3) + WP_PAD);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(0) = R(6) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(6) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = 0;
        }
    }
    if (CMPS(R(5), 0) == 0) {
        R(0) = R(6) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) != 0) return;
    R(0) = R(6) & 0x8u;
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(3) = 0;
}

/* 0x809087A0: whether one of the six cuts (0x8093D730) is playing (dWmDemoActor_c::isCutsceneCommandPlaying) (by use) */
static void wp_isCutPlaying(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = 6;
    R(4) = R(4) - 10448;
    hle_fn_800F6D60(ctx, base); return;
}

/* 0x809087B0: whether the players and the map's enemies are done walking (daWmPlayer_c / dWmEnemy_c) (by use) */
static void wp_allWalkDone(GM_CTX) {
    I2_FN(0x809087B0u);
    gptr sp = gm_frame_sp;
    BL(0x809087C4u, hle_fn_2_19B040);
    NV_R(31, R(3));
    BL(0x809087CCu, hle_fn_800F9080);
    R(3) = R(31) & R(3);
    NV_R(31, gm_u32(sp + 12));
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809087F0: whether the players are done walking (+ 696 cleared once daWmPlayer_c::checkWalkPlayers is false) (by use) */
static void wp_playersDone(GM_CTX) {
    I2_FN(0x809087F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WP_WAIT_WALK);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80908814u, hle_checkWalkPlayers__12daWmPlayer_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u8(R(31) + WP_WAIT_WALK, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(31) + WP_WAIT_WALK);
    NV_R(31, gm_u32(sp + 12));
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80908850: whether the model's animation (+ 464, + 40) is done (m3d::fanm_c::isAnimationDone) (by use) */
static void wp_anmDone(GM_CTX) {
    R(3) = gm_u32(R(3) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(3) = R(3) + 40;
    hle_isAnimationDone__Q23m3d6fanm_cFv(ctx, base); return;
}

/* 0x80908860: whether the proc (+ 636) is 5 or dInfo_c + 880 is 1 (by use) */
static void wp_isEntryMode1(GM_CTX) {
    I2_FN(0x80908860u);
    R(0) = gm_u32(R(3) + WP_MODE);
    R(3) = 0x80430000u;
    R(4) = gm_u32(INFO_P);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    int skip_53 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 880);
        if (CMPS(R(0), 1) != 0) skip_53 = 1;
    }
    if (!skip_53) {
        R(3) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        BL(0x809088ACu, hle_fn_800FB2D0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            return;
        }
    }
    NV_R(31, 1);
    R(3) = R(31);
}

/* 0x809088D0: whether dInfo_c + 880 is 3 */
static void wp_isInfoMode3(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(3) = gm_u32(R(3) + 880);
    R(0) = R(3) - 3;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x809088F0: probably (this, point): the map enemy at a point (dInfo_c's map enemy info), -1 (by use) */
static void wp_enemyAt(GM_CTX) {
    I2_FN(0x809088F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    BL(0x8090890Cu, hle_fn_800FC7F0);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        R(3) = 0x80940000u;
        NV_R(29, gm_u32(INFO_P));
        NV_R(28, 0);
        NV_R(30, gm_u32(D_8093C254));
        NV_R(31, 0x80430000u);
        for (;;) {
            if (CMPS(R(28), R(30)) >= 0) break;
            GM_LOOP();
            R(4) = gm_u8(R(31) - 23987);
            R(3) = R(29);
            R(5) = R(28);
            R(6) = sp + 8;
            BL(0x80908944u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
            R(3) = gm_u32(sp + 12);
            R(0) = gm_u32(R(27) + WP_POINT);
            if (CMPS(R(3), R(0)) == 0) {
                gm_set_u32(R(29) + 156, R(28));
                R(3) = 1;
                R(11) = sp + 48;
                return;
            }
            NV_R(28, R(28) + 1);
        }
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x80908990: probably the start point by the entry (the route's direction) (by use) */
static void wp_startPoint(GM_CTX) {
    I2_FN(0x80908990u);
    R(5) = 0x80430000u;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(4) = gm_u32(WM_MAP_P);
    BL(0x809089C0u, hle_fn_2_175740);
    R(3) = R(29);
    BL(0x809089C8u, hle_fn_2_19B0B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        BL(0x809089D8u, hle_fn_2_19B5E0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            BL(0x809089E8u, hle_fn_2_19B120);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
    }
    BL(0x809089F4u, hle_fn_800FC040);
    R(0) = ((int32_t)R(3) * 12);
    NV_R(31, 0x80320000u);
    NV_R(30, R(3));
    LFS(3, R(28) + 0);
    NV_R(31, R(31) - 11364);
    LFS(2, R(28) + 4);
    R(4) = R(31) + R(0);
    LFS(1, R(28) + 8);
    LFS(0, R(4) + 544);
    R(3) = R(29);
    FS(0, F(3) + F(0));
    STFS(R(28) + 0, 0);
    LFS(0, R(4) + 548);
    FS(0, F(2) + F(0));
    STFS(R(28) + 4, 0);
    LFS(0, R(4) + 552);
    FS(0, F(1) + F(0));
    STFS(R(28) + 8, 0);
    BL(0x80908A40u, hle_fn_2_19B120);
    if (CMPS(R(3), 0) != 0) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        LFS(1, R(28) + 4);
        R(3) = R(31) + R(0);
        LFS(0, R(3) + 568);
        FS(0, F(1) + F(0));
        STFS(R(28) + 4, 0);
    }
}

/* 0x80908A80: the player placed at the map's start: its angle, the route's action, the animation (by use) */
static void wp_placeAtStart(GM_CTX) {
    I2_FN(0x80908A80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = gm_u32(R(4) - 24180);
    BL(0x80908AB0u, hle_fn_2_175740);
    LFS(1, sp + 20);
    R(3) = R(31);
    STFS(R(31) + 508, 1);
    R(4) = sp + 8;
    LFS(0, R(31) + AC_POS);
    LFS(3, sp + 24);
    STFS(R(31) + 512, 3);
    FS(4, F(1) - F(0));
    LFS(0, R(31) + AC_POS + 4);
    LFS(2, sp + 28);
    LFS(1, R(31) + AC_POS + 8);
    FS(3, F(3) - F(0));
    STFS(R(31) + 516, 2);
    FS(0, F(2) - F(1));
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 0);
    BL(0x80908AF8u, hle_fn_800F6410);
    R(6) = 0x80320000u;
    R(3) = R(31);
    R(6) = R(6) - 11364;
    R(4) = 2;
    LFS(0, R(6) + 4);
    R(5) = -1;
    STFS(R(31) + AC_SPEED_F, 0);
    LFS(0, R(6) + 12);
    STFS(R(31) + AC_ACCEL_Y, 0);
    LFS(0, R(6) + 16);
    STFS(R(31) + AC_MAX_FALL, 0);
    BL(0x80908B28u, hle_fn_2_199840);
    BL(0x80908B2Cu, hle_fn_800FC040);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 5;
        R(0) = 16383;
        gm_set_u32(R(31) + WP_DIR, R(3));
        st16(base, (R(31) + AC_ANG_Y), R(0));
    } else {
        if (CMPS(R(3), 0) == 0) {
            R(3) = 3;
            R(0) = 32767;
            gm_set_u32(R(31) + WP_DIR, R(3));
            st16(base, (R(31) + AC_ANG_Y), R(0));
        }
    }
    R(3) = gm_u32(R(31) + PL_NEXT);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X));
            st16(base, (R(3) + 484), R(0));
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_Y));
            st16(base, (R(3) + 486), R(0));
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANG_X + 4));
            st16(base, (R(3) + 488), R(0));
        }
        R(3) = gm_u32(R(3) + 388);
    }
    R(0) = gm_u32(R(31) + WP_DIR);
    R(3) = 0x80430000u;
    gm_set_u32(R(31) + 576, R(0));
    R(4) = gm_u32(R(31) + WP_POINT);
    R(3) = gm_u32(R(3) - 24180);
    BL(0x80908BB0u, hle_fn_2_174F60);
    R(0) = gm_u32(R(31) + 428);
    gm_set_u32(R(31) + 736, R(3));
    if (CMPS(R(0), 0) < 0) {
        R(3) = gm_u32(R(31) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        NV_R(30, gm_u8(R(3) + 337));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80908BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        NV_R(29, R(3));
        NV_R(28, gm_u32(EF_MGR_P));
        R(3) = R(30);
        BL(0x80908BECu, hle_fn_80100A50);
        NV_R(30, R(3));
        R(3) = gm_u32(R(31) + 736);
        BL(0x80908BF8u, hle_fn_80100970);
        R(4) = R(3);
        R(3) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        R(8) = R(31) + 740;
        R(7) = 0;
        BL(0x80908C14u, hle_fn_80103410);
        gm_set_u32(R(31) + 428, R(3));
    }
}

/* 0x80908C40: probably the player placed at "W1X0" (by use) */
static void wp_placeAtW1X0(GM_CTX) {
    I2_FN(0x80908C40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80990000u;
    R(4) = R(4) - 28924;
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    R(3) = gm_u32(WM_MAP_P);
    BL(0x80908C6Cu, hle_fn_801002C0);
    gm_set_u32(R(30) + WP_POINT, R(3));
    R(5) = R(3);
    R(3) = sp + 8;
    R(4) = gm_u32(R(31) - 24180);
    BL(0x80908C80u, hle_fn_80100200);
    LFS(0, sp + 8);
    STFS(R(30) + AC_POS, 0);
    NV_R(31, gm_u32(R(30) + PL_NEXT));
    LFS(0, sp + 12);
    STFS(R(30) + AC_POS + 4, 0);
    LFS(0, sp + 16);
    STFS(R(30) + AC_POS + 8, 0);
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(30) + WP_POINT);
        R(3) = R(31);
        BL(0x80908CACu, hle_fn_2_181B90);
        NV_R(31, gm_u32(R(31) + 388));
    }
    R(0) = gm_u32(R(30) + WP_POINT);
    R(4) = 1;
    gm_set_u32(R(30) + WP_WALK_KIND, R(4));
    R(3) = R(30);
    gm_set_u32(R(30) + 652, R(4));
    gm_set_u32(R(30) + 568, R(0));
    BL(0x80908CD4u, hle_fn_2_197070);
}

/* 0x80908CF0: the current point's flag 0x400 (fn_800F57C0) (by use) */
static void wp_curHasFlag400b(GM_CTX) {
    I2_FN(0x80908CF0u);
    R(4) = 0x80430000u;
    R(5) = 1024;
    NV_R(31, 0x10000u);
    R(0) = R(31) + 25880;
    NV_R(29, R(3));
    NV_R(30, gm_u32(WM_MAP_P));
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = gm_u32(R(30) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80908D38u, hle_fn_800F57C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + 13196);
        R(0) = R(31) + 25880;
        R(4) = gm_u32(R(29) + WP_POINT);
        R(5) = 2048;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80908D60u, hle_fn_800F57C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80908D90: whether dInfo_c + 880 is 2 */
static void wp_isInfoMode2(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(3) = gm_u32(R(3) + 880);
    R(0) = R(3) - 2;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80908DB0: in world 3, map 1: whether the current point is "F001" (by use) */
static void wp_isF001(GM_CTX) {
    I2_FN(0x80908DB0u);
    R(4) = 0x80430000u;
    R(5) = 0;
    NV_R(31, 0);
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x2u) == 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u8(WM_SCENE_NO);
        if (CMPU(R(0), 0x1u) == 0) {
            R(5) = 1;
        }
    }
    if (CMPS(R(5), 0) != 0) {
        R(5) = 0x80430000u;
        R(4) = 0x10000u;
        R(5) = gm_u32(R(5) - 24180);
        R(0) = R(4) + 25880;
        R(4) = gm_u32(R(3) + 556);
        R(3) = gm_u32(R(5) + 13196);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(5) + R(0);
        R(3) = R(3) + 13204;
        BL(0x80908E1Cu, hle_fn_800F56B0);
        R(4) = 0x80990000u;
        R(5) = 4;
        R(4) = R(4) - 28916;
        BL(0x80908E2Cu, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x80908E50: probably (this, ...): the distance along the route between the points (by use) */
static void wp_routeDist(GM_CTX) {
    I2_FN(0x80908E50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, 0x809A0000u);
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + WP_POINT);
    R(0) = gm_u32(D_809A0DD8);
    NV_R(30, gm_u32(WM_MAP_P));
    if (CMPS(R(0), R(5)) != 0) {
        R(0) = gm_u32(R(3) + 560);
        if (CMPS(R(0), R(5)) != 0) {
            R(4) = R(30);
            R(3) = sp + 44;
            BL(0x80908EBCu, hle_fn_80100200);
            R(5) = gm_u32(R(31) + 3544);
            R(4) = R(30);
            NV_R(31, sp + 44);
            R(3) = sp + 56;
            BL(0x80908ED0u, hle_fn_80100200);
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
            R(5) = gm_u32(R(29) + WP_POINT);
            BL(0x80908F20u, hle_fn_80100200);
            R(5) = gm_u32(R(29) + WP_NEXT_POINT);
            R(4) = R(30);
            NV_R(31, sp + 8);
            R(3) = sp + 20;
            BL(0x80908F34u, hle_fn_80100200);
            R(6) = sp + 20;
            R(4) = 0x80940000u;
            { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
            R(5) = sp + 32;
            { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 1, ea_, 0, 0); }
            R(3) = 0x80370000u;
            LFS(2, R(4) - 10256);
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
                    BL(0x8090901Cu, PSVECMag_801C14C0);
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
                    BL(0x80909054u, PSVECMag_801C14C0);
                    FS(0, F(30) / F(31));
                    FS(1, F(0) / F(1));
                    return;
                }
            }
            R(3) = 0x80940000u;
            LFS(1, F_0);
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(1, F_0);
}

/* 0x80909090: probably whether a map enemy is near (the distance) (by use) */
static void wp_enemyNear(GM_CTX) {
    I2_FN(0x80909090u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + WP_NEXT_POINT);
    BL(0x809090B8u, hle_fn_2_19B9A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80940000u;
        LFS(1, R(30) + AC_POS + 8);
        LFS(2, R(30) + AC_POS);
        R(4) = sp + 8;
        LFS(0, F_0);
        STFS(sp + 20, 2);
        STFS(sp + 28, 1);
        STFS(sp + 24, 0);
        LFS(1, R(3) + 180);
        LFS(2, R(3) + 172);
        R(3) = sp + 20;
        STFS(sp + 8, 2);
        STFS(sp + 16, 1);
        STFS(sp + 12, 0);
        BL(0x80909100u, fn_801C1650);
        BL(0x80909104u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        R(12) = gm_u32(R(31) + 96);
        FU(31) = FU(1);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 120);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090911Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_fcmp(ctx, 0, F(31), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            return;
        }
    }
    R(3) = 0;
}

/* 0x80909150: (this, point): the map enemy at a point that is not reviving (by use) */
static void wp_findEnemy(GM_CTX) {
    I2_FN(0x80909150u);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 10424);
    NV_R(29, 0);
    NV_R(28, R(4));
    for (;;) {
        R(3) = ld16(base, (R(31) + 0));
        R(4) = R(28);
        BL(0x80909188u, hle_fn_800F9C50);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 2);
            if (CMPU(R(29), 0x5u) < 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 4);
            R(3) = 0x80430000u;
            R(3) = gm_u8(R(3) - 23987);
            R(4) = R(0) & 0xFu;
            BL(0x809091C0u, hle_getEnemyRevivalCount__6dWmLibFii);
            if (CMPS(R(3), 0) != 0) {
                NV_R(30, 0);
            }
        }
        R(3) = R(30);
        return;
    }
}

/* 0x809091F0: (out, this, point): the point's position, with its flag's height (by use) */
static void wp_pointPos(GM_CTX) {
    I2_FN(0x809091F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(WM_MAP_P));
    R(4) = R(31);
    BL(0x80909224u, hle_fn_80100200);
    LFS(0, sp + 16);
    R(3) = 0x10000u;
    LFS(1, sp + 12);
    R(0) = R(3) + 25880;
    LFS(2, sp + 8);
    R(4) = R(30);
    STFS(R(29) + 0, 2);
    R(5) = 2048;
    STFS(R(29) + 4, 1);
    STFS(R(29) + 8, 0);
    R(3) = gm_u32(R(31) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80909260u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        LFS(1, R(29) + 4);
        LFS(0, F_15);
        FS(0, F(1) + F(0));
        STFS(R(29) + 4, 0);
    }
}

/* 0x809092A0: probably (this, dir): the turn toward a direction, the animation, the sound (by use) */
static void wp_turnToward(GM_CTX) {
    I2_FN(0x809092A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_54 = 0;
    int skip_55 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) == 0) {
            skip_54 = 1;
        }
        if (!skip_54) {
            skip_55 = 1;
        }
    }
    if (!skip_55) {
        if (!skip_54) {
            NV_R(30, 27);
            skip_55 = 1;
        }
        if (!skip_55) {
            NV_R(30, 28);
        }
    }
    R(3) = 0x80430000u;
    R(4) = 0x80370000u;
    NV_R(31, gm_u32(WM_PLAYER_P));
    R(4) = R(4) + 32236;
    NV_R(29, gm_u32(R(31) + 388));
    R(3) = R(31);
    BL(0x809092F4u, hle_fn_800F6410);
    R(3) = R(31);
    R(4) = R(30);
    R(5) = -1;
    BL(0x80909304u, hle_fn_2_199840);
    R(6) = gm_u32(R(31) + 464);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 12;
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x80909320u, hle_fn_80104FD0);
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(29) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x8090933Cu, hle_fn_2_181BF0);
        }
        NV_R(29, gm_u32(R(29) + 388));
    }
}

/* 0x80909370: the player and its sub players in the wait animation (by use) */
static void wp_allWait(GM_CTX) {
    I2_FN(0x80909370u);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(5) = -1;
    R(3) = gm_u32(R(3) - 24160);
    NV_R(31, gm_u32(R(3) + 388));
    BL(0x80909398u, hle_fn_2_199840);
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x809093B0u, hle_fn_2_17E450);
        }
        NV_R(31, gm_u32(R(31) + 388));
    }
}

/* 0x809093D0: wp_anmDone of daWmPlayer_c::ms_instance (by use) */
static void wp_leadAnmDone(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24160);
    hle_fn_2_19B0A0(ctx, base); return;
}

/* 0x809093E0: dInfo_c + 904 kept per player type in a static table (by use) */
static void wp_keepPlayerMode(GM_CTX) {
    R(4) = 0x80430000u;
    R(6) = 0x80350000u;
    R(5) = gm_u32(INFO_P);
    R(6) = R(6) + 20064;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(5) + 904);
    R(3) = R(3) + 3552;
    R(4) = 0;
    if (CMPS(R(8), 3) == 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(8));
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(4));
    }
    R(7) = R(5) + 8;
    R(0) = gm_u32(R(6) + 8);
    R(8) = gm_u32(R(7) + 900);
    R(5) = R(6) + 8;
    if (CMPS(R(8), 3) == 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(8));
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(4));
    }
    R(8) = gm_u32(R(7) + 904);
    R(0) = gm_u32(R(5) + 4);
    if (CMPS(R(8), 3) == 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(8));
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + R(0), R(4));
}

/* 0x80909480: probably the star mode by the character's star bit (by use) */
static void wp_updateStar(GM_CTX) {
    I2_FN(0x80909480u);
    R(4) = 0x80350000u;
    R(5) = 0x80350000u;
    R(4) = R(4) + 20096;
    R(0) = gm_u32(PY_PLAYER_TYPE);
    NV_R(30, gm_u32(R(3) + PL_NEXT));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    NV_R(31, R(0) & 0x1u);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(30) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x809094CCu, hle_fn_2_181B30);
            R(3) = R(31) | R(3);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            NV_R(31, rotl32(R(0), 1) & 0x1u);
        }
        NV_R(30, gm_u32(R(30) + 388));
    }
    R(3) = R(31);
}

/* 0x80909510: probably + 602 / + 603 cleared, the camera (+ 668) reset (fn_4_560F0) and its target (by use) */
static void wp_resetCamera(GM_CTX) {
    I2_FN(0x80909510u);
    R(5) = 0;
    R(0) = 0;
    NV_R(31, R(4));
    R(4) = 4;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 602, (uint8_t)R(0));
    gm_set_u8(R(3) + 603, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 668);
    BL(0x80909548u, hle_fn_4_560F0);
    R(3) = gm_u32(R(30) + 668);
    R(4) = 8;
    R(5) = 0;
    BL(0x80909558u, hle_fn_4_560F0);
    R(4) = gm_u32(R(30) + WP_POINT);
    R(3) = R(30);
    gm_set_u32(R(30) + 604, R(4));
    R(5) = R(31);
    gm_set_u32(R(30) + 608, R(31));
    BL(0x80909570u, hle_fn_2_19BDE0);
}

/* 0x80909590: probably the camera's target by the point and the save (by use) */
static void wp_cameraTarget(GM_CTX) {
    I2_FN(0x80909590u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(28, R(3));
    NV_R(31, gm_u32(WM_MAP_P));
    NV_R(27, R(4));
    R(3) = gm_u32(SAVE_MNG_P);
    NV_R(26, R(5));
    R(4) = -1;
    BL(0x809095C8u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, R(3));
    R(3) = R(28);
    R(4) = R(27);
    R(5) = R(26);
    BL(0x809095DCu, hle_fn_2_1999E0);
    NV_R(29, R(3));
    R(4) = R(31);
    R(5) = R(29);
    R(3) = sp + 32;
    BL(0x809095F0u, hle_fn_80100200);
    R(3) = 0x10000u;
    R(5) = gm_u32(R(31) + 13196);
    R(0) = R(3) + 25880;
    R(4) = R(29);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(5) = 4096;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80909614u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 40);
        R(3) = sp + 20;
        LFS(1, sp + 36);
        LFS(2, sp + 32);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        BL(0x8090963Cu, hle_fn_800FA070);
        R(0) = cntlzw(R(3));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(28) + 602, (uint8_t)R(0));
            R(3) = gm_u32(R(28) + 668);
            R(4) = 4;
            R(5) = 1;
            BL(0x80909660u, hle_fn_4_560F0);
        }
    }
    R(3) = 0x10000u;
    R(5) = gm_u32(R(31) + 13196);
    R(0) = R(3) + 25880;
    R(4) = R(29);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(5) = 8192;
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80909684u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, sp + 40);
        R(3) = sp + 8;
        LFS(1, sp + 36);
        LFS(2, sp + 32);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x809096ACu, hle_fn_800FA0E0);
        R(0) = cntlzw(R(3));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(28) + 668);
            R(4) = 8;
            R(5) = 1;
            BL(0x809096C8u, hle_fn_4_560F0);
            R(0) = 1;
            gm_set_u8(R(28) + 603, (uint8_t)R(0));
        }
    }
    R(0) = gm_u8(R(28) + 602);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(28) + 603);
        if (CMPS(R(0), 0) == 0) {
            R(11) = sp + 80;
            return;
        }
    }
    NV_R(27, 0x10000u);
    R(3) = gm_u32(R(31) + 13196);
    R(0) = R(27) + 25880;
    R(4) = R(29);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(31) + R(0);
    R(3) = R(3) + 13204;
    BL(0x80909708u, hle_fn_800F57E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(27, R(27) + 25880);
        NV_R(29, 0);
        for (;;) {
            R(0) = gm_u32(R(31) + 13196);
            R(4) = R(29);
            R(5) = 1;
            R(0) = ((int32_t)R(0) * (int32_t)R(27));
            R(3) = R(31) + R(0);
            R(3) = R(3) + 13204;
            BL(0x80909738u, hle_fn_800F57A0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 13196);
                R(4) = R(29);
                R(0) = ((int32_t)R(0) * (int32_t)R(27));
                R(3) = R(31) + R(0);
                R(3) = R(3) + 13204;
                BL(0x80909758u, hle_fn_800F57E0);
                if (CMPU(R(26), R(3)) == 0) {
                    R(3) = 0x10000u;
                    R(4) = gm_u32(R(31) + 13196);
                    R(0) = R(3) + 25880;
                    R(0) = ((int32_t)R(4) * (int32_t)R(0));
                    R(3) = 0x80430000u;
                    NV_R(26, gm_u8(WM_WORLD_NO));
                    R(4) = R(29);
                    R(3) = R(31) + R(0);
                    R(3) = R(3) + 13204;
                    BL(0x80909788u, hle_fn_800F56B0);
                    BL(0x8090978Cu, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                    R(5) = R(3) & 0xFFu;
                    R(3) = R(30);
                    R(4) = R(26);
                    R(6) = 32;
                    BL(0x809097A0u, hle_CheckLevelCondition__9SaveBlockFiii);
                    if (CMPS(R(3), 0) == 0) break;
                    R(0) = 0;
                    gm_set_u8(R(28) + 602, (uint8_t)R(0));
                    gm_set_u8(R(28) + 603, (uint8_t)R(0));
                    break;
                }
            }
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 192) >= 0) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 80;
}

/* 0x809097E0: a cut's wait at the point: the wait, the footstep, the sound (by use) */
static void wp_cutWait(GM_CTX) {
    I2_FN(0x809097E0u);
    R(6) = 0;
    R(5) = 32767;
    R(0) = 18;
    NV_R(31, 0x80430000u);
    NV_R(28, R(3));
    st16(base, (R(3) + AC_ANG_X), R(6));
    LFS(2, R(3) + AC_POS);
    st16(base, (R(3) + AC_ANG_Y), R(5));
    LFS(1, R(3) + AC_POS + 4);
    st16(base, (R(3) + AC_ANG_X + 4), R(6));
    LFS(0, R(3) + AC_POS + 8);
    st16(base, (R(3) + AC_ANG3D_X), R(6));
    NV_R(29, gm_u32(R(3) + WP_MDL_MNG + PY_MDL_MNG_MDL));
    st16(base, (R(3) + AC_ANG3D_Y), R(5));
    st16(base, (R(3) + AC_ANG3D_X + 4), R(6));
    LFS(3, R(4) + 172);
    STFS(R(3) + 508, 3);
    LFS(3, R(4) + 176);
    STFS(R(3) + 512, 3);
    LFS(3, R(4) + 180);
    STFS(R(3) + 516, 3);
    STFS(R(3) + 612, 2);
    STFS(R(3) + 616, 1);
    STFS(R(3) + 620, 0);
    gm_set_u32(R(3) + 736, R(0));
    R(3) = gm_u32(R(3) + WP_POINT);
    NV_R(30, gm_u32(SE_P));
    BL(0x8090986Cu, hle_fn_80100B40);
    R(5) = gm_u8(R(29) + 337);
    R(4) = R(3);
    R(6) = gm_u8(R(29) + 338);
    R(3) = R(30);
    BL(0x80909880u, hle_fn_80104FD0);
    R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(7) = 0x80940000u;
    R(3) = gm_u32(R(31) - 23940);
    R(4) = 4;
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    LFS(1, F_0);
    BL(0x809098A0u, hle_fn_80105060);
}

/* 0x809098C0: a cut's point's position (by use) */
static void wp_cutPointPos(GM_CTX) {
    I2_FN(0x809098C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = R(4);
    R(0) = 18;
    NV_R(31, R(3));
    R(4) = gm_u32(WM_MAP_P);
    R(5) = gm_u32(R(3) + WP_POINT);
    gm_set_u32(R(3) + 736, R(0));
    LFS(0, R(6) + 172);
    STFS(R(3) + AC_POS, 0);
    LFS(0, R(6) + 176);
    STFS(R(3) + AC_POS + 4, 0);
    LFS(0, R(6) + 180);
    STFS(R(3) + AC_POS + 8, 0);
    R(0) = (int16_t)ld16(base, (R(6) + 256));
    st16(base, (R(3) + AC_ANG_X), R(0));
    R(0) = (int16_t)ld16(base, (R(6) + 258));
    st16(base, (R(3) + AC_ANG_Y), R(0));
    R(0) = (int16_t)ld16(base, (R(6) + 260));
    st16(base, (R(3) + AC_ANG_X + 4), R(0));
    R(3) = sp + 8;
    BL(0x80909924u, hle_fn_80100200);
    LFS(0, sp + 8);
    STFS(R(31) + 508, 0);
    LFS(0, sp + 12);
    STFS(R(31) + 512, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 516, 0);
}

/* 0x80909950: processCutsceneCommand(command, first frame) (dWmDemoActor_c's virtual): cs_begin on the first frame, then cs_execute */
static void wp_processCutsceneCommand(GM_CTX) {
    I2_FN(0x80909950u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80909978u, hle_fn_2_19C210);
    }
    R(12) = gm_u32(R(30) + AC_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090998Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x809099A0u, hle_fn_2_19D2A0);
    }
}

/* 0x809099C0: a cutscene command's first frame (by use: the switch over the commands) */
static void cs_begin(GM_CTX) {
    I2_FN(0x809099C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(27, 0x80430000u);
    R(0) = R(4) - 6;
    R(7) = gm_u32(CS_SEQ_MNG_P);
    NV_R(25, 0x80430000u);
    NV_R(26, 0x80430000u);
    cr_cmp_u(ctx, 0, R(0), 0x9Eu);
    NV_R(31, 0x80940000u);
    NV_R(29, gm_u32(INFO_P));
    NV_R(30, gm_u32(WCAMERA_P));
    NV_R(28, R(3));
    R(6) = gm_u32(R(7) + 428);
    NV_R(31, R(31) - 10480);
    R(4) = gm_u32(R(7) + 432);
    if (CR_BIT(ctx, 1)) {
        R(11) = sp + 320;
        return;
    }
    R(5) = 0x80990000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(5) - 28908;
    R(5) = gm_u32(R(5) + R(0));
    ctx->ctr = R(5);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80909A24u: {
        BL(0x80909A28u, hle_fn_2_19C030);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A2Cu: {
        R(4) = R(6);
        BL(0x80909A34u, hle_fn_2_19C110);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A38u: {
        BL(0x80909A3Cu, hle_fn_2_19C030);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A40u: {
        R(4) = R(6);
        BL(0x80909A48u, hle_fn_2_19C110);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A4Cu: {
        BL(0x80909A50u, hle_fn_2_19C030);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A54u: {
        R(4) = R(6);
        BL(0x80909A5Cu, hle_fn_2_19C110);
        R(11) = sp + 320;
        return;
    }
    case 0x80909A60u: {
        R(6) = gm_u32(R(3) + 464);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 6;
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        LFS(1, R(31) + 224);
        BL(0x80909A80u, hle_fn_80105060);
        R(3) = gm_u32(R(28) + PL_NEXT);
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            LFS(0, R(28) + AC_POS);
            STFS(R(3) + 172, 0);
            LFS(0, R(28) + AC_POS + 4);
            STFS(R(3) + 176, 0);
            LFS(0, R(28) + AC_POS + 8);
            STFS(R(3) + 180, 0);
            R(3) = gm_u32(R(3) + 388);
        }
        R(11) = sp + 320;
        return;
    }
    case 0x80909AB0u: {
        R(5) = (int16_t)ld16(base, (R(3) + 256));
        R(6) = 0x80320000u;
        R(7) = (int16_t)ld16(base, (R(3) + 258));
        R(6) = R(6) - 11364;
        R(0) = (int16_t)ld16(base, (R(3) + 260));
        R(4) = 1;
        st16(base, (R(3) + 262), R(5));
        R(5) = -1;
        LFS(0, R(31) + 224);
        st16(base, (R(3) + 264), R(7));
        st16(base, (R(3) + 266), R(0));
        LFS(1, R(6) + 8);
        STFS(R(3) + 268, 1);
        STFS(R(3) + 276, 0);
        STFS(R(3) + 280, 0);
        BL(0x80909AF0u, hle_fn_2_199840);
        LFS(2, R(28) + AC_POS);
        LFS(1, R(28) + AC_POS + 4);
        LFS(0, R(28) + AC_POS + 8);
        STFS(R(28) + 612, 2);
        STFS(R(28) + 616, 1);
        STFS(R(28) + 620, 0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909B0Cu: {
        R(3) = R(7);
        BL(0x80909B14u, hle_fn_80101630);
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(4) = R(3);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x80909B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(27) - 24148);
            BL(0x80909B3Cu, hle_fn_80101630);
            R(12) = gm_u32(R(28) + AC_VTABLE);
            R(4) = R(3);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 120);
            ctx->ctr = R(12);
            { ctx->lr = 0x80909B54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 320;
            return;
        }
        R(3) = gm_u32(R(27) - 24148);
        BL(0x80909B60u, hle_fn_80101630);
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(4) = R(3);
        R(3) = R(28);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 112);
        ctx->ctr = R(12);
        { ctx->lr = 0x80909B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 320;
        return;
    }
    case 0x80909B80u: {
        BL(0x80909B84u, hle_fn_2_19F270);
        R(11) = sp + 320;
        return;
    }
    case 0x80909B88u: {
        R(4) = 0x80430000u;
        LFS(3, R(3) + 172);
        LFS(2, R(3) + 176);
        LFS(0, F_100);
        LFS(1, R(3) + 180);
        FS(0, F(2) - F(0));
        STFS(R(3) + 508, 3);
        STFS(R(3) + 516, 1);
        STFS(R(3) + 512, 0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909BB0u: {
        R(4) = gm_u32(R(28) + WP_POINT);
        NV_R(25, 0);
        R(3) = 642;
        BL(0x80909BC0u, hle_fn_800F9BE0);
        NV_R(29, R(3));
        for (;;) {
            R(4) = R(25);
            R(3) = 642;
            BL(0x80909BD0u, hle_search__7fBase_cF6ActorsP7fBase_c);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(25, R(3));
            if ((CR_BIT(ctx, 2))) { GM_LOOP(); continue; }
            if (CMPU(R(3), R(29)) == 0) { GM_LOOP(); continue; }
            R(4) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(29) + 4);
            R(4) = rotl32(R(4), 16) & 0xFu;
            R(0) = rotl32(R(0), 16) & 0xFu;
            if (CMPS(R(4), R(0)) == 0) break;
            GM_LOOP();
        }
        LFS(2, R(3) + 172);
        R(5) = 0x80430000u;
        STFS(R(28) + 508, 2);
        R(4) = sp + 252;
        LFS(0, R(28) + AC_POS);
        LFS(1, R(3) + 176);
        STFS(R(28) + 512, 1);
        FS(5, F(2) - F(0));
        LFS(3, F_100);
        LFS(4, R(3) + 180);
        FS(2, F(1) - F(3));
        STFS(R(28) + 516, 4);
        LFS(0, R(28) + AC_POS + 4);
        STFS(R(28) + 512, 2);
        FS(2, F(2) - F(0));
        LFS(1, R(28) + AC_POS + 8);
        LFS(0, R(29) + 172);
        STFS(R(28) + 612, 0);
        FS(4, F(4) - F(1));
        LFS(0, R(29) + 176);
        STFS(R(28) + 616, 0);
        FS(0, F(0) - F(3));
        LFS(1, R(29) + 180);
        STFS(R(28) + 620, 1);
        STFS(R(28) + 616, 0);
        R(0) = gm_u32(R(3) + 4);
        R(3) = R(28);
        R(0) = rotl32(R(0), 24) & 0xFFu;
        gm_set_u32(R(28) + WP_NEXT_POINT, R(0));
        STFS(sp + 252, 5);
        STFS(sp + 256, 2);
        STFS(sp + 260, 4);
        BL(0x80909C80u, hle_fn_800F6410);
        R(5) = 0x80320000u;
        R(4) = 0x80430000u;
        R(5) = R(5) - 11364;
        R(3) = 0x80430000u;
        LFS(2, R(5) + 196);
        R(0) = 0;
        LFS(1, F_M7);
        R(4) = 0x80430000u;
        LFS(0, F_M20);
        R(3) = sp + 204;
        STFS(R(28) + AC_SPEED_F, 2);
        R(5) = gm_u32(R(28) + WP_POINT);
        STFS(R(28) + AC_ACCEL_Y, 1);
        STFS(R(28) + AC_MAX_FALL, 0);
        gm_set_u8(R(28) + 424, (uint8_t)R(0));
        R(4) = gm_u32(R(4) - 24180);
        BL(0x80909CC4u, hle_fn_80100200);
        LFS(0, sp + 212);
        R(4) = 0x400000u;
        LFS(1, sp + 208);
        LFS(2, sp + 204);
        STFS(sp + 192, 2);
        STFS(sp + 196, 1);
        STFS(sp + 200, 0);
        R(3) = gm_u32(R(28) + 668);
        BL(0x80909CE8u, hle_fn_4_56AA0);
        R(4) = R(3);
        R(3) = gm_u32(R(28) + 668);
        R(5) = sp + 192;
        BL(0x80909CF8u, hle_fn_4_564B0);
        R(3) = gm_u32(R(28) + 668);
        R(4) = 16;
        R(5) = 1;
        BL(0x80909D08u, hle_fn_4_560F0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909D0Cu: {
        LFS(2, R(3) + 508);
        LFS(1, R(3) + 512);
        LFS(0, R(3) + 516);
        STFS(R(3) + 172, 2);
        R(4) = gm_u32(R(28) + WP_POINT);
        STFS(R(3) + 176, 1);
        STFS(R(3) + 180, 0);
        R(3) = 642;
        BL(0x80909D30u, hle_fn_800F9BE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(28) + 672, R(3));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 320;
            return;
        }
        LFS(2, R(3) + 176);
        LFS(0, R(31) + 292);
        LFS(3, R(3) + 172);
        LFS(1, R(3) + 180);
        FS(0, F(2) + F(0));
        STFS(sp + 240, 3);
        R(3) = R(28);
        STFS(sp + 248, 1);
        STFS(sp + 244, 0);
        STFS(R(28) + 512, 0);
        BL(0x80909D68u, hle_fn_2_1986C0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909D6Cu: {
        R(3) = 1;
        BL(0x80909D74u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
        R(3) = R(28);
        R(4) = 1;
        BL(0x80909D80u, fn_2_19F7E0_8090CF90);
        R(11) = sp + 320;
        return;
    }
    case 0x80909D84u: {
        R(4) = 0x80430000u;
        LFS(3, R(3) + 172);
        LFS(2, R(3) + 176);
        LFS(0, F_50);
        LFS(1, R(3) + 180);
        FS(0, F(2) - F(0));
        STFS(R(3) + 508, 3);
        STFS(R(3) + 516, 1);
        STFS(R(3) + 512, 0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909DACu: {
        R(0) = 1;
        gm_set_u8(R(3) + 292, (uint8_t)R(0));
        R(3) = 644;
        R(4) = 0;
        BL(0x80909DC0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(3) + 172);
            LFS(1, R(3) + 176);
            LFS(0, R(3) + 180);
            STFS(sp + 228, 2);
            STFS(sp + 232, 1);
            STFS(sp + 236, 0);
        } else {
            LFS(2, R(28) + AC_POS + 4);
            R(3) = 3;
            LFS(1, R(28) + AC_POS + 8);
            R(0) = 0;
            LFS(3, R(28) + AC_POS);
            LFS(0, R(31) + 376);
            gm_set_u32(R(30) + 1540, R(3));
            FS(0, F(3) + F(0));
            gm_set_u32(R(30) + 1524, R(0));
            gm_set_u32(R(30) + 1520, R(0));
            gm_set_u8(R(30) + 1572, (uint8_t)R(0));
            STFS(sp + 232, 2);
            STFS(sp + 236, 1);
            STFS(sp + 228, 0);
            gm_set_u32(R(30) + 1544, R(0));
        }
        LFS(0, sp + 236);
        R(3) = R(28);
        LFS(2, sp + 232);
        R(4) = sp + 180;
        LFS(1, sp + 228);
        R(5) = 60;
        STFS(sp + 180, 1);
        LFS(1, R(31) + 380);
        STFS(sp + 184, 2);
        STFS(sp + 188, 0);
        BL(0x80909E4Cu, hle_fn_800F6320);
        LFS(2, sp + 228);
        LFS(1, sp + 232);
        LFS(0, sp + 236);
        STFS(R(28) + 508, 2);
        STFS(R(28) + 512, 1);
        STFS(R(28) + 516, 0);
        R(11) = sp + 320;
        return;
    }
    case 0x80909E68u: {
        R(4) = 10;
        R(5) = -1;
        BL(0x80909E74u, hle_fn_2_199840);
        R(11) = sp + 320;
        return;
    }
    case 0x80909E78u: {
        R(3) = 644;
        R(4) = 0;
        BL(0x80909E84u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 3;
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x80909EA8u, hle_fn_80104FD0);
        }
        LFS(2, R(28) + AC_POS);
        R(0) = 16384;
        LFS(1, R(31) + 384);
        R(5) = 0x80430000u;
        LFS(0, R(31) + 224);
        R(3) = R(28);
        FS(2, F(2) + F(1));
        LFS(1, F_7);
        LFS(4, R(28) + AC_POS + 4);
        R(4) = 2;
        LFS(3, R(28) + AC_POS + 8);
        R(5) = -1;
        STFS(R(28) + 512, 4);
        STFS(R(28) + 516, 3);
        STFS(R(28) + 508, 2);
        STFS(R(28) + AC_SPEED_F, 1);
        STFS(R(28) + AC_ACCEL_Y, 0);
        STFS(R(28) + AC_MAX_FALL, 0);
        STFS(R(28) + AC_SPEED_Y, 0);
        st16(base, (R(28) + AC_ANG_Y), R(0));
        st16(base, (R(28) + AC_ANG3D_Y), R(0));
        BL(0x80909F00u, hle_fn_2_199840);
        R(0) = 3;
        gm_set_u32(R(30) + 1540, R(0));
        R(4) = 0;
        R(3) = 0x80430000u;
        gm_set_u32(R(30) + 1524, R(4));
        R(0) = 1;
        gm_set_u32(R(30) + 1520, R(4));
        gm_set_u8(R(30) + 1572, (uint8_t)R(4));
        gm_set_u32(R(30) + 1544, R(4));
        gm_set_u32(R(29) + 880, R(0));
        R(3) = gm_u32(R(3) - 24180);
        R(4) = gm_u32(R(28) + WP_POINT);
        BL(0x80909F34u, hle_fn_2_174F60);
        R(0) = gm_u32(R(28) + 428);
        gm_set_u32(R(28) + 736, R(3));
        if (CMPS(R(0), 0) >= 0) {
            R(11) = sp + 320;
            return;
        }
        BL(0x80909F48u, hle_fn_80100970);
        R(4) = 0x80430000u;
        NV_R(27, R(3));
        R(0) = gm_u8(WM_WORLD_NO);
        if (CMPU(R(0), 0x2u) == 0) {
            NV_R(27, 5);
        }
        R(3) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(12) = gm_u32(R(3) + 0);
        NV_R(29, gm_u8(R(3) + 337));
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80909F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80430000u;
        NV_R(25, R(3));
        NV_R(26, gm_u32(EF_MGR_P));
        R(3) = R(29);
        BL(0x80909F8Cu, hle_fn_80100A50);
        R(6) = R(3);
        R(3) = R(26);
        R(4) = R(27);
        R(5) = R(25);
        R(8) = R(28) + 740;
        R(7) = 0;
        BL(0x80909FA8u, hle_fn_80103410);
        gm_set_u32(R(28) + 428, R(3));
        R(11) = sp + 320;
        return;
    }
    case 0x80909FB0u: {
        R(4) = 0x809A0000u;
        R(0) = 1;
        R(5) = gm_u32(D_809A2398);
        R(4) = sp + 168;
        LFS(1, R(31) + 224);
        gm_set_u8(R(5) + 1290, (uint8_t)R(0));
        LFS(0, R(31) + 68);
        STFS(sp + 168, 1);
        STFS(sp + 172, 1);
        STFS(sp + 176, 0);
        BL(0x80909FDCu, hle_fn_800F6410);
        R(3) = R(28);
        R(4) = 11;
        R(5) = -1;
        BL(0x80909FECu, hle_fn_2_199840);
        NV_R(29, 0x80430000u);
        NV_R(26, gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL));
        NV_R(25, gm_u32(SE_P));
        R(3) = gm_u32(R(28) + WP_POINT);
        BL(0x8090A000u, hle_fn_80100B40);
        R(5) = gm_u8(R(26) + 337);
        R(4) = R(3);
        R(6) = gm_u8(R(26) + 338);
        R(3) = R(25);
        BL(0x8090A014u, hle_fn_80104FD0);
        R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = 4;
        R(3) = gm_u32(R(29) - 23940);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        LFS(1, R(31) + 224);
        BL(0x8090A030u, hle_fn_80105060);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A034u: {
        R(3) = 644;
        R(4) = 0;
        BL(0x8090A040u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(25, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = 4;
            R(5) = -1;
            BL(0x8090A05Cu, hle_fn_2_199840);
            R(0) = 3;
            gm_set_u32(R(28) + WP_DIR, R(0));
            R(8) = 0x80320000u;
            R(7) = 0x80370000u;
            LFS(2, R(25) + 180);
            R(8) = R(8) - 11364;
            LFS(0, R(31) + 268);
            R(3) = R(28);
            LFS(1, R(25) + 176);
            R(4) = sp + 216;
            FS(4, F(2) - F(0));
            LFS(6, R(25) + 172);
            FS(5, F(1) - F(0));
            LFS(2, R(8) + 216);
            LFS(1, R(8) + 24);
            R(7) = R(7) + 32224;
            LFS(0, R(8) + 220);
            FS(2, F(2) * F(1));
            STFS(sp + 216, 6);
            R(5) = 0;
            FS(3, F(0) * F(1));
            R(6) = (int16_t)ld16(base, (R(8) + 212));
            STFS(sp + 220, 5);
            LFS(1, R(8) + 208);
            STFS(sp + 224, 4);
            BL(0x8090A0C4u, hle_fn_800F69F0);
            LFS(1, R(31) + 224);
            R(3) = R(28);
            LFS(0, R(31) + 388);
            R(4) = sp + 156;
            STFS(sp + 156, 1);
            STFS(sp + 160, 1);
            STFS(sp + 164, 0);
            BL(0x8090A0E4u, hle_fn_800F6410);
        } else {
            LFS(1, R(31) + 224);
            R(3) = R(28);
            LFS(0, R(31) + 68);
            R(4) = sp + 144;
            STFS(sp + 144, 1);
            STFS(sp + 148, 1);
            STFS(sp + 152, 0);
            BL(0x8090A108u, hle_fn_800F6410);
            R(3) = R(28);
            R(4) = 11;
            R(5) = -1;
            BL(0x8090A118u, hle_fn_2_199840);
        }
        NV_R(29, 0x80430000u);
        NV_R(26, gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL));
        NV_R(25, gm_u32(SE_P));
        R(3) = gm_u32(R(28) + WP_POINT);
        BL(0x8090A12Cu, hle_fn_80100B40);
        R(5) = gm_u8(R(26) + 337);
        R(4) = R(3);
        R(6) = gm_u8(R(26) + 338);
        R(3) = R(25);
        BL(0x8090A140u, hle_fn_80104FD0);
        R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = 4;
        R(3) = gm_u32(R(29) - 23940);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        LFS(1, R(31) + 224);
        BL(0x8090A15Cu, hle_fn_80105060);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A160u: {
        BL(0x8090A164u, hle_fn_2_19B0B0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(3) = R(28);
        BL(0x8090A174u, hle_fn_2_19B2D0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A178u: {
        R(4) = 0x80320000u;
        R(4) = R(4) - 11364;
        R(0) = (int16_t)ld16(base, (R(4) + 182));
        gm_set_u32(R(3) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A18Cu: {
        R(4) = 0x80430000u;
        R(3) = sp + 132;
        R(4) = gm_u32(R(4) - 24180);
        BL(0x8090A19Cu, hle_fn_2_175740);
        R(3) = R(28);
        R(4) = R(28) + 172;
        R(5) = sp + 132;
        BL(0x8090A1ACu, hle_fn_2_19DF10);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A1B0u: {
        BL(0x8090A1B4u, hle_fn_2_19F390);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A1B8u: {
        R(3) = 0x80430000u;
        R(0) = gm_u8(WM_WORLD_NO);
        if (CMPU(R(0), 0x7u) != 0) {
            R(0) = rotl32(R(0), 2) & 0x3FCu;
            R(3) = R(31) + 0;
            R(0) = gm_u32(R(3) + R(0));
            R(4) = 0;
            R(5) = 0;
            R(3) = R(0) & 0xFFu;
            BL(0x8090A1E4u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
        } else {
            R(3) = 0;
            R(4) = 0;
            R(5) = 0;
            BL(0x8090A1F8u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
        }
        R(4) = 0x80430000u;
        R(0) = 0;
        R(3) = gm_u32(INFO_P);
        gm_set_u32(R(3) + 68, R(0));
        R(3) = gm_u32(INFO_P);
        gm_set_u32(R(3) + 64, R(0));
        R(3) = gm_u32(INFO_P);
        gm_set_u32(R(3) + 96, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A21Cu: {
        LFS(0, R(31) + 224);
        R(4) = sp + 120;
        LFS(1, R(31) + 68);
        STFS(sp + 120, 1);
        STFS(sp + 124, 0);
        STFS(sp + 128, 0);
        BL(0x8090A238u, hle_fn_800F6410);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A23Cu: {
        R(0) = 5;
        gm_set_u32(R(3) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A248u: {
        R(0) = gm_u32(R(3) + 556);
        R(4) = 3;
        gm_set_u32(R(3) + 648, R(4));
        gm_set_u32(R(3) + 652, R(4));
        gm_set_u32(R(3) + 568, R(0));
        BL(0x8090A260u, hle_fn_2_197070);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A264u: {
        BL(0x8090A268u, hle_fn_2_19EE00);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A26Cu: {
        BL(0x8090A270u, hle_fn_2_19B140);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28);
            BL(0x8090A280u, hle_fn_2_19F3E0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 100;
                gm_set_u32(R(28) + 704, R(0));
                R(11) = sp + 320;
                return;
            }
            R(0) = 0;
            gm_set_u32(R(28) + 704, R(0));
            R(11) = sp + 320;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(28) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A2ACu: {
        BL(0x8090A2B0u, hle_fn_2_19B140);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(0) = 60;
        gm_set_u32(R(28) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A2C4u: {
        BL(0x8090A2C8u, hle_fn_2_19B140);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(3) = R(28);
        R(4) = 0;
        BL(0x8090A2DCu, hle_fn_80100F90);
        R(3) = R(28);
        BL(0x8090A2E4u, hle_fn_2_19E430);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A2E8u: {
        R(6) = gm_u32(R(3) + 464);
        NV_R(29, 0x80430000u);
        R(3) = gm_u32(SE_P);
        R(4) = 1;
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x8090A304u, hle_fn_80104FD0);
        R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = 5;
        R(3) = gm_u32(R(29) - 23940);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        LFS(1, R(31) + 224);
        BL(0x8090A320u, hle_fn_80105060);
        R(3) = R(28);
        R(4) = 0;
        BL(0x8090A32Cu, hle_fn_80100F90);
        BL(0x8090A330u, hle_fn_800FC810);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x809A0000u;
            R(6) = 70;
            R(3) = gm_u32(R(3) + 1636);
            R(5) = 107;
            R(4) = 48;
            R(0) = 0;
            R(3) = R(3) + 48;
            gm_set_u8(sp + 16, (uint8_t)R(6));
            gm_set_u8(sp + 17, (uint8_t)R(5));
            gm_set_u8(sp + 18, (uint8_t)R(4));
            gm_set_u8(sp + 19, (uint8_t)R(3));
            gm_set_u8(sp + 20, (uint8_t)R(0));
        } else {
            BL(0x8090A370u, hle_fn_800FC830);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x809A0000u;
                R(6) = 75;
                R(3) = gm_u32(R(3) + 1336);
                R(5) = 97;
                R(4) = 48;
                R(0) = 0;
                R(3) = R(3) + 48;
                gm_set_u8(sp + 16, (uint8_t)R(6));
                gm_set_u8(sp + 17, (uint8_t)R(5));
                gm_set_u8(sp + 18, (uint8_t)R(4));
                gm_set_u8(sp + 19, (uint8_t)R(3));
                gm_set_u8(sp + 20, (uint8_t)R(0));
            }
        }
        R(3) = 0x80430000u;
        R(4) = sp + 16;
        NV_R(25, gm_u32(WM_MAP_P));
        R(3) = R(25);
        BL(0x8090A3BCu, hle_fn_801002C0);
        R(0) = gm_u32(R(28) + WP_POINT);
        if (CMPS(R(0), R(3)) != 0) {
            R(4) = 0x809A0000u;
            gm_set_u32(D_809A0DD8, R(0));
            gm_set_u32(R(28) + WP_POINT, R(3));
        } else {
            NV_R(26, 0);
            NV_R(29, 0x809A0000u);
            for (;;) {
                R(0) = gm_u32(R(28) + WP_DIR);
                if (CMPS(R(26), R(0)) != 0) {
                    R(4) = gm_u32(R(28) + WP_POINT);
                    R(3) = R(25);
                    R(5) = R(26);
                    BL(0x8090A3FCu, hle_fn_2_174E80);
                    if (CMPS(R(3), 0) >= 0) {
                        gm_set_u32(R(29) + 3544, R(3));
                    }
                }
                NV_R(26, R(26) + 1);
                if (CMPS(R(26), 6) >= 0) break;
                GM_LOOP();
            }
        }
        R(3) = R(28);
        BL(0x8090A41Cu, hle_fn_2_19E1F0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A420u: {
        BL(0x8090A424u, hle_fn_2_19F3E0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 100;
            gm_set_u32(R(28) + 704, R(0));
            R(11) = sp + 320;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(28) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A444u: {
        R(4) = 0x80430000u;
        R(0) = gm_u8(WM_WORLD_NO);
        if (CMPU(R(0), 0x3u) == 0) {
            R(4) = 0x80320000u;
            R(4) = R(4) - 11364;
            R(0) = (int16_t)ld16(base, (R(4) + 534));
            gm_set_u32(R(3) + 704, R(0));
            R(11) = sp + 320;
            return;
        }
        R(0) = 1;
        gm_set_u32(R(3) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A474u: {
        R(0) = gm_u32(R(6) + 4);
        R(0) = R(0) & 0xFu;
        gm_set_u32(R(29) + 156, R(0));
        R(0) = gm_u8(R(3) + 764);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(3) + 560);
            gm_set_u32(R(3) + 556, R(0));
        }
        R(3) = R(28);
        BL(0x8090A49Cu, hle_fn_2_19F3E0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A4A0u: {
        BL(0x8090A4A4u, hle_fn_2_19E430);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A4A8u: {
        R(4) = gm_u32(R(3) + 556);
        R(5) = 4;
        R(0) = 2;
        gm_set_u32(R(3) + 572, R(5));
        NV_R(29, 0x80430000u);
        gm_set_u32(R(3) + 576, R(5));
        R(5) = 4;
        gm_set_u32(R(3) + 648, R(0));
        gm_set_u32(R(3) + 652, R(0));
        gm_set_u32(R(3) + 568, R(4));
        R(3) = gm_u32(WM_MAP_P);
        BL(0x8090A4D8u, hle_fn_2_174E80);
        gm_set_u32(R(28) + WP_NEXT_POINT, R(3));
        R(3) = R(28);
        BL(0x8090A4E4u, hle_fn_2_197070);
        LFS(2, R(28) + AC_POS);
        R(3) = sp + 108;
        LFS(1, R(28) + AC_POS + 4);
        LFS(0, R(28) + AC_POS + 8);
        STFS(R(28) + 612, 2);
        R(5) = gm_u32(R(28) + WP_NEXT_POINT);
        STFS(R(28) + 616, 1);
        STFS(R(28) + 620, 0);
        R(4) = gm_u32(R(29) - 24180);
        BL(0x8090A50Cu, hle_fn_80100200);
        LFS(0, sp + 108);
        R(3) = R(28);
        STFS(R(28) + 508, 0);
        LFS(0, sp + 112);
        STFS(R(28) + 512, 0);
        LFS(0, sp + 116);
        STFS(R(28) + 516, 0);
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A538u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 320;
        return;
    }
    case 0x8090A53Cu: {
        R(3) = R(7);
        BL(0x8090A544u, hle_fn_80101630);
        R(4) = R(3);
        R(3) = R(28);
        BL(0x8090A550u, hle_fn_2_19EB20);
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A564u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 320;
        return;
    }
    case 0x8090A568u: {
        R(4) = 0x80320000u;
        R(4) = R(4) - 11364;
        R(0) = (int16_t)ld16(base, (R(4) + 532));
        gm_set_u32(R(3) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A57Cu: {
        R(3) = R(7);
        BL(0x8090A584u, hle_fn_80101630);
        R(4) = R(3);
        R(3) = R(28);
        BL(0x8090A590u, hle_fn_2_19EC00);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A594u: {
        R(3) = gm_u32(R(3) + 668);
        R(4) = 16;
        R(5) = 0;
        BL(0x8090A5A4u, hle_fn_4_56180);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A5A8u: {
        R(3) = gm_u32(R(3) + 668);
        R(4) = 16;
        R(5) = 1;
        BL(0x8090A5B8u, hle_fn_4_56180);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A5BCu: {
        BL(0x8090A5C0u, hle_fn_800FC9F0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(3) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = 0;
        LFS(1, R(31) + 68);
        R(12) = gm_u32(R(3) + 0);
        LFS(2, R(31) + 392);
        R(12) = gm_u32(R(12) + 92);
        LFS(3, R(31) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A5ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 4;
        gm_set_u32(R(28) + 576, R(0));
        R(3) = R(28);
        R(4) = 4;
        gm_set_u32(R(28) + WP_DIR, R(0));
        BL(0x8090A604u, hle_fn_2_198BA0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A608u: {
        R(4) = gm_u32(R(28) + 576);
        R(3) = sp + 96;
        BL(0x8090A614u, hle_fn_800FC2D0);
        R(8) = 0x80320000u;
        R(3) = R(28);
        R(8) = R(8) - 11364;
        R(4) = R(28) + 172;
        LFS(2, R(8) + 588);
        R(7) = sp + 96;
        LFS(1, R(8) + 24);
        LFS(0, R(8) + 592);
        FS(2, F(2) * F(1));
        R(5) = (int16_t)ld16(base, (R(8) + 576));
        FS(3, F(0) * F(1));
        R(6) = (int16_t)ld16(base, (R(8) + 584));
        LFS(1, R(8) + 580);
        BL(0x8090A64Cu, hle_fn_800F69F0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A650u: {
        R(0) = 1;
        gm_set_u8(R(3) + 292, (uint8_t)R(0));
        BL(0x8090A65Cu, hle_fn_2_195500);
        R(0) = 2;
        gm_set_u32(R(28) + 576, R(0));
        R(3) = sp + 84;
        R(4) = 2;
        BL(0x8090A670u, hle_fn_800FC2D0);
        R(3) = R(28);
        R(4) = sp + 84;
        BL(0x8090A67Cu, hle_fn_800F6410);
        R(4) = gm_u32(R(28) + 576);
        R(3) = sp + 72;
        BL(0x8090A688u, hle_fn_800FC2D0);
        R(8) = 0x80320000u;
        R(3) = R(28);
        R(8) = R(8) - 11364;
        R(4) = R(28) + 172;
        LFS(2, R(8) + 608);
        R(7) = sp + 72;
        LFS(1, R(8) + 24);
        LFS(0, R(8) + 612);
        FS(2, F(2) * F(1));
        R(5) = (int16_t)ld16(base, (R(8) + 596));
        FS(3, F(0) * F(1));
        R(6) = (int16_t)ld16(base, (R(8) + 604));
        LFS(1, R(8) + 600);
        BL(0x8090A6C0u, hle_fn_800F69F0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A6C4u: {
        R(3) = 644;
        R(4) = 0;
        BL(0x8090A6D0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        LFS(2, R(3) + 180);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 172);
        STFS(sp + 60, 0);
        STFS(sp + 64, 1);
        STFS(sp + 68, 2);
        STFS(R(28) + AC_POS, 0);
        STFS(R(28) + AC_POS + 4, 1);
        STFS(R(28) + AC_POS + 8, 2);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A6F8u: {
        LFS(2, R(3) + 172);
        NV_R(25, 6);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        STFS(R(3) + 184, 2);
        STFS(R(3) + 188, 1);
        STFS(R(3) + 192, 0);
        R(3) = gm_u32(R(27) - 24148);
        BL(0x8090A71Cu, hle_fn_80101630);
        if (CMPS(R(3), 1) == 0) {
            NV_R(25, 3);
        }
        gm_set_u32(R(28) + 576, R(25));
        gm_set_u32(R(28) + WP_DIR, R(25));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A734u: {
        R(4) = 1;
        BL(0x8090A73Cu, hle_fn_80100F90);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A740u: {
        BL(0x8090A744u, hle_fn_800FDF40);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(4) = 4;
        R(12) = gm_u32(R(12) + 120);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A764u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        R(4) = 10;
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x8090A780u, hle_fn_80104FD0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A784u: {
        BL(0x8090A788u, hle_fn_800FDF40);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(3) = R(28);
        R(4) = 4;
        R(5) = -1;
        BL(0x8090A7A0u, hle_fn_2_199840);
        R(3) = R(28);
        R(4) = 7;
        BL(0x8090A7ACu, hle_fn_2_19ECB0);
        R(0) = 2;
        gm_set_u32(R(28) + 576, R(0));
        R(3) = sp + 48;
        R(4) = 2;
        BL(0x8090A7C0u, hle_fn_800FC2D0);
        R(3) = R(28);
        R(4) = sp + 48;
        BL(0x8090A7CCu, hle_fn_800F6410);
        R(4) = gm_u32(R(28) + 576);
        R(3) = sp + 36;
        BL(0x8090A7D8u, hle_fn_800FC2D0);
        R(8) = 0x80320000u;
        R(3) = R(28);
        R(8) = R(8) - 11364;
        R(4) = R(28) + 172;
        LFS(2, R(8) + 356);
        R(7) = sp + 36;
        LFS(1, R(8) + 24);
        R(5) = 0;
        LFS(0, R(8) + 360);
        FS(2, F(2) * F(1));
        R(6) = (int16_t)ld16(base, (R(8) + 352));
        FS(3, F(0) * F(1));
        LFS(1, R(8) + 348);
        BL(0x8090A810u, hle_fn_800F69F0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A814u: {
        BL(0x8090A818u, hle_fn_800FCB50);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(R(25) - 24708);
            R(3) = gm_u8(R(3) - 23987);
            R(4) = R(0) + R(3);
            R(4) = gm_u8(R(4) + 917);
            if (CMPS(R(4), 42) == 0) {
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x8090A850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(11) = sp + 320;
                return;
            }
            R(5) = sp + 8;
            BL(0x8090A85Cu, hle_fn_800F9370);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24180);
            BL(0x8090A868u, hle_fn_801002F0);
            R(5) = R(3);
            R(3) = R(28);
            R(4) = sp + 264;
            R(6) = sp + 8;
            BL(0x8090A87Cu, hle_fn_2_196060);
            R(4) = gm_u32(R(28) + 668);
            R(3) = sp + 24;
            R(5) = sp + 264;
            R(12) = gm_u32(R(4) + 4);
            R(12) = gm_u32(R(12) + 56);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090A898u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, sp + 24);
            R(3) = sp + 264;
            STFS(R(28) + 508, 0);
            LFS(0, sp + 28);
            STFS(R(28) + 512, 0);
            LFS(0, sp + 32);
            STFS(R(28) + 516, 0);
            NV_R(25, gm_u32(R(26) - 23932));
            BL(0x8090A8BCu, hle_fn_800F5A80);
            R(0) = 2;
            gm_set_u32(R(25) + 1540, R(0));
            R(0) = R(28) + 508;
            R(3) = 0x80320000u;
            gm_set_u32(R(25) + 1524, R(0));
            R(4) = 0;
            R(3) = R(3) - 11364;
            R(0) = 60;
            gm_set_u32(R(25) + 1520, R(4));
            R(3) = R(3) + 652;
            gm_set_u8(R(25) + 1572, (uint8_t)R(4));
            gm_set_u32(R(25) + 1544, R(4));
            gm_set_u32(R(25) + 1820, R(3));
            gm_set_u32(R(28) + 704, R(0));
            R(11) = sp + 320;
            return;
        }
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A90Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 320;
        return;
    }
    case 0x8090A910u: {
        R(4) = 0x80430000u;
        R(0) = gm_u8(WM_WORLD_NO);
        R(4) = R(29) + R(0);
        R(0) = gm_u8(R(4) + 917);
        if (CMPS(R(0), 42) == 0) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090A938u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 320;
            return;
        }
        BL(0x8090A940u, hle_fn_800FCB50);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 7;
            gm_set_u32(R(30) + 1540, R(0));
            R(0) = R(28) + 508;
            R(3) = 0x80320000u;
            gm_set_u32(R(30) + 1524, R(0));
            R(4) = 0;
            R(3) = R(3) - 11364;
            gm_set_u32(R(30) + 1520, R(4));
            R(0) = R(3) + 652;
            gm_set_u8(R(30) + 1572, (uint8_t)R(4));
            gm_set_u32(R(30) + 1544, R(4));
            gm_set_u32(R(30) + 1820, R(0));
            R(11) = sp + 320;
            return;
        }
        R(12) = gm_u32(R(28) + AC_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090A990u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 320;
        return;
    }
    case 0x8090A994u: {
        R(0) = 0;
        gm_set_u32(R(3) + 704, R(0));
        BL(0x8090A9A0u, hle_fn_800FDF40);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(0) = 30;
        gm_set_u32(R(28) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A9B4u: {
        BL(0x8090A9B8u, hle_fn_2_19EDE0);
        R(11) = sp + 320;
        return;
    }
    case 0x8090A9BCu: {
        R(3) = 0x80430000u;
        R(4) = 0x80990000u;
        R(3) = gm_u32(R(3) - 24180);
        R(4) = R(4) - 28924;
        BL(0x8090A9D0u, hle_fn_801002C0);
        gm_set_u32(R(28) + WP_POINT, R(3));
        R(11) = sp + 320;
        return;
    }
    case 0x8090A9D8u: {
        R(4) = 13;
        R(5) = -1;
        BL(0x8090A9E4u, hle_fn_2_199840);
        R(0) = gm_u32(R(28) + WP_MODE);
        R(3) = 0;
        gm_set_u32(R(28) + 704, R(3));
        if (CMPS(R(0), 8) != 0) {
            R(11) = sp + 320;
            return;
        }
        BL(0x8090A9FCu, hle_fn_800FC830);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 320;
            return;
        }
        R(0) = 30;
        gm_set_u32(R(28) + 704, R(0));
        R(11) = sp + 320;
        return;
    }
    case 0x8090AA10u: {
        R(3) = R(7);
        BL(0x8090AA18u, hle_fn_80101630);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = 1;
        R(0) = R(0) | R(3);
        R(3) = gm_u32(R(28) + 668);
        R(5) = rotl32(R(0), 1) & 0x1u;
        BL(0x8090AA30u, hle_fn_4_56180);
    }
    case 0x8090AA30u: {
        R(11) = sp + 320;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x8090AA50: a cutscene command's frames (by use: the switch over the commands) */
static void cs_execute(GM_CTX) {
    I2_FN(0x8090AA50u);
    gptr sp = gm_frame_sp;
    R(0) = R(4) - 6;
    cr_cmp_u(ctx, 0, R(0), 0x9Cu);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 10480);
    NV_R(30, R(3));
    uint32_t sw_56;
    if (CR_BIT(ctx, 1)) {
        sw_56 = 0x8090B698u;   /* (out of the table: as its case)*/
    } else {
        R(4) = 0x80990000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) - 28272;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        sw_56 = ctx->ctr;
    }
    switch (sw_56) {                    /* (the jump table: CTR = the case's address) */
    case 0x8090AA94u: {
        BL(0x8090AA98u, fn_8006CC00);
        R(3) = R(30);
        BL(0x8090AAA0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(30);
        R(4) = R(30) + 612;
        R(5) = R(30) + 508;
        R(6) = 0;
        BL(0x8090AAB4u, hle_fn_800FDC30);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(30);
        BL(0x8090AAC4u, hle_fn_800F6CB0);
        LFS(2, R(30) + 508);
        R(3) = R(30);
        LFS(1, R(30) + 512);
        R(4) = 0;
        LFS(0, R(30) + 516);
        R(5) = -1;
        STFS(R(30) + AC_POS, 2);
        STFS(R(30) + AC_POS + 4, 1);
        STFS(R(30) + AC_POS + 8, 0);
        BL(0x8090AAECu, hle_fn_2_199840);
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090AAF8u: {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24148);
        BL(0x8090AB04u, hle_fn_80101630);
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(4) = R(3);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090AB1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 124);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090AB38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090AB50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090AB6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090AB70u: {
        R(5) = 0x80320000u;
        R(4) = R(3) + 508;
        R(5) = R(5) - 11364;
        R(3) = R(3) + 172;
        LFS(1, R(5) + 192);
        BL(0x8090AB88u, hle_fn_80160D10);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(30) + PL_ON, (uint8_t)R(3));
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090ABA4u: {
        R(5) = 0x80320000u;
        R(4) = R(3) + 508;
        R(5) = R(5) - 11364;
        R(3) = R(3) + 172;
        LFS(1, R(5) + 192);
        BL(0x8090ABBCu, hle_fn_80160D10);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090ABD0u: {
        R(0) = 0;
        gm_set_u8(R(3) + 292, (uint8_t)R(0));
        R(3) = gm_u32(R(3) + 464);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 76);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090ABECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x8090ABF4u, fn_8006CC00);
        R(3) = R(30);
        BL(0x8090ABFCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(30) + 172;
        R(4) = R(30) + 508;
        BL(0x8090AC08u, hle_getPointDir__6dWmLibFRC7mVec3_cRC7mVec3_c);
        R(5) = R(3);
        R(3) = R(30);
        R(4) = R(30) + 508;
        BL(0x8090AC18u, hle_fn_2_19AE90);
        LFS(0, R(31) + 224);
        R(3) = sp + 80;
        LFS(2, R(30) + AC_POS + 8);
        LFS(4, R(30) + 516);
        FS(6, F(0) - F(0));
        LFS(1, R(30) + AC_POS);
        LFS(3, R(30) + 508);
        FS(5, F(2) - F(4));
        STFS(sp + 128, 1);
        FS(1, F(1) - F(3));
        STFS(sp + 132, 0);
        STFS(sp + 136, 2);
        STFS(sp + 116, 3);
        STFS(sp + 120, 0);
        STFS(sp + 124, 4);
        STFS(sp + 80, 1);
        STFS(sp + 84, 6);
        STFS(sp + 88, 5);
        BL(0x8090AC64u, PSVECMag_801C14C0);
        LFS(0, R(31) + 392);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(R(30) + WP_NEXT_POINT);
        R(0) = 1;
        gm_set_u32(R(30) + WP_POINT, R(3));
        gm_set_u8(R(30) + PL_ON, (uint8_t)R(0));
        BL(0x8090AC8Cu, hle_isPlayerStarMode__12daWmPlayer_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 72);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090ACA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        LFS(0, R(31) + 68);
        R(4) = 0x80320000u;
        STFS(R(30) + WP_CUT_SCALE, 0);
        R(4) = R(4) - 11364;
        R(3) = R(30);
        LFS(0, R(4) + 24);
        STFS(R(30) + AC_SCALE, 0);
        STFS(R(30) + AC_SCALE + 4, 0);
        STFS(R(30) + AC_SCALE + 8, 0);
        BL(0x8090ACD0u, hle_fn_2_1986C0);
        R(3) = gm_u32(R(30) + 668);
        BL(0x8090ACD8u, hle_fn_4_55FC0);
        R(3) = gm_u32(R(30) + 668);
        R(4) = 16;
        R(5) = 0;
        BL(0x8090ACE8u, hle_fn_4_560F0);
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(30) + WP_POINT);
        R(4) = gm_u32(WM_MAP_P);
        R(3) = sp + 68;
        BL(0x8090ACFCu, hle_fn_80100200);
        LFS(0, sp + 76);
        R(4) = 0x400000u;
        LFS(1, sp + 72);
        LFS(2, sp + 68);
        STFS(sp + 56, 2);
        STFS(sp + 60, 1);
        STFS(sp + 64, 0);
        R(3) = gm_u32(R(30) + 668);
        BL(0x8090AD20u, hle_fn_4_56AA0);
        R(4) = R(3);
        R(3) = gm_u32(R(30) + 668);
        R(5) = sp + 56;
        BL(0x8090AD30u, hle_fn_4_56510);
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090AD3Cu: {
        R(0) = 1;
        gm_set_u8(R(3) + 313, (uint8_t)R(0));
        return;
    }
    case 0x8090AD48u: {
        BL(0x8090AD4Cu, fn_8006CC00);
        R(3) = R(30);
        BL(0x8090AD54u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(30);
        R(4) = R(30) + 612;
        R(5) = R(30) + 508;
        R(6) = 1;
        BL(0x8090AD68u, hle_fn_800FDC30);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = R(30);
        BL(0x8090AD78u, hle_fn_800F6CB0);
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(30) + PL_ON, (uint8_t)R(3));
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090AD8Cu: {
        BL(0x8090AD90u, fn_8006CC00);
        R(3) = R(30);
        BL(0x8090AD98u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = sp + 104;
        R(4) = R(30) + 172;
        BL(0x8090ADA4u, hle_fn_800F9CD0);
        R(3) = 0x80430000u;
        R(0) = 0x43300000u;
        R(3) = gm_u32(R(3) - 23424);
        gm_set_u32(sp + 144, R(0));
        R(3) = gm_u32(R(3) + 0);
        { uint32_t ea_ = (R(31) + 400); FU(2) = ld64(base, ea_); }
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 148, R(0));
        LFS(0, R(31) + 396);
        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
        LFS(3, sp + 104);
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 1)) {
            return;
        }
        R(3) = R(30);
        R(4) = 0;
        R(5) = -1;
        BL(0x8090ADF0u, hle_fn_2_199840);
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090ADFCu: {
        BL(0x8090AE00u, hle_fn_2_19B0A0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090AE14u: {
        R(3) = 644;
        R(4) = 0;
        BL(0x8090AE20u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8090AE30u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = 0;
            BL(0x8090AE40u, fn_2_170980_808DE130);
            LFS(0, R(31) + 236);
            R(3) = 0;
            R(0) = 1;
            STFS(sp + 44, 0);
            STFS(sp + 48, 0);
            STFS(sp + 52, 0);
            STFS(R(30) + AC_SCALE, 0);
            STFS(R(30) + AC_SCALE + 4, 0);
            STFS(R(30) + AC_SCALE + 8, 0);
            gm_set_u8(R(30) + PL_ON, (uint8_t)R(3));
            gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
            return;
        }
        R(3) = R(30);
        BL(0x8090AE78u, hle_fn_2_19B0A0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + DA_CUT_END, (uint8_t)R(0));
        return;
    }
    case 0x8090AE8Cu: {
        BL(0x8090AE90u, hle_fn_2_19B0B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8090AEA0u, fn_8006CC00);
            R(3) = R(30);
            BL(0x8090AEA8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(4) = R(30);
            R(3) = sp + 92;
            BL(0x8090AEB4u, hle_fn_2_19B1E0);
            R(6) = gm_u32(R(30) + WP_DIR);
            R(3) = R(30);
            R(4) = sp + 92;
            R(5) = R(30) + 508;
            BL(0x8090AEC8u, hle_fn_2_19AF40);
            R(3) = R(30);
            R(4) = R(30) + 508;
            BL(0x8090AED4u, hle_fn_2_19F200);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(30);
            BL(0x8090AEE4u, hle_fn_800FDC80);
            R(3) = R(30);
            R(4) = 0;
            R(5) = -1;
            BL(0x8090AEF4u, hle_fn_2_199840);
            R(3) = 0x80430000u;
            R(0) = 0;
            R(4) = gm_u32(INFO_P);
            R(3) = R(30);
            gm_set_u32(R(4) + 880, R(0));
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090AF18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090AF30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090AF34u: {
        BL(0x8090AF38u, hle_fn_2_19E0C0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090AF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090AF58u: {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090AF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090AF6Cu: {
        R(4) = gm_u32(R(3) + 704);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        int skip_58 = 0;
        if (CR_BIT(ctx, 1)) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            skip_58 = 1;
        }
        if (!skip_58) {
            if (CR_BIT(ctx, 2)) {
                R(6) = gm_u32(R(3) + 464);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 11;
                R(5) = gm_u8(R(6) + 337);
                R(6) = gm_u8(R(6) + 338);
                BL(0x8090AFA4u, hle_fn_80104FD0);
                R(3) = R(30);
                R(4) = 4;
                R(5) = -1;
                BL(0x8090AFB4u, hle_fn_2_199840);
                R(8) = 0x80320000u;
                R(7) = 0x80370000u;
                R(8) = R(8) - 11364;
                R(3) = R(30);
                LFS(2, R(8) + 416);
                R(4) = R(30) + 172;
                LFS(1, R(8) + 24);
                R(7) = R(7) + 32224;
                LFS(0, R(8) + 420);
                R(5) = 0;
                FS(2, F(2) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 412));
                FS(3, F(0) * F(1));
                LFS(1, R(8) + 408);
                BL(0x8090AFF0u, hle_fn_800F69F0);
                LFS(0, R(31) + 224);
                R(3) = R(30);
                LFS(1, R(31) + 68);
                R(4) = sp + 32;
                STFS(sp + 32, 1);
                STFS(sp + 36, 0);
                STFS(sp + 40, 0);
                BL(0x8090B010u, hle_fn_800F6410);
                R(0) = -2;
                gm_set_u32(R(30) + 704, R(0));
                skip_58 = 1;
            }
            if (!skip_58) {
                BL(0x8090B020u, hle_fn_800F6AB0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(5) = R(30) + 172;
                    R(3) = gm_u32(R(3) - 23956);
                    R(4) = 0;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x8090B044u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = gm_u32(R(30) + 704);
                    if (CMPS(R(3), -2) == 0) {
                        R(12) = gm_u32(R(30) + AC_VTABLE);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 104);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8090B064u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(0) = R(3) - 1;
                        R(8) = 0x80320000u;
                        gm_set_u32(R(30) + 704, R(0));
                        R(8) = R(8) - 11364;
                        R(7) = 0x80370000u;
                        R(3) = R(30);
                        LFS(2, R(8) + 416);
                        R(4) = R(30) + 172;
                        LFS(1, R(8) + 24);
                        R(7) = R(7) + 32224;
                        LFS(0, R(8) + 420);
                        R(5) = 0;
                        FS(2, F(2) * F(1));
                        R(6) = (int16_t)ld16(base, (R(8) + 412));
                        FS(3, F(0) * F(1));
                        LFS(1, R(8) + 408);
                        BL(0x8090B0ACu, hle_fn_800F69F0);
                        LFS(0, R(31) + 224);
                        R(3) = R(30);
                        LFS(1, R(31) + 68);
                        R(4) = sp + 20;
                        STFS(sp + 20, 1);
                        STFS(sp + 24, 0);
                        STFS(sp + 28, 0);
                        BL(0x8090B0CCu, hle_fn_800F6410);
                    }
                }
            }
        }
        LFS(1, R(30) + AC_POS + 4);
        LFS(0, R(30) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(30);
        R(4) = 2;
        R(5) = -1;
        BL(0x8090B0ECu, hle_fn_2_199840);
        return;
    }
    case 0x8090B0F0u: {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B100u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B104u: {
        R(0) = gm_u32(R(3) + 552);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(4) = 0x80430000u;
        R(0) = gm_u32(R(3) + 568);
        R(4) = gm_u32(R(4) - 24708);
        gm_set_u32(R(4) + 68, R(0));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B130u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B134u: {
        BL(0x8090B138u, hle_fn_2_19E3C0);
        return;
    }
    case 0x8090B13Cu: {
        BL(0x8090B140u, hle_fn_2_19EF20);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B15Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B160u: {
        R(0) = gm_u32(R(3) + 704);
        if (CMPS(R(0), 0) > 0) {
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B17Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B180u: {
        R(4) = gm_u32(R(3) + 704);
        if (CMPS(R(4), 1) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            return;
        }
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8090B1A4u, hle_fn_80101230);
            R(3) = R(30);
            BL(0x8090B1ACu, hle_fn_2_19E1F0);
            R(3) = R(30);
            BL(0x8090B1B4u, hle_fn_2_1983D0);
            R(3) = gm_u32(R(30) + 704);
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 704, R(0));
            return;
        }
        BL(0x8090B1C8u, hle_fn_2_19E3C0);
        return;
    }
    case 0x8090B1CCu: {
        BL(0x8090B1D0u, hle_fn_2_19B140);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 704);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(30) + 704, R(0));
                return;
            }
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B204u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B21Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B220u: {
        BL(0x8090B224u, hle_fn_2_19B140);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8090B234u, hle_fn_2_19E560);
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B250u: {
        BL(0x8090B254u, hle_fn_2_19E560);
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 100);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B268u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        BL(0x8090B274u, hle_fn_800FC810);
        if (CMPS(R(3), 0) == 0) {
            BL(0x8090B280u, hle_fn_800FC830);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
        }
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x8090B294u, hle_fn_2_199220);
        R(4) = gm_u32(R(30) + WP_DIR);
        R(3) = R(30);
        BL(0x8090B2A0u, hle_fn_2_19BD60);
        R(3) = R(30);
        BL(0x8090B2A8u, hle_fn_2_196F80);
        return;
    }
    case 0x8090B2ACu: {
        R(0) = 1;
        gm_set_u8(R(3) + 313, (uint8_t)R(0));
        return;
    }
    case 0x8090B2B8u: {
        R(4) = gm_u32(R(3) + 704);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            return;
        }
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 96);
            R(4) = 3;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 112);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B2ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(30) + 704);
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 704, R(0));
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 116);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B30Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        LFS(2, R(30) + AC_POS);
        R(0) = 4;
        LFS(1, R(30) + AC_POS + 4);
        R(3) = R(30);
        LFS(0, R(30) + AC_POS + 8);
        gm_set_u32(R(30) + WP_DIR, R(0));
        gm_set_u32(R(30) + 576, R(0));
        STFS(R(30) + AC_LAST_POS, 2);
        STFS(R(30) + AC_LAST_POS + 4, 1);
        STFS(R(30) + AC_LAST_POS + 8, 0);
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B350u: {
        R(4) = gm_u32(R(3) + 668);
        R(0) = gm_u32(R(4) + 116);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B370u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B374u: {
        BL(0x8090B378u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(30) + PL_ON, (uint8_t)R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B39Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        LFS(1, R(30) + AC_POS + 4);
        LFS(0, R(30) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = 0;
        gm_set_u8(R(30) + 424, (uint8_t)R(0));
        return;
    }
    case 0x8090B3B8u: {
        BL(0x8090B3BCu, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            R(5) = -1;
            BL(0x8090B3D4u, hle_fn_2_199840);
            R(3) = 0x80320000u;
            R(3) = R(3) - 11364;
            LFS(0, R(3) + 24);
            STFS(sp + 8, 0);
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            STFS(R(30) + AC_SCALE, 0);
            STFS(R(30) + AC_SCALE + 4, 0);
            STFS(R(30) + AC_SCALE + 8, 0);
            BL(0x8090B3FCu, hle_fn_800FC040);
            if (CMPS(R(3), 0) == 0) {
                R(0) = 5;
                gm_set_u32(R(30) + 576, R(0));
            } else {
                R(0) = 2;
                gm_set_u32(R(30) + 576, R(0));
            }
            LFS(2, R(30) + AC_POS);
            R(3) = R(30);
            LFS(1, R(30) + AC_POS + 4);
            LFS(0, R(30) + AC_POS + 8);
            STFS(R(30) + AC_LAST_POS, 2);
            STFS(R(30) + AC_LAST_POS + 4, 1);
            STFS(R(30) + AC_LAST_POS + 8, 0);
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B444u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        LFS(1, R(30) + AC_POS + 4);
        LFS(0, R(30) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + 424, (uint8_t)R(0));
        return;
    }
    case 0x8090B460u: {
        R(4) = gm_u32(R(3) + 668);
        R(3) = R(4) + 12;
        R(4) = R(4) + 48;
        BL(0x8090B470u, fn_801C1650);
        BL(0x8090B474u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, R(31) + 236);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B49Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B4A0u: {
        BL(0x8090B4A4u, hle_fn_2_19EDF0);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B4C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B4C4u: {
        R(4) = gm_u32(R(3) + 704);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            return;
        }
        BL(0x8090B4E0u, hle_fn_2_19B490);
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B4F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B4F8u: {
        R(4) = 0x80430000u;
        R(0) = 0;
        R(4) = gm_u32(R(4) - 23932);
        LFS(1, R(4) + 1260);
        LFS(0, R(4) + 1248);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(4) + 1264);
            LFS(0, R(4) + 1252);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(4) + 1268);
                LFS(0, R(4) + 1256);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                }
            }
        }
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(4) = gm_u32(R(3) + 704);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B570u: {
        BL(0x8090B574u, hle_fn_800FDF40);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 124);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B590u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = 0;
            st16(base, (R(30) + AC_ANG_Y), R(0));
            R(3) = R(30);
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B5B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B5CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B5D0u: {
        BL(0x8090B5D4u, hle_fn_800FDF40);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8090B5E4u, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = R(30);
            R(4) = 0;
            R(5) = -1;
            BL(0x8090B5FCu, hle_fn_2_199840);
            LFS(2, R(30) + AC_POS);
            R(3) = 6;
            LFS(1, R(30) + AC_POS + 4);
            R(0) = 0;
            LFS(0, R(30) + AC_POS + 8);
            R(4) = R(30) + 172;
            gm_set_u32(R(30) + 576, R(3));
            R(6) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            STFS(R(30) + AC_LAST_POS, 2);
            R(3) = gm_u32(R(30) + WP_POINT);
            STFS(R(30) + AC_LAST_POS + 4, 1);
            STFS(R(30) + AC_LAST_POS + 8, 0);
            st16(base, (R(30) + AC_ANG_Y), R(0));
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x8090B63Cu, hle_fn_2_19ED50);
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8090B650u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B668u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B66Cu: {
        R(4) = gm_u32(R(3) + 704);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 704, R(0));
            return;
        }
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090B694u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    case 0x8090B698u: {
        R(0) = 1;
        gm_set_u8(R(3) + 313, (uint8_t)R(0));
    }
    case 0x8090B6A0u: {
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x8090B6C0: probably a cut's jump onto a map object (the Toad houses, the courses) (by use) */
static void wp_cutJumpToObj(GM_CTX) {
    I2_FN(0x8090B6C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(31, 0x80940000u);
    NV_R(30, gm_u32(R(3) + PL_NEXT));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, R(31) - 10480);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x8090B700u, hle_fn_2_17D110);
        NV_R(30, gm_u32(R(30) + 388));
    }
    LFS(2, R(28) + 0);
    R(3) = R(27);
    STFS(R(27) + AC_POS, 2);
    R(4) = 4;
    R(5) = -1;
    LFS(1, R(28) + 4);
    STFS(R(27) + AC_POS + 4, 1);
    LFS(0, R(28) + 8);
    STFS(R(27) + AC_POS + 8, 0);
    STFS(R(27) + 612, 2);
    STFS(R(27) + 616, 1);
    STFS(R(27) + 620, 0);
    LFS(0, R(29) + 0);
    STFS(R(27) + 508, 0);
    LFS(0, R(29) + 4);
    STFS(R(27) + 512, 0);
    LFS(0, R(29) + 8);
    STFS(R(27) + 516, 0);
    BL(0x8090B758u, hle_fn_2_199840);
    R(6) = gm_u32(R(27) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = 8;
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x8090B774u, hle_fn_80104FD0);
    R(0) = gm_u32(R(27) + WP_MODE);
    if (CMPS(R(0), 6) == 0) {
        R(8) = 0x80320000u;
        R(7) = 0x80370000u;
        R(8) = R(8) - 11364;
        R(3) = R(27);
        LFS(2, R(8) + 376);
        R(4) = R(27) + 508;
        LFS(1, R(8) + 24);
        R(7) = R(7) + 32224;
        LFS(0, R(8) + 380);
        R(5) = 0;
        FS(2, F(2) * F(1));
        R(6) = (int16_t)ld16(base, (R(8) + 372));
        FS(3, F(0) * F(1));
        LFS(1, R(8) + 368);
        BL(0x8090B7BCu, hle_fn_800F69F0);
        R(11) = sp + 64;
        return;
    }
    if (CMPS(R(0), 7) == 0) {
        BL(0x8090B7CCu, hle_fn_800FC040);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(27);
            R(4) = 2;
            R(5) = -1;
            BL(0x8090B7E4u, hle_fn_2_199840);
        }
        BL(0x8090B7E8u, hle_fn_800FC040);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 224);
            R(7) = sp + 20;
            LFS(0, R(31) + 388);
            STFS(sp + 20, 1);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
        } else {
            LFS(0, R(31) + 224);
            R(7) = sp + 8;
            LFS(1, R(31) + 68);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
        }
        R(8) = 0x80320000u;
        R(3) = R(27);
        R(8) = R(8) - 11364;
        R(4) = R(27) + 508;
        LFS(2, R(8) + 396);
        R(5) = 0;
        LFS(1, R(8) + 24);
        LFS(0, R(8) + 400);
        FS(2, F(2) * F(1));
        R(6) = (int16_t)ld16(base, (R(8) + 392));
        FS(3, F(0) * F(1));
        LFS(1, R(8) + 388);
        BL(0x8090B858u, hle_fn_800F69F0);
    }
    R(11) = sp + 64;
}

/* 0x8090B870: a cut's jump into the course (the sub players with it) (by use) */
static void wp_cutCourseIn(GM_CTX) {
    I2_FN(0x8090B870u);
    NV_R(30, 1);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + PL_NEXT));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x8090B8ACu, hle_fn_2_17D220);
            R(3) = R(30) & R(3);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            NV_R(30, rotl32(R(0), 1) & 0x1u);
        }
        NV_R(31, gm_u32(R(31) + 388));
    }
    R(3) = R(29);
    BL(0x8090B8D0u, hle_fn_800F6AB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    int skip_59 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + WP_ANM_KIND);
        if (CMPS(R(0), 169) != 0) {
            R(6) = gm_u32(R(29) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(4) = R(29) + 172;
            R(3) = gm_u32(R(29) + WP_POINT);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x8090B900u, hle_fn_2_19ED50);
            BL(0x8090B904u, hle_fn_800FC040);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(4) = 5;
            if (CR_BIT(ctx, 2)) {
                R(4) = 3;
            }
            R(3) = R(29);
            BL(0x8090B91Cu, hle_fn_2_198BA0);
            R(3) = R(29);
            R(4) = 0;
            R(5) = -1;
            BL(0x8090B92Cu, hle_fn_2_199840);
            skip_59 = 1;
        }
    }
    if (!skip_59) {
        LFS(1, R(29) + AC_POS + 4);
        LFS(0, R(29) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            BL(0x8090B944u, hle_fn_800FC040);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = 5;
                R(5) = -1;
                BL(0x8090B95Cu, hle_fn_2_199840);
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = R(30) & R(31);
    R(4) = gm_u32(R(4) - 24708);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = 0;
    gm_set_u32(R(4) + 880, R(3));
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8090B9A0: probably a cut's pipe (WM_DOKAN): into it and out of it (by use) */
static void wp_cutPipe(GM_CTX) {
    I2_FN(0x8090B9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(2, R(3) + AC_POS);
    LFS(1, R(3) + AC_POS + 4);
    LFS(0, R(3) + AC_POS + 8);
    STFS(R(3) + 612, 2);
    STFS(R(3) + 616, 1);
    STFS(R(3) + 620, 0);
    BL(0x8090B9D0u, hle_fn_800FC810);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(5) = 0x809A0000u;
        R(4) = gm_u32(WM_MAP_P);
        R(3) = sp + 56;
        R(5) = gm_u32(R(5) + 3544);
        BL(0x8090B9F0u, hle_fn_80100200);
        R(5) = sp + 56;
        { uint32_t ea_ = (R(31) + 172); psq_l(ctx, base, 1, ea_, 0, 0); }
        { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 0, ea_, 0, 0); }
        R(4) = sp + 68;
        R(3) = sp + 80;
        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        { uint32_t ea_ = (R(5) + 8); psq_l(ctx, base, 0, ea_, 1, 0); }
        { uint32_t ea_ = (R(31) + 180); psq_l(ctx, base, 1, ea_, 1, 0); }
        { uint32_t ea_ = (R(4) + 0); psq_st(ctx, base, 2, ea_, 0, 0); }
        { double a_ = frsp(F(0) - F(1)), b_ = frsp(ctx->ps1[0] - ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
        LFS(1, sp + 72);
        { uint32_t ea_ = (R(4) + 8); psq_st(ctx, base, 2, ea_, 1, 0); }
        LFS(2, sp + 68);
        LFS(0, sp + 76);
        STFS(sp + 80, 2);
        STFS(sp + 84, 1);
        STFS(sp + 88, 0);
        BL(0x8090BA38u, hle_fn_80170980);
        R(3) = 0x80320000u;
        LFS(2, sp + 88);
        R(3) = R(3) - 11364;
        LFS(1, sp + 84);
        LFS(3, R(3) + 528);
        LFS(0, sp + 80);
        FS(4, F(2) * F(3));
        LFS(2, R(31) + AC_POS + 8);
        FS(5, F(1) * F(3));
        LFS(1, R(31) + AC_POS + 4);
        FS(3, F(0) * F(3));
        LFS(0, R(31) + AC_POS);
        FS(2, F(2) + F(4));
        STFS(sp + 44, 3);
        FS(1, F(1) + F(5));
        FS(0, F(0) + F(3));
        STFS(sp + 48, 5);
        STFS(sp + 52, 4);
        STFS(sp + 32, 0);
        STFS(sp + 36, 1);
        STFS(sp + 40, 2);
        STFS(R(31) + 508, 0);
        STFS(R(31) + 512, 1);
        STFS(R(31) + 516, 2);
    } else {
        R(4) = 0x80320000u;
        R(5) = gm_u32(R(31) + 576);
        R(4) = R(4) - 11364;
        R(3) = sp + 20;
        LFS(1, R(4) + 528);
        R(4) = R(31) + 172;
        BL(0x8090BAB8u, hle_fn_800FC480);
        LFS(0, sp + 20);
        STFS(R(31) + 508, 0);
        LFS(0, sp + 24);
        STFS(R(31) + 512, 0);
        LFS(0, sp + 28);
        STFS(R(31) + 516, 0);
    }
    R(3) = R(31);
    R(4) = 9;
    R(5) = -1;
    BL(0x8090BAE0u, hle_fn_2_199840);
    R(3) = R(31);
    BL(0x8090BAE8u, hle_fn_800FDC80);
    LFS(3, R(31) + AC_POS + 8);
    R(8) = 0x80320000u;
    LFS(0, R(31) + 516);
    R(8) = R(8) - 11364;
    LFS(2, R(31) + AC_POS + 4);
    R(3) = R(31);
    FS(4, F(3) - F(0));
    LFS(1, R(31) + 512);
    LFS(3, R(31) + AC_POS);
    R(4) = R(31) + 508;
    LFS(0, R(31) + 508);
    FS(5, F(2) - F(1));
    FS(3, F(3) - F(0));
    LFS(2, R(8) + 436);
    LFS(1, R(8) + 24);
    R(7) = sp + 8;
    LFS(0, R(8) + 440);
    R(5) = 0;
    STFS(sp + 8, 3);
    FS(2, F(2) * F(1));
    FS(3, F(0) * F(1));
    R(6) = (int16_t)ld16(base, (R(8) + 432));
    STFS(sp + 12, 5);
    LFS(1, R(8) + 428);
    STFS(sp + 16, 4);
    BL(0x8090BB50u, hle_fn_800F69F0);
}

/* 0x8090BB70: probably a cut's jump frame (by use) */
static void wp_cutJumpStep(GM_CTX) {
    I2_FN(0x8090BB70u);
    NV_R(31, R(3));
    BL(0x8090BB88u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 13;
        R(5) = -1;
        BL(0x8090BBA0u, hle_fn_2_199840);
        R(6) = gm_u32(R(31) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = R(31) + 172;
        R(3) = gm_u32(R(31) + WP_POINT);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x8090BBB8u, hle_fn_2_19ED50);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 104);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090BBCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8090BBE0: probably a cut's star power jump (by use) */
static void wp_cutStarJump(GM_CTX) {
    I2_FN(0x8090BBE0u);
    gptr sp = gm_frame_sp;
    R(4) = 7;
    NV_R(29, R(3));
    LFS(2, R(3) + AC_POS);
    LFS(1, R(3) + AC_POS + 4);
    LFS(0, R(3) + AC_POS + 8);
    STFS(R(3) + 612, 2);
    STFS(R(3) + 616, 1);
    STFS(R(3) + 620, 0);
    STFS(R(3) + 508, 2);
    STFS(R(3) + 512, 1);
    STFS(R(3) + 516, 0);
    BL(0x8090BC28u, hle_fn_2_19ECB0);
    NV_R(31, 0x80320000u);
    R(4) = gm_u32(R(29) + 576);
    NV_R(31, R(31) - 11364);
    R(3) = sp + 20;
    NV_R(30, R(31) + 444);
    BL(0x8090BC40u, hle_fn_800FC2D0);
    BL(0x8090BC44u, hle_fn_800FC7F0);
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(R(29) + WP_POINT);
        R(4) = R(29);
        R(3) = sp + 8;
        BL(0x8090BC5Cu, hle_fn_2_19BA40);
        LFS(0, sp + 8);
        R(4) = 0x80370000u;
        STFS(R(29) + 508, 0);
        R(3) = R(4) + 32236;
        NV_R(30, R(31) + 484);
        LFS(0, sp + 12);
        STFS(R(29) + 512, 0);
        LFS(0, sp + 16);
        STFS(R(29) + 516, 0);
        LFS(2, D_80377DEC);
        LFS(1, R(3) + 4);
        LFS(0, R(3) + 8);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    }
    R(3) = R(29);
    R(4) = 4;
    R(5) = -1;
    BL(0x8090BCA8u, hle_fn_2_199840);
    R(3) = 0x80320000u;
    LFS(1, R(30) + 12);
    R(3) = R(3) - 11364;
    LFS(0, R(30) + 16);
    LFS(3, R(3) + 24);
    R(3) = R(29);
    R(6) = (int16_t)ld16(base, (R(30) + 8));
    R(4) = R(29) + 508;
    FS(2, F(1) * F(3));
    LFS(1, R(30) + 4);
    FS(3, F(0) * F(3));
    R(7) = sp + 20;
    R(5) = 0;
    BL(0x8090BCE0u, hle_fn_800F69F0);
    R(0) = 0;
    gm_set_u32(R(29) + 704, R(0));
}

/* 0x8090BD10: probably a cut's jump onto the ghost house or the tower (WM_GHOST, WM_TORIDE) (by use) */
static void wp_cutJumpOnto(GM_CTX) {
    I2_FN(0x8090BD10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x8090BD34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + AC_POS + 4);
        LFS(0, R(31) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            R(4) = 5;
            R(5) = -1;
            BL(0x8090BD5Cu, hle_fn_2_199840);
        }
        R(3) = R(31);
        BL(0x8090BD64u, hle_fn_800F6AB0);
        if (CMPS(R(3), 0) != 0) {
            R(6) = gm_u32(R(31) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(4) = R(31) + 172;
            R(3) = gm_u32(R(31) + WP_POINT);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x8090BD84u, hle_fn_2_19ED50);
            R(3) = gm_u32(R(31) + 704);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                R(4) = 0;
                R(5) = -1;
                BL(0x8090BDA0u, hle_fn_2_199840);
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 104);
                ctx->ctr = R(12);
                { ctx->lr = 0x8090BDB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(31);
                BL(0x8090BDBCu, hle_fn_2_19B140);
                if (CMPS(R(3), 0) != 0) {
                    BL(0x8090BDC8u, fn_2_15C0A0_808C9850);
                }
            } else {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 704, R(0));
                R(3) = R(31);
                R(4) = 4;
                R(5) = -1;
                BL(0x8090BDE4u, hle_fn_2_199840);
                R(4) = gm_u32(R(31) + 576);
                R(3) = sp + 8;
                BL(0x8090BDF0u, hle_fn_800FC2D0);
                R(8) = 0x80320000u;
                R(3) = R(31);
                R(8) = R(8) - 11364;
                R(4) = R(31) + 172;
                LFS(2, R(8) + 416);
                R(7) = sp + 8;
                LFS(1, R(8) + 24);
                R(5) = 0;
                LFS(0, R(8) + 420);
                FS(2, F(2) * F(1));
                R(6) = (int16_t)ld16(base, (R(8) + 412));
                FS(3, F(0) * F(1));
                LFS(1, R(8) + 408);
                BL(0x8090BE28u, hle_fn_800F69F0);
            }
        }
    }
}

/* 0x8090BE40: daWmPlayer_c's own virtual (vtable + 0x70, by use) */
static void wp_vf70(GM_CTX) {
    I2_FN(0x8090BE40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(6) = 0x80430000u;
    NV_R(27, R(3));
    R(0) = gm_u8(WM_WORLD_NO);
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_60 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x5u) != 0) {
            if (CMPU(R(0), 0x7u) != 0) skip_60 = 1;
        }
    }
    if (!skip_60) {
        R(3) = gm_u32(R(3) + 668);
        R(4) = 16;
        R(5) = 1;
        BL(0x8090BE90u, hle_fn_4_560F0);
        R(3) = 0x80430000u;
        R(5) = gm_u32(R(27) + WP_POINT);
        R(4) = gm_u32(WM_MAP_P);
        R(3) = sp + 40;
        BL(0x8090BEA4u, hle_fn_80100200);
        LFS(0, sp + 48);
        R(4) = 0x400000u;
        LFS(1, sp + 44);
        LFS(2, sp + 40);
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(3) = gm_u32(R(27) + 668);
        BL(0x8090BEC8u, hle_fn_4_56AA0);
        R(4) = R(3);
        R(3) = gm_u32(R(27) + 668);
        R(5) = sp + 28;
        BL(0x8090BED8u, hle_fn_4_564B0);
    }
    LFS(2, R(27) + AC_POS);
    R(0) = R(28) - 2;
    LFS(1, R(27) + AC_POS + 4);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(27) + AC_POS + 8);
    R(3) = 0x80430000u;
    STFS(R(27) + 612, 2);
    STFS(R(27) + 616, 1);
    STFS(R(27) + 620, 0);
    NV_R(31, gm_u32(INFO_P));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 1;
        BL(0x8090BF0Cu, fn_2_170980_808DE130);
    }
    if (CMPS(R(29), 0) == 0) {
        if (CMPS(R(28), 4) == 0) {
            R(6) = gm_u32(R(27) + WP_MDL_MNG + PY_MDL_MNG_MDL);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 10;
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x8090BF38u, hle_fn_80104FD0);
        } else {
            if (CMPS(R(28), 3) != 0) {
                R(6) = gm_u32(R(27) + WP_MDL_MNG + PY_MDL_MNG_MDL);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 2;
                R(5) = gm_u8(R(6) + 337);
                R(6) = gm_u8(R(6) + 338);
                BL(0x8090BF60u, hle_fn_80104FD0);
            } else {
                R(6) = gm_u32(R(27) + WP_MDL_MNG + PY_MDL_MNG_MDL);
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 23940);
                R(4) = 0;
                R(5) = gm_u8(R(6) + 337);
                R(6) = gm_u8(R(6) + 338);
                BL(0x8090BF80u, hle_fn_80104FD0);
            }
        }
    }
    R(3) = R(27);
    BL(0x8090BF88u, hle_fn_800FDC80);
    NV_R(30, gm_u32(R(31) + 72));
    R(3) = 0x10000u;
    gm_set_u32(R(27) + WP_NEXT_POINT, R(30));
    NV_R(26, 0x80430000u);
    R(0) = R(3) + 25880;
    R(4) = R(30);
    R(5) = gm_u32(WM_MAP_P);
    R(3) = gm_u32(R(5) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(5) + R(0);
    R(3) = R(3) + 13204;
    BL(0x8090BFB8u, hle_fn_800F56B0);
    R(4) = R(3);
    R(3) = sp + 8;
    R(5) = 5;
    BL(0x8090BFC8u, strncpy_802E19F8);
    R(4) = gm_u32(R(26) - 24180);
    R(3) = sp + 16;
    R(5) = sp + 8;
    BL(0x8090BFD8u, hle_fn_80100270);
    LFS(0, sp + 16);
    R(11) = 0x809A0000u;
    STFS(R(27) + 508, 0);
    LFS(0, sp + 20);
    STFS(R(27) + 512, 0);
    LFS(0, sp + 24);
    STFS(R(27) + 516, 0);
    R(0) = gm_u8(D_809A0E0C);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80320000u;
        R(9) = 0x809A0000u;
        R(3) = R(3) - 11364;
        R(0) = 1;
        R(10) = R(3) + 244;
        R(7) = R(9) + 3568;
        R(6) = R(3) + 264;
        R(8) = R(3) + 224;
        R(5) = R(3) + 284;
        R(4) = R(3) + 304;
        R(3) = R(3) + 324;
        gm_set_u32(D_809A0DF0, R(10));
        gm_set_u32(R(7) + 4, R(8));
        gm_set_u32(R(7) + 8, R(6));
        gm_set_u32(R(7) + 12, R(6));
        gm_set_u32(R(7) + 16, R(5));
        gm_set_u32(R(7) + 20, R(4));
        gm_set_u32(R(7) + 24, R(3));
        gm_set_u8(R(11) + 3596, (uint8_t)R(0));
    }
    R(4) = 0x809A0000u;
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 3568;
    R(3) = R(27);
    NV_R(26, gm_u32(R(4) + R(0)));
    BL(0x8090C064u, hle_fn_2_19B140);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80320000u;
        R(3) = R(3) - 11364;
        NV_R(26, R(3) + 504);
    }
    R(3) = 0x80320000u;
    R(7) = 0x80370000u;
    R(3) = R(3) - 11364;
    LFS(2, R(26) + 12);
    LFS(1, R(3) + 24);
    R(3) = R(27);
    LFS(0, R(26) + 16);
    R(4) = R(27) + 508;
    FS(2, F(2) * F(1));
    R(6) = (int16_t)ld16(base, (R(26) + 8));
    FS(3, F(0) * F(1));
    LFS(1, R(26) + 4);
    R(7) = R(7) + 32224;
    R(5) = 0;
    BL(0x8090C0B4u, hle_fn_800F69F0);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
    int skip_61 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = 4;
        R(5) = -1;
        BL(0x8090C0CCu, hle_fn_2_199840);
        skip_61 = 1;
    }
    if (!skip_61) {
        R(12) = gm_u32(R(27) + AC_VTABLE);
        R(3) = R(27);
        R(4) = R(28);
        R(12) = gm_u32(R(12) + 132);
        ctx->ctr = R(12);
        { ctx->lr = 0x8090C0E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(27);
            R(4) = 9;
            R(5) = -1;
            BL(0x8090C100u, hle_fn_2_199840);
            skip_61 = 1;
        }
        if (!skip_61) {
            R(3) = R(27);
            R(4) = 12;
            R(5) = -1;
            BL(0x8090C114u, hle_fn_2_199840);
        }
    }
    gm_set_u32(R(27) + WP_POINT, R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = 2;
    gm_set_u32(R(31) + 68, R(30));
    gm_set_u8(R(27) + 660, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(26, gm_u32(R(27) + PL_NEXT));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(27) + WP_POINT);
            R(3) = R(26);
            R(5) = 1;
            BL(0x8090C144u, hle_fn_2_180E30);
            NV_R(26, gm_u32(R(26) + 388));
        }
    }
    R(11) = sp + 80;
}

/* 0x8090C170: daWmPlayer_c's own virtual (vtable + 0x74, by use) */
static void wp_vf74(GM_CTX) {
    I2_FN(0x8090C170u);
    NV_R(31, R(3));
    BL(0x8090C188u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) == 0) {
        LFS(1, R(31) + AC_POS + 4);
        LFS(0, R(31) + AC_LAST_POS + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(31) + WP_ANM_KIND);
            if (CMPS(R(0), 6) != 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24148);
                BL(0x8090C29Cu, hle_fn_80101630);
                if (CMPS(R(3), 3) == 0) {
                    R(3) = R(31);
                    R(4) = 5;
                    R(5) = -1;
                    BL(0x8090C2B4u, hle_fn_2_199840);
                }
            }
        }
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(WM_WORLD_NO);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_62 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x5u) != 0) {
            if (CMPU(R(0), 0x7u) != 0) skip_62 = 1;
        }
    }
    if (!skip_62) {
        R(3) = gm_u32(R(31) + 668);
        R(4) = 16;
        R(5) = 0;
        BL(0x8090C1C0u, hle_fn_4_560F0);
        R(3) = gm_u32(R(31) + 668);
        R(4) = 0x400000u;
        BL(0x8090C1CCu, hle_fn_4_56AA0);
        R(4) = R(3);
        R(3) = gm_u32(R(31) + 668);
        R(5) = R(31) + 508;
        BL(0x8090C1DCu, hle_fn_4_56510);
    }
    R(3) = 0x80B70000u;
    R(4) = gm_u32(R(31) + 668);
    LFS(0, F_9999);
    R(3) = R(31);
    STFS(R(4) + 400, 0);
    BL(0x8090C1F4u, hle_fn_800F6CB0);
    LFS(2, R(31) + 508);
    R(0) = 6;
    LFS(1, R(31) + 512);
    R(3) = R(31);
    LFS(0, R(31) + 516);
    R(4) = 0;
    STFS(R(31) + AC_POS, 2);
    R(5) = -1;
    STFS(R(31) + AC_POS + 4, 1);
    STFS(R(31) + AC_POS + 8, 0);
    STFS(R(31) + AC_LAST_POS, 2);
    STFS(R(31) + AC_LAST_POS + 4, 1);
    STFS(R(31) + AC_LAST_POS + 8, 0);
    gm_set_u32(R(31) + 576, R(0));
    gm_set_u32(R(31) + WP_DIR, R(0));
    BL(0x8090C234u, hle_fn_2_199840);
    R(6) = gm_u32(R(31) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(4) = R(31) + 172;
    R(3) = gm_u32(R(31) + WP_POINT);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x8090C24Cu, hle_fn_2_19ED50);
    R(0) = 0;
    R(4) = 0x80320000u;
    gm_set_u8(R(31) + 660, (uint8_t)R(0));
    R(4) = R(4) - 11364;
    R(3) = 1;
    LFS(0, R(4) + 24);
    STFS(R(31) + AC_SCALE, 0);
    STFS(R(31) + AC_SCALE + 4, 0);
    STFS(R(31) + AC_SCALE + 8, 0);
}

/* 0x8090C2D0: probably a cut's turn toward the target (by use) */
static void wp_cutFace(GM_CTX) {
    I2_FN(0x8090C2D0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, 0x80940000u);
    NV_R(31, R(31) - 10480);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            R(4) = 0;
            R(5) = -1;
            BL(0x8090C348u, hle_fn_2_199840);
            LFS(1, R(31) + 224);
            R(3) = R(30);
            LFS(0, R(31) + 388);
            R(4) = sp + 20;
            STFS(sp + 20, 1);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            BL(0x8090C368u, hle_fn_800F6410);
            return;
        }
        if (CMPS(R(4), 2) == 0) {
            R(4) = 13;
            R(5) = -1;
            BL(0x8090C378u, hle_fn_2_199840);
            LFS(1, R(31) + 224);
            R(3) = R(30);
            LFS(0, R(31) + 388);
            R(4) = sp + 8;
            STFS(sp + 8, 1);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x8090C398u, hle_fn_800F6410);
            return;
        }
        return;
    }
    R(4) = 12;
    R(5) = -1;
    BL(0x8090C318u, hle_fn_2_199840);
    LFS(1, R(31) + 224);
    R(3) = R(30);
    LFS(0, R(31) + 68);
    R(4) = sp + 32;
    STFS(sp + 32, 1);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    BL(0x8090C338u, hle_fn_800F6410);
}

/* 0x8090C3B0: probably a cut's world 9 object (the tables at 0x8093D8A8 / 0x8093D8B8) (by use) */
static void wp_cutWorld9(GM_CTX) {
    I2_FN(0x8090C3B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8090C3D0u, hle_fn_800FC370);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
    int skip_63 = 0;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = 0x80940000u;
        R(0) = gm_u8(WM_WORLD_NO);
        R(3) = R(3) - 10072;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = ld16(base, (R(3) + R(0)));
        skip_63 = 1;
    }
    if (!skip_63) {
        if (CMPS(R(31), 1) == 0) {
            R(4) = 0x80430000u;
            R(3) = 0x80940000u;
            R(0) = gm_u8(WM_WORLD_NO);
            R(3) = R(3) - 10056;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = ld16(base, (R(3) + R(0)));
            skip_63 = 1;
        }
        if (!skip_63) {
            R(3) = 747;
        }
    }
    if (CMPU(R(3), 0x2EBu) != 0) {
        R(4) = R(30);
        R(5) = rotl32(R(31), 16) & 0xFFFF0000u;
        R(6) = R(30) + 172;
        R(7) = 0;
        BL(0x8090C440u, hle_fn_800F2A00);
    }
}

/* 0x8090C460: a cut's sound held on the player (by use) */
static void wp_cutSound(GM_CTX) {
    I2_FN(0x8090C460u);
    NV_R(31, 0x80430000u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + PL_NEXT));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(30) + 292);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(30) + 460);
            R(4) = R(29);
            R(3) = gm_u32(R(31) - 23940);
            R(6) = gm_u32(R(5) + 4);
            R(5) = gm_u8(R(6) + 337);
            R(6) = gm_u8(R(6) + 338);
            BL(0x8090C4B8u, hle_fn_80104FD0);
        }
        NV_R(30, gm_u32(R(30) + 388));
    }
    R(6) = gm_u32(R(28) + WP_MDL_MNG + PY_MDL_MNG_MDL);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    R(4) = R(29);
    R(5) = gm_u8(R(6) + 337);
    R(6) = gm_u8(R(6) + 338);
    BL(0x8090C4E0u, hle_fn_80104FD0);
}

/* 0x8090C500: (this, point, pos, ..): the landing's effect (pl_pointAnm, dWmEffectManager_c::playEffect) and footstep (by use) */
static void wp_landEffect(GM_CTX) {
    I2_FN(0x8090C500u);
    R(7) = 0x80430000u;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    NV_R(31, gm_u32(EF_MGR_P));
    BL(0x8090C534u, hle_fn_80100AA0);
    R(4) = R(3);
    R(3) = R(31);
    R(5) = R(28);
    R(6) = 0;
    R(7) = 0;
    BL(0x8090C54Cu, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 0x80430000u;
    R(4) = 0x80940000u;
    LFS(1, F_0);
    R(5) = R(29);
    R(3) = gm_u32(R(3) - 23940);
    R(6) = R(30);
    R(4) = 8;
    BL(0x8090C56Cu, hle_fn_80105060);
}

/* 0x8090C590: (empty) */
static void wp_nop1(GM_CTX) {
    return;
}

/* 0x8090C5A0: 1 */
static void wp_true(GM_CTX) {
    R(3) = 1;
}

/* 0x8090C5B0: probably a cut's jump set (the target, the angles) (by use) */
static void wp_cutSetJump(GM_CTX) {
    I2_FN(0x8090C5B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8090C5CCu, hle_fn_2_19B140);
    if (CMPS(R(3), 0) != 0) {
        R(6) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        NV_R(31, 0x80430000u);
        R(7) = 0x80940000u;
        R(3) = gm_u32(SE_P);
        R(5) = gm_u8(R(6) + 337);
        R(4) = 5;
        R(6) = gm_u8(R(6) + 338);
        LFS(1, F_0);
        BL(0x8090C5F8u, hle_fn_80105060);
        R(6) = gm_u32(R(30) + WP_MDL_MNG + PY_MDL_MNG_MDL);
        R(4) = 1;
        R(3) = gm_u32(R(31) - 23940);
        R(5) = gm_u8(R(6) + 337);
        R(6) = gm_u8(R(6) + 338);
        BL(0x8090C610u, hle_fn_80104FD0);
        R(3) = gm_u32(R(31) - 23940);
        R(5) = R(30) + 172;
        R(4) = 100;
        R(6) = 1;
        BL(0x8090C624u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        R(3) = 0x80940000u;
        LFS(2, R(30) + AC_POS + 4);
        LFS(0, F_100_8C8);
        R(3) = sp + 8;
        LFS(1, R(30) + AC_POS + 8);
        LFS(3, R(30) + AC_POS);
        FS(0, F(2) - F(0));
        STFS(sp + 20, 3);
        STFS(sp + 28, 1);
        STFS(sp + 24, 0);
        R(4) = gm_u32(R(30) + 576);
        BL(0x8090C654u, hle_fn_800FC2D0);
        NV_R(31, 0x80320000u);
        R(3) = R(30);
        NV_R(31, R(31) - 11364);
        R(4) = sp + 20;
        LFS(2, R(31) + 476);
        R(7) = sp + 8;
        LFS(1, R(31) + 24);
        LFS(0, R(31) + 480);
        FS(2, F(2) * F(1));
        R(5) = (int16_t)ld16(base, (R(31) + 464));
        FS(3, F(0) * F(1));
        R(6) = (int16_t)ld16(base, (R(31) + 472));
        LFS(1, R(31) + 468);
        BL(0x8090C68Cu, hle_fn_800F69F0);
        R(3) = R(30);
        R(4) = 12;
        R(5) = -1;
        BL(0x8090C69Cu, hle_fn_2_199840);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8090C6A8u, hle_fn_80100F90);
        R(3) = (int16_t)ld16(base, (R(31) + 536));
        R(0) = 0;
        gm_set_u32(R(30) + 704, R(3));
        gm_set_u32(R(30) + 756, R(0));
    }
}

/* 0x8090C6D0: probably a cut's star or pipe step (by use) */
static void wp_cutStarStep(GM_CTX) {
    I2_FN(0x8090C6D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x8090C6F0u, hle_fn_2_19B140);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 1);
        R(3) = R(31);
        return;
    }
    R(0) = gm_u32(R(30) + 756);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            BL(0x8090C764u, hle_fn_800F6AB0);
            LFS(1, R(30) + AC_POS + 4);
            LFS(0, R(30) + AC_LAST_POS + 4);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(31);
                return;
            }
            R(3) = 0x80320000u;
            R(0) = 2;
            R(3) = R(3) - 11364;
            R(3) = (int16_t)ld16(base, (R(3) + 538));
            gm_set_u32(R(30) + 704, R(3));
            gm_set_u32(R(30) + 756, R(0));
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
            BL(0x8090C7ACu, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                BL(0x8090C7BCu, hle_fn_2_19EDE0);
            }
            R(0) = 3;
            gm_set_u32(R(30) + 756, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            BL(0x8090C7CCu, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 4;
                gm_set_u32(R(30) + 756, R(0));
                R(3) = R(31);
                return;
            }
            R(3) = R(30);
            BL(0x8090C7E8u, hle_fn_2_19EDF0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(0) = 4;
            gm_set_u32(R(30) + 756, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            BL(0x8090C800u, hle_fn_801010B0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            R(0) = 5;
            gm_set_u32(R(30) + 756, R(0));
            R(3) = R(31);
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            R(3) = R(30);
            BL(0x8090C81Cu, hle_fn_800F6AB0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                return;
            }
            BL(0x8090C828u, hle_isPlayerStarMode__12daWmPlayer_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0x80430000u;
                R(5) = gm_u32(R(30) + WP_POINT);
                R(4) = gm_u32(WM_MAP_P);
                R(3) = sp + 28;
                BL(0x8090C844u, hle_fn_80100200);
                LFS(0, sp + 36);
                R(4) = R(30);
                LFS(1, sp + 32);
                R(3) = sp + 8;
                LFS(2, sp + 28);
                R(5) = sp + 16;
                STFS(sp + 16, 2);
                STFS(sp + 20, 1);
                STFS(sp + 24, 0);
                BL(0x8090C86Cu, hle_fn_80100DA0);
                R(3) = 0x80430000u;
                LFS(0, sp + 8);
                R(4) = gm_u32(D_80429C30);
                R(0) = 1;
                R(3) = 5;
                STFS(R(4) + 436, 0);
                LFS(0, sp + 12);
                STFS(R(4) + 440, 0);
                gm_set_u8(R(4) + 450, (uint8_t)R(0));
                BL(0x8090C894u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                R(3) = 60;
                BL(0x8090C89Cu, startFadeIn__8dFader_cFUs_800B0A20);
            }
            R(0) = 6;
            gm_set_u32(R(30) + 756, R(0));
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
    gm_set_u32(R(30) + 756, R(0));
    R(3) = R(31);
}

/* 0x8090C8D0: daWmPlayer_c's own virtual (vtable + 0x80, by use) */
static void wp_vf80(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(4) = 9;
        R(5) = -1;
        hle_fn_2_199840(ctx, base); return;
    }
    R(4) = 0;
    R(5) = -1;
    hle_fn_2_199840(ctx, base); return;
}

/* 0x8090C8F0: daWmPlayer_c's own virtual (vtable + 0x78, by use) */
static void wp_vf78(GM_CTX) {
    I2_FN(0x8090C8F0u);
    R(5) = 0;
    NV_R(31, R(4));
    R(4) = 16;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 668);
    R(0) = gm_u32(R(6) + 120);
    R(0) = rotl32(R(0), 28) & 0x1u;
    gm_set_u8(R(3) + 776, (uint8_t)R(0));
    R(3) = R(6);
    BL(0x8090C92Cu, hle_fn_4_56180);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8090C938u, hle_fn_800FDD40);
}

/* 0x8090C950: daWmPlayer_c's own virtual (vtable + 0x7C, by use) */
static void wp_vf7C(GM_CTX) {
    I2_FN(0x8090C950u);
    NV_R(30, R(3));
    BL(0x8090C96Cu, hle_fn_800FDD60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 668);
        R(4) = 16;
        R(5) = gm_u8(R(30) + 776);
        BL(0x8090C988u, hle_fn_4_56180);
    }
    R(3) = R(31);
}

/* 0x8090C9B0: wp_reached(this, target): dWmPath's ac_reached in the walk's direction (+ 572), then by the animation kind (+ 592) the height */
static void wp_reached(GM_CTX) {
    I2_FN(0x8090C9B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + WP_DIR);
    BL(0x8090C9D4u, hle_fn_800FDB30);
    R(0) = gm_u32(R(30) + WP_ANM_KIND);
    if (CMPS(R(0), 5) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(0), 6) == 0) {
        LFS(1, R(30) + AC_POS + 4);
        LFS(0, R(31) + 4);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 0;
        }
    }
}

/* 0x8090CA20: probably a cut's course by its point name (by use) */
static void wp_cutCourseName(GM_CTX) {
    I2_FN(0x8090CA20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(28, R(3));
    NV_R(27, gm_u32(WM_MAP_P));
    R(4) = gm_u32(R(3) + WP_POINT);
    R(3) = R(27);
    BL(0x8090CA4Cu, hle_fn_2_174FE0);
    if (CMPS(R(3), 0) < 0) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(28) + WP_POINT);
    R(4) = gm_u32(INFO_P);
    R(3) = R(27);
    gm_set_u32(R(4) + 68, R(0));
    R(0) = gm_u32(R(27) + 13192);
    R(4) = gm_u32(R(28) + WP_POINT);
    NV_R(31, R(0) & 0xFFu);
    BL(0x8090CA80u, hle_fn_2_174FE0);
    R(4) = 0x10000u;
    R(5) = gm_u32(R(27) + 13196);
    R(0) = R(4) + 25880;
    R(4) = gm_u32(R(28) + WP_POINT);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    NV_R(30, R(3) & 0xFFu);
    NV_R(29, 255);
    R(3) = R(27) + R(0);
    R(3) = R(3) + 13204;
    BL(0x8090CAA8u, hle_fn_800F56B0);
    R(4) = gm_u8(R(3) + 2);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 67);
    int skip_64 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 3);
        if (CMPS(R(0), 49) == 0) {
            NV_R(29, 255);
            skip_64 = 1;
        }
    }
    if (!skip_64) {
        R(0) = (int8_t)R(4);
        if (CMPS(R(0), 49) == 0) {
            R(3) = gm_u8(R(3) + 3);
            R(0) = R(3) - 48;
            R(0) = R(0) & 0xFFu;
            if (CMPU(R(0), 0x9u) <= 0) {
                NV_R(29, 255);
            }
        }
    }
    R(8) = gm_u32(R(28) + 668);
    R(5) = 0x80B90000u;
    R(7) = R(5) - 7384;
    R(3) = R(28);
    LFS(0, R(8) + 36);
    R(4) = R(31);
    STFS(D_80B8E328, 0);
    R(5) = R(30);
    R(6) = R(29);
    LFS(0, R(8) + 40);
    STFS(R(7) + 4, 0);
    LFS(0, R(8) + 44);
    STFS(R(7) + 8, 0);
    BL(0x8090CB24u, fn_2_19F670_8090CE20);
    R(11) = sp + 32;
}

/* 0x8090CB40: probably a cut's map entry (the table at 0x8093D8D0) (by use) */
static void wp_cutMapEntry(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = 0x80940000u;
    R(4) = gm_u32(R(4) - 24180);
    R(3) = R(3) - 10032;
    R(0) = gm_u32(R(4) + 13192);
    R(0) = rotl32(R(0), 2) & 0x3FCu;
    R(4) = gm_u32(R(3) + R(0));
    if (CMPS(R(4), 10) == 0) return;
    R(3) = 0x80430000u;
    R(0) = 3;
    R(6) = gm_u32(INFO_P);
    R(3) = R(4) & 0xFFu;
    R(4) = 0;
    R(5) = 0;
    gm_set_u32(R(6) + 880, R(0));
    hle_setNextWorldScene__9dScWMap_cFUcUcUc(ctx, base); return;
}

/* 0x8090CB84: (empty) */
static void wp_nop2(GM_CTX) {
    return;
}

/* 0x8090CB90: probably a cut's return to the map (the fader) (by use) */
static void wp_cutReturn(GM_CTX) {
    I2_FN(0x8090CB90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24180);
    NV_R(27, R(3));
    NV_R(29, gm_u32(INFO_P));
    R(4) = gm_u32(R(4) + 13192);
    R(0) = gm_u32(R(3) + WP_POINT);
    NV_R(28, R(4) & 0xFFu);
    gm_set_u32(R(29) + 68, R(0));
    R(4) = R(28);
    BL(0x8090CBD0u, fn_2_19F8F0_8090D0A0);
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    R(4) = gm_u8(WM_WORLD_NO);
    R(3) = R(29);
    R(5) = gm_u32(R(29) + 156);
    BL(0x8090CBE8u, hle_fn_800BBBB0);
    R(5) = gm_u32(R(3) + 0);
    R(0) = 0;
    R(4) = gm_u32(R(3) + 4);
    R(6) = sp + 8;
    gm_set_u32(sp + 12, R(4));
    R(4) = gm_u8(R(31) - 23987);
    gm_set_u32(sp + 8, R(5));
    R(7) = gm_u32(R(3) + 8);
    R(5) = gm_u32(R(3) + 12);
    R(3) = R(29);
    gm_set_u32(sp + 20, R(5));
    gm_set_u32(sp + 16, R(7));
    gm_set_u8(sp + 20, (uint8_t)R(0));
    R(5) = gm_u32(R(29) + 156);
    BL(0x8090CC24u, hle_fn_800BBB70);
    R(5) = R(30) & 0xFFu;
    gm_set_u32(R(29) + 88, R(5));
    R(8) = 0x80B90000u;
    R(3) = R(27);
    R(9) = gm_u32(R(27) + 668);
    R(7) = R(8) - 7384;
    R(4) = R(28);
    R(6) = 255;
    LFS(0, R(9) + 36);
    STFS(D_80B8E328, 0);
    LFS(0, R(9) + 40);
    STFS(R(7) + 4, 0);
    LFS(0, R(9) + 44);
    STFS(R(7) + 8, 0);
    BL(0x8090CC60u, fn_2_19F670_8090CE20);
    R(11) = sp + 48;
}

/* 0x8090CC80: probably a cut's fade out to the course: the screen position, the fader (by use) */
static void wp_cutFadeOut(GM_CTX) {
    I2_FN(0x8090CC80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(29, 0x80990000u);
    NV_R(28, gm_u32(WM_MAP_P));
    R(4) = 0x10000u;
    { uint32_t ea_ = R(29) - 29240; R(6) = ld32(base, ea_); R(29) = ea_; }
    NV_R(31, R(3));
    R(5) = gm_u32(R(28) + 13192);
    R(0) = R(4) + 25880;
    NV_R(27, -1);
    if (CMPS(R(6), R(5)) == 0) {
        R(3) = gm_u32(R(28) + 13196);
        R(4) = gm_u32(R(31) + 560);
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(28) + R(0);
        R(3) = R(3) + 13204;
        BL(0x8090CCD8u, hle_fn_800F56B0);
        R(4) = gm_u32(R(29) + 4);
        R(5) = 4;
        BL(0x8090CCE4u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) >= 0) {
        if (CMPU(R(27), 0x1u) < 0) {
            NV_R(29, 0x80430000u);
            NV_R(30, 1);
            R(5) = gm_u32(INFO_P);
            R(4) = R(31);
            R(3) = sp + 8;
            gm_set_u8(R(5) + 947, (uint8_t)R(30));
            BL(0x8090CD1Cu, hle_fn_80100D90);
            R(3) = 0x80430000u;
            LFS(0, sp + 8);
            R(4) = gm_u32(D_80429C30);
            R(3) = 5;
            STFS(R(4) + 436, 0);
            LFS(0, sp + 12);
            STFS(R(4) + 440, 0);
            gm_set_u8(R(4) + 450, (uint8_t)R(30));
            BL(0x8090CD40u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
            R(3) = 60;
            BL(0x8090CD48u, startFadeIn__8dFader_cFUs_800B0A20);
            NV_R(27, ((int32_t)R(27) * 36));
            NV_R(30, 0x80990000u);
            R(3) = R(28);
            NV_R(30, R(30) - 29240);
            R(4) = R(30) + R(27);
            R(4) = gm_u32(R(4) + 20);
            BL(0x8090CD64u, hle_fn_801002C0);
            R(5) = gm_u32(R(29) - 24708);
            R(4) = 0x80940000u;
            LFS(0, F_1000);
            R(6) = 0x80B90000u;
            gm_set_u32(R(5) + 68, R(3));
            R(7) = R(30) + R(27);
            R(5) = R(6) - 7384;
            R(4) = gm_u32(R(29) - 24708);
            gm_set_u32(R(4) + 72, R(3));
            LFS(3, R(7) + 24);
            LFS(2, R(7) + 28);
            LFS(1, R(7) + 32);
            STFS(D_80B8E328, 3);
            STFS(R(5) + 4, 2);
            STFS(R(5) + 8, 1);
            R(3) = gm_u32(R(31) + 388);
            for (;;) {
                if (CMPS(R(3), 0) == 0) break;
                GM_LOOP();
                LFS(2, R(3) + 176);
                LFS(1, R(3) + 180);
                LFS(3, R(3) + 172);
                FS(4, F(2) - F(0));
                STFS(sp + 16, 3);
                STFS(R(3) + 176, 4);
                R(3) = gm_u32(R(3) + 388);
                STFS(sp + 20, 2);
                STFS(sp + 24, 1);
            }
            R(4) = 0x80990000u;
            R(3) = R(31);
            R(4) = R(4) - 29240;
            R(6) = R(4) + R(27);
            R(4) = gm_u32(R(6) + 8);
            R(5) = gm_u32(R(6) + 12);
            R(0) = gm_u32(R(6) + 16);
            R(4) = R(4) & 0xFFu;
            R(5) = R(5) & 0xFFu;
            R(6) = R(0) & 0xFFu;
            BL(0x8090CE00u, fn_2_19F670_8090CE20);
            R(11) = sp + 64;
            return;
        }
    }
    R(3) = 0;
    R(11) = sp + 64;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void wp_selftest(GM_CTX);   /* (below: RT_GM_SELFTEST=wmplayer2) */
GM_HLE_VOID(fn_2_195020, A(0), WP_SIZE) { wp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1950F0, A(0), WP_SIZE) { wp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1951C0, A(0), WP_SIZE) { wp_create(GM_PASS); }
GM_HLE_VOID(fn_2_195240, A(0), WP_SIZE) { wp_selftest(GM_PASS); wp_execute(GM_PASS); }
GM_HLE_INT (fn_2_195320, A(0), WP_SIZE) { wp_draw(GM_PASS); }
GM_HLE_INT (fn_2_195390, A(0), WP_SIZE) { wp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1953A0, A(0), WP_SIZE) { wp_createModel(GM_PASS); }
GM_HLE_VOID(fn_2_195430, A(0), WP_SIZE) { wp_createSubPlayers(GM_PASS); }
GM_HLE_VOID(fn_2_1954B0, A(0), WP_SIZE) { wp_placeSubPlayers(GM_PASS); }
GM_HLE_VOID(fn_2_195500, A(0), WP_SIZE) { wp_updateEntries(GM_PASS); }
GM_HLE_VOID(fn_2_195690, A(0), WP_SIZE) { wp_setSubPlayerOn(GM_PASS); }
GM_HLE_VOID(fn_2_195730, A(0), WP_SIZE) { wp_subPlayerOf(GM_PASS); }
GM_HLE_VOID(fn_2_195800, A(0), WP_SIZE) { wp_updateCharacters(GM_PASS); }
GM_HLE_VOID(fn_2_195900, A(0), WP_SIZE) { wp_scaleByCut(GM_PASS); }
GM_HLE_VOID(fn_2_195980, A(0), WP_SIZE) { wp_procStep(GM_PASS); }
GM_HLE_VOID(fn_2_195B20, A(0), WP_SIZE) { wp_calcModel(GM_PASS); }
GM_HLE_VOID(fn_2_195BE0, A(0), WP_SIZE) { wp_createPath(GM_PASS); }
GM_HLE_VOID(fn_2_195EC0, A(0), WP_SIZE) { wp_buildRoute(GM_PASS); }
GM_HLE_VOID(fn_2_196060, A(0), WP_SIZE) { wp_buildRouteTo(GM_PASS); }
GM_HLE_VOID(fn_2_196190, A(0), WP_SIZE) { wp_initPoint(GM_PASS); }
GM_HLE_VOID(fn_2_196730, A(0), WP_SIZE) { wp_startByEntry(GM_PASS); }
GM_HLE_VOID(fn_2_1968F0, A(0), WP_SIZE) { wp_toWait(GM_PASS); }
GM_HLE_VOID(fn_2_196980, A(0), WP_SIZE) { proc_0(GM_PASS); }
GM_HLE_VOID(fn_2_196BD0, A(0), WP_SIZE) { wp_setIdleKind(GM_PASS); }
GM_HLE_VOID(fn_2_196CA0, A(0), WP_SIZE) { wp_waitAtPoint(GM_PASS); }
GM_HLE_VOID(fn_2_196F80, A(0), WP_SIZE) { wp_calcAngle(GM_PASS); }
GM_HLE_VOID(fn_2_197000, A(0), WP_SIZE) { proc_1(GM_PASS); }
GM_HLE_VOID(fn_2_197060, A(0), WP_SIZE) { wp_nop3(GM_PASS); }
GM_HLE_VOID(fn_2_197070, A(0), WP_SIZE) { wp_faceLink(GM_PASS); }
GM_HLE_VOID(fn_2_197180, A(0), WP_SIZE) { proc_6(GM_PASS); }
GM_HLE_VOID(fn_2_1971B8, A(0), WP_SIZE) { wp_nop4(GM_PASS); }
GM_HLE_INT (fn_2_1971C0, A(0), WP_SIZE) { wp_walkAnmKind(GM_PASS); }
GM_HLE_VOID(fn_2_197210, A(0), WP_SIZE) { wp_padDir0(GM_PASS); }
GM_HLE_VOID(fn_2_197360, A(0), WP_SIZE) { wp_padDir1(GM_PASS); }
GM_HLE_VOID(fn_2_1974C0, A(0), WP_SIZE) { wp_padDir2(GM_PASS); }
GM_HLE_VOID(fn_2_1975E0, A(0), WP_SIZE) { wp_padDir3(GM_PASS); }
GM_HLE_VOID(fn_2_1976F0, A(0), WP_SIZE) { wp_startProc2(GM_PASS); }
GM_HLE_VOID(fn_2_197840, A(0), WP_SIZE) { proc_2(GM_PASS); }
GM_HLE_VOID(fn_2_197C10, A(0), WP_SIZE) { wp_arrive(GM_PASS); }
GM_HLE_VOID(fn_2_197FD0, A(0), WP_SIZE) { wp_landing(GM_PASS); }
GM_HLE_VOID(fn_2_198180, A(0), WP_SIZE) { wp_setWalkState5(GM_PASS); }
GM_HLE_VOID(fn_2_198190, A(0), WP_SIZE) { proc_5(GM_PASS); }
GM_HLE_VOID(fn_2_1981F0, A(0), WP_SIZE) { wp_setWalkState3(GM_PASS); }
GM_HLE_VOID(fn_2_198210, A(0), WP_SIZE) { proc_3(GM_PASS); }
GM_HLE_VOID(fn_2_198250, A(0), WP_SIZE) { wp_setWalkState10(GM_PASS); }
GM_HLE_VOID(fn_2_198260, A(0), WP_SIZE) { proc_10(GM_PASS); }
GM_HLE_VOID(fn_2_1982F0, A(0), WP_SIZE) { wp_setWalkState11(GM_PASS); }
GM_HLE_VOID(fn_2_198300, A(0), WP_SIZE) { proc_11(GM_PASS); }
GM_HLE_VOID(fn_2_1983D0, A(0), WP_SIZE) { wp_setWalkState4(GM_PASS); }
GM_HLE_VOID(fn_2_1983E0, A(0), WP_SIZE) { proc_4(GM_PASS); }
GM_HLE_VOID(fn_2_1983F0, A(0), WP_SIZE) { wp_pipeIn(GM_PASS); }
GM_HLE_VOID(fn_2_1984A0, A(0), WP_SIZE) { proc_7(GM_PASS); }
GM_HLE_VOID(fn_2_198590, A(0), WP_SIZE) { wp_pipeStart(GM_PASS); }
GM_HLE_VOID(fn_2_198650, A(0), WP_SIZE) { proc_8(GM_PASS); }
GM_HLE_VOID(fn_2_1986C0, A(0), WP_SIZE) { wp_pipeOut(GM_PASS); }
GM_HLE_VOID(fn_2_198840, A(0), WP_SIZE) { proc_9(GM_PASS); }
GM_HLE_INT (fn_2_1989F0, A(0), WP_SIZE) { wp_tryWalk(GM_PASS); }
GM_HLE_VOID(fn_2_198B10, A(0), WP_SIZE) { wp_setDirToNext(GM_PASS); }
GM_HLE_VOID(fn_2_198BA0, A(0), WP_SIZE) { wp_turnToTarget(GM_PASS); }
GM_HLE_VOID(fn_2_198BF0, A(0), WP_SIZE) { wp_setTargetAngle(GM_PASS); }
GM_HLE_VOID(fn_2_198C20, A(0), WP_SIZE) { wp_walkKindOf(GM_PASS); }
GM_HLE_VOID(fn_2_198D00, A(0), WP_SIZE) { wp_setWalkSpeed(GM_PASS); }
GM_HLE_INT (fn_2_198DF0, A(0), WP_SIZE) { wp_setWalkAnm(GM_PASS); }
GM_HLE_VOID(fn_2_1990E0, A(0), WP_SIZE) { wp_beginWalk(GM_PASS); }
GM_HLE_VOID(fn_2_199220, A(0), WP_SIZE) { wp_nextAuto(GM_PASS); }
GM_HLE_VOID(fn_2_199480, A(0), WP_SIZE) { wp_curPointCourse(GM_PASS); }
GM_HLE_INT (fn_2_1994A0, A(0), WP_SIZE) { wp_lastCourse(GM_PASS); }
GM_HLE_VOID(fn_2_1994C0, A(0), WP_SIZE) { wp_chooseLink(GM_PASS); }
GM_HLE_INT (fn_2_199630, A(0), WP_SIZE) { wp_checkPoint(GM_PASS); }
GM_HLE_INT (fn_2_199740, A(0), WP_SIZE) { wp_pointLetter(GM_PASS); }
GM_HLE_VOID(fn_2_199840, A(0), WP_SIZE) { wp_setAnm(GM_PASS); }
GM_HLE_VOID(fn_2_1998AC, A(0), WP_SIZE) { wp_nop5(GM_PASS); }
GM_HLE_VOID(fn_2_1998B0, A(0), WP_SIZE) { wp_setSubAnmRate(GM_PASS); }
GM_HLE_INT (fn_2_199930, A(0), WP_SIZE) { wp_neighbourOf(GM_PASS); }
GM_HLE_VOID(fn_2_1999E0, A(0), WP_SIZE) { wp_canPass(GM_PASS); }
GM_HLE_INT (fn_2_199B00, A(0), WP_SIZE) { wp_pressSwitch(GM_PASS); }
GM_HLE_INT (fn_2_199B70, A(0), WP_SIZE) { wp_nextHasFlag800(GM_PASS); }
GM_HLE_INT (fn_2_199BF0, A(0), WP_SIZE) { wp_curHasFlag4000(GM_PASS); }
GM_HLE_VOID(fn_2_199C50, A(0), WP_SIZE) { wp_nextSlopeY(GM_PASS); }
GM_HLE_INT (fn_2_199C70, A(0), WP_SIZE) { wp_slopeY(GM_PASS); }
GM_HLE_INT (fn_2_199D90, A(0), WP_SIZE) { wp_curHasFlag400(GM_PASS); }
GM_HLE_VOID(fn_2_199DF0, A(0), WP_SIZE) { wp_initCourse(GM_PASS); }
GM_HLE_VOID(fn_2_199F20, A(0), WP_SIZE) { wp_courseByEntry(GM_PASS); }
GM_HLE_VOID(fn_2_19A1F0, A(0), WP_SIZE) { wp_mdlPos(GM_PASS); }
GM_HLE_VOID(fn_2_19A210, A(0), WP_SIZE) { wp_mdlPos2(GM_PASS); }
GM_HLE_INT (fn_2_19A230, A(0), WP_SIZE) { wp_atStart(GM_PASS); }
GM_HLE_INT (fn_2_19A2C0, A(0), WP_SIZE) { wp_moved(GM_PASS); }
GM_HLE_INT (fn_2_19A390, A(0), WP_SIZE) { wp_pointKind(GM_PASS); }
GM_HLE_INT (fn_2_19A4B0, A(0), WP_SIZE) { wp_linkOpen(GM_PASS); }
GM_HLE_INT (fn_2_19A570, A(0), WP_SIZE) { wp_worldEnd(GM_PASS); }
GM_HLE_INT (fn_2_19A630, A(0), WP_SIZE) { wp_cutAllows(GM_PASS); }
GM_HLE_INT (fn_2_19A6B0, A(0), WP_SIZE) { wp_stopsAt(GM_PASS); }
GM_HLE_VOID(fn_2_19A750, A(0), WP_SIZE) { wp_pickNext(GM_PASS); }
GM_HLE_VOID(fn_2_19A810, A(0), WP_SIZE) { wp_pickByPad(GM_PASS); }
GM_HLE_VOID(fn_2_19AB40, A(0), WP_SIZE) { wp_pickByRoute(GM_PASS); }
GM_HLE_VOID(fn_2_19ACE0, A(0), WP_SIZE) { wp_pickBack(GM_PASS); }
GM_HLE_INT (fn_2_19AE40, A(0), WP_SIZE) { wp_flagKind(GM_PASS); }
GM_HLE_VOID(fn_2_19AE90, A(0), WP_SIZE) { wp_walkTarget(GM_PASS); }
GM_HLE_VOID(fn_2_19AF40, A(0), WP_SIZE) { wp_groundY(GM_PASS); }
GM_HLE_INT (fn_2_19AFA0, A(0), WP_SIZE) { wp_flagTest(GM_PASS); }
GM_HLE_VOID(fn_2_19AFF0, A(0), WP_SIZE) { wp_isCutPlaying(GM_PASS); }
GM_HLE_INT (fn_2_19B000, A(0), WP_SIZE) { wp_allWalkDone(GM_PASS); }
GM_HLE_INT (fn_2_19B040, A(0), WP_SIZE) { wp_playersDone(GM_PASS); }
GM_HLE_VOID(fn_2_19B0A0, A(0), WP_SIZE) { wp_anmDone(GM_PASS); }
GM_HLE_INT (fn_2_19B0B0, A(0), WP_SIZE) { wp_isEntryMode1(GM_PASS); }
GM_HLE_INT (fn_2_19B120, A(0), WP_SIZE) { wp_isInfoMode3(GM_PASS); }
GM_HLE_VOID(fn_2_19B140, A(0), WP_SIZE) { wp_enemyAt(GM_PASS); }
GM_HLE_VOID(fn_2_19B1E0, A(0), WP_SIZE) { wp_startPoint(GM_PASS); }
GM_HLE_VOID(fn_2_19B2D0, A(0), WP_SIZE) { wp_placeAtStart(GM_PASS); }
GM_HLE_VOID(fn_2_19B490, A(0), WP_SIZE) { wp_placeAtW1X0(GM_PASS); }
GM_HLE_INT (fn_2_19B540, A(0), WP_SIZE) { wp_curHasFlag400b(GM_PASS); }
GM_HLE_INT (fn_2_19B5E0, A(0), WP_SIZE) { wp_isInfoMode2(GM_PASS); }
GM_HLE_INT (fn_2_19B600, A(0), WP_SIZE) { wp_isF001(GM_PASS); }
GM_HLE_VOID(fn_2_19B6A0, A(0), WP_SIZE) { wp_routeDist(GM_PASS); }
GM_HLE_INT (fn_2_19B8E0, A(0), WP_SIZE) { wp_enemyNear(GM_PASS); }
GM_HLE_INT (fn_2_19B9A0, A(0), WP_SIZE) { wp_findEnemy(GM_PASS); }
GM_HLE_VOID(fn_2_19BA40, A(0), WP_SIZE) { wp_pointPos(GM_PASS); }
GM_HLE_VOID(fn_2_19BAF0, A(0), WP_SIZE) { wp_turnToward(GM_PASS); }
GM_HLE_VOID(fn_2_19BBC0, A(0), WP_SIZE) { wp_allWait(GM_PASS); }
GM_HLE_VOID(fn_2_19BC20, A(0), WP_SIZE) { wp_leadAnmDone(GM_PASS); }
GM_HLE_VOID(fn_2_19BC30, A(0), WP_SIZE) { wp_keepPlayerMode(GM_PASS); }
GM_HLE_INT (fn_2_19BCD0, A(0), WP_SIZE) { wp_updateStar(GM_PASS); }
GM_HLE_VOID(fn_2_19BD60, A(0), WP_SIZE) { wp_resetCamera(GM_PASS); }
GM_HLE_VOID(fn_2_19BDE0, A(0), WP_SIZE) { wp_cameraTarget(GM_PASS); }
GM_HLE_VOID(fn_2_19C030, A(0), WP_SIZE) { wp_cutWait(GM_PASS); }
GM_HLE_VOID(fn_2_19C110, A(0), WP_SIZE) { wp_cutPointPos(GM_PASS); }
GM_HLE_VOID(fn_2_19C1A0, A(0), WP_SIZE) { wp_processCutsceneCommand(GM_PASS); }
GM_HLE_VOID(fn_2_19C210, A(0), WP_SIZE) { cs_begin(GM_PASS); }
GM_HLE_VOID(fn_2_19D2A0, A(0), WP_SIZE) { cs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_19DF10, A(0), WP_SIZE) { wp_cutJumpToObj(GM_PASS); }
GM_HLE_INT (fn_2_19E0C0, A(0), WP_SIZE) { wp_cutCourseIn(GM_PASS); }
GM_HLE_VOID(fn_2_19E1F0, A(0), WP_SIZE) { wp_cutPipe(GM_PASS); }
GM_HLE_VOID(fn_2_19E3C0, A(0), WP_SIZE) { wp_cutJumpStep(GM_PASS); }
GM_HLE_VOID(fn_2_19E430, A(0), WP_SIZE) { wp_cutStarJump(GM_PASS); }
GM_HLE_VOID(fn_2_19E560, A(0), WP_SIZE) { wp_cutJumpOnto(GM_PASS); }
GM_HLE_VOID(fn_2_19E690, A(0), WP_SIZE) { wp_vf70(GM_PASS); }
GM_HLE_INT (fn_2_19E9C0, A(0), WP_SIZE) { wp_vf74(GM_PASS); }
GM_HLE_VOID(fn_2_19EB20, A(0), WP_SIZE) { wp_cutFace(GM_PASS); }
GM_HLE_VOID(fn_2_19EC00, A(0), WP_SIZE) { wp_cutWorld9(GM_PASS); }
GM_HLE_VOID(fn_2_19ECB0, A(0), WP_SIZE) { wp_cutSound(GM_PASS); }
GM_HLE_VOID(fn_2_19ED50, A(0), WP_SIZE) { wp_landEffect(GM_PASS); }
GM_HLE_VOID(fn_2_19EDE0, A(0), WP_SIZE) { wp_nop1(GM_PASS); }
GM_HLE_INT (fn_2_19EDF0, A(0), WP_SIZE) { wp_true(GM_PASS); }
GM_HLE_VOID(fn_2_19EE00, A(0), WP_SIZE) { wp_cutSetJump(GM_PASS); }
GM_HLE_INT (fn_2_19EF20, A(0), WP_SIZE) { wp_cutStarStep(GM_PASS); }
GM_HLE_VOID(fn_2_19F120, A(0), WP_SIZE) { wp_vf80(GM_PASS); }
GM_HLE_VOID(fn_2_19F140, A(0), WP_SIZE) { wp_vf78(GM_PASS); }
GM_HLE_INT (fn_2_19F1A0, A(0), WP_SIZE) { wp_vf7C(GM_PASS); }
GM_HLE_INT (fn_2_19F200, A(0), WP_SIZE) { wp_reached(GM_PASS); }
GM_HLE_VOID(fn_2_19F270, A(0), WP_SIZE) { wp_cutCourseName(GM_PASS); }
GM_HLE_VOID(fn_2_19F390, A(0), WP_SIZE) { wp_cutMapEntry(GM_PASS); }
GM_HLE_VOID(fn_2_19F3D4, A(0), WP_SIZE) { wp_nop2(GM_PASS); }
GM_HLE_VOID(fn_2_19F3E0, A(0), WP_SIZE) { wp_cutReturn(GM_PASS); }
GM_HLE_VOID(fn_2_19F4D0, A(0), WP_SIZE) { wp_cutFadeOut(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmplayer2)
   The functions that work on the object alone (the walk kind, the facing / angle fields, the
   proc-state setters, the flags' tests, the model-manager positions through a scratch second
   object, the arrival on a direction) over a scratch daWmPlayer_c with random contents; run once
   from execute's first call (on the world map). Not here: what needs the live models, the map's
   point data in the scratch object's pointers, wp_setAnm (a virtual call on the model), the
   cutscene commands, the procs (the A/B and the
   register verify cover what the inputs reach). */
#define WP_SCRATCH          0x80380000u
#define WP_SCRATCH_LEN      0x400
#define WP_S_OTHER          (WP_SCRATCH + WP_SIZE)          /* (a second object: + 668 -> its model manager) */
#define WP_S_MDL            (WP_S_OTHER + 0x40)
#define WP_S_VEC            (WP_SCRATCH + WP_SCRATCH_LEN - 0x10)
#define WP_STATIC_TABLE     0x809A0DE0u                     /* (wp_19bc30 writes its four words) */
static const gm_test_t wp_tests[] = {
    GM_TEST(fn_2_196F80, 0, ""), GM_TEST(fn_2_1971C0, 0, ""), GM_TEST(fn_2_198180, 0, ""),
    GM_TEST(fn_2_1981F0, 0, ""), GM_TEST(fn_2_198250, 0, ""), GM_TEST(fn_2_1982F0, 0, ""),
    GM_TEST(fn_2_1983D0, 0, ""), GM_TEST(fn_2_1983E0, 0, ""), GM_TEST(fn_2_198BF0, 0, "j"),
    GM_TEST(fn_2_198BA0, 0, "j"), GM_TEST(fn_2_19A1F0, 0, "!OQ"),
    GM_TEST(fn_2_19A210, 0, "!OQ"), GM_TEST(fn_2_19AE40, 0, ""), GM_TEST(fn_2_19AFA0, 0, ""),
    GM_TEST(fn_2_19B120, 0, "!"), GM_TEST(fn_2_19B5E0, 0, "!"), GM_TEST(fn_2_19BC30, 0, ""),
    GM_TEST(fn_2_19EDE0, 0, ""), GM_TEST(fn_2_19EDF0, 0, ""), GM_TEST(fn_2_19F3D4, 0, ""),
    GM_TEST(fn_2_197060, 0, ""), GM_TEST(fn_2_1971B8, 0, ""), GM_TEST(fn_2_1998AC, 0, ""),
    GM_TEST(fn_2_195390, 0, ""), GM_TEST(fn_2_19F200, 0, "V"),
};
static void wp_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < WP_SCRATCH_LEN; a += 4) gm_set_u32(WP_SCRATCH + a, gm_rand() & gm_rand());
    for (uint32_t a = AC_POS; a < AC_POS + 12; a += 4) gm_set_f32(WP_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    for (uint32_t a = 0; a < 0x10; a += 4) gm_set_f32(WP_S_VEC + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    for (uint32_t a = 0; a < 0x20; a += 4) gm_set_f32(WP_S_MDL + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    gm_set_u32(WP_S_OTHER + 668, WP_S_MDL);
    gm_set_u32(WP_SCRATCH + 572, gm_rand() % 7);                 /* (the direction) */
    gm_set_u32(WP_SCRATCH + 592, gm_rand() % 9);
    gm_set_u32(WP_SCRATCH + 648, gm_rand() % 5);
}
static uint32_t wp_arg(char k) {
    if (k == 'j') return gm_rand() % 8;
    if (k == 'n') return (uint32_t)((int32_t)(gm_rand() % 5) - 1);
    if (k == 'O') return WP_S_VEC;
    if (k == 'Q') return WP_S_OTHER;
    if (k == 'V') return WP_S_VEC;
    return 0xDEADBEEFu;
}
static void wp_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("wmplayer2")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { WP_SCRATCH, WP_SCRATCH_LEN, WP_STATIC_TABLE, 16 };
    const gm_selftest_t t = { "wmplayer2", wp_tests, (int)(sizeof wp_tests / sizeof *wp_tests), 300, r, 2, wp_randomize, wp_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
