/* gm_wm_player.c - daWmPlayer_c's DOL functions (the world map's player; 0x80100900-0x80101598,
 * its unit, with fn_80101580 its static destroy): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-dol-actors.md). The rest of daWmPlayer_c is in a REL.
 * The functions were in gm_wmc_worldmap.c (the transliteration) or recompiled only, and moved here.
 *
 * daWmPlayer_c (ms_instance): the players as a list (+ 388 the next), on (+ 292), walking (+ 396),
 * the point (+ 464: the model data, + 556 / + 560 the points), the sound (+ 760). Names from
 * NSMBW-Decomp where they exist (checkWalkPlayers, isPlayerStarMode, setEnemyDieByStar), otherwise
 * "(by use)".
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WM_WORLD_NO         0x8042A24Du /* dScWMap_c::m_WorldNo (r13 - 21555) */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance (r13 - 21748) */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance (r13 - 21728) */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance (r13 - 21508) */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance (r13 - 21524) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (r13 - 22276) */
#define REMOCON_P           0x8042A028u /* dRemoconMng_c::m_instance (r13 - 22104) */
#define STAGE_P             0x8042A1C8u /* dScStage_c::m_instance (r13 - 21688) */
#define WM_MAP_CUR          13196
#define WM_MAP_CSV          13204
#define PL_NEXT             388
#define PL_ON               292
#define PL_WALK             396
#define PL_SOUND            760
#define PL_SE_POS           0x8042A19Eu /* (r13 - 21730) */
#define PL_TABLE            0x8031D39Cu /* (by use: the static tables, set once) */
/* the unit's static object */
#define PL_STATIC           0x8031D378u
#define PL_STATIC_P         0x8042A198u /* (r13 - 21736) */
#define PL_ONCE             0x8042A1A4u /* u8 (r13 - 21724) */
/* the constants (r2), addresses and fields the bodies use */
#define D_I2F               0x8042D0E8u /* (r2 - 24472) the int-to-float double, 0x43300000_80000000 */
#define F_0                 0x8042D0E4u /* 0f (r2 - 24476) */
#define F_0_5               0x8042D0CCu /* 0.5f (r2 - 24500) */
#define F_0_8               0x8042D0C4u /* 0.8f (r2 - 24508) */
#define F_1                 0x8042D0C8u /* 1f (r2 - 24504) */
#define F_10                0x8042D0D8u /* 10f (r2 - 24488) */
#define F_15                0x8042D100u /* 15f (r2 - 24448) */
#define F_16                0x8042D0D0u /* 16f (r2 - 24496) */
#define F_2160              0x8042D0F4u /* 2160f (r2 - 24460) */
#define F_30                0x8042D0DCu /* 30f (r2 - 24484) */
#define F_36                0x8042D0D4u /* 36f (r2 - 24492) */
#define F_50                0x8042D0F0u /* 50f (r2 - 24464) */
#define F_600               0x8042D104u /* 600f (r2 - 24444) */
#define F_M1                0x8042D0E0u /* -1f (r2 - 24480) */
#define F_M30               0x8042D0F8u /* -30f (r2 - 24456) */
#define F_M478              0x8042D0FCu /* -478f (r2 - 24452) */
#define F_M600              0x8042D108u /* -600f (r2 - 24440) */
#define INFO_COURSE_KIND    84          /* (dInfo_c, by use) */
#define INFO_PLAYER_MODE    900         /* s32 [4] (dInfo_c, by use: 3 in the game) */
#define JT_ANM_OF_POINT     0x8031D790u /* the switch's jump table (24 cases) */
#define JT_ROUTE_ANM        0x8031D824u /* the switch's jump table (27 cases) */
#define MD_POINT_KIND       338
#define MD_WORLD            337         /* (the player's model data, by use) */
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
#define PAD_CORE            0x80377C88u /* mPad::g_core */
#define PL_756              756         /* (by use) */
#define PL_MDL              464         /* (the model data, by use) */
#define PL_POINT            556
#define PL_POINT_NEXT       560
#define PL_STATE            772         /* (by use) */
#define PL_STATIC_DTOR      0x80101580u
#define PL_STATIC_REC       0x80373D40u
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] (by character; - 32: mPlayerType[4]) */
#define PY_PLAYER_TYPE_LO   20064       /* (0x80350000 + : daPyMng_c::mPlayerType[0]) */
#define RB_KIND             626
#define RB_LEN              624
#define RB_RATE             620         /* (PL_TABLE + 8 x kind: the rumble) */
#define RC_ON               85          /* (a remote, by use) */
#define WM_CSV_SIZE_LO      25880       /* (0x10000 + 25880 = 91,416: a map's dCsvData_c) */

