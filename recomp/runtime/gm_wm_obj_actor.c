/* gm_wm_obj_actor.c - dWmObjActor_c (d_wm_obj_actor.cpp, 0x800FD7E0-0x800FDA4C) and the route
 * material names before it (0x800FD590-0x800FD7DC, the end of dWmLib's unit; by use): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). The functions were in gm_wmc_worldmap.c (the
 * transliteration) or recompiled only, and moved here; with gm_wm_path.c, gm_yoshi_mdl.c,
 * gm_wm_map.c and gm_wm_player.c they complete the world map's DOL region (HANDOFF_wm-dol-actors.md).
 *
 * dWmObjActor_c's 15 getters pass dScWMap_c::m_WorldNo and the actor's parameters (CourseNo: bits
 * 0-7, PathNode: bits 8-15 of + 4) to dWmLib. The route material names: an array of 64 names of
 * 14 bytes from + 8 with a count at + 4, filled from the map model's materials named "mtR...".
 * Names from NSMBW-Decomp where they exist, otherwise "(by use)".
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
#define RM_COUNT            4           /* s32 */
#define RM_NAMES            8           /* char [64][14] */
#define RM_NAME_LEN         14
#define RM_NAMES_PASS       32          /* (the names cleared 32 at a time, twice) */
#define RM_SIZE             904
/* the unit's static object */
#define OA_STATIC           0x8031C1B8u
#define OA_STATIC_REC       0x80373D10u
#define OA_STATIC_P         0x8042A168u /* (r13 - 21784) */
#define OA_STATIC_DTOR      0x800FDA30u
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
static const uint32_t oa_static_f[3] = { 0x8042D038u, 0x8042D03Cu, 0x8042D040u };   /* (r2 - 24648 ..) */
/* the constants (r2), addresses and fields the bodies use */
#define F_2160              0x8042D038u /* 2160f (r2 - 24648) */
#define F_M30               0x8042D03Cu /* -30f (r2 - 24644) */
#define F_M478              0x8042D040u /* -478f (r2 - 24640) */

/* 0x800FD590: the route material names (by use): the count at + 4 = 0 and the 64 names (14 bytes from + 8) emptied, then rm_read */
static void rm_ctor(GM_CTX) {
    R(0) = 2;
    R(5) = 0;
    R(6) = R(3);
    gm_set_u32(R(3) + RM_COUNT, R(5));
    ctx->ctr = R(0);
    for (;;) {                                  /* (two passes of 32 names) */
        for (uint32_t k = 0; k < RM_NAMES_PASS; k++)   /* (unrolled in the PowerPC code: no back-edge) */
            gm_set_u8(R(6) + RM_NAMES + RM_NAME_LEN * k, (uint8_t)R(5));
        R(6) = R(6) + RM_NAMES_PASS * RM_NAME_LEN;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    hle_fn_800FD630(ctx, base); return;
}

/* 0x800FD630: rm_read(model file): each material of the model whose name is 12 or 13 characters long and starts "mtR" is copied to the next name */
static void rm_read(GM_CTX) {
    I2_FN(0x800FD630u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(4);
    BL(0x800FD654u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = sp + 8;
        BL(0x800FD6F0u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x800FD66Cu, hle_fn_8023B800);
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, R(3) + R(0));
        } else {
            NV_R(31, 0);
        }
        R(3) = R(31);
        BL(0x800FD68Cu, strlen_802DC69C);
        R(0) = R(3) - 12;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u8(R(31) + 0);
            if (CMPS(R(0), 109) == 0) {
                R(0) = gm_u8(R(31) + 1);
                if (CMPS(R(0), 116) == 0) {
                    R(0) = gm_u8(R(31) + 2);
                    if (CMPS(R(0), 82) == 0) {
                        R(0) = gm_u32(R(29) + 4);
                        R(4) = R(31);
                        R(5) = 14;
                        R(0) = ((int32_t)R(0) * 14);
                        R(3) = R(29) + R(0);
                        R(3) = R(3) + 8;
                        BL(0x800FD6D8u, strncpy_802E19F8);
                        R(3) = gm_u32(R(29) + 4);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(29) + 4, R(0));
                    }
                }
            }
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x800FD720: rm_get(i): name i (0: past the last) */
static void rm_get(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    R(0) = R(5) - 1;
    if (CMPS(R(4), R(0)) > 0) {
        R(3) = 0;
        return;
    }
    R(0) = ((int32_t)R(4) * 14);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 8;
}

/* 0x800FD750: rm_has(name): whether one of the names is name (strncmp over 14 bytes) */
static void rm_has(GM_CTX) {
    I2_FN(0x800FD750u);
    NV_R(31, R(3) + 8);
    NV_R(29, 0);
    NV_R(28, R(4));
    NV_R(30, gm_u32(R(3) + 4));
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(28);
        R(5) = 14;
        BL(0x800FD790u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        }
        NV_R(31, R(31) + 14);
        NV_R(29, R(29) + 1);
    }
    R(3) = 0;
}

