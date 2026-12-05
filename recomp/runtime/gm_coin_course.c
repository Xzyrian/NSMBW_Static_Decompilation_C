/* gm_coin_course.c - layout classes in d_basesNP, one unit each (linked 0x80773F70-0x8077CB1F):
 * dCollectionCoin_c (COLLECTION_COIN: the Star Coin collection screen), dCollectionCoinBase_c
 * (COLLECTION_COIN_BASE), dCollectionCoinDate_c (COLLECTION_COIN_DATE), dContinue_c (CONTINUE),
 * dCourseClear_c (COURSE_CLEAR), dCourseSelectMenu_c (COURSE_SELECT_MENU: the world map's menu) and
 * dCourseTimeUp_c (COURSE_TIME_UP): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_menu-coin-course.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c; all but the coin base have a state machine
 * (their states from the StateID names the static inits register; the class names are those
 * names, the coin base's made from its profile). Not here: the StateID template copies
 * (gm_state_ids.c). No upstream source: named by the profiles, the vtables, the StateID names and
 * by use (a name whose comment starts "probably" is a reading of its calls and fields, not of every
 * branch).
 *
 * The stock menus (rt_menu.c) open neither the Star Coin screen nor the world map's menu, and no
 * input reaches the continue screen: RT_TEST_MENUS=<frames> (at the end, inert without it) opens
 * them. RT_GM_SELFTEST=coincourse tests the functions that need no layout.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define CO_SIZE             2908        /* dCollectionCoin_c */
#define CS_SIZE             628         /* dCollectionCoinBase_c */
#define CD_SIZE             652         /* dCollectionCoinDate_c */
#define CT_SIZE             740         /* dContinue_c */
#define CC_SIZE             888         /* dCourseClear_c */
#define SM_SIZE             632         /* dCourseSelectMenu_c */
#define TU_SIZE             904         /* dCourseTimeUp_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define CC_LAYOUT           112         /* m2d::EmbedLayout_c (dCourseClear_c's) */
#define CD_LAYOUT           112         /* m2d::EmbedLayout_c (dCollectionCoinDate_c's) */
#define CT_LAYOUT           112         /* m2d::EmbedLayout_c (dContinue_c's) */
#define SM_LAYOUT           112         /* m2d::EmbedLayout_c (dCourseSelectMenu_c's) */
#define TU_LAYOUT           116         /* m2d::EmbedLayout_c (dCourseTimeUp_c's) */
#define CS_LAYOUT           160         /* m2d::EmbedLayout_c (dCollectionCoinBase_c's) */
#define CO_LAYOUT           224         /* m2d::EmbedLayout_c (dCollectionCoin_c's) */
#define CD_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CT_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define SM_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CD_STATE_MGR        544         /* its dStateMgr_c */
#define CT_STATE_MGR        544         /* its dStateMgr_c */
#define SM_STATE_MGR        544         /* its dStateMgr_c */
#define CC_STATE            816         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define TU_STATE            820         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CC_STATE_MGR        840         /* its dStateMgr_c */
#define TU_STATE_MGR        844         /* its dStateMgr_c */
#define CO_STATE            1056        /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CO_STATE_MGR        1080        /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define CC_BSS_1498         0x80991498u /* (dCourseClear_c's bss, by use) */
#define CC_DATA_0F68        0x80940F68u /* (dCourseClear_c's data, by use) */
#define CC_DATA_1260        0x80941260u /* (dCourseClear_c's data, by use) */
#define CC_PROFILE          0x80940C50u /* the profile COURSE_CLEAR (its build first) and the unit's data after it */
#define CC_RO_3FD8          0x80933FD8u /* (dCourseClear_c's rodata, by use) */
#define CC_SID_DISP         0x80991528u /* dCourseClear_c StateID_Disp (sFStateID_c, its static init) */
#define CC_SID_EXITANIMEENDCHECK 0x80991568u /* dCourseClear_c StateID_ExitAnimeEndCheck (sFStateID_c, its static init) */
#define CC_SID_GOALDEMOENDWAIT 0x809915A8u /* dCourseClear_c StateID_GoalDeMoEndWait (sFStateID_c, its static init) */
#define CC_SID_ONSATGEANIMEENDCHECK 0x809914E8u /* dCourseClear_c StateID_OnSatgeAnimeEndCheck (sFStateID_c, its static init) */
#define CC_SID_ONSATGESETUP 0x809914A8u /* dCourseClear_c StateID_OnSatgeSetup (sFStateID_c, its static init) */
#define CC_STATE_FCT_VT     0x80941030u /* sFStateFct_c<dCourseClear_c>'s vtable */
#define CC_STATE_MGR_VT     0x80941000u /* dStateMgr_c<dCourseClear_c>'s vtable */
#define CC_STATE_VT         0x80941048u /* sFState_c<dCourseClear_c>'s vtable */
#define CC_VTABLE           0x80940F80u /* dCourseClear_c's vtable */
#define CC_VTABLE2          0x80940FD0u /* dCourseClear_c's second vtable (its dStateMgr_c forwarders) */
#define CD_BSS_1108         0x80991108u /* (dCollectionCoinDate_c's bss, by use) */
#define CD_DATA_0364        0x80940364u /* (dCollectionCoinDate_c's data, by use) */
#define CD_DATA_FFC0        0x8093FFC0u /* (dCollectionCoinDate_c's data, by use) */
#define CD_DATA_FFD0        0x8093FFD0u /* (dCollectionCoinDate_c's data, by use) */
#define CD_RO_3DC8          0x80933DC8u /* (dCollectionCoinDate_c's rodata, by use) */
#define CD_SID_EXIT         0x809911A8u /* dCollectionCoinDate_c StateID_Exit (sFStateID_c, its static init) */
#define CD_SID_NOWDISP      0x80991168u /* dCollectionCoinDate_c StateID_NowDisp (sFStateID_c, its static init) */
#define CD_SID_ONSTAGESETUP 0x80991128u /* dCollectionCoinDate_c StateID_OnStageSetup (sFStateID_c, its static init) */
#define CD_STATE_FCT_VT     0x809401D0u /* sFStateFct_c<dCollectionCoinDate_c>'s vtable */
#define CD_STATE_MGR_VT     0x809401A0u /* dStateMgr_c<dCollectionCoinDate_c>'s vtable */
#define CD_STATE_VT         0x809401E8u /* sFState_c<dCollectionCoinDate_c>'s vtable */
#define CD_VTABLE           0x80940120u /* dCollectionCoinDate_c's vtable */
#define CD_VTABLE2          0x80940170u /* dCollectionCoinDate_c's second vtable (its dStateMgr_c forwarders) */
#define CO_BSS_0F38         0x80990F38u /* (dCollectionCoin_c's bss, by use) */
#define CO_DATA_F7E8        0x8093F7E8u /* (dCollectionCoin_c's data, by use) */
#define CO_DATA_F7F8        0x8093F7F8u /* (dCollectionCoin_c's data, by use) */
#define CO_DATA_F828        0x8093F828u /* (dCollectionCoin_c's data, by use) */
#define CO_DATA_F864        0x8093F864u /* (dCollectionCoin_c's data, by use) */
#define CO_DATA_FE00        0x8093FE00u /* (dCollectionCoin_c's data, by use) */
#define CO_RO_3D78          0x80933D78u /* (dCollectionCoin_c's rodata, by use) */
#define CO_RO_3D88          0x80933D88u /* (dCollectionCoin_c's rodata, by use) */
#define CO_RO_3DA0          0x80933DA0u /* (dCollectionCoin_c's rodata, by use) */
#define CO_SID_EXITANIMEENDWAIT 0x809910D8u /* dCollectionCoin_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define CO_SID_INITIAL      0x80990F58u /* dCollectionCoin_c StateID_Initial (sFStateID_c, its static init) */
#define CO_SID_KEYWAIT      0x80991018u /* dCollectionCoin_c StateID_KeyWait (sFStateID_c, its static init) */
#define CO_SID_ONSTAGESETUP 0x80990F98u /* dCollectionCoin_c StateID_OnStageSetup (sFStateID_c, its static init) */
#define CO_SID_OPENANIMEENDWAIT 0x80990FD8u /* dCollectionCoin_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define CO_SID_WORLDCHANGEENDWAIT 0x80991098u /* dCollectionCoin_c StateID_WorldChangeEndWait (sFStateID_c, its static init) */
#define CO_SID_WORLDCHANGEWAIT 0x80991058u /* dCollectionCoin_c StateID_WorldChangeWait (sFStateID_c, its static init) */
#define CO_STATE_FCT_VT     0x8093FB30u /* sFStateFct_c<dCollectionCoin_c>'s vtable */
#define CO_STATE_MGR_VT     0x8093FB00u /* dStateMgr_c<dCollectionCoin_c>'s vtable */
#define CO_STATE_VT         0x8093FB48u /* sFState_c<dCollectionCoin_c>'s vtable */
#define CO_VTABLE           0x8093FA80u /* dCollectionCoin_c's vtable */
#define CO_VTABLE2          0x8093FAD0u /* dCollectionCoin_c's second vtable (its dStateMgr_c forwarders) */
#define CS_DATA_FF18        0x8093FF18u /* (dCollectionCoinBase_c's data, by use) */
#define CS_DATA_FF4C        0x8093FF4Cu /* (dCollectionCoinBase_c's data, by use) */
#define CS_VTABLE           0x8093FF70u /* dCollectionCoinBase_c's vtable */
#define CT_BSS_11D8         0x809911D8u /* (dContinue_c's bss, by use) */
#define CT_DATA_076C        0x8094076Cu /* (dContinue_c's data, by use) */
#define CT_DATA_0C18        0x80940C18u /* (dContinue_c's data, by use) */
#define CT_PROFILE          0x80940398u /* the profile CONTINUE (its build first) and the unit's data after it */
#define CT_RO_3EB0          0x80933EB0u /* (dContinue_c's rodata, by use) */
#define CT_RO_3ED0          0x80933ED0u /* (dContinue_c's rodata, by use) */
#define CT_RO_3EF0          0x80933EF0u /* (dContinue_c's rodata, by use) */
#define CT_RO_3F10          0x80933F10u /* (dContinue_c's rodata, by use) */
#define CT_RO_3F50          0x80933F50u /* (dContinue_c's rodata, by use) */
#define CT_RO_3F68          0x80933F68u /* (dContinue_c's rodata, by use) */
#define CT_RO_3F78          0x80933F78u /* (dContinue_c's rodata, by use) */
#define CT_RO_3F88          0x80933F88u /* (dContinue_c's rodata, by use) */
#define CT_SID_BLACKEXITANIMEENDWAIT 0x80991468u /* dContinue_c StateID_BlackExitAnimeEndWait (sFStateID_c, its static init) */
#define CT_SID_BLACKINANIMEENDWAIT 0x80991228u /* dContinue_c StateID_BlackInAnimeEndWait (sFStateID_c, its static init) */
#define CT_SID_COLORRECOVER 0x809913A8u /* dContinue_c StateID_ColorRecover (sFStateID_c, its static init) */
#define CT_SID_CONTINUECOUNTUP 0x809912E8u /* dContinue_c StateID_ContinueCountUp (sFStateID_c, its static init) */
#define CT_SID_CONTINUECOUNTUPWAIT 0x809912A8u /* dContinue_c StateID_ContinueCountUpWait (sFStateID_c, its static init) */
#define CT_SID_ENDWAIT      0x809913E8u /* dContinue_c StateID_EndWait (sFStateID_c, its static init) */
#define CT_SID_EXITANIMEENDWAIT 0x80991428u /* dContinue_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define CT_SID_OPENANIMEENDWAIT 0x80991268u /* dContinue_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define CT_SID_RESTCOUNTUP  0x80991368u /* dContinue_c StateID_RestCountUp (sFStateID_c, its static init) */
#define CT_SID_RESTCOUNTUPWAIT 0x80991328u /* dContinue_c StateID_RestCountUpWait (sFStateID_c, its static init) */
#define CT_SID_STARTWAIT    0x809911E8u /* dContinue_c StateID_StartWait (sFStateID_c, its static init) */
#define CT_STATE_FCT_VT     0x80940830u /* sFStateFct_c<dContinue_c>'s vtable */
#define CT_STATE_MGR_VT     0x80940800u /* dStateMgr_c<dContinue_c>'s vtable */
#define CT_STATE_VT         0x80940848u /* sFState_c<dContinue_c>'s vtable */
#define CT_VTABLE           0x80940780u /* dContinue_c's vtable */
#define CT_VTABLE2          0x809407D0u /* dContinue_c's second vtable (its dStateMgr_c forwarders) */
#define FN_CD_DESTROYFORCELIST 0x80777510u /* cd_destroyForceList (a function pointer) */
#define FN_CO_DESTROYFORCELIST 0x80776040u /* co_destroyForceList (a function pointer) */
#define FN_CO_FORCEINCOURSELIST_DTOR 0x80776060u /* co_ForceInCourseList_dtor (a function pointer) */
#define FN_SM_DESTROYFORCELIST 0x8077BA30u /* sm_destroyForceList (a function pointer) */
#define F_0                 0x80933DA8u /* 0f */
#define F_0_3DC0            0x80933DC0u /* 0f */
#define F_0_3DC8            0x80933DC8u /* 0f */
#define F_0_3F60            0x80933F60u /* 0f */
#define F_0_3FE4            0x80933FE4u /* 0f */
#define F_0_4084            0x80934084u /* 0f */
#define F_300               0x80933DCCu /* 300f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define NOW_SCENE           0x80428732u /* u16 dScene_c::m_nowScene */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_REST             0x80354E90u /* daPyMng_c::mRest[4] */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SM_BSS_15D8         0x809915D8u /* (dCourseSelectMenu_c's bss, by use) */
#define SM_DATA_1298        0x80941298u /* (dCourseSelectMenu_c's data, by use) */
#define SM_DATA_12A8        0x809412A8u /* (dCourseSelectMenu_c's data, by use) */
#define SM_DATA_1938        0x80941938u /* (dCourseSelectMenu_c's data, by use) */
#define SM_RO_3FE8          0x80933FE8u /* (dCourseSelectMenu_c's rodata, by use) */
#define SM_RO_4034          0x80934034u /* (dCourseSelectMenu_c's rodata, by use) */
#define SM_RO_4050          0x80934050u /* (dCourseSelectMenu_c's rodata, by use) */
#define SM_SID_BUTTONCHANGEANIMEENDWAIT 0x80991678u /* dCourseSelectMenu_c StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define SM_SID_CLOUSEANIMEENDWAIT 0x80991738u /* dCourseSelectMenu_c StateID_ClouseAnimeEndWait (sFStateID_c, its static init) */
#define SM_SID_INITWAIT     0x809915F8u /* dCourseSelectMenu_c StateID_InitWait (sFStateID_c, its static init) */
#define SM_SID_OPENANIMEENDWAIT 0x80991638u /* dCourseSelectMenu_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define SM_SID_PAUSEDISP    0x809916B8u /* dCourseSelectMenu_c StateID_PauseDisp (sFStateID_c, its static init) */
#define SM_STATE_FCT_VT     0x80941698u /* sFStateFct_c<dCourseSelectMenu_c>'s vtable */
#define SM_STATE_MGR_VT     0x80941668u /* dStateMgr_c<dCourseSelectMenu_c>'s vtable */
#define SM_STATE_VT         0x809416B0u /* sFState_c<dCourseSelectMenu_c>'s vtable */
#define SM_VTABLE           0x809415E8u /* dCourseSelectMenu_c's vtable */
#define SM_VTABLE2          0x80941638u /* dCourseSelectMenu_c's second vtable (its dStateMgr_c forwarders) */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define TU_BSS_1768         0x80991768u /* (dCourseTimeUp_c's bss, by use) */
#define TU_DATA_1A50        0x80941A50u /* (dCourseTimeUp_c's data, by use) */
#define TU_DATA_1CF4        0x80941CF4u /* (dCourseTimeUp_c's data, by use) */
#define TU_PROFILE          0x80941970u /* the profile COURSE_TIME_UP (its build first) and the unit's data after it */
#define TU_RO_4078          0x80934078u /* (dCourseTimeUp_c's rodata, by use) */
#define TU_SID_DISPENDWAIT  0x809917F8u /* dCourseTimeUp_c StateID_DispEndWait (sFStateID_c, its static init) */
#define TU_SID_DISPWAIT     0x80991778u /* dCourseTimeUp_c StateID_DispWait (sFStateID_c, its static init) */
#define TU_SID_EXITANIMEENDWAIT 0x80991838u /* dCourseTimeUp_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define TU_SID_OPENANIMEENDWAIT 0x809917B8u /* dCourseTimeUp_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define TU_STATE_FCT_VT     0x80941B10u /* sFStateFct_c<dCourseTimeUp_c>'s vtable */
#define TU_STATE_MGR_VT     0x80941AE0u /* dStateMgr_c<dCourseTimeUp_c>'s vtable */
#define TU_STATE_VT         0x80941B28u /* sFState_c<dCourseTimeUp_c>'s vtable */
#define TU_VTABLE           0x80941A60u /* dCourseTimeUp_c's vtable */
#define TU_VTABLE2          0x80941AB0u /* dCourseTimeUp_c's second vtable (its dStateMgr_c forwarders) */

/* 0x80773F70: the profile's build (COLLECTION_COIN): new dCollectionCoin_c */
static void co_build(GM_CTX) {
    I2_FN(0x80773F70u);
    R(3) = 2908;
    BL(0x80773F84u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80773F90u, hle_fn_2_67F0);
    }
}

/* 0x80773FA0: dCollectionCoin_c::dCollectionCoin_c (by use: the build's constructor, the vtable 0x8093FA80) */
static void co_ctor(GM_CTX) {
    I2_FN(0x80773FA0u);
    NV_R(30, R(3));
    BL(0x80773FBCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + CO_LAYOUT;
    R(4) = CO_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80773FD0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30) + 632;
    BL(0x80773FD8u, fn_80006AA0);
    R(3) = R(30) + 844;
    BL(0x80773FE0u, fn_80006AA0);
    R(3) = CO_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CO_STATE_FCT_VT;
    R(7) = CO_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CO_STATE, R(3));
    R(5) = R(30) + 1064;
    R(4) = R(30) + 1060;
    R(3) = R(30) + CO_STATE_MGR;
    gm_set_u32(R(30) + 1060, R(9));
    R(6) = CO_SID_INITIAL;
    gm_set_u32(R(30) + 1064, R(8));
    gm_set_u32(R(30) + 1068, R(7));
    gm_set_u32(R(30) + 1072, R(30));
    gm_set_u32(R(30) + 1076, R(31));
    BL(0x80774034u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 2892, (uint8_t)R(31));
    R(3) = CO_VTABLE2;
    gm_set_u32(R(30) + CO_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 2895, (uint8_t)R(31));
    gm_set_u8(R(30) + 2896, (uint8_t)R(31));
    gm_set_u32(R(30) + 116, R(31));
    gm_set_u32(R(30) + 120, R(31));
    gm_set_u32(R(30) + 124, R(31));
    gm_set_u32(R(30) + 128, R(31));
    gm_set_u32(R(30) + 132, R(31));
    gm_set_u32(R(30) + 136, R(31));
    gm_set_u32(R(30) + 140, R(31));
    gm_set_u32(R(30) + 144, R(31));
    gm_set_u32(R(30) + 148, R(31));
    gm_set_u32(R(30) + 152, R(31));
    gm_set_u32(R(30) + 156, R(31));
    gm_set_u32(R(30) + 160, R(31));
    gm_set_u32(R(30) + 164, R(31));
    gm_set_u32(R(30) + 168, R(31));
    gm_set_u32(R(30) + 172, R(31));
    gm_set_u32(R(30) + 176, R(31));
    gm_set_u32(R(30) + 180, R(31));
    gm_set_u32(R(30) + 184, R(31));
    gm_set_u32(R(30) + 188, R(31));
    gm_set_u32(R(30) + 192, R(31));
    gm_set_u32(R(30) + 196, R(31));
    gm_set_u32(R(30) + 200, R(31));
    gm_set_u32(R(30) + 204, R(31));
    gm_set_u32(R(30) + 208, R(31));
    gm_set_u32(R(30) + 212, R(31));
    gm_set_u32(R(30) + 216, R(31));
}