/* 0x80100900: daWmPlayer_c::checkWalkPlayers: whether a player (the list from ms_instance, + 388) is on (+ 292) and walking (+ 396) */
static void pl_checkWalkPlayers(GM_CTX) {
    R(3) = gm_u32(WM_PLAYER_P);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + PL_ON);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + PL_WALK);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(3) = gm_u32(R(3) + PL_NEXT);
    }
    R(3) = 0;
}

/* 0x80100940: the players after the first that are on */
static void pl_countPlayers(GM_CTX) {
    R(4) = gm_u32(WM_PLAYER_P);
    R(3) = 0;
    R(4) = gm_u32(R(4) + PL_NEXT);
    for (;;) {
        if (CMPS(R(4), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(4) + PL_ON);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 1;
        }
        R(4) = gm_u32(R(4) + PL_NEXT);
    }
}

/* 0x80100970: a point type -> an animation (by use: the switch at 0x8031D790) */
static void pl_anmOfPoint(GM_CTX) {
    /* (a switch through the jump table at 0x8031D790: CTR = the case's address) */
    static const uint8_t res[24] = { 47, 2, 2, 47, 47, 47, 10, 2, 8, 47, 47, 47, 47, 47, 47, 3, 4, 5, 8, 6, 7, 47, 47, 9 };
    if (CMPU(R(3), 23) > 0) { R(3) = 47; return; }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = JT_ANM_OF_POINT;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    R(3) = res[R(3)];
}

/* 0x80100A00: a walk kind -> its speed (f1) */
static void pl_speedOf(GM_CTX) {
    R(0) = R(3) - 4;
    if (CMPU(R(0), 0x2u) > 0) {
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(3), 3) == 0) {
                    LFS(1, F_0_5);
                    return;
                }
                LFS(1, F_1);
                return;
            }
            LFS(1, F_0_8);
            return;
        }
    }
    LFS(1, F_1);
}

/* 0x80100A50: a kind -> a name (by use) */
static void pl_nameOf(GM_CTX) {
    R(0) = R(3) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(4) = PL_STATIC;
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(4) + 1176;
        return;
    }
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = R(4) + 1160;
            return;
        }
        R(3) = R(13) - 26640;
        return;
    }
    R(3) = R(4) + 1144;
}

