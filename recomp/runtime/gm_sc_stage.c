/* gm_sc_stage.c - dScStage_c's functions in the DOL (the stage scene's statics: the loop type,
 * the x-position wrap, the course's name lists, the replays of the title's demo plays, the next
 * scene after a course), dScRestartCrsin_c::startTitle and dProf_getName: the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6). Most were in gm_wmc_worldmap.c (the
 * transliteration) and moved here; dScStage_c::getLoopPosX stays in gm_d_stage.c.
 *
 * One file for the three: they are one stretch of the DOL (d_s_restart_crsin, d_profile and
 * d_s_stage's DOL part, 0x801017B0-0x80102660) and only startTitle / the title replays tie them
 * together. Names from NSMBW-Decomp where they exist (startTitle, getLoopPosX's neighbours
 * setChangePosFunc, play, createReplayDataHeap, setNextScene, setTitleReplayRandomTable,
 * dProf_getName; the symbol map calls setCollectionCoin "bta_sys_register"), otherwise
 * "(by use)". Also here: the unit's static object and its destructor.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dScStage_c */
#define STAGE_P             0x8042A1C8u /* dScStage_c::m_instance */
#define STAGE_WORLD         4620        /* u8 */
#define STAGE_COURSE        4621        /* u8 */
#define STAGE_FILE          4622        /* u8: the course file (dCd_c's) */
#define STAGE_AREA          4623        /* u8 */
#define STAGE_4564          4564        /* (fn_80101960: a pointer, the HUD's by its caller) */
#define STAGE_WORDS         0x8042A1C4u /* (by use) a static word (r13 - 21692), [index] */
#define LOOP_TYPE           0x8042A208u /* dScStage_c::m_loopType */
#define GAME_MODE           0x8042A204u /* dScStage_c::m_gameMode */
#define TITLE_COUNT         0x8042A1F8u /* dScStage_c::m_titleCount (0-14) */
#define COUNT_20            0x8042A1F4u /* (by use) a count to 20 */
#define CHANGE_POS          0x8042A228u /* dScStage_c::changePos (the x-position function) */
#define CHANGE_POS_FUNCS    0x802F4A18u /* [3]: none, none, the loop */
#define NAMES_A             0x80373D88u /* (by use) three lists of course names (new[] copies) */
#define NAMES_A_N           0x8042A20Cu
#define NAMES_B             0x80373DC8u
#define NAMES_B_N           0x8042A210u
#define NAMES_C             0x803740E8u
#define NAMES_C_N           0x8042A214u
#define WORD_LIST           0x80374188u /* (by use) a list of distinct words, cleared to 14 */
#define WORD_LIST_N         0x8042A218u
#define WORD_LIST_FREE      14
#define COLLECTION_COIN     0x803741B0u /* dScStage_c::mCollectionCoin */
#define REPLAYS             0x803741D0u /* (by use) the title's replay players [4] (240 bytes) */
#define REPLAY_SIZE         240
#define REPLAY_LOADER       64          /*   (a dDvdLoader_c) */
#define REPLAY_HEAP         0x8042A22Cu /* (by use: createReplayDataHeap's heap) */
#define REPLAY_HEAP_NAME    0x802F4A24u
#define REPLAYS_UNLOADED    0x8042A226u /* u8 (by use) */
#define TITLE_RANDOM        0x803741BCu /* dScStage_c::m_titleRandomTable [15] */
#define TITLE_COURSES       0x802F49D0u /* u8 [15][2]: the title's replays' world, course */
#define REPLAY_NAMES        0x803213F8u /* (the unit's static object, then:) + 36 the folders by
                                           kind, + 56 / + 80 the replay files' formats */
