/* gm_wm_map.c - daWmMap_c's DOL functions (the world map actor; 0x800FFFE0-0x801008FC, its unit):
 * the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_wm-dol-actors.md).
 * The rest of daWmMap_c is in a REL. The functions were in gm_wmc_worldmap.c (the transliteration)
 * or recompiled only, and moved here.
 *
 * daWmMap_c: the current map (+ 13196) of the maps (+ 13200); per map its point data (dCsvData_c,
 * 91,416 bytes from + 13204), its model data (3,064 bytes from + 416; the model at + 424) and its
 * dWmConnect_c (16,136 bytes from + 0x60000 - 14348). Names from NSMBW-Decomp where they exist
 * (GetNodePos, GetNodeCount), otherwise "(by use)".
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
#define WM_MAP_CUR          13196       /* s32 the current map */
#define WM_MAP_NUM          13200
#define WM_MAP_CSV          13204       /* dCsvData_c [], 91,416 bytes each (0x10000 + 25880) */
#define WM_MAP_MDL          416         /* 3,064 bytes each */
#define FMT_FA              0x80428E48u /* "Fa%02d" */
#define FMT_FB              0x80428E50u /* "Fb%02d" */
#define FMT_FC              0x80428E58u /* "Fc%02d" */
#define MP_ACTOR            595         /* (by use: the actor the map creates twice) */
/* the unit's static object */
#define MP_STATIC           0x8031C8B0u
#define MP_VEC              0x8031C9D0u /* f32 [3] (by use: zeroed once; 0x8031C9B0 + 32) */
#define MP_STATIC_P         0x8042A188u /* (r13 - 21752) */
#define MP_ONCE             0x8042A190u /* u8 (r13 - 21744) */
/* the constants (r2), addresses and fields the bodies use */
#define F_1                 0x8042D0ACu /* 1f (r2 - 24532) */
#define F_2160              0x8042D0A0u /* 2160f (r2 - 24544) */
#define F_M30               0x8042D0A4u /* -30f (r2 - 24540) */
#define F_M478              0x8042D0A8u /* -478f (r2 - 24536) */
#define MP_FLAGS            0x802F3460u /* u32 [5]: the point flags 4, 8, 16, 32, 64 (by use) */
#define MP_STATIC_DTOR      0x801008E0u
#define MP_STATIC_REC       0x80373D30u
#define MP_VEC_BASE         0x8031C9B0u /* (+ 32: a vector zeroed once) */
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
#define WM_MAP_PT_NUM       13216       /* (WM_MAP_CSV + 12: the point count) */
#define CN_SIZE             16136       /* dWmConnect_c */
#define WM_CSV_SIZE_LO      25880       /* (0x10000 + 25880 = 91,416: a map's dCsvData_c) */
#define WM_MAP_CONNECT_HI   0x60000u    /* (daWmMap_c's dWmConnect_c []: + 0x60000 - 14348) */
#define WM_MAP_CONNECT_LO   14348
#define WM_MAP_MDL_RES      424         /* (the model data's model: WM_MAP_MDL + 8) */
#define WM_MDL_SIZE         3064
#define WM_POINT_MAX        192         /* (dWmConnect_c's points) */