/* 0x80100AA0: pl_pointAnm(point): 47 with the 0x1000000 flag, otherwise whether it has 0x800000 */
static void pl_pointAnm(GM_CTX) {
    I2_FN(0x80100AA0u);
    R(5) = 0x1000000u;
    NV_R(31, 0x10000u);
    R(0) = R(31) + WM_CSV_SIZE_LO;
    NV_R(29, R(3));
    R(4) = R(29);
    NV_R(30, gm_u32(WM_MAP_P));
    R(3) = gm_u32(R(30) + WM_MAP_CUR);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(30) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    BL(0x80100AE4u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 47;
    } else {
        R(3) = gm_u32(R(30) + WM_MAP_CUR);
        R(0) = R(31) + WM_CSV_SIZE_LO;
        R(4) = R(29);
        R(5) = 0x800000u;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(30) + R(0);
        R(3) = R(3) + WM_MAP_CSV;
        BL(0x80100B14u, hle_fn_800F57A0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    }
}

/* 0x80100B40: pl_pointWait(point): the wait (by use): 5 with other players on, 4 on a course of type 1 - 3 / 8, otherwise 6 */
static void pl_pointWait(GM_CTX) {
    I2_FN(0x80100B40u);
    NV_R(31, R(3));
    BL(0x80100B58u, hle_fn_80100940);
    if (CMPS(R(3), 0) > 0) {
        R(3) = 5;
        return;
    }
    R(5) = gm_u32(WM_MAP_P);
    R(3) = 0x10000u;
    R(0) = R(3) + WM_CSV_SIZE_LO;
    R(4) = R(31);
    R(3) = gm_u32(R(5) + WM_MAP_CUR);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(5) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    BL(0x80100B8Cu, hle_fn_800F56B0);
    BL(0x80100B90u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
    BL(0x80100B94u, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    R(0) = R(3) - 1;
    if (CMPU(R(0), 0x2u) > 0) {
        if (CMPS(R(3), 8) != 0) {
            R(3) = 4;
            return;
        }
    }
    R(3) = 6;
}

/* 0x80100BD0: a route action -> an animation (by use: the switch at 0x8031D824; some only for r4 == 2) */
static void pl_routeAnm(GM_CTX) {
    /* (a switch through the jump table at 0x8031D824: CTR = the case's address); 0: by r4 */
    static const uint8_t res[27] = { 121, 121, 16, 26, 121, 121, 9, 0, 0, 121, 121, 121, 121, 121, 0,
                                     19, 20, 21, 18, 23, 22, 26, 26, 16, 27, 25, 17 };
    if (CMPU(R(3), 26) > 0) { R(3) = 121; return; }
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = JT_ROUTE_ANM;
    R(5) = gm_u32(R(5) + R(0));
    ctx->ctr = R(5);
    const uint32_t i = R(3);
    if (res[i]) { R(3) = res[i]; return; }
    const int eq = CMPS(R(4), 2) == 0;          /* (cases 7, 8, 14: only when r4 is 2) */
    R(3) = 121;
    if (eq) R(3) = i == 7 ? 21 : 18;
}

/* 0x80100CA0: pl_isFaceFront(action, ?, f1, f2): whether the direction (f1, f2) is in the band of the action (by use) */
static void pl_isFaceFront(GM_CTX) {
    I2_FN(0x80100CA0u);
    const int eq24 = CMPS(R(3), 24) == 0;
    NV_R(31, 0);
    NV_R(30, R(4));
    if (eq24 || CMPS(R(3), 25) == 0 || CMPS(R(3), 3) == 0 || (R(0) = R(3) - 21, CMPU(R(0), 1) <= 0)) {
        NV_R(31, 0);
        if (wm_fband(GM_PASS, F_16) || wm_fband(GM_PASS, F_36)) R(31) = 1;
    }
    if (CMPS(R(3), 6) == 0) {
        NV_R(31, 0);
        if (wm_fband(GM_PASS, F_10) || wm_fband(GM_PASS, F_30)) R(31) = 1;
    }
    BL(0x80100D5Cu, hle_fn_80100F70);
    if (CMPS(R(3), 0) != 0 && CMPS(R(30), 2) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
}

/* 0x80100D90: pl_screenPos(out, player): pl_screenPosOf its position */
static void pl_screenPos(GM_CTX) {
    R(5) = R(4) + 172;
    hle_fn_80100DA0(ctx, base); return;
}

/* 0x80100DA0: pl_screenPosOf(out, player, pos): the position on the screen (dWmLib), kept inside the map's view */
static void pl_screenPosOf(GM_CTX) {
    I2_FN(0x80100DA0u);
    gptr sp = gm_frame_sp;
    LFS(1, F_M1);
    R(6) = sp + 24;
    LFS(0, F_1);
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(4) = R(5);
    R(5) = sp + 32;
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    BL(0x80100DE4u, hle_fn_800F9EA0);
    R(3) = gm_u32(WM_MAP_P);
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(WM_WORLD_NO);
        if (CMPU(R(0), 2) == 0) {
            LFS(0, R(31) + 4);
            LFS(2, F_M1);
            if (wm_fle(GM_PASS, 0, 2)) {
                STFS(R(31) + 4, 2);
            } else if (LFS(1, F_1), wm_fge(GM_PASS, 0, 1)) {
                STFS(R(31) + 4, 1);
            } else if (LFS(0, R(31) + 0), wm_fle(GM_PASS, 0, 2) || wm_fge(GM_PASS, 0, 1)) {
                LFS(0, F_0);
                STFS(sp + 16, 0);
                STFS(sp + 20, 0);
                STFS(R(31) + 0, 0);
                STFS(R(31) + 4, 0);
            }
        } else {
            LFS(2, R(31) + 0);
            LFS(0, F_M1);
            if (wm_fle(GM_PASS, 2, 0) || (LFS(1, R(31) + 4), wm_fle(GM_PASS, 1, 0))
                || (LFS(0, F_1), wm_fge(GM_PASS, 2, 0)) || wm_fge(GM_PASS, 1, 0)) {
                LFS(0, F_0);
                STFS(sp + 8, 0);
                STFS(sp + 12, 0);
                STFS(R(31) + 0, 0);
                STFS(R(31) + 4, 0);
            }
        }
    }
    R(4) = gm_u32(R(13) - 20992);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 40, R(0));
    R(4) = gm_u32(R(4) + 0);
    R(3) = PL_TABLE;
    gm_set_u32(sp + 48, R(0));
    R(4) = ld16(base, (R(4) + 4));
    { uint32_t ea_ = (D_I2F); FU(3) = ld64(base, ea_); }
    R(4) = rotl32(R(4), 31) & 0x7FFFFFFFu;
    LFS(1, R(31) + 0);
    R(0) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    LFS(0, R(31) + 4);
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    FS(2, F(2) - F(3));
    FS(2, F(1) * F(2));
    STFS(R(31) + 0, 2);
    R(4) = gm_u32(R(13) - 20992);
    R(4) = gm_u32(R(4) + 0);
    R(0) = ld16(base, (R(4) + 6));
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(3));
    FS(1, F(0) * F(1));
    STFS(R(31) + 4, 1);
    R(4) = gm_u32(R(30) + PL_MDL);
    R(0) = gm_u8(R(4) + MD_POINT_KIND);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
    LFS(0, R(3) + 120);
    FS(0, F(2) + F(0));
    STFS(R(31) + 0, 0);
    LFS(0, R(3) + 124);
    FS(0, F(1) + F(0));
    STFS(R(31) + 4, 0);
}

/* 0x80100F70: whether r3 is 7 or 8 */
static void pl_isKind78(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 7);
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 8) != 0) {
            R(3) = R(0);
            return;
        }
    }
    R(0) = 1;
    R(3) = R(0);
}

