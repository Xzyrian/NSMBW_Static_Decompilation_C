/* gm_py_mng.c - daPyMng_c, the player manager (track B, gm.h, docs/DECOMP.md) - the game's own
 * class (STOCK.md stage 6: redone on the game's code after the 8-player module was removed).
 *
 * daPyMng_c is all static: who takes part (mPlayerEntry), which character each player plays
 * (mPlayerType), each character's lives / coins / power-up / item (mRest, mCoin, mPlayerMode,
 * mCreateItem - indexed by character, not player), the players and Yoshis by fBase_c ID, the score,
 * the star / Yoshi music. Names from NSMBW-Decomp (d_a_player_manager.hpp) and mkwcat's
 * nsmbw-project (the module's version of the same class, which this file replaced before stage 6);
 * the recompiled code is the truth. Unnamed functions are named by what they do ("by use").
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1): r0-r12, CR0, CTR, XER[CA], f0-f4 and both
 * paired-single halves as the PowerPC code leaves them. Framed functions push the PowerPC frame
 * with its prologue replayed, hold the non-volatile registers as the PowerPC code does at each call
 * (I2_FN, NV_R) and end with r0 = LR. Loops the PowerPC code unrolled are written as loops here but
 * poll only where it branches back. Calls go out with the bl's LR (BL), tail calls keep the caller's. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- daPyMng_c's arrays (.bss) */
#define PY_BSS              0x80354E10u
#define PY_PLAYER_ID        0x80354E10u /* fBaseID_e m_playerID[4] (by player) */
#define PY_YOSHI_ID         0x80354E20u /* fBaseID_e m_yoshiID[4] (in the order they were set) */
#define PY_COURSE_IN_LIST   0x80354E30u /* s32 mCourseInList[4]: the player number of each course-in slot */
#define PY_YOSHI_FRUIT      0x80354E40u /* s32 m_yoshiFruit[4]: the fruit count a player's Yoshi carries over */
#define PY_ENTRY            0x80354E50u /* s32 mPlayerEntry[4]: the player takes part */
#define PY_TYPE             0x80354E60u /* PLAYER_TYPE_e mPlayerType[4]: player -> character */
#define PY_MODE             0x80354E70u /* PLAYER_MODE_e mPlayerMode[4] (by character): power-up */
#define PY_CREATE_ITEM      0x80354E80u /* PLAYER_CREATE_ITEM_e mCreateItem[4] (by character): 4 bubble, 8 the rescued Toad */
#define PY_REST             0x80354E90u /* s32 mRest[4] (by character): lives */
#define PY_COIN             0x80354EA0u /* s32 mCoin[4] (by character) */
#define PY_QUAKE_TIMER      0x80354EB0u /* s32 m_quakeTimer[4] */
#define PY_QUAKE_EFFECT     0x80354EC0u /* s32 m_quakeEffectFlag[4] */
/* ---- daPyMng_c's scalars (.sdata, r13 = 0x8042F680) */
#define PY_NUM              0x80429CA0u /* s32 mNum: players in play (r13 - 23008) */
#define PY_CTRL_PLR_NO      0x80429CA4u /* s32 mCtrlPlrNo: the player whose view leads */
#define PY_ACT_INFO         0x80429CA8u /* u8 mActPlayerInfo: a bit per player in play */
#define PY_YOSHI_COLOR      0x80429CACu /* u8 m_yoshiColor[4]: the Yoshi a player brings into the next course */
#define PY_STAR_TIME        0x80429CB0u /* u16 m_star_time[4] */
#define PY_STAR_COUNT       0x80429CB8u /* u16 m_star_count[4] */
#define PY_SCORE            0x80429CC0u /* s32 mScore */
#define PY_KINOPIO_MODE     0x80429CC4u /* PLAYER_MODE_e mKinopioMode: the rescued Toad's power-up */
#define PY_STAGE_VARS       0x80429CC8u /* the seven words initStage clears (0x80429CC8..0x80429CE0): */
#define PY_PAUSE_ENABLE     0x80429CD0u /*   u32 mPauseEnableInfo (a bit per player) */
#define PY_CREATE_DONE      0x80429CD4u /*   (by use: 0 once createCourse has created the course's players) */
#define PY_STOP_TIMER       0x80429CD8u /*   u32 mStopTimerInfo */
#define PY_STOP_TIMER_OLD   0x80429CDCu /*   (by use: mStopTimerInfo as update last saw it) */
#define PY_QUAKE_SEEN       0x80429CE0u /*   (by use: update has handled the current quake) */
#define PY_BGM_STATE        0x80429CE4u /* u32 mBgmState: 1 star music, 2 Yoshi drums, 4 the lone player's music */
#define PY_BONUS_NO_CAP     0x80429CE8u /* s32 mBonusNoCap */
#define PY_KINOPIO_CARRY    0x80429CECu /* s32 mKinopioCarryCount */
#define REST_MAX_P          0x80427900u /* (.sdata constants: 99 lives, 99 coins, 999999999 points) */
#define COIN_MAX_P          0x80427904u
#define SCORE_MAX_P         0x80427908u
#define MODEL_TYPES         0x802EF308u /* s32[4]: the course-in model of each character (0, 1, 2, 3) */
#define GOTO_OFFSETS        0x802EF188u /* the start position's offset per entrance type: {x, y, x if bit 0x40 clear} x 12 bytes */
#define KINOPIO_ITEMS       0x8042BA90u /* (r2 - 30192) the actor parameter of the rescued Toad per kind */
#define F_HALF              0x8042BA98u /* (r2 - 30184) 0.5f */
#define F_ZERO              0x8042BA68u /* (r2 - 30232) 0.0f */
#define D_U2F               0x8042BA70u /* (r2 - 30224) 0x4330000000000000: the unsigned int -> double trick */
/* ---- other classes' globals */
#define DEMO_MNG_P          0x80429C94u /* daPyDemoMng_c::mspInstance */
#define CD_FILES_P          0x80429E98u /* dCd_c::m_instance: the course files, 944 bytes each */
#define CD_FILE_SIZE        944
#define CD_FILE_LOADED      44          /*   (non-zero: the file is there) */
#define STAGE_P             0x8042A1C8u /* (by use: the stage's start - +4622 u8 file, +4625 u8 entrance) */
#define ST_FILE             4622
#define ST_NEXT_GOTO        4625
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define INFO_TOAD_RESCUE    36          /*   u8 (by use: a Toad to rescue in this course) */
#define INFO_COURSE_MODE    2804        /*   s32 (by use: the rescue's state - negative = none) */
#define INFO_RESTART_POS    16          /*   mVec3_c (by use: where the rescue course's players restart) */
#define INFO_RESTART_DIR    28          /*   u32 (by use: and facing which way, bit 0) */
#define FILE_AREA           12          /* the course file's area data pointer: +17 u8 the players' facing */
#define RESCUE_ON           0x8042A21Cu /* u8 (by use: a Toad-rescue course in progress - fn_8005EC90) */
#define ORDER_MODE          0x8042A204u /* s32 (by use: 2 = the players come in in order, else shuffled) */
#define PY_START_TABLES     0x802EF178u /* createCourseInit's tables: */
#define FREE_X_OFFSETS      0x802EF2D8u /*   f32[4] Free Mode / Coin Battle start x offsets (-184, 200, -208, 224) */
#define FREE_Y_OFFSETS      0x802EF2E8u /*   f32[4] ... y (-48, -48, 0, 0) */
#define EMPTY_ORDER         0x802EF2F8u /*   s32[4] -1: the course-in order, empty */
#define F_FREE_X            0x8042BA78u /* (r2 - 30216) 504.0f: Free Mode's start x */
#define F_KEY_BIAS          0x8042BA7Cu /* (r2 - 30212) 0.1f: added to each player's random key */
#define F_LINE_HALF         0x8042BA80u /* (r2 - 30208) 12.0f: half the spacing, per player after the first */
#define F_LINE_GAP          0x8042BA84u /* (r2 - 30204) 24.0f: the spacing in the line */
#define D_S2F               0x8042BA88u /* (r2 - 30200) 0x4330000080000000: the signed int -> double trick */
#define GAME_COM_P          0x80429FB0u /* (by use: the HUD side of coins / score - fn_800CE9D0, fn_800CE950, fn_800CE860) */
#define BG_PARAM_P          0x80429E00u /* dBgParameter_c::ms_Instance_p: +56 / +60 screen position, +64 / +68 size */
#define SND_MAP_P           0x80429D60u /* dAudio::g_pSndObjMap */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define SND_SCENE_MGR_P     0x8042A4A8u /* SndSceneMgr::sInstance */
#define SCORE_MNG_P         0x8042A050u /* dScoreMng_c::m_instance */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance (+48: the active quake's flags - 0x20, 0x08) */
#define HUD_COUNT_P         0x80429FC0u /* (by use: +24 u8 on, +28 s16 a counter update clears when no player holds it) */
#define CAMERA_LOCK_P       0x80429FD8u /* (by use: fn_800D0B20(this, the players are being created)) */
#define STOP_DISP_P         0x8042A070u /* (by use: +12 u8 = some player is stopped (mStopTimerInfo non-zero)) */
#define FRAME_END_P         0x80429FF0u /* (by use: update's last call, hle_fn_800D2D80) */
#define QUAKE_SND_DONE      0x80429CF0u /* u8: the guard of setHipAttackQuake's local static table */
#define QUAKE_SNDS          0x80355CB0u /* s32[3]: that table - the quake sound for 1, 2, 3 players hit (338, 337, 336) */
#define VS_MODE             0x8042A21Fu /* u8 (by use: Free Mode / Coin Battle - fixed start positions; ground pounds shake no one else) */
#define EXEC_STOP           0x80429CFAu /* u8 dActor_c::mExecStop (a bit per stop kind) */
#define PL_EXEC_STOP_MASK   910         /* u8 dActor_c::mExecStopMask */
#define INFO_NO_PLAYERS     2812        /* dInfo_c u8 (by use: non-zero = no player counts as active here) */
#define YS_ORDER            4150        /* u8 daYoshi_c (by use: the Yoshis' order, 0 = in front) */
#define YS_DELETING         11          /* u8 fBase_c (by use: non-zero = on its way out) */
#define F_YOSHI_DIST        0x8042BA68u /* (= F_ZERO: the farthest distance so far starts at 0) */
#define F_EFFECT_Z          0x8042BA9Cu /* (r2 - 30180) 3800.0f: the second effect's z */
#define EF_VS_HIPATTACK     0x80309728u /* "Wm_mr_vshipattack" */
#define EF_VS_HIPATTACK2    0x8030973Cu /* (the second effect's name) */
#define PL_FLAG_NO_YOSHI_DEL 185        /* daPlBase_c / daYoshi_c flags (testFlag) */
#define SE_QUAKE            1           /* (fn_80195370's second argument) */
#define QUAKE_SHOCK_VS      7           /* dQuake_c::TYPE_SHOCK_e */
#define QUAKE_SHOCK_HIP     4
/* ---- actor fields and virtual calls */
#define AC_UNIQUE_ID        0           /* fBaseID_e mUniqueID */
#define AC_PARAM            4           /* u32 mParam */
#define AC_VTABLE           96
#define PL_STAR_TIMER       4208        /* dAcPy_c: the star's frames left (s32) */
#define PL_BALLOON          5436        /* u8 dAcPy_c: 1 = in a bubble */
#define PL_MISS_BGM         5460        /* (by use: non-zero = this player's miss plays the miss music) */
#define VT_YOSHI_PLR_NO     108         /* daYoshi_c: a pointer to the rider's player number (s8) */
#define VT_EXECUTE_LAST     216
#define VT_EXECUTE_LAST_ALL 220
#define VT_IS_ITEM_KINOPIO  224         /* dAcPy_c::isItemKinopio */
#define VT_YOSHI_SET_COLOR  624         /* daYoshi_c (by use: the color from the rider's parameter) */
#define PL_FLAG_STAR        4           /* daPlBase_c flags (testFlag) */
#define PL_FLAG_YOSHI_RIDE  75
#define PROF_PLAYER         13          /* profile numbers for dStageActor_c::create */
#define PROF_YOSHI          14
#define SE_COIN_1UP_A       179         /* system / map sounds */
#define SE_COIN_1UP_B       180
#define SE_1UP_A            177
#define SE_1UP_B            178
#define SE_MISS             181
#define BGM_STAR            4           /* SndSceneMgr sound flags */
#define BGM_YOSHI           512
#define BGM_LONE            1024

/* ---- guest functions */
void hle_getPlayer__9daPyMng_cFi(ppc_context *ctx, uint8_t *base);      /* (rt_aspect.c) */
void hle_search__7fBase_cFUi(ppc_context *ctx, uint8_t *base);          /* (gm_f_manager.c) */
#define A_DEMO_INIT         0x8005B430u /* daPyDemoMng_c (by use: a new stage, a new course) */
#define A_DEMO_COURSE_IN    0x8005B470u
#define A_COM_COIN          0x800CE9D0u
#define A_COM_SCORE         0x800CE950u
#define A_COM_STAGE         0x800CE860u

#define nonzero(t, d, v) i2_nonzero(ctx, (t), (d), (v))
#define bit(n) i2_bit(n)
#define vcall(ra, obj, slot) i2_vcall(ctx, base, (ra), (obj), (slot), 12)
#define FRAME_SP gm_frame_sp                    /* (the PowerPC frame: its locals live there) */

static uint32_t py_getPlayer(GM_CTX, uint32_t ra, uint32_t p) { R(3) = p; BL(ra, hle_getPlayer__9daPyMng_cFi); return R(3); }