/* snprintf(sp + 8, 8, fmt, r30): a node's name */
static void wm_node_name(GM_CTX, gptr sp, uint32_t fmt, uint32_t ra) {
    R(6) = R(30); R(3) = sp + 8; R(4) = 8; R(5) = fmt;
    CR_SETBIT(ctx, 6, 0);                       /* (crclr 6: no float arguments) */
    BL(ra, snprintf_802E16E8);
}
/* 0x800FFFE0: the two actors 595 (by use), created with parameter 0 and 1 */
static void mp_createStatic(GM_CTX) {
    I2_FN(0x800FFFE0u);
    R(3) = MP_ACTOR;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80100004u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(3) = MP_ACTOR;
    R(4) = 1;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8010001Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80100030: mp_findPoint(this, point, out name): the first of the flags 4 / 8 / 16 / 32 / 64 the point has in the current map; the first point of another map with it, its name to out (5): that map's index, 0 none */
static void mp_findPoint(GM_CTX) {
    I2_FN(0x80100030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, 0x10000u);
    R(6) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = R(31) + WM_CSV_SIZE_LO;
    NV_R(29, R(5));
    R(0) = ((int32_t)R(6) * (int32_t)R(0));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(30, -1);
    R(5) = 4;
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    BL(0x80100074u, hle_fn_800F57A0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
    } else {
        static const uint32_t ra[4] = { 0x801000A4u, 0x801000D4u, 0x80100104u, 0x80100134u };
        for (int k = 1; k < 5; k++) {           /* (unrolled in the PowerPC code: no back-edge) */
            R(3) = gm_u32(R(27) + WM_MAP_CUR);
            R(0) = R(31) + WM_CSV_SIZE_LO;
            R(4) = R(28);
            R(5) = 4u << k;
            R(0) = ((int32_t)R(3) * (int32_t)R(0));
            R(3) = R(27) + R(0);
            R(3) = R(3) + WM_MAP_CSV;
            BL(ra[k - 1], hle_fn_800F57A0);
            if (CMPS(R(3), 0) != 0) { R(30) = k; break; }
        }
    }
    NV_R(31, R(27) + WM_MAP_CSV);
    NV_R(30, rotl32(R(30), 2) & 0xFFFFFFFCu);
    NV_R(26, 0);
    NV_R(28, MP_FLAGS);
    for (;;) {
        R(0) = gm_u32(R(27) + WM_MAP_NUM);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(27) + WM_MAP_CUR);
        if (CMPS(R(26), R(0)) != 0) {
            NV_R(25, 0);
            for (;;) {
                R(5) = gm_u32(R(28) + R(30));
                R(3) = R(31);
                R(4) = R(25);
                BL(0x80100178u, hle_fn_800F57A0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x10000u;
                    R(4) = R(25);
                    R(0) = R(3) + WM_CSV_SIZE_LO;
                    R(0) = ((int32_t)R(26) * (int32_t)R(0));
                    R(3) = R(27) + R(0);
                    R(3) = R(3) + WM_MAP_CSV;
                    BL(0x8010019Cu, hle_fn_800F56B0);
                    R(4) = R(3);
                    R(3) = R(29);
                    R(5) = 5;
                    BL(0x801001ACu, strncpy_802E19F8);
                    R(3) = R(26);
                    R(11) = sp + 48;
                    return;
                }
                NV_R(25, R(25) + 1);
                if (CMPS(R(25), WM_POINT_MAX) >= 0) break;
                GM_LOOP();
            }
        }
        NV_R(31, R(31) + 0x10000u);
        NV_R(26, R(26) + 1);
        NV_R(31, R(31) + WM_CSV_SIZE_LO);
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x80100200: mp_getPointPos(out, this, point index): its position */
static void mp_getPointPos(GM_CTX) {
    I2_FN(0x80100200u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31) + WM_MAP_CONNECT_HI;
    R(0) = gm_u32(R(4) + WM_MAP_CUR);
    R(4) = R(5);
    R(0) = ((int32_t)R(0) * CN_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) - WM_MAP_CONNECT_LO;
    BL(0x80100238u, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(5) = R(3);
    R(3) = R(30);
    R(4) = R(31);
    R(5) = R(5) + 4;
    BL(0x8010024Cu, hle_fn_80100270);
}

/* 0x80100270: mp_getPos(out, this, ...): fn_801006E0 into a vector */
static void mp_getPos(GM_CTX) {
    I2_FN(0x80100270u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = sp + 8;
    BL(0x80100294u, hle_fn_801006E0);
    R(3) = gm_u32(sp + 8);
    R(0) = gm_u32(sp + 12);
    gm_set_u32(R(31) + 4, R(0));
    gm_set_u32(R(31) + 0, R(3));
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(31) + 8, R(0));
}

/* 0x801002C0: mp_pointIndex(this, name): dCsvData_c::GetIndexFromPointName in the current map */
static void mp_pointIndex(GM_CTX) {
    R(5) = gm_u32(R(3) + WM_MAP_CUR);
    hle_fn_801002D0(ctx, base); return;
}

/* 0x801002D0: mp_pointIndexIn(this, name, map): ..in that map */
static void mp_pointIndexIn(GM_CTX) {
    R(6) = 0x10000u;
    R(0) = R(6) + WM_CSV_SIZE_LO;
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_CSV;
    hle_fn_800F53A0(ctx, base); return;
}

/* 0x801002F0: the first point named "W?S..." (the start; 0: none) */
static void mp_findStart(GM_CTX) {
    I2_FN(0x801002F0u);
    R(4) = 0x10000u;
    NV_R(31, R(4) + WM_CSV_SIZE_LO);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + WM_MAP_CUR);
        R(4) = ((int32_t)R(0) * (int32_t)R(31));
        R(3) = R(29) + R(4);
        R(0) = gm_u32(R(3) + WM_MAP_PT_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(29) + R(4);
        R(4) = R(30);
        R(3) = R(3) + WM_MAP_CSV;
        BL(0x8010032Cu, hle_fn_800F56B0);
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 87) == 0) {
            R(0) = gm_u8(R(3) + 2);
            if (CMPS(R(0), 83) == 0) {
                return;
            }
        }
        NV_R(30, R(30) + 1);
    }
    R(3) = 0;
}