/* 0x807740D0: sFState_c<dCollectionCoin_c>'s destructor (this, flags; vtable 0x8093FB48) (by use) */
static void co_state_dtor(GM_CTX) {
    I2_FN(0x807740D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807740F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80774110: sFStateFct_c<dCollectionCoin_c>'s destructor (this, flags; vtable 0x8093FB30) (by use) */
static void co_stateFct_dtor(GM_CTX) {
    I2_FN(0x80774110u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80774138u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80774150: dStateMgr_c<dCollectionCoin_c>'s destructor (this, flags; vtable 0x8093FB00) (by use) */
static void co_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80774150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80774184u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80774194u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807741B0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void co_sw_dtor(GM_CTX) {
    I2_FN(0x807741B0u);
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
            BL(0x807741E8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807741F8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80774220: dCollectionCoin_c::dtor (vtable 0x8093FA80 + 0x48) */
static void co_dtor(GM_CTX) {
    I2_FN(0x80774220u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x420u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80774260u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + 844;
    R(4) = -1;
    BL(0x8077426Cu, fn_80006AF0);
    R(3) = R(30) + 632;
    R(4) = -1;
    BL(0x80774278u, fn_80006AF0);
    R(3) = R(30) + CO_LAYOUT;
    R(4) = -1;
    BL(0x80774284u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80774290u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807742A0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807742C0: dCollectionCoin_c::create (vtable 0x8093FA80 + 0x8) */
static void co_create(GM_CTX) {
    I2_FN(0x807742C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2892);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 116);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 120);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 3;
    R(4) = R(31);
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(4) + 124);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 128);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 132);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 136);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 140);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 144);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 148);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 152);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(4) = R(4) + 32;
        R(5) = R(5) + 7;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(3) + 2895);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 632;
        R(4) = CO_DATA_F828;
        BL(0x807743E8u, fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(31) + 116);
        R(4) = R(31) + 632;
        R(0) = 1;
        gm_set_u32(R(3) + 292, R(4));
        R(3) = gm_u32(R(31) + 120);
        gm_set_u32(R(3) + 292, R(4));
        gm_set_u8(R(31) + 2895, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 2896);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 844;
        R(4) = CO_DATA_F864;
        BL(0x80774430u, fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(31) + 124);
        R(4) = R(31) + 844;
        R(0) = 1;
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 128);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 132);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 136);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 140);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 144);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 148);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 152);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 156);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 160);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 164);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 168);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 172);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 176);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 180);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 184);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 188);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 192);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 196);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 200);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 204);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 208);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 212);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 216);
        gm_set_u32(R(3) + 244, R(4));
        gm_set_u8(R(31) + 2896, (uint8_t)R(0));
    }
    R(3) = gm_u32(R(31) + 220);
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    BL(0x8077452Cu, hle_fn_2_6DD0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 1116);
    R(5) = 4;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 236, (uint8_t)R(5));
    gm_set_u8(R(31) + 2892, (uint8_t)R(4));
    gm_set_u8(R(31) + 2893, (uint8_t)R(4));
    gm_set_u32(R(31) + 2880, R(0));
}

/* 0x80774580: the layout: its archive, animations, groups, panes, language strings (EmbedLayout_c) (by use) */
static void co_initLayout(GM_CTX) {
    I2_FN(0x80774580u);
    R(5) = 0;
    NV_R(31, CO_DATA_F7E8);
    NV_R(30, R(3));
    R(4) = R(31) + 584;
    R(3) = R(3) + CO_LAYOUT;
    BL(0x807745B0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 232);
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 628;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807745DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 344;
        R(5) = 4;
        BL(0x807745ECu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 400;
        R(6) = 6;
        R(5) = CO_RO_3D88;
        BL(0x80774604u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CO_LAYOUT;
        BL(0x8077460Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 1116, R(3));
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 496;
        R(5) = R(30) + 1120;
        R(6) = 5;
        BL(0x80774624u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 544;
        R(6) = 2;
        R(5) = CO_RO_3DA0;
        R(7) = 2;
        BL(0x80774640u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + CO_LAYOUT;
        R(4) = R(31) + 576;
        R(5) = R(30) + 1140;
        R(6) = 2;
        BL(0x80774654u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x80774670: dCollectionCoin_c::preExecute (vtable 0x8093FA80 + 0x24) */
static void co_preExecute(GM_CTX) {
    I2_FN(0x80774670u);
    BL(0x80774680u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x80774698u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807746B0: dCollectionCoin_c::execute (vtable 0x8093FA80 + 0x20) */
static void co_execute(GM_CTX) {
    I2_FN(0x807746B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2892);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2893);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 1056; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807746ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + CO_LAYOUT;
            BL(0x807746F4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 232);
            R(3) = R(31) + CO_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80774708u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80774710u, hle_fn_2_7030);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80774730: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x60) */
static void co_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80774740: dCollectionCoin_c::draw (vtable 0x8093FA80 + 0x2C) */
static void co_draw(GM_CTX) {
    I2_FN(0x80774740u);
    R(0) = gm_u8(R(3) + 2892);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2893);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 224;
            BL(0x8077476Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80774780: dCollectionCoin_c::doDelete (vtable 0x8093FA80 + 0x14) */
static void co_doDelete(GM_CTX) {
    I2_FN(0x80774780u);
    NV_R(31, R(3));
    R(3) = R(3) + 632;
    BL(0x8077479Cu, fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + 844;
    BL(0x807747B4u, fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + CO_LAYOUT;
    BL(0x807747CCu, hle_free__Q23m2d13EmbedLayout_cFv);
}

/* 0x807747E0: probably each frame (execute): the two coin rows' panes placed from the layout's (+ 1120, + 1132) matrices (by use) */
static void co_calcPanes(GM_CTX) {
    I2_FN(0x807747E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(6) = gm_u32(R(3) + 1132);
    R(5) = 0x80930000u;
    R(4) = 2;
    NV_R(30, R(3));
    R(0) = gm_u8(R(6) + 184);
    LFS(2, F_0);
    ctx->ctr = R(4);
    for (;;) {
        R(5) = gm_u32(R(30) + 1120);
        NV_R(29, gm_u32(R(30) + 116));
        R(4) = gm_u32(R(5) + 144);
        gm_set_u32(sp + 92, R(4));
        R(4) = gm_u32(R(5) + 160);
        gm_set_u32(sp + 108, R(4));
        NV_R(28, gm_u32(R(5) + 132));
        NV_R(27, gm_u32(R(5) + 136));
        R(12) = gm_u32(R(5) + 140);
        R(11) = gm_u32(R(5) + 148);
        R(10) = gm_u32(R(5) + 152);
        R(9) = gm_u32(R(5) + 156);
        R(8) = gm_u32(R(5) + 164);
        R(7) = gm_u32(R(5) + 168);
        R(6) = gm_u32(R(5) + 172);
        R(5) = gm_u32(R(5) + 176);
        LFS(4, sp + 92);
        R(4) = gm_u32(R(29) + 568);
        LFS(3, sp + 108);
        STFS(R(4) + 44, 4);
        STFS(R(4) + 48, 3);
        gm_set_u32(sp + 80, R(28));
        gm_set_u32(sp + 100, R(10));
        LFS(1, sp + 80);
        STFS(R(4) + 52, 2);
        LFS(0, sp + 100);
        STFS(R(4) + 68, 1);
        STFS(R(4) + 72, 0);
        R(4) = gm_u32(R(30) + 116);
        NV_R(30, R(30) + 4);
        gm_set_u32(sp + 84, R(27));
        R(4) = gm_u32(R(4) + 572);
        gm_set_u32(sp + 88, R(12));
        gm_set_u32(sp + 96, R(11));
        gm_set_u32(sp + 104, R(9));
        gm_set_u32(sp + 112, R(8));
        gm_set_u32(sp + 116, R(7));
        gm_set_u32(sp + 120, R(6));
        gm_set_u32(sp + 124, R(5));
        STFS(sp + 16, 4);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        gm_set_u8(R(4) + 184, (uint8_t)R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    NV_R(27, gm_u32(R(3) + 1136));
    R(5) = 0x80930000u;
    R(4) = gm_u32(R(3) + 220);
    R(6) = gm_u32(R(27) + 144);
    gm_set_u32(sp + 44, R(6));
    NV_R(28, gm_u32(R(27) + 132));
    NV_R(29, gm_u32(R(27) + 136));
    NV_R(30, gm_u32(R(27) + 140));
    NV_R(31, gm_u32(R(27) + 148));
    R(12) = gm_u32(R(27) + 152);
    R(11) = gm_u32(R(27) + 156);
    R(10) = gm_u32(R(27) + 160);
    R(9) = gm_u32(R(27) + 164);
    R(8) = gm_u32(R(27) + 168);
    R(7) = gm_u32(R(27) + 172);
    R(6) = gm_u32(R(27) + 176);
    gm_set_u32(sp + 60, R(10));
    LFS(4, sp + 44);
    R(4) = gm_u32(R(4) + 580);
    LFS(3, sp + 60);
    STFS(R(4) + 44, 4);
    LFS(2, F_0);
    STFS(R(4) + 48, 3);
    gm_set_u32(sp + 32, R(28));
    gm_set_u32(sp + 52, R(12));
    LFS(1, sp + 32);
    STFS(R(4) + 52, 2);
    LFS(0, sp + 52);
    STFS(R(4) + 68, 1);
    STFS(R(4) + 72, 0);
    R(3) = gm_u32(R(3) + 220);
    gm_set_u32(sp + 56, R(11));
    R(11) = sp + 160;
    R(3) = gm_u32(R(3) + 592);
    gm_set_u32(sp + 36, R(29));
    gm_set_u8(R(3) + 184, (uint8_t)R(0));
    gm_set_u32(sp + 40, R(30));
    gm_set_u32(sp + 48, R(31));
    gm_set_u32(sp + 64, R(9));
    gm_set_u32(sp + 68, R(8));
    gm_set_u32(sp + 72, R(7));
    gm_set_u32(sp + 76, R(6));
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x807749A0: the worlds open in the save (dSaveMng_c, fn_800CE350 flag 1): a byte each (+ 2897 ..), the count (+ 2888) (by use) */
static void co_readWorlds(GM_CTX) {
    I2_FN(0x807749A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(27, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x807749C8u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, 0);
    gm_set_u32(R(27) + 2888, R(30));
    NV_R(29, R(3));
    NV_R(28, 0);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(29);
        R(4) = R(28);
        R(5) = 1;
        BL(0x807749ECu, hle_fn_800CE350);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27) + R(28);
            gm_set_u8(R(3) + 2897, (uint8_t)R(31));
            R(3) = gm_u32(R(27) + 2888);
            R(0) = R(3) + 1;
            gm_set_u32(R(27) + 2888, R(0));
        } else {
            R(3) = R(27) + R(28);
            gm_set_u8(R(3) + 2897, (uint8_t)R(30));
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 9) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80774A40: the previous open world (+ 2884 down to the next with + 2897 set): its turn animations (1, 2) (by use) */
static void co_prevWorld(GM_CTX) {
    I2_FN(0x80774A40u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2884);
    for (;;) {
        { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
        CR0(ctx, R(5));
        if (!CR_BIT(ctx, 0)) {
            R(4) = R(3) + R(5);
            R(0) = gm_u8(R(4) + 2897);
            if (CMPS(R(0), 0) == 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(5), 0) >= 0) {
            gm_set_u32(R(3) + 2884, R(5));
            R(4) = 1;
            R(5) = 0;
            R(3) = R(3) + 224;
            BL(0x80774A8Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = R(31) + CO_LAYOUT;
            R(4) = 2;
            R(5) = 0;
            BL(0x80774A9Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(0) = 1;
            R(3) = 0;
            gm_set_u8(R(31) + 2894, (uint8_t)R(3));
            R(3) = R(31) + CO_STATE;
            gm_set_u32(R(31) + 2876, R(0));
            R(4) = CO_SID_WORLDCHANGEWAIT;
            gm_set_u32(R(31) + 2880, R(0));
            R(12) = gm_u32(R(31) + CO_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80774ACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        return;
    }
}

/* 0x80774AE0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x68) */
static void co_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80774AF0: probably the next open world (+ 2884 up): its turn animations (by use) */
static void co_nextWorld(GM_CTX) {
    I2_FN(0x80774AF0u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2884);
    for (;;) {
        R(5) = R(5) + 1;
        if (CMPS(R(5), 9) < 0) {
            R(4) = R(3) + R(5);
            R(0) = gm_u8(R(4) + 2897);
            if (CMPS(R(0), 0) == 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(5), 9) < 0) {
            gm_set_u32(R(3) + 2884, R(5));
            R(4) = 3;
            R(5) = 0;
            R(3) = R(3) + 224;
            BL(0x80774B40u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = R(31) + CO_LAYOUT;
            R(4) = 4;
            R(5) = 0;
            BL(0x80774B50u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(0) = 2;
            R(3) = 1;
            gm_set_u8(R(31) + 2894, (uint8_t)R(3));
            R(3) = R(31) + CO_STATE;
            gm_set_u32(R(31) + 2876, R(0));
            R(4) = CO_SID_WORLDCHANGEWAIT;
            gm_set_u32(R(31) + 2880, R(0));
            R(12) = gm_u32(R(31) + CO_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80774B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        return;
    }
}

/* 0x80774BA0: the world's title message into the text box (dMessage_c::getMesRes, WriteBMGToTextBox; dInfo_c + 948 .. the world number) (by use) */
static void co_writeWorldTitle(GM_CTX) {
    I2_FN(0x80774BA0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(INFO_P));
    BL(0x80774BC8u, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(29) + 2884);
    R(4) = 0;
    NV_R(30, R(3));
    R(0) = R(29) + 272;
    gm_set_u32(R(31) + 968, R(4));
    R(3) = R(5) + 1;
    R(4) = R(30);
    R(5) = 2;
    gm_set_u32(R(31) + 948, R(3));
    R(6) = 60;
    R(7) = 0;
    R(3) = gm_u32(R(29) + 1128);
    gm_set_u32(R(31) + 988, R(3));
    gm_set_u32(R(31) + 992, R(0));
    R(3) = gm_u32(R(29) + 1140);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80774C0Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(29) + 1144);
    R(4) = R(30);
    R(5) = 2;
    R(6) = 60;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80774C28u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x80774C50: (this, i): the same into the text box i (+ 1140 + 4i) (by use) */
static void co_writeWorldTitleIn(GM_CTX) {
    I2_FN(0x80774C50u);
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(INFO_P));
    BL(0x80774C7Cu, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(29) + 2884);
    R(4) = R(3);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(8) = R(29) + 272;
    R(3) = R(5) + 1;
    gm_set_u32(R(31) + 948, R(3));
    R(3) = R(29) + R(0);
    R(5) = 2;
    R(0) = gm_u32(R(29) + 1128);
    R(6) = 60;
    gm_set_u32(R(31) + 988, R(0));
    R(7) = 0;
    gm_set_u32(R(31) + 992, R(8));
    R(3) = gm_u32(R(3) + 1140);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80774CBCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x80774CE0: (this, i, world, course): the child i (+ 124 + 4i)'s flags (+ 649 1, + 650 0, + 651 1) and its three words + 636 .. + 644 from the table + 1148 (192 bytes a world, 16 a course) (by use) */
static void co_setCoinPanes(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = 1;
    R(8) = R(3) + R(0);
    R(7) = 0;
    R(9) = gm_u32(R(8) + 124);
    R(0) = ((int32_t)R(5) * 192);
    R(5) = rotl32(R(6), 4) & 0xFFFFFFF0u;
    gm_set_u8(R(9) + 649, (uint8_t)R(4));
    R(0) = R(3) + R(0);
    gm_set_u8(R(9) + 651, (uint8_t)R(4));
    R(4) = R(0) + R(5);
    gm_set_u8(R(9) + 650, (uint8_t)R(7));
    R(3) = gm_u32(R(8) + 124);
    R(0) = gm_u32(R(4) + 1148);
    gm_set_u32(R(3) + 636, R(0));
    R(3) = gm_u32(R(8) + 124);
    R(0) = gm_u32(R(4) + 1152);
    gm_set_u32(R(3) + 640, R(0));
    R(3) = gm_u32(R(8) + 124);
    R(0) = gm_u32(R(4) + 1156);
    gm_set_u32(R(3) + 644, R(0));
}

/* 0x80774D40: dCollectionCoin_c::initializeState_Initial (its StateID's, sinit) */
static void co_initializeState_Initial(GM_CTX) {
    I2_FN(0x80774D40u);
    R(4) = 1;
    R(5) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + CO_LAYOUT;
    BL(0x80774D68u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + CO_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x80774D78u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + CO_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80774D88u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = gm_u32(R(30) + 1116);
    R(0) = 1;
    NV_R(31, 0);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    R(3) = R(3) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(3) = gm_u32(R(30) + 116);
    gm_set_u8(R(3) + 625, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 120);
    gm_set_u8(R(3) + 625, (uint8_t)R(0));
    for (;;) {
        R(5) = gm_u32(R(30) + 2884);
        R(3) = R(30);
        R(4) = R(31);
        R(6) = R(31);
        BL(0x80774DC8u, hle_fn_2_7530);
        R(5) = gm_u32(R(30) + 2884);
        R(3) = R(30);
        R(6) = R(31);
        R(4) = R(31) + 12;
        BL(0x80774DDCu, hle_fn_2_7530);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 11) > 0) break;
        GM_LOOP();
    }
}

/* 0x80774E00: dCollectionCoin_c::executeState_Initial (its StateID's, sinit) */
static void co_executeState_Initial(GM_CTX) {
    I2_FN(0x80774E00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80774E28u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(25, R(3));
    NV_R(27, R(31));
    NV_R(24, 0);
    NV_R(29, 1);
    NV_R(28, 0);
    NV_R(30, -1);
    for (;;) {
        NV_R(26, R(27));
        NV_R(23, 0);
        for (;;) {
            R(3) = R(24);
            R(4) = R(23);
            BL(0x80774E54u, fn_800B4F40);
            gm_set_u32(R(26) + 1148, R(24));
            cr_cmp_s(ctx, 0, (int32_t)R(3), 42);
            NV_R(22, R(3));
            gm_set_u32(R(26) + 1152, R(3));
            int skip_1 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(26) + 1148);
                R(4) = R(22);
                R(5) = 2;
                BL(0x80774E78u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u32(R(26) + 1156, R(28));
                    NV_R(21, 0);
                    for (;;) {
                        R(3) = R(25);
                        R(4) = R(24);
                        R(5) = R(22);
                        R(6) = R(21);
                        BL(0x80774E9Cu, hle_fn_800CE210);
                        R(0) = R(3) & 0xFFu;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(26) + 1156);
                            { uint32_t s_ = R(21) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                            R(0) = R(3) | R(0);
                            gm_set_u32(R(26) + 1156, R(0));
                        }
                        NV_R(21, R(21) + 1);
                        if (CMPU(R(21), 0x3u) >= 0) break;
                        GM_LOOP();
                    }
                    skip_1 = 1;
                }
            }
            if (!skip_1) {
                gm_set_u32(R(26) + 1156, R(30));
            }
            NV_R(23, R(23) + 1);
            NV_R(26, R(26) + 16);
            if (CMPS(R(23), 12) >= 0) break;
            GM_LOOP();
        }
        NV_R(24, R(24) + 1);
        NV_R(27, R(27) + 192);
        if (CMPS(R(24), 8) > 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    R(5) = 0;
    R(6) = 0;
    R(0) = 2;
    for (;;) {
        R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(10) = gm_u32(R(3) + 116);
            R(11) = R(31) + R(7);
            R(9) = R(5) + 1;
            R(11) = gm_u32(R(11) + 124);
            R(10) = R(10) + R(4);
            R(8) = R(5) + 2;
            gm_set_u32(R(10) + 112, R(11));
            R(11) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
            R(8) = R(5) + 3;
            R(12) = gm_u32(R(3) + 116);
            NV_R(30, R(31) + R(9));
            R(10) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(9) = R(5) + 4;
            R(8) = R(12) + R(4);
            R(12) = gm_u32(R(30) + 124);
            gm_set_u32(R(8) + 116, R(12));
            R(8) = R(5) + 5;
            R(11) = R(31) + R(11);
            R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
            R(12) = gm_u32(R(3) + 116);
            R(8) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            NV_R(30, gm_u32(R(11) + 124));
            R(11) = R(31) + R(10);
            R(12) = R(12) + R(4);
            R(10) = R(31) + R(9);
            gm_set_u32(R(12) + 120, R(30));
            R(9) = R(31) + R(8);
            R(5) = R(5) + 6;
            R(7) = R(7) + 24;
            R(8) = gm_u32(R(3) + 116);
            R(11) = gm_u32(R(11) + 124);
            R(8) = R(8) + R(4);
            gm_set_u32(R(8) + 124, R(11));
            R(8) = gm_u32(R(3) + 116);
            R(10) = gm_u32(R(10) + 124);
            R(8) = R(8) + R(4);
            gm_set_u32(R(8) + 128, R(10));
            R(8) = gm_u32(R(3) + 116);
            R(9) = gm_u32(R(9) + 124);
            R(8) = R(8) + R(4);
            R(4) = R(4) + 24;
            gm_set_u32(R(8) + 132, R(9));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(6) = R(6) + 1;
        R(3) = R(3) + 4;
        if (CMPS(R(6), 2) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(31) + CO_STATE);
    R(3) = R(31) + CO_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CO_SID_ONSTAGESETUP;
    ctx->ctr = R(12);
    { ctx->lr = 0x80774FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
}

/* 0x80775000: dCollectionCoin_c::finalizeState_Initial (its StateID's, sinit) */
static void co_finalizeState_Initial(GM_CTX) {
    R(6) = gm_u32(R(3) + 1116);
    R(5) = 0;
    R(0) = 1;
    R(4) = gm_u8(R(6) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(4));
    R(4) = gm_u32(R(3) + 116);
    gm_set_u8(R(4) + 625, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 625, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 124);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 128);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 132);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 136);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 140);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 144);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 148);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 152);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 156);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 160);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 164);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 168);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 172);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 176);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 180);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 184);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 188);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 192);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 196);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 200);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 204);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 208);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 212);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 216);
    gm_set_u8(R(4) + 650, (uint8_t)R(0));
}