/* 0x800FD7E0: dWmObjActor_c::GetOpenStatus: dWmLib::GetOpenStatus(m_WorldNo, CourseNo) */
static void oa_GetOpenStatus(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_GetOpenStatus__6dWmLibFii(ctx, base); return;
}

/* 0x800FD800: dWmObjActor_c::GetClearStatus */
static void oa_GetClearStatus(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_GetClearStatus__6dWmLibFii(ctx, base); return;
}

/* 0x800FD820: dWmObjActor_c::GetCurrentPlayResultStatus (CourseNo, PathNode) */
static void oa_GetCurrentPlayResultStatus(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = gm_u8(WM_WORLD_NO);
    R(4) = R(0) & 0xFFu;
    R(5) = rotl32(R(0), 24) & 0xFFu;
    hle_GetCurrentPlayResultStatus__6dWmLibFiii(ctx, base); return;
}

/* 0x800FD840: dWmObjActor_c::IsCourseOmoteClear */
static void oa_IsCourseOmoteClear(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseOmoteClear__6dWmLibFii(ctx, base); return;
}

/* 0x800FD860: dWmObjActor_c::IsCourseUraClear */
static void oa_IsCourseUraClear(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseUraClear__6dWmLibFii(ctx, base); return;
}

/* 0x800FD880: dWmObjActor_c::IsCourseOtasukeClear */
static void oa_IsCourseOtasukeClear(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseOtasukeClear__6dWmLibFii(ctx, base); return;
}

/* 0x800FD8A0: dWmObjActor_c::IsCourseClear */
static void oa_IsCourseClear(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseClear__6dWmLibFii(ctx, base); return;
}

/* 0x800FD8C0: dWmObjActor_c::IsCourseFirstOmoteClear (CourseNo, PathNode) */
static void oa_IsCourseFirstOmoteClear(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = gm_u8(WM_WORLD_NO);
    R(4) = R(0) & 0xFFu;
    R(5) = rotl32(R(0), 24) & 0xFFu;
    hle_IsCourseFirstOmoteClear__6dWmLibFiii(ctx, base); return;
}

/* 0x800FD8E0: dWmObjActor_c::IsCourseFirstUraClear (CourseNo, PathNode) */
static void oa_IsCourseFirstUraClear(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = gm_u8(WM_WORLD_NO);
    R(4) = R(0) & 0xFFu;
    R(5) = rotl32(R(0), 24) & 0xFFu;
    hle_IsCourseFirstUraClear__6dWmLibFiii(ctx, base); return;
}

/* 0x800FD900: dWmObjActor_c::IsCourseFailed (CourseNo, PathNode) */
static void oa_IsCourseFailed(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = gm_u8(WM_WORLD_NO);
    R(4) = R(0) & 0xFFu;
    R(5) = rotl32(R(0), 24) & 0xFFu;
    hle_IsCourseFailed__6dWmLibFiii(ctx, base); return;
}

/* 0x800FD920: dWmObjActor_c::IsCourseFirstClear */
static void oa_IsCourseFirstClear(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseFirstClear__6dWmLibFii(ctx, base); return;
}

/* 0x800FD940: dWmObjActor_c::IsCourseOtasukeClearSimple */
static void oa_IsCourseOtasukeClearSimple(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseOtasukeClearSimple__6dWmLibFii(ctx, base); return;
}

/* 0x800FD960: dWmObjActor_c::IsCourseOmoteClearSimple */
static void oa_IsCourseOmoteClearSimple(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseOmoteClearSimple__6dWmLibFii(ctx, base); return;
}

/* 0x800FD980: dWmObjActor_c::IsCourseUraClearSimple */
static void oa_IsCourseUraClearSimple(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseUraClearSimple__6dWmLibFii(ctx, base); return;
}

/* 0x800FD9A0: dWmObjActor_c::IsCourseUraOtasukeClearSimple */
static void oa_IsCourseUraOtasukeClearSimple(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u8(WM_WORLD_NO);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(0) & 0xFFu;
    hle_IsCourseUraOtasukeClearSimple__6dWmLibFii(ctx, base); return;
}

/* 0x800FD9C0: the unit's static object (gm_wm_unit.h) */
static void oa_sinit(GM_CTX) {
    I2_FN(0x800FD9C0u);
    wmu_sinit(ctx, base, gm_frame_sp, OA_STATIC, gm_u32(OBJ_INIT_12), oa_static_f, OA_STATIC_DTOR,
              OA_STATIC_REC, 0x800FDA18u, gm_u32(OBJ_INIT_G), OA_STATIC_P);
}

