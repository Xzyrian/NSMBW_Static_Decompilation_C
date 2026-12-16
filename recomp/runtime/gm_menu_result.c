/* gm_menu_result.c - layout classes in d_basesNP, one unit each (linked 0x807A3F90-0x807ABE1F):
 * dPointResultDateFile_c (POINT_RESULT_DATE_FILE: probably a player's card on the multiplayer
 * results - its score counted up from coins and star coins, its rank and stars),
 * dPointResultDateFileFree_c (POINT_RESULT_DATE_FILE_FREE: probably the free mode's card) and
 * dPointResultMulti_c (POINT_RESULT_MULTI: the multiplayer results screen): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-result.md). Functions that were
 * in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c and a state machine (its states from the
 * StateID names the static inits register - "OnSatge" is theirs; the class names are those names).
 * Not here: the StateID template copies (gm_state_ids.c). No upstream source: named by the
 * profiles, the vtables, the StateID names and by use (a name whose comment starts "probably" is a
 * reading of its calls and fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define RD_SIZE             2272        /* dPointResultDateFile_c */
#define RF_SIZE             836         /* dPointResultDateFileFree_c */
#define RM_SIZE             2392        /* dPointResultMulti_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define RD_LAYOUT           112         /* m2d::EmbedLayout_c (dPointResultDateFile_c's) */
#define RF_LAYOUT           112         /* m2d::EmbedLayout_c (dPointResultDateFileFree_c's) */
#define RM_LAYOUT           112         /* m2d::EmbedLayout_c (dPointResultMulti_c's) */
#define RF_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define RM_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define RF_STATE_MGR        544         /* its dStateMgr_c */
#define RM_STATE_MGR        544         /* its dStateMgr_c */
#define RD_STATE            1704        /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define RD_STATE_MGR        1728        /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define RD_SID_ONSATGEANIMEENDCHECK 0x80994A48u /* dPointResultDateFile_c StateID_OnSatgeAnimeEndCheck (sFStateID_c, its static init) */
#define RD_SID_RANKEXITANIMEENDWAIT 0x80994C08u /* dPointResultDateFile_c StateID_RankExitAnimeEndWait (sFStateID_c, its static init) */
#define RF_SID_ONSATGEANIMEENDCHECK 0x80994E48u /* dPointResultDateFileFree_c StateID_OnSatgeAnimeEndCheck (sFStateID_c, its static init) */
#define RM_SID_SUBTITLEEXITWAIT 0x80995048u /* dPointResultMulti_c StateID_SubTitleExitWait (sFStateID_c, its static init) */
#define RM_SID_RANKINGWINDOWONSTAGEENDWAIT 0x80995108u /* dPointResultMulti_c StateID_RankingWindowOnStageEndWait (sFStateID_c, its static init) */
#define RM_SID_RANKCHANGEWAIT 0x80995248u /* dPointResultMulti_c StateID_RankChangeWait (sFStateID_c, its static init) */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_807797B0          0x807797B0u /* (by use) */
#define D_8077CC50          0x8077CC50u /* (by use) */
#define F_0                 0x80935548u /* 0f */
#define F_0_56E8            0x809356E8u /* 0f */
#define F_11                0x80935510u /* 11f */
#define F_20                0x80935704u /* 20f */
#define F_700               0x80935700u /* 700f */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define MPAD_G_CURRENTCORE  0x8042A468u /* mPad::g_currentCore */
#define NOW_SCENE           0x80428732u /* u16 dScene_c::m_nowScene */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define RD_BSS_49B8         0x809949B8u /* (dPointResultDateFile_c's bss, by use) */
#define RD_DATA_CAF0        0x8094CAF0u /* (dPointResultDateFile_c's data, by use) */
#define RD_DATA_D1C0        0x8094D1C0u /* (dPointResultDateFile_c's data, by use) */
#define RD_PROFILE          0x8094C060u /* the profile POINT_RESULT_DATE_FILE (its build first) and the unit's data after it */
#define RD_RO_53A8          0x809353A8u /* (dPointResultDateFile_c's rodata, by use) */
#define RD_RO_5550          0x80935550u /* (dPointResultDateFile_c's rodata, by use) */
#define RD_RO_5580          0x80935580u /* (dPointResultDateFile_c's rodata, by use) */
#define RD_SID_BIGSMALLANIMEENDWAIT 0x80994C88u /* dPointResultDateFile_c StateID_BigSmallAnimeEndWait (sFStateID_c, its static init) */
#define RD_SID_COINADD      0x80994AC8u /* dPointResultDateFile_c StateID_CoinAdd (sFStateID_c, its static init) */
#define RD_SID_GOALDEMOENDWAIT 0x80994D88u /* dPointResultDateFile_c StateID_GoalDeMoEndWait (sFStateID_c, its static init) */
#define RD_SID_INITIAL      0x809949C8u /* dPointResultDateFile_c StateID_Initial (sFStateID_c, its static init) */
#define RD_SID_ONSATGEWAIT  0x80994A08u /* dPointResultDateFile_c StateID_OnSatgeWait (sFStateID_c, its static init) */
#define RD_SID_RANKCHANGE   0x80994C48u /* dPointResultDateFile_c StateID_RankChange (sFStateID_c, its static init) */
#define RD_SID_RANKCHANGESTARTWAIT 0x80994BC8u /* dPointResultDateFile_c StateID_RankChangeStartWait (sFStateID_c, its static init) */
#define RD_SID_RANKONSTAGEANIMEENDWAIT 0x80994CC8u /* dPointResultDateFile_c StateID_RankOnStageAnimeEndWait (sFStateID_c, its static init) */
#define RD_SID_SCORECALCSTARTWAIT 0x80994A88u /* dPointResultDateFile_c StateID_ScoreCalcStartWait (sFStateID_c, its static init) */
#define RD_SID_STARCOINADD  0x80994B48u /* dPointResultDateFile_c StateID_StarCoinAdd (sFStateID_c, its static init) */
#define RD_SID_STARCOINANIMEENDWAIT 0x80994B88u /* dPointResultDateFile_c StateID_StarCoinAnimeEndWait (sFStateID_c, its static init) */
#define RD_SID_STARCOINTOSCORESTARTWAIT 0x80994B08u /* dPointResultDateFile_c StateID_StarCoinToScoreStartWait (sFStateID_c, its static init) */
#define RD_SID_STARDISPWAIT 0x80994D08u /* dPointResultDateFile_c StateID_StarDispWait (sFStateID_c, its static init) */
#define RD_SID_STARONSTAGE  0x80994D48u /* dPointResultDateFile_c StateID_StarOnStage (sFStateID_c, its static init) */
#define RD_STATE_FCT_VT     0x8094CBB0u /* sFStateFct_c<dPointResultDateFile_c>'s vtable */
#define RD_STATE_MGR_VT     0x8094CB80u /* dStateMgr_c<dPointResultDateFile_c>'s vtable */
#define RD_STATE_VT         0x8094CBC8u /* sFState_c<dPointResultDateFile_c>'s vtable */
#define RD_VTABLE           0x8094CB00u /* dPointResultDateFile_c's vtable */
#define RD_VTABLE2          0x8094CB50u /* dPointResultDateFile_c's second vtable (its dStateMgr_c forwarders) */
#define RF_BSS_4DB8         0x80994DB8u /* (dPointResultDateFileFree_c's bss, by use) */
#define RF_DATA_D8B0        0x8094D8B0u /* (dPointResultDateFileFree_c's data, by use) */
#define RF_PROFILE          0x8094D1F8u /* the profile POINT_RESULT_DATE_FILE_FREE (its build first) and the unit's data after it */
#define RF_RO_5600          0x80935600u /* (dPointResultDateFileFree_c's rodata, by use) */
#define RF_RO_5610          0x80935610u /* (dPointResultDateFileFree_c's rodata, by use) */
#define RF_SID_GOALDEMOENDWAIT 0x80994E88u /* dPointResultDateFileFree_c StateID_GoalDeMoEndWait (sFStateID_c, its static init) */
#define RF_SID_INITIAL      0x80994DC8u /* dPointResultDateFileFree_c StateID_Initial (sFStateID_c, its static init) */
#define RF_SID_ONSATGEWAIT  0x80994E08u /* dPointResultDateFileFree_c StateID_OnSatgeWait (sFStateID_c, its static init) */
#define RF_STATE_FCT_VT     0x8094D6A0u /* sFStateFct_c<dPointResultDateFileFree_c>'s vtable */
#define RF_STATE_MGR_VT     0x8094D670u /* dStateMgr_c<dPointResultDateFileFree_c>'s vtable */
#define RF_STATE_VT         0x8094D6B8u /* sFState_c<dPointResultDateFileFree_c>'s vtable */
#define RF_VTABLE           0x8094D5F0u /* dPointResultDateFileFree_c's vtable */
#define RF_VTABLE2          0x8094D640u /* dPointResultDateFileFree_c's second vtable (its dStateMgr_c forwarders) */
#define RM_BSS_4EB8         0x80994EB8u /* (dPointResultMulti_c's bss, by use) */
#define RM_DATA_E3F4        0x8094E3F4u /* (dPointResultMulti_c's data, by use) */
#define RM_PROFILE          0x8094D8E8u /* the profile POINT_RESULT_MULTI (its build first) and the unit's data after it */
#define RM_RO_5680          0x80935680u /* (dPointResultMulti_c's rodata, by use) */
#define RM_RO_56A0          0x809356A0u /* (dPointResultMulti_c's rodata, by use) */
#define RM_RO_56A8          0x809356A8u /* (dPointResultMulti_c's rodata, by use) */
#define RM_RO_56F0          0x809356F0u /* (dPointResultMulti_c's rodata, by use) */
#define RM_RO_56F8          0x809356F8u /* (dPointResultMulti_c's rodata, by use) */
#define RM_SID_BACKGROUNDDISP 0x80994F08u /* dPointResultMulti_c StateID_BackGroundDisp (sFStateID_c, its static init) */
#define RM_SID_COINADD      0x80995188u /* dPointResultMulti_c StateID_CoinAdd (sFStateID_c, its static init) */
#define RM_SID_COINADDSTARTWAIT 0x80995148u /* dPointResultMulti_c StateID_CoinAddStartWait (sFStateID_c, its static init) */
#define RM_SID_GOALDEMOENDWAIT 0x80995288u /* dPointResultMulti_c StateID_GoalDeMoEndWait (sFStateID_c, its static init) */
#define RM_SID_NOTHINGWAIT  0x80995388u /* dPointResultMulti_c StateID_NothingWait (sFStateID_c, its static init) */
#define RM_SID_ONSATGEANIMEENDCHECK 0x80994F48u /* dPointResultMulti_c StateID_OnSatgeAnimeEndCheck (sFStateID_c, its static init) */
#define RM_SID_ONSATGESETUP 0x80994EC8u /* dPointResultMulti_c StateID_OnSatgeSetup (sFStateID_c, its static init) */
#define RM_SID_PLAYCOUNTSAVE 0x80995308u /* dPointResultMulti_c StateID_PlayCountSave (sFStateID_c, its static init) */
#define RM_SID_PLAYPOINTCALC 0x809952C8u /* dPointResultMulti_c StateID_PlayPointCalc (sFStateID_c, its static init) */
#define RM_SID_SAVEERROR    0x80995348u /* dPointResultMulti_c StateID_SaveError (sFStateID_c, its static init) */
#define RM_SID_STARCOINADD  0x80995208u /* dPointResultMulti_c StateID_StarCoinAdd (sFStateID_c, its static init) */
#define RM_SID_STARCOINADDSTARTWAIT 0x809951C8u /* dPointResultMulti_c StateID_StarCoinAddStartWait (sFStateID_c, its static init) */
#define RM_SID_SUBTITLEEXITANIMEENDCHECK 0x80995088u /* dPointResultMulti_c StateID_SubTitleExitAnimeEndCheck (sFStateID_c, its static init) */
#define RM_SID_SUBTITLEONSTAGEANIMEENDCHECK 0x809950C8u /* dPointResultMulti_c StateID_SubTitleOnStageAnimeEndCheck (sFStateID_c, its static init) */
#define RM_SID_TITLEDISP    0x80994FC8u /* dPointResultMulti_c StateID_TitleDisp (sFStateID_c, its static init) */
#define RM_SID_TITLEEXITANIMEENDCHECK 0x80995008u /* dPointResultMulti_c StateID_TitleExitAnimeEndCheck (sFStateID_c, its static init) */
#define RM_SID_TITLEONSTAGE 0x80994F88u /* dPointResultMulti_c StateID_TitleOnStage (sFStateID_c, its static init) */
#define RM_STATE_FCT_VT     0x8094DCC0u /* sFStateFct_c<dPointResultMulti_c>'s vtable */
#define RM_STATE_MGR_VT     0x8094DC90u /* dStateMgr_c<dPointResultMulti_c>'s vtable */
#define RM_STATE_VT         0x8094DCD8u /* sFState_c<dPointResultMulti_c>'s vtable */
#define RM_VTABLE           0x8094DC10u /* dPointResultMulti_c's vtable */
#define RM_VTABLE2          0x8094DC60u /* dPointResultMulti_c's second vtable (its dStateMgr_c forwarders) */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define WARN_CHECK          0x8042A2DCu /* dWarningManager_c::m_WarningCheck */
#define WARN_CREATED        0x8042A2DDu /* dWarningManager_c::m_Created */

/* 0x807A3F90: the profile's build (POINT_RESULT_DATE_FILE): new dPointResultDateFile_c */
static void rd_build(GM_CTX) {
    I2_FN(0x807A3F90u);
    R(3) = 2272;
    BL(0x807A3FA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807A3FB0u, hle_fn_2_36810);
    }
}

/* 0x807A3FC0: dPointResultDateFile_c::dPointResultDateFile_c (by use: the build's constructor, the vtable 0x8094CB00) */
static void rd_ctor(GM_CTX) {
    I2_FN(0x807A3FC0u);
    NV_R(30, R(3));
    BL(0x807A3FDCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + RD_LAYOUT;
    R(4) = RD_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807A3FF0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30) + 520;
    R(6) = 296;
    R(4) = D_8077CC50;
    R(5) = D_807797B0;
    R(7) = 4;
    BL(0x807A4010u, __construct_array_802DC9A0);
    R(3) = RD_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = RD_STATE_FCT_VT;
    R(7) = RD_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + RD_STATE, R(3));
    R(5) = R(30) + 1712;
    R(4) = R(30) + 1708;
    R(3) = R(30) + RD_STATE_MGR;
    gm_set_u32(R(30) + 1708, R(9));
    R(6) = RD_SID_INITIAL;
    gm_set_u32(R(30) + 1712, R(8));
    gm_set_u32(R(30) + 1716, R(7));
    gm_set_u32(R(30) + 1720, R(30));
    gm_set_u32(R(30) + 1724, R(31));
    BL(0x807A4064u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 2220, (uint8_t)R(31));
    R(3) = RD_VTABLE2;
    gm_set_u32(R(30) + RD_STATE, R(3));
    R(3) = R(30);
}