/* 0x80100F90: pl_rumble(this, kind): the remotes of the players in the game (dInfo_c + 900 == 3) shake (kind's table at 0x8031D39C + 8 x kind) */
static void pl_rumble(GM_CTX) {
    I2_FN(0x80100F90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, gm_u32(INFO_P));
    R(3) = PL_TABLE;
    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    NV_R(28, R(31));
    NV_R(27, 0);
    NV_R(29, R(3) + R(0));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + INFO_PLAYER_MODE);
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(REMOCON_P);
            R(3) = R(0) + R(30);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80100FE0u, hle_fn_800DC990);
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(27, 0);
    NV_R(30, PAD_CORE);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + INFO_PLAYER_MODE);
        if (CMPS(R(0), 3) == 0) {
            R(0) = gm_u32(REMOCON_P);
            R(5) = gm_u8(R(29) + RB_KIND);
            R(3) = R(0) + R(28);
            R(4) = (int16_t)ld16(base, (R(29) + RB_LEN));
            R(3) = gm_u32(R(3) + 4);
            LFS(1, R(29) + RB_RATE);
            R(0) = gm_u8(R(3) + RC_ON);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(3) + 4);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(30) + R(0));
                BL(0x80101044u, hle_fn_802BC9A0);
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80101070: pl_rumble kind 3 */
static void pl_rumble3(GM_CTX) {
    R(4) = 3;
    hle_fn_80100F90(ctx, base); return;
}

/* 0x80101080: pl_rumble kind 2 */
static void pl_rumble2(GM_CTX) {
    R(4) = 2;
    hle_fn_80100F90(ctx, base); return;
}

/* 0x80101090: daWmPlayer_c::isPlayerStarMode: the star bit of the current player's flags */
static void pl_isPlayerStarMode(GM_CTX) {
    R(4) = 0x80350000u;
    R(0) = gm_u32(R(4) + PY_PLAYER_TYPE_LO);
    R(3) = PY_CREATE_ITEM;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    R(3) = R(0) & 0x1u;
}