#define REPLAY_CHARS_4      0x8042D13Cu /* (r2 - 24388) "SUCG" */
#define REPLAY_CHARS_1      0x8042D140u /* (r2 - 24384) "NB" */
#define WORLD_NEXT          0x802F49F0u /* s32 [world]: the next world after its castle (10: none) */
#define SCENE_NO            0x8042A24Eu /* dScWMap_c::m_SceneNo */
#define STAGE_STATIC_P      0x8042A1C0u /* (r13 - 21696) */
/* ---- dScRestartCrsin_c */
#define RC_START_INFO       0x80373D60u /* dScRestartCrsin_c::m_startGameInfo */
#define SGI_5               5
#define SGI_6               6
#define SGI_REPLAY          7           /* u8 */
#define SGI_MODE            8           /* s32: 0, 2 none, 3 the title's replay */
#define SGI_WORLD           12          /* u8 */
#define SGI_COURSE          13
#define SGI_WORLD_2         14
#define SGI_COURSE_2        15
#define DISP_OFF            0x8042A1B0u /* dScCrsin_c::m_isDispOff */
#define FADE_KIND           0x8042900Cu /* (r13 - 26228: the next scene's fader) */
#define PROF_NAMES          0x80320840u /* dProf_getName's table */
/* ---- other classes */
#define CD_P                0x80429E98u /* dCd_c::m_instance: [file] x 944, + 44 / + 12 */
#define CD_FILE_SIZE        944
#define BGP_P               0x80429E00u /* dBgParameter_c::ms_Instance_p (+ 56 the loop's x) */
#define BG_P                0x80429DD0u /* dBg_c::m_bg_p (+ 0x90000 - 352: the loop's width) */
#define PY_ENTRY            0x80354E50u /* daPyMng_c::mPlayerEntry [4] */
#define PY_TYPE             0x80354E60u /* daPyMng_c::mPlayerType [4] */
#define PY_TABLE_90         0x80354E90u /* (by use) [type] */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (+ 880, + 896) */
#define GAME_FLAG           0x80429F80u /* dInfo_c::mGameFlag */
#define FL_FREE_MODE        0x10        /* (by use: 0x10 the free / coin modes, 0x20 to GAMEOVER) */
#define FL_GAMEOVER         0x20
#define SGI                 0x80315B90u /* dInfo_c::m_startGameInfo (+ 8 the mode, + 12, + 13) */
#define FREE_MODE_P         0x80429FB0u /* (r13 - 22224) */
#define OBJ_INIT_12         0x8042CF6Cu
#define OBJ_INIT_G          0x8042CF84u
#define STATIC_DT           0x80014200u
#define F_ZERO              0x8042D134u
#define F_HALF              0x8042D138u
#define F_LOOP_SCALE        0x8042D124u /* 0.0625 */
#define F_LOOP_BIAS         0x8042D120u /* 0.9999 */
#define D_U2F               0x8042D128u /* 0x4330000080000000 */
/* the scenes (dProf_getName) */
#define SC_WORLD_MAP        3
#define SC_RESTART_CRSIN    6
#define SC_MOVIE            8
#define SC_GAMEOVER         9
#define SC_GAME_SETUP       10
#define SC_RESULT           711

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))
#define F(n)      ctx->f[n].d
#define STF(a, n) stfs(base, (a), ctx->f[n].d)
#define LSL2(v)   (i2_rotl((v), 2) & 0xFFFFFFFCu)