/* ================================================================== counts and lookups */
/* getEntryNum: how many players take part (the loop is unrolled: no polls) */
static uint32_t py_getEntryNum(GM_CTX) {
    R(4) = PY_ENTRY; R(3) = 0;                  /* (lwzu r0, ...(r4)) */
    for (uint32_t p = 0; p < 4; p++) {
        R(0) = gm_u32(PY_ENTRY + 4 * p);
        if (CMPS(R(0), 0) == 0) continue;
        if (p == 0) R(3) = 1; else { R(0) = R(3) + 1; R(3) = R(0) & 0xFF; }
    }
    return R(3);
}
/* getNumInGame: players taking part whose character has lives left */
static uint32_t py_getNumInGame(GM_CTX) {
    R(3) = 0; R(5) = PY_ENTRY; R(6) = PY_TYPE; R(4) = PY_REST;
    for (uint32_t p = 0; p < 4; p++) {
        R(0) = gm_u32(PY_ENTRY + 4 * p);
        if (CMPS(R(0), 0) == 0) continue;
        R(0) = gm_u32(PY_TYPE + 4 * p) << 2;
        R(0) = gm_u32(PY_REST + R(0));
        if (CMPS(R(0), 0) <= 0) continue;
        if (p == 0) R(3) = 1; else { R(0) = R(3) + 1; R(3) = R(0) & 0xFF; }
    }
    return R(3);
}
/* getItemKinopioNum: players in play as the rescued Toad */
static uint32_t py_getItemKinopioNum(GM_CTX) {
    I2_FN(0x80060010u);
    NV_R(31, 0);
    for (NV_R(30, 0);;) {
        if (CMPS(py_getPlayer(GM_PASS, 0x80060034u, R(30)), 0) != 0) {
            vcall(0x8006004Cu, R(3), VT_IS_ITEM_KINOPIO);
            if (CMPS(R(3), 0) != 0) { R(0) = R(31) + 1; NV_R(31, R(0) & 0xFF); }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    return R(3);
}
/* (by use: the first player in play as the rescued Toad, else null) */
static uint32_t py_getItemKinopio(GM_CTX) {
    I2_FN(0x80060090u);
    for (NV_R(30, 0);;) {
        int got = CMPS(py_getPlayer(GM_PASS, 0x800600B0u, R(30)), 0) != 0;
        NV_R(31, R(3));
        if (got) {
            vcall(0x800600CCu, R(3), VT_IS_ITEM_KINOPIO);
            if (CMPS(R(3), 0) != 0) { R(3) = R(31); return R(3); }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    return 0;
}
/* getPlayerIndex(type): the player playing a character, else -1 (unrolled) */
static int32_t py_getPlayerIndex(GM_CTX, uint32_t type) {
    R(4) = PY_TYPE;
    for (uint32_t p = 0; p < 4; p++) {
        R(0) = gm_u32(PY_TYPE + 4 * p);
        if (CMPS(type, R(0)) == 0) { R(3) = p; return (int32_t)p; }
    }
    R(3) = (uint32_t)-1;
    return -1;
}
/* changeItemKinopioPlrNo(&player): a player in play as the rescued Toad counts as player 0
   (for the lives / coins / score it collects); returns whether it changed */
static uint32_t py_changeItemKinopioPlrNo(GM_CTX, gptr plr) {
    I2_FN(0x80060170u);
    NV_R(31, plr);
    if (CMPS(py_getPlayer(GM_PASS, 0x8006018Cu, gm_u32(plr)), 0) != 0) {
        vcall(0x800601A4u, R(3), VT_IS_ITEM_KINOPIO);
        if (CMPS(R(3), 0) != 0) { R(0) = 0; gm_set_u32(R(31), 0); R(3) = 1; return 1; }
    }
    R(3) = 0;
    return 0;
}
/* (by use: getCourseInListPlrNo(slot): the player of a course-in slot) */
static uint32_t py_getCourseInListPlrNo(GM_CTX, uint32_t slot) {
    R(4) = PY_COURSE_IN_LIST; R(0) = slot << 2; R(3) = gm_u32(R(4) + R(0));
    return R(3);
}
/* (by use: getCoinAll: the coins of the four players' characters together) */
static uint32_t py_getCoinAll(GM_CTX) {
    R(3) = PY_TYPE; R(4) = PY_COIN;
    R(0) = gm_u32(PY_TYPE); R(6) = gm_u32(PY_TYPE + 4); R(7) = gm_u32(PY_TYPE + 8);
    R(5) = R(0) << 2; R(0) = R(6) << 2; R(6) = gm_u32(PY_TYPE + 12); R(3) = R(7) << 2;
    R(7) = gm_u32(PY_COIN + R(0)); R(5) = gm_u32(PY_COIN + R(5));
    R(0) = R(6) << 2; R(3) = gm_u32(PY_COIN + R(3));
    R(5) = R(5) + R(7); R(0) = gm_u32(PY_COIN + R(0));
    R(5) = R(5) + R(3); R(3) = R(5) + R(0);
    return R(3);
}
/* getCourseInPlayerModelType(player): the model the player comes into the course as - the rescued
   Toad's (4), else its character's */
static uint32_t py_getCourseInPlayerModelType(GM_CTX, uint32_t p) {
    R(0) = (p << 2) & 0x3FC; R(5) = PY_TYPE; R(4) = PY_CREATE_ITEM;
    R(0) = gm_u32(PY_TYPE + R(0)); R(5) = R(0) << 2;
    R(0) = gm_u32(PY_CREATE_ITEM + R(5)) & 8; CR0(ctx, R(0));
    if (R(0)) { R(3) = 4; return 4; }
    R(3) = gm_u32(MODEL_TYPES + R(5));
    return R(3);
}

/* ================================================================== players in play */
/* (by use: addNumOnly / decNumOnly: mNum within 0..4) */
static void py_addNumOnly(GM_CTX) { R(3) = gm_u32(PY_NUM); if (CMPS(R(3), 4) < 0) { R(0) = R(3) + 1; gm_set_u32(PY_NUM, R(0)); } }
static void py_decNumOnly(GM_CTX) { R(3) = gm_u32(PY_NUM); if (CMPS(R(3), 0) > 0) { R(0) = R(3) - 1; gm_set_u32(PY_NUM, R(0)); } }
/* (by use: decideCtrlPlrNo: the first player in play leads the view; none: unchanged; unrolled) */
static void py_decideCtrlPlrNo(GM_CTX) {
    R(5) = gm_u8(PY_ACT_INFO); R(4) = 1;
    for (uint32_t p = 0; p < 4; p++) {
        if (p != 1) R(3) = p;                   /* (player 1's test shifts by r4 = 1 itself) */
        R(0) = R(5) & bit(p); CR0(ctx, R(0));
        if (R(0)) { gm_set_u32(PY_CTRL_PLR_NO, p); return; }
    }
}
/* addNum(player): the player comes into play (once; the rescued Toad isn't counted in mNum) */
static uint32_t py_addNum(GM_CTX, uint32_t p) {
    I2_FN(0x8005FDB0u);
    R(5) = bit(p & 0xFF); R(4) = gm_u8(PY_ACT_INFO);
    R(0) = R(4) & R(5); CR0(ctx, R(0));
    if (R(0)) { R(3) = 0; return 0; }
    R(0) = R(4) | (R(5) & 0xFF); gm_set_u8(PY_ACT_INFO, (uint8_t)R(0));
    int count = 1;
    if (CMPS(py_getPlayer(GM_PASS, 0x8005FDE4u, p), 0) != 0) {
        vcall(0x8005FDFCu, R(3), VT_IS_ITEM_KINOPIO);
        count = CMPS(R(3), 0) == 0;
    }
    if (count) { ctx->lr = 0x8005FE08u; py_addNumOnly(GM_PASS); }
    R(3) = 1;
    return 1;
}
/* decNum(player): the player leaves play; the view goes to the first one left */
static uint32_t py_decNum(GM_CTX, uint32_t p) {
    I2_FN(0x8005FE30u);
    R(5) = bit(p & 0xFF); R(4) = gm_u8(PY_ACT_INFO);
    R(0) = R(4) & R(5); CR0(ctx, R(0));
    if (!R(0)) { R(3) = 0; return 0; }
    R(0) = R(4) & (~R(5) & 0xFF); gm_set_u8(PY_ACT_INFO, (uint8_t)R(0));
    int count = 1;
    if (CMPS(py_getPlayer(GM_PASS, 0x8005FE68u, p), 0) != 0) {
        vcall(0x8005FE80u, R(3), VT_IS_ITEM_KINOPIO);
        count = CMPS(R(3), 0) == 0;
    }
    if (count) { ctx->lr = 0x8005FE8Cu; py_decNumOnly(GM_PASS); }
    ctx->lr = 0x8005FE90u; py_decideCtrlPlrNo(GM_PASS);
    R(3) = 1;
    return 1;
}
/* (by use: isPauseEnable(player): the player is in play and may pause) */
static uint32_t py_isPauseEnable(GM_CTX, uint32_t p) {
    R(0) = p & 0xFF; R(4) = 1; R(5) = gm_u8(PY_ACT_INFO);
    R(0) = R(5) & bit(R(0)); CR0(ctx, R(0));
    if (R(0)) {
        R(0) = (uint32_t)(int8_t)p; R(3) = gm_u32(PY_PAUSE_ENABLE);
        R(0) = R(3) & bit(R(0)); CR0(ctx, R(0));
        if (R(0)) { R(3) = 1; return 1; }
    }
    R(3) = 0;
    return 0;
}
/* (by use: getActScrollInfo: a bit per player in play the camera follows - not in a bubble;
   a player without an actor yet counts) */
static uint32_t py_getActScrollInfo(GM_CTX) {
    I2_FN(0x8005FC70u);
    NV_R(31, 1); NV_R(30, PY_ENTRY); NV_R(29, 0);
    for (NV_R(28, 0);;) {
        R(0) = gm_u32(R(30));
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(py_getPlayer(GM_PASS, 0x8005FCB4u, R(28)), 0) == 0 ||
                (R(0) = gm_u8(R(3) + PL_BALLOON), CMPS(R(0), 1) != 0)) {
                R(0) = bit(R(28)) & 0xFF; NV_R(29, R(29) | R(0));
            }
        }
        NV_R(28, R(28) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    return R(3);
}
/* (by use: getScrollNum: how many of them) */
static uint32_t py_getScrollNum(GM_CTX) {
    I2_FN(0x8005FD20u);
    NV_R(31, PY_ENTRY); NV_R(30, 0);
    for (NV_R(29, 0);;) {
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(py_getPlayer(GM_PASS, 0x8005FD5Cu, R(29)), 0) == 0 ||
                (R(0) = gm_u8(R(3) + PL_BALLOON), CMPS(R(0), 1) != 0)) NV_R(30, R(30) + 1);
        }
        NV_R(29, R(29) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30) & 0xFF;
    return R(3);
}
/* getCtrlPlayer(player): the actor the player controls - its Yoshi if it rides one */
static uint32_t py_getCtrlPlayer(GM_CTX, uint32_t p) {
    I2_FN(0x8005FB90u);
    int none = CMPS(py_getPlayer(GM_PASS, 0x8005FBA4u, p), 0) == 0;
    NV_R(31, R(3));
    if (none) { R(3) = 0; return 0; }
    BL(0x8005FBBCu, hle_getYoshi__7dAcPy_cFv);
    if (CMPS(R(3), 0) == 0) R(3) = R(31);
    return R(3);
}

/* getPlayer(player): the player's actor (by its ID; a tail call). setPlayer(player, actor): its ID,
   or none. Both run under rt_aspect.c's / rt_menu.c's hooks (gm_py_getPlayer / gm_py_setPlayer). */
static void py_getPlayer_(GM_CTX, uint32_t p) {
    R(4) = PY_PLAYER_ID; R(0) = p << 2; R(3) = gm_u32(PY_PLAYER_ID + R(0));
    hle_search__7fBase_cFUi(ctx, base);
}
static void py_setPlayer(GM_CTX, uint32_t p, gptr actor) {
    if (CMPS(actor, 0) == 0) { R(4) = PY_PLAYER_ID; R(0) = p << 2; R(3) = 0; gm_set_u32(PY_PLAYER_ID + R(0), 0); return; }
    R(5) = PY_PLAYER_ID; R(0) = p << 2; R(3) = gm_u32(actor + AC_UNIQUE_ID); gm_set_u32(PY_PLAYER_ID + R(0), R(3));
}

/* ================================================================== Yoshis */
/* (by use: setYoshi(yoshi): into the first free slot; returns whether there was one) */
static uint32_t py_setYoshi(GM_CTX, gptr yoshi) {
    if (CMPS(yoshi, 0) == 0) { R(3) = 0; return 0; }
    R(4) = PY_YOSHI_ID; R(0) = 4; R(6) = 0; ctx->ctr = 4;
    for (;;) {
        R(0) = gm_u32(R(4));
        if (CMPS(R(0), 0) == 0) {
            R(5) = gm_u32(yoshi + AC_UNIQUE_ID); R(0) = R(6) << 2; R(3) = 1; R(4) = PY_YOSHI_ID;
            gm_set_u32(PY_YOSHI_ID + R(0), R(5));
            return 1;
        }
        R(4) += 4; R(6)++;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    return 0;
}
/* (by use: releaseYoshi(yoshi): its slot freed) */
static void py_releaseYoshi(GM_CTX, gptr yoshi) {
    if (CMPS(yoshi, 0) == 0) return;
    R(5) = PY_YOSHI_ID; R(0) = 4; R(6) = 0; ctx->ctr = 4;
    for (;;) {
        R(4) = gm_u32(R(5)); R(0) = gm_u32(yoshi + AC_UNIQUE_ID);
        if (CMPS(R(4), R(0)) == 0) {
            R(3) = PY_YOSHI_ID; R(0) = R(6) << 2; R(4) = 0;
            gm_set_u32(PY_YOSHI_ID + R(0), 0);
            return;
        }
        R(5) += 4; R(6)++;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* getYoshi(player): the Yoshi that player rides, else null */
static uint32_t py_getYoshi(GM_CTX, uint32_t p) {
    I2_FN(0x8005FA60u);
    NV_R(31, PY_YOSHI_ID); NV_R(29, 0); NV_R(28, p);
    for (;;) {
        R(3) = gm_u32(R(31));
        BL(0x8005FA94u, hle_search__7fBase_cFUi);
        int found = CMPS(R(3), 0) != 0;
        NV_R(30, R(3));
        if (found) {
            vcall(0x8005FAB0u, R(3), VT_YOSHI_PLR_NO);
            R(0) = (uint32_t)(int8_t)gm_u8(R(3));
            if (CMPS(R(28), R(0)) == 0) { R(3) = R(30); return R(3); }
        }
        NV_R(29, R(29) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    return 0;
}
/* (by use: getYoshiNum: Yoshis in the course) */
static uint32_t py_getYoshiNum(GM_CTX) {
    I2_FN(0x8005FB00u);
    NV_R(31, PY_YOSHI_ID); NV_R(30, 0);
    for (NV_R(29, 0);;) {
        R(3) = gm_u32(R(31));
        BL(0x8005FB30u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) NV_R(30, R(30) + 1);
        NV_R(29, R(29) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    return R(3);
}
/* (by use: getYoshiAt(slot): the Yoshi in a slot; a tail call) */
static void py_getYoshiAt(GM_CTX, uint32_t slot) {
    R(4) = PY_YOSHI_ID; R(0) = slot << 2; R(3) = gm_u32(R(4) + R(0));
    hle_search__7fBase_cFUi(ctx, base);
}
/* createYoshi(pos, player, rider): a Yoshi; with a rider, it rides it and takes the rider's color */
static uint32_t py_createYoshi(GM_CTX, gptr pos, uint32_t p, gptr rider) {
    I2_FN(0x8005E9A0u);
    int alone = CMPS(rider, 0) == 0;
    NV_R(30, rider);
    if (alone) {
        R(0) = p & 0xF; R(5) = pos; R(4) = R(0) | 0x10000u; R(3) = PROF_YOSHI; R(6) = 0; R(7) = 0;
        BL(0x8005E9DCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        return R(3);
    }
    R(0) = gm_u32(rider + AC_PARAM); R(4) = p & 0xF; R(5) = pos; R(3) = PROF_YOSHI;
    R(4) = (R(0) & 0x1000000u) | (R(4) & ~0x1000000u); R(6) = 0; R(7) = 0;
    BL(0x8005EA00u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        R(4) = R(30); R(5) = 1;
        BL(0x8005EA18u, hle_fn_8014eb70__9daYoshi_cFP7dAcPy_ci);       /* (the rider gets on) */
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + AC_PARAM); R(4) = (R(0) >> 16) & 0xFF;
            vcall(0x8005EA3Cu, R(31), VT_YOSHI_SET_COLOR);
        }
    }
    R(3) = R(31);
    return R(3);
}
/* setCarryOverYoshiInfo(player, color, fruit) / getYoshiColor / getYoshiFruit */
static void py_setCarryOverYoshiInfo(GM_CTX, uint32_t p, uint32_t color, uint32_t fruit) {
    R(7) = PY_YOSHI_COLOR; R(0) = (p << 2) & 0x3FC;
    gm_set_u8(PY_YOSHI_COLOR + p, (uint8_t)color);
    R(6) = PY_YOSHI_FRUIT; gm_set_u32(PY_YOSHI_FRUIT + R(0), fruit);
}
static uint32_t py_getYoshiColor(GM_CTX, uint32_t p) { R(4) = PY_YOSHI_COLOR; R(3) = gm_u8(PY_YOSHI_COLOR + p); return R(3); }
static uint32_t py_getYoshiFruit(GM_CTX, uint32_t p) { R(4) = PY_YOSHI_FRUIT; R(0) = (p << 2) & 0x3FC; R(3) = gm_u32(PY_YOSHI_FRUIT + R(0)); return R(3); }

/* ================================================================== creating players */
/* (by use: create(player, pos, entrance kind, facing): the player's actor, if the player takes
   part; returns whether it was created) */
static uint32_t py_create(GM_CTX, uint32_t p, gptr pos, uint32_t kind, uint32_t facing) {
    I2_FN(0x8005EEE0u);
    R(0) = gm_u32(PY_ENTRY + (p << 2)); R(7) = pos;
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return 0; }
    R(4) = p & 0xF; R(3) = PROF_PLAYER;
    R(4) = ((kind << 16) & 0xFF0000u) | (R(4) & ~0xFF0000u); R(5) = R(7);
    R(4) = ((facing << 24) & 0x1000000u) | (R(4) & ~0x1000000u); R(6) = 0; R(7) = 0;
    BL(0x8005EF28u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(3) = 1;
    return 1;
}
/* initKinopioPlayer(mode, player): the rescued Toad joins as that player */
static void py_initKinopioPlayer(GM_CTX, uint32_t mode, uint32_t p) {
    R(10) = p << 2; R(9) = PY_BSS; R(0) = p & 0xFF; R(4) = PY_TYPE; R(8) = 1;
    R(7) = gm_u32(PY_TYPE + R(10));
    R(0) = bit(R(0)); R(4) = R(0) & 0xFF; R(5) = gm_u8(PY_ACT_INFO); R(6) = PY_ENTRY;
    R(0) = R(7) << 2; R(7) = R(5) | R(4); R(4) = PY_CREATE_ITEM; R(5) = 8;
    gm_set_u8(PY_ACT_INFO, (uint8_t)R(7));
    gm_set_u32(PY_ENTRY + R(10), 1);
    gm_set_u32(PY_CREATE_ITEM + R(0), 8);        /* (PLAYER_CREATE_ITEM_e: the rescued Toad) */
    gm_set_u32(PY_KINOPIO_MODE, mode);
}
/* (by use: createItemKinopio(pos, mode, kind): the rescued Toad as the first player slot without
   an actor; returns whether there was one) */
static uint32_t py_createItemKinopio(GM_CTX, gptr pos, uint32_t mode, uint32_t kind) {
    I2_FN(0x8005F4D0u);
    NV_R(31, 0); NV_R(30, kind); NV_R(29, mode); NV_R(28, pos);
    for (;;) {
        if (CMPS(py_getPlayer(GM_PASS, 0x8005F504u, R(31)), 0) == 0) {
            R(3) = R(29); R(4) = R(31);
            ctx->lr = 0x8005F518u; py_initKinopioPlayer(GM_PASS, R(3), R(4));
            R(0) = R(30) << 2; R(3) = KINOPIO_ITEMS; R(5) = gm_u32(KINOPIO_ITEMS + R(0));
            R(3) = R(31); R(4) = R(28); R(6) = 0;
            ctx->lr = 0x8005F534u; py_create(GM_PASS, R(3), R(4), R(5), R(6));
            R(3) = 1;
            return 1;
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    return 0;
}
/* (by use: getCdFile(file): the course file, if it is there - dCd_c::getFileP) */
static uint32_t py_getCdFile(GM_CTX, uint32_t file) {
    R(0) = (uint32_t)((int32_t)file * CD_FILE_SIZE); R(3) = gm_u32(CD_FILES_P); R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + CD_FILE_LOADED);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    return R(3);
}
/* getPlayerSetPos(pos, file, entrance): where a player starts - the entrance's position (y
   flipped) plus the offset for its kind */
static void py_getPlayerSetPos(GM_CTX, gptr pos, uint32_t file, uint32_t nextGoto) {
    I2_FN(0x8005ED90u);
    gptr sp = FRAME_SP;
    R(0) = file * CD_FILE_SIZE; NV_R(31, pos);
    R(4) = gm_u32(CD_FILES_P); R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + CD_FILE_LOADED);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    R(4) = nextGoto;
    BL(0x8005EDCCu, hle_getNextGotoByID__9dCourse_cFUc);
    /* x, y: u16 -> float through the 0x43300000 double (lfd / fsubs / frsp) */
    R(0) = gm_u16(R(3) + 2); R(5) = 0x43300000u; gm_set_u32(sp + 12, R(0));
    R(4) = GOTO_OFFSETS; R(0) = gm_u16(R(3) + 0); gm_set_u32(sp + 8, R(5));
    ctx->f[2].u = ld64(base, D_U2F); ctx->f[0].u = ld64(base, sp + 8);
    gm_set_u32(sp + 20, R(0));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_ZERO);
    gm_set_u32(sp + 16, R(5));
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;                  /* (fneg: ps0 only) */
    ctx->f[1].u = ld64(base, sp + 16);
    stfs(base, pos + 8, ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[2].d);
    stfs(base, pos + 4, ctx->f[4].d);
    ctx->f[1].d = frsp(ctx->f[4].d);
    stfs(base, pos + 0, ctx->f[3].d);
    /* the entrance kind's offset */
    R(0) = gm_u8(R(3) + 11); R(3) = gm_u16(R(3) + 16); R(5) = R(0) * 12;
    R(0) = R(3) & 0x40; CR0(ctx, R(0));
    R(3) = R(4) + R(5);
    ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(4) + R(5));
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(3) + 4);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    stfs(base, pos + 0, ctx->f[2].d);
    stfs(base, pos + 4, ctx->f[0].d);
    if (!R(0)) {                                /* (flag 0x40 clear: the other x offset) */
        ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(3) + 8);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
        stfs(base, pos + 0, ctx->f[0].d);
    }
}
/* (by use: getStartGotoKind: the kind of the entrance the course starts at) */
static uint32_t py_getStartGotoKind(GM_CTX) {
    I2_FN(0x8005EE90u);
    R(4) = gm_u32(STAGE_P); R(3) = gm_u32(CD_FILES_P);
    R(0) = gm_u8(R(4) + ST_FILE) * CD_FILE_SIZE; R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + CD_FILE_LOADED);
    if (CMPS(R(0), 0) == 0) R(3) = 0;
    R(4) = gm_u8(R(4) + ST_NEXT_GOTO);
    BL(0x8005EECCu, hle_getNextGotoByID__9dCourse_cFUc);
    R(3) = gm_u8(R(3) + 11);
    return R(3);
}
static void py_createCourseInit(GM_CTX);
/* (by use: createCourse: the course's players, then the demo manager's course-in) */
static void py_createCourse(GM_CTX) {
    I2_FN(0x8005ECB0u);
    ctx->lr = 0x8005ECC0u; py_createCourseInit(GM_PASS);
    R(0) = 0; gm_set_u32(PY_CREATE_DONE, 0);
    R(3) = gm_u32(DEMO_MNG_P);
    GM_CALLV(0x8005ECD0u, A_DEMO_COURSE_IN, 1, R(3));
}

/* ================================================================== a new game */
/* (by use: setDefaultParam: 5 lives and no coins for the four characters, no player / Yoshi IDs,
   no score - a leaf with a frame: r30 / r31 hold two characters) */
static void py_setDefaultParam(GM_CTX) {
    GM_FN(0x8005ECE0u); GM_NV_KEEP;
    R(12) = PY_BSS; R(11) = 0; R(3) = PY_TYPE; R(6) = PY_REST; R(5) = PY_COIN;
    R(10) = PY_PLAYER_ID; R(9) = PY_YOSHI_ID; R(8) = 5;
    R(4) = gm_u32(PY_TYPE); R(0) = gm_u32(PY_TYPE + 4);
    R(7) = R(4) << 2; NV_R(31, gm_u32(PY_TYPE + 8)); NV_R(30, gm_u32(PY_TYPE + 12));
    R(4) = R(0) << 2;
    gm_set_u32(PY_REST + R(7), 5);
    R(3) = R(31) << 2; R(0) = R(30) << 2;
    gm_set_u32(PY_COIN + R(7), 0); gm_set_u32(PY_REST + R(4), 5); gm_set_u32(PY_COIN + R(4), 0);
    gm_set_u32(PY_REST + R(3), 5); gm_set_u32(PY_COIN + R(3), 0);
    for (uint32_t p = 0; p < 4; p++) gm_set_u32(PY_PLAYER_ID + 4 * p, 0);
    for (uint32_t p = 0; p < 4; p++) gm_set_u32(PY_YOSHI_ID + 4 * p, 0);
    gm_set_u32(PY_REST + R(0), 5); gm_set_u32(PY_COIN + R(0), 0);
    gm_set_u32(PY_SCORE, 0);
}
/* (by use: initGame: player 1 in play, players 1-4 as Mario, Luigi, blue and yellow Toad, nobody
   taking part, no power-ups or items, the defaults) */
static void py_initGame(GM_CTX) {
    I2_FN(0x8005EA60u);
    R(10) = PY_BSS; R(5) = 1; R(9) = PY_MODE; R(4) = 3; R(8) = PY_CREATE_ITEM; NV_R(31, 0); R(7) = PY_ENTRY;
    R(6) = PY_TYPE; R(0) = gm_u8(PY_ACT_INFO) | 1; R(3) = 2;
    for (uint32_t c = 0; c < 4; c++) { gm_set_u32(PY_MODE + 4 * c, 0); gm_set_u32(PY_CREATE_ITEM + 4 * c, 0); }
    static const uint32_t types[4] = { 0, 1, 3, 2 };
    for (uint32_t p = 0; p < 4; p++) { gm_set_u32(PY_ENTRY + 4 * p, 0); gm_set_u32(PY_TYPE + 4 * p, types[p]); }
    gm_set_u8(PY_ACT_INFO, (uint8_t)R(0));
    ctx->lr = 0x8005EAE8u; py_setDefaultParam(GM_PASS);
    gm_set_u32(PY_BONUS_NO_CAP, 0); gm_set_u32(PY_KINOPIO_CARRY, 0);
}

/* ================================================================== lives, coins, score */
/* (by use: addRest(player, n, sound): lives for the player's character, at most 99; with sound,
   the 1-up jingle at the screen's centre for that player's remote) */
static void py_addRest(GM_CTX, uint32_t p, uint32_t n, uint32_t sound) {
    I2_FN(0x80060460u);
    gptr sp = FRAME_SP;
    NV_R(30, sound); NV_R(29, n);
    gm_set_u32(sp + 8, p); R(3) = sp + 8;
    ctx->lr = 0x8006048Cu; py_changeItemKinopioPlrNo(GM_PASS, R(3));
    if (CMPU(R(30), 1) == 0) {
        R(3) = gm_u32(BG_PARAM_P);
        ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_HALF);
        ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(3) + 68);
        ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 64);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(3) + 60);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 56);
        R(3) = gm_u32(sp + 8);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
        stfs(base, sp + 36, ctx->f[1].d); stfs(base, sp + 32, ctx->f[0].d);     /* (the centre) */
        BL(0x800604CCu, getRemotePlayer__6dAudioFi_80069530);
        NV_R(30, gm_u32(SND_MAP_P)); NV_R(31, R(3));
        R(3) = sp + 24; R(4) = sp + 32; BL(0x800604E0u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(30); R(6) = R(31); R(5) = sp + 24; R(4) = SE_1UP_A;
        BL(0x800604F4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = gm_u32(sp + 8);
        BL(0x800604FCu, getRemotePlayer__6dAudioFi_80069530);
        NV_R(31, gm_u32(SND_MAP_P)); NV_R(30, R(3));
        R(3) = sp + 16; R(4) = sp + 32; BL(0x80060510u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(31); R(6) = R(30); R(5) = sp + 16; R(4) = SE_1UP_B;
        BL(0x80060524u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = gm_u32(sp + 8) << 2; R(5) = gm_u32(REST_MAX_P);
    R(4) = gm_u32(PY_TYPE + R(0)); R(3) = PY_REST;
    R(0) = R(4) << 2; R(0) = gm_u32(PY_REST + R(0));
    R(6) = R(29) + R(0);
    if (CMPS(R(6), R(5)) >= 0) R(6) = R(5);
    R(3) = PY_REST; R(0) = R(4) << 2;
    gm_set_u32(PY_REST + R(0), R(6));
}
/* (by use: incRestAll(n): a life each for every player taking part, with the jingle) */
static void py_incRestAll(GM_CTX, uint32_t n) {
    I2_FN(0x80060590u);
    NV_R(31, PY_ENTRY); NV_R(29, n);
    for (NV_R(30, 0);;) {
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) { R(3) = R(30); R(5) = R(29); R(4) = 1; ctx->lr = 0x800605D4u; py_addRest(GM_PASS, R(3), R(4), R(5)); }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* decRest(player): a life lost, with the miss sound; returns the lives left (0 also when there
   were none to lose). Mario's character losing one ends the no-cap bonus. */
static uint32_t py_decRest(GM_CTX, uint32_t p) {
    I2_FN(0x80060600u);
    gptr sp = FRAME_SP;
    gm_set_u32(sp + 8, p); R(3) = sp + 8;
    ctx->lr = 0x80060618u; py_changeItemKinopioPlrNo(GM_PASS, R(3));
    R(3) = gm_u32(sp + 8);
    BL(0x80060620u, getRemotePlayer__6dAudioFi_80069530);
    R(5) = R(3); R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = SE_MISS;
    BL(0x80060630u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u32(sp + 8) << 2; R(4) = PY_TYPE; R(3) = PY_REST;
    R(0) = gm_u32(PY_TYPE + R(0)); R(4) = R(0) << 2;
    R(5) = gm_u32(PY_REST + R(4));
    if (CMPS(R(5), 0) <= 0) { R(3) = 0; return 0; }
    int was_mario = CMPS(R(0), 0) == 0;
    R(0) = R(5) - 1; gm_set_u32(PY_REST + R(4), R(0));
    if (was_mario) { R(0) = 0; gm_set_u32(PY_BONUS_NO_CAP, 0); }    /* (character 0, Mario) */
    R(3) = R(5) - 1;
    return R(3);
}
/* addScore(points, player): the score (at most 999999999); a player's points also go to the HUD */
static void py_addScore(GM_CTX, uint32_t points, uint32_t p) {
    I2_FN(0x80060690u);
    gptr sp = FRAME_SP;
    NV_R(31, points);
    R(0) = gm_u32(PY_SCORE); R(5) = gm_u32(SCORE_MAX_P);
    R(0) = points + R(0);
    gm_set_u32(sp + 8, p);
    if (CMPS(R(0), R(5)) >= 0) R(0) = R(5);
    int nobody = CMPU(p, 3) > 0;
    gm_set_u32(PY_SCORE, R(0));
    if (nobody) return;
    R(3) = sp + 8;
    ctx->lr = 0x800606D4u; py_changeItemKinopioPlrNo(GM_PASS, R(3));
    R(3) = gm_u32(GAME_COM_P); R(4) = R(31); R(5) = gm_u32(sp + 8);
    GM_CALLV(0x800606E4u, A_COM_SCORE, 0);
}
/* (by use: incCoin(player): a coin; the 100th of all the characters' coins together gives each
   player in play a life instead (or its points, under the star) and empties them) */
static void py_incCoin(GM_CTX, uint32_t p) {
    I2_FN(0x80060250u);
    gptr sp = FRAME_SP;
    gm_set_u32(sp + 8, p);
    NV_R(31, PY_BSS);
    R(3) = sp + 8; ctx->lr = 0x80060278u; py_changeItemKinopioPlrNo(GM_PASS, R(3));
    R(3) = gm_u32(GAME_COM_P); R(4) = gm_u32(sp + 8);
    GM_CALLV(0x80060284u, A_COM_COIN, 0);
    ctx->lr = 0x80060288u; py_getCoinAll(GM_PASS);
    R(0) = gm_u32(COIN_MAX_P);
    if (CMPS(R(3), R(0)) < 0) {
        R(0) = gm_u32(sp + 8) << 2; R(3) = PY_TYPE; R(4) = PY_COIN;
        R(0) = gm_u32(PY_TYPE + R(0)); R(5) = R(0) << 2;
        R(3) = gm_u32(PY_COIN + R(5)); R(0) = R(3) + 1; gm_set_u32(PY_COIN + R(5), R(0));
        R(11) = sp + 64;                        /* (the epilogue's _restgpr) */
        return;
    }
    NV_R(28, 1);
    ctx->lr = 0x8006029Cu; py_getEntryNum(GM_PASS);
    /* (r0 = (r3 == 1) the PowerPC way: xori / srawi / and / subf / rlwinm) */
    {
        int32_t v = (int32_t)(R(3) ^ 1u);
        ctx->xer_ca = v < 0 && ((uint32_t)v & 1u) != 0; R(4) = (uint32_t)(v >> 1);
        R(0) = (uint32_t)v & R(3); R(0) = R(4) - R(0); R(0) = (R(0) >> 31) & 1; CR0(ctx, R(0));
    }
    if (R(0)) {                                 /* (one player alone: the 1-up sounds here, at the screen's centre) */
        R(3) = gm_u32(BG_PARAM_P); NV_R(29, PY_ENTRY);
        ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_HALF); NV_R(28, 0);
        ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(3) + 68); NV_R(27, 0);
        ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 64); NV_R(30, 0);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
        ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(3) + 60);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 56);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
        stfs(base, sp + 36, ctx->f[1].d); stfs(base, sp + 32, ctx->f[0].d);
        for (;;) {
            R(0) = gm_u32(R(29));
            if (CMPS(R(0), 0) != 0) { R(3) = R(30); BL(0x80060308u, getRemotePlayer__6dAudioFi_80069530); NV_R(27, R(27) | R(3)); }
            NV_R(30, R(30) + 1); NV_R(29, R(29) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, gm_u32(SND_MAP_P));
        R(3) = sp + 24; R(4) = sp + 32; BL(0x8006032Cu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(30); R(6) = R(27); R(5) = sp + 24; R(4) = SE_COIN_1UP_A;
        BL(0x80060340u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        NV_R(30, gm_u32(SND_MAP_P));
        R(3) = sp + 16; R(4) = sp + 32; BL(0x80060350u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(30); R(6) = R(27); R(5) = sp + 16; R(4) = SE_COIN_1UP_B;
        BL(0x80060364u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = (uint32_t)-(int32_t)R(28); NV_R(30, PY_ENTRY); R(0) = R(0) | R(28); NV_R(27, 0);
    NV_R(29, (R(0) >> 31) & 1);                 /* (the life's own jingle: not when it already played) */
    for (;;) {
        R(0) = gm_u32(R(30));
        if (CMPS(R(0), 0) != 0) {
            int life = 1;
            if (CMPS(py_getPlayer(GM_PASS, 0x8006038Cu, R(27)), 0) != 0) {
                R(4) = PL_FLAG_STAR; BL(0x8006039Cu, hle_testFlag__10daPlBase_cFi);
                life = CMPS(R(3), 0) != 0;
            }
            if (life) { R(3) = R(27); R(5) = R(29); R(4) = 1; ctx->lr = 0x800603CCu; py_addRest(GM_PASS, R(3), R(4), R(5)); }
            else {                              /* (flag 4 clear: the 1-up as points) */
                R(3) = gm_u32(SCORE_MNG_P); R(5) = R(27); R(6) = R(28); R(4) = 8;
                BL(0x800603B8u, hle_fn_800e25a0__11dScoreMng_cFUlii);
            }
        }
        NV_R(27, R(27) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    /* the coins of the four players' characters: none */
    R(3) = PY_TYPE; R(0) = gm_u32(PY_TYPE); R(4) = gm_u32(PY_TYPE + 4); R(5) = PY_COIN;
    R(8) = gm_u32(PY_TYPE + 8); R(0) <<= 2; R(7) = gm_u32(PY_TYPE + 12); R(6) = 0;
    gm_set_u32(PY_COIN + R(0), 0);
    R(4) <<= 2; R(3) = R(8) << 2; R(0) = R(7) << 2;
    gm_set_u32(PY_COIN + R(4), 0); gm_set_u32(PY_COIN + R(3), 0); gm_set_u32(PY_COIN + R(0), 0);
    R(11) = sp + 64;
}

/* ================================================================== music */
/* (by use: setCourseInStarBGM: the star music again after a course-in, if it was on; a tail call) */
static void py_setCourseInStarBGM(GM_CTX) {
    R(0) = gm_u32(PY_BGM_STATE) & 1; CR0(ctx, R(0));
    if (!R(0)) return;
    R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = BGM_STAR;
    fn_8019bd90__11SndSceneMgrFi_8019BC50(ctx, base);
}
/* startStarBGM / startYoshiBGM: the music on, once (tail calls) */
static void py_startBGM(GM_CTX, uint32_t flag, uint32_t snd) {
    R(3) = gm_u32(PY_BGM_STATE); R(0) = R(3) & flag; CR0(ctx, R(0));
    if (R(0)) return;
    R(0) = R(3) | flag; gm_set_u32(PY_BGM_STATE, R(0));
    R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = snd;
    fn_8019bd90__11SndSceneMgrFi_8019BC50(ctx, base);
}
/* stopStarBGM: off when no player's star has a second (60 frames) or more left */
static void py_stopStarBGM(GM_CTX) {
    I2_FN(0x80060750u);
    R(0) = gm_u32(PY_BGM_STATE) & 1; CR0(ctx, R(0));
    if (!R(0)) return;
    for (NV_R(31, 0);;) {
        if (CMPS(py_getPlayer(GM_PASS, 0x80060778u, R(31)), 0) != 0) {
            R(0) = gm_u32(R(3) + PL_STAR_TIMER);
            if (CMPS(R(0), 60) >= 0) return;
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(PY_BGM_STATE); R(4) = BGM_STAR; R(3) = gm_u32(SND_SCENE_MGR_P);
    R(0) &= ~1u; gm_set_u32(PY_BGM_STATE, R(0));
    BL(0x800607B0u, fn_8019be60__11SndSceneMgrFi_8019BD20);
}
/* stopYoshiBGM: off when nobody rides a Yoshi */
static void py_stopYoshiBGM(GM_CTX) {
    I2_FN(0x80060860u);
    R(0) = gm_u32(PY_BGM_STATE) & 2; CR0(ctx, R(0));
    if (!R(0)) return;
    for (NV_R(31, 0);;) {
        if (CMPS(py_getPlayer(GM_PASS, 0x80060888u, R(31)), 0) != 0) {
            R(4) = PL_FLAG_YOSHI_RIDE; BL(0x80060898u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) return;
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(PY_BGM_STATE); R(4) = BGM_YOSHI; R(3) = gm_u32(SND_SCENE_MGR_P);
    R(0) &= ~2u; gm_set_u32(PY_BGM_STATE, R(0));
    BL(0x800608C4u, fn_8019be60__11SndSceneMgrFi_8019BD20);
}
/* startMissBGM(player): the miss music, unless the player is the rescued Toad (rt_retro.c wraps
   this entry: an SMB1 player has its own) */
static void py_startMissBGM(GM_CTX, uint32_t p) {
    I2_FN(0x800607D0u);
    int none = CMPS(py_getPlayer(GM_PASS, 0x800607E4u, p), 0) == 0;
    NV_R(31, R(3));
    if (none) return;
    vcall(0x80060800u, R(3), VT_IS_ITEM_KINOPIO);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = gm_u32(R(31) + PL_MISS_BGM);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = gm_u32(SND_SCENE_MGR_P);
    BL(0x8006081Cu, fn_8019C330);
}
/* (by use: setLoneBGM: one player taking part and only one in play - the lone player's music on;
   more in play - off) */
static void py_setLoneBGM(GM_CTX) {
    I2_FN(0x800608E0u);
    ctx->lr = 0x800608F0u; py_getEntryNum(GM_PASS);
    {   int32_t v = (int32_t)(R(3) ^ 1u);                  /* (r0 = r3 == 1: xori / srawi / and / subf / rlwinm) */
        ctx->xer_ca = v < 0 && ((uint32_t)v & 1u) != 0; R(4) = (uint32_t)(v >> 1);
        R(0) = (uint32_t)v & R(3); R(0) = R(4) - R(0); R(0) = (R(0) >> 31) & 1; CR0(ctx, R(0)); }
    if (!R(0)) return;
    R(0) = gm_u32(PY_NUM);
    if (CMPS(R(0), 1) <= 0) {
        R(3) = gm_u32(PY_BGM_STATE); R(0) = R(3) & 4; CR0(ctx, R(0));
        if (R(0)) return;
        R(0) = R(3) | 4; gm_set_u32(PY_BGM_STATE, R(0));
        R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = BGM_LONE;
        BL(0x80060934u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
        return;
    }
    R(3) = gm_u32(PY_BGM_STATE); R(0) = R(3) & 4; CR0(ctx, R(0));
    if (!R(0)) return;
    R(0) = R(3) & ~4u; gm_set_u32(PY_BGM_STATE, R(0));
    R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = BGM_LONE;
    BL(0x80060958u, fn_8019be60__11SndSceneMgrFi_8019BD20);
}

/* ================================================================== the frame's last steps */
/* (by use: executeLastPlayer / executeLastAll: the Yoshis', then the players' last step - virtual
   216 / 220) */
static void py_executeLast(GM_CTX, uint32_t fn, uint32_t slot) {
    I2_FN(fn); /* FNADDR 0x80060970 0x80060A10 */
    const uint32_t d = fn - 0x80060970u;        /* (the same code at both addresses - and the same prologue,
                                                   so GM_FN's per-site cache of the first is right for both) */
    NV_R(31, PY_YOSHI_ID);
    for (NV_R(30, 0);;) {
        R(3) = gm_u32(R(31));
        BL(0x80060998u + d, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) vcall(0x800609B0u + d, R(3), slot);
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    for (NV_R(30, 0);;) {
        if (CMPS(py_getPlayer(GM_PASS, 0x800609CCu + d, R(30)), 0) != 0) vcall(0x800609E4u + d, R(3), slot);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* ================================================================== quakes and Yoshis to spare
   (setHipAttackQuake: a ground pound's quake; in versus play it shakes the others) */
/* (by use: deleteFarYoshi: the free Yoshi (no rider, not on its way out, flag 185) farthest
   from the screen's centre goes, to make room; returns whether one did) */
static uint32_t py_deleteFarYoshi(GM_CTX) {
    I2_FN(0x80060AB0u);
    gptr sp = FRAME_SP;
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_HALF);
    NV_FL(31, ldfs(base, F_YOSHI_DIST));
    NV_R(31, PY_YOSHI_ID); NV_R(29, 0); NV_R(28, 0);
    R(3) = gm_u32(BG_PARAM_P);
    ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(3) + 68);
    ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 64);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(3) + 60);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(3) + 56);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    stfs(base, sp + 28, ctx->f[1].d); stfs(base, sp + 24, ctx->f[0].d);         /* (the centre) */
    for (;;) {
        R(3) = gm_u32(R(31));
        BL(0x80060B20u, hle_search__7fBase_cFUi);
        int found = CMPS(R(3), 0) != 0;
        NV_R(30, R(3));
        if (found && (R(0) = gm_u8(R(3) + YS_DELETING), CMPS(R(0), 0) == 0)) {
            vcall(0x80060B48u, R(3), VT_YOSHI_PLR_NO);
            R(0) = (uint32_t)(int8_t)gm_u8(R(3));
            if (CMPS(R(0), -1) == 0) {
                R(3) = R(30); R(4) = PL_FLAG_NO_YOSHI_DEL;
                BL(0x80060B64u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(30) + 176);
                    ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(30) + 172);
                    ctx->f[1].d = ctx->ps1[1] = ldfs(base, sp + 28);
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 24);
                    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[3].d);
                    stfs(base, sp + 16, ctx->f[2].d);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
                    stfs(base, sp + 20, ctx->f[3].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[4].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[2].d);
                    stfs(base, sp + 8, ctx->f[2].d); stfs(base, sp + 12, ctx->f[4].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
                    BL(0x80060BA4u, sqrt__Q23EGG7Math_f_Ff_802BE470);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
                    if (CR_BIT(ctx, 1)) { ctx->f[31].u = ctx->f[1].u; NV_R(29, R(30)); }   /* (fmr: ps0 only) */
                }
            }
        }
        NV_R(28, R(28) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(29), 0) == 0) { R(3) = 0; return 0; }
    R(3) = R(29); BL(0x80060BD4u, hle_Delete__7fBase_cFv);
    R(3) = 1;
    return 1;
}
/* (by use: setHipAttackSpecialEffect: for each player newly shaken - quake timer running, no
   effect yet - the versus ground-pound effects at the player (or its Yoshi) and a rumble) */
static void py_setHipAttackSpecialEffect(GM_CTX) {
    I2_FN(0x80060DB0u);
    gptr sp = FRAME_SP;
    R(3) = gm_u32(SND_SCENE_MGR_P); BL(0x80060DD4u, fn_8019C4E0);
    NV_R(28, PY_QUAKE_TIMER); NV_R(27, PY_QUAKE_EFFECT);
    NV_FL(31, ldfs(base, F_EFFECT_Z));
    NV_R(26, 0); NV_R(29, 1); NV_R(30, 0x80310000u); NV_R(31, 0x80310000u);
    for (;;) {
        R(0) = gm_u32(R(28));
        if (CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(27)), CMPS(R(0), 0) == 0)) {
            gm_set_u32(R(27), R(29));
            int none = CMPS(py_getPlayer(GM_PASS, 0x80060E1Cu, R(26)), 0) == 0;
            NV_R(25, R(3));
            if (!none) {
                R(4) = PL_FLAG_YOSHI_RIDE; BL(0x80060E30u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) { R(3) = R(25); BL(0x80060E40u, hle_getYoshi__7dAcPy_cFv); NV_R(25, R(3)); }
                if (CMPS(R(25), 0) != 0) {
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(25) + 172);
                    R(3) = EF_VS_HIPATTACK; stfs(base, sp + 8, ctx->f[0].d);
                    R(5) = sp + 8; R(4) = 0; R(6) = 0;
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(25) + 176); R(7) = 0;
                    stfs(base, sp + 12, ctx->f[0].d);
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(25) + 180);
                    stfs(base, sp + 16, ctx->f[0].d);
                    BL(0x80060E7Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    stfs(base, sp + 16, ctx->f[31].d);
                    R(3) = EF_VS_HIPATTACK2; R(5) = sp + 8; R(4) = 0; R(6) = 0; R(7) = 0;
                    BL(0x80060E98u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = gm_u32(QUAKE_P); R(4) = (uint32_t)(int8_t)R(26); R(5) = 3; R(6) = 3; R(7) = 18; R(8) = 0;
                    BL(0x80060EB4u, hle_fn_800D8B00);
                }
            }
        }
        NV_R(26, R(26) + 1); NV_R(27, R(27) + 4);
        int more = CMPS(R(26), 4) < 0;
        NV_R(28, R(28) + 4);
        if (!more) break;
        GM_LOOP();
    }
    R(11) = sp + 64;                            /* (the epilogue's _restgpr base) */
}
/* setHipAttackQuake(type, player): type 2 a rumble only; type 1 / 0 a quake - in versus play
   (VS_MODE clear) a ground pound shakes the other players instead: their quake timers start,
   the sound for how many were hit, their effects */
static void py_setHipAttackQuake(GM_CTX, uint32_t type, uint32_t p) {
    I2_FN(0x80060C10u);
    int none = CMPS(p, (uint32_t)-1) == 0;
    R(8) = PY_BSS;
    if (none) return;
    if (CMPS(type, 2) == 0) {
        R(3) = gm_u32(QUAKE_P); R(4) = (uint32_t)(int8_t)p; R(5) = QUAKE_SHOCK_VS; R(6) = 0; R(7) = 0;
        BL(0x80060C4Cu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        return;
    }
    R(0) = gm_u8(VS_MODE); R(9) = (p << 2) & 0x3FC; R(6) = PY_QUAKE_TIMER; R(7) = 5;
    int vs = CMPS(R(0), 0) == 0;
    R(5) = PY_QUAKE_EFFECT; R(0) = 0;
    gm_set_u32(PY_QUAKE_TIMER + R(9), 5);
    R(10) = 0;
    gm_set_u32(PY_QUAKE_EFFECT + R(9), 0);
    if (vs) {
        for (uint32_t q = 0; q < 4; q++) {      /* (unrolled: no polls) */
            R(0) = q;
            if (CMPS(R(0), p) == 0) continue;
            R(0) = gm_u32(PY_QUAKE_TIMER + 4 * q);
            if (CMPS(R(0), 0) == 0) continue;
            gm_set_u32(PY_QUAKE_TIMER + 4 * q, R(7));
            R(10) = q == 0 ? 1 : R(10) + 1;
        }
    }
    if (CMPS(R(10), 0) != 0) {
        R(0) = (uint32_t)(int8_t)gm_u8(QUAKE_SND_DONE); CR0(ctx, R(0));
        if (!R(0)) {                            /* (the local static table, once) */
            R(4) = QUAKE_SNDS; R(6) = 338; R(5) = 337; R(3) = 336; R(0) = 1;
            gm_set_u32(QUAKE_SNDS, 338); gm_set_u32(QUAKE_SNDS + 4, 337); gm_set_u32(QUAKE_SNDS + 8, 336);
            gm_set_u8(QUAKE_SND_DONE, 1);
        }
        R(0) = R(10) - 1;
        if (CMPU(R(0), 2) <= 0) {
            R(0) <<= 2; R(4) = QUAKE_SNDS; R(3) = gm_u32(SND_AUDIO_MGR_P); R(5) = SE_QUAKE;
            R(4) = gm_u32(QUAKE_SNDS + R(0));
            BL(0x80060D58u, fn_80195370);
        }
        ctx->lr = 0x80060D5Cu; py_setHipAttackSpecialEffect(GM_PASS);
        return;
    }
    if (CMPS(type, 1) == 0) {
        R(3) = gm_u32(QUAKE_P); R(4) = (uint32_t)(int8_t)p; R(5) = 3; R(6) = 3; R(7) = 0; R(8) = 0;
        BL(0x80060D84u, hle_fn_800D8B00);
        return;
    }
    R(3) = gm_u32(QUAKE_P); R(4) = (uint32_t)(int8_t)p; R(5) = QUAKE_SHOCK_HIP; R(6) = 0; R(7) = 0;
    BL(0x80060DA0u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
}
/* (by use: yoshiToFront(yoshi): the Yoshi becomes 0 in the order, those that were before it move back one) */
static void py_yoshiToFront(GM_CTX, gptr yoshi) {
    I2_FN(0x80060FE0u);
    R(0) = 0; NV_R(30, PY_YOSHI_ID); NV_R(29, 0); NV_R(28, yoshi);
    NV_R(31, gm_u8(yoshi + YS_ORDER)); gm_set_u8(yoshi + YS_ORDER, 0);
    for (;;) {
        R(3) = gm_u32(R(30)); R(0) = gm_u32(R(28));
        if (CMPS(R(3), R(0)) != 0) {
            BL(0x8006102Cu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = gm_u8(R(3) + YS_ORDER);
                if (CMPU(R(31), R(4)) > 0) { R(0) = R(4) + 1; gm_set_u8(R(3) + YS_ORDER, (uint8_t)R(0)); }
            }
        }
        NV_R(29, R(29) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (by use: setYoshiOrder(yoshi): a new Yoshi takes the first order number the others don't use,
   then goes to the front) */
static void py_setYoshiOrder(GM_CTX, gptr yoshi) {
    I2_FN(0x80060F20u);
    gptr sp = FRAME_SP;
    R(0) = 0; gm_set_u32(sp + 8, 0);            /* (u8 used[4]) */
    NV_R(27, yoshi); NV_R(29, PY_YOSHI_ID); NV_R(31, sp + 8); NV_R(28, 0); NV_R(30, 1);
    for (;;) {
        R(3) = gm_u32(R(29)); R(0) = gm_u32(R(27));
        if (CMPS(R(3), R(0)) != 0) {
            BL(0x80060F68u, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) { R(0) = gm_u8(R(3) + YS_ORDER); gm_set_u8(R(31) + R(0), (uint8_t)R(30)); }
        }
        NV_R(28, R(28) + 1); NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = 4; R(3) = sp + 8; R(4) = 0; ctx->ctr = 4;
    for (;;) {
        R(0) = gm_u8(R(3));
        if (CMPS(R(0), 0) == 0) {
            gm_set_u8(R(27) + YS_ORDER, (uint8_t)R(4)); R(3) = R(27);
            ctx->lr = 0x80060FB0u; py_yoshiToFront(GM_PASS, R(3));
            break;
        }
        R(3)++; R(4)++;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* ================================================================== checks */
/* (by use: checkBonusNoCap: Mario's character with 99 lives - no cap on extra lives) */
static void py_checkBonusNoCap(GM_CTX) {
    R(3) = 0x80350000u; R(4) = 0; R(0) = gm_u32(PY_REST);
    gm_set_u32(PY_BONUS_NO_CAP, 0);
    if (CMPS(R(0), 99) < 0) return;
    R(0) = 1; gm_set_u32(PY_BONUS_NO_CAP, 1);
}
/* (by use: isPlayerExecStop(player): the player's actor is stopped by the current stop kind) */
static uint32_t py_isPlayerExecStop(GM_CTX, uint32_t p) {
    I2_FN(0x80061080u);
    R(4) = gm_u32(INFO_P); R(0) = gm_u8(R(4) + INFO_NO_PLAYERS);
    if (CMPS(R(0), 0) != 0) { R(3) = 0; return 0; }
    R(3) = p; BL(0x800610A8u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u8(EXEC_STOP); R(0) = gm_u8(R(3) + PL_EXEC_STOP_MASK);
        R(0) = R(4) & R(0); CR0(ctx, R(0));
        if (R(0)) { R(3) = 1; return 1; }
    }
    R(3) = 0;
    return 0;
}
/* checkPlayer(player): the player is in play (the inline of d_a_player_manager.hpp, out of line) */
static uint32_t py_checkPlayer(GM_CTX, uint32_t p) {
    R(0) = p & 0xFF; R(3) = 1; R(4) = gm_u8(PY_ACT_INFO);
    R(0) = bit(R(0)); R(3) = R(4) & R(0);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = (R(0) >> 31) & 1;
    return R(3);
}
/* isCreateBalloon(player): the player comes in in a bubble - its character's item says so, or
   it has no lives */
static uint32_t py_isCreateBalloon(GM_CTX, uint32_t p) {
    R(5) = PY_BSS; R(0) = p << 2; R(3) = PY_TYPE;
    R(0) = gm_u32(PY_TYPE + R(0)); R(3) = PY_CREATE_ITEM; R(4) = R(0) << 2;
    R(0) = gm_u32(PY_CREATE_ITEM + R(4)) & 4; CR0(ctx, R(0));
    if (!R(0)) {
        R(3) = PY_REST; R(0) = gm_u32(PY_REST + R(4));
        if (CMPS(R(0), 0) > 0) { R(3) = 0; return 0; }
    }
    R(3) = 1;
    return 1;
}
/* (by use: checkCorrectCreateInfo: what a save may have left out of range - characters (0-3),
   power-ups (0-6; an item other than a bubble keeps only the power-up's low bit), lives (0-99:
   else 5), the coins together (over 99: none), the rescued Toad's power-up, the score) */
static void py_checkCorrectCreateInfo(GM_CTX) {
    I2_FN(0x80061160u);
    R(12) = 0; R(8) = 0; R(0) = 2; R(3) = 5; NV_R(31, PY_BSS);
    R(10) = gm_u32(REST_MAX_P); R(9) = PY_TYPE; R(7) = PY_MODE; R(5) = PY_CREATE_ITEM; R(4) = PY_REST;
    ctx->ctr = 2;
    for (;;) {                                  /* (two players a pass) */
        for (uint32_t k = 0; k < 8; k += 4) {
            R(0) = gm_u32(R(9) + k);
            if (CMPU(R(0), 3) > 0) gm_set_u32(R(9) + k, R(8));
            R(0) = gm_u32(R(9) + k) << 2;
            R(11) = gm_u32(R(7) + R(0));
            if (CMPU(R(11), 6) > 0) gm_set_u32(R(7) + R(0), R(8));
            R(0) = gm_u32(R(9) + k); R(6) = R(0) << 2;
            R(0) = gm_u32(R(5) + R(6)) & 0xE; CR0(ctx, R(0));
            if (R(0)) { R(0) = R(11) & 1; gm_set_u32(R(5) + R(6), R(0)); }
            R(6) = gm_u32(R(9) + k); R(0) = R(6) << 2;
            R(0) = gm_u32(R(4) + R(0));
            if (CMPS(R(0), 0) < 0 || CMPS(R(0), R(10)) > 0) { R(0) = R(6) << 2; gm_set_u32(R(4) + R(0), R(3)); }
        }
        R(9) += 8; R(12)++;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(PY_KINOPIO_MODE);
    if (CMPU(R(0), 6) > 0) { R(0) = 0; gm_set_u32(PY_KINOPIO_MODE, 0); }
    ctx->lr = 0x80061294u; py_getCoinAll(GM_PASS);
    R(0) = gm_u32(COIN_MAX_P);
    if (CMPS(R(3), R(0)) > 0) {
        R(3) = PY_TYPE; R(0) = gm_u32(PY_TYPE); R(4) = gm_u32(PY_TYPE + 4); R(5) = PY_COIN;
        R(8) = gm_u32(PY_TYPE + 8); R(0) <<= 2; R(7) = gm_u32(PY_TYPE + 12); R(6) = 0;
        gm_set_u32(PY_COIN + R(0), 0);
        R(4) <<= 2; R(3) = R(8) << 2; R(0) = R(7) << 2;
        gm_set_u32(PY_COIN + R(4), 0); gm_set_u32(PY_COIN + R(3), 0); gm_set_u32(PY_COIN + R(0), 0);
    }
    R(3) = gm_u32(SCORE_MAX_P); R(0) = gm_u32(PY_SCORE);
    if (CMPS(R(0), R(3)) > 0) gm_set_u32(PY_SCORE, R(3));
}

/* ================================================================== the course's players
   createCourseInit: the players' actors at the course's start. Through a pipe / door kind of
   entrance all four at the entrance, facing the screen's middle; in Free Mode / Coin Battle at
   fixed places; else in a line from the start position - in order, or in an order shuffled by a
   random key per player (an insertion into a 4-slot list) - the line centred on the players who
   don't come in in a bubble, 24 apart. */
static void py_createCourseInit(GM_CTX) {
    I2_FN(0x8005EF50u);
    gptr sp = FRAME_SP;
    NV_R(29, PY_START_TABLES); NV_R(30, gm_u32(STAGE_P));
    ctx->lr = 0x8005EF7Cu; py_getStartGotoKind(GM_PASS);
    NV_R(31, R(3) & 0xFF); CR0(ctx, R(31));
    if (R(31) != 0 && CMPS(R(31), 1) != 0 && CMPS(R(31), 23) != 0) {
        /* an entrance the players come out of together */
        R(3) = gm_u32(DEMO_MNG_P); GM_CALLV(0x8005EF9Cu, 0x8005D280u, 1, R(3));
        R(4) = gm_u8(R(30) + ST_FILE); R(3) = sp + 92; R(5) = gm_u8(R(30) + ST_NEXT_GOTO);
        ctx->lr = 0x8005EFACu; py_getPlayerSetPos(GM_PASS, R(3), R(4), R(5));
        GM_CALLV(0x8005EFB0u, 0x800B30C0u, 0);                           /* (f1: the screen's middle) */
        ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 92);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, CR_BIT(ctx, 0) | CR_BIT(ctx, 2));              /* (cror: <=) */
        NV_R(29, CR_BIT(ctx, 2) ? 0 : 1);                                 /* (right of the middle: facing left) */
        for (NV_R(28, 0);;) {
            R(3) = R(28); R(5) = R(31); R(6) = R(29); R(4) = sp + 92;
            ctx->lr = 0x8005EFE4u; py_create(GM_PASS, R(3), R(4), R(5), R(6));
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 4) >= 0) break;
            GM_LOOP();
        }
        R(11) = sp + 144;
        return;
    }
    R(3) = gm_u32(DEMO_MNG_P); GM_CALLV(0x8005EFFCu, 0x8005B4A0u, 1, R(3));
    ctx->lr = 0x8005F000u; py_decideCtrlPlrNo(GM_PASS);
    R(0) = gm_u8(VS_MODE);
    if (CMPS(R(0), 0) != 0) {
        /* Free Mode / Coin Battle: each player at its own place, facing the middle */
        R(4) = gm_u8(R(30) + ST_FILE); R(3) = sp + 80; R(5) = gm_u8(R(30) + ST_NEXT_GOTO);
        ctx->lr = 0x8005F01Cu; py_getPlayerSetPos(GM_PASS, R(3), R(4), R(5));
        ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_FREE_X);
        NV_R(30, FREE_X_OFFSETS); stfs(base, sp + 80, ctx->f[0].d); NV_R(29, FREE_Y_OFFSETS);
        NV_FL(31, ldfs(base, F_ZERO));
        for (NV_R(28, 0);;) {
            ctx->f[3].d = ctx->ps1[3] = ldfs(base, R(30)); R(3) = R(28);
            ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 80); R(5) = R(31);
            ctx->f[2].d = ctx->ps1[2] = ldfs(base, sp + 84);
            cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[31].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(29));
            ctx->f[3].d = ctx->ps1[3] = ldfs(base, sp + 88); R(4) = sp + 68;
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
            stfs(base, sp + 68, ctx->f[0].d); stfs(base, sp + 72, ctx->f[1].d); stfs(base, sp + 76, ctx->f[3].d);
            R(0) = (ctx->cr >> 31) & 1; R(0) = cntlzw(R(0)); R(6) = i2_rotl(R(0), 27) & 0xFF;   /* (mfcr ...: offset not negative) */
            ctx->lr = 0x8005F080u; py_create(GM_PASS, R(3), R(4), R(5), R(6));
            NV_R(28, R(28) + 1); NV_R(29, R(29) + 4);
            int more = CMPS(R(28), 4) < 0;
            NV_R(30, R(30) + 4);
            if (!more) break;
            GM_LOOP();
        }
        R(11) = sp + 144;
        return;
    }
    /* a line from the start position */
    R(4) = gm_u8(R(30) + ST_FILE); R(3) = sp + 56; R(5) = gm_u8(R(30) + ST_NEXT_GOTO);
    ctx->lr = 0x8005F0A8u; py_getPlayerSetPos(GM_PASS, R(3), R(4), R(5));
    R(3) = gm_u8(R(30) + ST_FILE);
    ctx->lr = 0x8005F0B0u; py_getCdFile(GM_PASS, R(3));
    R(0) = gm_u8(RESCUE_ON); R(3) = gm_u32(R(3) + FILE_AREA);
    int rescue = CMPS(R(0), 0) != 0;
    NV_R(30, gm_u8(R(3) + 17));                                           /* (facing: 0 right) */
    if (rescue) {
        R(5) = gm_u32(INFO_P); R(0) = gm_u32(R(5) + INFO_COURSE_MODE);
        if (CMPS(R(0), 0) >= 0) {               /* (restarting a rescue course: where it was left) */
            R(4) = gm_u32(R(5) + INFO_RESTART_POS); R(3) = gm_u32(R(5) + INFO_RESTART_POS + 4); R(0) = gm_u32(R(5) + INFO_RESTART_POS + 8);
            gm_set_u32(sp + 8, R(4)); gm_set_u32(sp + 12, R(3));
            ctx->f[2].d = ctx->ps1[2] = ldfs(base, sp + 8);
            gm_set_u32(sp + 16, R(0));
            ctx->f[1].d = ctx->ps1[1] = ldfs(base, sp + 12);
            ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 16);
            stfs(base, sp + 56, ctx->f[2].d); stfs(base, sp + 60, ctx->f[1].d); stfs(base, sp + 64, ctx->f[0].d);
            R(0) = gm_u32(R(5) + INFO_RESTART_DIR); NV_R(30, R(0) & 1);
        }
    }
    /* the order: order[4] at sp + 40, starting empty (-1) */
    R(0) = gm_u32(ORDER_MODE); R(4) = EMPTY_ORDER; R(6) = gm_u32(EMPTY_ORDER); R(5) = gm_u32(EMPTY_ORDER + 4);
    int in_order = CMPS(R(0), 2) == 0;
    R(3) = gm_u32(EMPTY_ORDER + 8); R(0) = gm_u32(EMPTY_ORDER + 12);
    gm_set_u32(sp + 40, R(6)); gm_set_u32(sp + 44, R(5)); gm_set_u32(sp + 48, R(3)); gm_set_u32(sp + 52, R(0));
    if (in_order) {
        R(5) = 0; R(4) = 1; R(3) = 2; R(0) = 3;
        gm_set_u32(sp + 40, 0); gm_set_u32(sp + 44, 1); gm_set_u32(sp + 48, 2); gm_set_u32(sp + 52, 3);
    } else {
        /* a random key per player (key[4] at sp + 24) ... */
        NV_FL(31, ldfs(base, F_KEY_BIAS)); NV_R(29, sp + 24);
        for (NV_R(28, 0);;) {
            BL(0x8005F170u, hle_rnd__8dGameComFv);                   /* (f1: 0..1) */
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d + ctx->f[1].d);
            NV_R(28, R(28) + 1);
            int more = CMPS(R(28), 4) < 0;
            stfs(base, R(29), ctx->f[0].d); NV_R(29, R(29) + 4);
            if (!more) break;
            GM_LOOP();
        }
        /* ... and each player inserted before the first slot that is empty or has a larger key */
        R(3) = sp + 24; R(7) = sp + 40; R(10) = R(3); R(4) = 0; R(5) = 0; R(9) = 0x80000000u;
        for (;;) {
            for (uint32_t k = 0; k < 4; k++) {  /* (unrolled: no polls) */
                R(0) = gm_u32(sp + 40 + 4 * k);
                if (k == 0) ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(3));
                if (CMPS(R(0), -1) == 0) { R(4) = k; break; }
                R(0) <<= 2; ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(10) + R(0));
                cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                if (CR_BIT(ctx, 0)) { R(4) = k; break; }
                /* (none of the four: r4 keeps the previous player's slot - the game's own way) */
            }
            cr_cmp_s(ctx, 1, (int32_t)R(4), 3); R(6) = 3;
            if (CR_BIT(ctx, 4)) {               /* (cr1.lt: the later ones move up a slot) */
                uint32_t a = R(4); NV_R(28, 3 - a); ctx->xer_ca = 3u >= a; R(8) = R(4) + 8;
                if (CMPS(R(28), 8) > 0) rt_fatal("daPyMng_c::createCourseInit: an 8-slot move in a 4-slot list");
                R(8) = R(6) << 2; R(11) = sp + 40; R(0) = R(6) - R(4); R(11) += R(8); ctx->ctr = R(0);
                if (CMPS(R(6), R(4)) > 0) {
                    for (;;) {
                        R(0) = gm_u32(R(11) - 4); R(6)--; gm_set_u32(R(11), R(0)); R(11) -= 4;
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
            R(0) = R(4) << 2; R(3) += 4; gm_set_u32(R(7) + R(0), R(5)); R(5)++;
            if (CMPS(R(5), 4) >= 0) break;
            GM_LOOP();
        }
    }
    /* the line: centred on the players who walk in (not in a bubble) */
    NV_R(29, PY_ENTRY); NV_R(28, 0);
    for (NV_R(27, 0);;) {
        R(0) = gm_u32(R(29));
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27); ctx->lr = 0x8005F3ACu; py_isCreateBalloon(GM_PASS, R(3));
            if (CMPS(R(3), 0) == 0) NV_R(28, R(28) + 1);
        }
        NV_R(27, R(27) + 1); NV_R(29, R(29) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = R(30) & 0xFF; CR0(ctx, R(0));
    int left = R(0) != 0;
    R(3) = R(28) - 1; R(0) = 0x43300000u; R(3) ^= 0x80000000u;
    gm_set_u32(sp + 108, R(3)); ctx->f[3].u = ld64(base, D_S2F); gm_set_u32(sp + 104, R(0));
    ctx->f[1].d = ctx->ps1[1] = ldfs(base, F_LINE_HALF); ctx->f[2].u = ld64(base, sp + 104);
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 56);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);          /* (walkers - 1) */
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = left ? frsp(ctx->f[0].d - ctx->f[1].d) : frsp(ctx->f[0].d + ctx->f[1].d);
    stfs(base, sp + 56, ctx->f[0].d);
    NV_FL(31, ldfs(base, F_LINE_GAP)); NV_R(29, sp + 40);
    for (NV_R(27, 0);;) {
        R(3) = gm_u32(R(29));
        if (CMPS(R(3), -1) != 0) {
            R(5) = R(31); R(4) = sp + 56; R(6) = R(30) & 0xFF;
            ctx->lr = 0x8005F464u; py_create(GM_PASS, R(3), R(4), R(5), R(6));
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(29)); ctx->lr = 0x8005F474u; py_isCreateBalloon(GM_PASS, R(3));
                if (CMPS(R(3), 0) == 0) {       /* (the next one a step further along) */
                    R(0) = R(30) & 0xFF; CR0(ctx, R(0));
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 56);
                    ctx->f[0].d = ctx->ps1[0] = R(0) ? frsp(ctx->f[0].d + ctx->f[31].d) : frsp(ctx->f[0].d - ctx->f[31].d);
                    stfs(base, sp + 56, ctx->f[0].d);
                }
            }
        }
        NV_R(27, R(27) + 1); NV_R(29, R(29) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 144;
}

/* ================================================================== a new stage, every frame */
/* (by use: isToadRescue: the u8 at TOAD_HOUSE_FLAG; and an empty function next to it) */
static uint32_t py_isToadRescue(GM_CTX) { R(3) = gm_u8(RESCUE_ON); return R(3); }
/* (by use: initStage: nobody in play, no players, the star timers off; the ones taking part come
   into play; a single player in a course with a Toad to rescue gets it as the first free player;
   the quakes, the music state and the stop flags cleared; the demo manager and the HUD told) */
/* RT_TEST_YOSHI=<color 0-3> (a directed test for dYoshiMdl_c, gm_yoshi_mdl.c, which no input
   reaches; inert without the variable - wm-coverage): player 1 starts every stage area on a Yoshi
   of that color - after checkCorrectCreateInfo (which drops CREATE_ITEM_YOSHI) at the stage's
   start, mCreateItem[its character] |= CREATE_ITEM_YOSHI (2) and m_yoshiColor[0] = color, as a
   pipe taken on Yoshi leaves them for the next area; dAcPy_c's creation then calls createYoshi. */
#define TEST_YOSHI_ITEM     0x2u
static void py_test_yoshi(void) {
    static int color = -2;
    if (color == -2) { const char *e = getenv("RT_TEST_YOSHI"); color = e && *e ? atoi(e) & 3 : -1; }
    if (color < 0) return;
    const gptr item = PY_CREATE_ITEM + 4 * (gm_u32(PY_TYPE) & 3);
    gm_set_u32(item, gm_u32(item) | TEST_YOSHI_ITEM);
    gm_set_u8(PY_YOSHI_COLOR, (uint8_t)color);
}
/* RT_TEST_LIVES=<n> (a directed test, inert without the variable - menu-file,
   HANDOFF_menu-file.md): every player starts each stage area with n lives (daPyMng_c::mRest), so
   a death with 1 left is a game over and the game over screen (dGameOver_c) plays. */
static void py_test_lives(void) {
    static int n = -1;
    if (n < 0) { const char *e = getenv("RT_TEST_LIVES"); n = e && *e ? atoi(e) : 0; }
    if (n <= 0) return;
    for (int i = 0; i < 4; i++) gm_set_u32(PY_REST + 4 * i, (uint32_t)n);
}
/* RT_TEST_POWERUP=<0-6> (a directed test, inert without the variable - dol-yoshi,
   HANDOFF_dol-yoshi.md): player 1's character starts each stage area with that power-up
   (mPlayerMode: 0 small, 1 Super, 2 Fire, 3 Mini, 4 Propeller, 5 Penguin, 6 Ice) - no input here
   picks up a Fire or Ice Flower, so the fireballs and iceballs never ran. */
static void py_test_powerup(void) {
    static int mode = -2;
    if (mode == -2) { const char *e = getenv("RT_TEST_POWERUP"); mode = e && *e ? atoi(e) : -1; }
    if (mode < 0 || mode > 6) return;
    gm_set_u32(PY_MODE + 4 * (gm_u32(PY_TYPE) & 3), (uint32_t)mode);
}
static void py_initStage(GM_CTX) {
    I2_FN(0x8005EB10u);
    gptr sp = FRAME_SP;
    NV_R(30, PY_BSS);
    ctx->lr = 0x8005EB30u; py_checkCorrectCreateInfo(GM_PASS);
    py_test_yoshi();
    py_test_lives();
    py_test_powerup();
    NV_R(31, 0); gm_set_u32(PY_NUM, 0); NV_R(27, 0); NV_R(29, PY_STAR_TIME);
    gm_set_u32(PY_CTRL_PLR_NO, 0); NV_R(28, PY_STAR_COUNT); gm_set_u8(PY_ACT_INFO, 0);
    for (;;) {
        R(3) = R(27); R(4) = 0;
        BL(0x8005EB58u, hle_setPlayer__9daPyMng_cFiP7dAcPy_c);
        NV_R(27, R(27) + 1);
        gm_set_u16(R(29), 0);
        int more = CMPS(R(27), 4) < 0;
        NV_R(29, R(29) + 2); gm_set_u16(R(28), 0); NV_R(28, R(28) + 2);
        if (!more) break;
        GM_LOOP();
    }
    NV_R(31, PY_ENTRY);
    for (NV_R(27, 0);;) {
        R(0) = gm_u32(R(31));
        if (CMPS(R(0), 0) != 0) { R(3) = R(27); ctx->lr = 0x8005EB90u; py_addNum(GM_PASS, R(3)); }
        NV_R(27, R(27) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    ctx->lr = 0x8005EBA4u; py_isToadRescue(GM_PASS);
    if (CMPS(R(3), 0) != 0 && (R(3) = gm_u32(INFO_P), R(0) = gm_u32(R(3) + INFO_COURSE_MODE), CMPS(R(0), 0) >= 0)) {
        ctx->lr = 0x8005EBC0u; py_getEntryNum(GM_PASS);
        R(0) = R(3) - 1; R(0) = cntlzw(R(0)); R(0) = R(0) >> 5; CR0(ctx, R(0));   /* (cntlzw / rlwinm.: entry count 1) */
        if (R(0) && (R(3) = gm_u32(INFO_P), R(0) = gm_u8(R(3) + INFO_TOAD_RESCUE), CMPS(R(0), 0) != 0)) {
            R(0) = 4; R(3) = PY_ENTRY; R(4) = 0; ctx->ctr = 4;
            for (;;) {
                R(0) = gm_u32(R(3));
                if (CMPS(R(0), 0) == 0) { R(3) = 0; ctx->lr = 0x8005EC04u; py_initKinopioPlayer(GM_PASS, R(3), R(4)); break; }
                R(3) += 4; R(4)++;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(4) = PY_QUAKE_TIMER; R(3) = PY_QUAKE_EFFECT; NV_R(31, 0);
    for (uint32_t a = PY_STAGE_VARS; a <= PY_QUAKE_SEEN; a += 4) gm_set_u32(a, 0);
    for (uint32_t q = 0; q < 4; q++) { gm_set_u32(PY_QUAKE_TIMER + 4 * q, 0); gm_set_u32(PY_QUAKE_EFFECT + 4 * q, 0); }
    gm_set_u32(PY_BGM_STATE, 0);
    ctx->lr = 0x8005EC64u; py_checkBonusNoCap(GM_PASS);
    gm_set_u32(PY_KINOPIO_CARRY, 0);
    R(3) = gm_u32(DEMO_MNG_P); GM_CALLV(0x8005EC70u, A_DEMO_INIT, 1, R(3));
    R(3) = gm_u32(GAME_COM_P); GM_CALLV(0x8005EC78u, A_COM_STAGE, 1, R(3));
    R(11) = sp + 32;
}
/* (by use: update - every frame: the lone player's music; the HUD's lives / coins / score; the
   quake timers; the counter HUD_COUNT_P holds while some player needs it; the players' quake
   flags; the camera lock while players are being created; the stop display; the demo manager) */
static void py_update(GM_CTX) {
    I2_FN(0x8005F5C0u);
    gptr sp = FRAME_SP;
    NV_R(31, PY_BSS);
    ctx->lr = 0x8005F5E0u; py_setLoneBGM(GM_PASS);
    BL(0x8005F5E4u, hle_fn_80101960);           /* (the HUD, if there is one) */
    int hud = CMPS(R(3), 0) != 0;
    NV_R(30, R(3));
    if (hud) {
        R(7) = PY_REST; R(8) = gm_u32(PY_REST); R(6) = gm_u32(PY_REST + 4); R(4) = sp + 8;
        R(5) = gm_u32(PY_REST + 8); R(0) = gm_u32(PY_REST + 12);
        gm_set_u32(sp + 8, R(8)); gm_set_u32(sp + 12, R(6)); gm_set_u32(sp + 16, R(5)); gm_set_u32(sp + 20, R(0));
        BL(0x8005F61Cu, hle_fn_80159880);           /* (the lives) */
        ctx->lr = 0x8005F620u; py_getCoinAll(GM_PASS);
        R(4) = R(3); R(3) = R(30); BL(0x8005F62Cu, hle_fn_80159960);
        R(4) = gm_u32(PY_SCORE); R(3) = R(30); BL(0x8005F638u, hle_fn_80159CB0);
        R(3) = R(30); BL(0x8005F640u, hle_fn_80159AF0);
    }
    R(4) = PY_QUAKE_TIMER; R(5) = PY_QUAKE_EFFECT;
    for (uint32_t q = 0; q < 4; q++) {          /* (unrolled: no polls) */
        R(3) = gm_u32(PY_QUAKE_TIMER + 4 * q);
        if (q == 0) R(0) = 0;
        if (CMPS(R(3), 0) == 0) continue;
        uint32_t a = R(3); R(3) = a - 1; ctx->xer_ca = R(3) < a; CR0(ctx, R(3));   /* (addic.) */
        gm_set_u32(PY_QUAKE_TIMER + 4 * q, R(3));
        if (!R(3)) gm_set_u32(PY_QUAKE_EFFECT + 4 * q, R(0));
    }
    R(3) = gm_u32(HUD_COUNT_P); R(0) = gm_u8(R(3) + 24);
    if (CMPS(R(0), 0) != 0) {
        NV_R(28, 0); NV_R(27, 0); NV_R(30, 1);
        for (;;) {
            R(0) = R(27) & 0xFF; R(3) = gm_u8(PY_ACT_INFO);
            R(0) = R(3) & bit(R(0)); CR0(ctx, R(0));
            if (R(0)) {
                R(3) = R(27); ctx->lr = 0x8005F6F4u; py_getCtrlPlayer(GM_PASS, R(3));
                int got = CMPS(R(3), 0) != 0;
                NV_R(29, R(3));
                if (got) {
                    R(4) = 100; BL(0x8005F708u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        vcall(0x8005F724u, R(29), 880);
                        if (CMPS(R(3), 0) == 0) NV_R(28, 1);
                    }
                }
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        if (CMPS(R(28), 0) == 0) { R(3) = gm_u32(HUD_COUNT_P); R(0) = 0; gm_set_u16(R(3) + 28, 0); }
    }
    R(3) = gm_u32(QUAKE_P); R(0) = gm_u32(R(3) + 48) & 0x38; CR0(ctx, R(0));
    if (R(0)) {
        R(0) = gm_u32(PY_QUAKE_SEEN);
        if (CMPS(R(0), 0) == 0) {
            NV_R(30, PY_QUAKE_EFFECT);
            for (NV_R(27, 0);;) {
                R(3) = R(27); ctx->lr = 0x8005F77Cu; py_getCtrlPlayer(GM_PASS, R(3));
                if (CMPS(R(3), 0) != 0) {
                    R(4) = gm_u32(QUAKE_P); R(4) = gm_u32(R(4) + 48);
                    R(0) = R(4) & 0x20; CR0(ctx, R(0));
                    if (R(0)) { R(4) = 139; BL(0x8005F79Cu, hle_setFlag__10daPlBase_cFi); }
                    else {
                        R(0) = R(4) & 8; CR0(ctx, R(0));
                        if (R(0)) { R(4) = 140; BL(0x8005F7B0u, hle_setFlag__10daPlBase_cFi); }
                        else {
                            R(0) = gm_u32(R(30));
                            if (CMPS(R(0), 0) == 0) { R(4) = 140; BL(0x8005F7C8u, hle_setFlag__10daPlBase_cFi); }
                        }
                    }
                }
                NV_R(27, R(27) + 1); NV_R(30, R(30) + 4);
                if (CMPS(R(27), 4) >= 0) break;
                GM_LOOP();
            }
        }
        R(0) = 1; gm_set_u32(PY_QUAKE_SEEN, 1);
    } else { R(0) = 0; gm_set_u32(PY_QUAKE_SEEN, 0); }
    R(0) = gm_u32(PY_CREATE_DONE);
    R(4) = CMPS(R(0), 0) == 0;                  /* (r4: 1 once the course's players are created) */
    R(3) = gm_u32(CAMERA_LOCK_P);
    BL(R(4) ? 0x8005F804u : 0x8005F814u, hle_fn_800D0B20);
    R(3) = gm_u32(PY_STOP_TIMER); R(0) = gm_u32(PY_STOP_TIMER_OLD);
    if (CMPS(R(3), R(0)) != 0) {
        int stop = CMPS(R(3), 0) != 0;
        R(3) = gm_u32(STOP_DISP_P); R(0) = stop; gm_set_u8(R(3) + 12, (uint8_t)stop);
        R(0) = gm_u32(PY_STOP_TIMER); gm_set_u32(PY_STOP_TIMER_OLD, R(0));
    }
    R(3) = gm_u32(DEMO_MNG_P); GM_CALLV(0x8005F858u, 0x8005B550u, 1, R(3));
    R(3) = gm_u32(FRAME_END_P); BL(0x8005F860u, hle_fn_800D2D80);
    R(11) = sp + 48;
}

/* ================================================================== hle entry points
   Verified memory: the manager's arrays and scalars (calls into players / Yoshis / music / sound
   change more; RT_GM_VERIFY's double run of those is for the registers only). */
#define A(i) GM_ARG(i)
#define PY_MEM PY_BSS, 0xC0, PY_NUM, 0x50
static void py_selftest(GM_CTX);
GM_HLE_INT (getEntryNum__9daPyMng_cFv, PY_MEM)                   { py_selftest(GM_PASS); py_getEntryNum(GM_PASS); }
GM_HLE_INT (getNumInGame__9daPyMng_cFv, PY_MEM)                  { py_getNumInGame(GM_PASS); }
GM_HLE_INT (getItemKinopioNum__9daPyMng_cFv, PY_MEM)             { py_getItemKinopioNum(GM_PASS); }
GM_HLE_INT (fn_80060090, PY_MEM)                                 { py_getItemKinopio(GM_PASS); }
GM_HLE_INT (getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e, PY_MEM)  { py_getPlayerIndex(GM_PASS, A(0)); }
GM_HLE_INT (changeItemKinopioPlrNo__9daPyMng_cFRi, PY_MEM, A(0), 4) { py_changeItemKinopioPlrNo(GM_PASS, A(0)); }
GM_HLE_INT (fn_800601E0, PY_MEM)                                 { py_getCourseInListPlrNo(GM_PASS, A(0)); }
GM_HLE_INT (fn_80060200, PY_MEM)                                 { py_getCoinAll(GM_PASS); }
GM_HLE_INT (getCourseInPlayerModelType__9daPyMng_cFUc, PY_MEM)   { py_getCourseInPlayerModelType(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005FEB0, PY_MEM)                                 { py_addNumOnly(GM_PASS); }
GM_HLE_VOID(fn_8005FED0, PY_MEM)                                 { py_decNumOnly(GM_PASS); }
GM_HLE_VOID(fn_8005F920, PY_MEM)                                 { py_decideCtrlPlrNo(GM_PASS); }
GM_HLE_INT (addNum__9daPyMng_cFi, PY_MEM)                        { py_addNum(GM_PASS, A(0)); }
GM_HLE_INT (decNum__9daPyMng_cFi, PY_MEM)                        { py_decNum(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005F880, PY_MEM)                                 { py_isPauseEnable(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005FC70, PY_MEM)                                 { py_getActScrollInfo(GM_PASS); }
GM_HLE_INT (fn_8005FD20, PY_MEM)                                 { py_getScrollNum(GM_PASS); }
GM_HLE_INT (getCtrlPlayer__9daPyMng_cFi, PY_MEM)                 { py_getCtrlPlayer(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005F990, PY_MEM)                                 { py_setYoshi(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005FA00, PY_MEM)                                 { py_releaseYoshi(GM_PASS, A(0)); }
GM_HLE_INT (getYoshi__9daPyMng_cFi, PY_MEM)                      { py_getYoshi(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005FB00, PY_MEM)                                 { py_getYoshiNum(GM_PASS); }
GM_HLE_INT (fn_8005FB70, PY_MEM)                                 { py_getYoshiAt(GM_PASS, A(0)); }
GM_HLE_INT (createYoshi__9daPyMng_cFR7mVec3_ciP7dAcPy_c, PY_MEM) { py_createYoshi(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(setCarryOverYoshiInfo__9daPyMng_cFUcUci, PY_MEM)     { py_setCarryOverYoshiInfo(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (getYoshiColor__9daPyMng_cFUc, PY_MEM)                { py_getYoshiColor(GM_PASS, A(0)); }
GM_HLE_INT (getYoshiFruit__9daPyMng_cFUc, PY_MEM)                { py_getYoshiFruit(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005EEE0, PY_MEM)                                 { py_create(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_VOID(fn_8005f570__9daPyMng_cF16PLAYER_POWERUP_ei, PY_MEM) { py_initKinopioPlayer(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_8005F4D0, PY_MEM)                                 { py_createItemKinopio(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_8005EE70, PY_MEM)                                 { py_getCdFile(GM_PASS, A(0)); }
GM_HLE_VOID(getPlayerSetPos__9daPyMng_cFUcUc, PY_MEM, A(0), 12)  { py_getPlayerSetPos(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_8005EE90, PY_MEM)                                 { py_getStartGotoKind(GM_PASS); }
GM_HLE_VOID(fn_8005ECB0, PY_MEM)                                 { py_createCourse(GM_PASS); }
GM_HLE_VOID(fn_8005EF50, PY_MEM)                                 { py_createCourseInit(GM_PASS); }
GM_HLE_VOID(fn_8005ECE0, PY_MEM)                                 { py_setDefaultParam(GM_PASS); }
GM_HLE_VOID(fn_8005EA60, PY_MEM)                                 { py_initGame(GM_PASS); }
GM_HLE_VOID(fn_80060460, PY_MEM)                                 { py_addRest(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_80060590, PY_MEM)                                 { py_incRestAll(GM_PASS, A(0)); }
GM_HLE_INT (decRest__9daPyMng_cFi, PY_MEM)                       { py_decRest(GM_PASS, A(0)); }
GM_HLE_VOID(addScore__9daPyMng_cFii, PY_MEM)                     { py_addScore(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80060250, PY_MEM)                                 { py_incCoin(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80060700, PY_MEM)                                 { py_setCourseInStarBGM(GM_PASS); }
GM_HLE_VOID(startStarBGM__9daPyMng_cFv, PY_MEM)                  { py_startBGM(GM_PASS, 1, BGM_STAR); }
GM_HLE_VOID(startYoshiBGM__9daPyMng_cFv, PY_MEM)                 { py_startBGM(GM_PASS, 2, BGM_YOSHI); }
GM_HLE_VOID(stopStarBGM__9daPyMng_cFv, PY_MEM)                   { py_stopStarBGM(GM_PASS); }
GM_HLE_VOID(stopYoshiBGM__9daPyMng_cFv, PY_MEM)                  { py_stopYoshiBGM(GM_PASS); }
GM_HLE_VOID(fn_800608E0, PY_MEM)                                 { py_setLoneBGM(GM_PASS); }
GM_HLE_VOID(fn_80060970, PY_MEM)                                 { py_executeLast(GM_PASS, 0x80060970u, VT_EXECUTE_LAST); }
GM_HLE_VOID(fn_80060A10, PY_MEM)                                 { py_executeLast(GM_PASS, 0x80060A10u, VT_EXECUTE_LAST_ALL); }
GM_HLE_INT (fn_80060AB0, PY_MEM)                                 { py_deleteFarYoshi(GM_PASS); }
GM_HLE_VOID(setHipAttackQuake__9daPyMng_cFiUc, PY_MEM, QUAKE_SNDS, 12, QUAKE_SND_DONE, 1) { py_setHipAttackQuake(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80060DB0, PY_MEM)                                 { py_setHipAttackSpecialEffect(GM_PASS); }
GM_HLE_VOID(fn_80060F20, PY_MEM)                                 { py_setYoshiOrder(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80060FE0, PY_MEM)                                 { py_yoshiToFront(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80060EF0, PY_MEM)                                 { py_checkBonusNoCap(GM_PASS); }
GM_HLE_INT (fn_80061080, PY_MEM)                                 { py_isPlayerExecStop(GM_PASS, A(0)); }
GM_HLE_INT (fn_800610E0, PY_MEM)                                 { py_checkPlayer(GM_PASS, A(0)); }
GM_HLE_INT (isCreateBalloon__9daPyMng_cFi, PY_MEM)               { py_isCreateBalloon(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80061160, PY_MEM)                                 { py_checkCorrectCreateInfo(GM_PASS); }
GM_HLE_INT (fn_8005EC90, PY_MEM)                                 { py_isToadRescue(GM_PASS); }
GM_HLE_VOID(fn_8005ECA0, PY_MEM)                                 { }
GM_HLE_VOID(fn_8005EB10, PY_MEM)                                 { py_initStage(GM_PASS); }
GM_HLE_VOID(fn_8005F5C0, PY_MEM)                                 { py_update(GM_PASS); }
/* the hooked ones (rt_aspect.c getPlayer, rt_menu.c setPlayer, rt_retro.c startMissBGM): their
   hooks call these instead of the recompiled bodies */
void gm_py_getPlayer(ppc_context *ctx, uint8_t *base) { py_getPlayer_(GM_PASS, A(0)); }
void gm_py_setPlayer(ppc_context *ctx, uint8_t *base) { py_setPlayer(GM_PASS, A(0), A(1)); }
void gm_py_startMissBGM(ppc_context *ctx, uint8_t *base) { py_startMissBGM(GM_PASS, A(0)); }

/* ================================================================== self-test (RT_GM_SELFTEST=py_mng)
   The functions that only read / write the manager's own state, with its arrays and scalars
   random (characters also out of range) and random players. The ones that call into actors,
   music or sound are left to RT_GM_VERIFY (setCourseInStarBGM turned the star music on in a
   self-test and the title never went on). */
static const gm_test_t py_tests[] = {
    GM_TEST(getEntryNum__9daPyMng_cFv, GMV_RET, "!"),
    GM_TEST(getNumInGame__9daPyMng_cFv, GMV_RET, "!"),
    GM_TEST(getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e, GMV_RET, "!T"),
    GM_TEST(fn_800601E0, GMV_RET, "!p"),
    GM_TEST(fn_80060200, GMV_RET, "!"),
    GM_TEST(getCourseInPlayerModelType__9daPyMng_cFUc, GMV_RET, "!p"),
    GM_TEST(fn_8005FEB0, 0, "!"),
    GM_TEST(fn_8005FED0, 0, "!"),
    GM_TEST(fn_8005F920, 0, "!"),
    GM_TEST(fn_8005F880, GMV_RET, "!p"),
    GM_TEST(fn_8005F990, GMV_RET, "!Y"),
    GM_TEST(fn_8005FA00, 0, "!Y"),
    GM_TEST(setCarryOverYoshiInfo__9daPyMng_cFUcUci, 0, "!pkv"),
    GM_TEST(getYoshiColor__9daPyMng_cFUc, GMV_RET, "!p"),
    GM_TEST(getYoshiFruit__9daPyMng_cFUc, GMV_RET, "!p"),
    GM_TEST(fn_8005f570__9daPyMng_cF16PLAYER_POWERUP_ei, 0, "!kp"),
    GM_TEST(fn_8005EE70, GMV_RET, "!F"),
    GM_TEST(fn_8005ECE0, 0, "!"),
    GM_TEST(fn_8005EA60, 0, "!"),
    GM_TEST(fn_80060EF0, 0, "!"),
    GM_TEST(fn_800610E0, GMV_RET, "!p"),
    GM_TEST(isCreateBalloon__9daPyMng_cFi, GMV_RET, "!p"),
    GM_TEST(fn_80061160, 0, "!"),
};
static void py_randomize(GM_CTX, int round) {
    (void)ctx; (void)base;
    for (uint32_t a = 0; a < 0xC0; a += 4) gm_set_u32(PY_BSS + a, gm_rand() & gm_rand());
    for (uint32_t p = 0; p < 4; p++) {
        gm_set_u32(PY_ENTRY + 4 * p, gm_rand() % 3 ? gm_rand() & 1 : gm_rand());
        gm_set_u32(PY_TYPE + 4 * p, round % 5 ? (p + gm_rand()) % 4 : gm_rand() % 6);   /* (also out of range: checkCorrectCreateInfo) */
        gm_set_u32(PY_COIN + 4 * p, round % 3 ? gm_rand() % 20 : gm_rand() % 120);
        gm_set_u32(PY_REST + 4 * p, gm_rand() % 3 ? gm_rand() % 101 : (uint32_t)((int32_t)(gm_rand() % 200) - 50));
        if (gm_rand() % 3 == 0) gm_set_u32(PY_YOSHI_ID + 4 * p, 0);
    }
    for (uint32_t a = 0; a < 0x50; a += 4) gm_set_u32(PY_NUM + a, gm_rand() & gm_rand());
    gm_set_u32(PY_NUM, (uint32_t)((int32_t)(gm_rand() % 8) - 2));
    gm_set_u32(PY_BGM_STATE, gm_rand() % 2 ? gm_rand() & 7 : 0);
}
static uint32_t py_arg(char k) {
    switch (k) {
    case 'Y': return PY_YOSHI_ID + 4 * (gm_rand() % 4);  /* (a "Yoshi" whose ID is a slot's: found / not found) */
    case 'T': return gm_rand() % 6;                      /* (a character, also none) */
    case 'F': return gm_rand() % 4;                      /* (a course file) */
    default:  return 0xDEADBEEFu;
    }
}
static void py_selftest(GM_CTX) {
    if (!gm_selftest_wanted("py_mng")) return;
    const gptr ranges[] = { PY_BSS, 0xC0, PY_NUM, 0x50 };
    const gm_selftest_t t = { "py_mng", py_tests, (int)(sizeof py_tests / sizeof *py_tests), 300,
                              ranges, 2, py_randomize, py_arg };
    gm_selftest(GM_PASS, &t);
}