/* 0x801010B0: whether every player on has + 772 >= 4, then whether the first's + 756 >= 4 (as the carry) */
static void pl_allWalked(GM_CTX) {
    R(3) = gm_u32(WM_PLAYER_P);
    R(4) = gm_u32(R(3) + PL_NEXT);
    for (;;) {
        if (CMPS(R(4), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(4) + PL_ON);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(4) + PL_STATE);
            if (CMPS(R(0), 4) < 0) {
                R(3) = 0;
                return;
            }
        }
        R(4) = gm_u32(R(4) + PL_NEXT);
    }
    R(5) = gm_u32(R(3) + PL_756);
    R(0) = 4;
    R(3) = 0;
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(5)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
}

/* 0x80101110: the sound 12 at the player's point (dWmSeManager_c), once (+ 760) */
static void pl_startSound(GM_CTX) {
    I2_FN(0x80101110u);
    NV_R(31, gm_u32(WM_PLAYER_P));
    R(0) = gm_u32(R(31) + PL_SOUND);
    if (CMPS(R(0), 0) < 0) {
        R(7) = gm_u32(R(31) + PL_MDL);
        R(4) = 12;
        R(3) = gm_u32(SE_P);
        R(5) = PL_SE_POS;
        R(6) = gm_u8(R(7) + MD_WORLD);
        R(7) = gm_u8(R(7) + MD_POINT_KIND);
        BL(0x8010114Cu, hle_fn_801051C0);
        gm_set_u32(R(31) + PL_SOUND, R(3));
    }
}

/* 0x80101170: daWmPlayer_c::setEnemyDieByStar(enemy): the effect (but in world 4), the enemy beaten, its revival count 3 */
static void pl_setEnemyDieByStar(GM_CTX) {
    I2_FN(0x80101170u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(0) = gm_u8(WM_WORLD_NO);
    if (CMPU(R(0), 0x3u) != 0) {
        R(4) = 1;
        BL(0x80101198u, hle_fn_80101230);
    }
    R(3) = R(31);
    BL(0x801011A0u, hle_fn_800F7970);
    R(3) = gm_u32(INFO_P);
    R(0) = 42;
    gm_set_u32(R(3) + INFO_COURSE_KIND, R(0));
    R(0) = gm_u32(R(31) + 4);
    R(3) = gm_u32(INFO_P);
    R(4) = gm_u8(WM_WORLD_NO);
    R(5) = R(0) & 0xFu;
    BL(0x801011C0u, hle_fn_800BBBB0);
    R(5) = gm_u32(R(3) + 0);
    R(0) = 1;
    R(4) = gm_u32(R(3) + 4);
    R(6) = sp + 8;
    gm_set_u32(sp + 12, R(4));
    R(4) = gm_u8(WM_WORLD_NO);
    gm_set_u32(sp + 8, R(5));
    R(5) = gm_u32(R(3) + 8);
    R(3) = gm_u32(R(3) + 12);
    gm_set_u32(sp + 20, R(3));
    R(3) = gm_u32(INFO_P);
    gm_set_u32(sp + 16, R(5));
    gm_set_u8(sp + 20, (uint8_t)R(0));
    R(0) = gm_u32(R(31) + 4);
    R(5) = R(0) & 0xFu;
    BL(0x80101200u, hle_fn_800BBB70);
    R(0) = gm_u32(R(31) + 4);
    R(5) = 3;
    R(3) = gm_u8(WM_WORLD_NO);
    R(4) = R(0) & 0xFu;
    BL(0x80101214u, hle_fn_800FC190);
}

/* 0x80101230: pl_starHit(this, quiet): the star effect at the player, the rumble, the sounds */
static void pl_starHit(GM_CTX) {
    I2_FN(0x80101230u);
    gptr sp = gm_frame_sp;
    LFS(0, F_50);
    R(6) = 0;
    R(5) = sp + 8;
    R(7) = 0;
    NV_R(31, R(4));
    R(4) = 15;
    NV_R(30, R(3));
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 180);
    LFS(3, R(3) + 172);
    FS(0, F(2) + F(0));
    STFS(sp + 8, 3);
    R(3) = gm_u32(EF_MGR_P);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    BL(0x80101284u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80101290u, hle_fn_80100F90);
    if (CMPS(R(31), 0) == 0) {
        R(6) = gm_u32(R(30) + PL_MDL);
        R(4) = 1;
        R(3) = gm_u32(SE_P);
        R(5) = gm_u8(R(6) + MD_WORLD);
        R(6) = gm_u8(R(6) + MD_POINT_KIND);
        BL(0x801012B0u, hle_fn_80104FD0);
    }
    R(6) = gm_u32(R(30) + PL_MDL);
    R(4) = 5;
    R(3) = gm_u32(SE_P);
    R(5) = gm_u8(R(6) + MD_WORLD);
    R(6) = gm_u8(R(6) + MD_POINT_KIND);
    LFS(1, F_0);
    BL(0x801012CCu, hle_fn_80105060);
}