static int sc_chain(GM_CTX, uint32_t v, const int *c, int n) {
    for (int i = 0; i < n; i++) if (CMPS(v, c[i]) == 0) return i;
    return -1;
}
/* a unit's 36-byte static object (+ 12 a word, + 24 a vector) registered with its destructor */
#define HA(a) (((a) + 0x8000u) & 0xFFFF0000u)
void gmb_sinit36(GM_CTX, uint32_t fn, gptr obj, gptr flt, uint32_t dtor, uint32_t rec, gptr dst) {
    I2_FN(fn); /* FNADDR 0x801025D0 0x80101720 0x80102C10 0x80102E80 0x80103730 0x80103A30 */
    gptr sp = gm_frame_sp;
    R(6) = HA(obj); LF(2, flt); R(6) = obj; LF(1, flt + 4); R(4) = HA(dtor); LF(0, flt + 8);
    R(5) = 0x80370000u; R(0) = gm_u32(OBJ_INIT_12); R(4) = dtor; gm_set_u32(R(6) + 12, R(0));
    R(5) = rec; R(3) = 0;
    STF(sp + 8, 2); STF(sp + 12, 1); STF(sp + 16, 0);
    STF(R(6) + 24, 2); STF(R(6) + 28, 1); STF(R(6) + 32, 0);
    BL(fn + 0x58, __register_global_object_802DC780);
    R(0) = gm_u32(OBJ_INIT_G); gm_set_u32(dst, R(0));
}
/* its destructor (a tail call) */
void gmb_sdtor36(GM_CTX, gptr obj) {
    R(3) = HA(obj); R(4) = 0x80010000u; R(3) = obj; R(5) = 36; R(4) = STATIC_DT; R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== dProf / dScRestartCrsin_c */
static void sc_prof_name(GM_CTX) {
    R(4) = 0x80320000u; R(0) = i2_rotl(R(3), 2) & 0x3FFFCu; R(4) = PROF_NAMES; R(3) = gm_u32(R(4) + R(0));
}
/* startTitle(bool replay, int param): the title, with a demo play when r3 is set */
static void sc_startTitle(GM_CTX) {
    I2_FN(0x801017D0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4));
    if (none) {
        R(4) = 0x80370000u; R(5) = 0; R(4) = RC_START_INFO; R(3) = 39; R(0) = 2;
        gm_set_u8(R(4) + SGI_WORLD, (uint8_t)R(5)); gm_set_u8(R(4) + SGI_COURSE, (uint8_t)R(3));
        gm_set_u32(R(4) + SGI_MODE, R(0)); gm_set_u8(R(4) + SGI_REPLAY, (uint8_t)R(5));
    } else {                                    /* (the next of the shuffled replays) */
        R(3) = 0x80370000u; R(0) = gm_u32(TITLE_COUNT); R(3) = TITLE_RANDOM; R(6) = 0x802F0000u;
        R(0) = gm_u8(R(3) + R(0)); R(5) = 0x80370000u; R(6) = TITLE_COURSES; R(3) = 3;
        R(0) = i2_rotl(R(0), 1) & 0xFFFFFFFEu; R(5) = RC_START_INFO; R(4) = R(6) + R(0);
        R(6) = gm_u8(R(6) + R(0)); R(4) = gm_u8(R(4) + 1); R(0) = 1;
        gm_set_u8(R(5) + SGI_WORLD, (uint8_t)R(6)); gm_set_u8(R(5) + SGI_COURSE, (uint8_t)R(4));
        gm_set_u32(R(5) + SGI_MODE, R(3)); gm_set_u8(R(5) + SGI_REPLAY, (uint8_t)R(0));
    }
    R(7) = 0x80370000u; R(4) = 0; R(7) = RC_START_INFO; R(0) = 255; R(6) = gm_u8(R(7) + SGI_WORLD); R(3) = 0;
    R(5) = gm_u8(R(7) + SGI_COURSE); gm_set_u8(R(7) + SGI_WORLD_2, (uint8_t)R(6)); gm_set_u8(R(7) + SGI_COURSE_2, (uint8_t)R(5));
    gm_set_u8(R(7) + SGI_6, (uint8_t)R(4)); gm_set_u8(R(7) + SGI_5, (uint8_t)R(0));
    BL(0x8010188Cu, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(0) = 1; gm_set_u8(DISP_OFF, 1); R(4) = R(31); R(5) = R(31); R(3) = SC_RESTART_CRSIN;
    BL(0x801018A4u, hle_DoSceneChange__FUsUiUi);
}
/* 0x801018C0 (by use): back to the title, no demo play (world 1, course 41) */
static void sc_toTitle(GM_CTX) {
    I2_FN(0x801018C0u);
    R(5) = 0x80370000u; R(6) = 0; R(5) = RC_START_INFO; R(0) = 40; R(4) = 255;
    gm_set_u32(R(5) + SGI_MODE, R(6)); R(3) = 1; gm_set_u8(R(5) + SGI_REPLAY, 0); gm_set_u8(R(5) + SGI_6, 0);
    gm_set_u8(R(5) + SGI_5, (uint8_t)R(4)); gm_set_u8(R(5) + SGI_WORLD, 0); gm_set_u8(R(5) + SGI_COURSE, (uint8_t)R(0));
    gm_set_u8(R(5) + SGI_WORLD_2, 0); gm_set_u8(R(5) + SGI_COURSE_2, (uint8_t)R(0));
    BL(0x80101908u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(3) = 1; R(0) = 2; gm_set_u8(DISP_OFF, (uint8_t)R(3)); R(3) = SC_RESTART_CRSIN; R(4) = 0; R(5) = 0;
    gm_set_u32(FADE_KIND, R(0));
    BL(0x80101928u, hle_DoSceneChange__FUsUiUi);
}

/* ================================================================== dScStage_c */
static void sc_word_set(GM_CTX) { R(0) = LSL2(R(3)); R(3) = STAGE_WORDS; gm_set_u32(R(3) + R(0), R(4)); }
static void sc_word_get(GM_CTX) { R(0) = LSL2(R(3)); R(3) = STAGE_WORDS; R(3) = gm_u32(R(3) + R(0)); }
/* 0x80101960 (by use): the stage's pointer at + 4564 (0 without a stage) */
static void sc_ptr4564(GM_CTX) {
    R(3) = gm_u32(STAGE_P);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = gm_u32(R(3) + STAGE_4564);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = 0;
}
/* 0x80101990 (by use): the loop type of the course's area (0 none, 1 / 2 by the area's value) */
static void sc_setLoopType(GM_CTX) {
    I2_FN(0x80101990u);
    gptr sp = gm_frame_sp;
    R(5) = gm_u32(STAGE_P); R(3) = gm_u32(CD_P); R(0) = gm_u8(R(5) + STAGE_FILE);
    R(0) = (uint32_t)((int32_t)R(0) * CD_FILE_SIZE); R(3) = R(3) + R(0); R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    R(0) = 0; gm_set_u32(LOOP_TYPE, 0);
    R(4) = gm_u32(R(3) + 12); R(0) = gm_u16(R(4) + 8); R(0) &= 1; CR0(ctx, R(0));
    if (R(0) == 0) return;
    R(4) = PY_ENTRY; R(0) = gm_u32(R(4));      /* (lwzu; the entries looked at, not used) */
    if (CMPS(R(0), 0) == 0) { R(0) = gm_u32(R(4) + 4);
        if (CMPS(R(0), 0) == 0) { R(0) = gm_u32(R(4) + 8);
            if (CMPS(R(0), 0) == 0) { R(0) = gm_u32(R(4) + 12); CMPS(R(0), 0); } } }
    R(4) = gm_u8(R(5) + STAGE_AREA);
    BL(0x80101A14u, hle_fn_8008E740);
    R(3) &= 0xFFFFu; R(0) = 0x43300000u; R(3) ^= 0x80000000u; gm_set_u32(sp + 12, R(3));
    ctx->f[3].u = ld64(base, D_U2F); gm_set_u32(sp + 8, R(0)); LF(1, F_LOOP_SCALE);
    ctx->f[2].u = ld64(base, sp + 8); LF(0, F_LOOP_BIAS);
    FS(2, F(2) - F(3)); FS(1, F(2) * F(1)); FS(0, F(0) + F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1); st64(base, sp + 16, ctx->f[0].u);
    R(0) = gm_u32(sp + 20);
    static const int loops[] = { 26, 32, 35, 37 };
    R(0) = sc_chain(GM_PASS, R(0), loops, 4) >= 0 ? 1 : 2;
    gm_set_u32(LOOP_TYPE, R(0));
}
static void sc_setChangePosFunc(GM_CTX) {
    R(4) = 0x802F0000u; R(0) = LSL2(R(3)); R(4) = CHANGE_POS_FUNCS; R(0) = gm_u32(R(4) + R(0)); gm_set_u32(CHANGE_POS, R(0));
}
/* 0x80101BF0 (by use): wrap an x position into the loop (half its width either side) */
static void sc_loopPos(GM_CTX) {
    R(4) = gm_u32(BGP_P); LF(2, R(3)); LF(1, R(4) + 56); R(5) = gm_u32(BG_P);
    FS(4, F(1) - F(2)); LF(0, F_ZERO); R(4) = R(5) + 0x90000u; LF(3, R(4) - 352);
    cr_fcmp(ctx, 0, F(4), F(0));
    if (CR_BIT(ctx, 0)) {
        ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull; LF(0, F_HALF); FS(0, F(1) * F(0));
        cr_fcmp(ctx, 0, F(4), F(0));
        if (!CR_BIT(ctx, 0)) return;
        FS(0, F(2) - F(3)); STF(R(3), 0);
    } else {
        LF(0, F_HALF); FS(0, F(3) * F(0));
        cr_fcmp(ctx, 0, F(4), F(0));
        if (!CR_BIT(ctx, 1)) return;
        FS(0, F(2) + F(3)); STF(R(3), 0);
    }
}
/* a name list: add a copy of the string r3 (fn: the function, for the return addresses) */
static void sc_names_add(GM_CTX, uint32_t fn, gptr arr, gptr cnt) {
    I2_FN(fn); /* FNADDR 0x80101C60 0x80101D40 0x80101E20 */
    NV_R(31, arr); NV_R(29, R(3)); R(0) = gm_u32(cnt); NV_R(30, LSL2(R(0)));
    BL(fn + 0x30, strlen_802DC69C);
    R(3) += 1; R(0) = i2_rotl(R(3), 1) & 0xFFFFFFFEu; R(3) = R(0) - R(3);
    BL(fn + 0x40, __nwa__FUl_802B9250);
    gm_set_u32(R(31) + R(30), R(3)); R(4) = R(29);
    BL(fn + 0x4C, strcpy_802E1938);
    R(3) = gm_u32(cnt); R(0) = R(3) + 1; gm_set_u32(cnt, R(0));
}
/* free a list's copies */
static void sc_names_free(GM_CTX, uint32_t fn, gptr arr, gptr cnt) {
    I2_FN(fn); /* FNADDR 0x80101CE0 0x80101DC0 0x80101EA0 */
    NV_R(31, arr);
    for (;;) {
        R(0) = gm_u32(cnt);
        if (CMPS(R(0), 0) == 0) return;
        GM_LOOP();
        R(3) = gm_u32(cnt); R(0) = R(3) - 1; gm_set_u32(cnt, R(0)); R(0) = LSL2(R(0)); R(3) = gm_u32(R(31) + R(0));
        BL(fn + 0x34, hle___dla__FPv);
    }
}
/* 0x80101F00 (by use): add r3 to the word list if it isn't there */
static void sc_list_add(GM_CTX) {
    R(6) = gm_u32(WORD_LIST_N); R(4) = 0x80370000u; R(4) = WORD_LIST; ctx->ctr = R(6);
    if (CMPS(R(6), 0) > 0)
        for (;;) {
            R(0) = gm_u32(R(4));
            if (CMPS(R(3), R(0)) == 0) return;
            R(4) += 4;
            if (--ctx->ctr != 0) { GM_LOOP(); continue; }
            break;
        }
    R(4) = gm_u32(WORD_LIST_N); R(5) = 0x80370000u; R(6) = LSL2(R(6)); R(5) = WORD_LIST; R(0) = R(4) + 1;
    gm_set_u32(R(5) + R(6), R(3)); gm_set_u32(WORD_LIST_N, R(0));
}
/* 0x80101F50 (by use): clear the word list (each word to 14, from the end; eight a round) */
static void sc_list_clear(GM_CTX) {
    R(7) = gm_u32(WORD_LIST_N); R(3) = 0x80370000u; R(3) = WORD_LIST; R(5) = WORD_LIST_FREE;
    const int none = CMPS(R(7), 0) == 0;
    R(0) = LSL2(R(7)); R(4) = R(7); R(6) = R(3) + R(0);
    if (!none) {
        R(3) = R(7) >> 3; CR0(ctx, R(3)); R(0) = (uint32_t)-(int32_t)R(7); ctx->ctr = R(3);
        int rest = 1;
        if (R(3) != 0) {
            for (;;) {
                for (uint32_t k = 1; k <= 7; k++) gm_set_u32(R(6) - 4 * k, R(5));
                R(6) -= 32; gm_set_u32(R(6), R(5));
                if (--ctx->ctr != 0) { GM_LOOP(); continue; }
                break;
            }
            R(4) = R(7) & 7; CR0(ctx, R(4));
            rest = R(4) != 0;
        }
        if (rest) {
            ctx->ctr = R(4);
            for (;;) {
                R(6) -= 4; gm_set_u32(R(6), R(5));
                if (--ctx->ctr != 0) { GM_LOOP(); continue; }
                break;
            }
        }
        R(7) = R(7) + R(0);
    }
    gm_set_u32(WORD_LIST_N, R(7));
}
/* setCollectionCoin(i, v) (the symbol map's bta_sys_register) */
static void sc_setCollectionCoin(GM_CTX) {
    R(5) = 0x80370000u; R(0) = LSL2(R(3)); R(5) = COLLECTION_COIN; gm_set_u32(R(5) + R(0), R(4));
}
/* 0x80101FF0 (by use): make replay player i (r4) on heap r3 */
static void sc_replay_create(GM_CTX) {
    I2_FN(0x80101FF0u);
    NV_R(30, R(4));
    BL(0x8010200Cu, hle_fn_8016E4F0);           /* (the heap current, the previous back) */
    NV_R(31, R(3)); R(3) = REPLAY_SIZE; BL(0x80102018u, __nw__FUl_802B9210);
    const int none = CMPS(R(3), 0) == 0;
    R(5) = R(3);
    if (!none) { R(4) = R(30); BL(0x8010202Cu, hle_fn_800DD950); R(5) = R(3); }
    R(4) = 0x80370000u; R(0) = LSL2(R(30)); R(4) = REPLAYS; R(3) = R(31); gm_set_u32(R(4) + R(0), R(5));
    BL(0x80102048u, hle_fn_8016E4F0);
}
/* 0x80102060 (by use): unload replay i - 1 when it's gone */
static void sc_replay_unload(GM_CTX) {
    I2_FN(0x80102060u);
    NV_R(31, REPLAYS); NV_R(30, LSL2(R(3))); R(3) = gm_u32(R(31) + R(30));
    if (CMPS(R(3), 0) != 0) {
        R(3) += REPLAY_LOADER; BL(0x80102094u, unload__12dDvdLoader_cFv_8008F310);
        R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(0) >>= 31; CR0(ctx, R(0));
        if (R(0) == 0) { R(3) = 0; return; }
        R(3) = gm_u32(R(31) + R(30));
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3)); R(4) = 1; R(12) = gm_u32(R(12) + 8); ctx->ctr = R(12);
            ctx->lr = 0x801020CCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(0) = 0; gm_set_u32(R(31) + R(30), 0);
    }
    R(3) = 1;
}
/* 0x801020F0 (by use): unload the four - 1 when all are gone */
static void sc_replay_unload_all(GM_CTX) {
    I2_FN(0x801020F0u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31); BL(0x8010210Cu, hle_fn_80102060);
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) < 0) { GM_LOOP(); continue; }
        R(3) = 1; return;
    }
}
/* play(): each replay player's frame */
static void sc_play(GM_CTX) {
    I2_FN(0x80102140u);
    NV_R(31, 0); NV_R(30, REPLAYS); NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + R(31));
        if (CMPS(R(3), 0) != 0) BL(0x80102178u, hle_fn_800DDC50);
        NV_R(29, R(29) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) < 0) { GM_LOOP(); continue; }
        break;
    }
}
/* 0x801021B0 (by use): is there a replay player */
static void sc_replay_any(GM_CTX) {
    R(3) = 0x80370000u; R(3) = gm_u32(REPLAYS); R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31;
}
static void sc_createReplayDataHeap(GM_CTX) {
    I2_FN(0x801021D0u);
    R(7) = R(3); R(0) = gm_u32(REPLAY_HEAP);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = divwu(R(4), R(5)); R(6) = 0x802F0000u; R(4) = R(5); R(5) = R(7); R(6) = REPLAY_HEAP_NAME; R(7) = 32; R(8) = 4;
    BL(0x8010220Cu, hle_fn_8016E7F0);
    gm_set_u32(REPLAY_HEAP, R(3));
}
/* 0x80102220 (by use): unload the replays if there are any */
static void sc_replay_end(GM_CTX) {
    I2_FN(0x80102220u);
    BL(0x80102230u, hle_fn_801021B0);
    if (CMPS(R(3), 0) == 0) return;
    BL(0x8010223Cu, hle_fn_801020F0);
    R(0) = 1; gm_set_u8(REPLAYS_UNLOADED, 1);
}
/* setNextScene(scene, param, exit, fader): after a course - the title (replays), the free modes'
   results / game over, the ending after 8-castle, the world map (or the next world after a
   castle), or the scene asked for */