/* 0x807A4090: sFState_c<dPointResultDateFile_c>'s destructor (this, flags; vtable 0x8094CBC8) (by use) */
static void rd_state_dtor(GM_CTX) {
    I2_FN(0x807A4090u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A40B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A40D0: sFStateFct_c<dPointResultDateFile_c>'s destructor (this, flags; vtable 0x8094CBB0) (by use) */
static void rd_stateFct_dtor(GM_CTX) {
    I2_FN(0x807A40D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A40F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A4110: dStateMgr_c<dPointResultDateFile_c>'s destructor (this, flags; vtable 0x8094CB80) (by use) */
static void rd_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807A4110u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807A4144u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807A4154u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807A4170: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void rd_sw_dtor(GM_CTX) {
    I2_FN(0x807A4170u);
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
            BL(0x807A41A8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A41B8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807A41E0: dPointResultDateFile_c::dtor (vtable 0x8094CB00 + 0x48) */
static void rd_dtor(GM_CTX) {
    I2_FN(0x807A41E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x6A8u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807A4220u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + 520;
    R(4) = D_807797B0;
    R(5) = 296;
    R(6) = 4;
    BL(0x807A4238u, __destroy_arr_802DCA98);
    R(3) = R(30) + RD_LAYOUT;
    R(4) = -1;
    BL(0x807A4244u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807A4250u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A4260u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807A4280: dPointResultDateFile_c::create (vtable 0x8094CB00 + 0x8) */
static void rd_create(GM_CTX) {
    I2_FN(0x807A4280u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2220);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807A42B0u, hle_fn_2_36BC0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) + 1772);
    R(0) = -1;
    R(3) = R(31);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(31) + 1776);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(31) + 1780);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(31) + 1784);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u32(R(31) + 2012, R(0));
    gm_set_u32(R(31) + 2072, R(0));
    gm_set_u32(R(31) + 2132, R(0));
    gm_set_u32(R(31) + 2192, R(0));
    BL(0x807A431Cu, hle_fn_2_36E40);
    R(5) = gm_u32(R(31) + 1764);
    R(0) = 1;
    NV_R(30, 0);
    R(3) = R(31) + RD_LAYOUT;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(31) + 2220, (uint8_t)R(0));
    gm_set_u8(R(31) + 2221, (uint8_t)R(30));
    gm_set_u8(R(31) + 2224, (uint8_t)R(30));
    BL(0x807A4348u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(31) + 2225, (uint8_t)R(30));
    R(3) = 1;
}

/* 0x807A4370: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void rd_initLayout(GM_CTX) {
    I2_FN(0x807A4370u);
    NV_R(31, RD_PROFILE);
    NV_R(30, RD_RO_53A8);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 2220);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 2608;
    R(5) = 0;
    R(3) = R(3) + 112;
    BL(0x807A43C0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(29) + 120);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 2652;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A43ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 328;
    R(5) = 8;
    BL(0x807A43FCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 752;
    R(5) = R(30) + 52;
    R(6) = 45;
    BL(0x807A4410u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(29) + RD_LAYOUT;
    BL(0x807A4418u, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(29) + 1764, R(3));
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 1064;
    R(5) = R(29) + 1768;
    R(6) = 9;
    BL(0x807A4430u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 1248;
    R(5) = R(30) + 232;
    R(6) = 101;
    R(7) = 8;
    BL(0x807A4448u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 1664;
    R(5) = R(30) + 264;
    R(6) = 103;
    R(7) = 24;
    BL(0x807A4460u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 2112;
    R(5) = R(29) + 1804;
    R(6) = 24;
    BL(0x807A4474u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 2464;
    R(5) = R(29) + 1900;
    R(6) = 16;
    BL(0x807A4488u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(29) + RD_LAYOUT;
    R(4) = R(31) + 2592;
    R(5) = R(29) + 1964;
    R(6) = 4;
    BL(0x807A449Cu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
    R(3) = 1;
}

/* 0x807A44C0: dPointResultDateFile_c::preExecute (vtable 0x8094CB00 + 0x24) */
static void rd_preExecute(GM_CTX) {
    I2_FN(0x807A44C0u);
    BL(0x807A44D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x807A44E8u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x807A44FCu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x807A4520: dPointResultDateFile_c::execute (vtable 0x8094CB00 + 0x20) */
static void rd_execute(GM_CTX) {
    I2_FN(0x807A4520u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2220);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 1704; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A4550u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + RD_LAYOUT;
        BL(0x807A4558u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + RD_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A456Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x807A4574u, hle_fn_2_376B0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807A4590: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x60) */
static void rd_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A45A0: dPointResultDateFile_c::draw (vtable 0x8094CB00 + 0x2C) */
static void rd_draw(GM_CTX) {
    I2_FN(0x807A45A0u);
    R(0) = gm_u8(R(3) + 2220);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2221);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x807A45CCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807A45E0: dPointResultDateFile_c::doDelete (vtable 0x8094CB00 + 0x14) */
static void rd_doDelete(GM_CTX) {
    R(3) = R(3) + RD_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807A45F0: probably the panes placed for the language (dGameCom::GetLanguageHBM: two of them move the text boxes + 1868 / + 1884) (by use) */
static void rd_layoutLanguage(GM_CTX) {
    I2_FN(0x807A45F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x807A4618u, GetLanguageHBM__8dGameComFv_800B4610);
    R(0) = R(3) + 253;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x2u) <= 0) {
        R(3) = 0x80930000u;
        NV_R(30, 0);
        LFS(31, F_11);
        for (;;) {
            R(4) = gm_u32(R(29) + 1868);
            R(3) = sp + 20;
            NV_R(31, gm_u32(R(29) + 1884));
            R(5) = 0;
            R(12) = gm_u32(R(4) + 0);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A4654u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u32(R(29) + 1868);
            R(3) = sp + 16;
            R(5) = 2;
            R(12) = gm_u32(R(4) + 0);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A4670u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, R(31) + 52);
            R(5) = sp + 12;
            LFS(0, R(31) + 44);
            R(4) = 0;
            R(3) = gm_u32(R(29) + 1884);
            STFS(sp + 24, 0);
            STFS(R(3) + 44, 0);
            STFS(R(3) + 48, 31);
            STFS(R(3) + 52, 1);
            R(0) = gm_u32(sp + 20);
            gm_set_u32(sp + 12, R(0));
            R(3) = gm_u32(R(29) + 1884);
            STFS(sp + 32, 1);
            R(12) = gm_u32(R(3) + 0);
            STFS(sp + 28, 31);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A46B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u32(sp + 16);
            R(5) = sp + 8;
            gm_set_u32(sp + 8, R(0));
            R(4) = 2;
            R(3) = gm_u32(R(29) + 1884);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A46DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(30) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x807A4710: the score (+ 1984 / + 1992) into its text boxes (InsertIntIntoTextBox) (by use) */
static void rd_dispScore(GM_CTX) {
    I2_FN(0x807A4710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    NV_R(29, R(3) + 2004);
    NV_R(30, R(26));
    NV_R(27, 0);
    NV_R(31, 999);
    for (;;) {
        R(3) = gm_u32(R(30) + 2016);
        R(0) = gm_u32(R(30) + 1984);
        gm_set_u32(sp + 12, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 999);
        R(0) = gm_u32(R(30) + 1992);
        gm_set_u32(sp + 8, R(0));
        if (!CR_BIT(ctx, 0)) {
            gm_set_u32(sp + 12, R(31));
        }
        if (CMPS(R(0), 999) >= 0) {
            R(0) = 999;
            gm_set_u32(sp + 8, R(0));
        }
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = sp + 12;
        NV_R(28, R(26) + R(0));
        R(5) = 1;
        R(4) = gm_u32(R(28) + 1804);
        BL(0x807A4780u, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(28) + 1820);
        R(3) = sp + 12;
        R(5) = 1;
        BL(0x807A4790u, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(28) + 1836);
        R(3) = sp + 8;
        R(5) = 0;
        BL(0x807A47A0u, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(28) + 1852);
        R(3) = R(29);
        R(5) = 1;
        BL(0x807A47B0u, InsertIntIntoTextBox1_800B3BE0);
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(30, R(30) + 60);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807A47E0: probably (this, i): player i's rank (+ 2044 .. 60 bytes a player) moved up past those it now beats (by use) */
static void rd_rankOf(GM_CTX) {
    I2_FN(0x807A47E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(5) = ((int32_t)R(4) * 60);
    { uint32_t a_ = R(4); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    NV_R(25, 1);
    NV_R(27, R(3) + R(5));
    ctx->ctr = R(0);
    if (CMPS(R(4), 3) < 0) {
        for (;;) {
            R(3) = gm_u32(R(27) + 2044);
            R(4) = gm_u32(R(27) + 1984);
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
            int skip_1 = 0;
            if (!CR_BIT(ctx, 0)) {
                R(0) = gm_u8(R(27) + 2021);
                if (CMPS(R(0), 0) != 0) {
                    skip_1 = 1;
                }
                if (!skip_1) {
                    R(0) = gm_u8(R(27) + 2081);
                    if (CMPS(R(0), 0) == 0) {
                        skip_1 = 1;
                    }
                }
            }
            if (!skip_1) {
                NV_R(28, gm_u32(R(27) + 1980));
                NV_R(29, gm_u32(R(27) + 1984));
                NV_R(30, gm_u32(R(27) + 1988));
                NV_R(31, gm_u32(R(27) + 1992));
                R(12) = gm_u32(R(27) + 1996);
                R(11) = gm_u32(R(27) + 2000);
                R(10) = gm_u32(R(27) + 2004);
                R(9) = gm_u32(R(27) + 2008);
                R(8) = gm_u32(R(27) + 2012);
                R(7) = gm_u32(R(27) + 2016);
                R(6) = gm_u32(R(27) + 2020);
                R(5) = gm_u32(R(27) + 2024);
                R(4) = gm_u32(R(27) + 2028);
                R(3) = gm_u32(R(27) + 2032);
                R(0) = gm_u32(R(27) + 2036);
                NV_R(26, gm_u8(R(27) + 2040));
                gm_set_u8(R(27) + 1980, (uint8_t)R(26));
                NV_R(26, gm_u32(R(27) + 2044));
                gm_set_u32(R(27) + 1984, R(26));
                NV_R(26, gm_u32(R(27) + 2048));
                gm_set_u32(R(27) + 1988, R(26));
                NV_R(26, gm_u32(R(27) + 2052));
                gm_set_u32(R(27) + 1992, R(26));
                NV_R(26, gm_u32(R(27) + 2056));
                gm_set_u32(R(27) + 1996, R(26));
                NV_R(26, gm_u32(R(27) + 2060));
                gm_set_u32(R(27) + 2000, R(26));
                NV_R(26, gm_u32(R(27) + 2064));
                gm_set_u32(R(27) + 2004, R(26));
                NV_R(26, gm_u32(R(27) + 2068));
                gm_set_u32(R(27) + 2008, R(26));
                NV_R(26, gm_u32(R(27) + 2072));
                gm_set_u32(R(27) + 2012, R(26));
                NV_R(26, gm_u32(R(27) + 2076));
                gm_set_u32(R(27) + 2016, R(26));
                NV_R(26, gm_u8(R(27) + 2081));
                gm_set_u8(R(27) + 2021, (uint8_t)R(26));
                NV_R(26, gm_u8(R(27) + 2082));
                gm_set_u8(R(27) + 2022, (uint8_t)R(26));
                LFS(0, R(27) + 2084);
                STFS(R(27) + 2024, 0);
                LFS(0, R(27) + 2088);
                STFS(R(27) + 2028, 0);
                LFS(0, R(27) + 2092);
                STFS(R(27) + 2032, 0);
                LFS(0, R(27) + 2096);
                STFS(R(27) + 2036, 0);
                gm_set_u32(sp + 8, R(28));
                gm_set_u8(R(27) + 2020, (uint8_t)R(25));
                NV_R(26, gm_u8(sp + 8));
                gm_set_u8(R(27) + 2040, (uint8_t)R(26));
                gm_set_u32(sp + 48, R(6));
                gm_set_u32(R(27) + 2044, R(29));
                NV_R(26, gm_u8(sp + 48));
                gm_set_u32(R(27) + 2048, R(30));
                NV_R(28, gm_u8(sp + 49));
                gm_set_u32(R(27) + 2052, R(31));
                R(6) = gm_u8(sp + 50);
                gm_set_u32(R(27) + 2056, R(12));
                gm_set_u32(R(27) + 2060, R(11));
                gm_set_u32(R(27) + 2064, R(10));
                gm_set_u32(R(27) + 2068, R(9));
                gm_set_u32(R(27) + 2072, R(8));
                gm_set_u32(R(27) + 2076, R(7));
                gm_set_u8(R(27) + 2080, (uint8_t)R(26));
                gm_set_u8(R(27) + 2081, (uint8_t)R(28));
                gm_set_u32(sp + 52, R(5));
                gm_set_u32(sp + 56, R(4));
                LFS(1, sp + 52);
                gm_set_u8(R(27) + 2082, (uint8_t)R(6));
                LFS(0, sp + 56);
                STFS(R(27) + 2084, 1);
                gm_set_u32(sp + 60, R(3));
                STFS(R(27) + 2088, 0);
                LFS(1, sp + 60);
                gm_set_u32(sp + 64, R(0));
                STFS(R(27) + 2092, 1);
                LFS(0, sp + 64);
                STFS(R(27) + 2096, 0);
                gm_set_u32(sp + 12, R(29));
                gm_set_u32(sp + 16, R(30));
                gm_set_u32(sp + 20, R(31));
                gm_set_u32(sp + 24, R(12));
                gm_set_u32(sp + 28, R(11));
                gm_set_u32(sp + 32, R(10));
                gm_set_u32(sp + 36, R(9));
                gm_set_u32(sp + 40, R(8));
                gm_set_u32(sp + 44, R(7));
                gm_set_u8(R(27) + 2080, (uint8_t)R(25));
            } else {
                if (CMPS(R(4), R(3)) == 0) {
                    gm_set_u8(R(27) + 2080, (uint8_t)R(25));
                }
            }
            NV_R(27, R(27) + 60);
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 112;
}

/* 0x807A49D0: rd_rankOf for each of the four players, three times (by use) */
static void rd_sortRanks(GM_CTX) {
    I2_FN(0x807A49D0u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x807A4A00u, hle_fn_2_37030);
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 3) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A4A40: (this, n): the player whose rank (+ 2012 ..) is n - its + 2016; 3 for none (by use) */
static void rd_playerOfRank(GM_CTX) {
    R(0) = 4;
    R(5) = R(3);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 2012);
        if (CMPS(R(4), R(0)) == 0) {
            R(0) = ((int32_t)R(6) * 60);
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 2016);
            return;
        }
        R(5) = R(5) + 60;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 3;
}

/* 0x807A4A80: probably (this, i): player i's card placed for its rank (the rodata tables 0x80935318 ..: + 1900 .. panes) (by use) */
static void rd_placeCard(GM_CTX) {
    R(0) = ((int32_t)R(4) * 60);
    R(7) = RD_RO_53A8;
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 2016);
    R(6) = R(7) + 368;
    R(9) = gm_u8(R(4) + 1980);
    R(5) = R(7) + 384;
    R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(7) + 400;
    R(0) = gm_u32(R(6) + R(8));
    R(5) = gm_u32(R(5) + R(8));
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(8));
    R(6) = R(3) + R(6);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(6) + 1900);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(4);
    R(5) = gm_u8(R(6) + 187);
    R(3) = R(3) + R(0);
    R(0) = R(5) & 0xFEu;
    R(0) = (rotl32(R(9), 0) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(4) + 1900);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = (rotl32(R(9), 31) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1900);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = (rotl32(R(9), 30) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807A4B10: probably each player's counted score (+ 1984) taken as its final one (+ 2044), its rank kept (+ 1980), then rd_sortRanks (by use) */
static void rd_settleScores(GM_CTX) {
    I2_FN(0x807A4B10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, R(3));
    NV_R(30, 0);
    NV_R(31, R(29));
    for (;;) {
        R(3) = gm_u32(R(31) + 1984);
        R(0) = gm_u32(R(31) + 2044);
        if (CMPS(R(3), R(0)) < 0) {
            NV_R(26, gm_u8(R(31) + 2040));
            R(3) = R(29);
            gm_set_u8(R(31) + 1980, (uint8_t)R(26));
            NV_R(27, gm_u32(R(31) + 2044));
            gm_set_u32(R(31) + 1984, R(27));
            NV_R(28, gm_u32(R(31) + 2048));
            gm_set_u32(R(31) + 1988, R(28));
            R(12) = gm_u32(R(31) + 2052);
            gm_set_u32(R(31) + 1992, R(12));
            R(11) = gm_u32(R(31) + 2056);
            gm_set_u32(R(31) + 1996, R(11));
            R(10) = gm_u32(R(31) + 2060);
            gm_set_u32(R(31) + 2000, R(10));
            R(9) = gm_u32(R(31) + 2064);
            gm_set_u32(R(31) + 2004, R(9));
            R(8) = gm_u32(R(31) + 2068);
            gm_set_u32(R(31) + 2008, R(8));
            R(7) = gm_u32(R(31) + 2072);
            gm_set_u32(R(31) + 2012, R(7));
            R(6) = gm_u32(R(31) + 2076);
            gm_set_u32(R(31) + 2016, R(6));
            R(5) = gm_u8(R(31) + 2080);
            gm_set_u8(R(31) + 2020, (uint8_t)R(5));
            R(4) = gm_u8(R(31) + 2081);
            gm_set_u8(R(31) + 2021, (uint8_t)R(4));
            R(0) = gm_u8(R(31) + 2082);
            gm_set_u8(R(31) + 2022, (uint8_t)R(0));
            LFS(0, R(31) + 2084);
            STFS(R(31) + 2024, 0);
            F(3) = frsp(F(0));
            LFS(0, R(31) + 2088);
            STFS(R(31) + 2028, 0);
            F(2) = frsp(F(0));
            LFS(0, R(31) + 2092);
            STFS(R(31) + 2032, 0);
            F(1) = frsp(F(0));
            LFS(0, R(31) + 2096);
            STFS(R(31) + 2036, 0);
            F(0) = frsp(F(0));
            STFS(R(31) + 2084, 3);
            STFS(R(31) + 2088, 2);
            STFS(R(31) + 2092, 1);
            STFS(R(31) + 2096, 0);
            BL(0x807A4BF0u, hle_fn_2_37360);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 60);
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x807A4C20: whether the shown players' counts (+ 1984 ..) have reached their totals (+ 2044 / + 2104 / + 2164 ..) (by use) */
static void rd_allCounted(GM_CTX) {
    R(0) = gm_u8(R(3) + 2201);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 2044);
        R(0) = gm_u32(R(3) + 1984);
        if (CMPS(R(0), R(4)) >= 0) {
            R(5) = gm_u32(R(3) + 2104);
            if (CMPS(R(4), R(5)) >= 0) {
                R(0) = gm_u32(R(3) + 2164);
                if (CMPS(R(5), R(0)) >= 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(3) + 2141);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 2044);
        R(0) = gm_u32(R(3) + 1984);
        if (CMPS(R(0), R(4)) >= 0) {
            R(0) = gm_u32(R(3) + 2104);
            if (CMPS(R(4), R(0)) >= 0) {
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(3) + 2081);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 1984);
        R(0) = gm_u32(R(3) + 2044);
        if (CMPS(R(4), R(0)) >= 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x807A4CD0: the card's texts (dMessage_c::getMesRes, WriteBMGToTextBox) (by use) */
static void rd_writeTexts(GM_CTX) {
    I2_FN(0x807A4CD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(25, R(4));
    BL(0x807A4CF0u, hle_getMesRes__10dMessage_cFv);
    NV_R(28, R(3));
    NV_R(30, R(24));
    NV_R(27, 0);
    NV_R(26, 0);
    NV_R(31, 0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        gm_set_u32(R(30) + 2012, R(26));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 2016);
            R(4) = R(28);
            R(6) = R(27);
            R(5) = 101;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = 0;
            NV_R(29, R(24) + R(0));
            R(3) = gm_u32(R(29) + 1868);
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x807A4D38u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(3) = gm_u32(R(29) + 1884);
            R(4) = R(28);
            R(6) = R(27) + 4;
            R(5) = 101;
            R(7) = 0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x807A4D54u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        }
        if (CMPS(R(26), 3) != 0) {
            R(3) = gm_u32(R(30) + 1984);
            R(0) = gm_u32(R(30) + 2044);
            if (CMPS(R(3), R(0)) != 0) {
                NV_R(27, R(26) + 1);
            }
        }
        NV_R(26, R(26) + 1);
        gm_set_u8(R(30) + 2020, (uint8_t)R(31));
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(30, R(30) + 60);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807A4DA0: probably the counting sound (SndAudioMgr::startSystemSe) for + 2260 (by use) */
static void rd_countSound(GM_CTX) {
    I2_FN(0x807A4DA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2260);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(4) = 156;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A4E08u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = gm_u32(R(31) + 2260);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 2260, R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80430000u;
            R(4) = 157;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A4E20u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = gm_u32(R(31) + 2260);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 2260, R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = 0x80430000u;
            R(4) = 158;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A4E38u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = gm_u32(R(31) + 2260);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 2260, R(0));
            return;
        }
        R(3) = gm_u32(R(31) + 2260);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 2260, R(0));
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 155;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807A4DF0u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = gm_u32(R(31) + 2260);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 2260, R(0));
}

/* 0x807A4E60: probably the position for a player's effect (GetPosForLayoutEffect) by its rank (+ 2012 ..) (by use) */
static void rd_effectPos(GM_CTX) {
    I2_FN(0x807A4E60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u8(R(3) + 2225);
    NV_R(28, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80930000u;
        NV_R(31, R(28));
        LFS(31, F_0);
        NV_R(30, R(3) + 520);
        NV_R(29, 0);
        NV_R(27, 0x80950000u);
        for (;;) {
            R(0) = gm_u32(R(31) + 2012);
            if (CMPS(R(0), 0) == 0) {
                R(4) = gm_u32(R(31) + 2016);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                int skip_2 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    skip_2 = 1;
                }
                if (!skip_2) {
                    if (CMPS(R(4), 1) == 0) {
                        R(0) = 1;
                        skip_2 = 1;
                    }
                    if (!skip_2) {
                        R(3) = R(4) - 2;
                        { uint32_t a_ = R(4); R(0) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
                        R(0) = ~(R(3) | R(0));
                        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (v_ >> 31); }
                        R(0) = R(3) + 3;
                    }
                }
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = sp + 8;
                R(5) = R(28) + R(0);
                R(4) = 0;
                NV_R(25, gm_u32(R(5) + 1964));
                R(5) = gm_u32(R(25) + 144);
                gm_set_u32(sp + 36, R(5));
                R(0) = gm_u32(R(25) + 160);
                gm_set_u32(sp + 52, R(0));
                NV_R(26, gm_u32(R(25) + 132));
                R(12) = gm_u32(R(25) + 136);
                R(11) = gm_u32(R(25) + 140);
                R(10) = gm_u32(R(25) + 148);
                R(9) = gm_u32(R(25) + 152);
                R(8) = gm_u32(R(25) + 156);
                R(7) = gm_u32(R(25) + 164);
                R(6) = gm_u32(R(25) + 168);
                R(5) = gm_u32(R(25) + 172);
                R(0) = gm_u32(R(25) + 176);
                LFS(1, sp + 36);
                LFS(0, sp + 52);
                gm_set_u32(sp + 24, R(26));
                gm_set_u32(sp + 28, R(12));
                gm_set_u32(sp + 32, R(11));
                gm_set_u32(sp + 40, R(10));
                gm_set_u32(sp + 44, R(9));
                gm_set_u32(sp + 48, R(8));
                gm_set_u32(sp + 56, R(7));
                gm_set_u32(sp + 60, R(6));
                gm_set_u32(sp + 64, R(5));
                gm_set_u32(sp + 68, R(0));
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                STFS(sp + 16, 31);
                BL(0x807A4F74u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
                R(12) = gm_u32(R(30) + 0);
                R(3) = R(30);
                R(4) = R(27) - 13604;
                R(6) = sp + 8;
                R(12) = gm_u32(R(12) + 160);
                R(5) = 0;
                R(7) = 0;
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x807A4F9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(29, R(29) + 1);
            NV_R(30, R(30) + 296);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            NV_R(31, R(31) + 60);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 112;
}

/* 0x807A4FD0: an effect at a pane (GetPosForLayoutEffect, mEf::createEffect) (by use) */
static void rd_effect(GM_CTX) {
    I2_FN(0x807A4FD0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2256);
    R(0) = ((int32_t)R(0) * 60);
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 2012);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(5) = gm_u32(R(4) + 2016);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 5;
        skip_3 = 1;
    }
    if (!skip_3) {
        if (CMPS(R(5), 1) == 0) {
            R(0) = 6;
            skip_3 = 1;
        }
        if (!skip_3) {
            R(4) = R(5) - 2;
            { uint32_t a_ = R(5); R(0) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
            R(0) = ~(R(4) | R(0));
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (v_ >> 31); }
            R(0) = R(4) + 8;
        }
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = 0x80930000u;
    R(3) = R(3) + R(0);
    LFS(0, F_0);
    NV_R(30, gm_u32(R(3) + 1768));
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = gm_u32(R(30) + 144);
    gm_set_u32(sp + 36, R(5));
    R(0) = gm_u32(R(30) + 160);
    gm_set_u32(sp + 52, R(0));
    NV_R(31, gm_u32(R(30) + 132));
    R(12) = gm_u32(R(30) + 136);
    R(11) = gm_u32(R(30) + 140);
    R(10) = gm_u32(R(30) + 148);
    R(9) = gm_u32(R(30) + 152);
    R(8) = gm_u32(R(30) + 156);
    R(7) = gm_u32(R(30) + 164);
    R(6) = gm_u32(R(30) + 168);
    R(5) = gm_u32(R(30) + 172);
    R(0) = gm_u32(R(30) + 176);
    LFS(2, sp + 36);
    LFS(1, sp + 52);
    gm_set_u32(sp + 24, R(31));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 40, R(10));
    gm_set_u32(sp + 44, R(9));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(5));
    gm_set_u32(sp + 68, R(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x807A50C8u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(5) = sp + 8;
    R(3) = RD_DATA_CAF0;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x807A50E4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x807A5100: probably one step of the count: the score (+ 1984 ..) raised towards its total, the coins and star coins (+ 1992 ..) down (by use) */
static void rd_countStep(GM_CTX) {
    GM_FN(0x807A5100u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 2021);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 1984);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 1992);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(3) + 1980);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(0) = gm_u8(R(3) + 2081);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 2044);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 2052);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(3) + 2040);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(0) = gm_u8(R(3) + 2141);
    R(4) = R(3) + 120;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(4) + 1984);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(4) + 1992);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(4) + 1980);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(0) = gm_u8(R(4) + 2081);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(4) + 2044);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(4) + 2052);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(4) + 2040);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(6) = sp + 8;
    R(5) = RD_RO_53A8;
    R(8) = 0;
    R(0) = 4;
    for (;;) {
        R(7) = R(3);
        R(9) = gm_u32(R(5) + 0);
        R(10) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(4) = gm_u32(R(7) + 2016);
            if (CMPS(R(9), R(4)) == 0) {
                R(4) = ((int32_t)R(10) * 60);
                R(7) = R(3) + R(4);
                R(4) = gm_u8(R(7) + 1980);
                gm_set_u8(R(6) + 0, (uint8_t)R(4));
                R(4) = gm_u32(R(7) + 1984);
                gm_set_u32(R(6) + 4, R(4));
                R(4) = gm_u32(R(7) + 1988);
                gm_set_u32(R(6) + 8, R(4));
                R(4) = gm_u32(R(7) + 1992);
                gm_set_u32(R(6) + 12, R(4));
                R(4) = gm_u32(R(7) + 1996);
                gm_set_u32(R(6) + 16, R(4));
                R(4) = gm_u32(R(7) + 2000);
                gm_set_u32(R(6) + 20, R(4));
                R(4) = gm_u32(R(7) + 2004);
                gm_set_u32(R(6) + 24, R(4));
                R(4) = gm_u32(R(7) + 2008);
                gm_set_u32(R(6) + 28, R(4));
                R(4) = gm_u32(R(7) + 2012);
                gm_set_u32(R(6) + 32, R(4));
                R(4) = gm_u32(R(7) + 2016);
                gm_set_u32(R(6) + 36, R(4));
                R(4) = gm_u8(R(7) + 2020);
                gm_set_u8(R(6) + 40, (uint8_t)R(4));
                R(4) = gm_u8(R(7) + 2021);
                gm_set_u8(R(6) + 41, (uint8_t)R(4));
                R(4) = gm_u8(R(7) + 2022);
                gm_set_u8(R(6) + 42, (uint8_t)R(4));
                LFS(0, R(7) + 2024);
                STFS(R(6) + 44, 0);
                LFS(0, R(7) + 2028);
                STFS(R(6) + 48, 0);
                LFS(0, R(7) + 2032);
                STFS(R(6) + 52, 0);
                LFS(0, R(7) + 2036);
                STFS(R(6) + 56, 0);
            } else {
                R(7) = R(7) + 60;
                R(10) = R(10) + 1;
                ctx->ctr--;
                if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
            }
            break;
        }
        R(8) = R(8) + 1;
        R(6) = R(6) + 60;
        cr_cmp_s(ctx, 0, (int32_t)R(8), 4);
        R(5) = R(5) + 4;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 4;
    R(4) = sp + 8;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        gm_set_u8(R(3) + 1980, (uint8_t)R(0));
        R(0) = gm_u32(R(4) + 4);
        gm_set_u32(R(3) + 1984, R(0));
        R(0) = gm_u32(R(4) + 8);
        gm_set_u32(R(3) + 1988, R(0));
        R(0) = gm_u32(R(4) + 12);
        gm_set_u32(R(3) + 1992, R(0));
        R(0) = gm_u32(R(4) + 16);
        gm_set_u32(R(3) + 1996, R(0));
        R(0) = gm_u32(R(4) + 20);
        gm_set_u32(R(3) + 2000, R(0));
        R(0) = gm_u32(R(4) + 24);
        gm_set_u32(R(3) + 2004, R(0));
        R(0) = gm_u32(R(4) + 28);
        gm_set_u32(R(3) + 2008, R(0));
        R(0) = gm_u32(R(4) + 32);
        gm_set_u32(R(3) + 2012, R(0));
        R(0) = gm_u32(R(4) + 36);
        gm_set_u32(R(3) + 2016, R(0));
        R(0) = gm_u8(R(4) + 40);
        gm_set_u8(R(3) + 2020, (uint8_t)R(0));
        R(0) = gm_u8(R(4) + 41);
        gm_set_u8(R(3) + 2021, (uint8_t)R(0));
        R(0) = gm_u8(R(4) + 42);
        gm_set_u8(R(3) + 2022, (uint8_t)R(0));
        LFS(0, R(4) + 44);
        STFS(R(3) + 2024, 0);
        LFS(0, R(4) + 48);
        STFS(R(3) + 2028, 0);
        LFS(0, R(4) + 52);
        STFS(R(3) + 2032, 0);
        LFS(0, R(4) + 56);
        R(4) = R(4) + 60;
        STFS(R(3) + 2036, 0);
        R(3) = R(3) + 60;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x807A5370: dPointResultDateFile_c::initializeState_Initial (its StateID's, sinit) */
static void rd_initializeState_Initial(GM_CTX) {
    I2_FN(0x807A5370u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(4) = R(30);
        R(3) = R(29) + RD_LAYOUT;
        R(5) = 0;
        BL(0x807A53A4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(31) + 1900);
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(31, R(31) + 4);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x807A53E0: dPointResultDateFile_c::executeState_Initial (its StateID's, sinit) */
static void rd_executeState_Initial(GM_CTX) {
    I2_FN(0x807A53E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    R(4) = 0x80930000u;
    NV_R(25, gm_u32(D_80429FB0));
    NV_R(31, R(3));
    LFS(31, F_0);
    NV_R(27, R(31));
    NV_R(26, R(25));
    NV_R(28, PY_PLAYER_TYPE);
    NV_R(23, 0);
    NV_R(30, 0);
    NV_R(29, 1);
    for (;;) {
        NV_R(24, gm_u32(R(28) + 0));
        R(3) = R(23);
        gm_set_u32(R(27) + 2012, R(23));
        gm_set_u32(R(27) + 2016, R(24));
        BL(0x807A5440u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u8(R(27) + 2021, (uint8_t)R(29));
            R(3) = R(25) + R(24);
            R(0) = gm_u32(R(26) + 72);
            gm_set_u32(R(27) + 2000, R(0));
            R(0) = gm_u32(R(26) + 72);
            gm_set_u32(R(27) + 1984, R(0));
            R(0) = gm_u32(R(26) + 72);
            gm_set_u32(R(27) + 1988, R(0));
            R(0) = gm_u8(R(3) + 88);
            gm_set_u8(R(27) + 1980, (uint8_t)R(0));
            R(0) = gm_u32(R(26) + 40);
            gm_set_u32(R(27) + 1992, R(0));
            gm_set_u32(R(27) + 1996, R(0));
            R(0) = gm_u32(R(26) + 8);
            gm_set_u32(R(27) + 2004, R(0));
            gm_set_u32(R(27) + 2008, R(0));
        } else {
            gm_set_u8(R(27) + 1980, (uint8_t)R(30));
            gm_set_u32(R(27) + 1984, R(30));
            gm_set_u32(R(27) + 1988, R(30));
            gm_set_u8(R(27) + 2021, (uint8_t)R(30));
            gm_set_u8(R(27) + 2022, (uint8_t)R(30));
            gm_set_u32(R(27) + 1992, R(30));
            gm_set_u32(R(27) + 1996, R(30));
            gm_set_u32(R(27) + 2004, R(30));
            gm_set_u32(R(27) + 2008, R(30));
        }
        STFS(R(27) + 2032, 31);
        R(3) = R(31);
        R(4) = R(23);
        gm_set_u8(R(27) + 2020, (uint8_t)R(30));
        BL(0x807A54C4u, hle_fn_2_372D0);
        NV_R(23, R(23) + 1);
        NV_R(27, R(27) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(26, R(26) + 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x807A54E4u, hle_fn_2_37950);
    NV_R(23, 33);
    for (;;) {
        R(4) = R(23);
        R(3) = R(31) + RD_LAYOUT;
        R(5) = 0;
        BL(0x807A54F8u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(23, R(23) + 1);
        if (CMPS(R(23), 44) > 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x807A550Cu, hle_fn_2_36F60);
    R(3) = R(31);
    BL(0x807A5514u, hle_fn_2_37220);
    R(3) = R(31);
    R(4) = 1;
    BL(0x807A5520u, hle_fn_2_37520);
    R(5) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 2222, (uint8_t)R(5));
    R(3) = R(31) + RD_STATE;
    gm_set_u8(R(31) + 2221, (uint8_t)R(0));
    R(4) = RD_SID_ONSATGEWAIT;
    gm_set_u8(R(31) + 2224, (uint8_t)R(5));
    R(12) = gm_u32(R(31) + RD_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A5550u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x807A5570: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x68) */
static void rd_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A5580: dPointResultDateFile_c::finalizeState_Initial (its StateID's, sinit) */
static void rd_finalizeState_Initial(GM_CTX) {
    return;
}

/* 0x807A5590: dPointResultDateFile_c::initializeState_OnSatgeWait (its StateID's, sinit) */
static void rd_initializeState_OnSatgeWait(GM_CTX) {
    I2_FN(0x807A5590u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = gm_u32(R(3) + 1764);
    NV_R(26, R(3));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1768);
    R(4) = gm_u32(R(26) + 1772);
    BL(0x807A55C8u, hle_fn_802AB810);
    R(3) = gm_u32(R(26) + 1768);
    R(4) = gm_u32(R(26) + 1776);
    BL(0x807A55D4u, hle_fn_802AB810);
    R(3) = gm_u32(R(26) + 1768);
    R(4) = gm_u32(R(26) + 1780);
    BL(0x807A55E0u, hle_fn_802AB810);
    R(3) = gm_u32(R(26) + 1768);
    R(4) = gm_u32(R(26) + 1784);
    BL(0x807A55ECu, hle_fn_802AB810);
    R(3) = R(26);
    BL(0x807A55F4u, hle_fn_2_37360);
    NV_R(29, R(26));
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 1);
    for (;;) {
        gm_set_u32(R(29) + 2012, R(28));
        NV_R(27, gm_u32(R(29) + 2016));
        R(3) = gm_u32(R(26) + 1768);
        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
        R(4) = R(26) + R(0);
        R(4) = gm_u32(R(4) + 1772);
        BL(0x807A5620u, hle_fn_802AB7C0);
        R(0) = gm_u32(R(29) + 1992);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(R(29) + 2022, (uint8_t)R(30));
            R(3) = R(26) + RD_LAYOUT;
            R(4) = R(27) + 25;
            R(5) = 0;
            BL(0x807A5640u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            gm_set_u8(R(29) + 2022, (uint8_t)R(31));
            R(3) = R(26) + RD_LAYOUT;
            R(4) = R(27) + 25;
            R(5) = 1;
            BL(0x807A5658u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 60);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x807A5680: dPointResultDateFile_c::executeState_OnSatgeWait (its StateID's, sinit) */
static void rd_executeState_OnSatgeWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 2224);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 1;
    gm_set_u8(R(3) + 2221, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + RD_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 19016;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A56AC: (empty; no StateID or vtable here refers to it) (by use) */
static void rd_noop_a56ac(GM_CTX) {
    return;
}

/* 0x807A56B0: dPointResultDateFile_c::finalizeState_OnSatgeWait (its StateID's, sinit) */
static void rd_finalizeState_OnSatgeWait(GM_CTX) {
    return;
}

/* 0x807A56C0: dPointResultDateFile_c::initializeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rd_initializeState_OnSatgeAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A56C0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + RD_LAYOUT;
        R(4) = R(31) + 12;
        R(5) = 0;
        BL(0x807A56ECu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A5710: dPointResultDateFile_c::executeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rd_executeState_OnSatgeAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A5710u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + RD_LAYOUT;
    BL(0x807A5730u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + RD_STATE);
        R(3) = R(31) + RD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_SCORECALCSTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A5754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A5770: dPointResultDateFile_c::finalizeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rd_finalizeState_OnSatgeAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807A5780: dPointResultDateFile_c::initializeState_ScoreCalcStartWait (its StateID's, sinit) */
static void rd_initializeState_ScoreCalcStartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2222, (uint8_t)R(0));
}

/* 0x807A5790: dPointResultDateFile_c::executeState_ScoreCalcStartWait (its StateID's, sinit) */
static void rd_executeState_ScoreCalcStartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 2222);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + RD_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RD_SID_COINADD;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A57B4: (empty; no StateID or vtable here refers to it) (by use) */
static void rd_noop_a57b4(GM_CTX) {
    return;
}

/* 0x807A57C0: dPointResultDateFile_c::finalizeState_ScoreCalcStartWait (its StateID's, sinit) */
static void rd_finalizeState_ScoreCalcStartWait(GM_CTX) {
    return;
}

/* 0x807A57D0: dPointResultDateFile_c::initializeState_CoinAdd (its StateID's, sinit) */
static void rd_initializeState_CoinAdd(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2240, R(0));
}

/* 0x807A57E0: dPointResultDateFile_c::executeState_CoinAdd (its StateID's, sinit) */
static void rd_executeState_CoinAdd(GM_CTX) {
    I2_FN(0x807A57E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(4) = 2304;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A5814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        NV_R(28, R(31));
        NV_R(27, 0);
        NV_R(26, 0);
        NV_R(30, 1);
        NV_R(29, 0);
        for (;;) {
            R(0) = gm_u8(R(28) + 2021);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(28) + 1984);
                R(0) = gm_u32(R(28) + 1992);
                R(0) = R(3) + R(0);
                gm_set_u32(R(28) + 1984, R(0));
                gm_set_u32(R(28) + 1992, R(29));
                R(0) = gm_u8(R(28) + 2022);
                if (CMPS(R(0), 0) == 0) {
                    R(4) = gm_u32(R(28) + 2016);
                    R(3) = R(31) + RD_LAYOUT;
                    R(5) = 0;
                    gm_set_u8(R(28) + 2022, (uint8_t)R(30));
                    R(4) = R(4) + 25;
                    BL(0x807A5874u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                }
                R(0) = gm_u32(R(28) + 1996);
                if (CMPS(R(0), 0) != 0) {
                    NV_R(27, 1);
                }
            }
            NV_R(26, R(26) + 1);
            NV_R(28, R(28) + 60);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(31);
        BL(0x807A589Cu, hle_fn_2_36F60);
        if (CMPS(R(27), 0) != 0) {
            R(3) = 0x80430000u;
            R(4) = 150;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A58B8u, fn_801953A0);
        }
        R(12) = gm_u32(R(31) + RD_STATE);
        R(3) = R(31) + RD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_STARCOINTOSCORESTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A58D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(3) = gm_u32(R(31) + 2240);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 2240, R(0));
        R(11) = sp + 32;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(31) + 2240, R(0));
    NV_R(29, R(31));
    NV_R(26, 0);
    NV_R(27, 0);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u8(R(29) + 2021);
        if (CMPS(R(0), 0) != 0) {
            NV_R(28, gm_u32(R(29) + 1992));
            R(4) = gm_u32(R(29) + 2016);
            if (CMPS(R(28), 0) != 0) {
                R(3) = gm_u32(R(29) + 1984);
                NV_R(28, R(28) - 1);
                R(0) = R(3) + 1;
                gm_set_u32(R(29) + 1984, R(0));
            } else {
                R(0) = gm_u8(R(29) + 2022);
                if (CMPS(R(0), 0) == 0) {
                    gm_set_u8(R(29) + 2022, (uint8_t)R(30));
                    R(3) = R(31) + RD_LAYOUT;
                    R(4) = R(4) + 25;
                    R(5) = 0;
                    BL(0x807A5958u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                }
                NV_R(26, R(26) + 1);
            }
            gm_set_u32(R(29) + 1992, R(28));
        } else {
            NV_R(26, R(26) + 1);
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 60);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x807A5980u, hle_fn_2_36F60);
    if (CMPS(R(26), 4) >= 0) {
        R(0) = gm_u8(R(31) + 2021);
        R(4) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 1996);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        R(0) = gm_u8(R(31) + 2081);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 2056);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        R(0) = gm_u8(R(31) + 2141);
        R(3) = R(31) + 120;
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 1996);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        R(0) = gm_u8(R(3) + 2081);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 2056);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0x80430000u;
            R(4) = 151;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A5A1Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
        R(12) = gm_u32(R(31) + RD_STATE);
        R(3) = R(31) + RD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_STARCOINTOSCORESTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A5A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 150;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807A5A50u, fn_801953A0);
    R(11) = sp + 32;
}

/* 0x807A5A70: dPointResultDateFile_c::finalizeState_CoinAdd (its StateID's, sinit) */
static void rd_finalizeState_CoinAdd(GM_CTX) {
    R(6) = gm_u32(R(3) + 1996);
    R(5) = gm_u32(R(3) + 2056);
    R(4) = gm_u32(R(3) + 2116);
    R(0) = gm_u32(R(3) + 2176);
    gm_set_u32(R(3) + 1992, R(6));
    gm_set_u32(R(3) + 2052, R(5));
    gm_set_u32(R(3) + 2112, R(4));
    gm_set_u32(R(3) + 2172, R(0));
    hle_fn_2_36F60(ctx, base); return;
}

/* 0x807A5AA0: dPointResultDateFile_c::initializeState_StarCoinToScoreStartWait (its StateID's, sinit) */
static void rd_initializeState_StarCoinToScoreStartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2222, (uint8_t)R(0));
}

/* 0x807A5AB0: dPointResultDateFile_c::executeState_StarCoinToScoreStartWait (its StateID's, sinit) */
static void rd_executeState_StarCoinToScoreStartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 2222);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + RD_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RD_SID_STARCOINADD;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A5AD4: (empty; no StateID or vtable here refers to it) (by use) */
static void rd_noop_a5ad4(GM_CTX) {
    return;
}

/* 0x807A5AE0: dPointResultDateFile_c::finalizeState_StarCoinToScoreStartWait (its StateID's, sinit) */
static void rd_finalizeState_StarCoinToScoreStartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2244, R(0));
    gm_set_u32(R(3) + 2248, R(0));
}

/* 0x807A5AF0: dPointResultDateFile_c::initializeState_StarCoinAdd (its StateID's, sinit) */
static void rd_initializeState_StarCoinAdd(GM_CTX) {
    return;
}

/* 0x807A5B00: dPointResultDateFile_c::executeState_StarCoinAdd (its StateID's, sinit) */
static void rd_executeState_StarCoinAdd(GM_CTX) {
    I2_FN(0x807A5B00u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2248);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2248, R(0));
        return;
    }
    R(4) = gm_u32(R(3) + 2244);
    R(5) = 1;
    R(0) = 4;
    R(6) = R(31);
    { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(5) << s_; }
    R(5) = 0;
    R(4) = R(4) & 0xFFu;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(6) + 1980);
        R(0) = R(4) & R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = ((int32_t)R(5) * 60);
            R(5) = 0;
            R(6) = R(3) + R(0);
            R(3) = R(3) + 112;
            R(4) = gm_u32(R(6) + 1984);
            R(0) = R(4) + 10;
            gm_set_u32(R(6) + 1984, R(0));
            NV_R(30, gm_u32(R(6) + 2016));
            R(4) = R(30) + 29;
            BL(0x807A5B84u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(6) = ((int32_t)R(30) * 12);
            R(0) = gm_u32(R(31) + 2244);
            R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = RD_RO_5550;
            R(3) = R(31) + RD_LAYOUT;
            R(0) = R(5) + R(6);
            R(4) = gm_u32(R(4) + R(0));
            R(5) = 0;
            BL(0x807A5BACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = R(31);
            BL(0x807A5BB4u, hle_fn_2_36F60);
            R(12) = gm_u32(R(31) + RD_STATE);
            R(3) = R(31) + RD_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RD_SID_STARCOINANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A5BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(6) = R(6) + 60;
        R(5) = R(5) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(3) + 2244);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 2244, R(0));
    if (CMPS(R(0), 3) > 0) {
        { uint32_t ea_ = R(3) + 1704; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = RD_SID_RANKCHANGESTARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A5C0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A5C30: dPointResultDateFile_c::finalizeState_StarCoinAdd (its StateID's, sinit) */
static void rd_finalizeState_StarCoinAdd(GM_CTX) {
    return;
}

/* 0x807A5C40: dPointResultDateFile_c::initializeState_StarCoinAnimeEndWait (its StateID's, sinit) */
static void rd_initializeState_StarCoinAnimeEndWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 152;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    hle_startSystemSe__11SndAudioMgrFUiUl(ctx, base); return;
}

/* 0x807A5C60: dPointResultDateFile_c::executeState_StarCoinAnimeEndWait (its StateID's, sinit) */
static void rd_executeState_StarCoinAnimeEndWait(GM_CTX) {
    I2_FN(0x807A5C60u);
    NV_R(31, RD_RO_5580);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(29) + RD_LAYOUT;
        BL(0x807A5C94u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(30), 0xCu) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(29) + 2244);
    R(0) = R(3) + 1;
    gm_set_u32(R(29) + 2244, R(0));
    if (CMPS(R(0), 3) <= 0) {
        R(0) = 30;
        gm_set_u32(R(29) + 2248, R(0));
        R(3) = R(29) + RD_STATE;
        R(12) = gm_u32(R(29) + RD_STATE);
        R(4) = RD_SID_STARCOINADD;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A5CE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(29) + RD_STATE);
    R(3) = R(29) + RD_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = RD_SID_RANKCHANGESTARTWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807A5D04u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807A5D20: dPointResultDateFile_c::finalizeState_StarCoinAnimeEndWait (its StateID's, sinit) */
static void rd_finalizeState_StarCoinAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A5D30: dPointResultDateFile_c::initializeState_RankChangeStartWait (its StateID's, sinit) */
static void rd_initializeState_RankChangeStartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2222, (uint8_t)R(0));
}

/* 0x807A5D40: dPointResultDateFile_c::executeState_RankChangeStartWait (its StateID's, sinit) */
static void rd_executeState_RankChangeStartWait(GM_CTX) {
    I2_FN(0x807A5D40u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2223);
    if (CMPS(R(0), 0) != 0) {
        BL(0x807A5D64u, hle_fn_2_37470);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807A5D78u, hle_fn_2_37520);
            R(12) = gm_u32(R(31) + RD_STATE);
            R(3) = R(31) + RD_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RD_SID_BIGSMALLANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A5D94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(31);
            BL(0x807A5DA0u, hle_fn_2_37220);
            R(12) = gm_u32(R(31) + RD_STATE);
            R(3) = R(31) + RD_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RD_SID_RANKCHANGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A5DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807A5DD0: dPointResultDateFile_c::finalizeState_RankChangeStartWait (its StateID's, sinit) */
static void rd_finalizeState_RankChangeStartWait(GM_CTX) {
    hle_fn_2_37220(ctx, base); return;
}

/* 0x807A5DE0: dPointResultDateFile_c::initializeState_RankExitAnimeEndWait (its StateID's, sinit) */
static void rd_initializeState_RankExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807A5DE0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u8(R(31) + 2020);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + 2021);
            R(4) = gm_u32(R(31) + 2016);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29) + RD_LAYOUT;
                R(4) = R(4) + 8;
                R(5) = 0;
                BL(0x807A5E30u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 60);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A5E60: dPointResultDateFile_c::executeState_RankExitAnimeEndWait (its StateID's, sinit) */
static void rd_executeState_RankExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807A5E60u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + RD_LAYOUT;
        R(4) = R(31) + 8;
        BL(0x807A5E88u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) < 0) { GM_LOOP(); continue; }
            R(12) = gm_u32(R(30) + RD_STATE);
            R(3) = R(30) + RD_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RD_SID_RANKCHANGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A5EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        return;
    }
}

/* 0x807A5ED0: dPointResultDateFile_c::finalizeState_RankExitAnimeEndWait (its StateID's, sinit) */
static void rd_finalizeState_RankExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A5EE0: dPointResultDateFile_c::initializeState_RankChange (its StateID's, sinit) */
static void rd_initializeState_RankChange(GM_CTX) {
    I2_FN(0x807A5EE0u);
    gptr sp = gm_frame_sp;
    R(4) = RD_RO_53A8;
    LFS(0, R(4) + 520);
    LFS(31, R(4) + 416);
    LFS(30, R(4) + 524);
    NV_R(31, R(3));
    NV_R(30, R(31));
    NV_R(29, 0);
    STFS(R(3) + 2268, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x807A5F38u, hle_fn_2_37290);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(4) = gm_u32(R(3) + 1772);
        R(0) = gm_u32(R(4) + 48);
        gm_set_u32(sp + 24, R(0));
        R(3) = gm_u32(R(4) + 44);
        R(4) = gm_u32(R(4) + 52);
        LFS(0, sp + 24);
        STFS(R(30) + 2024, 0);
        FS(0, F(30) + F(0));
        R(0) = gm_u32(R(30) + 2016);
        gm_set_u32(sp + 20, R(3));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        FU(0) = fctiw_bits(F(0), 1);
        R(3) = R(31) + R(0);
        gm_set_u32(sp + 28, R(4));
        R(4) = gm_u32(R(3) + 1772);
        { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(R(4) + 48);
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u32(R(4) + 52);
        LFS(0, sp + 12);
        R(3) = gm_u32(R(4) + 44);
        FS(0, F(30) + F(0));
        R(4) = gm_u32(sp + 36);
        gm_set_u32(sp + 16, R(0));
        FU(0) = fctiw_bits(F(0), 1);
        gm_set_u32(sp + 8, R(3));
        { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 44);
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        int skip_4 = 0;
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(31) + 2268);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(30) + 2028, 0);
            skip_4 = 1;
        }
        if (!skip_4) {
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + 2268);
                STFS(R(30) + 2028, 0);
                skip_4 = 1;
            }
            if (!skip_4) {
                STFS(R(30) + 2028, 31);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 60);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A6020: dPointResultDateFile_c::executeState_RankChange (its StateID's, sinit) */
static void rd_executeState_RankChange(GM_CTX) {
    I2_FN(0x807A6020u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 154;
    BL(0x807A6048u, fn_801953A0);
    R(3) = 0x80930000u;
    R(0) = 4;
    R(6) = R(31);
    LFS(1, F_0);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(6) + 2016);
        LFS(0, R(6) + 2028);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(31) + R(0);
        cr_fcmp(ctx, 0, F(0), F(1));
        R(4) = gm_u32(R(5) + 1772);
        R(0) = gm_u32(R(4) + 48);
        gm_set_u32(sp + 12, R(0));
        R(3) = gm_u32(R(4) + 44);
        LFS(2, sp + 12);
        R(0) = gm_u32(R(4) + 52);
        FS(2, F(2) + F(0));
        gm_set_u32(sp + 8, R(3));
        gm_set_u32(sp + 16, R(0));
        STFS(sp + 12, 2);
        int skip_5 = 0;
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(6) + 2024);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!CR_BIT(ctx, 0)) {
                skip_5 = 1;
            }
            if (!skip_5) {
                STFS(sp + 12, 0);
                STFS(R(6) + 2028, 1);
                skip_5 = 1;
            }
        }
        if (!skip_5) {
            LFS(0, R(6) + 2024);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                STFS(sp + 12, 0);
                STFS(R(6) + 2028, 1);
            }
        }
        R(3) = gm_u32(R(5) + 1772);
        R(6) = R(6) + 60;
        LFS(0, sp + 8);
        STFS(R(3) + 44, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 48, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 52, 0);
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    LFS(0, R(31) + 2028);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 2088);
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(31) + 2148);
            R(3) = R(31) + 120;
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 28);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, R(3) + 2088);
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
                R(0) = gm_u32(sp + 28);
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(31) + RD_STATE);
                    R(3) = R(31) + RD_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = RD_SID_BIGSMALLANIMEENDWAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807A616Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x807A6180: dPointResultDateFile_c::finalizeState_RankChange (its StateID's, sinit) */
static void rd_finalizeState_RankChange(GM_CTX) {
    return;
}

/* 0x807A6190: dPointResultDateFile_c::initializeState_BigSmallAnimeEndWait (its StateID's, sinit) */
static void rd_initializeState_BigSmallAnimeEndWait(GM_CTX) {
    I2_FN(0x807A6190u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    NV_R(30, gm_u32(R(3) + 1984));
    for (;;) {
        R(0) = gm_u8(R(31) + 2021);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 1984);
            R(4) = gm_u32(R(31) + 2016);
            if (CMPS(R(30), R(0)) == 0) {
                R(3) = R(28) + RD_LAYOUT;
                R(5) = 0;
                BL(0x807A61E4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            } else {
                R(3) = R(28) + RD_LAYOUT;
                R(4) = R(4) + 4;
                R(5) = 0;
                BL(0x807A61F8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 60);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A6230: dPointResultDateFile_c::executeState_BigSmallAnimeEndWait (its StateID's, sinit) */
static void rd_executeState_BigSmallAnimeEndWait(GM_CTX) {
    I2_FN(0x807A6230u);
    NV_R(31, R(3));
    R(3) = R(3) + RD_LAYOUT;
    BL(0x807A624Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 2021);
    R(4) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(31) + 1984);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    R(0) = gm_u8(R(31) + 2081);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(31) + 2044);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    R(0) = gm_u8(R(31) + 2141);
    R(3) = R(31) + 120;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 1984);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    R(0) = gm_u8(R(3) + 2081);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 2044);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(12) = gm_u32(R(31) + RD_STATE);
        R(3) = R(31) + RD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RD_SID_RANKONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A62F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 0;
    gm_set_u8(R(31) + 2223, (uint8_t)R(0));
    R(3) = R(31) + RD_STATE;
    R(12) = gm_u32(R(31) + RD_STATE);
    R(4) = RD_SID_GOALDEMOENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A6318u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807A6330: dPointResultDateFile_c::finalizeState_BigSmallAnimeEndWait (its StateID's, sinit) */
static void rd_finalizeState_BigSmallAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A6340: dPointResultDateFile_c::initializeState_RankOnStageAnimeEndWait (its StateID's, sinit) */
static void rd_initializeState_RankOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A6340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    BL(0x807A635Cu, hle_getMesRes__10dMessage_cFv);
    NV_R(28, 0);
    gm_set_u32(R(26) + 2256, R(28));
    NV_R(29, R(3));
    NV_R(31, R(26));
    NV_R(27, 0);
    for (;;) {
        gm_set_u32(R(31) + 2012, R(28));
        R(0) = gm_u8(R(31) + 2021);
        R(3) = gm_u32(R(31) + 2016);
        if (CMPS(R(0), 0) != 0) {
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(26) + 2256, R(27));
            NV_R(30, R(26) + R(0));
            R(4) = R(29);
            R(3) = gm_u32(R(30) + 1868);
            R(6) = R(28);
            R(5) = 101;
            R(7) = 0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x807A63ACu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(3) = gm_u32(R(30) + 1884);
            R(4) = R(29);
            R(6) = R(28) + 4;
            R(5) = 101;
            R(7) = 0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x807A63C8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        }
        if (CMPS(R(27), 3) != 0) {
            R(3) = gm_u32(R(31) + 1984);
            R(0) = gm_u32(R(31) + 2044);
            if (CMPS(R(3), R(0)) != 0) {
                NV_R(28, R(27) + 1);
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(31, R(31) + 60);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(26) + 2256);
    R(3) = R(26) + RD_LAYOUT;
    R(5) = 0;
    R(0) = ((int32_t)R(0) * 60);
    R(4) = R(26) + R(0);
    R(4) = gm_u32(R(4) + 2016);
    R(4) = R(4) + 12;
    BL(0x807A6414u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0;
    R(0) = 30;
    gm_set_u32(R(26) + 2260, R(3));
    R(3) = R(26);
    gm_set_u32(R(26) + 2264, R(0));
    BL(0x807A642Cu, hle_fn_2_375F0);
    R(3) = R(26);
    BL(0x807A6434u, hle_fn_2_37820);
    R(11) = sp + 32;
}

/* 0x807A6450: dPointResultDateFile_c::executeState_RankOnStageAnimeEndWait (its StateID's, sinit) */
static void rd_executeState_RankOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A6450u);
    R(4) = 12;
    NV_R(31, R(3));
    R(3) = R(3) + RD_LAYOUT;
    BL(0x807A6470u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + RD_LAYOUT;
        R(4) = 13;
        BL(0x807A6484u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + RD_LAYOUT;
            R(4) = 14;
            BL(0x807A6498u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + RD_LAYOUT;
                R(4) = 15;
                BL(0x807A64ACu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 2264);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = R(3) - 1;
                        gm_set_u32(R(31) + 2264, R(0));
                    } else {
                        R(3) = gm_u32(R(31) + 2256);
                        R(0) = 30;
                        gm_set_u32(R(31) + 2264, R(0));
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = R(3) - 1;
                            gm_set_u32(R(31) + 2256, R(0));
                            R(0) = ((int32_t)R(0) * 60);
                            R(3) = R(31) + RD_LAYOUT;
                            R(5) = 0;
                            R(4) = R(31) + R(0);
                            R(4) = gm_u32(R(4) + 2016);
                            R(4) = R(4) + 12;
                            BL(0x807A6508u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                            R(3) = R(31);
                            BL(0x807A6510u, hle_fn_2_375F0);
                            R(3) = R(31);
                            BL(0x807A6518u, hle_fn_2_37820);
                        } else {
                            R(12) = gm_u32(R(31) + RD_STATE);
                            R(3) = R(31) + RD_STATE;
                            R(12) = gm_u32(R(12) + 24);
                            R(4) = RD_SID_STARDISPWAIT;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x807A6538u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
            }
        }
    }
}

/* 0x807A6550: dPointResultDateFile_c::finalizeState_RankOnStageAnimeEndWait (its StateID's, sinit) */
static void rd_finalizeState_RankOnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A6560: dPointResultDateFile_c::initializeState_StarDispWait (its StateID's, sinit) */
static void rd_initializeState_StarDispWait(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 2252, R(0));
}

/* 0x807A6570: dPointResultDateFile_c::executeState_StarDispWait (its StateID's, sinit) */
static void rd_executeState_StarDispWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 2252);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2252, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 1704; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RD_SID_STARONSTAGE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A65A0: (empty; no StateID or vtable here refers to it) (by use) */
static void rd_noop_a65a0(GM_CTX) {
    return;
}

/* 0x807A65B0: dPointResultDateFile_c::finalizeState_StarDispWait (its StateID's, sinit) */
static void rd_finalizeState_StarDispWait(GM_CTX) {
    return;
}

/* 0x807A65C0: dPointResultDateFile_c::initializeState_StarOnStage (its StateID's, sinit) */
static void rd_initializeState_StarOnStage(GM_CTX) {
    I2_FN(0x807A65C0u);
    R(5) = R(3);
    R(6) = 0;
    R(0) = 2;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + 2012);
        R(4) = gm_u32(R(5) + 2016);
        if (CMPS(R(0), 0) != 0) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(3) + R(0);
            R(4) = gm_u32(R(4) + 1900);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
        } else {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(3) + 2228, R(4));
            R(4) = R(3) + R(0);
            R(4) = gm_u32(R(4) + 1900);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(5) + 2072);
        R(4) = gm_u32(R(5) + 2076);
        if (CMPS(R(0), 0) != 0) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(3) + R(0);
            R(4) = gm_u32(R(4) + 1900);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
        } else {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(3) + 2228, R(4));
            R(4) = R(3) + R(0);
            R(4) = gm_u32(R(4) + 1900);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
        }
        R(5) = R(5) + 120;
        R(6) = R(6) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = 16;
    R(5) = 0;
    R(3) = R(3) + 112;
    BL(0x807A6694u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 159;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807A66A8u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x807A66C0: dPointResultDateFile_c::executeState_StarOnStage (its StateID's, sinit) */
static void rd_executeState_StarOnStage(GM_CTX) {
    I2_FN(0x807A66C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    R(4) = -1;
    R(3) = R(3) + RD_LAYOUT;
    BL(0x807A66E4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(26) + 2012);
        R(3) = 0x80430000u;
        NV_R(29, gm_u32(INFO_P));
        NV_R(28, 0);
        if (CMPS(R(0), 0) == 0) {
            NV_R(28, 1);
        }
        R(0) = gm_u32(R(26) + 2072);
        if (CMPS(R(0), 0) == 0) {
            NV_R(28, R(28) + 1);
        }
        R(0) = gm_u32(R(26) + 2132);
        if (CMPS(R(0), 0) == 0) {
            NV_R(28, R(28) + 1);
        }
        R(0) = gm_u32(R(26) + 2192);
        if (CMPS(R(0), 0) == 0) {
            NV_R(28, R(28) + 1);
        }
        NV_R(30, R(26));
        NV_R(27, 0);
        NV_R(31, 0x80430000u);
        for (;;) {
            R(0) = gm_u32(R(30) + 2012);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(30) + 2021);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = gm_u32(R(30) + 2016);
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(29) + R(0);
                    R(5) = gm_u32(R(3) + 1004);
                    R(5) = R(5) + 1;
                    if (CMPS(R(5), 999) >= 0) {
                        R(5) = 999;
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    gm_set_u32(R(3) + 1004, R(5));
                    int skip_6 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        skip_6 = 1;
                    }
                    if (!skip_6) {
                        if (CMPS(R(28), 2) >= 0) {
                            R(3) = gm_u32(R(31) - 23416);
                            R(4) = 858;
                            R(5) = 1;
                            BL(0x807A67A0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        } else {
                            R(3) = gm_u32(R(31) - 23416);
                            R(4) = 864;
                            R(5) = 1;
                            BL(0x807A67B4u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        }
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                        int skip_7 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            skip_7 = 1;
                        }
                        if (!skip_7) {
                            if (CMPS(R(28), 2) >= 0) {
                                R(3) = gm_u32(R(31) - 23416);
                                R(4) = 929;
                                R(5) = 1;
                                BL(0x807A67D8u, hle_startSystemSe__11SndAudioMgrFUiUl);
                            } else {
                                R(3) = gm_u32(R(31) - 23416);
                                R(4) = 935;
                                R(5) = 1;
                                BL(0x807A67ECu, hle_startSystemSe__11SndAudioMgrFUiUl);
                            }
                        } else {
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                            int skip_8 = 0;
                            if (!CR_BIT(ctx, 2)) {
                                skip_8 = 1;
                            }
                            if (!skip_8) {
                                if (CMPS(R(28), 2) >= 0) {
                                    R(3) = gm_u32(R(31) - 23416);
                                    R(4) = 1000;
                                    R(5) = 1;
                                    BL(0x807A6810u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                } else {
                                    R(3) = gm_u32(R(31) - 23416);
                                    R(4) = 1006;
                                    R(5) = 1;
                                    BL(0x807A6824u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                }
                            } else {
                                if (CMPS(R(28), 2) >= 0) {
                                    R(3) = gm_u32(R(31) - 23416);
                                    R(4) = 1070;
                                    R(5) = 1;
                                    BL(0x807A6840u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                } else {
                                    R(3) = gm_u32(R(31) - 23416);
                                    R(4) = 1076;
                                    R(5) = 1;
                                    BL(0x807A6854u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                }
                            }
                        }
                    }
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(30, R(30) + 60);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
        R(0) = 0;
        gm_set_u8(R(26) + 2223, (uint8_t)R(0));
        R(3) = R(26) + RD_STATE;
        R(12) = gm_u32(R(26) + RD_STATE);
        R(4) = RD_SID_GOALDEMOENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A6888u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 32;
}

/* 0x807A68A0: dPointResultDateFile_c::finalizeState_StarOnStage (its StateID's, sinit) */
static void rd_finalizeState_StarOnStage(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 2225, (uint8_t)R(0));
}

/* 0x807A68B0: dPointResultDateFile_c::initializeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rd_initializeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A68C0: dPointResultDateFile_c::executeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rd_executeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A68D0: dPointResultDateFile_c::finalizeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rd_finalizeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A68E0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void rd_stateFct_build(GM_CTX) {
    I2_FN(0x807A68E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A6910u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807A6940: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void rd_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807A6950: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void rd_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A6970: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void rd_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A6990: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void rd_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A69B0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x5C) */
static void rd_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A69C0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x64) */
static void rd_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A69D0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x6C) */
static void rd_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A69E0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x70) */
static void rd_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A69F0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x74) */
static void rd_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A6A00: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x78) */
static void rd_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A6A10: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094CB00 + 0x7C) */
static void rd_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A6AB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rd_sinit(GM_CTX) {
    I2_FN(0x807A6AB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 608;
    NV_R(29, RD_PROFILE);
    R(3) = R(29) + 3072;
    NV_R(27, gm_u32(R(29) + 3072));
    R(6) = R(29) + 3084;
    R(5) = R(29) + 3096;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RD_BSS_49B8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 3648;
    R(10) = gm_u32(R(29) + 3084);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3096);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(27));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x807A6B34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 572));
    NV_R(30, RD_DATA_D1C0);
    R(12) = gm_u32(sp + 576);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 580);
    R(4) = R(31) + 30400;
    R(10) = gm_u32(sp + 560);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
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
    BL(0x807A6B9Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3108;
    R(6) = R(29) + 3120;
    R(5) = R(29) + 3132;
    NV_R(27, gm_u32(R(29) + 3108));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3688;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 3120);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3132);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(27));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x807A6BFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x807A6C58u, __register_global_object_8076D820);
    R(3) = R(29) + 3144;
    R(6) = R(29) + 3156;
    R(5) = R(29) + 3168;
    NV_R(27, gm_u32(R(29) + 3144));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3732;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 3156);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3168);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x807A6CB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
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
    BL(0x807A6D14u, __register_global_object_8076D820);
    R(3) = R(29) + 3180;
    R(6) = R(29) + 3192;
    R(5) = R(29) + 3204;
    NV_R(27, gm_u32(R(29) + 3180));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3788;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 3192);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3204);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(27));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x807A6D74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x807A6DD0u, __register_global_object_8076D820);
    R(3) = R(29) + 3216;
    R(6) = R(29) + 3228;
    R(5) = R(29) + 3240;
    NV_R(27, gm_u32(R(29) + 3216));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 3228);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3240);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(27));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x807A6E30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x807A6E8Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3252;
    R(6) = R(29) + 3264;
    R(5) = R(29) + 3276;
    NV_R(27, gm_u32(R(29) + 3252));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3880;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 3264);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3276);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(27));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x807A6EECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x807A6F48u, __register_global_object_8076D820);
    R(3) = R(29) + 3288;
    R(6) = R(29) + 3300;
    R(5) = R(29) + 3312;
    NV_R(27, gm_u32(R(29) + 3288));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 3300);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3312);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(27));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x807A6FA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A7004u, __register_global_object_8076D820);
    R(3) = R(29) + 3324;
    R(6) = R(29) + 3336;
    R(5) = R(29) + 3348;
    NV_R(27, gm_u32(R(29) + 3324));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 3336);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3348);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x807A7064u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A70C0u, __register_global_object_8076D820);
    R(3) = R(29) + 3360;
    R(6) = R(29) + 3372;
    R(5) = R(29) + 3384;
    NV_R(27, gm_u32(R(29) + 3360));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4040;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 3372);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3384);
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
    BL(0x807A7120u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A717Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3396;
    R(6) = R(29) + 3408;
    R(5) = R(29) + 3420;
    NV_R(27, gm_u32(R(29) + 3396));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 3408);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3420);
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
    BL(0x807A71DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A7238u, __register_global_object_8076D820);
    R(3) = R(29) + 3432;
    R(6) = R(29) + 3444;
    R(5) = R(29) + 3456;
    NV_R(27, gm_u32(R(29) + 3432));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4148;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 3444);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3456);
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
    BL(0x807A7298u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 656, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A72F4u, __register_global_object_8076D820);
    R(3) = R(29) + 3468;
    R(6) = R(29) + 3480;
    R(5) = R(29) + 3492;
    NV_R(27, gm_u32(R(29) + 3468));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4192;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 3480);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3492);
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
    BL(0x807A7354u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 720, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A73B0u, __register_global_object_8076D820);
    R(3) = R(29) + 3504;
    R(6) = R(29) + 3516;
    R(5) = R(29) + 3528;
    NV_R(27, gm_u32(R(29) + 3504));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 3516);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3528);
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
    BL(0x807A7410u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 784, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A746Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3540;
    R(6) = R(29) + 3552;
    R(5) = R(29) + 3564;
    NV_R(27, gm_u32(R(29) + 3540));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 3552);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3564);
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
    BL(0x807A74CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 848, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A7528u, __register_global_object_8076D820);
    R(3) = R(29) + 3576;
    R(6) = R(29) + 3588;
    R(5) = R(29) + 3600;
    NV_R(27, gm_u32(R(29) + 3576));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 3588);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3600);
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
    BL(0x807A7588u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30400;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 912, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A75E4u, __register_global_object_8076D820);
    R(3) = R(29) + 3612;
    R(6) = R(29) + 3624;
    R(5) = R(29) + 3636;
    NV_R(27, gm_u32(R(29) + 3612));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 3624);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3636);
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
    BL(0x807A7644u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30400;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 960;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 976, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A76A0u, __register_global_object_8076D820);
    R(11) = sp + 608;
}