/* 0x807750F0: dCollectionCoin_c::initializeState_OnStageSetup (its StateID's, sinit) */
static void co_initializeState_OnStageSetup(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2893, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1116);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80775110: dCollectionCoin_c::executeState_OnStageSetup (its StateID's, sinit) */
static void co_executeState_OnStageSetup(GM_CTX) {
    I2_FN(0x80775110u);
    NV_R(30, R(3));
    BL(0x8077512Cu, hle_fn_2_71F0);
    R(3) = R(30);
    BL(0x80775134u, hle_fn_2_73F0);
    R(4) = gm_u32(R(30) + 1116);
    R(0) = 1;
    NV_R(31, 0);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    R(3) = R(3) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(3) = gm_u32(R(30) + 116);
    gm_set_u8(R(3) + 625, (uint8_t)R(0));
    for (;;) {
        R(5) = gm_u32(R(30) + 2884);
        R(3) = R(30);
        R(4) = R(31);
        R(6) = R(31);
        BL(0x8077516Cu, hle_fn_2_7530);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 11) > 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + CO_LAYOUT;
    BL(0x80775180u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(30) + CO_STATE);
    R(3) = R(30) + CO_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CO_SID_OPENANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8077519Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807751C0: dCollectionCoin_c::finalizeState_OnStageSetup (its StateID's, sinit) */
static void co_finalizeState_OnStageSetup(GM_CTX) {
    return;
}

/* 0x807751D0: dCollectionCoin_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void co_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807751D0u);
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 2884);
    if (CMPS(R(5), 0) > 0) {
        R(7) = 1;
    }
    for (;;) {
        R(5) = R(5) + 1;
        R(4) = R(3) + R(5);
        R(0) = gm_u8(R(4) + 2897);
        if (CMPS(R(0), 0) != 0) {
            R(8) = 1;
        } else {
            if (CMPS(R(5), 8) <= 0) { GM_LOOP(); continue; }
        }
        R(6) = gm_u32(R(3) + 220);
        R(0) = 1;
        R(4) = 1;
        R(5) = 0;
        gm_set_u8(R(6) + 597, (uint8_t)R(0));
        R(3) = R(3) + 224;
        gm_set_u32(R(6) + 604, R(0));
        gm_set_u8(R(6) + 600, (uint8_t)R(7));
        gm_set_u8(R(6) + 602, (uint8_t)R(8));
        BL(0x8077524Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + CO_LAYOUT;
        R(4) = 2;
        R(5) = 0;
        BL(0x8077525Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + CO_LAYOUT;
        R(4) = 0;
        R(5) = 0;
        BL(0x8077526Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        return;
    }
}

/* 0x80775280: dCollectionCoin_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void co_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80775280u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CO_LAYOUT;
    BL(0x807752A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 220);
        R(0) = gm_u8(R(3) + 598);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + CO_STATE);
            R(3) = R(31) + CO_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CO_SID_KEYWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807752D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807752F0: dCollectionCoin_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void co_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2876, R(0));
}

/* 0x80775300: dCollectionCoin_c::initializeState_KeyWait (its StateID's, sinit) */
static void co_initializeState_KeyWait(GM_CTX) {
    return;
}

/* 0x80775310: dCollectionCoin_c::executeState_KeyWait (its StateID's, sinit) */
static void co_executeState_KeyWait(GM_CTX) {
    I2_FN(0x80775310u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(4) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(4) = gm_u32(R(4) + 28);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80775350u, hle_fn_2_7290);
        return;
    }
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80775360u, hle_fn_2_7340);
        return;
    }
    R(3) = 0;
    BL(0x8077536Cu, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + CO_STATE);
        R(3) = R(31) + CO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CO_SID_EXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80775390u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807753B0: dCollectionCoin_c::finalizeState_KeyWait (its StateID's, sinit) */
static void co_finalizeState_KeyWait(GM_CTX) {
    return;
}

/* 0x807753C0: dCollectionCoin_c::initializeState_WorldChangeWait (its StateID's, sinit) */
static void co_initializeState_WorldChangeWait(GM_CTX) {
    I2_FN(0x807753C0u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2880);
    if (CMPS(R(0), 1) == 0) {
        R(4) = gm_u32(R(3) + 220);
        R(0) = 2;
        gm_set_u32(R(4) + 604, R(0));
    } else {
        R(4) = gm_u32(R(3) + 220);
        R(0) = 3;
        gm_set_u32(R(4) + 604, R(0));
    }
    R(3) = gm_u32(R(3) + 120);
    R(0) = 1;
    NV_R(31, 12);
    NV_R(30, 0);
    gm_set_u8(R(3) + 625, (uint8_t)R(0));
    for (;;) {
        R(5) = gm_u32(R(29) + 2884);
        R(3) = R(29);
        R(4) = R(31);
        R(6) = R(30);
        BL(0x8077542Cu, hle_fn_2_7530);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 1);
        if (CMPS(R(31), 23) > 0) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(4) = 125;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80775450u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80775470: dCollectionCoin_c::executeState_WorldChangeWait (its StateID's, sinit) */
static void co_executeState_WorldChangeWait(GM_CTX) {
    I2_FN(0x80775470u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2876);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(4) = 1;
            BL(0x807754A0u, hle_fn_2_74A0);
        }
        R(0) = gm_u32(R(31) + 2876);
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807754B8u, hle_fn_2_74A0);
        }
        R(0) = 0;
        gm_set_u32(R(31) + 2876, R(0));
    }
    R(3) = R(31) + CO_LAYOUT;
    BL(0x807754C8u, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + 220);
        R(0) = gm_u8(R(3) + 598);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + CO_STATE);
            R(3) = R(31) + CO_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CO_SID_WORLDCHANGEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807754FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80775510: dCollectionCoin_c::finalizeState_WorldChangeWait (its StateID's, sinit) */
static void co_finalizeState_WorldChangeWait(GM_CTX) {
    I2_FN(0x80775510u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 2894);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 3;
        R(5) = 0;
        R(3) = R(3) + 224;
        BL(0x8077554Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 224;
        BL(0x80775560u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    NV_R(30, R(28));
    NV_R(29, 0);
    NV_R(31, 1);
    for (;;) {
        R(5) = gm_u32(R(28) + 2884);
        R(3) = R(28);
        R(4) = R(29);
        R(6) = R(29);
        BL(0x80775580u, hle_fn_2_7530);
        R(3) = gm_u32(R(30) + 172);
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 11);
        NV_R(30, R(30) + 4);
        gm_set_u8(R(3) + 650, (uint8_t)R(31));
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(3) = R(28);
    BL(0x807755A0u, hle_fn_2_73F0);
    R(4) = gm_u32(R(28) + 2884);
    R(0) = 0;
    gm_set_u32(R(28) + 2880, R(0));
    R(0) = 1;
    R(3) = gm_u32(R(28) + 220);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(R(3) + 604, R(0));
    gm_set_u8(R(3) + 600, (uint8_t)R(0));
    gm_set_u8(R(3) + 602, (uint8_t)R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(R(28) + 220);
        R(0) = 4;
        gm_set_u32(R(3) + 604, R(0));
        return;
    }
    for (;;) {
        R(4) = R(4) + 1;
        R(3) = R(28) + R(4);
        R(0) = gm_u8(R(3) + 2897);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(4), 8) <= 0) { GM_LOOP(); continue; }
        }
        if (CMPS(R(4), 8) > 0) {
            R(3) = gm_u32(R(28) + 220);
            R(0) = 5;
            gm_set_u32(R(3) + 604, R(0));
        }
        return;
    }
}

/* 0x80775630: dCollectionCoin_c::initializeState_WorldChangeEndWait (its StateID's, sinit) */
static void co_initializeState_WorldChangeEndWait(GM_CTX) {
    return;
}

/* 0x80775640: dCollectionCoin_c::executeState_WorldChangeEndWait (its StateID's, sinit) */
static void co_executeState_WorldChangeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 220);
    R(0) = gm_u8(R(4) + 598);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 2;
    R(5) = R(3) + 48;
    R(6) = 12;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(5) + 124);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(5) + 128);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(5) + 132);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(5) + 136);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(5) + 140);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(5) + 144);
        R(0) = gm_u8(R(4) + 649);
        if (CMPS(R(0), 0) != 0) return;
        R(5) = R(5) + 24;
        R(6) = R(6) + 5;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = R(3) + 1056; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CO_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807756E4: (empty, between the states' functions) (by use) */
static void co_noop(GM_CTX) {
    return;
}

/* 0x807756F0: dCollectionCoin_c::finalizeState_WorldChangeEndWait (its StateID's, sinit) */
static void co_finalizeState_WorldChangeEndWait(GM_CTX) {
    return;
}

/* 0x80775700: dCollectionCoin_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void co_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80775700u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 122;
    BL(0x80775728u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + CO_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x80775738u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80775750: dCollectionCoin_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void co_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80775750u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CO_LAYOUT;
    BL(0x80775770u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CO_STATE);
        R(3) = R(31) + CO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CO_SID_ONSTAGESETUP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80775794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807757B0: dCollectionCoin_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void co_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 116);
    R(6) = 0;
    R(5) = 1;
    R(0) = 6;
    gm_set_u8(R(4) + 625, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 625, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 124);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 128);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 132);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 136);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 140);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 144);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 148);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 152);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 156);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 160);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 164);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 168);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 172);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 176);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 180);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 184);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 188);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 192);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 196);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 200);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 204);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 208);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 212);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 216);
    gm_set_u8(R(4) + 650, (uint8_t)R(5));
    R(3) = gm_u32(R(3) + 220);
    gm_set_u32(R(3) + 604, R(0));
}

/* 0x807758A0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void co_stateFct_build(GM_CTX) {
    I2_FN(0x807758A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807758D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80775900: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void co_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80775910: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void co_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775930: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void co_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775950: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void co_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775970: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x5C) */
static void co_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775980: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x64) */
static void co_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775990: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x6C) */
static void co_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807759A0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x70) */
static void co_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807759B0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x74) */
static void co_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807759C0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x78) */
static void co_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807759D0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093FA80 + 0x7C) */
static void co_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80775A70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void co_sinit(GM_CTX) {
    I2_FN(0x80775A70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    R(4) = CO_RO_3D78;
    R(3) = 0x80430000u;
    NV_R(29, CO_DATA_F7E8);
    LFS(2, R(4) + 52);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 56);
    LFS(0, R(4) + 60);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, CO_BSS_0F38);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_CO_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 260, 2);
    R(3) = 0;
    STFS(sp + 264, 1);
    STFS(sp + 268, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80775AE4u, __register_global_object_8076D820);
    R(7) = R(29) + 1016;
    R(6) = R(29) + 1028;
    R(5) = R(29) + 1040;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 1268;
    NV_R(27, gm_u32(R(29) + 1016));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1028);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1040);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80775B50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, CO_DATA_FE00);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 24736;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775BB8u, __register_global_object_8076D820);
    R(3) = R(29) + 1052;
    R(6) = R(29) + 1064;
    R(5) = R(29) + 1076;
    NV_R(27, gm_u32(R(29) + 1052));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 1064);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1076);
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
    BL(0x80775C18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 24736;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775C74u, __register_global_object_8076D820);
    R(3) = R(29) + 1088;
    R(6) = R(29) + 1100;
    R(5) = R(29) + 1112;
    NV_R(27, gm_u32(R(29) + 1088));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1344;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 1100);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1112);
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
    BL(0x80775CD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 24736;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775D30u, __register_global_object_8076D820);
    R(3) = R(29) + 1124;
    R(6) = R(29) + 1136;
    R(5) = R(29) + 1148;
    NV_R(27, gm_u32(R(29) + 1124));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1388;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 1136);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1148);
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
    BL(0x80775D90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 24736;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775DECu, __register_global_object_8076D820);
    R(3) = R(29) + 1160;
    R(6) = R(29) + 1172;
    R(5) = R(29) + 1184;
    NV_R(27, gm_u32(R(29) + 1160));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 288;
    R(10) = gm_u32(R(29) + 1172);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1184);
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
    BL(0x80775E4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 288;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 24736;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 272;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775EA8u, __register_global_object_8076D820);
    R(3) = R(29) + 1196;
    R(6) = R(29) + 1208;
    R(5) = R(29) + 1220;
    NV_R(27, gm_u32(R(29) + 1196));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 352;
    R(10) = gm_u32(R(29) + 1208);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1220);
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
    BL(0x80775F08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 352;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 24736;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 336;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 352, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80775F64u, __register_global_object_8076D820);
    R(3) = R(29) + 1232;
    R(6) = R(29) + 1244;
    R(5) = R(29) + 1256;
    NV_R(27, gm_u32(R(29) + 1232));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 416;
    R(10) = gm_u32(R(29) + 1244);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1256);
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
    BL(0x80775FC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 416;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 24736;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 400;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 416, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80776020u, __register_global_object_8076D820);
    R(11) = sp + 304;
}