static void sc_setNextScene(GM_CTX) {
    I2_FN(0x80102260u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3)); NV_R(28, R(4)); NV_R(27, R(5)); R(3) = R(6);
    BL(0x80102288u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(4) = gm_u32(GAME_MODE); R(0) = R(4) - 2;
    if (CMPU(R(0), 1) <= 0) {                   /* (modes 2, 3: the title's plays) */
        int setup = CMPU(R(29), SC_GAME_SETUP) == 0;
        R(0) = 2; gm_set_u32(FADE_KIND, R(0));
        if (!setup) setup = CMPU(R(29), SC_MOVIE) == 0;
        if (setup) { R(3) = R(29); R(4) = R(28); R(5) = 0; BL(0x801022D0u, hle_DoSceneChange__FUsUiUi); }
        else { R(3) = 0; R(4) = 0; BL(0x801022BCu, hle_startTitle__17dScRestartCrsin_cFUcb); }
        R(11) = sp + 32; return;
    }
    R(0) = gm_u32(GAME_FLAG) & FL_FREE_MODE; CR0(ctx, R(0));
    if (R(0) != 0) {                            /* the free modes */
        NV_R(29, gm_u32(FREE_MODE_P));
        if (CMPS(R(29), 0) != 0) {
            NV_R(30, 0x80350000u); NV_R(31, 0x80350000u); NV_R(30, PY_TYPE); NV_R(28, 0); NV_R(31, PY_TABLE_90);
            for (;;) {
                R(0) = gm_u32(R(30)); R(3) = R(29); R(5) = R(28); R(0) = LSL2(R(0)); R(4) = gm_u32(R(31) + R(0));
                BL(0x80102318u, fn_800CE940);
                NV_R(28, R(28) + 1); NV_R(30, R(30) + 4);
                if (CMPS(R(28), 4) < 0) { GM_LOOP(); continue; }
                break;
            }
        }
        const int no_exit = CMPS(R(27), 0) == 0;
        R(0) = 2; gm_set_u32(FADE_KIND, R(0));
        if (no_exit) {
            BL(0x8010233Cu, hle_getEntryNum__9daPyMng_cFv);
            R(0) = R(3) ^ 1;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1) != 0; R(4) = (uint32_t)(v_ >> 1); }
            R(0) = R(0) & R(3); R(0) = R(4) - R(0); R(0) = i2_rotl(R(0), 1) & 1; CR0(ctx, R(0));
            if (R(0) != 0) {                    /* (one player) */
                R(3) = SC_RESULT; R(4) = 0; R(5) = 0; BL(0x80102364u, hle_DoSceneChange__FUsUiUi);
                R(11) = sp + 32; return;
            }
        }
        BL(0x8010236Cu, hle_fn_800B5040);
        R(0) = gm_u32(GAME_FLAG) & FL_GAMEOVER; CR0(ctx, R(0));
        if (R(0) != 0) { R(3) = SC_GAMEOVER; R(4) = 0; R(5) = 0; BL(0x80102388u, hle_DoSceneChange__FUsUiUi); R(11) = sp + 32; return; }
        if (CMPS(R(29), 0) != 0) { R(3) = R(29); BL(0x8010239Cu, fn_800CEB80); }
        R(3) = SC_RESULT; R(4) = 0; R(5) = 0; BL(0x801023ACu, hle_DoSceneChange__FUsUiUi);
        R(11) = sp + 32; return;
    }
    R(3) = 0x80310000u; R(3) = SGI; R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 4) == 0) {                   /* (mode 4) */
        R(0) = 2; gm_set_u32(FADE_KIND, R(0)); BL(0x801023D0u, hle_fn_801018C0);
        R(11) = sp + 32; return;
    }
    int ending = CMPS(R(4), 1) == 0;
    gm_set_u32(FADE_KIND, R(27)); R(4) = gm_u32(STAGE_P); R(3) = gm_u8(R(4) + STAGE_WORLD); R(0) = gm_u8(R(4) + STAGE_COURSE);
    if (ending) ending = CMPS(R(27), 1) == 0;
    if (ending) ending = CMPU(R(3), 7) == 0;
    if (ending) ending = CMPU(R(0), 23) == 0;
    if (ending) {                               /* (8-castle cleared: the ending) */
        R(3) = SC_MOVIE; R(4) = 2; R(5) = 0; BL(0x80102414u, hle_DoSceneChange__FUsUiUi);
        R(11) = sp + 32; return;
    }
    if (CMPU(R(29), SC_WORLD_MAP) == 0) {
        if (CMPU(R(0), 35) == 0 && CMPS(R(27), 0) == 0) {   /* (a world's last course: the next world) */
            R(4) = 0x802F0000u; R(0) = i2_rotl(R(3), 2) & 0x3FCu; R(4) = WORLD_NEXT; R(4) = gm_u32(R(4) + R(0));
            if (CMPS(R(4), 10) != 0) {
                R(5) = gm_u32(INFO_P); R(0) = 3; R(3) = R(4) & 0xFFu; R(4) = 0; gm_set_u32(R(5) + 880, R(0)); R(5) = 0;
                BL(0x80102464u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
                R(11) = sp + 32; return;
            }
        }
        R(4) = gm_u8(SCENE_NO); R(5) = 0; BL(0x80102474u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
        R(11) = sp + 32; return;
    }
    R(3) = R(29); R(4) = R(28); R(5) = 0; BL(0x80102488u, hle_DoSceneChange__FUsUiUi);
    R(11) = sp + 32;
}
/* 0x801024A0 (by use): a replay file's name - snprintf(r3, 29, ...) by the kind r5 (r4 the
   name, r6 for kind 4, r7 the number) */
static void sc_replay_name(GM_CTX) {
    const int k1 = CMPS(R(5), 1) == 0;
    R(9) = 0x80320000u; R(10) = R(7); R(9) = REPLAY_NAMES;
    if (k1) {
        R(6) = 0x80310000u; R(7) = 0; R(6) = SGI; R(0) = gm_u8(R(6) + 12);
        if (CMPU(R(0), 2) == 0) { R(0) = gm_u8(R(6) + 13);
            if (CMPU(R(0), 3) == 0) { R(6) = gm_u32(INFO_P); R(0) = gm_u8(R(6) + 896);
                if (CMPS(R(0), 0) != 0) R(7) = 1; } }
        R(6) = REPLAY_CHARS_1; R(0) = LSL2(R(5)); R(8) = gm_u8(R(6) + R(7)); R(5) = R(9) + 36; R(6) = gm_u32(R(5) + R(0));
        R(7) = R(4); R(5) = R(9) + 56; R(8) = (uint32_t)(int32_t)(int8_t)R(8); R(9) = R(10) + 1; R(4) = 29;
    } else if (CMPS(R(5), 4) == 0) {
        R(7) = REPLAY_CHARS_4; R(0) = LSL2(R(5)); R(8) = gm_u8(R(7) + R(6)); R(5) = R(9) + 36; R(6) = gm_u32(R(5) + R(0));
        R(7) = R(4); R(5) = R(9) + 56; R(8) = (uint32_t)(int32_t)(int8_t)R(8); R(9) = R(10) + 1; R(4) = 29;
    } else {
        R(0) = LSL2(R(5)); R(5) = R(9) + 36; R(6) = gm_u32(R(5) + R(0)); R(7) = R(4); R(5) = R(9) + 80; R(8) = R(10) + 1; R(4) = 29;
    }
    CR_SETBIT(ctx, 6, 0);                       /* (crclr: no float arguments) */
    snprintf_802E16E8(ctx, base);
}
static void sc_count(GM_CTX, gptr c, int32_t n) {
    R(3) = gm_u32(c); R(0) = R(3) + 1; gm_set_u32(c, R(0));
    if (CMPS(R(0), n) < 0) return;
    R(0) = 0; gm_set_u32(c, 0);
}

/* ================================================================== hle entry points
   Verified memory: the statics each one writes. Left out of RT_GM_VERIFY: the replay players'
   creation / unloading, the name lists (they allocate / free), startTitle / setNextScene (scene
   changes) and the static init. setNextScene's entry is rt_lyt.c's (it logs the exit) and
   calls gm_sc_setNextScene. */
#define A(i) GM_ARG(i)
static void sc_selftest(GM_CTX);
GM_HLE_INT (dProf_getName__FUs, 0, 0)                 { sc_prof_name(GM_PASS); }
GM_HLE_VOID(startTitle__17dScRestartCrsin_cFUcb, 0, 0) { sc_startTitle(GM_PASS); }
GM_HLE_VOID(fn_801018C0, 0, 0)                        { sc_toTitle(GM_PASS); }
GM_HLE_VOID(fn_80101940, STAGE_WORDS + 4 * A(0), 4)   { sc_word_set(GM_PASS); }
GM_HLE_INT (fn_80101950, 0, 0)                        { sc_word_get(GM_PASS); }
GM_HLE_INT (fn_80101960, 0, 0)                        { sc_ptr4564(GM_PASS); }
GM_HLE_VOID(fn_80101990, LOOP_TYPE, 4)                { sc_selftest(GM_PASS); sc_setLoopType(GM_PASS); }
GM_HLE_VOID(setChangePosFunc__10dScStage_cFi, CHANGE_POS, 4) { sc_setChangePosFunc(GM_PASS); }
GM_HLE_VOID(fn_80101BE0, 0, 0)                        { }
GM_HLE_VOID(fn_80101BF0, A(0), 4)                     { sc_loopPos(GM_PASS); }
GM_HLE_VOID(fn_80101C60, 0, 0)                        { sc_names_add(GM_PASS, 0x80101C60u, NAMES_A, NAMES_A_N); }
GM_HLE_VOID(fn_80101CE0, 0, 0)                        { sc_names_free(GM_PASS, 0x80101CE0u, NAMES_A, NAMES_A_N); }
GM_HLE_VOID(fn_80101D40, 0, 0)                        { sc_names_add(GM_PASS, 0x80101D40u, NAMES_B, NAMES_B_N); }
GM_HLE_VOID(fn_80101DC0, 0, 0)                        { sc_names_free(GM_PASS, 0x80101DC0u, NAMES_B, NAMES_B_N); }
GM_HLE_VOID(fn_80101E20, 0, 0)                        { sc_names_add(GM_PASS, 0x80101E20u, NAMES_C, NAMES_C_N); }
GM_HLE_VOID(fn_80101EA0, 0, 0)                        { sc_names_free(GM_PASS, 0x80101EA0u, NAMES_C, NAMES_C_N); }
GM_HLE_VOID(fn_80101F00, WORD_LIST, 64, WORD_LIST_N, 4) { sc_list_add(GM_PASS); }
GM_HLE_VOID(fn_80101F50, WORD_LIST, 64, WORD_LIST_N, 4) { sc_list_clear(GM_PASS); }
GM_HLE_VOID(bta_sys_register, COLLECTION_COIN + 4 * A(0), 4) { sc_setCollectionCoin(GM_PASS); }
GM_HLE_VOID(fn_80101FF0, 0, 0)                        { sc_replay_create(GM_PASS); }
GM_HLE_INT (fn_80102060, 0, 0)                        { sc_replay_unload(GM_PASS); }
GM_HLE_INT (fn_801020F0, 0, 0)                        { sc_replay_unload_all(GM_PASS); }
GM_HLE_VOID(play__10dScStage_cFv, 0, 0)               { sc_play(GM_PASS); }
GM_HLE_INT (fn_801021B0, 0, 0)                        { sc_replay_any(GM_PASS); }
GM_HLE_VOID(createReplayDataHeap__10dScStage_cFPQ23EGG4HeapUli, 0, 0) { sc_createReplayDataHeap(GM_PASS); }
GM_HLE_VOID(fn_80102220, 0, 0)                        { sc_replay_end(GM_PASS); }
GM_HLE_VOID(fn_801024A0, A(0), 32)                    { sc_replay_name(GM_PASS); }
GM_HLE_VOID(fn_80102580, COUNT_20, 4)                 { sc_count(GM_PASS, COUNT_20, 20); }
GM_HLE_VOID(fn_801025A0, TITLE_COUNT, 4)              { sc_count(GM_PASS, TITLE_COUNT, 15); }
GM_HLE_VOID(setTitleReplayRandomTable__10dScStage_cFv, 0, 0) {
    R(3) = 0x80370000u; R(4) = 15; R(3) = TITLE_RANDOM; hle_fn_800B54C0(ctx, base);
}
GM_HLE_VOID(fn_801025D0, 0, 0) { gmb_sinit36(GM_PASS, 0x801025D0u, REPLAY_NAMES, 0x8042D144u, 0x80102640u, 0x80373D70u, STAGE_STATIC_P); }
GM_HLE_VOID(fn_80102640, 0, 0) { gmb_sdtor36(GM_PASS, REPLAY_NAMES); }
/* setNextScene's native, for rt_lyt.c's entry */
static void sc_setNextScene_native(GM_CTX) { sc_setNextScene(GM_PASS); }
void gm_sc_setNextScene(GM_CTX) {
    if (gm_verifying()) { const gptr r_[] = { 0, 0 };
        gm_verify("setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e", ctx, base,
                  sc_setNextScene_native, orig_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e, r_, 1, 0); }
    else sc_setNextScene(GM_PASS);
}

/* ================================================================== self-test (RT_GM_SELFTEST=scstage)
   dProf_getName over the profiles, the static words, the loop wrap at random positions (the
   loop's x / width as the stage has them), the word list's add / clear, the counts, the
   collection coins, the replay file names (into a scratch buffer). */
#define SC_SCRATCH 0x80380000u
static const gm_test_t sc_tests[] = {
    GM_TEST(dProf_getName__FUs, 0, "!z"), GM_TEST(fn_80101950, 0, "!o"), GM_TEST(fn_80101940, 0, "!or"),
    GM_TEST(fn_80101960, 0, "!"), GM_TEST(fn_80101BF0, 0, ""), GM_TEST(fn_80101F00, 0, "!l"),
    GM_TEST(fn_80101F50, 0, "!"), GM_TEST(fn_80102580, 0, "!"), GM_TEST(fn_801025A0, 0, "!"),
    GM_TEST(bta_sys_register, 0, "!yr"), GM_TEST(setChangePosFunc__10dScStage_cFi, 0, "!t"),
    GM_TEST(fn_801021B0, 0, "!"), GM_TEST(fn_801024A0, 0, "kNb"),
};
static void sc_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < 256; a += 4) gm_set_u32(SC_SCRATCH + a, gm_rand());
    {                                           /* (a float in range for the loop) */ float f = (float)(int32_t)(gm_rand() % 8000) - 2000.0f; uint32_t u; memcpy(&u, &f, 4); gm_set_u32(SC_SCRATCH, u); }
    gm_set_u32(WORD_LIST_N, gm_rand() % 16);
    for (uint32_t i = 0; i < 16; i++) gm_set_u32(WORD_LIST + 4 * i, gm_rand() % 20);
    gm_set_u32(COUNT_20, gm_rand() % 21); gm_set_u32(TITLE_COUNT, gm_rand() % 16);
    gm_set_u32(STAGE_WORDS, gm_rand());
    gm_set_u32(SC_SCRATCH + 128, 0x41424300u);  /* (the replay name: "ABC") */
    (void)round;
}
static uint32_t sc_arg(char k) {
    if (k == 'z') return gm_rand() % 760;
    if (k == 'o') return 0;
    if (k == 'r') return gm_rand();
    if (k == 'l') return gm_rand() % 20;
    if (k == 'y') return gm_rand() % 3;
    if (k == 't') return gm_rand() % 3;
    if (k == 'k') return SC_SCRATCH + 128;      /* (the name: a string from the scratch) */
    if (k == 'N') return gm_rand() % 5;
    if (k == 'b') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void sc_selftest(GM_CTX) {
    if (!gm_selftest_wanted("scstage")) return;
    const gptr r[] = { SC_SCRATCH, 256, WORD_LIST, 64, WORD_LIST_N, 4, COUNT_20, 4, TITLE_COUNT, 4, STAGE_WORDS, 4,
                       COLLECTION_COIN, 12, CHANGE_POS, 4 };
    const gm_selftest_t t = { "scstage", sc_tests, (int)(sizeof sc_tests / sizeof *sc_tests), 300, r, 8, sc_randomize, sc_arg };
    static uint8_t stack[0x4000];               /* (the dead stack below too: the game reads old locals) */
    const gptr lo = R(1) - sizeof stack;
    memcpy(stack, G(lo), sizeof stack);
    gm_selftest(GM_PASS, &t);
    memcpy(G(lo), stack, sizeof stack);
}