/* 0x807A77B0: the profile's build (POINT_RESULT_DATE_FILE_FREE): new dPointResultDateFileFree_c */
static void rf_build(GM_CTX) {
    I2_FN(0x807A77B0u);
    R(3) = 836;
    BL(0x807A77C4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807A77D0u, hle_fn_2_3A030);
    }
}

/* 0x807A77E0: dPointResultDateFileFree_c::dPointResultDateFileFree_c (by use: the build's constructor, the vtable 0x8094D5F0) */
static void rf_ctor(GM_CTX) {
    I2_FN(0x807A77E0u);
    NV_R(30, R(3));
    BL(0x807A77FCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + RF_LAYOUT;
    R(4) = RF_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807A7810u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = RF_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = RF_STATE_FCT_VT;
    R(7) = RF_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + RF_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + RF_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = RF_SID_INITIAL;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807A7864u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 828, (uint8_t)R(31));
    R(3) = RF_VTABLE2;
    gm_set_u32(R(30) + RF_STATE, R(3));
    R(3) = R(30);
}

/* 0x807A7890: sFState_c<dPointResultDateFileFree_c>'s destructor (this, flags; vtable 0x8094D6B8) (by use) */
static void rf_state_dtor(GM_CTX) {
    I2_FN(0x807A7890u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A78B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A78D0: sFStateFct_c<dPointResultDateFileFree_c>'s destructor (this, flags; vtable 0x8094D6A0) (by use) */
static void rf_stateFct_dtor(GM_CTX) {
    I2_FN(0x807A78D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A78F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A7910: dStateMgr_c<dPointResultDateFileFree_c>'s destructor (this, flags; vtable 0x8094D670) (by use) */
static void rf_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807A7910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807A7944u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807A7954u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807A7970: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void rf_sw_dtor(GM_CTX) {
    I2_FN(0x807A7970u);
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
            BL(0x807A79A8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A79B8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807A79E0: dPointResultDateFileFree_c::dtor (vtable 0x8094D5F0 + 0x48) */
static void rf_dtor(GM_CTX) {
    I2_FN(0x807A79E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x208u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807A7A20u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + RF_LAYOUT;
    R(4) = -1;
    BL(0x807A7A2Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807A7A38u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A7A48u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807A7A70: dPointResultDateFileFree_c::create (vtable 0x8094D5F0 + 0x8) */
static void rf_create(GM_CTX) {
    I2_FN(0x807A7A70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 828);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807A7A9Cu, hle_fn_2_3A380);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = gm_u32(R(31) + 588);
    R(4) = 1;
    R(0) = 0;
    R(3) = R(31) + RF_LAYOUT;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    R(6) = gm_u32(R(31) + 592);
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    R(6) = gm_u32(R(31) + 596);
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    R(6) = gm_u32(R(31) + 600);
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    R(6) = gm_u32(R(31) + 580);
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 828, (uint8_t)R(4));
    gm_set_u8(R(31) + 829, (uint8_t)R(0));
    gm_set_u8(R(31) + 832, (uint8_t)R(0));
    BL(0x807A7B18u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = 1;
}

/* 0x807A7B30: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void rf_initLayout(GM_CTX) {
    I2_FN(0x807A7B30u);
    NV_R(31, RF_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 828);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 928;
    R(5) = 0;
    R(3) = R(3) + 112;
    BL(0x807A7B74u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + RF_LAYOUT;
    R(4) = R(31) + 980;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A7BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + RF_LAYOUT;
    BL(0x807A7BA8u, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(30) + 580, R(3));
    R(3) = R(30) + RF_LAYOUT;
    R(4) = R(31) + 88;
    R(5) = R(30) + 584;
    R(6) = 5;
    BL(0x807A7BC0u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(30) + RF_LAYOUT;
    R(4) = R(31) + 384;
    R(6) = 101;
    R(5) = RF_RO_5610;
    R(7) = 16;
    BL(0x807A7BDCu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(30) + RF_LAYOUT;
    R(4) = R(31) + 672;
    R(5) = R(30) + 604;
    R(6) = 16;
    BL(0x807A7BF0u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(3) = R(30) + RF_LAYOUT;
    R(4) = R(31) + 880;
    R(5) = R(30) + 668;
    R(6) = 12;
    BL(0x807A7C04u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = 1;
}

/* 0x807A7C20: dPointResultDateFileFree_c::preExecute (vtable 0x8094D5F0 + 0x24) */
static void rf_preExecute(GM_CTX) {
    I2_FN(0x807A7C20u);
    BL(0x807A7C30u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x807A7C48u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x807A7C5Cu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x807A7C80: dPointResultDateFileFree_c::execute (vtable 0x8094D5F0 + 0x20) */
static void rf_execute(GM_CTX) {
    I2_FN(0x807A7C80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 828);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A7CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + RF_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A7CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807A7CE0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x60) */
static void rf_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A7CF0: dPointResultDateFileFree_c::draw (vtable 0x8094D5F0 + 0x2C) */
static void rf_draw(GM_CTX) {
    I2_FN(0x807A7CF0u);
    R(0) = gm_u8(R(3) + 828);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 829);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x807A7D1Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807A7D30: dPointResultDateFileFree_c::doDelete (vtable 0x8094D5F0 + 0x14) */
static void rf_doDelete(GM_CTX) {
    R(3) = R(3) + RF_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807A7D40: the score (+ 736) into its text box (InsertIntIntoTextBox) (by use) */
static void rf_dispScore(GM_CTX) {
    I2_FN(0x807A7D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(30, R(3) + 720);
    NV_R(31, R(24));
    NV_R(29, R(3) + 724);
    NV_R(28, R(3) + 728);
    NV_R(27, R(3) + 732);
    NV_R(25, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 736);
        R(3) = R(30);
        R(5) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(26, R(24) + R(0));
        R(4) = gm_u32(R(26) + 604);
        BL(0x807A7D8Cu, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(26) + 620);
        R(3) = R(29);
        R(5) = 0;
        BL(0x807A7D9Cu, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(26) + 636);
        R(3) = R(28);
        R(5) = 0;
        BL(0x807A7DACu, InsertIntIntoTextBox1_800B3BE0);
        R(4) = gm_u32(R(26) + 652);
        R(3) = R(27);
        R(5) = 1;
        BL(0x807A7DBCu, InsertIntIntoTextBox1_800B3BE0);
        NV_R(25, R(25) + 1);
        NV_R(30, R(30) + 28);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(29, R(29) + 28);
        NV_R(28, R(28) + 28);
        NV_R(27, R(27) + 28);
        NV_R(31, R(31) + 28);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807A7E00: probably (this, i): player i's rank (+ 741 .. 28 bytes a player) moved up past those it now beats (by use) */
static void rf_rankOf(GM_CTX) {
    GM_FRAME(48); GM_NV_KEEP;   /* (the PowerPC code makes its 48-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807A7E00) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(6) = ((int32_t)R(4) * 28);
    { uint32_t a_ = R(4); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    R(5) = 1;
    R(11) = R(3) + R(6);
    ctx->ctr = R(0);
    if (CMPS(R(4), 3) < 0) {
        for (;;) {
            R(0) = gm_u8(R(11) + 741);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_9 = 0;
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(11) + 769);
                if (CMPS(R(0), 0) != 0) {
                    R(10) = gm_u32(R(11) + 716);
                    R(9) = gm_u32(R(11) + 720);
                    R(8) = gm_u32(R(11) + 724);
                    R(7) = gm_u32(R(11) + 728);
                    R(6) = gm_u32(R(11) + 732);
                    R(4) = gm_u32(R(11) + 736);
                    R(3) = gm_u32(R(11) + 740);
                    R(0) = gm_u8(R(11) + 744);
                    gm_set_u8(R(11) + 716, (uint8_t)R(0));
                    R(0) = gm_u32(R(11) + 748);
                    gm_set_u32(R(11) + 720, R(0));
                    R(0) = gm_u32(R(11) + 752);
                    gm_set_u32(R(11) + 724, R(0));
                    R(0) = gm_u32(R(11) + 756);
                    gm_set_u32(R(11) + 728, R(0));
                    R(0) = gm_u32(R(11) + 760);
                    gm_set_u32(R(11) + 732, R(0));
                    R(0) = gm_u32(R(11) + 764);
                    gm_set_u32(R(11) + 736, R(0));
                    R(0) = gm_u8(R(11) + 769);
                    gm_set_u8(R(11) + 741, (uint8_t)R(0));
                    gm_set_u32(sp + 8, R(10));
                    gm_set_u8(R(11) + 740, (uint8_t)R(5));
                    R(0) = gm_u8(sp + 8);
                    gm_set_u8(R(11) + 744, (uint8_t)R(0));
                    gm_set_u32(sp + 32, R(3));
                    gm_set_u32(R(11) + 748, R(9));
                    R(3) = gm_u8(sp + 32);
                    gm_set_u32(R(11) + 752, R(8));
                    R(0) = gm_u8(sp + 33);
                    gm_set_u32(R(11) + 756, R(7));
                    gm_set_u32(R(11) + 760, R(6));
                    gm_set_u32(R(11) + 764, R(4));
                    gm_set_u8(R(11) + 768, (uint8_t)R(3));
                    gm_set_u8(R(11) + 769, (uint8_t)R(0));
                    gm_set_u32(sp + 12, R(9));
                    gm_set_u32(sp + 16, R(8));
                    gm_set_u32(sp + 20, R(7));
                    gm_set_u32(sp + 24, R(6));
                    gm_set_u32(sp + 28, R(4));
                    gm_set_u8(R(11) + 768, (uint8_t)R(5));
                    skip_9 = 1;
                }
            }
            if (!skip_9) {
                R(3) = gm_u32(R(11) + 720);
                R(0) = gm_u32(R(11) + 748);
                if (CMPS(R(3), R(0)) == 0) {
                    gm_set_u8(R(11) + 768, (uint8_t)R(5));
                }
            }
            R(11) = R(11) + 28;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
}

/* 0x807A7F10: rf_rankOf for each player (by use) */
static void rf_sortRanks(GM_CTX) {
    I2_FN(0x807A7F10u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x807A7F40u, hle_fn_2_3A650);
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 3) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A7F80: probably (this, i): player i's card placed for its rank (+ 668 .. panes) (by use) */
static void rf_placeCard(GM_CTX) {
    R(0) = ((int32_t)R(4) * 28);
    R(7) = RF_RO_5600;
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 736);
    R(6) = R(7) + 80;
    R(9) = gm_u8(R(4) + 716);
    R(5) = R(7) + 96;
    R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(7) + 112;
    R(0) = gm_u32(R(6) + R(8));
    R(5) = gm_u32(R(5) + R(8));
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(8));
    R(6) = R(3) + R(6);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(6) + 668);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(4);
    R(5) = gm_u8(R(6) + 187);
    R(3) = R(3) + R(0);
    R(0) = R(5) & 0xFEu;
    R(0) = (rotl32(R(9), 0) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(4) + 668);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = (rotl32(R(9), 31) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 668);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = (rotl32(R(9), 30) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807A8010: dPointResultDateFileFree_c::initializeState_Initial (its StateID's, sinit) */
static void rf_initializeState_Initial(GM_CTX) {
    return;
}

/* 0x807A8020: dPointResultDateFileFree_c::executeState_Initial (its StateID's, sinit) */
static void rf_executeState_Initial(GM_CTX) {
    I2_FN(0x807A8020u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = 0x80430000u;
    NV_R(26, gm_u32(D_80429FB0));
    NV_R(31, R(3));
    NV_R(28, PY_PLAYER_TYPE);
    NV_R(23, 0);
    NV_R(27, R(26));
    NV_R(30, 0);
    NV_R(29, 1);
    for (;;) {
        NV_R(24, gm_u32(R(28) + 0));
        R(3) = R(23);
        R(0) = ((int32_t)R(24) * 28);
        NV_R(25, R(31) + R(0));
        gm_set_u32(R(25) + 736, R(24));
        BL(0x807A8070u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u8(R(25) + 741, (uint8_t)R(29));
            R(3) = R(26) + R(24);
            R(0) = gm_u32(R(27) + 24);
            gm_set_u32(R(25) + 720, R(0));
            R(0) = gm_u8(R(3) + 88);
            gm_set_u8(R(25) + 716, (uint8_t)R(0));
            R(0) = gm_u32(R(27) + 40);
            gm_set_u32(R(25) + 724, R(0));
            R(0) = gm_u32(R(27) + 56);
            gm_set_u32(R(25) + 728, R(0));
            R(0) = gm_u32(R(27) + 8);
            gm_set_u32(R(25) + 732, R(0));
        } else {
            gm_set_u8(R(25) + 716, (uint8_t)R(30));
            gm_set_u32(R(25) + 720, R(30));
            gm_set_u8(R(25) + 741, (uint8_t)R(30));
            gm_set_u32(R(25) + 724, R(30));
            gm_set_u32(R(25) + 728, R(30));
            gm_set_u32(R(25) + 732, R(30));
        }
        gm_set_u8(R(25) + 740, (uint8_t)R(30));
        R(3) = R(31);
        R(4) = R(24);
        BL(0x807A80D4u, hle_fn_2_3A7D0);
        NV_R(23, R(23) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(5) = sp + 8;
    R(4) = RF_RO_5600;
    R(7) = 0;
    R(0) = 4;
    for (;;) {
        R(6) = R(31);
        R(8) = gm_u32(R(4) + 0);
        R(9) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(3) = gm_u32(R(6) + 736);
            if (CMPS(R(8), R(3)) == 0) {
                R(3) = ((int32_t)R(9) * 28);
                R(6) = R(31) + R(3);
                R(3) = gm_u8(R(6) + 716);
                gm_set_u8(R(5) + 0, (uint8_t)R(3));
                R(3) = gm_u32(R(6) + 720);
                gm_set_u32(R(5) + 4, R(3));
                R(3) = gm_u32(R(6) + 724);
                gm_set_u32(R(5) + 8, R(3));
                R(3) = gm_u32(R(6) + 728);
                gm_set_u32(R(5) + 12, R(3));
                R(3) = gm_u32(R(6) + 732);
                gm_set_u32(R(5) + 16, R(3));
                R(3) = gm_u32(R(6) + 736);
                gm_set_u32(R(5) + 20, R(3));
                R(3) = gm_u8(R(6) + 740);
                gm_set_u8(R(5) + 24, (uint8_t)R(3));
                R(3) = gm_u8(R(6) + 741);
                gm_set_u8(R(5) + 25, (uint8_t)R(3));
            } else {
                R(6) = R(6) + 28;
                R(9) = R(9) + 1;
                ctx->ctr--;
                if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
            }
            break;
        }
        R(7) = R(7) + 1;
        R(5) = R(5) + 28;
        cr_cmp_s(ctx, 0, (int32_t)R(7), 4);
        R(4) = R(4) + 4;
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 2;
    R(4) = R(31);
    R(3) = sp + 8;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(4) + 716, (uint8_t)R(0));
        R(0) = gm_u32(R(3) + 4);
        gm_set_u32(R(4) + 720, R(0));
        R(0) = gm_u32(R(3) + 8);
        gm_set_u32(R(4) + 724, R(0));
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(4) + 728, R(0));
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(4) + 732, R(0));
        R(0) = gm_u32(R(3) + 20);
        gm_set_u32(R(4) + 736, R(0));
        R(0) = gm_u8(R(3) + 24);
        gm_set_u8(R(4) + 740, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + 25);
        gm_set_u8(R(4) + 741, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + 28);
        gm_set_u8(R(4) + 744, (uint8_t)R(0));
        R(0) = gm_u32(R(3) + 32);
        gm_set_u32(R(4) + 748, R(0));
        R(0) = gm_u32(R(3) + 36);
        gm_set_u32(R(4) + 752, R(0));
        R(0) = gm_u32(R(3) + 40);
        gm_set_u32(R(4) + 756, R(0));
        R(0) = gm_u32(R(3) + 44);
        gm_set_u32(R(4) + 760, R(0));
        R(0) = gm_u32(R(3) + 48);
        gm_set_u32(R(4) + 764, R(0));
        R(0) = gm_u8(R(3) + 52);
        gm_set_u8(R(4) + 768, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + 53);
        R(3) = R(3) + 56;
        gm_set_u8(R(4) + 769, (uint8_t)R(0));
        R(4) = R(4) + 56;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x807A822Cu, hle_fn_2_3A590);
    R(3) = R(31);
    BL(0x807A8234u, hle_fn_2_3A760);
    R(5) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 830, (uint8_t)R(5));
    R(3) = R(31) + RF_STATE;
    gm_set_u8(R(31) + 829, (uint8_t)R(0));
    R(4) = RF_SID_ONSATGEWAIT;
    gm_set_u8(R(31) + 832, (uint8_t)R(5));
    R(12) = gm_u32(R(31) + RF_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A8264u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 160;
}

/* 0x807A8280: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x68) */
static void rf_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8290: dPointResultDateFileFree_c::finalizeState_Initial (its StateID's, sinit) */
static void rf_finalizeState_Initial(GM_CTX) {
    return;
}

/* 0x807A82A0: dPointResultDateFileFree_c::initializeState_OnSatgeWait (its StateID's, sinit) */
static void rf_initializeState_OnSatgeWait(GM_CTX) {
    I2_FN(0x807A82A0u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 584);
    R(4) = gm_u32(R(29) + 588);
    BL(0x807A82DCu, hle_fn_802AB810);
    R(3) = gm_u32(R(29) + 584);
    R(4) = gm_u32(R(29) + 592);
    BL(0x807A82E8u, hle_fn_802AB810);
    R(3) = gm_u32(R(29) + 584);
    R(4) = gm_u32(R(29) + 596);
    BL(0x807A82F4u, hle_fn_802AB810);
    R(3) = gm_u32(R(29) + 584);
    R(4) = gm_u32(R(29) + 600);
    BL(0x807A8300u, hle_fn_802AB810);
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 736);
        R(3) = gm_u32(R(29) + 584);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(29) + R(0);
        R(4) = gm_u32(R(4) + 588);
        BL(0x807A8320u, hle_fn_802AB7C0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 28);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A8350: dPointResultDateFileFree_c::executeState_OnSatgeWait (its StateID's, sinit) */
static void rf_executeState_OnSatgeWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 832);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 1;
    gm_set_u8(R(3) + 829, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + RF_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 20040;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A837C: (empty; no StateID or vtable here refers to it) (by use) */
static void rf_noop_a837c(GM_CTX) {
    return;
}

/* 0x807A8380: dPointResultDateFileFree_c::finalizeState_OnSatgeWait (its StateID's, sinit) */
static void rf_finalizeState_OnSatgeWait(GM_CTX) {
    return;
}

/* 0x807A8390: dPointResultDateFileFree_c::initializeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rf_initializeState_OnSatgeAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807A83A0: dPointResultDateFileFree_c::executeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rf_executeState_OnSatgeAnimeEndCheck(GM_CTX) {
    { uint32_t ea_ = R(3) + RF_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RF_SID_GOALDEMOENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A83C0: dPointResultDateFileFree_c::finalizeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rf_finalizeState_OnSatgeAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807A83D0: dPointResultDateFileFree_c::initializeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rf_initializeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A83E0: dPointResultDateFileFree_c::executeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rf_executeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A83F0: dPointResultDateFileFree_c::finalizeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rf_finalizeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807A8400: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void rf_stateFct_build(GM_CTX) {
    I2_FN(0x807A8400u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A8430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807A8460: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void rf_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807A8470: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void rf_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8490: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void rf_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A84B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void rf_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A84D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x5C) */
static void rf_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A84E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x64) */
static void rf_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A84F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x6C) */
static void rf_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8500: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x70) */
static void rf_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8510: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x74) */
static void rf_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8520: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x78) */
static void rf_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8530: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094D5F0 + 0x7C) */
static void rf_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A85D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rf_sinit(GM_CTX) {
    I2_FN(0x807A85D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, RF_PROFILE);
    R(3) = R(29) + 1368;
    NV_R(27, gm_u32(R(29) + 1368));
    R(6) = R(29) + 1380;
    R(5) = R(29) + 1392;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RF_BSS_4DB8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1512;
    R(10) = gm_u32(R(29) + 1380);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1392);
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
    BL(0x807A8654u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, RF_DATA_D8B0);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 30448;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807A86BCu, __register_global_object_8076D820);
    R(3) = R(29) + 1404;
    R(6) = R(29) + 1416;
    R(5) = R(29) + 1428;
    NV_R(27, gm_u32(R(29) + 1404));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1416);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1428);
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
    BL(0x807A871Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 30448;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807A8778u, __register_global_object_8076D820);
    R(3) = R(29) + 1440;
    R(6) = R(29) + 1452;
    R(5) = R(29) + 1464;
    NV_R(27, gm_u32(R(29) + 1440));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1608;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1452);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1464);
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
    BL(0x807A87D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 30448;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807A8834u, __register_global_object_8076D820);
    R(3) = R(29) + 1476;
    R(6) = R(29) + 1488;
    R(5) = R(29) + 1500;
    NV_R(27, gm_u32(R(29) + 1476));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1668;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1488);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1500);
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
    BL(0x807A8894u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 30448;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A88F0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x807A8A00: the profile's build (POINT_RESULT_MULTI): new dPointResultMulti_c */
static void rm_build(GM_CTX) {
    I2_FN(0x807A8A00u);
    R(3) = 2392;
    BL(0x807A8A14u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807A8A20u, hle_fn_2_3B280);
    }
}

/* 0x807A8A30: dPointResultMulti_c::dPointResultMulti_c (by use: the build's constructor, the vtable 0x8094DC10) */
static void rm_ctor(GM_CTX) {
    I2_FN(0x807A8A30u);
    NV_R(30, R(3));
    BL(0x807A8A4Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = RM_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807A8A60u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = RM_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = RM_STATE_FCT_VT;
    R(7) = RM_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + RM_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + RM_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = RM_SID_ONSATGESETUP;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807A8AB4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 2332, (uint8_t)R(31));
    R(3) = RM_VTABLE2;
    gm_set_u32(R(30) + RM_STATE, R(3));
    R(3) = R(30);
}

/* 0x807A8AE0: sFState_c<dPointResultMulti_c>'s destructor (this, flags; vtable 0x8094DCD8) (by use) */
static void rm_state_dtor(GM_CTX) {
    I2_FN(0x807A8AE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A8B08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A8B20: sFStateFct_c<dPointResultMulti_c>'s destructor (this, flags; vtable 0x8094DCC0) (by use) */
static void rm_stateFct_dtor(GM_CTX) {
    I2_FN(0x807A8B20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A8B48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807A8B60: dStateMgr_c<dPointResultMulti_c>'s destructor (this, flags; vtable 0x8094DC90) (by use) */
static void rm_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807A8B60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807A8B94u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807A8BA4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807A8BC0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void rm_sw_dtor(GM_CTX) {
    I2_FN(0x807A8BC0u);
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
            BL(0x807A8BF8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A8C08u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807A8C30: dPointResultMulti_c::dtor (vtable 0x8094DC10 + 0x48) */
static void rm_dtor(GM_CTX) {
    I2_FN(0x807A8C30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x208u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807A8C70u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + RM_LAYOUT;
    R(4) = -1;
    BL(0x807A8C7Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807A8C88u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A8C98u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807A8CC0: dPointResultMulti_c::create (vtable 0x8094DC10 + 0x8) */
static void rm_create(GM_CTX) {
    I2_FN(0x807A8CC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2332);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807A8CECu, hle_fn_2_3B590);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = gm_u32(R(31) + 588);
    R(4) = 1;
    R(0) = 0;
    R(3) = R(31) + RM_LAYOUT;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 2332, (uint8_t)R(4));
    gm_set_u8(R(31) + 2333, (uint8_t)R(0));
    gm_set_u8(R(31) + 2334, (uint8_t)R(0));
    BL(0x807A8D28u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = 1;
}

/* 0x807A8D40: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void rm_initLayout(GM_CTX) {
    I2_FN(0x807A8D40u);
    NV_R(31, RM_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2332);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 736;
    R(5) = 0;
    R(3) = R(3) + 112;
    BL(0x807A8D84u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 776;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A8DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 304;
    R(5) = 8;
    BL(0x807A8DC0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 392;
    R(6) = 8;
    R(5) = RM_RO_5680;
    BL(0x807A8DD8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + RM_LAYOUT;
    BL(0x807A8DE0u, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(30) + 588, R(3));
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 608;
    R(5) = R(30) + 592;
    R(6) = 12;
    BL(0x807A8DF8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 668;
    R(6) = 101;
    R(5) = RM_RO_56A0;
    R(7) = 1;
    BL(0x807A8E14u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 704;
    R(5) = R(30) + 640;
    R(6) = 2;
    BL(0x807A8E28u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(3) = R(30) + RM_LAYOUT;
    R(4) = R(31) + 732;
    R(5) = R(30) + 648;
    R(6) = 1;
    BL(0x807A8E3Cu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = 1;
}

/* 0x807A8E60: dPointResultMulti_c::preExecute (vtable 0x8094DC10 + 0x24) */
static void rm_preExecute(GM_CTX) {
    I2_FN(0x807A8E60u);
    BL(0x807A8E70u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x807A8E88u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x807A8E9Cu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x807A8EC0: dPointResultMulti_c::execute (vtable 0x8094DC10 + 0x20) */
static void rm_execute(GM_CTX) {
    I2_FN(0x807A8EC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2332);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2333);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A8EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31) + RM_LAYOUT;
        BL(0x807A8F04u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + RM_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A8F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807A8F30: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x60) */
static void rm_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A8F40: dPointResultMulti_c::draw (vtable 0x8094DC10 + 0x2C) */
static void rm_draw(GM_CTX) {
    I2_FN(0x807A8F40u);
    R(0) = gm_u8(R(3) + 2332);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x807A8F60u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x807A8F80: dPointResultMulti_c::doDelete (vtable 0x8094DC10 + 0x14) */
static void rm_doDelete(GM_CTX) {
    R(3) = R(3) + RM_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807A8F90: (this, i): word i of the round's row (+ 2344; 16 bytes a row) of the rodata table 0x809356A8 (by use) */
static void rm_tableAt(GM_CTX) {
    R(6) = gm_u32(R(3) + 2344);
    R(5) = RM_RO_56A8;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(6) - 1;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(5) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x807A8FC0: probably the title's panes for the round (rm_tableAt; + 1768 / + 1772, + 2016) (by use) */
static void rm_dispTitle(GM_CTX) {
    I2_FN(0x807A8FC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80930000u;
    NV_R(27, R(3));
    LFS(31, F_0_56E8);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(31, 0);
    for (;;) {
        R(4) = gm_u32(R(27) + 580);
        R(3) = R(4) + R(31);
        R(0) = gm_u32(R(3) + 2016);
        NV_R(26, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(3) = R(4) + R(26);
        NV_R(30, gm_u32(R(3) + 1772));
        R(0) = gm_u8(R(30) + 187);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            R(4) = R(29);
            BL(0x807A9024u, hle_fn_2_3B7E0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = R(27) + R(26);
            R(4) = R(27) + R(0);
            LFS(0, R(3) + 2368);
            NV_R(26, gm_u32(R(4) + 592));
            NV_R(29, R(29) + 1);
            STFS(sp + 16, 31);
            R(0) = gm_u32(R(26) + 144);
            gm_set_u32(sp + 36, R(0));
            R(12) = gm_u32(R(26) + 132);
            LFS(1, sp + 36);
            R(11) = gm_u32(R(26) + 136);
            FS(1, F(1) + F(0));
            R(10) = gm_u32(R(26) + 140);
            R(9) = gm_u32(R(26) + 148);
            R(8) = gm_u32(R(26) + 152);
            R(7) = gm_u32(R(26) + 156);
            R(6) = gm_u32(R(26) + 160);
            R(5) = gm_u32(R(26) + 164);
            R(4) = gm_u32(R(26) + 168);
            R(3) = gm_u32(R(26) + 172);
            R(0) = gm_u32(R(26) + 176);
            gm_set_u32(sp + 52, R(6));
            LFS(0, sp + 52);
            STFS(R(30) + 44, 1);
            STFS(R(30) + 48, 0);
            gm_set_u32(sp + 24, R(12));
            gm_set_u32(sp + 28, R(11));
            gm_set_u32(sp + 32, R(10));
            gm_set_u32(sp + 40, R(9));
            gm_set_u32(sp + 44, R(8));
            gm_set_u32(sp + 48, R(7));
            gm_set_u32(sp + 56, R(5));
            gm_set_u32(sp + 60, R(4));
            gm_set_u32(sp + 64, R(3));
            gm_set_u32(sp + 68, R(0));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(R(30) + 52, 31);
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 60);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(27) + 580);
    R(4) = gm_u32(R(27) + 628);
    R(3) = gm_u32(R(3) + 1768);
    R(0) = gm_u8(R(4) + 185);
    gm_set_u8(R(3) + 184, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x807A9110: probably the subtitle's panes for the round (rm_tableAt; + 584 / + 588, + 736) (by use) */
static void rm_dispSubTitle(GM_CTX) {
    I2_FN(0x807A9110u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80930000u;
    NV_R(27, R(3));
    LFS(31, F_0_56E8);
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(31, 0);
    for (;;) {
        R(4) = gm_u32(R(27) + 584);
        R(3) = R(4) + R(31);
        R(0) = gm_u32(R(3) + 736);
        NV_R(26, rotl32(R(0), 2) & 0xFFFFFFFCu);
        R(3) = R(4) + R(26);
        NV_R(30, gm_u32(R(3) + 588));
        R(0) = gm_u8(R(30) + 187);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            R(4) = R(29);
            BL(0x807A9174u, hle_fn_2_3B7E0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = R(27) + R(26);
            R(4) = R(27) + R(0);
            LFS(0, R(3) + 2368);
            NV_R(26, gm_u32(R(4) + 592));
            NV_R(29, R(29) + 1);
            STFS(sp + 16, 31);
            R(0) = gm_u32(R(26) + 144);
            gm_set_u32(sp + 36, R(0));
            R(12) = gm_u32(R(26) + 132);
            LFS(1, sp + 36);
            R(11) = gm_u32(R(26) + 136);
            FS(1, F(1) + F(0));
            R(10) = gm_u32(R(26) + 140);
            R(9) = gm_u32(R(26) + 148);
            R(8) = gm_u32(R(26) + 152);
            R(7) = gm_u32(R(26) + 156);
            R(6) = gm_u32(R(26) + 160);
            R(5) = gm_u32(R(26) + 164);
            R(4) = gm_u32(R(26) + 168);
            R(3) = gm_u32(R(26) + 172);
            R(0) = gm_u32(R(26) + 176);
            gm_set_u32(sp + 52, R(6));
            LFS(0, sp + 52);
            STFS(R(30) + 44, 1);
            STFS(R(30) + 48, 0);
            gm_set_u32(sp + 24, R(12));
            gm_set_u32(sp + 28, R(11));
            gm_set_u32(sp + 32, R(10));
            gm_set_u32(sp + 40, R(9));
            gm_set_u32(sp + 44, R(8));
            gm_set_u32(sp + 48, R(7));
            gm_set_u32(sp + 56, R(5));
            gm_set_u32(sp + 60, R(4));
            gm_set_u32(sp + 64, R(3));
            gm_set_u32(sp + 68, R(0));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(R(30) + 52, 31);
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 28);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(27) + 584);
    R(4) = gm_u32(R(27) + 628);
    R(3) = gm_u32(R(3) + 584);
    R(0) = gm_u8(R(4) + 185);
    gm_set_u8(R(3) + 184, (uint8_t)R(0));
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x807A9260: + 2336 counted up to + 2340: 1 (and back to 0) when it gets there (by use) */
static void rm_tick(GM_CTX) {
    R(4) = gm_u32(R(3) + 2336);
    R(0) = gm_u32(R(3) + 2340);
    R(4) = R(4) + 1;
    gm_set_u32(R(3) + 2336, R(4));
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(3) + 2336, R(0));
    R(3) = 1;
}

/* 0x807A9290: the message + 2364 into the text boxes + 640 / + 644 (dMessage_c, WriteBMGToTextBox) (by use) */
static void rm_writeMessage(GM_CTX) {
    I2_FN(0x807A9290u);
    NV_R(29, R(3));
    BL(0x807A92B0u, hle_getMesRes__10dMessage_cFv);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 2364);
        R(3) = RM_RO_56F0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(30, gm_u32(R(3) + R(0)));
    } else {
        R(0) = gm_u32(R(29) + 2364);
        R(3) = RM_RO_56F8;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(30, gm_u32(R(3) + R(0)));
    }
    R(3) = gm_u32(R(29) + 640);
    R(4) = R(31);
    R(6) = R(30);
    R(5) = 101;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x807A930Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(29) + 644);
    R(4) = R(31);
    R(6) = R(30);
    R(5) = 101;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x807A9328u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x807A9350: (this, w, c): the course's best (10000 for the course being played - 0x80315B9C / 0x80315B9D -, else from the save's table) (by use) */
static void rm_courseScore(GM_CTX) {
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(3) + 12);
    if (CMPU(R(4), R(0)) == 0) {
        R(0) = gm_u8(R(3) + 13);
        if (CMPU(R(5), R(0)) == 0) {
            R(3) = 10000;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24704);
    R(0) = 5;
    R(7) = gm_u32(INFO_P);
    R(8) = 0;
    R(3) = R(3) & 0x20u;
    ctx->ctr = R(0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(8) + 100;
        int skip_10 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(6) = R(7) + R(0);
            R(0) = gm_u8(R(6) + 1904);
            if (CMPU(R(4), R(0)) != 0) {
                skip_10 = 1;
            }
            if (!skip_10) {
                R(0) = gm_u8(R(6) + 1905);
                if (CMPU(R(5), R(0)) == 0) break;
                skip_10 = 1;
            }
        }
        if (!skip_10) {
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(6) = R(7) + R(0);
            R(0) = gm_u8(R(6) + 1024);
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1025);
                if (CMPU(R(5), R(0)) == 0) break;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(8) + 101;
        R(8) = R(8) + 1;
        int skip_11 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(6) = R(7) + R(0);
            R(0) = gm_u8(R(6) + 1904);
            if (CMPU(R(4), R(0)) != 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                R(0) = gm_u8(R(6) + 1905);
                if (CMPU(R(5), R(0)) == 0) break;
                skip_11 = 1;
            }
        }
        if (!skip_11) {
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(6) = R(7) + R(0);
            R(0) = gm_u8(R(6) + 1024);
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1025);
                if (CMPU(R(5), R(0)) == 0) break;
            }
        }
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    { uint32_t a_ = R(8); R(3) = 0xAu - a_; ctx->xer_ca = 0xAu >= a_; }
}

/* 0x807A9450: probably the courses' scores (+ 652 .., 10 x 42) ordered into the top fourteen (by use) */
static void rm_rankCourses(GM_CTX) {
    GM_FN(0x807A9450u); GM_NV_KEEP;
    R(7) = 0x51EC0000u;
    R(8) = R(7) - 31457;
    R(12) = 0;
    NV_R(31, 0);
    R(0) = gm_u32(R(4) + 0);
    R(7) = (((uint64_t)R(8) * R(0)) >> 32);
    R(0) = 14;
    R(11) = rotl32(R(7), 27) & 0x7FFFFFFu;
    for (;;) {
        R(9) = R(3);
        NV_R(30, 0);
        ctx->ctr = R(0);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(5));
            int skip_12 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPS(R(30), R(6)) == 0) skip_12 = 1;
            }
            if (!skip_12) {
                R(10) = gm_u32(R(9) + 652);
                R(7) = (((uint64_t)R(8) * R(10)) >> 32);
                R(7) = rotl32(R(7), 27) & 0x7FFFFFFu;
                if (CMPU(R(11), R(7)) == 0) {
                    R(7) = gm_u32(R(4) + 0);
                    if (CMPU(R(7), R(10)) <= 0) {
                        gm_set_u32(R(4) + 0, R(10));
                        R(12) = 1;
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(5));
            NV_R(30, R(30) + 1);
            int skip_13 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPS(R(30), R(6)) == 0) skip_13 = 1;
            }
            if (!skip_13) {
                R(10) = gm_u32(R(9) + 656);
                R(7) = (((uint64_t)R(8) * R(10)) >> 32);
                R(7) = rotl32(R(7), 27) & 0x7FFFFFFu;
                if (CMPU(R(11), R(7)) == 0) {
                    R(7) = gm_u32(R(4) + 0);
                    if (CMPU(R(7), R(10)) <= 0) {
                        gm_set_u32(R(4) + 0, R(10));
                        R(12) = 1;
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(5));
            NV_R(30, R(30) + 1);
            int skip_14 = 0;
            if (CR_BIT(ctx, 2)) {
                if (CMPS(R(30), R(6)) == 0) skip_14 = 1;
            }
            if (!skip_14) {
                R(10) = gm_u32(R(9) + 660);
                R(7) = (((uint64_t)R(8) * R(10)) >> 32);
                R(7) = rotl32(R(7), 27) & 0x7FFFFFFu;
                if (CMPU(R(11), R(7)) == 0) {
                    R(7) = gm_u32(R(4) + 0);
                    if (CMPU(R(7), R(10)) <= 0) {
                        gm_set_u32(R(4) + 0, R(10));
                        R(12) = 1;
                    }
                }
            }
            R(9) = R(9) + 12;
            NV_R(30, R(30) + 1);
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 1);
        R(3) = R(3) + 168;
        if (CMPS(R(31), 10) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(12), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
}

/* 0x807A9580: (this, key, &w, &c): from (w, c) on, the next course (10 x 42, + 652 ..) whose score is at least key (by use) */
static void rm_findScore(GM_CTX) {
    R(8) = 0;
    for (;;) {
        R(0) = gm_u32(R(5) + 0);
        if (CMPS(R(0), 10) >= 0) break;
        GM_LOOP();
        gm_set_u32(R(6) + 0, R(8));
        for (;;) {
            R(7) = gm_u32(R(6) + 0);
            if (CMPS(R(7), 42) >= 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(5) + 0);
            R(7) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(0) = ((int32_t)R(0) * 168);
            R(0) = R(3) + R(0);
            R(7) = R(7) + R(0);
            R(0) = gm_u32(R(7) + 652);
            if (CMPU(R(4), R(0)) >= 0) return;
            R(7) = gm_u32(R(6) + 0);
            R(0) = R(7) + 1;
            gm_set_u32(R(6) + 0, R(0));
        }
        R(7) = gm_u32(R(5) + 0);
        R(0) = R(7) + 1;
        gm_set_u32(R(5) + 0, R(0));
    }
}

/* 0x807A95F0: probably the ranking's entries filled from the courses' scores (rm_findScore) (by use) */
static void rm_fillRanking(GM_CTX) {
    I2_FN(0x807A95F0u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(5) = sp + 12;
    R(6) = sp + 8;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(sp + 12, R(0));
    gm_set_u32(sp + 8, R(0));
    BL(0x807A9624u, hle_fn_2_3BDD0);
    R(3) = 0x51EC0000u;
    R(6) = 0;
    R(4) = R(3) - 31457;
    R(0) = 14;
    for (;;) {
        R(5) = R(30);
        R(7) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(3) = gm_u32(R(5) + 652);
            cr_cmp_u(ctx, 0, R(31), R(3));
            int skip_15 = 0;
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(sp + 12);
                    if (CMPS(R(3), R(6)) == 0) {
                        R(3) = gm_u32(sp + 8);
                        if (CMPS(R(3), R(7)) == 0) {
                            skip_15 = 1;
                        }
                    }
                    if (!skip_15) {
                        R(3) = gm_u32(R(5) + 652);
                        R(3) = ((int32_t)R(3) * 95);
                        R(3) = (((uint64_t)R(4) * R(3)) >> 32);
                        R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
                        gm_set_u32(R(5) + 652, R(3));
                    }
                }
            }
            R(3) = gm_u32(R(5) + 656);
            R(7) = R(7) + 1;
            cr_cmp_u(ctx, 0, R(31), R(3));
            int skip_16 = 0;
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(sp + 12);
                    if (CMPS(R(3), R(6)) == 0) {
                        R(3) = gm_u32(sp + 8);
                        if (CMPS(R(3), R(7)) == 0) {
                            skip_16 = 1;
                        }
                    }
                    if (!skip_16) {
                        R(3) = gm_u32(R(5) + 656);
                        R(3) = ((int32_t)R(3) * 95);
                        R(3) = (((uint64_t)R(4) * R(3)) >> 32);
                        R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
                        gm_set_u32(R(5) + 656, R(3));
                    }
                }
            }
            R(3) = gm_u32(R(5) + 660);
            R(7) = R(7) + 1;
            cr_cmp_u(ctx, 0, R(31), R(3));
            int skip_17 = 0;
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(sp + 12);
                    if (CMPS(R(3), R(6)) == 0) {
                        R(3) = gm_u32(sp + 8);
                        if (CMPS(R(3), R(7)) == 0) {
                            skip_17 = 1;
                        }
                    }
                    if (!skip_17) {
                        R(3) = gm_u32(R(5) + 660);
                        R(3) = ((int32_t)R(3) * 95);
                        R(3) = (((uint64_t)R(4) * R(3)) >> 32);
                        R(3) = rotl32(R(3), 27) & 0x7FFFFFFu;
                        gm_set_u32(R(5) + 660, R(3));
                    }
                }
            }
            R(5) = R(5) + 12;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(6) = R(6) + 1;
        NV_R(30, R(30) + 168);
        if (CMPS(R(6), 10) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807A9750: probably the play points: each course's score (+ 652 ..) from rm_rankCourses / rm_fillRanking (by use) */
static void rm_calcPoints(GM_CTX) {
    I2_FN(0x807A9750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    NV_R(30, 10000);
    NV_R(31, 0x51EC0000u);
    for (;;) {
        NV_R(29, 0);
        for (;;) {
            if (CMPS(R(29), 10) >= 0) break;
            GM_LOOP();
            NV_R(28, 0);
            for (;;) {
                if (CMPS(R(28), 42) >= 0) break;
                GM_LOOP();
                R(0) = ((int32_t)R(29) * 168);
                R(3) = rotl32(R(28), 2) & 0xFFFFFFFCu;
                R(0) = R(27) + R(0);
                R(3) = R(3) + R(0);
                R(3) = gm_u32(R(3) + 652);
                gm_set_u32(sp + 8, R(3));
                if (CMPS(R(3), 0) != 0) {
                    R(0) = R(31) - 31457;
                    R(0) = (((uint64_t)R(0) * R(3)) >> 32);
                    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                    if (CMPU(R(30), R(0)) == 0) {
                        R(3) = R(27);
                        R(5) = R(29);
                        R(6) = R(28);
                        R(4) = sp + 8;
                        BL(0x807A97C8u, hle_fn_2_3BCA0);
                        R(4) = gm_u32(sp + 8);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = R(27);
                            BL(0x807A97DCu, hle_fn_2_3BE40);
                            NV_R(29, 10);
                            NV_R(28, 42);
                        }
                    }
                }
                NV_R(28, R(28) + 1);
            }
            NV_R(29, R(29) + 1);
        }
        NV_R(30, R(30) - 1);
        if (CMPS(R(30), 1) < 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807A9820: probably the coin battle's counts into the save for the course (fn_800CE600 / fn_800CE620; rm_courseScore) (by use) */
static void rm_saveCoinBattle(GM_CTX) {
    I2_FN(0x807A9820u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(5) = gm_u32(R(5) - 24512);
    NV_R(30, gm_u8(R(4) + 12));
    NV_R(26, R(3));
    NV_R(31, gm_u8(R(4) + 13));
    NV_R(29, R(5) + 32);
    R(4) = R(30);
    R(3) = R(29);
    R(5) = R(31);
    BL(0x807A9864u, hle_fn_800CE600);
    R(6) = R(3) + 100;
    R(0) = R(6) & 0xFFFFu;
    if (CMPU(R(0), 0x2710u) >= 0) {
        R(6) = 10000;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    R(6) = R(6) & 0xFFFFu;
    BL(0x807A988Cu, hle_fn_800CE620);
    NV_R(31, R(26));
    NV_R(28, 0);
    for (;;) {
        NV_R(30, R(31));
        NV_R(27, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(28);
            R(5) = R(27);
            BL(0x807A98ACu, hle_fn_800CE600);
            R(0) = R(3) & 0xFFFFu;
            gm_set_u32(R(30) + 652, R(0));
            R(3) = R(26);
            R(4) = R(28) & 0xFFu;
            R(5) = R(27) & 0xFFu;
            BL(0x807A98C4u, hle_fn_2_3BBA0);
            R(0) = gm_u32(R(30) + 652);
            if (CMPU(R(0), R(3)) > 0) {
                R(0) = ((int32_t)R(0) * 95);
                gm_set_u32(R(30) + 652, R(0));
            } else {
                R(0) = ((int32_t)R(0) * 100);
                gm_set_u32(R(30) + 652, R(0));
            }
            NV_R(27, R(27) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(27), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 168);
        if (CMPS(R(28), 10) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x807A9920: probably the free mode's counts into the save for the course (fn_800CE640 / fn_800CE660; rm_courseScore) (by use) */
static void rm_saveFreeMode(GM_CTX) {
    I2_FN(0x807A9920u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(5) = gm_u32(R(5) - 24512);
    NV_R(30, gm_u8(R(4) + 12));
    NV_R(26, R(3));
    NV_R(31, gm_u8(R(4) + 13));
    NV_R(29, R(5) + 32);
    R(4) = R(30);
    R(3) = R(29);
    R(5) = R(31);
    BL(0x807A9964u, hle_fn_800CE640);
    R(6) = R(3) + 100;
    R(0) = R(6) & 0xFFFFu;
    if (CMPU(R(0), 0x2710u) >= 0) {
        R(6) = 10000;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    R(6) = R(6) & 0xFFFFu;
    BL(0x807A998Cu, hle_fn_800CE660);
    NV_R(31, R(26));
    NV_R(28, 0);
    for (;;) {
        NV_R(30, R(31));
        NV_R(27, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(28);
            R(5) = R(27);
            BL(0x807A99ACu, hle_fn_800CE640);
            R(0) = R(3) & 0xFFFFu;
            gm_set_u32(R(30) + 652, R(0));
            R(3) = R(26);
            R(4) = R(28) & 0xFFu;
            R(5) = R(27) & 0xFFu;
            BL(0x807A99C4u, hle_fn_2_3BBA0);
            R(0) = gm_u32(R(30) + 652);
            if (CMPU(R(0), R(3)) > 0) {
                R(0) = ((int32_t)R(0) * 95);
                gm_set_u32(R(30) + 652, R(0));
            } else {
                R(0) = ((int32_t)R(0) * 100);
                gm_set_u32(R(30) + 652, R(0));
            }
            NV_R(27, R(27) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(27), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 168);
        if (CMPS(R(28), 10) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x807A9A20: probably the players taking part (0x8042A07C's + 1904 .. for the course 0x80315B9C / 0x80315B9D; 0x8042A080 & 0x20) (by use) */
static void rm_countEntrants(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24704);
    R(4) = 0x80430000u;
    R(5) = DINFO_C_M_STARTGAMEINFO;
    R(0) = 5;
    R(6) = R(3) & 0x20u;
    R(3) = gm_u8(R(5) + 12);
    R(5) = gm_u8(R(5) + 13);
    R(7) = 0;
    R(4) = gm_u32(R(4) - 24708);
    ctx->ctr = R(0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        int skip_18 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(4) + 1904);
            if (CMPU(R(3), R(0)) != 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                R(0) = gm_u8(R(4) + 1905);
                if (CMPU(R(5), R(0)) != 0) {
                    skip_18 = 1;
                }
                if (!skip_18) {
                    R(3) = 1;
                    return;
                }
            }
        }
        if (!skip_18) {
            R(0) = gm_u8(R(4) + 1024);
            if (CMPU(R(3), R(0)) == 0) {
                R(0) = gm_u8(R(4) + 1025);
                if (CMPU(R(5), R(0)) == 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        int skip_19 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(4) + 1912);
            if (CMPU(R(3), R(0)) != 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                R(0) = gm_u8(R(4) + 1913);
                if (CMPU(R(5), R(0)) != 0) {
                    skip_19 = 1;
                }
                if (!skip_19) {
                    R(3) = 1;
                    return;
                }
            }
        }
        if (!skip_19) {
            R(0) = gm_u8(R(4) + 1032);
            if (CMPU(R(3), R(0)) == 0) {
                R(0) = gm_u8(R(4) + 1033);
                if (CMPU(R(5), R(0)) == 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(4) = R(4) + 16;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x807A9B00: dPointResultMulti_c::initializeState_OnSatgeSetup (its StateID's, sinit) */
static void rm_initializeState_OnSatgeSetup(GM_CTX) {
    I2_FN(0x807A9B00u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 588);
    R(3) = R(3) + RM_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    BL(0x807A9B38u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + RM_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x807A9B48u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + RM_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x807A9B58u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + RM_LAYOUT;
    R(4) = 7;
    BL(0x807A9B64u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 632);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(31) + 632);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
}

/* 0x807A9BE0: dPointResultMulti_c::executeState_OnSatgeSetup (its StateID's, sinit) */
static void rm_executeState_OnSatgeSetup(GM_CTX) {
    I2_FN(0x807A9BE0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x9u) == 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = RM_SID_BACKGROUNDDISP;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A9C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23488);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A9C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 2336, R(0));
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(31) + RM_STATE);
        R(4) = RM_SID_ONSATGEANIMEENDCHECK;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A9C7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A9C90: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x68) */
static void rm_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A9CA0: dPointResultMulti_c::finalizeState_OnSatgeSetup (its StateID's, sinit) */
static void rm_finalizeState_OnSatgeSetup(GM_CTX) {
    return;
}

/* 0x807A9CB0: dPointResultMulti_c::initializeState_BackGroundDisp (its StateID's, sinit) */
static void rm_initializeState_BackGroundDisp(GM_CTX) {
    R(6) = gm_u32(R(3) + 588);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + RM_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807A9CE0: dPointResultMulti_c::executeState_BackGroundDisp (its StateID's, sinit) */
static void rm_executeState_BackGroundDisp(GM_CTX) {
    I2_FN(0x807A9CE0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9D00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_NOTHINGWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A9D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A9D40: dPointResultMulti_c::finalizeState_BackGroundDisp (its StateID's, sinit) */
static void rm_finalizeState_BackGroundDisp(GM_CTX) {
    return;
}

/* 0x807A9D50: dPointResultMulti_c::initializeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rm_initializeState_OnSatgeAnimeEndCheck(GM_CTX) {
    R(6) = gm_u32(R(3) + 588);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + RM_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807A9D80: dPointResultMulti_c::executeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rm_executeState_OnSatgeAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A9D80u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9DA0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 2364, R(0));
            R(5) = gm_u32(R(31) + 648);
            R(3) = R(31) + RM_STATE;
            R(0) = gm_u8(R(5) + 187);
            R(4) = RM_SID_SUBTITLEONSTAGEANIMEENDCHECK;
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(5) + 187, (uint8_t)R(0));
            R(12) = gm_u32(R(31) + RM_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A9DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_TITLEONSTAGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A9E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807A9E20: dPointResultMulti_c::finalizeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void rm_finalizeState_OnSatgeAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807A9E30: dPointResultMulti_c::initializeState_TitleOnStage (its StateID's, sinit) */
static void rm_initializeState_TitleOnStage(GM_CTX) {
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + RM_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807A9E40: dPointResultMulti_c::executeState_TitleOnStage (its StateID's, sinit) */
static void rm_executeState_TitleOnStage(GM_CTX) {
    I2_FN(0x807A9E40u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9E60u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_TITLEDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A9E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A9EA0: dPointResultMulti_c::finalizeState_TitleOnStage (its StateID's, sinit) */
static void rm_finalizeState_TitleOnStage(GM_CTX) {
    return;
}

/* 0x807A9EB0: dPointResultMulti_c::initializeState_TitleDisp (its StateID's, sinit) */
static void rm_initializeState_TitleDisp(GM_CTX) {
    I2_FN(0x807A9EB0u);
    R(4) = 2;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9ED4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0;
    R(0) = 60;
    gm_set_u8(R(31) + 2334, (uint8_t)R(3));
    gm_set_u32(R(31) + 2340, R(0));
}

/* 0x807A9F00: dPointResultMulti_c::executeState_TitleDisp (its StateID's, sinit) */
static void rm_executeState_TitleDisp(GM_CTX) {
    I2_FN(0x807A9F00u);
    NV_R(31, R(3));
    BL(0x807A9F18u, hle_fn_2_3BAB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_TITLEEXITANIMEENDCHECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A9F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A9F50: dPointResultMulti_c::finalizeState_TitleDisp (its StateID's, sinit) */
static void rm_finalizeState_TitleDisp(GM_CTX) {
    return;
}

/* 0x807A9F60: dPointResultMulti_c::initializeState_TitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_initializeState_TitleExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A9F60u);
    R(4) = 2;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9F80u, hle_fn_800C9490);
    R(3) = R(31) + RM_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x807A9F90u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 0;
    gm_set_u32(R(31) + 2340, R(0));
}

/* 0x807A9FB0: dPointResultMulti_c::executeState_TitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_executeState_TitleExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A9FB0u);
    R(4) = 3;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807A9FD0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x807A9FE0u, hle_fn_2_3BAB0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 2364, R(0));
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(31) + RM_STATE);
            R(4) = RM_SID_SUBTITLEONSTAGEANIMEENDCHECK;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AA00Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807AA020: dPointResultMulti_c::finalizeState_TitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_finalizeState_TitleExitAnimeEndCheck(GM_CTX) {
    R(3) = gm_u32(R(3) + 648);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807AA040: dPointResultMulti_c::initializeState_SubTitleExitWait (its StateID's, sinit) */
static void rm_initializeState_SubTitleExitWait(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 2340, R(0));
}

/* 0x807AA050: dPointResultMulti_c::executeState_SubTitleExitWait (its StateID's, sinit) */
static void rm_executeState_SubTitleExitWait(GM_CTX) {
    I2_FN(0x807AA050u);
    NV_R(31, R(3));
    BL(0x807AA068u, hle_fn_2_3BAB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_SUBTITLEEXITANIMEENDCHECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AA0A0: dPointResultMulti_c::finalizeState_SubTitleExitWait (its StateID's, sinit) */
static void rm_finalizeState_SubTitleExitWait(GM_CTX) {
    return;
}

/* 0x807AA0B0: dPointResultMulti_c::initializeState_SubTitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_initializeState_SubTitleExitAnimeEndCheck(GM_CTX) {
    R(4) = 6;
    R(5) = 0;
    R(3) = R(3) + RM_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807AA0C0: dPointResultMulti_c::executeState_SubTitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_executeState_SubTitleExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x807AA0C0u);
    R(4) = 6;
    NV_R(31, R(3));
    R(3) = R(3) + RM_LAYOUT;
    BL(0x807AA0E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_SUBTITLEONSTAGEANIMEENDCHECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA104u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AA120: dPointResultMulti_c::finalizeState_SubTitleExitAnimeEndCheck (its StateID's, sinit) */
static void rm_finalizeState_SubTitleExitAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807AA130: dPointResultMulti_c::initializeState_SubTitleOnStageAnimeEndCheck (its StateID's, sinit) */
static void rm_initializeState_SubTitleOnStageAnimeEndCheck(GM_CTX) {
    I2_FN(0x807AA130u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(28, R(3));
    BL(0x807AA14Cu, hle_fn_2_3BAE0);
    R(3) = R(28) + RM_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x807AA15Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = gm_u32(R(28) + 2364);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_20 = 0;
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_20 = 1;
        }
        if (!skip_20) {
            skip_21 = 1;
        }
    }
    if (!skip_21) {
        if (!skip_20) {
            R(3) = R(28) + RM_LAYOUT;
            R(4) = 4;
            R(5) = 0;
            BL(0x807AA184u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(0) = 0;
            R(3) = PY_PLAYER_TYPE;
            gm_set_u32(R(28) + 2340, R(0));
            NV_R(30, R(3) + 12);
            NV_R(29, 3);
            gm_set_u32(R(28) + 2344, R(0));
            NV_R(31, 0x80430000u);
            for (;;) {
                NV_R(27, gm_u32(R(30) + 0));
                R(3) = R(29);
                BL(0x807AA1B0u, PlayerEnterCheck__8dGameComFi_800B4710);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_22 = 0;
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) - 24704);
                    R(0) = R(0) & 0x40u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 580);
                        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        R(3) = gm_u32(R(3) + 1772);
                        R(0) = gm_u8(R(3) + 187);
                        R(0) = R(0) & 0xFEu;
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(3) + 187, (uint8_t)R(0));
                    } else {
                        R(3) = gm_u32(R(28) + 584);
                        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        R(3) = gm_u32(R(3) + 588);
                        R(0) = gm_u8(R(3) + 187);
                        R(0) = R(0) & 0xFEu;
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(3) + 187, (uint8_t)R(0));
                    }
                    R(3) = gm_u32(R(28) + 2344);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(28) + 2344, R(0));
                    skip_22 = 1;
                }
                if (!skip_22) {
                    R(0) = gm_u32(R(31) - 24704);
                    R(0) = R(0) & 0x40u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 580);
                        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        R(3) = gm_u32(R(3) + 1772);
                        R(0) = gm_u8(R(3) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 187, (uint8_t)R(0));
                        skip_22 = 1;
                    }
                    if (!skip_22) {
                        R(3) = gm_u32(R(28) + 584);
                        R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(0);
                        R(3) = gm_u32(R(3) + 588);
                        R(0) = gm_u8(R(3) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 187, (uint8_t)R(0));
                    }
                }
                { uint32_t a_ = R(29); R(29) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(29) < a_; }
                CR0(ctx, R(29));
                NV_R(30, R(30) - 4);
                if (CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(3) = 0x80430000u;
            R(0) = gm_u32(DINFO_C_MGAMEFLAG);
            R(0) = R(0) & 0x40u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(28) + 580);
                R(0) = 1;
                R(3) = R(28);
                gm_set_u8(R(4) + 2224, (uint8_t)R(0));
                BL(0x807AA290u, hle_fn_2_3B810);
                skip_21 = 1;
            }
            if (!skip_21) {
                R(4) = gm_u32(R(28) + 584);
                R(0) = 30;
                gm_set_u32(R(28) + 2340, R(0));
                R(0) = 1;
                R(3) = R(28);
                gm_set_u8(R(4) + 832, (uint8_t)R(0));
                BL(0x807AA2B0u, hle_fn_2_3B960);
                skip_21 = 1;
            }
        }
        if (!skip_21) {
            R(4) = gm_u32(R(28) + 648);
            R(0) = 40;
            R(3) = gm_u8(R(4) + 187);
            R(3) = R(3) & 0xFEu;
            R(3) = R(3) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(3));
            gm_set_u32(R(28) + 2340, R(0));
        }
    }
    R(3) = 0x80430000u;
    R(4) = 147;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807AA2E4u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(11) = sp + 32;
}

/* 0x807AA300: dPointResultMulti_c::executeState_SubTitleOnStageAnimeEndCheck (its StateID's, sinit) */
static void rm_executeState_SubTitleOnStageAnimeEndCheck(GM_CTX) {
    I2_FN(0x807AA300u);
    NV_R(31, RM_BSS_4EB8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2364);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x807AA340u, hle_fn_2_3B810);
        } else {
            BL(0x807AA348u, hle_fn_2_3B960);
        }
    }
    R(3) = R(30) + RM_LAYOUT;
    R(4) = 5;
    BL(0x807AA354u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(30);
    BL(0x807AA364u, hle_fn_2_3BAB0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + RM_STATE);
        R(3) = R(30) + RM_STATE;
        R(4) = R(31) + 976;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA394u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(30) + 2364);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(30) + RM_STATE);
            R(3) = R(30) + RM_STATE;
            R(4) = R(31) + 912;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AA3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        return;
    }
    R(12) = gm_u32(R(30) + RM_STATE);
    R(3) = R(30) + RM_STATE;
    R(4) = R(31) + 656;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AA3C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807AA400: dPointResultMulti_c::finalizeState_SubTitleOnStageAnimeEndCheck (its StateID's, sinit) */
static void rm_finalizeState_SubTitleOnStageAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x807AA410: dPointResultMulti_c::initializeState_RankingWindowOnStageEndWait (its StateID's, sinit) */
static void rm_initializeState_RankingWindowOnStageEndWait(GM_CTX) {
    I2_FN(0x807AA410u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80930000u;
    R(5) = 0x80930000u;
    LFS(1, F_700);
    LFS(0, F_20);
    R(4) = PY_PLAYER_TYPE;
    NV_R(31, 0);
    STFS(R(3) + 2384, 1);
    NV_R(27, R(3));
    NV_R(30, R(4) + 12);
    STFS(R(3) + 2388, 0);
    NV_R(28, 3);
    gm_set_u32(R(3) + 2344, R(31));
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        R(3) = R(28);
        NV_R(26, rotl32(R(0), 2) & 0xFFFFFFFCu);
        NV_R(29, R(27) + R(26));
        gm_set_u32(R(29) + 2348, R(31));
        BL(0x807AA470u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(27) + 580);
            R(3) = R(0) + R(26);
            R(3) = gm_u32(R(3) + 1772);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(27) + 2344);
            R(0) = R(3) + 1;
            gm_set_u32(R(27) + 2344, R(0));
        } else {
            R(0) = gm_u32(R(27) + 580);
            R(3) = R(0) + R(26);
            R(3) = gm_u32(R(3) + 1772);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        LFS(0, R(27) + 2384);
        { uint32_t a_ = R(28); R(28) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(28) < a_; }
        CR0(ctx, R(28));
        STFS(R(29) + 2368, 0);
        NV_R(30, R(30) - 4);
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(27) + 580);
    R(0) = 1;
    R(3) = R(27);
    gm_set_u8(R(4) + 2224, (uint8_t)R(0));
    BL(0x807AA4E4u, hle_fn_2_3B810);
    R(11) = sp + 32;
}

/* 0x807AA500: dPointResultMulti_c::executeState_RankingWindowOnStageEndWait (its StateID's, sinit) */
static void rm_executeState_RankingWindowOnStageEndWait(GM_CTX) {
    I2_FN(0x807AA500u);
    R(4) = 0x80930000u;
    R(7) = 0;
    R(0) = 2;
    LFS(0, F_0_56E8);
    R(5) = 0;
    NV_R(31, 0);
    NV_R(30, R(3));
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(3) + 580);
        R(4) = R(0) + R(5);
        R(0) = gm_u32(R(4) + 2016);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = R(3) + R(0);
        R(4) = gm_u32(R(6) + 2348);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(6) + 2348, R(0));
        } else {
            LFS(2, R(6) + 2368);
            LFS(1, R(3) + 2388);
            FS(1, F(2) - F(1));
            STFS(R(6) + 2368, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(6) + 2368, 0);
                NV_R(31, R(31) + 1);
            }
        }
        R(0) = gm_u32(R(3) + 580);
        R(5) = R(5) + 60;
        R(4) = R(0) + R(5);
        R(0) = gm_u32(R(4) + 2016);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = R(3) + R(0);
        R(4) = gm_u32(R(6) + 2348);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(6) + 2348, R(0));
        } else {
            LFS(2, R(6) + 2368);
            LFS(1, R(3) + 2388);
            FS(1, F(2) - F(1));
            STFS(R(6) + 2368, 1);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(6) + 2368, 0);
                NV_R(31, R(31) + 1);
            }
        }
        R(5) = R(5) + 60;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(30);
    BL(0x807AA5E4u, hle_fn_2_3B810);
    if (CMPS(R(31), 4) >= 0) {
        R(12) = gm_u32(R(30) + RM_STATE);
        R(3) = R(30) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_COINADDSTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AA620: dPointResultMulti_c::finalizeState_RankingWindowOnStageEndWait (its StateID's, sinit) */
static void rm_finalizeState_RankingWindowOnStageEndWait(GM_CTX) {
    return;
}

/* 0x807AA630: dPointResultMulti_c::initializeState_CoinAddStartWait (its StateID's, sinit) */
static void rm_initializeState_CoinAddStartWait(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 2340, R(0));
}

/* 0x807AA640: dPointResultMulti_c::executeState_CoinAddStartWait (its StateID's, sinit) */
static void rm_executeState_CoinAddStartWait(GM_CTX) {
    I2_FN(0x807AA640u);
    NV_R(31, R(3));
    BL(0x807AA658u, hle_fn_2_3BAB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_COINADD;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA67Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AA690: dPointResultMulti_c::finalizeState_CoinAddStartWait (its StateID's, sinit) */
static void rm_finalizeState_CoinAddStartWait(GM_CTX) {
    return;
}

/* 0x807AA6A0: dPointResultMulti_c::initializeState_CoinAdd (its StateID's, sinit) */
static void rm_initializeState_CoinAdd(GM_CTX) {
    R(3) = gm_u32(R(3) + 580);
    R(0) = 1;
    gm_set_u8(R(3) + 2222, (uint8_t)R(0));
}

/* 0x807AA6B0: dPointResultMulti_c::executeState_CoinAdd (its StateID's, sinit) */
static void rm_executeState_CoinAdd(GM_CTX) {
    R(4) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(4) + 2222);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + RM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RM_SID_STARCOINADDSTARTWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AA6D8: (empty; no StateID or vtable here refers to it) (by use) */
static void rm_noop_aa6d8(GM_CTX) {
    return;
}

/* 0x807AA6E0: dPointResultMulti_c::finalizeState_CoinAdd (its StateID's, sinit) */
static void rm_finalizeState_CoinAdd(GM_CTX) {
    return;
}

/* 0x807AA6F0: dPointResultMulti_c::initializeState_StarCoinAddStartWait (its StateID's, sinit) */
static void rm_initializeState_StarCoinAddStartWait(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 2340, R(0));
}

/* 0x807AA700: dPointResultMulti_c::executeState_StarCoinAddStartWait (its StateID's, sinit) */
static void rm_executeState_StarCoinAddStartWait(GM_CTX) {
    I2_FN(0x807AA700u);
    NV_R(31, R(3));
    BL(0x807AA718u, hle_fn_2_3BAB0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + RM_STATE);
        R(3) = R(31) + RM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = RM_SID_STARCOINADD;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AA73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AA750: dPointResultMulti_c::finalizeState_StarCoinAddStartWait (its StateID's, sinit) */
static void rm_finalizeState_StarCoinAddStartWait(GM_CTX) {
    return;
}

/* 0x807AA760: dPointResultMulti_c::initializeState_StarCoinAdd (its StateID's, sinit) */
static void rm_initializeState_StarCoinAdd(GM_CTX) {
    R(3) = gm_u32(R(3) + 580);
    R(0) = 1;
    gm_set_u8(R(3) + 2222, (uint8_t)R(0));
}

/* 0x807AA770: dPointResultMulti_c::executeState_StarCoinAdd (its StateID's, sinit) */
static void rm_executeState_StarCoinAdd(GM_CTX) {
    R(4) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(4) + 2222);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1;
    gm_set_u32(R(3) + 2364, R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + RM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 20552;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AA7A0: (empty; no StateID or vtable here refers to it) (by use) */
static void rm_noop_aa7a0(GM_CTX) {
    return;
}

/* 0x807AA7B0: dPointResultMulti_c::finalizeState_StarCoinAdd (its StateID's, sinit) */
static void rm_finalizeState_StarCoinAdd(GM_CTX) {
    return;
}

/* 0x807AA7C0: dPointResultMulti_c::initializeState_RankChangeWait (its StateID's, sinit) */
static void rm_initializeState_RankChangeWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 580);
    R(0) = 1;
    gm_set_u8(R(3) + 2223, (uint8_t)R(0));
}

/* 0x807AA7D0: dPointResultMulti_c::executeState_RankChangeWait (its StateID's, sinit) */
static void rm_executeState_RankChangeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(4) + 2223);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + RM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = RM_SID_GOALDEMOENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AA7F8: (empty; no StateID or vtable here refers to it) (by use) */
static void rm_noop_aa7f8(GM_CTX) {
    return;
}

/* 0x807AA800: dPointResultMulti_c::finalizeState_RankChangeWait (its StateID's, sinit) */
static void rm_finalizeState_RankChangeWait(GM_CTX) {
    return;
}

/* 0x807AA810: dPointResultMulti_c::initializeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rm_initializeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807AA820: dPointResultMulti_c::executeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rm_executeState_GoalDeMoEndWait(GM_CTX) {
    I2_FN(0x807AA820u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(4) = 2304;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AA850u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 580);
            R(0) = 0;
            gm_set_u8(R(3) + 2225, (uint8_t)R(0));
        }
        R(3) = R(31);
        BL(0x807AA87Cu, hle_fn_2_3C270);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 11;
            R(4) = 0;
            R(5) = 0;
            BL(0x807AA894u, hle_DoSceneChange__FUsUiUi);
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_NOTHINGWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AA8B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            BL(0x807AA8B8u, GetInstance__Q26dReset8Manage_cFv_80107F10);
            R(4) = 1;
            BL(0x807AA8C0u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_PLAYPOINTCALC;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AA8DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807AA8F0: dPointResultMulti_c::finalizeState_GoalDeMoEndWait (its StateID's, sinit) */
static void rm_finalizeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x807AA900: dPointResultMulti_c::initializeState_PlayPointCalc (its StateID's, sinit) */
static void rm_initializeState_PlayPointCalc(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        hle_fn_2_3C070(ctx, base); return;
    }
    hle_fn_2_3C170(ctx, base); return;
}

/* 0x807AA920: dPointResultMulti_c::executeState_PlayPointCalc (its StateID's, sinit) */
static void rm_executeState_PlayPointCalc(GM_CTX) {
    I2_FN(0x807AA920u);
    NV_R(31, R(3));
    BL(0x807AA938u, hle_fn_2_3BFA0);
    R(12) = gm_u32(R(31) + RM_STATE);
    R(3) = R(31) + RM_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = RM_SID_PLAYCOUNTSAVE;
    ctx->ctr = R(12);
    { ctx->lr = 0x807AA954u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807AA970: dPointResultMulti_c::finalizeState_PlayPointCalc (its StateID's, sinit) */
static void rm_finalizeState_PlayPointCalc(GM_CTX) {
    I2_FN(0x807AA970u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(4) = gm_u32(SAVE_MNG_P);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    NV_R(28, R(4) + 32);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x51EC0000u;
        NV_R(29, R(3));
        NV_R(31, R(4) - 31457);
        NV_R(27, 0);
        for (;;) {
            NV_R(30, R(29));
            NV_R(26, 0);
            for (;;) {
                R(0) = gm_u32(R(30) + 652);
                R(3) = R(28);
                R(4) = R(27);
                R(5) = R(26);
                R(0) = (((uint64_t)R(31) * R(0)) >> 32);
                R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
                BL(0x807AA9D4u, hle_fn_800CE620);
                NV_R(26, R(26) + 1);
                NV_R(30, R(30) + 4);
                if (CMPS(R(26), 42) >= 0) break;
                GM_LOOP();
            }
            NV_R(27, R(27) + 1);
            NV_R(29, R(29) + 168);
            if (CMPS(R(27), 10) >= 0) break;
            GM_LOOP();
        }
        R(11) = sp + 32;
        return;
    }
    R(4) = 0x51EC0000u;
    NV_R(30, R(3));
    NV_R(31, R(4) - 31457);
    NV_R(26, 0);
    for (;;) {
        NV_R(29, R(30));
        NV_R(27, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 652);
            R(3) = R(28);
            R(4) = R(26);
            R(5) = R(27);
            R(0) = (((uint64_t)R(31) * R(0)) >> 32);
            R(6) = rotl32(R(0), 27) & 0x7FFFFFFu;
            BL(0x807AAA2Cu, hle_fn_800CE660);
            NV_R(27, R(27) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(27), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(26, R(26) + 1);
        NV_R(30, R(30) + 168);
        if (CMPS(R(26), 10) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x807AAA70: dPointResultMulti_c::initializeState_PlayCountSave (its StateID's, sinit) */
static void rm_initializeState_PlayCountSave(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24512);
    hle_fn_800E0C20(ctx, base); return;
}

/* 0x807AAA80: dPointResultMulti_c::executeState_PlayCountSave (its StateID's, sinit) */
static void rm_executeState_PlayCountSave(GM_CTX) {
    I2_FN(0x807AAA80u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x807AAAA0u, hle_fn_800E0430);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24648);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_SAVEERROR;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AAAD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            BL(0x807AAAE0u, GetInstance__Q26dReset8Manage_cFv_80107F10);
            R(4) = 0;
            BL(0x807AAAE8u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
            R(3) = 11;
            R(4) = 0;
            R(5) = 0;
            BL(0x807AAAF8u, hle_DoSceneChange__FUsUiUi);
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_NOTHINGWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AAB14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807AAB30: dPointResultMulti_c::finalizeState_PlayCountSave (its StateID's, sinit) */
static void rm_finalizeState_PlayCountSave(GM_CTX) {
    return;
}

/* 0x807AAB40: dPointResultMulti_c::initializeState_SaveError (its StateID's, sinit) */
static void rm_initializeState_SaveError(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24648);
    R(0) = 1;
    R(4) = gm_u32(R(4) - 23848);
    R(3) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 2959, (uint8_t)R(0));
    gm_set_u32(R(4) + 2896, R(3));
}

/* 0x807AAB70: dPointResultMulti_c::executeState_SaveError (its StateID's, sinit) */
static void rm_executeState_SaveError(GM_CTX) {
    I2_FN(0x807AAB70u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u8(WARN_CREATED);
    R(4) = 0;
    R(5) = gm_u32(R(5) - 23848);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(WARN_CHECK);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(5) + 2816);
        if (CMPS(R(0), 1) < 0) {
            BL(0x807AABCCu, GetInstance__Q26dReset8Manage_cFv_80107F10);
            R(4) = 0;
            BL(0x807AABD4u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
            R(3) = 11;
            R(4) = 0;
            R(5) = 0;
            BL(0x807AABE4u, hle_DoSceneChange__FUsUiUi);
            R(12) = gm_u32(R(31) + RM_STATE);
            R(3) = R(31) + RM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = RM_SID_NOTHINGWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AAC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807AAC20: dPointResultMulti_c::finalizeState_SaveError (its StateID's, sinit) */
static void rm_finalizeState_SaveError(GM_CTX) {
    return;
}

/* 0x807AAC30: dPointResultMulti_c::initializeState_NothingWait (its StateID's, sinit) */
static void rm_initializeState_NothingWait(GM_CTX) {
    return;
}

/* 0x807AAC40: dPointResultMulti_c::executeState_NothingWait (its StateID's, sinit) */
static void rm_executeState_NothingWait(GM_CTX) {
    return;
}

/* 0x807AAC50: dPointResultMulti_c::finalizeState_NothingWait (its StateID's, sinit) */
static void rm_finalizeState_NothingWait(GM_CTX) {
    return;
}

/* 0x807AAC60: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void rm_stateFct_build(GM_CTX) {
    I2_FN(0x807AAC60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AAC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807AACC0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void rm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807AACD0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void rm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AACF0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void rm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD10: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void rm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD30: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x5C) */
static void rm_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD40: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x64) */
static void rm_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD50: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x6C) */
static void rm_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD60: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x70) */
static void rm_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD70: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x74) */
static void rm_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD80: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x78) */
static void rm_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAD90: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094DC10 + 0x7C) */
static void rm_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AAE30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rm_sinit(GM_CTX) {
    I2_FN(0x807AAE30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 752;
    NV_R(29, RM_PROFILE);
    R(3) = R(29) + 1160;
    NV_R(27, gm_u32(R(29) + 1160));
    R(6) = R(29) + 1172;
    R(5) = R(29) + 1184;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RM_BSS_4EB8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1880;
    R(10) = gm_u32(R(29) + 1172);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1184);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 692, R(27));
    gm_set_u32(sp + 696, R(12));
    gm_set_u32(sp + 700, R(11));
    gm_set_u32(sp + 704, R(10));
    gm_set_u32(sp + 708, R(9));
    gm_set_u32(sp + 712, R(8));
    gm_set_u32(sp + 716, R(7));
    gm_set_u32(sp + 720, R(6));
    gm_set_u32(sp + 724, R(0));
    BL(0x807AAEB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 716));
    NV_R(30, RM_DATA_E3F4);
    R(12) = gm_u32(sp + 720);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 724);
    R(4) = R(31) - 17104;
    R(10) = gm_u32(sp + 704);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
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
    BL(0x807AAF1Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1196;
    R(6) = R(29) + 1208;
    R(5) = R(29) + 1220;
    NV_R(27, gm_u32(R(29) + 1196));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1924;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1208);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1220);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 656, R(27));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x807AAF7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 688);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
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
    BL(0x807AAFD8u, __register_global_object_8076D820);
    R(3) = R(29) + 1232;
    R(6) = R(29) + 1244;
    R(5) = R(29) + 1256;
    NV_R(27, gm_u32(R(29) + 1232));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1244);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1256);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(27));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x807AB038u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 652);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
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
    BL(0x807AB094u, __register_global_object_8076D820);
    R(3) = R(29) + 1268;
    R(6) = R(29) + 1280;
    R(5) = R(29) + 1292;
    NV_R(27, gm_u32(R(29) + 1268));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2020;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1280);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1292);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(27));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x807AB0F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 616);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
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
    BL(0x807AB150u, __register_global_object_8076D820);
    R(3) = R(29) + 1304;
    R(6) = R(29) + 1316;
    R(5) = R(29) + 1328;
    NV_R(27, gm_u32(R(29) + 1304));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1316);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1328);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(27));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x807AB1B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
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
    BL(0x807AB20Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1340;
    R(6) = R(29) + 1352;
    R(5) = R(29) + 1364;
    NV_R(27, gm_u32(R(29) + 1340));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1352);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1364);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(27));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x807AB26Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x807AB2C8u, __register_global_object_8076D820);
    R(3) = R(29) + 1376;
    R(6) = R(29) + 1388;
    R(5) = R(29) + 1400;
    NV_R(27, gm_u32(R(29) + 1376));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2156;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1388);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1400);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x807AB328u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB384u, __register_global_object_8076D820);
    R(3) = R(29) + 1412;
    R(6) = R(29) + 1424;
    R(5) = R(29) + 1436;
    NV_R(27, gm_u32(R(29) + 1412));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2204;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1424);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1436);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(27));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x807AB3E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB440u, __register_global_object_8076D820);
    R(3) = R(29) + 1448;
    R(6) = R(29) + 1460;
    R(5) = R(29) + 1472;
    NV_R(27, gm_u32(R(29) + 1448));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2260;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1460);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1472);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(27));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x807AB4A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(28) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB4FCu, __register_global_object_8076D820);
    R(3) = R(29) + 1484;
    R(6) = R(29) + 1496;
    R(5) = R(29) + 1508;
    NV_R(27, gm_u32(R(29) + 1484));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1496);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1508);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(27));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x807AB55Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB5B8u, __register_global_object_8076D820);
    R(3) = R(29) + 1520;
    R(6) = R(29) + 1532;
    R(5) = R(29) + 1544;
    NV_R(27, gm_u32(R(29) + 1520));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1532);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1544);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(27));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x807AB618u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 656, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB674u, __register_global_object_8076D820);
    R(3) = R(29) + 1556;
    R(6) = R(29) + 1568;
    R(5) = R(29) + 1580;
    NV_R(27, gm_u32(R(29) + 1556));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2428;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 1568);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1580);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x807AB6D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 720, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB730u, __register_global_object_8076D820);
    R(3) = R(29) + 1592;
    R(6) = R(29) + 1604;
    R(5) = R(29) + 1616;
    NV_R(27, gm_u32(R(29) + 1592));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 1604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1616);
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
    BL(0x807AB790u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 784, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB7ECu, __register_global_object_8076D820);
    R(3) = R(29) + 1628;
    R(6) = R(29) + 1640;
    R(5) = R(29) + 1652;
    NV_R(27, gm_u32(R(29) + 1628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 1640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1652);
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
    BL(0x807AB84Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 848, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB8A8u, __register_global_object_8076D820);
    R(3) = R(29) + 1664;
    R(6) = R(29) + 1676;
    R(5) = R(29) + 1688;
    NV_R(27, gm_u32(R(29) + 1664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2564;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 1676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1688);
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
    BL(0x807AB908u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 912, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807AB964u, __register_global_object_8076D820);
    R(3) = R(29) + 1700;
    R(6) = R(29) + 1712;
    R(5) = R(29) + 1724;
    NV_R(27, gm_u32(R(29) + 1700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2608;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 1712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1724);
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
    BL(0x807AB9C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 976, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807ABA20u, __register_global_object_8076D820);
    R(3) = R(29) + 1736;
    R(6) = R(29) + 1748;
    R(5) = R(29) + 1760;
    NV_R(27, gm_u32(R(29) + 1736));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2656;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1040;
    R(10) = gm_u32(R(29) + 1748);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1760);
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
    BL(0x807ABA80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1040;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 1040, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807ABADCu, __register_global_object_8076D820);
    R(3) = R(29) + 1772;
    R(6) = R(29) + 1784;
    R(5) = R(29) + 1796;
    NV_R(27, gm_u32(R(29) + 1772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1104;
    R(10) = gm_u32(R(29) + 1784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1796);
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
    BL(0x807ABB3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1104;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 1088;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 1104, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807ABB98u, __register_global_object_8076D820);
    R(3) = R(29) + 1808;
    R(6) = R(29) + 1820;
    R(5) = R(29) + 1832;
    NV_R(27, gm_u32(R(29) + 1808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2744;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1168;
    R(10) = gm_u32(R(29) + 1820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1832);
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
    BL(0x807ABBF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1168;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 17104;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 1152;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 1168, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807ABC54u, __register_global_object_8076D820);
    R(3) = R(29) + 1844;
    R(6) = R(29) + 1856;
    R(5) = R(29) + 1868;
    NV_R(27, gm_u32(R(29) + 1844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1232;
    R(10) = gm_u32(R(29) + 1856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1868);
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
    BL(0x807ABCB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1232;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 17104;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 1216;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 1232, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807ABD10u, __register_global_object_8076D820);
    R(11) = sp + 752;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mr_test_walk(GM_CTX, int which);   /* (below: RT_TEST_RESULT) */
void mr_test_host(GM_CTX);                    /* (below; called from gm_menu_multi.c) */
static void mr_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=result) */
GM_HLE_VOID(fn_2_367E0, A(0), RD_SIZE) { rd_build(GM_PASS); }
GM_HLE_INT (fn_2_36810, A(0), RD_SIZE) { rd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_368E0, A(0), RD_SIZE) { rd_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_36920, A(0), RD_SIZE) { rd_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_36960, A(0), RD_SIZE) { rd_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_369C0, A(0), RD_SIZE) { rd_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_36A30, A(0), RD_SIZE) { rd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_36AD0, A(0), RD_SIZE) { rd_create(GM_PASS); }
GM_HLE_INT (fn_2_36BC0, A(0), RD_SIZE) { rd_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_36D10, A(0), RD_SIZE) { mr_test_walk(GM_PASS, 0); rd_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_36D70, A(0), RD_SIZE) { rd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_36DE0, A(0), RD_SIZE) { rd_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_36DF0, A(0), RD_SIZE) { rd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_36E30, A(0), RD_SIZE) { rd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_36E40, A(0), RD_SIZE) { rd_layoutLanguage(GM_PASS); }
GM_HLE_VOID(fn_2_36F60, A(0), RD_SIZE) { rd_dispScore(GM_PASS); }
GM_HLE_VOID(fn_2_37030, A(0), RD_SIZE) { rd_rankOf(GM_PASS); }
GM_HLE_VOID(fn_2_37220, A(0), RD_SIZE) { rd_sortRanks(GM_PASS); }
GM_HLE_INT (fn_2_37290, A(0), RD_SIZE) { rd_playerOfRank(GM_PASS); }
GM_HLE_VOID(fn_2_372D0, A(0), RD_SIZE) { rd_placeCard(GM_PASS); }
GM_HLE_VOID(fn_2_37360, A(0), RD_SIZE) { rd_settleScores(GM_PASS); }
GM_HLE_INT (fn_2_37470, A(0), RD_SIZE) { rd_allCounted(GM_PASS); }
GM_HLE_VOID(fn_2_37520, A(0), RD_SIZE) { rd_writeTexts(GM_PASS); }
GM_HLE_VOID(fn_2_375F0, A(0), RD_SIZE) { rd_countSound(GM_PASS); }
GM_HLE_VOID(fn_2_376B0, A(0), RD_SIZE) { rd_effectPos(GM_PASS); }
GM_HLE_VOID(fn_2_37820, A(0), RD_SIZE) { rd_effect(GM_PASS); }
GM_HLE_VOID(fn_2_37950, A(0), RD_SIZE) { rd_countStep(GM_PASS); }
GM_HLE_VOID(fn_2_37BC0, A(0), RD_SIZE) { rd_initializeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_37C30, A(0), RD_SIZE) { rd_executeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_37DC0, A(0), RD_SIZE) { rd_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_37DD0, A(0), RD_SIZE) { rd_finalizeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_37DE0, A(0), RD_SIZE) { rd_initializeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_37ED0, A(0), RD_SIZE) { rd_executeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_37EFC, A(0), RD_SIZE) { rd_noop_a56ac(GM_PASS); }
GM_HLE_VOID(fn_2_37F00, A(0), RD_SIZE) { rd_finalizeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_37F10, A(0), RD_SIZE) { rd_initializeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_37F60, A(0), RD_SIZE) { rd_executeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_37FC0, A(0), RD_SIZE) { rd_finalizeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_37FD0, A(0), RD_SIZE) { rd_initializeState_ScoreCalcStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_37FE0, A(0), RD_SIZE) { rd_executeState_ScoreCalcStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38004, A(0), RD_SIZE) { rd_noop_a57b4(GM_PASS); }
GM_HLE_VOID(fn_2_38010, A(0), RD_SIZE) { rd_finalizeState_ScoreCalcStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38020, A(0), RD_SIZE) { rd_initializeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_38030, A(0), RD_SIZE) { rd_executeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_382C0, A(0), RD_SIZE) { rd_finalizeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_382F0, A(0), RD_SIZE) { rd_initializeState_StarCoinToScoreStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38300, A(0), RD_SIZE) { rd_executeState_StarCoinToScoreStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38324, A(0), RD_SIZE) { rd_noop_a5ad4(GM_PASS); }
GM_HLE_VOID(fn_2_38330, A(0), RD_SIZE) { rd_finalizeState_StarCoinToScoreStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38340, A(0), RD_SIZE) { rd_initializeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_38350, A(0), RD_SIZE) { rd_executeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_38480, A(0), RD_SIZE) { rd_finalizeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_38490, A(0), RD_SIZE) { rd_initializeState_StarCoinAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_384B0, A(0), RD_SIZE) { rd_executeState_StarCoinAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38570, A(0), RD_SIZE) { rd_finalizeState_StarCoinAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38580, A(0), RD_SIZE) { rd_initializeState_RankChangeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38590, A(0), RD_SIZE) { rd_executeState_RankChangeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38620, A(0), RD_SIZE) { rd_finalizeState_RankChangeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_38630, A(0), RD_SIZE) { rd_initializeState_RankExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_386B0, A(0), RD_SIZE) { rd_executeState_RankExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38720, A(0), RD_SIZE) { rd_finalizeState_RankExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38730, A(0), RD_SIZE) { rd_initializeState_RankChange(GM_PASS); }
GM_HLE_VOID(fn_2_38870, A(0), RD_SIZE) { rd_executeState_RankChange(GM_PASS); }
GM_HLE_VOID(fn_2_389D0, A(0), RD_SIZE) { rd_finalizeState_RankChange(GM_PASS); }
GM_HLE_VOID(fn_2_389E0, A(0), RD_SIZE) { rd_initializeState_BigSmallAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38A80, A(0), RD_SIZE) { rd_executeState_BigSmallAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38B80, A(0), RD_SIZE) { rd_finalizeState_BigSmallAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38B90, A(0), RD_SIZE) { rd_initializeState_RankOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38CA0, A(0), RD_SIZE) { rd_executeState_RankOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38DA0, A(0), RD_SIZE) { rd_finalizeState_RankOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_38DB0, A(0), RD_SIZE) { rd_initializeState_StarDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_38DC0, A(0), RD_SIZE) { rd_executeState_StarDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_38DF0, A(0), RD_SIZE) { rd_noop_a65a0(GM_PASS); }
GM_HLE_VOID(fn_2_38E00, A(0), RD_SIZE) { rd_finalizeState_StarDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_38E10, A(0), RD_SIZE) { rd_initializeState_StarOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_38F10, A(0), RD_SIZE) { rd_executeState_StarOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_390F0, A(0), RD_SIZE) { rd_finalizeState_StarOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_39100, A(0), RD_SIZE) { rd_initializeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_39110, A(0), RD_SIZE) { rd_executeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_39120, A(0), RD_SIZE) { rd_finalizeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_INT (fn_2_39130, A(0), RD_SIZE) { rd_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_39190, A(0), RD_SIZE) { rd_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_391A0, A(0), RD_SIZE) { rd_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_391C0, A(0), RD_SIZE) { rd_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_391E0, A(0), RD_SIZE) { rd_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_39200, A(0), RD_SIZE) { rd_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_39210, A(0), RD_SIZE) { rd_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_39220, A(0), RD_SIZE) { rd_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_39230, A(0), RD_SIZE) { rd_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_39240, A(0), RD_SIZE) { rd_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_39250, A(0), RD_SIZE) { rd_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_39260, A(0), RD_SIZE) { rd_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_39300, A(0), RD_SIZE) { rd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_3A000, A(0), RF_SIZE) { rf_build(GM_PASS); }
GM_HLE_INT (fn_2_3A030, A(0), RF_SIZE) { rf_ctor(GM_PASS); }
GM_HLE_INT (fn_2_3A0E0, A(0), RF_SIZE) { rf_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3A120, A(0), RF_SIZE) { rf_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3A160, A(0), RF_SIZE) { rf_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3A1C0, A(0), RF_SIZE) { rf_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3A230, A(0), RF_SIZE) { rf_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3A2C0, A(0), RF_SIZE) { rf_create(GM_PASS); }
GM_HLE_INT (fn_2_3A380, A(0), RF_SIZE) { rf_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_3A470, A(0), RF_SIZE) { mr_test_walk(GM_PASS, 1); rf_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_3A4D0, A(0), RF_SIZE) { rf_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3A530, A(0), RF_SIZE) { rf_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_3A540, A(0), RF_SIZE) { rf_draw(GM_PASS); }
GM_HLE_VOID(fn_2_3A580, A(0), RF_SIZE) { rf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_3A590, A(0), RF_SIZE) { rf_dispScore(GM_PASS); }
GM_HLE_VOID(fn_2_3A650, A(0), RF_SIZE) { rf_rankOf(GM_PASS); }
GM_HLE_VOID(fn_2_3A760, A(0), RF_SIZE) { rf_sortRanks(GM_PASS); }
GM_HLE_VOID(fn_2_3A7D0, A(0), RF_SIZE) { rf_placeCard(GM_PASS); }
GM_HLE_VOID(fn_2_3A860, A(0), RF_SIZE) { rf_initializeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_3A870, A(0), RF_SIZE) { rf_executeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_3AAD0, A(0), RF_SIZE) { rf_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_3AAE0, A(0), RF_SIZE) { rf_finalizeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_3AAF0, A(0), RF_SIZE) { rf_initializeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ABA0, A(0), RF_SIZE) { rf_executeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ABCC, A(0), RF_SIZE) { rf_noop_a837c(GM_PASS); }
GM_HLE_VOID(fn_2_3ABD0, A(0), RF_SIZE) { rf_finalizeState_OnSatgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ABE0, A(0), RF_SIZE) { rf_initializeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3ABF0, A(0), RF_SIZE) { rf_executeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3AC10, A(0), RF_SIZE) { rf_finalizeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3AC20, A(0), RF_SIZE) { rf_initializeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3AC30, A(0), RF_SIZE) { rf_executeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3AC40, A(0), RF_SIZE) { rf_finalizeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_INT (fn_2_3AC50, A(0), RF_SIZE) { rf_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_3ACB0, A(0), RF_SIZE) { rf_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_3ACC0, A(0), RF_SIZE) { rf_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_3ACE0, A(0), RF_SIZE) { rf_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3AD00, A(0), RF_SIZE) { rf_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_3AD20, A(0), RF_SIZE) { rf_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_3AD30, A(0), RF_SIZE) { rf_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_3AD40, A(0), RF_SIZE) { rf_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_3AD50, A(0), RF_SIZE) { rf_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_3AD60, A(0), RF_SIZE) { rf_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3AD70, A(0), RF_SIZE) { rf_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3AD80, A(0), RF_SIZE) { rf_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3AE20, A(0), RF_SIZE) { rf_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_3B250, A(0), RM_SIZE) { rm_build(GM_PASS); }
GM_HLE_INT (fn_2_3B280, A(0), RM_SIZE) { rm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_3B330, A(0), RM_SIZE) { rm_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3B370, A(0), RM_SIZE) { rm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3B3B0, A(0), RM_SIZE) { rm_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3B410, A(0), RM_SIZE) { rm_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3B480, A(0), RM_SIZE) { rm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3B510, A(0), RM_SIZE) { rm_create(GM_PASS); }
GM_HLE_INT (fn_2_3B590, A(0), RM_SIZE) { rm_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_3B6B0, A(0), RM_SIZE) { mr_test_walk(GM_PASS, 2); rm_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_3B710, A(0), RM_SIZE) { rm_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3B780, A(0), RM_SIZE) { rm_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_3B790, A(0), RM_SIZE) { rm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_3B7D0, A(0), RM_SIZE) { rm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_3B7E0, A(0), RM_SIZE) { rm_tableAt(GM_PASS); }
GM_HLE_VOID(fn_2_3B810, A(0), RM_SIZE) { rm_dispTitle(GM_PASS); }
GM_HLE_VOID(fn_2_3B960, A(0), RM_SIZE) { rm_dispSubTitle(GM_PASS); }
GM_HLE_INT (fn_2_3BAB0, A(0), RM_SIZE) { rm_tick(GM_PASS); }
GM_HLE_VOID(fn_2_3BAE0, A(0), RM_SIZE) { rm_writeMessage(GM_PASS); }
GM_HLE_INT (fn_2_3BBA0, A(0), RM_SIZE) { rm_courseScore(GM_PASS); }
GM_HLE_VOID(fn_2_3BCA0, A(0), RM_SIZE) { rm_rankCourses(GM_PASS); }
GM_HLE_VOID(fn_2_3BDD0, A(0), RM_SIZE) { rm_findScore(GM_PASS); }
GM_HLE_VOID(fn_2_3BE40, A(0), RM_SIZE) { rm_fillRanking(GM_PASS); }
GM_HLE_VOID(fn_2_3BFA0, A(0), RM_SIZE) { rm_calcPoints(GM_PASS); }
GM_HLE_VOID(fn_2_3C070, A(0), RM_SIZE) { rm_saveCoinBattle(GM_PASS); }
GM_HLE_VOID(fn_2_3C170, A(0), RM_SIZE) { rm_saveFreeMode(GM_PASS); }
GM_HLE_INT (fn_2_3C270, A(0), RM_SIZE) { rm_countEntrants(GM_PASS); }
GM_HLE_VOID(fn_2_3C350, A(0), RM_SIZE) { rm_initializeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_3C430, A(0), RM_SIZE) { rm_executeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_3C4E0, A(0), RM_SIZE) { rm_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_3C4F0, A(0), RM_SIZE) { rm_finalizeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_3C500, A(0), RM_SIZE) { rm_initializeState_BackGroundDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C530, A(0), RM_SIZE) { rm_executeState_BackGroundDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C590, A(0), RM_SIZE) { rm_finalizeState_BackGroundDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C5A0, A(0), RM_SIZE) { rm_initializeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C5D0, A(0), RM_SIZE) { rm_executeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C670, A(0), RM_SIZE) { rm_finalizeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C680, A(0), RM_SIZE) { rm_initializeState_TitleOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_3C690, A(0), RM_SIZE) { rm_executeState_TitleOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_3C6F0, A(0), RM_SIZE) { rm_finalizeState_TitleOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_3C700, A(0), RM_SIZE) { rm_initializeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C750, A(0), RM_SIZE) { rm_executeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C7A0, A(0), RM_SIZE) { rm_finalizeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C7B0, A(0), RM_SIZE) { rm_initializeState_TitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C800, A(0), RM_SIZE) { rm_executeState_TitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C870, A(0), RM_SIZE) { rm_finalizeState_TitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C890, A(0), RM_SIZE) { rm_initializeState_SubTitleExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3C8A0, A(0), RM_SIZE) { rm_executeState_SubTitleExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3C8F0, A(0), RM_SIZE) { rm_finalizeState_SubTitleExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3C900, A(0), RM_SIZE) { rm_initializeState_SubTitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C910, A(0), RM_SIZE) { rm_executeState_SubTitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C970, A(0), RM_SIZE) { rm_finalizeState_SubTitleExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3C980, A(0), RM_SIZE) { rm_initializeState_SubTitleOnStageAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3CB50, A(0), RM_SIZE) { rm_executeState_SubTitleOnStageAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3CC50, A(0), RM_SIZE) { rm_finalizeState_SubTitleOnStageAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_3CC60, A(0), RM_SIZE) { rm_initializeState_RankingWindowOnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CD50, A(0), RM_SIZE) { rm_executeState_RankingWindowOnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CE70, A(0), RM_SIZE) { rm_finalizeState_RankingWindowOnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CE80, A(0), RM_SIZE) { rm_initializeState_CoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CE90, A(0), RM_SIZE) { rm_executeState_CoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CEE0, A(0), RM_SIZE) { rm_finalizeState_CoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CEF0, A(0), RM_SIZE) { rm_initializeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3CF00, A(0), RM_SIZE) { rm_executeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3CF28, A(0), RM_SIZE) { rm_noop_aa6d8(GM_PASS); }
GM_HLE_VOID(fn_2_3CF30, A(0), RM_SIZE) { rm_finalizeState_CoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3CF40, A(0), RM_SIZE) { rm_initializeState_StarCoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CF50, A(0), RM_SIZE) { rm_executeState_StarCoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CFA0, A(0), RM_SIZE) { rm_finalizeState_StarCoinAddStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3CFB0, A(0), RM_SIZE) { rm_initializeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3CFC0, A(0), RM_SIZE) { rm_executeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3CFF0, A(0), RM_SIZE) { rm_noop_aa7a0(GM_PASS); }
GM_HLE_VOID(fn_2_3D000, A(0), RM_SIZE) { rm_finalizeState_StarCoinAdd(GM_PASS); }
GM_HLE_VOID(fn_2_3D010, A(0), RM_SIZE) { rm_initializeState_RankChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D020, A(0), RM_SIZE) { rm_executeState_RankChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D048, A(0), RM_SIZE) { rm_noop_aa7f8(GM_PASS); }
GM_HLE_VOID(fn_2_3D050, A(0), RM_SIZE) { rm_finalizeState_RankChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D060, A(0), RM_SIZE) { rm_initializeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D070, A(0), RM_SIZE) { rm_executeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D140, A(0), RM_SIZE) { rm_finalizeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D150, A(0), RM_SIZE) { rm_initializeState_PlayPointCalc(GM_PASS); }
GM_HLE_VOID(fn_2_3D170, A(0), RM_SIZE) { rm_executeState_PlayPointCalc(GM_PASS); }
GM_HLE_VOID(fn_2_3D1C0, A(0), RM_SIZE) { rm_finalizeState_PlayPointCalc(GM_PASS); }
GM_HLE_VOID(fn_2_3D2C0, A(0), RM_SIZE) { rm_initializeState_PlayCountSave(GM_PASS); }
GM_HLE_VOID(fn_2_3D2D0, A(0), RM_SIZE) { rm_executeState_PlayCountSave(GM_PASS); }
GM_HLE_VOID(fn_2_3D380, A(0), RM_SIZE) { rm_finalizeState_PlayCountSave(GM_PASS); }
GM_HLE_VOID(fn_2_3D390, A(0), RM_SIZE) { rm_initializeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_3D3C0, A(0), RM_SIZE) { rm_executeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_3D470, A(0), RM_SIZE) { rm_finalizeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_3D480, A(0), RM_SIZE) { rm_initializeState_NothingWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D490, A(0), RM_SIZE) { rm_executeState_NothingWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D4A0, A(0), RM_SIZE) { rm_finalizeState_NothingWait(GM_PASS); }
GM_HLE_INT (fn_2_3D4B0, A(0), RM_SIZE) { rm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_3D510, A(0), RM_SIZE) { rm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_3D520, A(0), RM_SIZE) { rm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_3D540, A(0), RM_SIZE) { rm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3D560, A(0), RM_SIZE) { rm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_3D580, A(0), RM_SIZE) { rm_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_3D590, A(0), RM_SIZE) { rm_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_3D5A0, A(0), RM_SIZE) { rm_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_3D5B0, A(0), RM_SIZE) { rm_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_3D5C0, A(0), RM_SIZE) { rm_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3D5D0, A(0), RM_SIZE) { rm_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3D5E0, A(0), RM_SIZE) { rm_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3D680, A(0), RM_SIZE) { rm_sinit(GM_PASS); }

/* ================================================================== directed test (RT_TEST_RESULT)
   RT_TEST_RESULT=<frames>[,<at>] (inert without the variable - menu-result,
   HANDOFF_menu-result.md): no input reaches the multiplayer results (the RESULT scene creates
   them after a free-mode or coin-battle course). With the variable, from mr_test_host - called
   by gm_menu_multi.c's players' screen preExecute wrapper, that screen living from the title on
   - once, at the screens' <at>th frame (30; they live on through the scenes - a later frame puts
   the set in a later scene), the results screen, a player's card and a free-mode card are
   created as its children (fBase_c::createChild; the screen's + 580 / + 584 as the scene sets
   them); then in the classes' preExecute wrappers each, once loaded, is shown (the screen's
   visible flag) and every <frames> frames goes to the next of its states - each once - through
   its state machine's changeState (as rt_gamesetup.c's change_state does) - never to the save
   (PlayPointCalc, PlayCountSave, SaveError: they write the save's counts and the nand). A test
   of the code, not a game. */
static const uint32_t mr_test_rd[] = { RD_SID_INITIAL, RD_SID_ONSATGEWAIT, RD_SID_ONSATGEANIMEENDCHECK, RD_SID_SCORECALCSTARTWAIT, RD_SID_COINADD, RD_SID_STARCOINTOSCORESTARTWAIT, RD_SID_STARCOINADD, RD_SID_STARCOINANIMEENDWAIT, RD_SID_RANKCHANGESTARTWAIT, RD_SID_RANKEXITANIMEENDWAIT, RD_SID_RANKCHANGE, RD_SID_BIGSMALLANIMEENDWAIT, RD_SID_RANKONSTAGEANIMEENDWAIT, RD_SID_STARDISPWAIT, RD_SID_STARONSTAGE, RD_SID_GOALDEMOENDWAIT };
static const uint32_t mr_test_rf[] = { RF_SID_INITIAL, RF_SID_ONSATGEWAIT, RF_SID_ONSATGEANIMEENDCHECK, RF_SID_GOALDEMOENDWAIT };
static const uint32_t mr_test_rm[] = { RM_SID_ONSATGESETUP, RM_SID_BACKGROUNDDISP, RM_SID_ONSATGEANIMEENDCHECK, RM_SID_TITLEONSTAGE, RM_SID_TITLEDISP, RM_SID_TITLEEXITANIMEENDCHECK, RM_SID_SUBTITLEEXITWAIT, RM_SID_SUBTITLEEXITANIMEENDCHECK, RM_SID_SUBTITLEONSTAGEANIMEENDCHECK, RM_SID_RANKINGWINDOWONSTAGEENDWAIT, RM_SID_COINADDSTARTWAIT, RM_SID_COINADD, RM_SID_STARCOINADDSTARTWAIT, RM_SID_STARCOINADD, RM_SID_RANKCHANGEWAIT, RM_SID_GOALDEMOENDWAIT, RM_SID_NOTHINGWAIT };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define FB_CREATE_CHILD     0x80162B00u /* fBase_c::createChild (_Z20CreateParentedObjectsPvic) */
#define PROF_POINT_RESULT_MULTI 712
#define PROF_POINT_RESULT_DATE_FILE 713
#define PROF_POINT_RESULT_DATE_FILE_FREE 714
#define RM_CARD             580         /* (dPointResultMulti_c: the player's card, by use - the scene sets it) */
#define RM_CARD_FREE        584         /* (.. the free mode's card) */
#define MR_TEST_CREATE_AT   30
typedef struct { uint32_t loaded, state; int show; const uint32_t *sids; int n; } mr_test_t;
static const mr_test_t mr_test_cls[3] = {
    { 2220, RD_STATE, 0, mr_test_rd, (int)(sizeof mr_test_rd / sizeof *mr_test_rd) },
    { 828, RF_STATE, 0, mr_test_rf, (int)(sizeof mr_test_rf / sizeof *mr_test_rf) },
    { 2332, RM_STATE, 1, mr_test_rm, (int)(sizeof mr_test_rm / sizeof *mr_test_rm) },
};
static uint32_t mr_test_obj[3], mr_test_frames[3], mr_test_next[3];
static uint32_t mr_test_tick;                               /* (the players' screens' frames) */
static int mr_test_every(void) {
    static int every = -1;
    if (every < 0) { const char *e = getenv("RT_TEST_RESULT"); every = e && *e ? atoi(e) : 0; }
    return every;
}
void mr_test_host(GM_CTX) {                                   /* (gm_menu_multi.c's players' screens) */
    static int created, at = -1;
    mr_selftest(GM_PASS);
    if (mr_test_every() <= 0 || created) return;
    if (at < 0) { const char *e = getenv("RT_TEST_RESULT"), *c = e ? strchr(e, ',') : 0; at = c && atoi(c + 1) > 0 ? atoi(c + 1) : MR_TEST_CREATE_AT; }
    if (++mr_test_tick < (uint32_t)at) return;
    const uint32_t self = R(3);
    created = 1;
    rt_log("test", "RT_TEST_RESULT: the results created under %08X", self);
    const uint32_t m = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_POINT_RESULT_MULTI, self, 0, 0);
    const uint32_t d = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_POINT_RESULT_DATE_FILE, self, 0, 0);
    const uint32_t f = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_POINT_RESULT_DATE_FILE_FREE, self, 0, 0);
    gm_set_u32(m + RM_CARD, d);
    gm_set_u32(m + RM_CARD_FREE, f);
    mr_test_obj[0] = d; mr_test_obj[1] = f; mr_test_obj[2] = m;
}
static void mr_test_walk(GM_CTX, int which) {
    const int every = mr_test_every();
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (mr_test_obj[which] != self) return;
    const mr_test_t *t = &mr_test_cls[which];
    ++mr_test_frames[which];
    if (!gm_u8(self + t->loaded)) return;
    if (t->show) gm_set_u8(self + t->loaded + 1, 1);          /* (shown: the execute runs the states) */
    if (mr_test_frames[which] % (uint32_t)every || mr_test_next[which] >= (uint32_t)t->n) return;   /* (each state once: a second Initial sets the layout's textures up twice) */
    const uint32_t sid = t->sids[mr_test_next[which]++];
    const uint32_t mgr = self + t->state;
    rt_log("test", "RT_TEST_RESULT: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=result)
   The functions that work on the object and the pointers in it alone - the empty ones, the
   states' initializes and finalizes that only show / hide panes and set the object's flags, the
   state templates' disposes, the cards' rank helpers (rd_playerOfRank, rd_placeCard,
   rd_allCounted, rf_rankOf, rf_placeCard: the players' ranks + 2016 / + 736 kept to four),
   rm_tableAt (the round + 2344 kept to three), rm_tick, rm_rankCourses - over a scratch object
   whose words are small numbers or pointers into the scratch (the low 128 KB, where a small
   number used as a pointer lands, compared and put back too); run once from mr_test_host (from
   gm_menu_multi.c's players' screen). Not here: what needs the layouts, the animations, the
   sounds, the save and the course (rm_courseScore, rm_countEntrants, rm_findScore - its two
   pointers -, the SaveError initialize), the state machines' calls. */
#define MR_SCRATCH          0x80380000u
#define MR_SCRATCH_LEN      0x2000
#define MR_S_PTR            (MR_SCRATCH + 0x1FF0)
#define MR_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define MR_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define MR_LOWMEM_LEN       0x20000
#define RD_RANK             2016        /* (dPointResultDateFile_c: player i's rank, + 60 x i, by use) */
#define RD_PLAYER_STRIDE    60
#define RF_RANK             736         /* (dPointResultDateFileFree_c: player i's rank, + 28 x i, by use) */
#define RF_PLAYER_STRIDE    28
#define RM_ROUND            2344        /* (dPointResultMulti_c: the round, 1 .., by use) */
static const gm_test_t mr_tests[] = {
    GM_TEST(fn_2_37290, 0, "p"), GM_TEST(fn_2_372D0, 0, "p"), GM_TEST(fn_2_37470, 0, ""), GM_TEST(fn_2_37DD0, 0, ""),
    GM_TEST(fn_2_37EFC, 0, ""), GM_TEST(fn_2_37F00, 0, ""), GM_TEST(fn_2_37FC0, 0, ""), GM_TEST(fn_2_37FD0, 0, ""),
    GM_TEST(fn_2_38004, 0, ""), GM_TEST(fn_2_38010, 0, ""), GM_TEST(fn_2_38020, 0, ""), GM_TEST(fn_2_382F0, 0, ""),
    GM_TEST(fn_2_38324, 0, ""), GM_TEST(fn_2_38330, 0, ""), GM_TEST(fn_2_38340, 0, ""), GM_TEST(fn_2_38480, 0, ""),
    GM_TEST(fn_2_38570, 0, ""), GM_TEST(fn_2_38580, 0, ""), GM_TEST(fn_2_38720, 0, ""), GM_TEST(fn_2_389D0, 0, ""),
    GM_TEST(fn_2_38B80, 0, ""), GM_TEST(fn_2_38DA0, 0, ""), GM_TEST(fn_2_38DB0, 0, ""), GM_TEST(fn_2_38DF0, 0, ""),
    GM_TEST(fn_2_38E00, 0, ""), GM_TEST(fn_2_390F0, 0, ""), GM_TEST(fn_2_39100, 0, ""), GM_TEST(fn_2_39110, 0, ""),
    GM_TEST(fn_2_39120, 0, ""), GM_TEST(fn_2_39190, 0, "P"), GM_TEST(fn_2_3A650, 0, "p"), GM_TEST(fn_2_3A7D0, 0, "p"),
    GM_TEST(fn_2_3A860, 0, ""), GM_TEST(fn_2_3AAE0, 0, ""), GM_TEST(fn_2_3ABCC, 0, ""), GM_TEST(fn_2_3ABD0, 0, ""),
    GM_TEST(fn_2_3ABE0, 0, ""), GM_TEST(fn_2_3AC10, 0, ""), GM_TEST(fn_2_3AC20, 0, ""), GM_TEST(fn_2_3AC30, 0, ""),
    GM_TEST(fn_2_3AC40, 0, ""), GM_TEST(fn_2_3ACB0, 0, "P"), GM_TEST(fn_2_3B7E0, 0, "i"), GM_TEST(fn_2_3BAB0, 0, ""),
    GM_TEST(fn_2_3BCA0, 0, ""), GM_TEST(fn_2_3C4F0, 0, ""), GM_TEST(fn_2_3C590, 0, ""), GM_TEST(fn_2_3C670, 0, ""),
    GM_TEST(fn_2_3C6F0, 0, ""), GM_TEST(fn_2_3C7A0, 0, ""), GM_TEST(fn_2_3C870, 0, ""), GM_TEST(fn_2_3C890, 0, ""),
    GM_TEST(fn_2_3C8F0, 0, ""), GM_TEST(fn_2_3C970, 0, ""), GM_TEST(fn_2_3CC50, 0, ""), GM_TEST(fn_2_3CE70, 0, ""),
    GM_TEST(fn_2_3CE80, 0, ""), GM_TEST(fn_2_3CEE0, 0, ""), GM_TEST(fn_2_3CEF0, 0, ""), GM_TEST(fn_2_3CF28, 0, ""),
    GM_TEST(fn_2_3CF30, 0, ""), GM_TEST(fn_2_3CF40, 0, ""), GM_TEST(fn_2_3CFA0, 0, ""), GM_TEST(fn_2_3CFB0, 0, ""),
    GM_TEST(fn_2_3CFF0, 0, ""), GM_TEST(fn_2_3D000, 0, ""), GM_TEST(fn_2_3D010, 0, ""), GM_TEST(fn_2_3D048, 0, ""),
    GM_TEST(fn_2_3D050, 0, ""), GM_TEST(fn_2_3D060, 0, ""), GM_TEST(fn_2_3D140, 0, ""), GM_TEST(fn_2_3D380, 0, ""),
    GM_TEST(fn_2_3D470, 0, ""), GM_TEST(fn_2_3D480, 0, ""), GM_TEST(fn_2_3D490, 0, ""), GM_TEST(fn_2_3D4A0, 0, ""),
    GM_TEST(fn_2_3D510, 0, "P"),
};
static void mr_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MR_SCRATCH_LEN; a += 4)
        gm_set_u32(MR_SCRATCH + a, gm_rand() % 2 ? MR_SCRATCH + (gm_rand() % MR_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    for (uint32_t i = 0; i < 4; i++) {
        gm_set_u32(MR_SCRATCH + RD_RANK + RD_PLAYER_STRIDE * i, gm_rand() % 4);
        gm_set_u32(MR_SCRATCH + RF_RANK + RF_PLAYER_STRIDE * i, gm_rand() % 4);
    }
    gm_set_u32(MR_SCRATCH + RM_ROUND, 1 + gm_rand() % 3);
}
static uint32_t mr_arg(char k) {
    if (k == 'P') return MR_S_PTR;
    if (k == 'p') return gm_rand() % 4;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void mr_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("result")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MR_SCRATCH, MR_SCRATCH_LEN, MR_LOWMEM, MR_LOWMEM_LEN };
    const gm_selftest_t t = { "result", mr_tests, (int)(sizeof mr_tests / sizeof *mr_tests), 300, r, 2, mr_randomize, mr_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