/* 0x80776040: the unit's static dWmLib::ForceInCourseList_t (36 bytes at 0x8093F7F8) destroyed (__destroy_arr; the static init registers it) (by use) */
static void co_destroyForceList(GM_CTX) {
    R(3) = CO_DATA_F7F8;
    R(5) = 36;
    R(4) = FN_CO_FORCEINCOURSELIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80776060: dWmLib::ForceInCourseList_t::~ForceInCourseList_t (this, flags), a weak copy in this unit (the symbol's name) */
static void co_ForceInCourseList_dtor(GM_CTX) {
    I2_FN(0x80776060u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80776088u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80776190: the profile's build (COLLECTION_COIN_BASE): new dCollectionCoinBase_c */
static void cs_build(GM_CTX) {
    I2_FN(0x80776190u);
    R(3) = 628;
    BL(0x807761A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807761B0u, hle_fn_2_8A10);
    }
}

/* 0x807761C0: dCollectionCoinBase_c::dCollectionCoinBase_c (by use: the build's constructor, the vtable 0x8093FF70) */
static void cs_ctor(GM_CTX) {
    I2_FN(0x807761C0u);
    NV_R(31, R(3));
    BL(0x807761D8u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + CS_LAYOUT;
    R(4) = CS_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807761ECu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 624, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x80776210: dCollectionCoinBase_c::dtor (vtable 0x8093FF70 + 0x48) */
static void cs_dtor(GM_CTX) {
    I2_FN(0x80776210u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 160;
        BL(0x80776240u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8077624Cu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077625Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80776280: dCollectionCoinBase_c::create (vtable 0x8093FF70 + 0x8) */
static void cs_create(GM_CTX) {
    I2_FN(0x80776280u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807762ACu, hle_fn_2_8B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 568);
    R(5) = 5;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    R(6) = R(6) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 172, (uint8_t)R(5));
    gm_set_u8(R(31) + 624, (uint8_t)R(4));
    gm_set_u8(R(31) + 625, (uint8_t)R(0));
}

/* 0x80776300: the layout's panes (EmbedLayout_c) (by use) */
static void cs_initLayout(GM_CTX) {
    I2_FN(0x80776300u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 292);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 168);
        R(4) = CS_DATA_FF4C;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 160;
        { ctx->lr = 0x80776348u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + CS_LAYOUT;
        BL(0x80776350u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(31) + 568, R(3));
        R(3) = R(31) + CS_LAYOUT;
        R(5) = R(31) + 572;
        R(4) = CS_DATA_FF18;
        R(6) = 13;
        BL(0x8077636Cu, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x80776390: dCollectionCoinBase_c::preExecute (vtable 0x8093FF70 + 0x24) */
static void cs_preExecute(GM_CTX) {
    I2_FN(0x80776390u);
    BL(0x807763A0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x807763B8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807763D0: dCollectionCoinBase_c::execute (vtable 0x8093FF70 + 0x20) */
static void cs_execute(GM_CTX) {
    I2_FN(0x807763D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 625);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 568);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
            R(12) = gm_u32(R(3) + 168);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            R(3) = R(3) + 160;
            { ctx->lr = 0x80776424u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8077642Cu, hle_fn_2_8D00);
            NV_R(31, gm_u32(sp + 12));
            R(3) = 1;
            return;
        }
    }
    R(3) = gm_u32(R(3) + 568);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80776460: dCollectionCoinBase_c::draw (vtable 0x8093FF70 + 0x2C) */
static void cs_draw(GM_CTX) {
    I2_FN(0x80776460u);
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 625);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 160;
            BL(0x8077648Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807764A0: dCollectionCoinBase_c::doDelete (vtable 0x8093FF70 + 0x14) */
static void cs_doDelete(GM_CTX) {
    R(3) = R(3) + CS_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807764B0: probably each frame: the 12 coin panes placed from the layout's (+ 576) matrices (by use) */
static void cs_calcPanes(GM_CTX) {
    GM_FN(0x807764B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(0) = 12;
    LFS(2, F_0_3DC0);
    NV_R(29, R(3));
    ctx->ctr = R(0);
    for (;;) {
        R(6) = gm_u32(R(29) + 576);
        NV_R(30, gm_u32(R(29) + 112));
        R(0) = gm_u32(R(6) + 144);
        gm_set_u32(sp + 44, R(0));
        R(5) = gm_u32(R(6) + 132);
        NV_R(31, gm_u32(R(6) + 136));
        R(12) = gm_u32(R(6) + 140);
        R(11) = gm_u32(R(6) + 148);
        R(4) = gm_u32(R(6) + 152);
        R(10) = gm_u32(R(6) + 156);
        R(0) = gm_u32(R(6) + 160);
        R(9) = gm_u32(R(6) + 164);
        R(8) = gm_u32(R(6) + 168);
        R(7) = gm_u32(R(6) + 172);
        R(6) = gm_u32(R(6) + 176);
        gm_set_u32(sp + 60, R(0));
        LFS(4, sp + 44);
        NV_R(30, gm_u32(R(30) + 580));
        LFS(3, sp + 60);
        STFS(R(30) + 44, 4);
        STFS(R(30) + 48, 3);
        gm_set_u32(sp + 32, R(5));
        gm_set_u32(sp + 52, R(4));
        LFS(1, sp + 32);
        STFS(R(30) + 52, 2);
        LFS(0, sp + 52);
        STFS(R(30) + 68, 1);
        STFS(R(30) + 72, 0);
        R(4) = gm_u32(R(29) + 112);
        NV_R(29, R(29) + 4);
        R(5) = gm_u32(R(3) + 572);
        R(4) = gm_u32(R(4) + 584);
        R(0) = gm_u8(R(5) + 184);
        gm_set_u32(sp + 36, R(31));
        gm_set_u32(sp + 40, R(12));
        gm_set_u32(sp + 48, R(11));
        gm_set_u32(sp + 56, R(10));
        gm_set_u32(sp + 64, R(9));
        gm_set_u32(sp + 68, R(8));
        gm_set_u32(sp + 72, R(7));
        gm_set_u32(sp + 76, R(6));
        STFS(sp + 16, 4);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        gm_set_u8(R(4) + 184, (uint8_t)R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x807765B0: the profile's build (COLLECTION_COIN_DATE): new dCollectionCoinDate_c */
static void cd_build(GM_CTX) {
    I2_FN(0x807765B0u);
    R(3) = 652;
    BL(0x807765C4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807765D0u, hle_fn_2_8E30);
    }
}

/* 0x807765E0: dCollectionCoinDate_c::dCollectionCoinDate_c (by use: the build's constructor, the vtable 0x80940120) */
static void cd_ctor(GM_CTX) {
    I2_FN(0x807765E0u);
    NV_R(30, R(3));
    BL(0x807765FCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + CD_LAYOUT;
    R(4) = CD_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80776610u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = CD_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CD_STATE_FCT_VT;
    R(7) = CD_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CD_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + CD_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = CD_SID_ONSTAGESETUP;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x80776664u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 648, (uint8_t)R(31));
    R(3) = CD_VTABLE2;
    gm_set_u32(R(30) + CD_STATE, R(3));
    R(3) = R(30);
}

/* 0x80776690: sFState_c<dCollectionCoinDate_c>'s destructor (this, flags; vtable 0x809401E8) (by use) */
static void cd_state_dtor(GM_CTX) {
    I2_FN(0x80776690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807766B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807766D0: sFStateFct_c<dCollectionCoinDate_c>'s destructor (this, flags; vtable 0x809401D0) (by use) */
static void cd_stateFct_dtor(GM_CTX) {
    I2_FN(0x807766D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807766F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80776710: dStateMgr_c<dCollectionCoinDate_c>'s destructor (this, flags; vtable 0x809401A0) (by use) */
static void cd_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80776710u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80776744u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80776754u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80776770: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void cd_sw_dtor(GM_CTX) {
    I2_FN(0x80776770u);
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
            BL(0x807767A8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807767B8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807767E0: dCollectionCoinDate_c::dtor (vtable 0x80940120 + 0x48) */
static void cd_dtor(GM_CTX) {
    I2_FN(0x807767E0u);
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
                BL(0x80776820u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + CD_LAYOUT;
    R(4) = -1;
    BL(0x8077682Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80776838u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80776848u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80776870: dCollectionCoinDate_c::create (vtable 0x80940120 + 0x8) */
static void cd_create(GM_CTX) {
    I2_FN(0x80776870u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 648);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077689Cu, hle_fn_2_9170);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = gm_u32(R(31) + 580);
    R(3) = 0x80930000u;
    LFS(1, F_0_3DC8);
    R(3) = 0x80930000u;
    R(0) = gm_u8(R(6) + 187);
    R(5) = 6;
    LFS(0, F_300);
    R(4) = 1;
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    R(5) = gm_u32(R(31) + 580);
    STFS(sp + 8, 1);
    STFS(R(5) + 44, 1);
    STFS(R(5) + 48, 0);
    STFS(R(5) + 52, 1);
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    gm_set_u8(R(31) + 648, (uint8_t)R(4));
    gm_set_u8(R(31) + 649, (uint8_t)R(0));
    gm_set_u8(R(31) + 650, (uint8_t)R(0));
    gm_set_u8(R(31) + 651, (uint8_t)R(0));
}

/* 0x80776920: the layout: its panes, pictures, text boxes and windows (EmbedLayout_c) (by use) */
static void cd_initLayout(GM_CTX) {
    I2_FN(0x80776920u);
    NV_R(31, CD_DATA_FFC0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 244);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 120);
        R(4) = R(31) + 316;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x80776970u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CD_LAYOUT;
        BL(0x80776978u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + CD_LAYOUT;
        R(4) = R(31) + 84;
        R(5) = R(30) + 584;
        R(6) = 1;
        BL(0x80776990u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + CD_LAYOUT;
        R(4) = R(31) + 188;
        R(5) = R(30) + 588;
        R(6) = 7;
        BL(0x807769A4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + CD_LAYOUT;
        R(4) = R(31) + 280;
        R(5) = R(30) + 616;
        R(6) = 4;
        BL(0x807769B8u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + CD_LAYOUT;
        R(4) = R(31) + 312;
        R(5) = R(30) + 632;
        R(6) = 1;
        BL(0x807769CCu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = 1;
    }
}

/* 0x807769F0: dCollectionCoinDate_c::preExecute (vtable 0x80940120 + 0x24) */
static void cd_preExecute(GM_CTX) {
    I2_FN(0x807769F0u);
    BL(0x80776A00u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x80776A18u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80776A30: dCollectionCoinDate_c::execute (vtable 0x80940120 + 0x20) */
static void cd_execute(GM_CTX) {
    I2_FN(0x80776A30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 648);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 649);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80776A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + CD_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80776A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80776AA0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x60) */
static void cd_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80776AB0: dCollectionCoinDate_c::draw (vtable 0x80940120 + 0x2C) */
static void cd_draw(GM_CTX) {
    I2_FN(0x80776AB0u);
    R(0) = gm_u8(R(3) + 648);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 649);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x80776ADCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80776AF0: dCollectionCoinDate_c::doDelete (vtable 0x80940120 + 0x14) */
static void cd_doDelete(GM_CTX) {
    R(3) = R(3) + CD_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80776B00: the collection's numbers by course into the text boxes (dWmLib::IsCourseClear, the coins fn_800CDDB0, the messages) (by use) */
static void cd_dispDate(GM_CTX) {
    I2_FN(0x80776B00u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 636);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 5) != 0) skip_2 = 1;
    }
    if (!skip_2) {
        R(0) = gm_u32(R(3) + 640);
        if (CMPS(R(0), 37) == 0) {
            R(3) = R(4);
            R(4) = 23;
            BL(0x80776B44u, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + 580);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                return;
            }
        }
    }
    R(3) = gm_u32(R(30) + 636);
    if (CMPS(R(3), 7) == 0) {
        R(0) = gm_u32(R(30) + 640);
        if (CMPS(R(0), 23) == 0) {
            R(4) = 37;
            BL(0x80776B80u, hle_IsCourseClear__6dWmLibFii);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + 580);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                return;
            }
        }
    }
    BL(0x80776BA0u, hle_getMesRes__10dMessage_cFv);
    R(8) = gm_u32(R(30) + 580);
    NV_R(31, R(3));
    R(4) = sp + 8;
    R(5) = 16;
    R(0) = gm_u8(R(8) + 187);
    R(6) = 1;
    R(7) = 0;
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(8) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 636);
    R(3) = R(3) + 1;
    BL(0x80776BD4u, hle_fn_800CDDB0);
    R(3) = gm_u32(R(30) + 616);
    R(4) = R(31);
    R(8) = sp + 8;
    R(5) = 2;
    R(6) = 63;
    R(7) = 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80776BF4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = gm_u32(R(30) + 640);
    if (CMPS(R(0), 20) < 0) {
        R(3) = gm_u32(R(30) + 628);
        R(4) = sp + 8;
        R(5) = 16;
        R(6) = 1;
        R(0) = gm_u8(R(3) + 187);
        R(7) = 0;
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 640);
        R(3) = R(3) + 1;
        BL(0x80776C40u, hle_fn_800CDDB0);
        R(3) = gm_u32(R(30) + 628);
        R(4) = R(31);
        R(8) = sp + 8;
        R(5) = 2;
        R(6) = 53;
        R(7) = 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80776C60u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    } else {
        R(3) = gm_u32(R(30) + 628);
        R(6) = 0;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 640);
        R(0) = R(3) - 21;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        int skip_3 = 0;
        int skip_4 = 0;
        int skip_5 = 0;
        int skip_6 = 0;
        int skip_7 = 0;
        if (CR_BIT(ctx, 1)) {
            R(0) = R(3) - 23;
            if (CMPU(R(0), 0x1u) <= 0) {
                skip_3 = 1;
            }
            if (!skip_3) {
                if (CMPS(R(3), 37) == 0) {
                    skip_4 = 1;
                }
                if (!skip_4) {
                    if (CMPS(R(3), 20) == 0) {
                        skip_5 = 1;
                    }
                    if (!skip_5) {
                        if (CMPS(R(3), 42) == 0) {
                            skip_6 = 1;
                        }
                        if (!skip_6) {
                            skip_7 = 1;
                        }
                    }
                }
            }
        }
        if (!skip_7) {
            if (!skip_6) {
                if (!skip_5) {
                    if (!skip_4) {
                        if (!skip_3) {
                            R(6) = 54;
                            skip_7 = 1;
                        }
                        if (!skip_7) {
                            R(0) = gm_u32(R(30) + 636);
                            if (CMPS(R(0), 7) != 0) {
                                R(6) = 55;
                                skip_7 = 1;
                            }
                            if (!skip_7) {
                                R(6) = 59;
                                skip_7 = 1;
                            }
                        }
                    }
                    if (!skip_7) {
                        R(6) = 57;
                        skip_7 = 1;
                    }
                }
                if (!skip_7) {
                    R(6) = 56;
                    skip_7 = 1;
                }
            }
            if (!skip_7) {
                R(3) = gm_u32(R(30) + 580);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                return;
            }
        }
        R(3) = gm_u32(R(30) + 624);
        R(4) = R(31);
        R(5) = 2;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80776D24u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(0) = gm_u32(R(30) + 644);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u32(R(30) + 588);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 592);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 604);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 596);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 608);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        skip_8 = 1;
    }
    if (!skip_8) {
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 588);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 600);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        } else {
            R(3) = gm_u32(R(30) + 588);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 600);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(30) + 644);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 592);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 604);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        } else {
            R(3) = gm_u32(R(30) + 592);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 604);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u32(R(30) + 644);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 596);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 608);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            skip_8 = 1;
        }
        if (!skip_8) {
            R(3) = gm_u32(R(30) + 596);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 608);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
    }
    R(3) = gm_u32(R(30) + 636);
    R(4) = gm_u32(R(30) + 640);
    BL(0x80776EA4u, hle_IsCourseClear__6dWmLibFii);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 632);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 612);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(30) + 632);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 612);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80776F10: dCollectionCoinDate_c::initializeState_OnStageSetup (its StateID's, sinit) */
static void cd_initializeState_OnStageSetup(GM_CTX) {
    return;
}

/* 0x80776F20: dCollectionCoinDate_c::executeState_OnStageSetup (its StateID's, sinit) */
static void cd_executeState_OnStageSetup(GM_CTX) {
    I2_FN(0x80776F20u);
    NV_R(31, R(3));
    BL(0x80776F38u, hle_fn_2_9350);
    R(12) = gm_u32(R(31) + CD_STATE);
    R(3) = R(31) + CD_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CD_SID_NOWDISP;
    ctx->ctr = R(12);
    { ctx->lr = 0x80776F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80776F70: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x68) */
static void cd_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80776F80: dCollectionCoinDate_c::finalizeState_OnStageSetup (its StateID's, sinit) */
static void cd_finalizeState_OnStageSetup(GM_CTX) {
    return;
}

/* 0x80776F90: dCollectionCoinDate_c::initializeState_NowDisp (its StateID's, sinit) */
static void cd_initializeState_NowDisp(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 651, (uint8_t)R(0));
}

/* 0x80776FA0: dCollectionCoinDate_c::executeState_NowDisp (its StateID's, sinit) */
static void cd_executeState_NowDisp(GM_CTX) {
    I2_FN(0x80776FA0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 651);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80776FC4u, hle_fn_2_9350);
        R(0) = 0;
        gm_set_u8(R(31) + 651, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 650);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + CD_STATE);
        R(3) = R(31) + CD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CD_SID_EXIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80776FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80777010: dCollectionCoinDate_c::finalizeState_NowDisp (its StateID's, sinit) */
static void cd_finalizeState_NowDisp(GM_CTX) {
    return;
}

/* 0x80777020: dCollectionCoinDate_c::initializeState_Exit (its StateID's, sinit) */
static void cd_initializeState_Exit(GM_CTX) {
    return;
}

/* 0x80777030: dCollectionCoinDate_c::executeState_Exit (its StateID's, sinit) */
static void cd_executeState_Exit(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 649, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + CD_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 4392;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777050: dCollectionCoinDate_c::finalizeState_Exit (its StateID's, sinit) */
static void cd_finalizeState_Exit(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 650, (uint8_t)R(0));
    gm_set_u8(R(3) + 651, (uint8_t)R(0));
}

/* 0x80777060: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void cd_stateFct_build(GM_CTX) {
    I2_FN(0x80777060u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80777090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807770C0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void cd_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807770D0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void cd_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807770F0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void cd_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777110: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void cd_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777130: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x5C) */
static void cd_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777140: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x64) */
static void cd_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777150: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x6C) */
static void cd_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777160: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x70) */
static void cd_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777170: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x74) */
static void cd_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777180: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x78) */
static void cd_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777190: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940120 + 0x7C) */
static void cd_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777230: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cd_sinit(GM_CTX) {
    I2_FN(0x80777230u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = CD_RO_3DC8;
    R(3) = 0x80430000u;
    NV_R(29, CD_DATA_FFC0);
    LFS(2, R(4) + 212);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 216);
    LFS(0, R(4) + 220);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, CD_BSS_1108);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_CD_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 116, 2);
    R(3) = 0;
    STFS(sp + 120, 1);
    STFS(sp + 124, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807772A4u, __register_global_object_8076D820);
    R(7) = R(29) + 704;
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 704));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80777310u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, CD_DATA_0364);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 30000;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80777378u, __register_global_object_8076D820);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 856;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x807773D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30000;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80777434u, __register_global_object_8076D820);
    R(3) = R(29) + 776;
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 896;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x80777494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30000;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 144;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807774F0u, __register_global_object_8076D820);
    R(11) = sp + 160;
}

/* 0x80777510: the unit's static ForceInCourseList_t (0x8093FFD0) destroyed (by use) */
static void cd_destroyForceList(GM_CTX) {
    R(3) = CD_DATA_FFD0;
    R(5) = 36;
    R(4) = FN_CO_FORCEINCOURSELIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80777620: the profile's build (CONTINUE): new dContinue_c */
static void ct_build(GM_CTX) {
    I2_FN(0x80777620u);
    R(3) = 740;
    BL(0x80777634u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80777640u, hle_fn_2_9EA0);
    }
}

/* 0x80777650: dContinue_c::dContinue_c (by use: the build's constructor, the vtable 0x80940780) */
static void ct_ctor(GM_CTX) {
    I2_FN(0x80777650u);
    NV_R(30, R(3));
    BL(0x8077766Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + CT_LAYOUT;
    R(4) = CT_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80777680u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = CT_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CT_STATE_FCT_VT;
    R(7) = CT_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CT_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + CT_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = CT_SID_STARTWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807776D4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 724, (uint8_t)R(31));
    R(3) = CT_VTABLE2;
    gm_set_u32(R(30) + CT_STATE, R(3));
    R(3) = R(30);
}