/* 0x80100390: mp_findFlag(this, flag): the first point with the flag (-1) */
static void mp_findFlag(GM_CTX) {
    I2_FN(0x80100390u);
    R(5) = 0x10000u;
    NV_R(31, R(5) + WM_CSV_SIZE_LO);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u32(R(28) + WM_MAP_CUR);
        R(4) = ((int32_t)R(0) * (int32_t)R(31));
        R(3) = R(28) + R(4);
        R(0) = gm_u32(R(3) + WM_MAP_PT_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(28) + R(4);
        R(4) = R(30);
        R(5) = R(29);
        R(3) = R(3) + WM_MAP_CSV;
        BL(0x801003D8u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            return;
        }
        NV_R(30, R(30) + 1);
    }
    R(3) = -1;
}

/* 0x80100430: the number of routes (by use: fn_800F0F30 / hle_fn_800DFCE0 on the map's model data) */
static void mp_routeCount(GM_CTX) {
    I2_FN(0x80100430u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL;
    BL(0x8010045Cu, hle_fn_800F0F30);
    NV_R(31, 0);
    for (;;) {
        if (CMPS(R(3), 0) < 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(30) + WM_MAP_CUR);
        R(4) = R(3);
        NV_R(31, R(31) + 1);
        R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
        R(3) = R(30) + R(0);
        R(3) = R(3) + WM_MAP_MDL_RES;
        BL(0x80100480u, hle_fn_800DFCE0);
    }
    R(3) = R(31);
}

/* 0x801004B0: mp_routeFrom(this, ?, n): the n-th route (by use) */
static void mp_routeFrom(GM_CTX) {
    I2_FN(0x801004B0u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL;
    BL(0x801004E0u, hle_fn_800F0F30);
    for (;;) {                                  /* (entered at its test) */
        if (CMPS(R(3), 0) < 0 || CMPS(R(31), 0) <= 0) return;
        GM_LOOP();
        R(0) = gm_u32(R(30) + WM_MAP_CUR);
        R(4) = R(3);
        R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
        R(3) = R(30) + R(0);
        R(3) = R(3) + WM_MAP_MDL_RES;
        BL(0x801004FCu, hle_fn_800DFCE0);
        NV_R(31, R(31) - 1);
    }
}

/* 0x80100530: mp_getNode(this, name, after): mp_findNode in the current map */
static void mp_getNode(GM_CTX) {
    I2_FN(0x80100530u);
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        R(0) = gm_u32(R(28) + WM_MAP_NUM);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(31);
        R(6) = R(30);
        BL(0x80100574u, hle_fn_801005C0);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
}

/* 0x801005C0: mp_findNode(this, name, map, after): the model's node whose name starts with name, after the given one */
static void mp_findNode(GM_CTX) {
    I2_FN(0x801005C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = ((int32_t)R(5) * WM_MDL_SIZE);
    NV_R(26, R(4));
    NV_R(27, R(6));
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL_RES;
    BL(0x801005ECu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(26);
    BL(0x801005F8u, strlen_802DC69C);
    const int none = CMPS(R(27), 0) == 0;
    NV_R(30, R(3));
    NV_R(31, 0);
    NV_R(29, 0);
    NV_R(28, 0);
    if (!none) {                                /* (from the node after the given one) */
        R(3) = gm_u32(R(27) + 0);
        if (CMPS(R(3), 0) != 0) R(3) = gm_u32(R(3) + 12);
        else R(3) = R(31);
        NV_R(28, R(3) + 1);
    }
    for (;;) {                                  /* (entered at its test) */
        R(3) = sp + 8;
        BL(0x80100680u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(28);
        R(3) = sp + 8;
        BL(0x8010063Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
        R(0) = gm_u32(R(3) + 8);
        NV_R(31, R(3));
        if (CMPS(R(0), 0) != 0) R(3) = R(3) + R(0);
        else R(3) = 0;
        R(4) = R(26);
        R(5) = R(30);
        BL(0x80100664u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) { R(29) = 1; break; }
        NV_R(28, R(28) + 1);
    }
    if (CMPS(R(29), 0) != 0) R(3) = R(31);
    else R(3) = 0;
    R(11) = sp + 48;
}

/* 0x801006C0: daWmMap_c::GetNodePos(node, pos) */
static void mp_GetNodePos(GM_CTX) {
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL;
    hle_fn_800F0EB0(ctx, base); return;
}

/* 0x801006E0: a node's position (by use) */
static void mp_nodePos(GM_CTX) {
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL;
    hle_fn_800F0EC0(ctx, base); return;
}

/* 0x80100700: a node's position (by use) */
static void mp_nodePos2(GM_CTX) {
    R(0) = gm_u32(R(3) + WM_MAP_CUR);
    R(0) = ((int32_t)R(0) * WM_MDL_SIZE);
    R(3) = R(3) + R(0);
    R(3) = R(3) + WM_MAP_MDL;
    hle_fn_800F0F70(ctx, base); return;
}

/* 0x80100720: daWmMap_c::GetNodeCount(kind): how many points "Fa00", "Fa01" .. (kind 0; 1: "Fb" but in world 3; 2: "Fc") the map has */
static void mp_GetNodeCount(GM_CTX) {
    I2_FN(0x80100720u);
    gptr sp = gm_frame_sp;
    R(5) = 0x10000u;
    NV_R(31, R(5) + WM_CSV_SIZE_LO);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    for (;;) {
        if (CMPS(R(29), 0) == 0) {
            wm_node_name(GM_PASS, sp, FMT_FA, 0x80100784u);
        } else if (CMPS(R(29), 1) == 0) {
            R(0) = gm_u8(WM_WORLD_NO);
            if (CMPU(R(0), 2) == 0) wm_node_name(GM_PASS, sp, FMT_FA, 0x801007ACu);
            else wm_node_name(GM_PASS, sp, FMT_FB, 0x801007C8u);
        } else if (CMPS(R(29), 2) == 0) {
            wm_node_name(GM_PASS, sp, FMT_FC, 0x801007E4u);
        }
        R(0) = gm_u32(R(28) + WM_MAP_CUR);
        R(4) = sp + 8;
        R(0) = ((int32_t)R(0) * (int32_t)R(31));
        R(3) = R(28) + R(0);
        R(3) = R(3) + WM_MAP_CSV;
        BL(0x801007FCu, hle_fn_800F53A0);
        if (CMPS(R(3), 0) < 0) break;
        NV_R(30, R(30) + 1);
        GM_LOOP();
    }
    R(3) = R(30);
}

/* 0x80100830: the unit's static object, and once a static vector zeroed */
static void mp_sinit(GM_CTX) {
    I2_FN(0x80100830u);
    gptr sp = gm_frame_sp;
    LFS(2, F_2160);
    R(6) = MP_STATIC;
    LFS(1, F_M30);
    LFS(0, F_M478);
    R(0) = gm_u32(OBJ_INIT_12);
    R(4) = MP_STATIC_DTOR;
    gm_set_u32(R(6) + 12, R(0));
    R(5) = MP_STATIC_REC;
    R(3) = 0;
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80100888u, __register_global_object_802DC780);
    R(0) = gm_u8(R(13) - 21744);
    R(3) = gm_u32(OBJ_INIT_G);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(13) - 21752, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_1);
        R(3) = MP_VEC_BASE;
        R(0) = 1;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 32, 0);
        STFS(R(3) + 36, 0);
        STFS(R(3) + 40, 0);
        gm_set_u8(R(13) - 21744, (uint8_t)R(0));
    }
}

/* 0x801008E0: its destroy */
static void mp_destroy(GM_CTX) {
    wmu_destroy(ctx, base, MP_STATIC);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
GM_HLE_VOID(fn_800FFFE0, 0, 0) { mp_createStatic(GM_PASS); }
GM_HLE_VOID(fn_80100030, A(2), 5) { mp_findPoint(GM_PASS); }
GM_HLE_VOID(fn_80100200, A(0), 12) { mp_getPointPos(GM_PASS); }
GM_HLE_VOID(fn_80100270, A(0), 12) { mp_getPos(GM_PASS); }
GM_HLE_VOID(fn_801002C0, 0, 0) { mp_pointIndex(GM_PASS); }
GM_HLE_VOID(fn_801002D0, 0, 0) { mp_pointIndexIn(GM_PASS); }
GM_HLE_INT (fn_801002F0, 0, 0) { mp_findStart(GM_PASS); }
GM_HLE_INT (fn_80100390, 0, 0) { mp_findFlag(GM_PASS); }
GM_HLE_INT (fn_80100430, 0, 0) { mp_routeCount(GM_PASS); }
GM_HLE_VOID(fn_801004B0, 0, 0) { mp_routeFrom(GM_PASS); }
GM_HLE_INT (fn_80100530, 0, 0) { mp_getNode(GM_PASS); }
GM_HLE_VOID(fn_801005C0, 0, 0) { mp_findNode(GM_PASS); }
GM_HLE_VOID(GetNodePos__9daWmMap_cFlR7mVec3_c, 0, 0) { mp_GetNodePos(GM_PASS); }
GM_HLE_VOID(fn_801006E0, 0, 0) { mp_nodePos(GM_PASS); }
GM_HLE_VOID(fn_80100700, 0, 0) { mp_nodePos2(GM_PASS); }
GM_HLE_INT (GetNodeCount__9daWmMap_cFi, 0, 0) { mp_GetNodeCount(GM_PASS); }
GM_HLE_VOID(fn_80100830, MP_STATIC, WMU_SIZE, MP_STATIC_P, 4, MP_ONCE, 1, MP_VEC, 12) { mp_sinit(GM_PASS); }
GM_HLE_VOID(fn_801008E0, 0, 0) { mp_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmmap)
   daWmMap_c's lookups over the live map (read only: the map isn't randomised, only the scratch
   names / outputs are): the points by name / flag / index, the start, the node counts, the nodes by
   name, the routes. Not here: the actors' creation, the static init / destroy. */
#define MP_SCRATCH          0x80380000u
#define MP_SCRATCH_LEN      0x40
static const gm_test_t mp_tests[] = {
    GM_TEST(fn_801002C0, 0, "!MN"), GM_TEST(fn_801002D0, 0, "!MNm"), GM_TEST(fn_801002F0, 0, "!M"),
    GM_TEST(fn_80100390, 0, "!Mf"), GM_TEST(fn_80100030, 0, "!MpO"), GM_TEST(fn_80100200, 0, "!OMp"),
    GM_TEST(GetNodeCount__9daWmMap_cFi, 0, "!Mk"), GM_TEST(fn_80100530, 0, "!MDz"),
    GM_TEST(fn_801005C0, 0, "!MDmz"), GM_TEST(fn_80100430, 0, "!M"), GM_TEST(fn_801004B0, 0, "!Mvn"),
};
static const char *const mp_names[] = { "W1", "S", "F", "Fa", "Fb0", "K", "W", "E", "R", "mt", "" };
static void mp_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MP_SCRATCH_LEN; a += 4) gm_set_u32(MP_SCRATCH + a, gm_rand());
    const gptr map = gm_u32(WM_MAP_P);
    if (gm_rand() % 2) {                        /* (a point's own name) */
        const gptr csv = map + WM_MAP_CSV + 91416u * gm_u32(map + WM_MAP_CUR);
        ppc_context c = *ctx; c.r[3] = csv; c.r[4] = gm_rand() % 32; hle_fn_800F56B0(&c, base);   /* (GetPointName) */
        for (uint32_t k = 0; k < 16; k++) gm_set_u8(MP_SCRATCH + 0x20 + k, gm_u8(c.r[3] + k));
    } else {
        const char *s = mp_names[gm_rand() % 11];
        for (uint32_t k = 0; k < 16; k++) gm_set_u8(MP_SCRATCH + 0x20 + k, k < strlen(s) ? (uint8_t)s[k] : 0);
    }
}
static uint32_t mp_arg(char k) {
    if (k == 'M') return gm_u32(WM_MAP_P);
    if (k == 'N' || k == 'D') return MP_SCRATCH + 0x20;
    if (k == 'm') return gm_rand() % (gm_u32(gm_u32(WM_MAP_P) + WM_MAP_NUM) + 1);
    if (k == 'f') return 1u << (gm_rand() % 32);
    if (k == 'p') return gm_rand() % 40;
    if (k == 'O') return MP_SCRATCH;
    if (k == 'k') return gm_rand() % 4;
    if (k == 'z') return 0;
    if (k == 'n') return gm_rand() % 6;
    return 0xDEADBEEFu;
}
void gm_wmmap_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmmap") || !gm_u32(WM_MAP_P)) return;
    const gptr r[] = { MP_SCRATCH, MP_SCRATCH_LEN };
    const gm_selftest_t t = { "wmmap", mp_tests, (int)(sizeof mp_tests / sizeof *mp_tests), 200, r, 1, mp_randomize, mp_arg };
    gm_selftest(GM_PASS, &t);
}