/* 0x801012F0: whether the player stands on the airship's point (worlds 6 / 8: "F", "K" + "00" ...) */
static void pl_onShipPoint(GM_CTX) {
    I2_FN(0x801012F0u);
    gptr sp = gm_frame_sp;
    R(3) = gm_u32(WM_PLAYER_P);
    R(0) = gm_u8(R(3) + PL_WALK);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x80101320u, hle_fn_800FC810);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 48;
        R(5) = 70;
        R(4) = 107;
        R(0) = 0;
        gm_set_u8(sp + 8, (uint8_t)R(5));
        gm_set_u8(sp + 9, (uint8_t)R(4));
        gm_set_u8(sp + 10, (uint8_t)R(3));
        gm_set_u8(sp + 11, (uint8_t)R(3));
        gm_set_u8(sp + 12, (uint8_t)R(0));
    } else {
        BL(0x80101354u, hle_fn_800FC830);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 48;
            R(5) = 75;
            R(4) = 97;
            R(0) = 0;
            gm_set_u8(sp + 8, (uint8_t)R(5));
            gm_set_u8(sp + 9, (uint8_t)R(4));
            gm_set_u8(sp + 10, (uint8_t)R(3));
            gm_set_u8(sp + 11, (uint8_t)R(3));
            gm_set_u8(sp + 12, (uint8_t)R(0));
        }
    }
    R(6) = gm_u32(WM_MAP_P);
    NV_R(31, 0x10000u);
    R(3) = gm_u32(WM_PLAYER_P);
    R(0) = R(31) + WM_CSV_SIZE_LO;
    R(5) = gm_u32(R(6) + WM_MAP_CUR);
    R(4) = gm_u32(R(3) + PL_POINT);
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(6) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    BL(0x801013A8u, hle_fn_800F56B0);
    R(5) = gm_u32(WM_MAP_P);
    R(0) = R(31) + WM_CSV_SIZE_LO;
    NV_R(31, R(3));
    R(4) = gm_u32(WM_PLAYER_P);
    R(3) = gm_u32(R(5) + WM_MAP_CUR);
    R(4) = gm_u32(R(4) + PL_POINT_NEXT);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(5) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    BL(0x801013D0u, hle_fn_800F56B0);
    NV_R(30, R(3));
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 3;
    BL(0x801013E4u, hle_strncmp);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = 3;
        BL(0x801013FCu, hle_strncmp);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80101430: the unit's static object, and once the static tables (0x8031D39C) */