/* 0x80777700: sFState_c<dContinue_c>'s destructor (this, flags; vtable 0x80940848) (by use) */
static void ct_state_dtor(GM_CTX) {
    I2_FN(0x80777700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80777728u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80777740: sFStateFct_c<dContinue_c>'s destructor (this, flags; vtable 0x80940830) (by use) */
static void ct_stateFct_dtor(GM_CTX) {
    I2_FN(0x80777740u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80777768u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80777780: dStateMgr_c<dContinue_c>'s destructor (this, flags; vtable 0x80940800) (by use) */
static void ct_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80777780u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807777B4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807777C4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807777E0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ct_sw_dtor(GM_CTX) {
    I2_FN(0x807777E0u);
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
            BL(0x80777818u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80777828u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80777850: dContinue_c::dtor (vtable 0x80940780 + 0x48) */
static void ct_dtor(GM_CTX) {
    I2_FN(0x80777850u);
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
                BL(0x80777890u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + CT_LAYOUT;
    R(4) = -1;
    BL(0x8077789Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807778A8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807778B8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807778E0: dContinue_c::create (vtable 0x80940780 + 0x8) */
static void ct_create(GM_CTX) {
    I2_FN(0x807778E0u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 724);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80777918u, hle_fn_2_A260);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x80777938u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, R(3));
    NV_R(31, R(28));
    NV_R(29, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x80777950u, hle_fn_800CE320);
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8077795Cu, hle_fn_800CE320);
        NV_R(29, R(29) + 1);
        R(0) = (int8_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        gm_set_u32(R(31) + 680, R(0));
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28);
    BL(0x8077797Cu, hle_fn_2_A750);
    R(3) = R(28);
    BL(0x80777984u, hle_fn_2_A630);
    R(0) = 145;
    gm_set_u8(R(28) + 124, (uint8_t)R(0));
    R(3) = R(28) + CT_LAYOUT;
    BL(0x80777994u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(28) + CT_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x807779A4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(28) + CT_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807779B4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(28) + CT_LAYOUT;
    BL(0x807779BCu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(28) + 120);
    R(3) = R(28) + CT_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807779D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(28) + 725, (uint8_t)R(4));
    R(3) = 1;
    gm_set_u8(R(28) + 724, (uint8_t)R(0));
    gm_set_u8(R(28) + 736, (uint8_t)R(4));
}

/* 0x80777A10: the layout: its archive, animations, groups, language strings, pictures .. (EmbedLayout_c) (by use) */
static void ct_initLayout(GM_CTX) {
    I2_FN(0x80777A10u);
    R(5) = 0;
    NV_R(31, CT_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 936;
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80777A40u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 960;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80777A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 216;
        R(5) = 7;
        BL(0x80777A7Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 320;
        R(6) = 7;
        R(5) = CT_RO_3ED0;
        BL(0x80777A94u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CT_LAYOUT;
        BL(0x80777A9Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 464;
        R(5) = CT_RO_3EF0;
        R(6) = 6;
        R(7) = 8;
        BL(0x80777ABCu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 512;
        R(5) = R(30) + 584;
        R(6) = 1;
        BL(0x80777AD0u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 704;
        R(5) = R(30) + 588;
        R(6) = 14;
        BL(0x80777AE4u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + CT_LAYOUT;
        R(4) = R(31) + 904;
        R(5) = R(30) + 644;
        R(6) = 8;
        BL(0x80777AF8u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x80777B20: dContinue_c::preExecute (vtable 0x80940780 + 0x24) */
static void ct_preExecute(GM_CTX) {
    I2_FN(0x80777B20u);
    BL(0x80777B30u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x80777B48u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x80777B5Cu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80777B80: dContinue_c::execute (vtable 0x80940780 + 0x20) */
static void ct_execute(GM_CTX) {
    I2_FN(0x80777B80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 724);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 725);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80777BBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(31) + CT_LAYOUT;
        BL(0x80777BC4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(3) = R(31);
        BL(0x80777BCCu, hle_fn_2_A4E0);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + CT_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80777BE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80777C00: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x60) */
static void ct_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80777C10: dContinue_c::draw (vtable 0x80940780 + 0x2C) */
static void ct_draw(GM_CTX) {
    I2_FN(0x80777C10u);
    R(0) = gm_u8(R(3) + 724);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 725);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x80777C3Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80777C50: dContinue_c::doDelete (vtable 0x80940780 + 0x14) */
static void ct_doDelete(GM_CTX) {
    R(3) = R(3) + CT_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80777C60: (this, i): the pane index of digit i for the count (+ 676; the table at 0x80933F10, 16 bytes a count) (by use) */
static void ct_digitPane(GM_CTX) {
    R(6) = gm_u32(R(3) + 676);
    R(5) = CT_RO_3F10;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(6) - 1;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(5) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x80777C90: probably the players' digits placed (the panes + 588 ..) for those shown (+ 728 bytes) (by use) */
static void ct_placeDigits(GM_CTX) {
    I2_FN(0x80777C90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80930000u;
    LFS(31, F_0_3F60);
    NV_R(28, R(3));
    NV_R(31, CT_RO_3F50);
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(28) + R(29);
        R(0) = gm_u8(R(3) + 728);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(30);
            BL(0x80777CE4u, hle_fn_2_A4B0);
            if (CMPS(R(3), 14) != 0) {
                R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(31) + 0);
                NV_R(25, R(28) + R(3));
                STFS(sp + 16, 31);
                NV_R(26, gm_u32(R(25) + 588));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = R(28) + R(0);
                NV_R(30, R(30) + 1);
                R(0) = gm_u32(R(26) + 144);
                gm_set_u32(sp + 36, R(0));
                R(3) = gm_u32(R(26) + 160);
                gm_set_u32(sp + 52, R(3));
                NV_R(27, gm_u32(R(26) + 132));
                R(12) = gm_u32(R(26) + 136);
                R(11) = gm_u32(R(26) + 140);
                R(10) = gm_u32(R(26) + 148);
                R(9) = gm_u32(R(26) + 152);
                R(8) = gm_u32(R(26) + 156);
                R(7) = gm_u32(R(26) + 164);
                R(6) = gm_u32(R(26) + 168);
                R(5) = gm_u32(R(26) + 172);
                R(0) = gm_u32(R(26) + 176);
                LFS(2, sp + 36);
                R(3) = gm_u32(R(4) + 588);
                LFS(1, sp + 52);
                STFS(R(3) + 44, 2);
                STFS(R(3) + 48, 1);
                STFS(R(3) + 52, 31);
                R(3) = gm_u32(R(25) + 588);
                R(4) = gm_u32(R(4) + 588);
                LFS(0, R(3) + 68);
                STFS(R(4) + 68, 0);
                LFS(0, R(3) + 72);
                gm_set_u32(sp + 24, R(27));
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
                STFS(R(4) + 72, 0);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x80777DE0: the continue counts into their text boxes (InsertIntIntoTextBox1) (by use) */
static void ct_dispContinues(GM_CTX) {
    I2_FN(0x80777DE0u);
    NV_R(31, CT_RO_3F68);
    NV_R(30, R(3) + 680);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28) + R(29);
        R(0) = gm_u8(R(3) + 728);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 0);
            R(3) = R(30);
            R(5) = 1;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(28) + R(0);
            R(4) = gm_u32(R(4) + 644);
            BL(0x80777E3Cu, InsertIntIntoTextBox1_800B3BE0);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80777E70: the lives (rests) into their text boxes (InsertIntIntoTextBox1) (by use) */
static void ct_dispRests(GM_CTX) {
    I2_FN(0x80777E70u);
    NV_R(31, CT_RO_3F78);
    NV_R(30, R(3) + 696);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28) + R(29);
        R(0) = gm_u8(R(3) + 728);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 0);
            R(3) = R(30);
            R(5) = 1;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(28) + R(0);
            R(4) = gm_u32(R(4) + 644);
            BL(0x80777ECCu, InsertIntIntoTextBox1_800B3BE0);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80777F00: the players in the game (dGameCom::PlayerEnterCheck), their lives (daPyMng_c::mRest by type, + 696 ..), the count (+ 676) (by use) */
static void ct_readPlayers(GM_CTX) {
    I2_FN(0x80777F00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(24, R(3));
    NV_R(29, 0);
    gm_set_u32(R(3) + 676, R(29));
    NV_R(27, R(24));
    NV_R(28, CT_RO_3EB0);
    NV_R(26, CT_RO_3F88);
    NV_R(30, PY_PLAYER_TYPE);
    NV_R(31, PY_REST);
    NV_R(25, 0);
    NV_R(23, 1);
    for (;;) {
        R(3) = gm_u32(R(28) + 0);
        BL(0x80777F54u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(30) + R(0));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(31) + R(0));
        gm_set_u32(R(27) + 696, R(0));
        BL(0x80777F6Cu, PlayerEnterCheck__8dGameComFi_800B4710);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_9 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(27) + 696);
            if (CMPS(R(0), 0) <= 0) skip_9 = 1;
        }
        if (!skip_9) {
            R(0) = gm_u32(R(26) + 0);
            R(3) = R(24) + R(25);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(24) + R(0);
            R(4) = gm_u32(R(4) + 588);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
            gm_set_u8(R(3) + 728, (uint8_t)R(29));
        } else {
            R(0) = gm_u32(R(26) + 0);
            R(3) = R(24) + R(25);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(24) + R(0);
            R(4) = gm_u32(R(4) + 588);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
            gm_set_u8(R(3) + 728, (uint8_t)R(23));
            R(3) = gm_u32(R(24) + 676);
            R(0) = R(3) + 1;
            gm_set_u32(R(24) + 676, R(0));
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(26, R(26) + 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80778010: probably the count-up's effects at the panes' screen positions (dEf::createPlayerEffect, mEf::createEffect) (by use) */
static void ct_effects(GM_CTX) {
    I2_FN(0x80778010u);
    gptr sp = gm_frame_sp;
    R(6) = R(5) ^ 0x80000000u;
    R(12) = CT_RO_3EB0;
    R(8) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = 0x43300000u;
    R(4) = 0x80430000u;
    R(7) = R(12) + 232;
    LFS(3, R(12) + 252);
    R(0) = ld16(base, (NOW_SCENE));
    R(4) = gm_u32(R(7) + R(8));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    gm_set_u32(sp + 84, R(6));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(12) + 256); FU(1) = ld64(base, ea_); }
    R(3) = R(3) + R(0);
    gm_set_u32(sp + 80, R(5));
    NV_R(31, gm_u32(R(3) + 644));
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    LFS(2, R(31) + 76);
    FS(0, F(0) - F(1));
    R(0) = gm_u32(R(31) + 144);
    FS(2, F(3) * F(2));
    gm_set_u32(sp + 44, R(0));
    R(0) = gm_u32(R(31) + 160);
    gm_set_u32(sp + 60, R(0));
    FS(2, F(2) * F(0));
    LFS(1, R(12) + 248);
    R(11) = gm_u32(R(31) + 132);
    R(10) = gm_u32(R(31) + 136);
    FS(1, F(1) * F(2));
    LFS(0, sp + 44);
    R(9) = gm_u32(R(31) + 140);
    R(8) = gm_u32(R(31) + 148);
    FS(2, F(0) - F(1));
    R(7) = gm_u32(R(31) + 152);
    R(6) = gm_u32(R(31) + 156);
    R(5) = gm_u32(R(31) + 164);
    R(4) = gm_u32(R(31) + 168);
    R(3) = gm_u32(R(31) + 172);
    R(0) = gm_u32(R(31) + 176);
    LFS(1, sp + 60);
    LFS(0, R(12) + 176);
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 64, R(5));
    gm_set_u32(sp + 68, R(4));
    gm_set_u32(sp + 72, R(3));
    gm_set_u32(sp + 76, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 8;
        R(4) = sp + 20;
        BL(0x8077810Cu, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
        LFS(2, sp + 8);
        LFS(1, sp + 12);
        R(4) = CT_DATA_076C;
        LFS(0, sp + 16);
        R(6) = sp + 20;
        STFS(sp + 20, 2);
        R(3) = 0;
        R(5) = 0;
        R(7) = 0;
        STFS(sp + 24, 1);
        R(8) = 0;
        STFS(sp + 28, 0);
        BL(0x80778144u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x80778154u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
        R(5) = sp + 20;
        R(3) = CT_DATA_076C;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80778170u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80778190: dContinue_c::initializeState_StartWait (its StateID's, sinit) */
static void ct_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x807781A0: dContinue_c::executeState_StartWait (its StateID's, sinit) */
static void ct_executeState_StartWait(GM_CTX) {
    I2_FN(0x807781A0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 726);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 726, (uint8_t)R(0));
        gm_set_u8(R(3) + 727, (uint8_t)R(0));
        BL(0x807781D0u, hle_fn_2_A750);
        R(0) = gm_u8(R(31) + 736);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(31) + 584);
            R(3) = R(31) + CT_STATE;
            R(0) = gm_u8(R(5) + 187);
            R(4) = CT_SID_OPENANIMEENDWAIT;
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(5) + 187, (uint8_t)R(0));
            R(12) = gm_u32(R(31) + CT_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80778208u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(5) = gm_u32(R(31) + 584);
            R(3) = R(31) + CT_STATE;
            R(0) = gm_u8(R(5) + 187);
            R(4) = CT_SID_BLACKINANIMEENDWAIT;
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(5) + 187, (uint8_t)R(0));
            R(12) = gm_u32(R(31) + CT_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077823Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80778250: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x68) */
static void ct_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778260: dContinue_c::finalizeState_StartWait (its StateID's, sinit) */
static void ct_finalizeState_StartWait(GM_CTX) {
    R(3) = R(3) + CT_LAYOUT;
    hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80778270: dContinue_c::initializeState_BlackInAnimeEndWait (its StateID's, sinit) */
static void ct_initializeState_BlackInAnimeEndWait(GM_CTX) {
    R(4) = 5;
    R(5) = 0;
    R(3) = R(3) + CT_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80778280: dContinue_c::executeState_BlackInAnimeEndWait (its StateID's, sinit) */
static void ct_executeState_BlackInAnimeEndWait(GM_CTX) {
    I2_FN(0x80778280u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x807782A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CT_STATE);
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CT_SID_OPENANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807782C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807782E0: dContinue_c::finalizeState_BlackInAnimeEndWait (its StateID's, sinit) */
static void ct_finalizeState_BlackInAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807782F0: dContinue_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ct_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807782F0u);
    NV_R(31, R(3));
    BL(0x80778308u, hle_fn_2_A630);
    R(3) = R(31);
    BL(0x80778310u, hle_fn_2_A6C0);
    R(3) = R(31) + CT_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80778320u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 127;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80778334u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80778350: dContinue_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ct_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80778350u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778370u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CT_STATE);
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CT_SID_CONTINUECOUNTUPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80778394u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807783B0: dContinue_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ct_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807783C0: dContinue_c::initializeState_ContinueCountUpWait (its StateID's, sinit) */
static void ct_initializeState_ContinueCountUpWait(GM_CTX) {
    R(0) = 60;
    gm_set_u32(R(3) + 716, R(0));
}

/* 0x807783D0: dContinue_c::executeState_ContinueCountUpWait (its StateID's, sinit) */
static void ct_executeState_ContinueCountUpWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 716);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 716, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CT_SID_CONTINUECOUNTUP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778400: (empty, between the states' functions) (by use) */
static void ct_noop0(GM_CTX) {
    return;
}

/* 0x80778410: dContinue_c::finalizeState_ContinueCountUpWait (its StateID's, sinit) */
static void ct_finalizeState_ContinueCountUpWait(GM_CTX) {
    return;
}

/* 0x80778420: dContinue_c::initializeState_ContinueCountUp (its StateID's, sinit) */
static void ct_initializeState_ContinueCountUp(GM_CTX) {
    I2_FN(0x80778420u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, 0);
    NV_R(29, R(27));
    NV_R(31, 0x66660000u);
    NV_R(30, 99);
    for (;;) {
        R(3) = R(27) + R(28);
        R(5) = 1;
        R(0) = gm_u8(R(3) + 728);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(29) + 680);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 680, R(0));
            if (CMPS(R(0), 100) >= 0) {
                gm_set_u32(R(29) + 680, R(30));
            }
            R(0) = gm_u32(R(29) + 680);
            R(4) = R(31) + 26215;
            for (;;) {
                if (CMPS(R(0), 10) < 0) break;
                GM_LOOP();
                R(0) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
                R(5) = R(5) + 1;
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
                R(3) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(3);
            }
            R(3) = R(27);
            R(4) = R(28);
            BL(0x807784A8u, hle_fn_2_A860);
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    BL(0x807784C0u, hle_fn_2_A630);
    R(3) = 0x80430000u;
    R(4) = 165;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807784D4u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(27) + CT_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x807784E4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(11) = sp + 32;
}

/* 0x80778500: dContinue_c::executeState_ContinueCountUp (its StateID's, sinit) */
static void ct_executeState_ContinueCountUp(GM_CTX) {
    I2_FN(0x80778500u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778520u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CT_STATE);
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CT_SID_RESTCOUNTUPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80778544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80778560: dContinue_c::finalizeState_ContinueCountUp (its StateID's, sinit) */
static void ct_finalizeState_ContinueCountUp(GM_CTX) {
    return;
}

/* 0x80778570: dContinue_c::initializeState_RestCountUpWait (its StateID's, sinit) */
static void ct_initializeState_RestCountUpWait(GM_CTX) {
    R(0) = 60;
    gm_set_u32(R(3) + 716, R(0));
}

/* 0x80778580: dContinue_c::executeState_RestCountUpWait (its StateID's, sinit) */
static void ct_executeState_RestCountUpWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 716);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 716, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CT_SID_RESTCOUNTUP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807785B0: (empty, between the states' functions) (by use) */
static void ct_noop1(GM_CTX) {
    return;
}

/* 0x807785C0: dContinue_c::finalizeState_RestCountUpWait (its StateID's, sinit) */
static void ct_finalizeState_RestCountUpWait(GM_CTX) {
    return;
}

/* 0x807785D0: dContinue_c::initializeState_RestCountUp (its StateID's, sinit) */
static void ct_initializeState_RestCountUp(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 712, R(0));
}

/* 0x807785E0: dContinue_c::executeState_RestCountUp (its StateID's, sinit) */
static void ct_executeState_RestCountUp(GM_CTX) {
    I2_FN(0x807785E0u);
    R(4) = 2;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778600u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 712);
        if (CMPS(R(0), 5) < 0) {
            R(3) = 0x80430000u;
            R(4) = 164;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80778628u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(0) = gm_u8(R(31) + 728);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(31) + 696);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 696, R(0));
            }
            R(0) = gm_u8(R(31) + 729);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(31) + 700);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 700, R(0));
            }
            R(0) = gm_u8(R(31) + 730);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(31) + 704);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 704, R(0));
            }
            R(0) = gm_u8(R(31) + 731);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(31) + 708);
                R(0) = R(3) + 1;
                gm_set_u32(R(31) + 708, R(0));
            }
            R(3) = R(31);
            BL(0x80778690u, hle_fn_2_A6C0);
            R(6) = gm_u32(R(31) + 712);
            R(3) = R(31) + CT_LAYOUT;
            R(4) = 2;
            R(5) = 0;
            R(0) = R(6) + 1;
            gm_set_u32(R(31) + 712, R(0));
            BL(0x807786ACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            R(12) = gm_u32(R(31) + CT_STATE);
            R(3) = R(31) + CT_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CT_SID_COLORRECOVER;
            ctx->ctr = R(12);
            { ctx->lr = 0x807786CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807786E0: dContinue_c::finalizeState_RestCountUp (its StateID's, sinit) */
static void ct_finalizeState_RestCountUp(GM_CTX) {
    I2_FN(0x807786E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, CT_RO_3EB0);
    NV_R(30, PY_CREATE_ITEM);
    NV_R(31, PY_PLAYER_MODE);
    NV_R(26, PY_REST);
    NV_R(23, 0);
    NV_R(27, 0x80430000u);
    NV_R(28, 5);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(25) + 0);
        NV_R(24, rotl32(R(3), 2) & 0xFFFFFFFCu);
        R(0) = gm_u32(R(26) + R(24));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        int skip_13 = 0;
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_10 = 0;
            int skip_11 = 0;
            int skip_12 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(3), 1) == 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPS(R(3), 3) == 0) {
                        skip_11 = 1;
                    }
                    if (!skip_11) {
                        if (CMPS(R(3), 2) == 0) {
                            skip_12 = 1;
                        }
                        if (!skip_12) {
                            skip_13 = 1;
                        }
                    }
                }
            }
            if (!skip_13) {
                if (!skip_12) {
                    if (!skip_11) {
                        if (!skip_10) {
                            R(3) = gm_u32(R(27) - 23416);
                            R(4) = 817;
                            R(5) = 1;
                            BL(0x8077876Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                            gm_set_u32(R(26) + R(24), R(28));
                            gm_set_u32(R(30) + R(24), R(29));
                            gm_set_u32(R(31) + R(24), R(29));
                        } else {
                            R(3) = gm_u32(R(27) - 23416);
                            R(4) = 888;
                            R(5) = 1;
                            BL(0x8077878Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                            gm_set_u32(R(26) + R(24), R(28));
                            gm_set_u32(R(30) + R(24), R(29));
                            gm_set_u32(R(31) + R(24), R(29));
                        }
                    } else {
                        R(3) = gm_u32(R(27) - 23416);
                        R(4) = 1029;
                        R(5) = 1;
                        BL(0x807787ACu, hle_startSystemSe__11SndAudioMgrFUiUl);
                        gm_set_u32(R(26) + R(24), R(28));
                        gm_set_u32(R(30) + R(24), R(29));
                        gm_set_u32(R(31) + R(24), R(29));
                    }
                } else {
                    R(3) = gm_u32(R(27) - 23416);
                    R(4) = 959;
                    R(5) = 1;
                    BL(0x807787CCu, hle_startSystemSe__11SndAudioMgrFUiUl);
                    gm_set_u32(R(26) + R(24), R(28));
                    gm_set_u32(R(30) + R(24), R(29));
                    gm_set_u32(R(31) + R(24), R(29));
                }
            }
        }
        NV_R(23, R(23) + 1);
        NV_R(25, R(25) + 4);
        if (CMPS(R(23), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80778800: dContinue_c::initializeState_ColorRecover (its StateID's, sinit) */
static void ct_initializeState_ColorRecover(GM_CTX) {
    R(4) = 3;
    R(5) = 0;
    R(3) = R(3) + CT_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80778810: dContinue_c::executeState_ColorRecover (its StateID's, sinit) */
static void ct_executeState_ColorRecover(GM_CTX) {
    I2_FN(0x80778810u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778830u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CT_STATE);
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CT_SID_ENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80778854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80778870: dContinue_c::finalizeState_ColorRecover (its StateID's, sinit) */
static void ct_finalizeState_ColorRecover(GM_CTX) {
    return;
}

/* 0x80778880: dContinue_c::initializeState_EndWait (its StateID's, sinit) */
static void ct_initializeState_EndWait(GM_CTX) {
    R(4) = 300;
    R(0) = 30;
    gm_set_u32(R(3) + 716, R(4));
    gm_set_u32(R(3) + 720, R(0));
}

/* 0x807788A0: dContinue_c::executeState_EndWait (its StateID's, sinit) */
static void ct_executeState_EndWait(GM_CTX) {
    I2_FN(0x807788A0u);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 720);
    if (CMPS(R(5), 0) != 0) {
        R(4) = gm_u32(R(3) + 716);
        R(0) = R(5) - 1;
        gm_set_u32(R(3) + 720, R(0));
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 716, R(0));
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807788F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 716);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(30) + 716, R(0));
        }
    }
    R(3) = gm_u32(R(30) + 716);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 716, R(0));
        return;
    }
    NV_R(31, 0x80430000u);
    R(4) = 817;
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x8077893Cu, CheckIfPlayingSound_80196600);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) - 23416);
        R(4) = 888;
        BL(0x80778950u, CheckIfPlayingSound_80196600);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(31) - 23416);
            R(4) = 1029;
            BL(0x80778964u, CheckIfPlayingSound_80196600);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) - 23416);
                R(4) = 959;
                BL(0x80778978u, CheckIfPlayingSound_80196600);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u8(R(30) + 736);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(30) + 727, (uint8_t)R(0));
                        R(3) = R(30) + CT_STATE;
                        R(12) = gm_u32(R(30) + CT_STATE);
                        R(4) = CT_SID_STARTWAIT;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807789B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(30) + CT_STATE);
                        R(3) = R(30) + CT_STATE;
                        R(12) = gm_u32(R(12) + 24);
                        R(4) = CT_SID_EXITANIMEENDWAIT;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x807789D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x807789F0: dContinue_c::finalizeState_EndWait (its StateID's, sinit) */
static void ct_finalizeState_EndWait(GM_CTX) {
    I2_FN(0x807789F0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80778A1Cu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 680);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = (int8_t)R(0);
        BL(0x80778A38u, hle_fn_800CE310);
        NV_R(30, R(30) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80778A70: dContinue_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ct_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 4;
    R(5) = 0;
    R(3) = R(3) + CT_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80778A80: dContinue_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ct_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80778A80u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778AA0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CT_STATE);
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CT_SID_BLACKEXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80778AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80778AE0: dContinue_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ct_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80778AF0: dContinue_c::initializeState_BlackExitAnimeEndWait (its StateID's, sinit) */
static void ct_initializeState_BlackExitAnimeEndWait(GM_CTX) {
    R(4) = 6;
    R(5) = 0;
    R(3) = R(3) + CT_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80778B00: dContinue_c::executeState_BlackExitAnimeEndWait (its StateID's, sinit) */
static void ct_executeState_BlackExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80778B00u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CT_LAYOUT;
    BL(0x80778B20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 727, (uint8_t)R(0));
        R(3) = R(31) + CT_STATE;
        R(12) = gm_u32(R(31) + CT_STATE);
        R(4) = CT_SID_STARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80778B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80778B60: dContinue_c::finalizeState_BlackExitAnimeEndWait (its StateID's, sinit) */
static void ct_finalizeState_BlackExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80778B70: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ct_stateFct_build(GM_CTX) {
    I2_FN(0x80778B70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80778BA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80778BD0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ct_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80778BE0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ct_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C00: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ct_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C20: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ct_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C40: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x5C) */
static void ct_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C50: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x64) */
static void ct_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C60: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x6C) */
static void ct_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C70: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x70) */
static void ct_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C80: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x74) */
static void ct_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778C90: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x78) */
static void ct_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778CA0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940780 + 0x7C) */
static void ct_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80778D40: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ct_sinit(GM_CTX) {
    I2_FN(0x80778D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(29, CT_PROFILE);
    R(3) = R(29) + 1352;
    NV_R(27, gm_u32(R(29) + 1352));
    R(6) = R(29) + 1364;
    R(5) = R(29) + 1376;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, CT_BSS_11D8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1748;
    R(10) = gm_u32(R(29) + 1364);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1376);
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
    BL(0x80778DC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 392));
    NV_R(30, CT_DATA_0C18);
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) - 27232;
    R(10) = gm_u32(sp + 380);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x80778E2Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1388;
    R(6) = R(29) + 1400;
    R(5) = R(29) + 1412;
    NV_R(27, gm_u32(R(29) + 1388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1780;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1412);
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
    BL(0x80778E8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x80778EE8u, __register_global_object_8076D820);
    R(3) = R(29) + 1424;
    R(6) = R(29) + 1436;
    R(5) = R(29) + 1448;
    NV_R(27, gm_u32(R(29) + 1424));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1824;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1436);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1448);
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
    BL(0x80778F48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x80778FA4u, __register_global_object_8076D820);
    R(3) = R(29) + 1460;
    R(6) = R(29) + 1472;
    R(5) = R(29) + 1484;
    NV_R(27, gm_u32(R(29) + 1460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1484);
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
    BL(0x80779004u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x80779060u, __register_global_object_8076D820);
    R(3) = R(29) + 1496;
    R(6) = R(29) + 1508;
    R(5) = R(29) + 1520;
    NV_R(27, gm_u32(R(29) + 1496));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1908;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1508);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1520);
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
    BL(0x807790C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8077911Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1532;
    R(6) = R(29) + 1544;
    R(5) = R(29) + 1556;
    NV_R(27, gm_u32(R(29) + 1532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1948;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1556);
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
    BL(0x8077917Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807791D8u, __register_global_object_8076D820);
    R(3) = R(29) + 1568;
    R(6) = R(29) + 1580;
    R(5) = R(29) + 1592;
    NV_R(27, gm_u32(R(29) + 1568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1988;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1580);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1592);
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
    BL(0x80779238u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80779294u, __register_global_object_8076D820);
    R(3) = R(29) + 1604;
    R(6) = R(29) + 1616;
    R(5) = R(29) + 1628;
    NV_R(27, gm_u32(R(29) + 1604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1628);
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
    BL(0x807792F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80779350u, __register_global_object_8076D820);
    R(3) = R(29) + 1640;
    R(6) = R(29) + 1652;
    R(5) = R(29) + 1664;
    NV_R(27, gm_u32(R(29) + 1640));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2060;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1652);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1664);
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
    BL(0x807793B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8077940Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1676;
    R(6) = R(29) + 1688;
    R(5) = R(29) + 1700;
    NV_R(27, gm_u32(R(29) + 1676));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1688);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1700);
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
    BL(0x8077946Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 27232;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807794C8u, __register_global_object_8076D820);
    R(3) = R(29) + 1712;
    R(6) = R(29) + 1724;
    R(5) = R(29) + 1736;
    NV_R(27, gm_u32(R(29) + 1712));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1724);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1736);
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
    BL(0x80779528u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 27232;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 640;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 656, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80779584u, __register_global_object_8076D820);
    R(11) = sp + 432;
}

/* 0x80779690: the profile's build (COURSE_CLEAR): new dCourseClear_c */
static void cc_build(GM_CTX) {
    I2_FN(0x80779690u);
    R(3) = 888;
    BL(0x807796A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807796B0u, hle_fn_2_BF10);
    }
}

/* 0x807796C0: dCourseClear_c::dCourseClear_c (by use: the build's constructor, the vtable 0x80940F80) */
static void cc_ctor(GM_CTX) {
    I2_FN(0x807796C0u);
    NV_R(29, R(3));
    BL(0x807796E0u, __ct__7dBase_cFv_8006C420);
    R(3) = R(29) + CC_LAYOUT;
    R(4) = CC_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x807796F4u, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(30, R(29) + 520);
    R(3) = R(30);
    BL(0x80779700u, hle___ct__Q23EGG6EffectFv);
    NV_R(31, 0);
    R(3) = LEVEL_EFFECT_VT;
    R(10) = CC_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CC_STATE_FCT_VT;
    R(7) = CC_STATE_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(5) = R(29) + 824;
    R(4) = R(29) + 820;
    R(3) = R(29) + CC_STATE_MGR;
    gm_set_u32(R(30) + 276, R(31));
    R(6) = CC_SID_ONSATGESETUP;
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(29) + CC_STATE, R(10));
    gm_set_u32(R(29) + 820, R(9));
    gm_set_u32(R(29) + 824, R(8));
    gm_set_u32(R(29) + 828, R(7));
    gm_set_u32(R(29) + 832, R(29));
    gm_set_u32(R(29) + 836, R(31));
    BL(0x80779778u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(29) + 884, (uint8_t)R(31));
    R(3) = CC_VTABLE2;
    gm_set_u32(R(29) + CC_STATE, R(3));
    R(3) = R(29);
}

/* 0x807797B0: an mEf::levelEffect_c's destructor (this, flags): the vtable 0x80329958, cleanup, EGG::Effect (by use) */
static void cc_levelEffect_dtor(GM_CTX) {
    I2_FN(0x807797B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(3) + 0, R(4));
        BL(0x807797E4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x807797F8u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80779808u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80779830: sFState_c<dCourseClear_c>'s destructor (this, flags; vtable 0x80941048) (by use) */
static void cc_state_dtor(GM_CTX) {
    I2_FN(0x80779830u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80779858u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80779870: sFStateFct_c<dCourseClear_c>'s destructor (this, flags; vtable 0x80941030) (by use) */
static void cc_stateFct_dtor(GM_CTX) {
    I2_FN(0x80779870u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80779898u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807798B0: dStateMgr_c<dCourseClear_c>'s destructor (this, flags; vtable 0x80941000) (by use) */
static void cc_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807798B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807798E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807798F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80779910: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void cc_sw_dtor(GM_CTX) {
    I2_FN(0x80779910u);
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
            BL(0x80779948u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80779958u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80779980: dCourseClear_c::dtor (vtable 0x80940F80 + 0x48) */
static void cc_dtor(GM_CTX) {
    I2_FN(0x80779980u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x330u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807799C4u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x208u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x807799E0u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x807799F4u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + CC_LAYOUT;
    R(4) = -1;
    BL(0x80779A00u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80779A0Cu, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80779A1Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80779A40: dCourseClear_c::create (vtable 0x80940F80 + 0x8) */
static void cc_create(GM_CTX) {
    I2_FN(0x80779A40u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80779A6Cu, hle_fn_2_C310);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = gm_u32(R(31) + 876);
    R(4) = 1;
    R(0) = 0;
    R(3) = R(31) + CC_LAYOUT;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 884, (uint8_t)R(4));
    gm_set_u8(R(31) + 885, (uint8_t)R(0));
    gm_set_u8(R(31) + 886, (uint8_t)R(0));
    BL(0x80779AA8u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = 1;
}

/* 0x80779AC0: the layout: its archive (the name built with strncat), animations, groups, panes .. (EmbedLayout_c) (by use) */
static void cc_initLayout(GM_CTX) {
    I2_FN(0x80779AC0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    NV_R(31, CC_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 684;
    R(3) = R(3) + CC_LAYOUT;
    BL(0x80779AF0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = 100;
    BL(0x80779B10u, memset_800046B4);
    R(3) = sp + 8;
    R(4) = R(31) + 712;
    R(5) = 99;
    BL(0x80779B20u, strncat_802E1A68);
    BL(0x80779B24u, fn_800B4600);
    R(0) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_14 = 0;
    int skip_15 = 0;
    int skip_16 = 0;
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_14 = 1;
        }
        if (!skip_14) {
            if (CMPS(R(0), 5) == 0) {
                skip_15 = 1;
            }
            if (!skip_15) {
                if (CMPS(R(0), 4) == 0) {
                    skip_16 = 1;
                }
                if (!skip_16) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 724;
                    R(5) = 99;
                    BL(0x80779B58u, strncat_802E1A68);
                    skip_17 = 1;
                }
            }
        }
    }
    if (!skip_17) {
        if (!skip_16) {
            if (!skip_15) {
                if (!skip_14) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 736;
                    R(5) = 99;
                    BL(0x80779B6Cu, strncat_802E1A68);
                    skip_17 = 1;
                }
                if (!skip_17) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 748;
                    R(5) = 99;
                    BL(0x80779B80u, strncat_802E1A68);
                    skip_17 = 1;
                }
            }
            if (!skip_17) {
                R(3) = sp + 8;
                R(4) = R(31) + 760;
                R(5) = 99;
                BL(0x80779B94u, strncat_802E1A68);
                skip_17 = 1;
            }
        }
        if (!skip_17) {
            R(3) = sp + 8;
            R(4) = R(31) + 772;
            R(5) = 99;
            BL(0x80779BA8u, strncat_802E1A68);
        }
    }
    R(3) = sp + 8;
    R(4) = R(31) + 784;
    R(5) = 99;
    BL(0x80779BB8u, strncat_802E1A68);
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + CC_LAYOUT;
    R(4) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80779BD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80779BD8u, fn_800B4600);
    R(0) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_18 = 0;
    int skip_19 = 0;
    int skip_20 = 0;
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_18 = 1;
        }
        if (!skip_18) {
            if (CMPS(R(0), 5) == 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                if (CMPS(R(0), 4) == 0) {
                    skip_20 = 1;
                }
                if (!skip_20) {
                    R(3) = R(30) + CC_LAYOUT;
                    R(4) = R(31) + 116;
                    R(5) = 3;
                    BL(0x80779C0Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_21 = 1;
                }
            }
        }
    }
    if (!skip_21) {
        if (!skip_20) {
            if (!skip_19) {
                if (!skip_18) {
                    R(3) = R(30) + CC_LAYOUT;
                    R(4) = R(31) + 236;
                    R(5) = 3;
                    BL(0x80779C20u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_21 = 1;
                }
                if (!skip_21) {
                    R(3) = R(30) + CC_LAYOUT;
                    R(4) = R(31) + 356;
                    R(5) = 3;
                    BL(0x80779C34u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_21 = 1;
                }
            }
            if (!skip_21) {
                R(3) = R(30) + CC_LAYOUT;
                R(4) = R(31) + 476;
                R(5) = 3;
                BL(0x80779C48u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                skip_21 = 1;
            }
        }
        if (!skip_21) {
            R(3) = R(30) + CC_LAYOUT;
            R(4) = R(31) + 596;
            R(5) = 3;
            BL(0x80779C5Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        }
    }
    R(3) = R(30) + CC_LAYOUT;
    R(4) = R(31) + 648;
    R(6) = 3;
    R(5) = CC_RO_3FD8;
    BL(0x80779C74u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + CC_LAYOUT;
    BL(0x80779C7Cu, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(30) + 876, R(3));
    R(3) = R(30) + CC_LAYOUT;
    R(4) = R(31) + 680;
    R(5) = R(30) + 880;
    R(6) = 1;
    BL(0x80779C94u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = 1;
}

/* 0x80779CB0: dCourseClear_c::execute (vtable 0x80940F80 + 0x20) */
static void cc_execute(GM_CTX) {
    I2_FN(0x80779CB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 885);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 816; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80779CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + CC_LAYOUT;
            BL(0x80779CF4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + CC_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80779D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80779D10u, hle_fn_2_C5E0);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80779D30: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x60) */
static void cc_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80779D40: dCourseClear_c::draw (vtable 0x80940F80 + 0x2C) */
static void cc_draw(GM_CTX) {
    I2_FN(0x80779D40u);
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 885);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x80779D6Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80779D80: dCourseClear_c::doDelete (vtable 0x80940F80 + 0x14) */
static void cc_doDelete(GM_CTX) {
    R(3) = R(3) + CC_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80779D90: probably the effect's position from a pane (GetPosForLayoutEffect) (by use) */
static void cc_effectPos(GM_CTX) {
    I2_FN(0x80779D90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_3FE4);
    R(4) = 0;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 880));
    R(3) = sp + 8;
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
    BL(0x80779E38u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(12) = gm_u32(R(29) + 520);
    R(3) = R(29) + 520;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = CC_DATA_0F68;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80779E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80779E80: dCourseClear_c::initializeState_OnSatgeSetup (its StateID's, sinit) */
static void cc_initializeState_OnSatgeSetup(GM_CTX) {
    return;
}

/* 0x80779E90: dCourseClear_c::executeState_OnSatgeSetup (its StateID's, sinit) */
static void cc_executeState_OnSatgeSetup(GM_CTX) {
    { uint32_t ea_ = R(3) + CC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CC_SID_ONSATGEANIMEENDCHECK;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80779EB0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x68) */
static void cc_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80779EC0: dCourseClear_c::finalizeState_OnSatgeSetup (its StateID's, sinit) */
static void cc_finalizeState_OnSatgeSetup(GM_CTX) {
    return;
}

/* 0x80779ED0: dCourseClear_c::initializeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void cc_initializeState_OnSatgeAnimeEndCheck(GM_CTX) {
    R(6) = gm_u32(R(3) + 876);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + CC_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80779F00: dCourseClear_c::executeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void cc_executeState_OnSatgeAnimeEndCheck(GM_CTX) {
    I2_FN(0x80779F00u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CC_LAYOUT;
    BL(0x80779F20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CC_STATE);
        R(3) = R(31) + CC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CC_SID_DISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x80779F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80779F60: dCourseClear_c::finalizeState_OnSatgeAnimeEndCheck (its StateID's, sinit) */
static void cc_finalizeState_OnSatgeAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x80779F70: dCourseClear_c::initializeState_Disp (its StateID's, sinit) */
static void cc_initializeState_Disp(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 886, (uint8_t)R(0));
    R(4) = 1;
    R(3) = R(3) + CC_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x80779F90: dCourseClear_c::executeState_Disp (its StateID's, sinit) */
static void cc_executeState_Disp(GM_CTX) {
    R(0) = gm_u8(R(3) + 886);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + CC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CC_SID_EXITANIMEENDCHECK;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80779FB4: (empty) (by use) */
static void cc_noop(GM_CTX) {
    return;
}

/* 0x80779FC0: dCourseClear_c::finalizeState_Disp (its StateID's, sinit) */
static void cc_finalizeState_Disp(GM_CTX) {
    return;
}

/* 0x80779FD0: dCourseClear_c::initializeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void cc_initializeState_ExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x80779FD0u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + CC_LAYOUT;
    BL(0x80779FF0u, hle_fn_800C9490);
    R(3) = R(31) + CC_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x8077A000u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8077A020: dCourseClear_c::executeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void cc_executeState_ExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x8077A020u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CC_LAYOUT;
    BL(0x8077A040u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 886, (uint8_t)R(0));
        R(3) = R(31) + CC_STATE;
        gm_set_u8(R(31) + 885, (uint8_t)R(0));
        R(4) = CC_SID_GOALDEMOENDWAIT;
        R(12) = gm_u32(R(31) + CC_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077A070u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077A090: dCourseClear_c::finalizeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void cc_finalizeState_ExitAnimeEndCheck(GM_CTX) {
    return;
}

/* 0x8077A0A0: dCourseClear_c::initializeState_GoalDeMoEndWait (its StateID's, sinit) */
static void cc_initializeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x8077A0B0: dCourseClear_c::executeState_GoalDeMoEndWait (its StateID's, sinit) */
static void cc_executeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x8077A0C0: dCourseClear_c::finalizeState_GoalDeMoEndWait (its StateID's, sinit) */
static void cc_finalizeState_GoalDeMoEndWait(GM_CTX) {
    return;
}

/* 0x8077A0D0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void cc_stateFct_build(GM_CTX) {
    I2_FN(0x8077A0D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077A100u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077A130: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void cc_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077A140: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void cc_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A160: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void cc_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A180: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void cc_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1A0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x5C) */
static void cc_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1B0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x64) */
static void cc_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1C0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x6C) */
static void cc_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1D0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x70) */
static void cc_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1E0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x74) */
static void cc_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A1F0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x78) */
static void cc_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A200: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80940F80 + 0x7C) */
static void cc_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077A2A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cc_sinit(GM_CTX) {
    I2_FN(0x8077A2A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, CC_PROFILE);
    R(3) = R(29) + 1168;
    NV_R(27, gm_u32(R(29) + 1168));
    R(6) = R(29) + 1180;
    R(5) = R(29) + 1192;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, CC_BSS_1498);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1348;
    R(10) = gm_u32(R(29) + 1180);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1192);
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
    BL(0x8077A324u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, CC_DATA_1260);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 22880;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x8077A38Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1204;
    R(6) = R(29) + 1216;
    R(5) = R(29) + 1228;
    NV_R(27, gm_u32(R(29) + 1204));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1388;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1228);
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
    BL(0x8077A3ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 22880;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8077A448u, __register_global_object_8076D820);
    R(3) = R(29) + 1240;
    R(6) = R(29) + 1252;
    R(5) = R(29) + 1264;
    NV_R(27, gm_u32(R(29) + 1240));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1436;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1252);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1264);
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
    BL(0x8077A4A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 22880;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8077A504u, __register_global_object_8076D820);
    R(3) = R(29) + 1276;
    R(6) = R(29) + 1288;
    R(5) = R(29) + 1300;
    NV_R(27, gm_u32(R(29) + 1276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1300);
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
    BL(0x8077A564u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 22880;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8077A5C0u, __register_global_object_8076D820);
    R(3) = R(29) + 1312;
    R(6) = R(29) + 1324;
    R(5) = R(29) + 1336;
    NV_R(27, gm_u32(R(29) + 1312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1336);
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
    BL(0x8077A620u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 22880;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 256;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077A67Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x8077A790: the profile's build (COURSE_SELECT_MENU): new dCourseSelectMenu_c */
static void sm_build(GM_CTX) {
    I2_FN(0x8077A790u);
    R(3) = 632;
    BL(0x8077A7A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8077A7B0u, hle_fn_2_D010);
    }
}

/* 0x8077A7C0: dCourseSelectMenu_c::dCourseSelectMenu_c (by use: the build's constructor, the vtable 0x809415E8) */
static void sm_ctor(GM_CTX) {
    I2_FN(0x8077A7C0u);
    NV_R(30, R(3));
    BL(0x8077A7DCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + SM_LAYOUT;
    R(4) = SM_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8077A7F0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = SM_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = SM_STATE_FCT_VT;
    R(7) = SM_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + SM_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + SM_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = SM_SID_INITWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8077A844u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 624, (uint8_t)R(31));
    R(3) = SM_VTABLE2;
    gm_set_u32(R(30) + SM_STATE, R(3));
    R(3) = R(30);
}

/* 0x8077A870: sFState_c<dCourseSelectMenu_c>'s destructor (this, flags; vtable 0x809416B0) (by use) */
static void sm_state_dtor(GM_CTX) {
    I2_FN(0x8077A870u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077A898u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8077A8B0: sFStateFct_c<dCourseSelectMenu_c>'s destructor (this, flags; vtable 0x80941698) (by use) */
static void sm_stateFct_dtor(GM_CTX) {
    I2_FN(0x8077A8B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077A8D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8077A8F0: dStateMgr_c<dCourseSelectMenu_c>'s destructor (this, flags; vtable 0x80941668) (by use) */
static void sm_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8077A8F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8077A924u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077A934u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8077A950: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void sm_sw_dtor(GM_CTX) {
    I2_FN(0x8077A950u);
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
            BL(0x8077A988u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077A998u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8077A9C0: dCourseSelectMenu_c::dtor (vtable 0x809415E8 + 0x48) */
static void sm_dtor(GM_CTX) {
    I2_FN(0x8077A9C0u);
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
                BL(0x8077AA00u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + SM_LAYOUT;
    R(4) = -1;
    BL(0x8077AA0Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8077AA18u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077AA28u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8077AA50: dCourseSelectMenu_c::create (vtable 0x809415E8 + 0x8) */
static void sm_create(GM_CTX) {
    I2_FN(0x8077AA50u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077AA84u, hle_fn_2_D400);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x8077AAA4u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, R(3));
    BL(0x8077AAACu, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u8(R(30) + 2);
    NV_R(31, R(3));
    NV_R(30, 7);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 4);
    }
    BL(0x8077AAC8u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = gm_u32(R(29) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(29) + 604);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(29) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(29) + 604);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(3) = gm_u32(R(29) + 608);
    R(4) = R(31);
    R(6) = R(30);
    R(5) = 2;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8077AB3Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(29) + 612);
    R(4) = R(31);
    R(6) = R(30);
    R(5) = 2;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8077AB58u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(7) = gm_u32(R(29) + 580);
    R(5) = 3;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(29) + 124, (uint8_t)R(5));
    gm_set_u8(R(29) + 624, (uint8_t)R(4));
    gm_set_u8(R(29) + 625, (uint8_t)R(0));
    gm_set_u8(R(29) + 626, (uint8_t)R(0));
    gm_set_u8(R(29) + 627, (uint8_t)R(0));
}

/* 0x8077ABB0: the layout: its archive, animations, groups, pictures and text boxes (EmbedLayout_c) (by use) */
static void sm_initLayout(GM_CTX) {
    I2_FN(0x8077ABB0u);
    R(5) = 0;
    NV_R(31, SM_DATA_1298);
    NV_R(30, R(3));
    R(4) = R(31) + 780;
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077ABE0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 816;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077AC0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 316;
        R(5) = 7;
        BL(0x8077AC1Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 404;
        R(6) = 19;
        R(5) = SM_RO_3FE8;
        BL(0x8077AC34u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + SM_LAYOUT;
        BL(0x8077AC3Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 552;
        R(5) = R(30) + 584;
        R(6) = 6;
        BL(0x8077AC54u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 616;
        R(5) = R(30) + 608;
        R(6) = 2;
        BL(0x8077AC68u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + SM_LAYOUT;
        R(4) = R(31) + 752;
        R(6) = 2;
        R(5) = SM_RO_4034;
        R(7) = 7;
        BL(0x8077AC84u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x8077ACA0: dCourseSelectMenu_c::preExecute (vtable 0x809415E8 + 0x24) */
static void sm_preExecute(GM_CTX) {
    I2_FN(0x8077ACA0u);
    BL(0x8077ACB0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x8077ACC8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8077ACE0: dCourseSelectMenu_c::execute (vtable 0x809415E8 + 0x20) */
static void sm_execute(GM_CTX) {
    I2_FN(0x8077ACE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 625);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077AD10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + SM_LAYOUT;
        BL(0x8077AD18u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + SM_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077AD2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8077AD50: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x60) */
static void sm_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077AD60: dCourseSelectMenu_c::draw (vtable 0x809415E8 + 0x2C) */
static void sm_draw(GM_CTX) {
    I2_FN(0x8077AD60u);
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 625);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8077AD8Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8077ADA0: dCourseSelectMenu_c::doDelete (vtable 0x809415E8 + 0x14) */
static void sm_doDelete(GM_CTX) {
    R(3) = R(3) + SM_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8077ADB0: probably the cursor's animations by the choice (+ 616; the table at 0x80934050) (by use) */
static void sm_setCursor(GM_CTX) {
    R(0) = gm_u8(R(3) + 628);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 628, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(3) + 616);
    R(6) = SM_RO_4050;
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = 0;
    R(0) = gm_u32(R(6) + R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 584);
    SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0(ctx, base); return;
}

/* 0x8077ADF0: dCourseSelectMenu_c::initializeState_InitWait (its StateID's, sinit) */
static void sm_initializeState_InitWait(GM_CTX) {
    return;
}

/* 0x8077AE00: dCourseSelectMenu_c::executeState_InitWait (its StateID's, sinit) */
static void sm_executeState_InitWait(GM_CTX) {
    I2_FN(0x8077AE00u);
    NV_R(30, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077AE20u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    NV_R(31, 2);
    for (;;) {
        R(4) = R(31);
        R(3) = R(30) + SM_LAYOUT;
        R(5) = 0;
        BL(0x8077AE34u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 5) > 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + SM_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077AE50u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 0;
    gm_set_u8(R(30) + 626, (uint8_t)R(0));
    R(5) = gm_u32(R(30) + 580);
    R(3) = R(30) + SM_STATE;
    R(0) = gm_u8(R(5) + 187);
    R(4) = SM_SID_OPENANIMEENDWAIT;
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + SM_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077AE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077AEA0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x68) */
static void sm_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077AEB0: dCourseSelectMenu_c::finalizeState_InitWait (its StateID's, sinit) */
static void sm_finalizeState_InitWait(GM_CTX) {
    return;
}

/* 0x8077AEC0: dCourseSelectMenu_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void sm_initializeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077AED0: dCourseSelectMenu_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void sm_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8077AED0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077AEF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SM_STATE);
        R(3) = R(31) + SM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SM_SID_BUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077AF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077AF30: dCourseSelectMenu_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void sm_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    gm_set_u32(R(3) + 616, R(4));
    gm_set_u32(R(3) + 620, R(0));
}

/* 0x8077AF50: dCourseSelectMenu_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sm_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x8077AF50u);
    NV_R(31, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077AF6Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u32(R(31) + 620);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = 0x80430000u;
        R(4) = 120;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8077AF8Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(4) = gm_u32(R(31) + 620);
        R(3) = R(31) + SM_LAYOUT;
        R(5) = 0;
        R(4) = R(4) + 14;
        BL(0x8077AFA0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 616);
    R(3) = R(31) + SM_LAYOUT;
    gm_set_u32(R(31) + 620, R(4));
    R(5) = 0;
    R(4) = R(4) + 2;
    BL(0x8077AFB8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8077AFD0: dCourseSelectMenu_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sm_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x8077AFD0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077AFF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SM_STATE);
        R(3) = R(31) + SM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SM_SID_PAUSEDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077B014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077B030: dCourseSelectMenu_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sm_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077B040: dCourseSelectMenu_c::initializeState_PauseDisp (its StateID's, sinit) */
static void sm_initializeState_PauseDisp(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 628, (uint8_t)R(0));
}

/* 0x8077B050: dCourseSelectMenu_c::executeState_PauseDisp (its StateID's, sinit) */
static void sm_executeState_PauseDisp(GM_CTX) {
    I2_FN(0x8077B050u);
    R(4) = 0x80430000u;
    NV_R(31, SM_BSS_15D8);
    NV_R(30, R(3));
    NV_R(29, 0);
    R(0) = gm_u8(R(3) + 627);
    NV_R(28, gm_u32(GAMEKEY_P));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(3) + 626, (uint8_t)R(29));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    BL(0x8077B098u, hle_fn_2_D600);
    R(3) = 0x80430000u;
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(28) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(3) = gm_u32(R(3) + 28);
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 616);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 616, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 3;
            gm_set_u32(R(30) + 616, R(0));
        }
        R(12) = gm_u32(R(30) + SM_STATE);
        R(3) = R(30) + SM_STATE;
        R(4) = R(31) + 160;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077B0E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 616);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 616, R(0));
        if (CMPS(R(0), 4) >= 0) {
            gm_set_u32(R(30) + 616, R(29));
        }
        R(12) = gm_u32(R(30) + SM_STATE);
        R(3) = R(30) + SM_STATE;
        R(4) = R(31) + 160;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077B124u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = R(3) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        BL(0x8077B138u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80430000u;
            R(4) = 2304;
            R(3) = gm_u32(R(3) - 23448);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077B178u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0x80430000u;
                R(4) = 121;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8077B194u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(12) = gm_u32(R(30) + SM_STATE);
                R(3) = R(30) + SM_STATE;
                R(4) = R(31) + 288;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8077B1ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    R(12) = gm_u32(R(30) + SM_STATE);
    R(3) = R(30) + SM_STATE;
    R(4) = R(31) + 352;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077B158u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077B1D0: dCourseSelectMenu_c::finalizeState_PauseDisp (its StateID's, sinit) */
static void sm_finalizeState_PauseDisp(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 4;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x8077B1E0: dCourseSelectMenu_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void sm_initializeState_HitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 616);
    R(5) = 0;
    R(3) = R(3) + SM_LAYOUT;
    R(4) = R(4) + 10;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x8077B200: dCourseSelectMenu_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void sm_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077B200u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077B220u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 626, (uint8_t)R(0));
        R(3) = R(31) + SM_STATE;
        R(12) = gm_u32(R(31) + SM_STATE);
        R(4) = SM_SID_CLOUSEANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077B24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077B260: dCourseSelectMenu_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void sm_finalizeState_HitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077B270: dCourseSelectMenu_c::initializeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void sm_initializeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x8077B270u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 122;
    BL(0x8077B298u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + SM_LAYOUT;
    BL(0x8077B2A0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + SM_LAYOUT;
    R(4) = 18;
    R(5) = 0;
    BL(0x8077B2B0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8077B2D0: dCourseSelectMenu_c::executeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void sm_executeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x8077B2D0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SM_LAYOUT;
    BL(0x8077B2F0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 625, (uint8_t)R(0));
        R(5) = gm_u32(R(31) + 580);
        R(3) = R(31) + SM_STATE;
        R(0) = gm_u8(R(5) + 187);
        R(4) = SM_SID_INITWAIT;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + SM_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077B32Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077B340: dCourseSelectMenu_c::finalizeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void sm_finalizeState_ClouseAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077B350: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x5C) */
static void sm_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B360: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x64) */
static void sm_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B370: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void sm_stateFct_build(GM_CTX) {
    I2_FN(0x8077B370u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077B3A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077B3D0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void sm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077B3E0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void sm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B400: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void sm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B420: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void sm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B440: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x6C) */
static void sm_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B450: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x70) */
static void sm_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B460: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x74) */
static void sm_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B470: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x78) */
static void sm_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B480: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809415E8 + 0x7C) */
static void sm_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077B520: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sm_sinit(GM_CTX) {
    I2_FN(0x8077B520u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(4) = SM_RO_3FE8;
    R(3) = 0x80430000u;
    NV_R(29, SM_DATA_1298);
    LFS(2, R(4) + 120);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 124);
    LFS(0, R(4) + 128);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, SM_BSS_15D8);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_SM_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 224, 2);
    R(3) = 0;
    STFS(sp + 228, 1);
    STFS(sp + 232, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8077B594u, __register_global_object_8076D820);
    R(7) = R(29) + 1200;
    R(6) = R(29) + 1212;
    R(5) = R(29) + 1224;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 1416;
    NV_R(27, gm_u32(R(29) + 1200));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1212);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1224);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x8077B600u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, SM_DATA_1938);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) - 17840;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077B668u, __register_global_object_8076D820);
    R(3) = R(29) + 1236;
    R(6) = R(29) + 1248;
    R(5) = R(29) + 1260;
    NV_R(27, gm_u32(R(29) + 1236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 1248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1260);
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
    BL(0x8077B6C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 17840;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077B724u, __register_global_object_8076D820);
    R(3) = R(29) + 1272;
    R(6) = R(29) + 1284;
    R(5) = R(29) + 1296;
    NV_R(27, gm_u32(R(29) + 1272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 1284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1296);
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
    BL(0x8077B784u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 17840;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077B7E0u, __register_global_object_8076D820);
    R(3) = R(29) + 1308;
    R(6) = R(29) + 1320;
    R(5) = R(29) + 1332;
    NV_R(27, gm_u32(R(29) + 1308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 1320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1332);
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
    BL(0x8077B840u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 17840;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077B89Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1344;
    R(6) = R(29) + 1356;
    R(5) = R(29) + 1368;
    NV_R(27, gm_u32(R(29) + 1344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 288;
    R(10) = gm_u32(R(29) + 1356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1368);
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
    BL(0x8077B8FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 288;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 17840;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 272;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077B958u, __register_global_object_8076D820);
    R(3) = R(29) + 1380;
    R(6) = R(29) + 1392;
    R(5) = R(29) + 1404;
    NV_R(27, gm_u32(R(29) + 1380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 352;
    R(10) = gm_u32(R(29) + 1392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1404);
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
    BL(0x8077B9B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 352;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 17840;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 336;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 352, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077BA14u, __register_global_object_8076D820);
    R(11) = sp + 272;
}

/* 0x8077BA30: the unit's static ForceInCourseList_t (0x809412A8) destroyed (by use) */
static void sm_destroyForceList(GM_CTX) {
    R(3) = SM_DATA_12A8;
    R(5) = 36;
    R(4) = FN_CO_FORCEINCOURSELIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x8077BB40: the profile's build (COURSE_TIME_UP): new dCourseTimeUp_c */
static void tu_build(GM_CTX) {
    I2_FN(0x8077BB40u);
    R(3) = 904;
    BL(0x8077BB54u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8077BB60u, hle_fn_2_E3C0);
    }
}

/* 0x8077BB70: dCourseTimeUp_c::dCourseTimeUp_c (by use: the build's constructor, the vtable 0x80941A60) */
static void tu_ctor(GM_CTX) {
    I2_FN(0x8077BB70u);
    NV_R(29, R(3));
    BL(0x8077BB90u, __ct__7dBase_cFv_8006C420);
    R(3) = R(29) + TU_LAYOUT;
    R(4) = TU_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8077BBA4u, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(30, R(29) + 524);
    R(3) = R(30);
    BL(0x8077BBB0u, hle___ct__Q23EGG6EffectFv);
    NV_R(31, 0);
    R(3) = LEVEL_EFFECT_VT;
    R(10) = TU_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = TU_STATE_FCT_VT;
    R(7) = TU_STATE_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(5) = R(29) + 828;
    R(4) = R(29) + 824;
    R(3) = R(29) + TU_STATE_MGR;
    gm_set_u32(R(30) + 276, R(31));
    R(6) = TU_SID_DISPWAIT;
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(29) + TU_STATE, R(10));
    gm_set_u32(R(29) + 824, R(9));
    gm_set_u32(R(29) + 828, R(8));
    gm_set_u32(R(29) + 832, R(7));
    gm_set_u32(R(29) + 836, R(29));
    gm_set_u32(R(29) + 840, R(31));
    BL(0x8077BC28u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(29) + 888, (uint8_t)R(31));
    R(3) = TU_VTABLE2;
    gm_set_u32(R(29) + TU_STATE, R(3));
    R(3) = R(29);
}

/* 0x8077BC60: sFState_c<dCourseTimeUp_c>'s destructor (this, flags; vtable 0x80941B28) (by use) */
static void tu_state_dtor(GM_CTX) {
    I2_FN(0x8077BC60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077BC88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8077BCA0: sFStateFct_c<dCourseTimeUp_c>'s destructor (this, flags; vtable 0x80941B10) (by use) */
static void tu_stateFct_dtor(GM_CTX) {
    I2_FN(0x8077BCA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077BCC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8077BCE0: dStateMgr_c<dCourseTimeUp_c>'s destructor (this, flags; vtable 0x80941AE0) (by use) */
static void tu_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8077BCE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8077BD14u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077BD24u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8077BD40: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void tu_sw_dtor(GM_CTX) {
    I2_FN(0x8077BD40u);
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
            BL(0x8077BD78u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077BD88u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8077BDB0: dCourseTimeUp_c::dtor (vtable 0x80941A60 + 0x48) */
static void tu_dtor(GM_CTX) {
    I2_FN(0x8077BDB0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x334u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8077BDF4u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x20Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x8077BE10u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x8077BE24u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + TU_LAYOUT;
    R(4) = -1;
    BL(0x8077BE30u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8077BE3Cu, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8077BE4Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8077BE70: dCourseTimeUp_c::create (vtable 0x80941A60 + 0x8) */
static void tu_create(GM_CTX) {
    I2_FN(0x8077BE70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077BE9Cu, hle_fn_2_E750);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 880);
    R(5) = 18;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 128, (uint8_t)R(5));
    gm_set_u8(R(31) + 888, (uint8_t)R(4));
    gm_set_u8(R(31) + 889, (uint8_t)R(0));
    gm_set_u8(R(31) + 890, (uint8_t)R(0));
    gm_set_u32(R(31) + 900, R(0));
}

/* 0x8077BF00: the layout: its archive, animations, groups and text boxes (EmbedLayout_c) (by use) */
static void tu_initLayout(GM_CTX) {
    I2_FN(0x8077BF00u);
    R(5) = 0;
    NV_R(31, TU_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 168;
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077BF30u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 200;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077BF5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 116;
        R(5) = 3;
        BL(0x8077BF6Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 140;
        R(6) = 3;
        R(5) = TU_RO_4078;
        BL(0x8077BF84u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + TU_LAYOUT;
        BL(0x8077BF8Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 880, R(3));
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 164;
        R(5) = R(30) + 884;
        R(6) = 1;
        BL(0x8077BFA4u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x8077BFC0: dCourseTimeUp_c::preExecute (vtable 0x80941A60 + 0x24) */
static void tu_preExecute(GM_CTX) {
    I2_FN(0x8077BFC0u);
    BL(0x8077BFD0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x8077BFE8u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8077BFFCu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8077C020: dCourseTimeUp_c::execute (vtable 0x80941A60 + 0x20) */
static void tu_execute(GM_CTX) {
    I2_FN(0x8077C020u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 889);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 890);
            if (CMPS(R(0), 0) == 0) {
                { uint32_t ea_ = R(3) + 820; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x8077C068u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(31) + TU_LAYOUT;
                BL(0x8077C070u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            }
            R(12) = gm_u32(R(31) + 124);
            R(3) = R(31) + TU_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077C084u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8077C08Cu, hle_fn_2_E960);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8077C0B0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x60) */
static void tu_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C0C0: dCourseTimeUp_c::draw (vtable 0x80941A60 + 0x2C) */
static void tu_draw(GM_CTX) {
    I2_FN(0x8077C0C0u);
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 889);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x8077C0ECu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8077C100: dCourseTimeUp_c::doDelete (vtable 0x80941A60 + 0x14) */
static void tu_doDelete(GM_CTX) {
    R(3) = R(3) + TU_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8077C110: probably the effect's position from a pane (GetPosForLayoutEffect) (by use) */
static void tu_effectPos(GM_CTX) {
    I2_FN(0x8077C110u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_4084);
    R(4) = 0;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 884));
    R(3) = sp + 8;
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
    BL(0x8077C1B8u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(12) = gm_u32(R(29) + 524);
    R(3) = R(29) + 524;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = TU_DATA_1A50;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8077C1E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077C200: dCourseTimeUp_c::initializeState_DispWait (its StateID's, sinit) */
static void tu_initializeState_DispWait(GM_CTX) {
    return;
}

/* 0x8077C210: dCourseTimeUp_c::executeState_DispWait (its StateID's, sinit) */
static void tu_executeState_DispWait(GM_CTX) {
    I2_FN(0x8077C210u);
    R(4) = 80;
    R(0) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 900);
    gm_set_u32(R(3) + 896, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u8(R(3) + 890, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 896, R(5));
    }
    BL(0x8077C248u, hle_getMesRes__10dMessage_cFv);
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 884);
    R(5) = 102;
    R(6) = 21;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8077C264u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(12) = gm_u32(R(31) + TU_STATE);
    R(3) = R(31) + TU_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = TU_SID_OPENANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8077C280u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077C2A0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x68) */
static void tu_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C2B0: dCourseTimeUp_c::finalizeState_DispWait (its StateID's, sinit) */
static void tu_finalizeState_DispWait(GM_CTX) {
    return;
}

/* 0x8077C2C0: dCourseTimeUp_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8077C2C0u);
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077C2DCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + TU_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077C2ECu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 880);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8077C320: dCourseTimeUp_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8077C320u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077C340u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + TU_STATE);
        R(3) = R(31) + TU_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = TU_SID_DISPENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077C364u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077C380: dCourseTimeUp_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077C390: dCourseTimeUp_c::initializeState_DispEndWait (its StateID's, sinit) */
static void tu_initializeState_DispEndWait(GM_CTX) {
    I2_FN(0x8077C390u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077C3B0u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + 892, R(0));
}

/* 0x8077C3D0: dCourseTimeUp_c::executeState_DispEndWait (its StateID's, sinit) */
static void tu_executeState_DispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 892);
    R(0) = gm_u32(R(3) + 896);
    R(4) = R(4) + 1;
    gm_set_u32(R(3) + 892, R(4));
    if (CMPS(R(4), R(0)) < 0) return;
    { uint32_t ea_ = R(3) + TU_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = TU_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C400: (empty) (by use) */
static void tu_noop(GM_CTX) {
    return;
}

/* 0x8077C410: dCourseTimeUp_c::finalizeState_DispEndWait (its StateID's, sinit) */
static void tu_finalizeState_DispEndWait(GM_CTX) {
    return;
}

/* 0x8077C420: dCourseTimeUp_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077C420u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077C440u, hle_fn_800C9490);
    R(3) = R(31) + TU_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x8077C450u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8077C470: dCourseTimeUp_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077C470u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x8077C490u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 889, (uint8_t)R(0));
        R(6) = gm_u32(R(31) + 880);
        R(0) = 1;
        R(3) = R(31) + TU_STATE;
        R(5) = gm_u8(R(6) + 187);
        R(4) = TU_SID_DISPWAIT;
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, (uint8_t)R(5));
        gm_set_u8(R(31) + 890, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + TU_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077C4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077C4F0: dCourseTimeUp_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077C500: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void tu_stateFct_build(GM_CTX) {
    I2_FN(0x8077C500u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077C530u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077C560: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void tu_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077C570: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void tu_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C590: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void tu_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C5B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void tu_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C5D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x5C) */
static void tu_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C5E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x64) */
static void tu_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C5F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x6C) */
static void tu_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C600: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x70) */
static void tu_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C610: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x74) */
static void tu_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C620: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x78) */
static void tu_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C630: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80941A60 + 0x7C) */
static void tu_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077C6D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void tu_sinit(GM_CTX) {
    I2_FN(0x8077C6D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(28, TU_BSS_1768);
    R(0) = gm_u8(R(28) + 256);
    NV_R(29, TU_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 80;
        R(0) = 1;
        st16(base, (R(28) + 0), R(3));
        gm_set_u8(R(28) + 256, (uint8_t)R(0));
    }
    R(3) = R(29) + 592;
    R(6) = R(29) + 604;
    R(5) = R(29) + 616;
    NV_R(27, gm_u32(R(29) + 592));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 736;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 616);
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
    BL(0x8077C770u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, TU_DATA_1CF4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 13776;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 4;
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
    BL(0x8077C7D8u, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 772;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 652);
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
    BL(0x8077C838u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 13776;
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
    BL(0x8077C894u, __register_global_object_8076D820);
    R(3) = R(29) + 664;
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 688);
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
    BL(0x8077C8F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 13776;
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
    BL(0x8077C950u, __register_global_object_8076D820);
    R(3) = R(29) + 700;
    R(6) = R(29) + 712;
    R(5) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 856;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 724);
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
    BL(0x8077C9B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 13776;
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
    BL(0x8077CA0Cu, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mc_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=coincourse) */
enum { MC_OPEN_COIN, MC_OPEN_CONTINUE, MC_OPEN_MENU };
static void mc_test_open(GM_CTX, int which);   /* (below: RT_TEST_MENUS) */
GM_HLE_VOID(fn_2_67C0, A(0), CO_SIZE) { co_build(GM_PASS); }
GM_HLE_VOID(fn_2_67F0, A(0), CO_SIZE) { co_ctor(GM_PASS); }
GM_HLE_INT (fn_2_6920, A(0), CO_SIZE) { co_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_6960, A(0), CO_SIZE) { co_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_69A0, A(0), CO_SIZE) { co_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_6A00, A(0), CO_SIZE) { co_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_6A70, A(0), CO_SIZE) { co_dtor(GM_PASS); }
GM_HLE_INT (fn_2_6B10, A(0), CO_SIZE) { co_create(GM_PASS); }
GM_HLE_INT (fn_2_6DD0, A(0), CO_SIZE) { co_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_6EC0, A(0), CO_SIZE) { mc_test_open(GM_PASS, MC_OPEN_COIN); co_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_6F00, A(0), CO_SIZE) { co_execute(GM_PASS); }
GM_HLE_VOID(fn_2_6F80, A(0), CO_SIZE) { co_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_6F90, A(0), CO_SIZE) { co_draw(GM_PASS); }
GM_HLE_INT (fn_2_6FD0, A(0), CO_SIZE) { co_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_7030, A(0), CO_SIZE) { co_calcPanes(GM_PASS); }
GM_HLE_VOID(fn_2_71F0, A(0), CO_SIZE) { co_readWorlds(GM_PASS); }
GM_HLE_VOID(fn_2_7290, A(0), CO_SIZE) { co_prevWorld(GM_PASS); }
GM_HLE_VOID(fn_2_7330, A(0), CO_SIZE) { co_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_7340, A(0), CO_SIZE) { co_nextWorld(GM_PASS); }
GM_HLE_VOID(fn_2_73F0, A(0), CO_SIZE) { co_writeWorldTitle(GM_PASS); }
GM_HLE_VOID(fn_2_74A0, A(0), CO_SIZE) { co_writeWorldTitleIn(GM_PASS); }
GM_HLE_VOID(fn_2_7530, A(0), CO_SIZE) { co_setCoinPanes(GM_PASS); }
GM_HLE_VOID(fn_2_7590, A(0), CO_SIZE) { co_initializeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_7650, A(0), CO_SIZE) { co_executeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_7850, A(0), CO_SIZE) { co_finalizeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_7940, A(0), CO_SIZE) { co_initializeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_7960, A(0), CO_SIZE) { co_executeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_7A10, A(0), CO_SIZE) { co_finalizeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_7A20, A(0), CO_SIZE) { co_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7AD0, A(0), CO_SIZE) { co_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7B40, A(0), CO_SIZE) { co_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7B50, A(0), CO_SIZE) { co_initializeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_7B60, A(0), CO_SIZE) { co_executeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_7C00, A(0), CO_SIZE) { co_finalizeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_7C10, A(0), CO_SIZE) { co_initializeState_WorldChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_7CC0, A(0), CO_SIZE) { co_executeState_WorldChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_7D60, A(0), CO_SIZE) { co_finalizeState_WorldChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_7E80, A(0), CO_SIZE) { co_initializeState_WorldChangeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7E90, A(0), CO_SIZE) { co_executeState_WorldChangeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7F34, A(0), CO_SIZE) { co_noop(GM_PASS); }
GM_HLE_VOID(fn_2_7F40, A(0), CO_SIZE) { co_finalizeState_WorldChangeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7F50, A(0), CO_SIZE) { co_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_7FA0, A(0), CO_SIZE) { co_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_8000, A(0), CO_SIZE) { co_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_80F0, A(0), CO_SIZE) { co_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_8150, A(0), CO_SIZE) { co_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_8160, A(0), CO_SIZE) { co_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_8180, A(0), CO_SIZE) { co_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_81A0, A(0), CO_SIZE) { co_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_81C0, A(0), CO_SIZE) { co_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_81D0, A(0), CO_SIZE) { co_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_81E0, A(0), CO_SIZE) { co_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_81F0, A(0), CO_SIZE) { co_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_8200, A(0), CO_SIZE) { co_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_8210, A(0), CO_SIZE) { co_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_8220, A(0), CO_SIZE) { co_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_82C0, A(0), CO_SIZE) { co_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_8890, A(0), CO_SIZE) { co_destroyForceList(GM_PASS); }
GM_HLE_INT (__dt__Q26dWmLib19ForceInCourseList_tFv, A(0), CO_SIZE) { co_ForceInCourseList_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_89E0, A(0), CS_SIZE) { cs_build(GM_PASS); }
GM_HLE_INT (fn_2_8A10, A(0), CS_SIZE) { cs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_8A60, A(0), CS_SIZE) { cs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8AD0, A(0), CS_SIZE) { cs_create(GM_PASS); }
GM_HLE_INT (fn_2_8B50, A(0), CS_SIZE) { cs_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_8BE0, A(0), CS_SIZE) { cs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_8C20, A(0), CS_SIZE) { cs_execute(GM_PASS); }
GM_HLE_INT (fn_2_8CB0, A(0), CS_SIZE) { cs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_8CF0, A(0), CS_SIZE) { cs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_8D00, A(0), CS_SIZE) { cs_calcPanes(GM_PASS); }
GM_HLE_VOID(fn_2_8E00, A(0), CD_SIZE) { cd_build(GM_PASS); }
GM_HLE_INT (fn_2_8E30, A(0), CD_SIZE) { cd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_8EE0, A(0), CD_SIZE) { cd_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8F20, A(0), CD_SIZE) { cd_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8F60, A(0), CD_SIZE) { cd_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_8FC0, A(0), CD_SIZE) { cd_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_9030, A(0), CD_SIZE) { cd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_90C0, A(0), CD_SIZE) { cd_create(GM_PASS); }
GM_HLE_INT (fn_2_9170, A(0), CD_SIZE) { cd_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_9240, A(0), CD_SIZE) { cd_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_9280, A(0), CD_SIZE) { cd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_92F0, A(0), CD_SIZE) { cd_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_9300, A(0), CD_SIZE) { cd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_9340, A(0), CD_SIZE) { cd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_9350, A(0), CD_SIZE) { cd_dispDate(GM_PASS); }
GM_HLE_VOID(fn_2_9760, A(0), CD_SIZE) { cd_initializeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_9770, A(0), CD_SIZE) { cd_executeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_97C0, A(0), CD_SIZE) { cd_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_97D0, A(0), CD_SIZE) { cd_finalizeState_OnStageSetup(GM_PASS); }
GM_HLE_VOID(fn_2_97E0, A(0), CD_SIZE) { cd_initializeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_97F0, A(0), CD_SIZE) { cd_executeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_9860, A(0), CD_SIZE) { cd_finalizeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_9870, A(0), CD_SIZE) { cd_initializeState_Exit(GM_PASS); }
GM_HLE_VOID(fn_2_9880, A(0), CD_SIZE) { cd_executeState_Exit(GM_PASS); }
GM_HLE_VOID(fn_2_98A0, A(0), CD_SIZE) { cd_finalizeState_Exit(GM_PASS); }
GM_HLE_INT (fn_2_98B0, A(0), CD_SIZE) { cd_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_9910, A(0), CD_SIZE) { cd_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_9920, A(0), CD_SIZE) { cd_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_9940, A(0), CD_SIZE) { cd_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_9960, A(0), CD_SIZE) { cd_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_9980, A(0), CD_SIZE) { cd_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_9990, A(0), CD_SIZE) { cd_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_99A0, A(0), CD_SIZE) { cd_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_99B0, A(0), CD_SIZE) { cd_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_99C0, A(0), CD_SIZE) { cd_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_99D0, A(0), CD_SIZE) { cd_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_99E0, A(0), CD_SIZE) { cd_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_9A80, A(0), CD_SIZE) { cd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_9D60, A(0), CD_SIZE) { cd_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_9E70, A(0), CT_SIZE) { ct_build(GM_PASS); }
GM_HLE_INT (fn_2_9EA0, A(0), CT_SIZE) { ct_ctor(GM_PASS); }
GM_HLE_INT (fn_2_9F50, A(0), CT_SIZE) { ct_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_9F90, A(0), CT_SIZE) { ct_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_9FD0, A(0), CT_SIZE) { ct_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A030, A(0), CT_SIZE) { ct_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A0A0, A(0), CT_SIZE) { ct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A130, A(0), CT_SIZE) { ct_create(GM_PASS); }
GM_HLE_INT (fn_2_A260, A(0), CT_SIZE) { ct_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_A370, A(0), CT_SIZE) { mc_test_open(GM_PASS, MC_OPEN_CONTINUE); ct_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_A3D0, A(0), CT_SIZE) { mc_selftest(GM_PASS); ct_execute(GM_PASS); }
GM_HLE_VOID(fn_2_A450, A(0), CT_SIZE) { ct_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_A460, A(0), CT_SIZE) { ct_draw(GM_PASS); }
GM_HLE_VOID(fn_2_A4A0, A(0), CT_SIZE) { ct_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_A4B0, A(0), CT_SIZE) { ct_digitPane(GM_PASS); }
GM_HLE_VOID(fn_2_A4E0, A(0), CT_SIZE) { ct_placeDigits(GM_PASS); }
GM_HLE_VOID(fn_2_A630, A(0), CT_SIZE) { ct_dispContinues(GM_PASS); }
GM_HLE_VOID(fn_2_A6C0, A(0), CT_SIZE) { ct_dispRests(GM_PASS); }
GM_HLE_VOID(fn_2_A750, A(0), CT_SIZE) { ct_readPlayers(GM_PASS); }
GM_HLE_VOID(fn_2_A860, A(0), CT_SIZE) { ct_effects(GM_PASS); }
GM_HLE_VOID(fn_2_A9E0, A(0), CT_SIZE) { ct_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_A9F0, A(0), CT_SIZE) { ct_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_AAA0, A(0), CT_SIZE) { ct_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_AAB0, A(0), CT_SIZE) { ct_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_AAC0, A(0), CT_SIZE) { ct_initializeState_BlackInAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_AAD0, A(0), CT_SIZE) { ct_executeState_BlackInAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_AB30, A(0), CT_SIZE) { ct_finalizeState_BlackInAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_AB40, A(0), CT_SIZE) { ct_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_ABA0, A(0), CT_SIZE) { ct_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_AC00, A(0), CT_SIZE) { ct_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_AC10, A(0), CT_SIZE) { ct_initializeState_ContinueCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_AC20, A(0), CT_SIZE) { ct_executeState_ContinueCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_AC50, A(0), CT_SIZE) { ct_noop0(GM_PASS); }
GM_HLE_VOID(fn_2_AC60, A(0), CT_SIZE) { ct_finalizeState_ContinueCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_AC70, A(0), CT_SIZE) { ct_initializeState_ContinueCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_AD50, A(0), CT_SIZE) { ct_executeState_ContinueCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_ADB0, A(0), CT_SIZE) { ct_finalizeState_ContinueCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_ADC0, A(0), CT_SIZE) { ct_initializeState_RestCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_ADD0, A(0), CT_SIZE) { ct_executeState_RestCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_AE00, A(0), CT_SIZE) { ct_noop1(GM_PASS); }
GM_HLE_VOID(fn_2_AE10, A(0), CT_SIZE) { ct_finalizeState_RestCountUpWait(GM_PASS); }
GM_HLE_VOID(fn_2_AE20, A(0), CT_SIZE) { ct_initializeState_RestCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_AE30, A(0), CT_SIZE) { ct_executeState_RestCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_AF30, A(0), CT_SIZE) { ct_finalizeState_RestCountUp(GM_PASS); }
GM_HLE_VOID(fn_2_B050, A(0), CT_SIZE) { ct_initializeState_ColorRecover(GM_PASS); }
GM_HLE_VOID(fn_2_B060, A(0), CT_SIZE) { ct_executeState_ColorRecover(GM_PASS); }
GM_HLE_VOID(fn_2_B0C0, A(0), CT_SIZE) { ct_finalizeState_ColorRecover(GM_PASS); }
GM_HLE_VOID(fn_2_B0D0, A(0), CT_SIZE) { ct_initializeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B0F0, A(0), CT_SIZE) { ct_executeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B240, A(0), CT_SIZE) { ct_finalizeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B2C0, A(0), CT_SIZE) { ct_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B2D0, A(0), CT_SIZE) { ct_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B330, A(0), CT_SIZE) { ct_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B340, A(0), CT_SIZE) { ct_initializeState_BlackExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B350, A(0), CT_SIZE) { ct_executeState_BlackExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_B3B0, A(0), CT_SIZE) { ct_finalizeState_BlackExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_B3C0, A(0), CT_SIZE) { ct_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_B420, A(0), CT_SIZE) { ct_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_B430, A(0), CT_SIZE) { ct_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_B450, A(0), CT_SIZE) { ct_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_B470, A(0), CT_SIZE) { ct_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_B490, A(0), CT_SIZE) { ct_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_B4A0, A(0), CT_SIZE) { ct_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_B4B0, A(0), CT_SIZE) { ct_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_B4C0, A(0), CT_SIZE) { ct_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_B4D0, A(0), CT_SIZE) { ct_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_B4E0, A(0), CT_SIZE) { ct_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_B4F0, A(0), CT_SIZE) { ct_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_B590, A(0), CT_SIZE) { ct_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_BEE0, A(0), CC_SIZE) { cc_build(GM_PASS); }
GM_HLE_INT (fn_2_BF10, A(0), CC_SIZE) { cc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_C000, A(0), CC_SIZE) { cc_levelEffect_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C080, A(0), CC_SIZE) { cc_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C0C0, A(0), CC_SIZE) { cc_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C100, A(0), CC_SIZE) { cc_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C160, A(0), CC_SIZE) { cc_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C1D0, A(0), CC_SIZE) { cc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_C290, A(0), CC_SIZE) { cc_create(GM_PASS); }
GM_HLE_INT (fn_2_C310, A(0), CC_SIZE) { cc_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_C500, A(0), CC_SIZE) { cc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_C580, A(0), CC_SIZE) { cc_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_C590, A(0), CC_SIZE) { cc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_C5D0, A(0), CC_SIZE) { cc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_C5E0, A(0), CC_SIZE) { cc_effectPos(GM_PASS); }
GM_HLE_VOID(fn_2_C6D0, A(0), CC_SIZE) { cc_initializeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_C6E0, A(0), CC_SIZE) { cc_executeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_C700, A(0), CC_SIZE) { cc_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_C710, A(0), CC_SIZE) { cc_finalizeState_OnSatgeSetup(GM_PASS); }
GM_HLE_VOID(fn_2_C720, A(0), CC_SIZE) { cc_initializeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C750, A(0), CC_SIZE) { cc_executeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C7B0, A(0), CC_SIZE) { cc_finalizeState_OnSatgeAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C7C0, A(0), CC_SIZE) { cc_initializeState_Disp(GM_PASS); }
GM_HLE_VOID(fn_2_C7E0, A(0), CC_SIZE) { cc_executeState_Disp(GM_PASS); }
GM_HLE_VOID(fn_2_C804, A(0), CC_SIZE) { cc_noop(GM_PASS); }
GM_HLE_VOID(fn_2_C810, A(0), CC_SIZE) { cc_finalizeState_Disp(GM_PASS); }
GM_HLE_VOID(fn_2_C820, A(0), CC_SIZE) { cc_initializeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C870, A(0), CC_SIZE) { cc_executeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C8E0, A(0), CC_SIZE) { cc_finalizeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_C8F0, A(0), CC_SIZE) { cc_initializeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_C900, A(0), CC_SIZE) { cc_executeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_C910, A(0), CC_SIZE) { cc_finalizeState_GoalDeMoEndWait(GM_PASS); }
GM_HLE_INT (fn_2_C920, A(0), CC_SIZE) { cc_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_C980, A(0), CC_SIZE) { cc_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_C990, A(0), CC_SIZE) { cc_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_C9B0, A(0), CC_SIZE) { cc_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_C9D0, A(0), CC_SIZE) { cc_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_C9F0, A(0), CC_SIZE) { cc_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_CA00, A(0), CC_SIZE) { cc_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_CA10, A(0), CC_SIZE) { cc_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_CA20, A(0), CC_SIZE) { cc_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_CA30, A(0), CC_SIZE) { cc_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_CA40, A(0), CC_SIZE) { cc_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_CA50, A(0), CC_SIZE) { cc_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_CAF0, A(0), CC_SIZE) { cc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_CFE0, A(0), SM_SIZE) { sm_build(GM_PASS); }
GM_HLE_INT (fn_2_D010, A(0), SM_SIZE) { sm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_D0C0, A(0), SM_SIZE) { sm_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D100, A(0), SM_SIZE) { sm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D140, A(0), SM_SIZE) { sm_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D1A0, A(0), SM_SIZE) { sm_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D210, A(0), SM_SIZE) { sm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_D2A0, A(0), SM_SIZE) { sm_create(GM_PASS); }
GM_HLE_INT (fn_2_D400, A(0), SM_SIZE) { sm_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_D4F0, A(0), SM_SIZE) { mc_test_open(GM_PASS, MC_OPEN_MENU); sm_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_D530, A(0), SM_SIZE) { sm_execute(GM_PASS); }
GM_HLE_VOID(fn_2_D5A0, A(0), SM_SIZE) { sm_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_D5B0, A(0), SM_SIZE) { sm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_D5F0, A(0), SM_SIZE) { sm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_D600, A(0), SM_SIZE) { sm_setCursor(GM_PASS); }
GM_HLE_VOID(fn_2_D640, A(0), SM_SIZE) { sm_initializeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_2_D650, A(0), SM_SIZE) { sm_executeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_2_D6F0, A(0), SM_SIZE) { sm_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_D700, A(0), SM_SIZE) { sm_finalizeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_2_D710, A(0), SM_SIZE) { sm_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D720, A(0), SM_SIZE) { sm_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D780, A(0), SM_SIZE) { sm_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D7A0, A(0), SM_SIZE) { sm_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D820, A(0), SM_SIZE) { sm_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D880, A(0), SM_SIZE) { sm_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_D890, A(0), SM_SIZE) { sm_initializeState_PauseDisp(GM_PASS); }
GM_HLE_VOID(fn_2_D8A0, A(0), SM_SIZE) { sm_executeState_PauseDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DA20, A(0), SM_SIZE) { sm_finalizeState_PauseDisp(GM_PASS); }
GM_HLE_VOID(fn_2_DA30, A(0), SM_SIZE) { sm_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DA50, A(0), SM_SIZE) { sm_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DAB0, A(0), SM_SIZE) { sm_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DAC0, A(0), SM_SIZE) { sm_initializeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DB20, A(0), SM_SIZE) { sm_executeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DB90, A(0), SM_SIZE) { sm_finalizeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_DBA0, A(0), SM_SIZE) { sm_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_DBB0, A(0), SM_SIZE) { sm_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_DBC0, A(0), SM_SIZE) { sm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_DC20, A(0), SM_SIZE) { sm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_DC30, A(0), SM_SIZE) { sm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_DC50, A(0), SM_SIZE) { sm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_DC70, A(0), SM_SIZE) { sm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_DC90, A(0), SM_SIZE) { sm_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_DCA0, A(0), SM_SIZE) { sm_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_DCB0, A(0), SM_SIZE) { sm_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_DCC0, A(0), SM_SIZE) { sm_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_DCD0, A(0), SM_SIZE) { sm_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_DD70, A(0), SM_SIZE) { sm_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_E280, A(0), SM_SIZE) { sm_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_E390, A(0), TU_SIZE) { tu_build(GM_PASS); }
GM_HLE_INT (fn_2_E3C0, A(0), TU_SIZE) { tu_ctor(GM_PASS); }
GM_HLE_INT (fn_2_E4B0, A(0), TU_SIZE) { tu_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E4F0, A(0), TU_SIZE) { tu_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E530, A(0), TU_SIZE) { tu_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E590, A(0), TU_SIZE) { tu_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E600, A(0), TU_SIZE) { tu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E6C0, A(0), TU_SIZE) { tu_create(GM_PASS); }
GM_HLE_INT (fn_2_E750, A(0), TU_SIZE) { tu_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_E810, A(0), TU_SIZE) { tu_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_E870, A(0), TU_SIZE) { tu_execute(GM_PASS); }
GM_HLE_VOID(fn_2_E900, A(0), TU_SIZE) { tu_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_E910, A(0), TU_SIZE) { tu_draw(GM_PASS); }
GM_HLE_VOID(fn_2_E950, A(0), TU_SIZE) { tu_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E960, A(0), TU_SIZE) { tu_effectPos(GM_PASS); }
GM_HLE_VOID(fn_2_EA50, A(0), TU_SIZE) { tu_initializeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_EA60, A(0), TU_SIZE) { tu_executeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_EAF0, A(0), TU_SIZE) { tu_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_EB00, A(0), TU_SIZE) { tu_finalizeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_EB10, A(0), TU_SIZE) { tu_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EB70, A(0), TU_SIZE) { tu_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EBD0, A(0), TU_SIZE) { tu_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EBE0, A(0), TU_SIZE) { tu_initializeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EC20, A(0), TU_SIZE) { tu_executeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EC50, A(0), TU_SIZE) { tu_noop(GM_PASS); }
GM_HLE_VOID(fn_2_EC60, A(0), TU_SIZE) { tu_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_EC70, A(0), TU_SIZE) { tu_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_ECC0, A(0), TU_SIZE) { tu_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_ED40, A(0), TU_SIZE) { tu_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_ED50, A(0), TU_SIZE) { tu_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_EDB0, A(0), TU_SIZE) { tu_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_EDC0, A(0), TU_SIZE) { tu_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_EDE0, A(0), TU_SIZE) { tu_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_EE00, A(0), TU_SIZE) { tu_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_EE20, A(0), TU_SIZE) { tu_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_EE30, A(0), TU_SIZE) { tu_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_EE40, A(0), TU_SIZE) { tu_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_EE50, A(0), TU_SIZE) { tu_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_EE60, A(0), TU_SIZE) { tu_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_EE70, A(0), TU_SIZE) { tu_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_EE80, A(0), TU_SIZE) { tu_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_EF20, A(0), TU_SIZE) { tu_sinit(GM_PASS); }

/* ================================================================== directed test (RT_TEST_MENUS)
   RT_TEST_MENUS=<frames> (inert without the variable - menu-coin-course, HANDOFF_menu-coin-course.md):
   the stock menus (rt_menu.c) open neither the Star Coin screen nor the world map's menu, and no
   input reaches the continue screen. With the variable, every <frames> frames (in the classes'
   preExecute wrappers) the screen is told to open as the game's own callers do: the coin screen's
   visible flag (+ 2893, once its layout is loaded, + 2892), the continue's (+ 725) and its start
   request (+ 726), the menu's open flag (+ 625) when it is closed. Then their states run by
   themselves (a screen waiting for a key waits). A test of the code, not a game. */
#define CO_LOADED           2892        /* (dCollectionCoin_c: the layout loaded, by use) */
#define CO_VISIBLE          2893        /* (.. shown: its execute runs the states, by use) */
#define CT_LOADED           724         /* (dContinue_c: the same pair, by use) */
#define CT_VISIBLE          725
#define CT_START            726         /* (.. StartWait's request, by use) */
#define SM_OPEN             625         /* (dCourseSelectMenu_c: open, by use) */
static void mc_test_open(GM_CTX, int which) {
    static int every = -1;
    static uint32_t frames[3];
    if (every < 0) { const char *e = getenv("RT_TEST_MENUS"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0 || ++frames[which] % (uint32_t)every) return;
    const uint32_t self = R(3);
    (void)base;
    switch (which) {
    case MC_OPEN_COIN:
        if (gm_u8(self + CO_LOADED) && !gm_u8(self + CO_VISIBLE)) { gm_set_u8(self + CO_VISIBLE, 1); rt_log("test", "RT_TEST_MENUS: the coin screen %08X shown", self); }
        break;
    case MC_OPEN_CONTINUE:
        if (gm_u8(self + CT_LOADED)) { gm_set_u8(self + CT_VISIBLE, 1); gm_set_u8(self + CT_START, 1); rt_log("test", "RT_TEST_MENUS: the continue %08X started", self); }
        break;
    default:
        if (!gm_u8(self + SM_OPEN)) { gm_set_u8(self + SM_OPEN, 1); rt_log("test", "RT_TEST_MENUS: the menu %08X opened", self); }
        break;
    }
}

/* ================================================================== self-test (RT_GM_SELFTEST=coincourse)
   The functions that work on the object and the pointers in it alone - the empty ones, the state
   templates' disposes, the continue's digit table, the coin screen's per-course flags into a child
   (its pointers + 124 .. into the scratch) - over a scratch object with random contents; run once
   from the continue's execute (dContinue_c lives on the world map). Not here: what needs the
   layouts, the animations, the sounds, the effects, the state machines' calls. */
#define MC_SCRATCH          0x80380000u
#define MC_SCRATCH_LEN      0x1800
#define MC_S_CHILD          (MC_SCRATCH + 0x1000)               /* (the children the pointers lead to) */
#define MC_S_PTR            (MC_SCRATCH + 0x17F0)
#define CO_CHILDREN         124         /* (dCollectionCoin_c: its children, four pointers, by use) */
#define CO_CHILD_SIZE       0x100
#define CT_COUNT            676         /* (dContinue_c: the players shown, 1 .. 4, by use) */
static const gm_test_t mc_tests[] = {
    GM_TEST(fn_2_7F34, 0, ""), GM_TEST(fn_2_AC50, 0, ""), GM_TEST(fn_2_AE00, 0, ""), GM_TEST(fn_2_C804, 0, ""),
    GM_TEST(fn_2_EC50, 0, ""), GM_TEST(fn_2_8150, 0, "P"), GM_TEST(fn_2_9910, 0, "P"), GM_TEST(fn_2_B420, 0, "P"),
    GM_TEST(fn_2_C980, 0, "P"), GM_TEST(fn_2_DC20, 0, "P"), GM_TEST(fn_2_EDB0, 0, "P"), GM_TEST(fn_2_A4B0, 0, "R"),
    GM_TEST(fn_2_7530, 0, "Rwk"),
};
static void mc_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MC_SCRATCH_LEN; a += 4)
        gm_set_u32(MC_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(MC_SCRATCH + CO_CHILDREN + 4 * k, MC_S_CHILD + CO_CHILD_SIZE * (gm_rand() % 4));
    gm_set_u32(MC_SCRATCH + CT_COUNT, 1 + gm_rand() % 4);
}
static uint32_t mc_arg(char k) {
    if (k == 'P') return MC_S_PTR;
    if (k == 'R') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void mc_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("coincourse")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MC_SCRATCH, MC_SCRATCH_LEN };
    const gm_selftest_t t = { "coincourse", mc_tests, (int)(sizeof mc_tests / sizeof *mc_tests), 300, r, 1, mc_randomize, mc_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