/* 0x800FDA30: its destroy */
static void oa_destroy(GM_CTX) {
    wmu_destroy(ctx, base, OA_STATIC);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
GM_HLE_VOID(fn_800FD590, A(0), RM_SIZE) { rm_ctor(GM_PASS); }
GM_HLE_VOID(fn_800FD630, A(0), RM_SIZE) { rm_read(GM_PASS); }
GM_HLE_INT (fn_800FD720, 0, 0) { rm_get(GM_PASS); }
GM_HLE_INT (fn_800FD750, 0, 0) { rm_has(GM_PASS); }
GM_HLE_VOID(fn_800FD7E0, 0, 0) { oa_GetOpenStatus(GM_PASS); }
GM_HLE_VOID(fn_800FD800, 0, 0) { oa_GetClearStatus(GM_PASS); }
GM_HLE_VOID(fn_800FD820, 0, 0) { oa_GetCurrentPlayResultStatus(GM_PASS); }
GM_HLE_VOID(fn_800FD840, 0, 0) { oa_IsCourseOmoteClear(GM_PASS); }
GM_HLE_VOID(fn_800FD860, 0, 0) { oa_IsCourseUraClear(GM_PASS); }
GM_HLE_VOID(fn_800FD880, 0, 0) { oa_IsCourseOtasukeClear(GM_PASS); }
GM_HLE_VOID(fn_800FD8A0, 0, 0) { oa_IsCourseClear(GM_PASS); }
GM_HLE_VOID(fn_800FD8C0, 0, 0) { oa_IsCourseFirstOmoteClear(GM_PASS); }
GM_HLE_VOID(fn_800FD8E0, 0, 0) { oa_IsCourseFirstUraClear(GM_PASS); }
GM_HLE_VOID(fn_800FD900, 0, 0) { oa_IsCourseFailed(GM_PASS); }
GM_HLE_VOID(fn_800FD920, 0, 0) { oa_IsCourseFirstClear(GM_PASS); }
GM_HLE_VOID(fn_800FD940, 0, 0) { oa_IsCourseOtasukeClearSimple(GM_PASS); }
GM_HLE_VOID(fn_800FD960, 0, 0) { oa_IsCourseOmoteClearSimple(GM_PASS); }
GM_HLE_VOID(fn_800FD980, 0, 0) { oa_IsCourseUraClearSimple(GM_PASS); }
GM_HLE_VOID(fn_800FD9A0, 0, 0) { oa_IsCourseUraOtasukeClearSimple(GM_PASS); }
GM_HLE_VOID(fn_800FD9C0, OA_STATIC, WMU_SIZE, OA_STATIC_P, 4) { oa_sinit(GM_PASS); }
GM_HLE_VOID(fn_800FDA30, 0, 0) { oa_destroy(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmobj)
   The route names' lookups over scratch names, and dWmObjActor_c's getters over random course /
   path-node parameters (the save data read as it is). Not here: rm_ctor / rm_read (a real model
   file), the static init / destroy. */
#define OA_SCRATCH          0x80380000u
#define OA_SCRATCH_LEN      0x400
static const gm_test_t oa_tests[] = {
    GM_TEST(fn_800FD720, 0, "i"), GM_TEST(fn_800FD750, 0, "N"),
    GM_TEST(fn_800FD7E0, 0, ""), GM_TEST(fn_800FD800, 0, ""), GM_TEST(fn_800FD820, 0, ""),
    GM_TEST(fn_800FD840, 0, ""), GM_TEST(fn_800FD860, 0, ""), GM_TEST(fn_800FD880, 0, ""),
    GM_TEST(fn_800FD8A0, 0, ""), GM_TEST(fn_800FD8C0, 0, ""), GM_TEST(fn_800FD8E0, 0, ""),
    GM_TEST(fn_800FD900, 0, ""), GM_TEST(fn_800FD920, 0, ""), GM_TEST(fn_800FD940, 0, ""),
    GM_TEST(fn_800FD960, 0, ""), GM_TEST(fn_800FD980, 0, ""), GM_TEST(fn_800FD9A0, 0, ""),
};
static void oa_randomize(GM_CTX, int round) {
    static const char ch[] = "mtRab01";
    for (uint32_t a = 0; a < OA_SCRATCH_LEN; a += 4) gm_set_u32(OA_SCRATCH + a, gm_rand());
    for (uint32_t i = 0; i < 64; i++) {
        const gptr n = OA_SCRATCH + RM_NAMES + RM_NAME_LEN * i;
        const uint32_t len = gm_rand() % 5;
        for (uint32_t k = 0; k < RM_NAME_LEN; k++) gm_set_u8(n + k, k < len ? (uint8_t)ch[gm_rand() % 7] : 0);
    }
    if (round & 1) gm_set_u32(OA_SCRATCH + RM_COUNT, gm_rand() % 65);   /* (the names' count; else the getters' parameter) */
    else gm_set_u32(OA_SCRATCH + RM_COUNT, (gm_rand() % 42) | (gm_rand() % 40) << 8);
}
static uint32_t oa_arg(char k) {
    if (k == 'i') return (uint32_t)((int32_t)(gm_rand() % 70) - 2);
    if (k == 'N') return gm_rand() % 2 ? OA_SCRATCH + RM_NAMES + RM_NAME_LEN * (gm_rand() % 64) : OA_SCRATCH + RM_SIZE;
    return 0xDEADBEEFu;
}
void gm_wmobj_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmobj")) return;
    const gptr r[] = { OA_SCRATCH, OA_SCRATCH_LEN };
    const gm_selftest_t t = { "wmobj", oa_tests, (int)(sizeof oa_tests / sizeof *oa_tests), 300, r, 1, oa_randomize, oa_arg };
    gm_selftest(GM_PASS, &t);
}