static void pl_sinit(GM_CTX) {
    I2_FN(0x80101430u);
    gptr sp = gm_frame_sp;
    LFS(2, F_2160);
    R(6) = PL_STATIC;
    LFS(1, F_M30);
    LFS(0, F_M478);
    R(0) = gm_u32(OBJ_INIT_12);
    R(4) = PL_STATIC_DTOR;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = PL_STATIC_REC;
    R(3) = 0;
    STFS(sp + 88, 2);
    STFS(sp + 92, 1);
    STFS(sp + 96, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80101488u, __register_global_object_802DC780);
    R(0) = gm_u8(R(13) - 21724);
    R(3) = gm_u32(OBJ_INIT_G);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(13) - 21736, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(6, F_1);
        R(3) = PL_TABLE;
        LFS(4, F_30);
        LFS(2, F_0);
        R(4) = 25;
        LFS(5, F_15);
        R(0) = 1;
        LFS(3, F_10);
        LFS(1, F_600);
        LFS(0, F_M600);
        st16(base, (R(3) + 30), R(4));
        STFS(sp + 56, 6);
        STFS(sp + 60, 5);
        STFS(R(3) + 120, 6);
        STFS(R(3) + 124, 5);
        STFS(sp + 48, 6);
        STFS(sp + 52, 4);
        STFS(R(3) + 128, 6);
        STFS(R(3) + 132, 4);
        STFS(sp + 40, 6);
        STFS(sp + 44, 4);
        STFS(R(3) + 136, 6);
        STFS(R(3) + 140, 4);
        STFS(sp + 32, 6);
        STFS(sp + 36, 3);
        STFS(R(3) + 144, 6);
        STFS(R(3) + 148, 3);
        STFS(sp + 24, 6);
        STFS(sp + 28, 4);
        STFS(R(3) + 152, 6);
        STFS(R(3) + 156, 4);
        STFS(sp + 16, 6);
        STFS(sp + 20, 4);
        STFS(R(3) + 160, 6);
        STFS(R(3) + 164, 4);
        STFS(sp + 8, 6);
        STFS(sp + 12, 4);
        STFS(R(3) + 168, 6);
        STFS(R(3) + 172, 4);
        STFS(sp + 76, 2);
        STFS(sp + 80, 2);
        STFS(sp + 84, 1);
        STFS(R(3) + 544, 2);
        STFS(R(3) + 548, 2);
        STFS(R(3) + 552, 1);
        STFS(sp + 64, 0);
        STFS(sp + 68, 2);
        STFS(sp + 72, 2);
        STFS(R(3) + PL_POINT, 0);
        STFS(R(3) + PL_POINT_NEXT, 2);
        STFS(R(3) + 564, 2);
        gm_set_u8(R(13) - 21724, (uint8_t)R(0));
    }
}

/* 0x80101580: its destroy */
static void pl_destroy(GM_CTX) {
    wmu_destroy(ctx, base, PL_STATIC);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void wm_dol_selftests(GM_CTX);   /* (below) */
GM_HLE_INT (checkWalkPlayers__12daWmPlayer_cFv, 0, 0) { wm_dol_selftests(GM_PASS); pl_checkWalkPlayers(GM_PASS); }
GM_HLE_VOID(fn_80100940, 0, 0) { pl_countPlayers(GM_PASS); }
GM_HLE_INT (fn_80100970, 0, 0) { pl_anmOfPoint(GM_PASS); }
GM_HLE_VOID(fn_80100A00, 0, 0) { pl_speedOf(GM_PASS); }
GM_HLE_INT (fn_80100A50, 0, 0) { pl_nameOf(GM_PASS); }
GM_HLE_INT (fn_80100AA0, 0, 0) { pl_pointAnm(GM_PASS); }
GM_HLE_INT (fn_80100B40, 0, 0) { pl_pointWait(GM_PASS); }
GM_HLE_INT (fn_80100BD0, 0, 0) { pl_routeAnm(GM_PASS); }
GM_HLE_INT (fn_80100CA0, 0, 0) { pl_isFaceFront(GM_PASS); }
GM_HLE_VOID(fn_80100D90, A(0), 8) { pl_screenPos(GM_PASS); }
GM_HLE_VOID(fn_80100DA0, A(0), 8) { pl_screenPosOf(GM_PASS); }
GM_HLE_INT (fn_80100F70, 0, 0) { pl_isKind78(GM_PASS); }
GM_HLE_VOID(fn_80100F90, 0, 0) { pl_rumble(GM_PASS); }
GM_HLE_VOID(fn_80101070, 0, 0) { pl_rumble3(GM_PASS); }
GM_HLE_VOID(fn_80101080, 0, 0) { pl_rumble2(GM_PASS); }
GM_HLE_INT (isPlayerStarMode__12daWmPlayer_cFv, 0, 0) { pl_isPlayerStarMode(GM_PASS); }
GM_HLE_INT (fn_801010B0, 0, 0) { pl_allWalked(GM_PASS); }
GM_HLE_VOID(fn_80101110, gm_u32(WM_PLAYER_P) + PL_SOUND, 4) { pl_startSound(GM_PASS); }
GM_HLE_VOID(setEnemyDieByStar__12daWmPlayer_cFP10dWmEnemy_c, gm_u32(INFO_P) + 84, 4) { pl_setEnemyDieByStar(GM_PASS); }
GM_HLE_VOID(fn_80101230, 0, 0) { pl_starHit(GM_PASS); }
GM_HLE_INT (fn_801012F0, 0, 0) { pl_onShipPoint(GM_PASS); }
GM_HLE_VOID(fn_80101430, PL_STATIC, WMU_SIZE, PL_STATIC_P, 4, PL_TABLE, 568, PL_ONCE, 1) { pl_sinit(GM_PASS); }
GM_HLE_VOID(fn_80101580, 0, 0) { pl_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmplayer)
   The pure mappings (point type / route action -> animation, the speeds, the names, the facing
   band) over random arguments, and the lookups over the live players and map (read only), with a
   scratch output. Not here: the rumble, the sounds and effects, the enemy's defeat, the static
   init / destroy. Also the hook of the five world-map self-tests (wmobj, wmpath, yoshimdl, wmmap,
   wmplayer): checkWalkPlayers' first call on the world map. */
#define PL_SCRATCH          0x80380000u
#define PL_SCRATCH_LEN      0x40
static const gm_test_t pl_tests[] = {
    GM_TEST(fn_80100970, 0, "!t"), GM_TEST(fn_80100A00, 0, "!t"), GM_TEST(fn_80100A50, 0, "!t"),
    GM_TEST(fn_80100BD0, 0, "!tk"), GM_TEST(fn_80100F70, 0, "!t"), GM_TEST(fn_80100CA0, 0, "!tk"),
    GM_TEST(checkWalkPlayers__12daWmPlayer_cFv, 0, "!"), GM_TEST(fn_80100940, 0, "!"),
    GM_TEST(fn_801010B0, 0, "!"), GM_TEST(isPlayerStarMode__12daWmPlayer_cFv, 0, "!"),
    GM_TEST(fn_80100AA0, 0, "!p"), GM_TEST(fn_80100B40, 0, "!p"), GM_TEST(fn_801012F0, 0, "!"),
    GM_TEST(fn_80100DA0, 0, "!OPV"), GM_TEST(fn_80100D90, 0, "!OP"),
};
static void pl_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < PL_SCRATCH_LEN; a += 4) gm_set_f32(PL_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    F(1) = ctx->ps1[1] = (float)((int32_t)(gm_rand() % 2001) - 1000) / 500.0f;
    F(2) = ctx->ps1[2] = (float)((int32_t)(gm_rand() % 2001) - 1000) / 500.0f;
}
static uint32_t pl_arg(char k) {
    if (k == 't') return (uint32_t)((int32_t)(gm_rand() % 34) - 2);
    if (k == 'k') return gm_rand() % 4;
    if (k == 'p') return gm_rand() % 40;
    if (k == 'O') return PL_SCRATCH;
    if (k == 'V') return PL_SCRATCH + 0x20;
    if (k == 'P') return gm_u32(WM_PLAYER_P);
    return 0xDEADBEEFu;
}
static void pl_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmplayer") || !gm_u32(WM_PLAYER_P) || !gm_u32(WM_MAP_P)) return;
    const gptr r[] = { PL_SCRATCH, PL_SCRATCH_LEN };
    const gm_selftest_t t = { "wmplayer", pl_tests, (int)(sizeof pl_tests / sizeof *pl_tests), 300, r, 1, pl_randomize, pl_arg };
    gm_selftest(GM_PASS, &t);
}
static void wm_dol_selftests(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    const ppc_context keep = *ctx;              /* (the game's registers at the call, put back) */
    gm_wmobj_selftest(GM_PASS); gm_wmpath_selftest(GM_PASS); gm_yoshimdl_selftest(GM_PASS);
    gm_wmmap_selftest(GM_PASS); pl_selftest(GM_PASS);
    *ctx = keep;
}
